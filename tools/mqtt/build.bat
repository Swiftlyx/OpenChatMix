@echo off
setlocal
rem Builds build\mqtt\OpenChatMix-MQTT.exe, the optional MQTT add-on: the headset's status for an MQTT broker such
rem as Home Assistant's. It is a program of its own, attached to each release.
cd /d "%~dp0..\.."

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (
    echo vswhere.exe not found. Install Visual Studio Build Tools with the C++ workload.
    exit /b 1
)
for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSDIR=%%i"
if not defined VSDIR (
    echo MSVC x64 toolset not found.
    exit /b 1
)
set "PATH=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer;%PATH%"
call "%VSDIR%\VC\Auxiliary\Build\vcvars64.bat" >nul || exit /b 1

if not exist build\mqtt\obj mkdir build\mqtt\obj

pushd tools\mqtt
rc /nologo /fo ..\..\build\mqtt\mqtt.res mqtt.rc
set "RC_RESULT=%ERRORLEVEL%"
popd
if not "%RC_RESULT%"=="0" exit /b 1

cl /nologo /std:c++20 /O2 /MT /W4 /EHsc /utf-8 /permissive- /DUNICODE /D_UNICODE /DNOMINMAX ^
    /Fobuild\mqtt\obj\ /Febuild\mqtt\OpenChatMix-MQTT.exe tools\mqtt\*.cpp src\json.cpp build\mqtt\mqtt.res ^
    /link /SUBSYSTEM:WINDOWS /MANIFEST:NO /OPT:REF /OPT:ICF user32.lib shell32.lib winhttp.lib ws2_32.lib
if errorlevel 1 exit /b 1

echo Built build\mqtt\OpenChatMix-MQTT.exe
