// OpenChatMix MQTT: an add-on that sends the headset's status to an MQTT broker, with Home Assistant discovery. It
// reads the status from OpenChatMix's local server (POST /openchatmix_status, answered as soon as it changes) and
// publishes it as one retained JSON message. The broker publishes "offline" as its last will once the program ends,
// and OpenChatMix ends it by terminating the process. Plain MQTT 3.1.1 over TCP, QoS 0; it subscribes to nothing.

#include <winsock2.h>
#include <ws2tcpip.h>

#include <windows.h>
#include <shellapi.h>
#include <tlhelp32.h>
#include <winhttp.h>

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <cwctype>
#include <fstream>
#include <functional>
#include <iterator>
#include <map>
#include <mutex>
#include <optional>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

#include "../../src/json.h"
#include "../../src/version.h"

namespace {

constexpr wchar_t kOptionsResource[] = L"OPENCHATMIX_OPTIONS";
constexpr uint16_t kKeepAliveSeconds = 60;
constexpr ULONGLONG kPingMs = 30 * 1000;          // A ping once nothing else went out for this long.
constexpr ULONGLONG kSilenceMs = 90 * 1000;       // Nothing from the broker for this long ends the connection.
constexpr ULONGLONG kRetryFirstMs = 5 * 1000;     // Doubles after each failed attempt, up to kRetryLastMs.
constexpr ULONGLONG kRetryLastMs = 60 * 1000;
constexpr DWORD kConnectTimeoutMs = 5000;
constexpr DWORD kAnswerTimeoutMs = 10000;         // For the broker's CONNACK.
constexpr DWORD kServerRetryMs = 2000;
constexpr DWORD kLoopMs = 1000;
constexpr size_t kMaxReplyBytes = 64 * 1024;
constexpr char kOnline[] = "online";
constexpr char kOffline[] = "offline";

std::wstring Utf16(std::string_view utf8) {
    if (utf8.empty()) {
        return {};
    }
    const int count = MultiByteToWideChar(CP_UTF8, 0, utf8.data(), static_cast<int>(utf8.size()), nullptr, 0);
    std::wstring wide(count, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, utf8.data(), static_cast<int>(utf8.size()), wide.data(), count);
    return wide;
}

std::string Utf8(std::wstring_view text) {
    if (text.empty()) {
        return {};
    }
    const int count =
        WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0, nullptr, nullptr);
    std::string narrow(count, '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), narrow.data(), count, nullptr, nullptr);
    return narrow;
}

// A JSON string literal of UTF-8 text.
std::string Quote(std::string_view text) {
    std::string out = "\"";
    for (const char c : text) {
        if (c == '"' || c == '\\') {
            out += '\\';
            out += c;
        } else if (static_cast<unsigned char>(c) < 0x20) {
            char escape[8];
            sprintf_s(escape, "\\u%04x", static_cast<unsigned char>(c));
            out += escape;
        } else {
            out += c;
        }
    }
    return out + "\"";
}

std::wstring Trim(const std::wstring& text) {
    const size_t first = text.find_first_not_of(L" \t");
    if (first == std::wstring::npos) {
        return {};
    }
    return text.substr(first, text.find_last_not_of(L" \t") - first + 1);
}

// The defaults of the options resource that OpenChatMix's panel shows too.
std::map<std::wstring, std::wstring> Defaults() {
    std::map<std::wstring, std::wstring> values;
    HRSRC resource = FindResourceW(nullptr, kOptionsResource, RT_RCDATA);
    HGLOBAL loaded = resource ? LoadResource(nullptr, resource) : nullptr;
    const auto* bytes = loaded ? static_cast<const char*>(LockResource(loaded)) : nullptr;
    if (!bytes) {
        return values;
    }
    const std::optional<JsonValue> root = ParseJson(std::string_view(bytes, SizeofResource(nullptr, resource)));
    const JsonValue* list = root ? root->Find(L"options") : nullptr;
    if (!list || list->type != JsonValue::Type::Array) {
        return values;
    }
    for (const JsonValue& entry : list->array) {
        const JsonValue* key = entry.Find(L"key");
        const JsonValue* fallback = entry.Find(L"default");
        if (key && key->type == JsonValue::Type::String && fallback && fallback->type == JsonValue::Type::String) {
            values[key->string] = fallback->string;
        }
    }
    return values;
}

// key=value pairs joined by ';', with %XX escapes, as OpenChatMix writes them.
void DecodeOptions(const std::wstring& line, std::map<std::wstring, std::wstring>& values) {
    auto decode = [](const std::wstring& text) {
        std::wstring plain;
        for (size_t i = 0; i < text.size(); ++i) {
            if (text[i] == L'%' && i + 2 < text.size() && iswxdigit(text[i + 1]) && iswxdigit(text[i + 2])) {
                plain += static_cast<wchar_t>(wcstoul(text.substr(i + 1, 2).c_str(), nullptr, 16));
                i += 2;
            } else {
                plain += text[i];
            }
        }
        return plain;
    };
    for (size_t start = 0; start < line.size();) {
        size_t end = line.find(L';', start);
        if (end == std::wstring::npos) {
            end = line.size();
        }
        const std::wstring pair = line.substr(start, end - start);
        const size_t equals = pair.find(L'=');
        if (equals != std::wstring::npos) {
            values[decode(pair.substr(0, equals))] = decode(pair.substr(equals + 1));
        }
        start = end + 1;
    }
}

// What the user chose in OpenChatMix's panel.
struct Options {
    std::string host;
    int port = 1883;
    std::string user;
    std::string password;
    bool discovery = true;
    std::string name = "OpenChatMix";
    std::string discoveryPrefix = "homeassistant";
    std::string topic = "openchatmix";
};

// A topic as typed: no slashes at its ends and no wildcards, which MQTT allows only in subscriptions.
std::string CleanTopic(const std::wstring& typed, const char* fallback) {
    std::wstring topic;
    for (const wchar_t ch : Trim(typed)) {
        if (ch != L'+' && ch != L'#' && ch >= 0x20) {
            topic += ch;
        }
    }
    const size_t first = topic.find_first_not_of(L'/');
    topic = first == std::wstring::npos ? std::wstring{} : topic.substr(first, topic.find_last_not_of(L'/') - first + 1);
    return topic.empty() ? std::string(fallback) : Utf8(topic);
}

Options MakeOptions(const std::map<std::wstring, std::wstring>& values) {
    auto text = [&](const wchar_t* key) {
        const auto found = values.find(key);
        return found == values.end() ? std::wstring{} : found->second;
    };
    Options options;
    options.host = Utf8(Trim(text(L"host")));
    const int port = _wtoi(Trim(text(L"port")).c_str());
    options.port = port > 0 && port <= 65535 ? port : 1883;
    options.user = Utf8(Trim(text(L"user")));
    options.password = Utf8(text(L"password"));
    options.discovery = text(L"discovery") != L"0";
    if (const std::wstring name = Trim(text(L"name")); !name.empty()) {
        options.name = Utf8(name);
    }
    options.discoveryPrefix = CleanTopic(text(L"discoveryPrefix"), "homeassistant");
    options.topic = CleanTopic(text(L"topic"), "openchatmix");
    return options;
}

// Whether OpenChatMix (or its preview) started this program.
bool StartedByOpenChatMix() {
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snapshot == INVALID_HANDLE_VALUE) {
        return true;
    }
    const DWORD self = GetCurrentProcessId();
    DWORD parent = 0;
    std::map<DWORD, std::wstring> names;
    PROCESSENTRY32W entry{sizeof(entry)};
    for (BOOL more = Process32FirstW(snapshot, &entry); more; more = Process32NextW(snapshot, &entry)) {
        names[entry.th32ProcessID] = entry.szExeFile;
        if (entry.th32ProcessID == self) {
            parent = entry.th32ParentProcessID;
        }
    }
    CloseHandle(snapshot);
    const auto found = names.find(parent);
    return found != names.end() && _wcsnicmp(found->second.c_str(), L"OpenChatMix", 11) == 0;
}

// A client of OpenChatMix's local server, whose address SteelSeries' coreProps.json holds while OpenChatMix runs its
// add-ons; address, when given, is used instead (for tests).
class Server {
public:
    explicit Server(std::wstring address) : address_(std::move(address)) {}
    ~Server() { Close(); }
    Server(const Server&) = delete;
    Server& operator=(const Server&) = delete;

    bool IsOpen() const { return connection_ != nullptr; }

    bool Open() {
        Close();
        std::wstring address = address_;
        if (address.empty()) {
            wchar_t data[MAX_PATH] = {};
            const DWORD length = GetEnvironmentVariableW(L"ProgramData", data, MAX_PATH);
            const std::wstring root = length && length < MAX_PATH ? data : L"C:\\ProgramData";
            std::ifstream file(root + L"\\SteelSeries\\SteelSeries Engine 3\\coreProps.json", std::ios::binary);
            const std::string props((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
            const std::optional<JsonValue> json = ParseJson(props);
            const JsonValue* found = json ? json->Find(L"address") : nullptr;
            if (!found || found->type != JsonValue::Type::String) {
                return false;
            }
            address = found->string;
        }
        const size_t colon = address.rfind(L':');
        if (colon == std::wstring::npos) {
            return false;
        }
        const std::wstring host = address.substr(0, colon);
        const int port = _wtoi(address.c_str() + colon + 1);
        session_ = WinHttpOpen(L"OpenChatMix-MQTT", WINHTTP_ACCESS_TYPE_NO_PROXY, WINHTTP_NO_PROXY_NAME,
                               WINHTTP_NO_PROXY_BYPASS, 0);
        // The status request waits up to 20 s for a change.
        if (session_) {
            WinHttpSetTimeouts(session_, 0, 5000, 10000, 35000);
        }
        connection_ = session_ && port > 0 ? WinHttpConnect(session_, host.c_str(), static_cast<INTERNET_PORT>(port), 0)
                                           : nullptr;
        if (!connection_) {
            Close();
            return false;
        }
        return true;
    }

    void Close() {
        for (HINTERNET* handle : {&connection_, &session_}) {
            if (*handle) {
                WinHttpCloseHandle(*handle);
                *handle = nullptr;
            }
        }
    }

    bool Post(const wchar_t* endpoint, const std::string& body, std::string* reply) {
        if (!connection_) {
            return false;
        }
        const std::wstring path = std::wstring(L"/") + endpoint;
        HINTERNET request = WinHttpOpenRequest(connection_, L"POST", path.c_str(), nullptr, WINHTTP_NO_REFERER,
                                               WINHTTP_DEFAULT_ACCEPT_TYPES, 0);
        if (!request) {
            return false;
        }
        const wchar_t headers[] = L"Content-Type: application/json\r\n";
        DWORD status = 0;
        DWORD size = sizeof(status);
        bool ok = WinHttpSendRequest(request, headers, static_cast<DWORD>(-1), const_cast<char*>(body.data()),
                                     static_cast<DWORD>(body.size()), static_cast<DWORD>(body.size()), 0) &&
                  WinHttpReceiveResponse(request, nullptr) &&
                  WinHttpQueryHeaders(request, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                                      WINHTTP_HEADER_NAME_BY_INDEX, &status, &size, WINHTTP_NO_HEADER_INDEX) &&
                  status == 200;
        if (ok && reply) {
            reply->clear();
            DWORD available = 0;
            while (WinHttpQueryDataAvailable(request, &available) && available && reply->size() < kMaxReplyBytes) {
                std::string chunk(available, '\0');
                DWORD read = 0;
                if (!WinHttpReadData(request, chunk.data(), available, &read) || !read) {
                    break;
                }
                reply->append(chunk.data(), read);
            }
        }
        WinHttpCloseHandle(request);
        return ok;
    }

private:
    std::wstring address_;
    HINTERNET session_ = nullptr;
    HINTERNET connection_ = nullptr;
};

void PutLength(std::string& out, size_t length) {
    do {
        uint8_t byte = static_cast<uint8_t>(length % 128);
        length /= 128;
        if (length) {
            byte |= 0x80;
        }
        out += static_cast<char>(byte);
    } while (length);
}

void PutString(std::string& out, std::string_view text) {
    out += static_cast<char>((text.size() >> 8) & 0xFF);
    out += static_cast<char>(text.size() & 0xFF);
    out += text;
}

std::string Packet(uint8_t header, const std::string& body) {
    std::string packet(1, static_cast<char>(header));
    PutLength(packet, body.size());
    return packet + body;
}

// A publish-only MQTT 3.1.1 client over plain TCP: CONNECT with a retained last will, retained QoS 0 publishes and
// pings; what the broker sends is read only to tell that it is still there.
class Mqtt {
public:
    enum class Result { Ok, Unreachable, NoAnswer, BadLogin, Refused };

    ~Mqtt() { Close(); }

    bool IsOpen() const { return socket_ != INVALID_SOCKET; }
    ULONGLONG LastSent() const { return lastSent_; }

    Result Connect(const Options& options, const std::string& clientId, const std::string& willTopic) {
        Close();
        addrinfoW hints{};
        hints.ai_family = AF_UNSPEC;
        hints.ai_socktype = SOCK_STREAM;
        hints.ai_protocol = IPPROTO_TCP;
        addrinfoW* list = nullptr;
        if (GetAddrInfoW(Utf16(options.host).c_str(), std::to_wstring(options.port).c_str(), &hints, &list) != 0) {
            return Result::Unreachable;
        }
        for (const addrinfoW* address = list; address && socket_ == INVALID_SOCKET; address = address->ai_next) {
            socket_ = Dial(*address);
        }
        FreeAddrInfoW(list);
        if (socket_ == INVALID_SOCKET) {
            return Result::Unreachable;
        }
        std::string body;
        PutString(body, "MQTT");
        body += static_cast<char>(4);  // Protocol level 4: MQTT 3.1.1.
        // Clean session, a retained last will at QoS 0, and the login; a password goes only with a user name.
        uint8_t flags = 0x02 | 0x04 | 0x20;
        const bool user = !options.user.empty();
        if (user) {
            flags |= 0x80;
            if (!options.password.empty()) {
                flags |= 0x40;
            }
        }
        body += static_cast<char>(flags);
        body += static_cast<char>(kKeepAliveSeconds >> 8);
        body += static_cast<char>(kKeepAliveSeconds & 0xFF);
        PutString(body, clientId);
        PutString(body, willTopic);
        PutString(body, kOffline);
        if (user) {
            PutString(body, options.user);
            if (!options.password.empty()) {
                PutString(body, options.password);
            }
        }
        if (!Send(Packet(0x10, body))) {
            Close();
            return Result::Unreachable;
        }
        // CONNACK: 20 02 [session present] [return code].
        const ULONGLONG deadline = GetTickCount64() + kAnswerTimeoutMs;
        while (received_.size() < 4) {
            const ULONGLONG now = GetTickCount64();
            if (now >= deadline || !Receive(static_cast<DWORD>(deadline - now))) {
                Close();
                return Result::NoAnswer;
            }
        }
        if (static_cast<uint8_t>(received_[0]) != 0x20 || received_[1] != 0x02) {
            Close();
            return Result::NoAnswer;
        }
        const uint8_t code = static_cast<uint8_t>(received_[3]);
        received_.erase(0, 4);
        if (code != 0) {
            Close();
            return code == 4 || code == 5 ? Result::BadLogin : Result::Refused;
        }
        heard_ = GetTickCount64();
        return Result::Ok;
    }

    bool Publish(const std::string& topic, const std::string& payload, bool retain) {
        std::string body;
        PutString(body, topic);
        body += payload;
        return Send(Packet(retain ? 0x31 : 0x30, body));
    }

    bool Ping() { return Send(Packet(0xC0, {})); }

    // Reads what the broker sent; false once the connection is gone or the broker was silent for too long.
    bool Poll() {
        const ULONGLONG now = GetTickCount64();
        while (IsOpen()) {
            fd_set readable;
            FD_ZERO(&readable);
            FD_SET(socket_, &readable);
            timeval none{0, 0};
            if (select(0, &readable, nullptr, nullptr, &none) <= 0) {
                break;
            }
            if (!Receive(0)) {
                return false;
            }
        }
        // Whole packets are dropped; any of them, a ping's answer included, shows the broker is there.
        for (;;) {
            size_t length = 0;
            size_t at = 1;
            bool complete = false;  // The remaining length's last byte is there.
            for (size_t multiplier = 1; at < received_.size() && at < 5 && !complete; multiplier *= 128) {
                const uint8_t byte = static_cast<uint8_t>(received_[at++]);
                length += (byte & 0x7F) * multiplier;
                complete = !(byte & 0x80);
            }
            if (!complete || received_.size() < at + length) {
                break;
            }
            received_.erase(0, at + length);
            heard_ = now;
        }
        if (now - heard_ > kSilenceMs) {
            Close();
            return false;
        }
        return IsOpen();
    }

    void Close() {
        if (socket_ != INVALID_SOCKET) {
            closesocket(socket_);
            socket_ = INVALID_SOCKET;
        }
        received_.clear();
    }

private:
    // A connection to one address, given up after kConnectTimeoutMs.
    static SOCKET Dial(const addrinfoW& address) {
        SOCKET s = socket(address.ai_family, address.ai_socktype, address.ai_protocol);
        if (s == INVALID_SOCKET) {
            return INVALID_SOCKET;
        }
        u_long nonBlocking = 1;
        ioctlsocket(s, FIONBIO, &nonBlocking);
        bool connected = connect(s, address.ai_addr, static_cast<int>(address.ai_addrlen)) == 0;
        if (!connected && WSAGetLastError() == WSAEWOULDBLOCK) {
            fd_set writable;
            fd_set failed;
            FD_ZERO(&writable);
            FD_ZERO(&failed);
            FD_SET(s, &writable);
            FD_SET(s, &failed);
            timeval wait{static_cast<long>(kConnectTimeoutMs / 1000), 0};
            if (select(0, nullptr, &writable, &failed, &wait) > 0 && FD_ISSET(s, &writable)) {
                int error = 0;
                int size = sizeof(error);
                connected = getsockopt(s, SOL_SOCKET, SO_ERROR, reinterpret_cast<char*>(&error), &size) == 0 && !error;
            }
        }
        if (!connected) {
            closesocket(s);
            return INVALID_SOCKET;
        }
        nonBlocking = 0;
        ioctlsocket(s, FIONBIO, &nonBlocking);
        const DWORD sendTimeout = kAnswerTimeoutMs;
        setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, reinterpret_cast<const char*>(&sendTimeout), sizeof(sendTimeout));
        const BOOL noDelay = TRUE;
        setsockopt(s, IPPROTO_TCP, TCP_NODELAY, reinterpret_cast<const char*>(&noDelay), sizeof(noDelay));
        return s;
    }

    bool Send(const std::string& data) {
        size_t sent = 0;
        while (IsOpen() && sent < data.size()) {
            const int result = send(socket_, data.data() + sent, static_cast<int>(data.size() - sent), 0);
            if (result <= 0) {
                Close();
                return false;
            }
            sent += static_cast<size_t>(result);
        }
        lastSent_ = GetTickCount64();
        return IsOpen();
    }

    // Waits up to waitMs for bytes and appends them; false once the connection ended or nothing came in time.
    bool Receive(DWORD waitMs) {
        if (waitMs) {
            fd_set readable;
            FD_ZERO(&readable);
            FD_SET(socket_, &readable);
            timeval wait{static_cast<long>(waitMs / 1000), static_cast<long>((waitMs % 1000) * 1000)};
            if (select(0, &readable, nullptr, nullptr, &wait) <= 0) {
                return false;
            }
        }
        char chunk[1024];
        const int got = recv(socket_, chunk, sizeof(chunk), 0);
        if (got <= 0) {
            Close();
            return false;
        }
        received_.append(chunk, static_cast<size_t>(got));
        return true;
    }

    SOCKET socket_ = INVALID_SOCKET;
    std::string received_;
    ULONGLONG heard_ = 0;
    ULONGLONG lastSent_ = 0;
};

// A sensor Home Assistant gets through discovery, for one field of the status. A field the headset does not have is
// missing from the status, and its sensor is announced only once the field is there. A sensor stays once announced,
// so one that comes and goes with its value (the spare battery) is not removed and added again; a missing or null
// field renders "None", which Home Assistant shows as unknown.
struct Entity {
    const wchar_t* field;
    const char* object;     // In the topics and the unique ID.
    const char* component;
    const char* name;
    const char* config;     // Further fields of the configuration, as JSON without braces.
    const char* value;      // The value template.
};

constexpr Entity kEntities[] = {
    {L"connected", "connected", "binary_sensor", "Connected", R"("device_class":"connectivity")",
     "{{ 'ON' if value_json.connected else 'OFF' }}"},
    {L"battery", "battery", "sensor", "Battery",
     R"("device_class":"battery","unit_of_measurement":"%","state_class":"measurement")",
     "{{ value_json.battery | default(None) }}"},
    {L"charging", "charging", "binary_sensor", "Charging", R"("device_class":"battery_charging")",
     "{% if value_json.charging is not defined or value_json.charging is none %}None"
     "{% elif value_json.charging %}ON{% else %}OFF{% endif %}"},
    {L"spareBattery", "spare_battery", "sensor", "Spare battery",
     R"("device_class":"battery","unit_of_measurement":"%","state_class":"measurement")",
     "{{ value_json.spareBattery | default(None) }}"},
    {L"noiseControl", "noise_control", "sensor", "Noise control",
     R"("device_class":"enum","options":["off","transparency","anc"],"icon":"mdi:headphones")",
     "{{ value_json.noiseControl | default(None) }}"},
    {L"bluetooth", "bluetooth", "sensor", "Bluetooth",
     R"("device_class":"enum","options":["off","pairing","on","connected"],"icon":"mdi:bluetooth")",
     "{{ value_json.bluetooth | default(None) }}"},
};

// The topic as a discovery node ID: only letters, digits, '_' and '-'.
std::string NodeId(const std::string& topic) {
    std::string node;
    for (const char c : topic) {
        node += (std::isalnum(static_cast<unsigned char>(c)) || c == '-') ? c : '_';
    }
    return node;
}

std::string EntityConfig(const Entity& entity, const Options& options, const std::string& node,
                         const std::string& model) {
    std::string device = R"({"identifiers":[)" + Quote(node) + R"(],"name":)" + Quote(options.name);
    if (!model.empty()) {
        device += R"(,"manufacturer":"SteelSeries","model":)" + Quote(model);
    }
    device += R"(,"sw_version":)" + Quote(std::string("OpenChatMix ") + APP_VERSION_STRING) + "}";
    return R"({"name":)" + Quote(entity.name) + R"(,"unique_id":)" + Quote(node + "_" + entity.object) +
           R"(,"state_topic":)" + Quote(options.topic + "/state") + R"(,"value_template":)" + Quote(entity.value) +
           R"(,"availability_topic":)" + Quote(options.topic + "/availability") + "," + entity.config +
           R"(,"device":)" + device + "}";
}

// The status as OpenChatMix gives it, without its version, which only tells the requests apart.
std::string WithoutVersion(const std::string& status) {
    if (!status.starts_with("{\"version\":")) {
        return status;
    }
    const size_t end = status.find_first_of(",}");
    if (end == std::string::npos || status[end] == '}') {
        return "{}";
    }
    return "{" + status.substr(end + 1);
}

// The languages of OpenChatMix, in the order of a note's texts.
constexpr const char* kNoteLanguages[] = {"en", "uk", "tr", "de", "es", "pt", "fr", "it", "pl", "ru", "zh", "ja", "ko"};
// The status line in OpenChatMix's add-on list; {host} stands for the broker's address.
using Note = std::array<const char*, std::size(kNoteLanguages)>;

constexpr Note kNoteNoHost{
    "Enter the broker's address",
    "Вкажіть адресу брокера",
    "Broker'ın adresini girin",
    "Adresse des Brokers eingeben",
    "Escribe la dirección del broker",
    "Digite o endereço do broker",
    "Saisissez l'adresse du broker",
    "Inserisci l'indirizzo del broker",
    "Podaj adres brokera",
    "Укажите адрес брокера",
    "请输入服务器地址",
    "ブローカーのアドレスを入力してください",
    "브로커 주소를 입력하세요",
};
constexpr Note kNoteConnecting{
    "Connecting to {host}…",
    "Підключення до {host}…",
    "Bağlanılıyor: {host}…",
    "Verbindung zu {host} …",
    "Conectando a {host}…",
    "Conectando a {host}…",
    "Connexion à {host}…",
    "Connessione a {host}…",
    "Łączenie z {host}…",
    "Подключение к {host}…",
    "正在连接 {host}…",
    "{host} に接続中…",
    "{host}에 연결 중…",
};
constexpr Note kNoteConnected{
    "Connected to {host}",
    "Підключено до {host}",
    "Bağlı: {host}",
    "Verbunden mit {host}",
    "Conectado a {host}",
    "Conectado a {host}",
    "Connecté à {host}",
    "Connesso a {host}",
    "Połączono z {host}",
    "Подключено к {host}",
    "已连接到 {host}",
    "{host} に接続しました",
    "{host}에 연결됨",
};
constexpr Note kNoteUnreachable{
    "Can't reach {host}",
    "Немає зв'язку з {host}",
    "Ulaşılamıyor: {host}",
    "Keine Verbindung zu {host}",
    "No se puede acceder a {host}",
    "Não foi possível acessar {host}",
    "Impossible de joindre {host}",
    "Impossibile raggiungere {host}",
    "Brak połączenia z {host}",
    "Нет связи с {host}",
    "无法连接到 {host}",
    "{host} に接続できません",
    "{host}에 연결할 수 없음",
};
constexpr Note kNoteNoAnswer{
    "No MQTT answer from {host}",
    "Немає MQTT-відповіді від {host}",
    "MQTT yanıtı yok: {host}",
    "Keine MQTT-Antwort von {host}",
    "{host} no responde por MQTT",
    "{host} não responde por MQTT",
    "Aucune réponse MQTT de {host}",
    "Nessuna risposta MQTT da {host}",
    "Brak odpowiedzi MQTT z {host}",
    "Нет ответа MQTT от {host}",
    "{host} 没有 MQTT 响应",
    "{host} から MQTT の応答がありません",
    "{host}에서 MQTT 응답 없음",
};
constexpr Note kNoteBadLogin{
    "The broker turned down the user name or password",
    "Брокер не прийняв ім'я користувача чи пароль",
    "Broker kullanıcı adını veya parolayı kabul etmedi",
    "Der Broker hat Benutzername oder Passwort abgelehnt",
    "El broker rechazó el nombre de usuario o la contraseña",
    "O broker recusou o nome de usuário ou a senha",
    "Le broker a refusé le nom d'utilisateur ou le mot de passe",
    "Il broker ha rifiutato il nome utente o la password",
    "Broker odrzucił nazwę użytkownika lub hasło",
    "Брокер не принял имя пользователя или пароль",
    "服务器不接受该用户名或密码",
    "ブローカーがユーザー名またはパスワードを拒否しました",
    "브로커가 사용자 이름 또는 암호를 거부함",
};
constexpr Note kNoteRefused{
    "The broker refused the connection",
    "Брокер відхилив підключення",
    "Broker bağlantıyı reddetti",
    "Der Broker hat die Verbindung abgelehnt",
    "El broker rechazó la conexión",
    "O broker recusou a conexão",
    "Le broker a refusé la connexion",
    "Il broker ha rifiutato la connessione",
    "Broker odrzucił połączenie",
    "Брокер отклонил подключение",
    "服务器拒绝了连接",
    "ブローカーが接続を拒否しました",
    "브로커가 연결을 거부함",
};

std::string NoteJson(const Note& note, const std::string& host) {
    std::string json;
    for (size_t i = 0; i < note.size(); ++i) {
        std::string text = note[i];
        if (const size_t at = text.find("{host}"); at != std::string::npos) {
            text.replace(at, 6, host);
        }
        json += (json.empty() ? "{" : ",") + Quote(kNoteLanguages[i]) + ":" + Quote(text);
    }
    return json + "}";
}

// The status as the reading thread last got it.
struct Shared {
    std::mutex mutex;
    std::string status;
    HANDLE changed = CreateEventW(nullptr, FALSE, FALSE, nullptr);
};

// Asks OpenChatMix for the status over and over; each answer comes once it changed, or after 20 s without a change.
void ReadStatus(const std::wstring& address, Shared& shared) {
    Server server(address);
    for (;;) {
        if (!server.Open()) {
            Sleep(kServerRetryMs);
            continue;
        }
        double version = 0.0;
        std::string reply;
        while (server.Post(L"openchatmix_status", "{\"version\":" + std::to_string(static_cast<uint64_t>(version)) + "}",
                           &reply)) {
            const std::optional<JsonValue> json = ParseJson(reply);
            const JsonValue* number = json ? json->Find(L"version") : nullptr;
            if (!number) {
                break;
            }
            if (number->NumberOr(0.0) != version) {
                version = number->NumberOr(0.0);
                std::lock_guard<std::mutex> lock(shared.mutex);
                shared.status = reply;
                SetEvent(shared.changed);
            }
        }
        server.Close();
        Sleep(kServerRetryMs);
    }
}

std::string ClientId(const std::string& node) {
    return "openchatmix-" + node;
}

int Run(const Options& options, const std::wstring& address) {
    Shared shared;
    std::thread(ReadStatus, address, std::ref(shared)).detach();

    wchar_t self[MAX_PATH] = {};
    GetModuleFileNameW(nullptr, self, MAX_PATH);
    const std::string path = Utf8(self);
    Server notes(address);
    std::string wanted;  // The status line to show; posted again until OpenChatMix took it.
    std::string posted;
    auto note = [&](const Note& which) { wanted = NoteJson(which, options.host); };
    auto postNote = [&] {
        if (wanted == posted) {
            return;
        }
        if (!notes.IsOpen()) {
            notes.Open();
        }
        if (notes.Post(L"openchatmix_note", R"({"path":)" + Quote(path) + R"(,"note":)" + wanted + "}", nullptr)) {
            posted = wanted;
        } else {
            notes.Close();
        }
    };

    if (options.host.empty()) {
        note(kNoteNoHost);
        for (;;) {
            postNote();
            Sleep(kServerRetryMs);
        }
    }

    const std::string node = NodeId(options.topic);
    const std::string stateTopic = options.topic + "/state";
    const std::string availabilityTopic = options.topic + "/availability";
    Mqtt mqtt;
    ULONGLONG retryAt = 0;
    ULONGLONG retryMs = kRetryFirstMs;
    std::string discovered;  // The model and fields the sensors were last announced for; reset on each connection.
    bool cleared = false;    // With discovery off, the sensors of an earlier run were removed.
    std::string sentState;
    for (;;) {
        WaitForSingleObject(shared.changed, kLoopMs);
        const ULONGLONG now = GetTickCount64();
        std::string status;
        {
            std::lock_guard<std::mutex> lock(shared.mutex);
            status = shared.status;
        }
        if (!mqtt.IsOpen() && now >= retryAt) {
            note(kNoteConnecting);
            postNote();
            const Mqtt::Result result = mqtt.Connect(options, ClientId(node), availabilityTopic);
            if (result == Mqtt::Result::Ok && mqtt.Publish(availabilityTopic, kOnline, true)) {
                note(kNoteConnected);
                retryMs = kRetryFirstMs;
                discovered.clear();
                cleared = false;
                sentState.clear();
            } else {
                note(result == Mqtt::Result::BadLogin  ? kNoteBadLogin
                     : result == Mqtt::Result::Refused ? kNoteRefused
                     : result == Mqtt::Result::NoAnswer ? kNoteNoAnswer
                                                        : kNoteUnreachable);
                mqtt.Close();
                retryAt = now + retryMs;
                retryMs = std::min(retryMs * 2, kRetryLastMs);
            }
        }
        if (mqtt.IsOpen()) {
            bool ok = mqtt.Poll();
            const std::optional<JsonValue> json = ok && !status.empty() ? ParseJson(status) : std::nullopt;
            if (json && json->type == JsonValue::Type::Object) {
                if (options.discovery) {
                    std::string model;
                    if (const JsonValue* field = json->Find(L"model"); field && field->type == JsonValue::Type::String) {
                        model = Utf8(field->string);
                    }
                    std::string signature = model;
                    for (const Entity& entity : kEntities) {
                        signature += json->Find(entity.field) ? "|1" : "|0";
                    }
                    if (signature != discovered) {
                        for (const Entity& entity : kEntities) {
                            if (json->Find(entity.field)) {
                                ok = ok && mqtt.Publish(options.discoveryPrefix + "/" + entity.component + "/" + node +
                                                            "/" + entity.object + "/config",
                                                        EntityConfig(entity, options, node, model), true);
                            }
                        }
                        discovered = signature;
                    }
                } else if (!cleared) {
                    for (const Entity& entity : kEntities) {
                        ok = ok && mqtt.Publish(options.discoveryPrefix + "/" + entity.component + "/" + node + "/" +
                                                    entity.object + "/config",
                                                {}, true);
                    }
                    cleared = true;
                }
                const std::string state = WithoutVersion(status);
                if (ok && state != sentState) {
                    ok = mqtt.Publish(stateTopic, state, true);
                    sentState = state;
                }
            }
            // The clock again: the publishes above came after now.
            if (ok && GetTickCount64() - mqtt.LastSent() >= kPingMs) {
                ok = mqtt.Ping();
            }
            if (!ok) {
                mqtt.Close();
                note(kNoteConnecting);
                retryAt = now + kRetryFirstMs;
            }
        }
        postNote();
    }
}

}  // namespace

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
    int count = 0;
    wchar_t** args = CommandLineToArgvW(GetCommandLineW(), &count);
    std::map<std::wstring, std::wstring> values = Defaults();
    std::wstring address;
    bool given = false;
    for (int i = 1; i < count; ++i) {
        const std::wstring arg = args[i];
        const bool hasValue = i + 1 < count;
        if (arg == L"--openchatmix-options" && hasValue) {
            DecodeOptions(args[++i], values);
            given = true;
        } else if (arg == L"--openchatmix-server" && hasValue) {
            address = args[++i];
        }
    }
    LocalFree(args);
    if (!given && !StartedByOpenChatMix()) {
        const bool ukrainian = PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_UKRAINIAN;
        MessageBoxW(nullptr,
                    ukrainian ? L"OpenChatMix MQTT є доповненням для OpenChatMix.\n\nДодайте його в OpenChatMix: "
                                L"Налаштування → Сторонні доповнення → Додати, і вкажіть там адресу MQTT-брокера. Тоді "
                                L"OpenChatMix сам запускатиме його, поки SteelSeries GG закритий."
                              : L"OpenChatMix MQTT is an add-on for OpenChatMix.\n\nAdd it in OpenChatMix: Settings → "
                                L"3rd party add-ons → Add, and enter your MQTT broker's address there. OpenChatMix then "
                                L"starts it while SteelSeries GG is closed.",
                    L"OpenChatMix MQTT", MB_ICONINFORMATION | MB_OK);
        return 0;
    }
    WSADATA data{};
    if (WSAStartup(MAKEWORD(2, 2), &data) != 0) {
        return 1;
    }
    return Run(MakeOptions(values), address);
}
