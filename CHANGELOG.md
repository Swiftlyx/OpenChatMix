# Changelog

## 4.2.6 — 2027-01-02

- Arctis Nova 7X (`22A5`) and the other headsets with the Nova 7 Gen 2 firmware: the ChatMix dial no longer stops working
  after a while. One dial event from the headset ended the polling of its status for good, but the Nova 7X sends these
  events only now and then, so the dial was read once in 30 seconds from then on. The polling now goes on. Found and
  explained by [@SickleSako](https://github.com/SickleSako) in [#31](https://github.com/Swiftlyx/OpenChatMix/issues/31).
- Arctis Nova 7, Arctis 7+ and the other headsets whose status is polled: a change in the *Headset* tab is saved to the
  settings file a second later again, not only when OpenChatMix closes or the headset is unplugged. Each answer with the
  same battery level put the saving off; now it also leaves the panel and the tray icon alone.
- Arctis Nova 5 and 5X: the dial is read from the status only, as the order of game and chat in the dial event is not
  known there.
- Arctis Pro Wireless: the settings of DTS below *Surround sound* are no longer experimental:
  [@Lasfecas](https://github.com/Lasfecas) confirmed in [#30](https://github.com/Swiftlyx/OpenChatMix/issues/30) that
  they change the sound. Only between the three surround profiles, which are for 5.1 and 7.1 sound, no difference has
  been heard yet.

## 4.2.5 — 2026-12-30

- Arctis Pro Wireless: the settings of DTS below *Surround sound*: the surround profile (Studio, Game, Cinema), the
  stereo profile (default, small room, large room), and the bass and dialogue enhancement (off, low, high), with the
  same values as in SteelSeries GG. They go through GG's own helper program, so GG must be installed but can stay
  closed, and show only where Windows has the DTS effect. They cannot be read back, so nothing is selected and GG's
  choice stays until you choose here. Experimental, not tried on the headset yet.
- Arctis Pro Wireless: *Game of Life* still blocked the base station's knob and buttons in 4.2.4, as 0.6 seconds between
  pictures is too short. *Clock*, *Game of Life* and the idle screens of add-ons now change at most once a second there,
  the pace of *Screen off* and a still image, during which they work.
- Arctis Pro Wireless: turning DTS on with *Surround sound* while it is off in SteelSeries GG is no longer experimental:
  [@Lasfecas](https://github.com/Lasfecas) confirmed in [#30](https://github.com/Swiftlyx/OpenChatMix/issues/30) that it
  works, also with GG closed.

## 4.2.4 — 2026-12-30

- Arctis Pro Wireless: *Surround sound* can turn DTS on while it is off in SteelSeries GG, which until now changed
  nothing in the sound. It sets the mode of the DTS effect through GG's own helper program, so GG must be installed but
  can stay closed. Experimental, not tried on the headset yet.
- Arctis Pro Wireless: *Surround sound* shows on only while the DTS effect is on in Windows too, not by the base
  station's icon alone. [@Lasfecas](https://github.com/Lasfecas) confirmed in
  [#30](https://github.com/Swiftlyx/OpenChatMix/issues/30) that the switch changes the sound with DTS on in GG, also
  after a restart without GG.
- Arctis Pro Wireless: the base station's knob and buttons work during *Game of Life* and the idle screens of add-ons
  such as the Info Screen too. The base station ignores them while pictures come quickly, so these now come at least
  0.6 seconds apart; Lasfecas's captures and video showed how far apart is enough. *Stars*, fast GIFs and the visualizer
  stay smooth and still block them, which their hints now tell. The headset's own controls always work.
- Arctis Pro Wireless: pictures on the base station's screen are no longer experimental, and the hints of the screensaver
  and the visualizer no longer promise that its knob brings the usual screen back.
- Arctis Pro Wireless: the hint under *After the timeout* tells that sound does not hold back the base station's own
  screensaver.
- Turning on *Keep on while sound plays* starts the delay of the screensaver over. It could start at once, when the last
  use of the headset lay further back than the delay.

## 4.2.3 — 2026-12-28

- Arctis Pro Wireless: after a screensaver or the visualizer, the base station's own screen could stay moved down, with
  its bottom at the top, until the station was unplugged. OpenChatMix now pauses before it gives the screen back, as
  SteelSeries GG does. Found with [@Lasfecas](https://github.com/Lasfecas)'s videos in
  [#30](https://github.com/Swiftlyx/OpenChatMix/issues/30).
- Arctis Pro Wireless: pictures on the screen no longer sit one column too far to the left.
- Arctis Pro Wireless: the Entertainment and Music presets show their curves, and the auto power-off and surround sound
  settings show what the base station has.
- **Arctis Pro Wireless: *Surround sound* changes the sound.** The base station only lights its icon; the sound is a DTS
  effect that SteelSeries GG installs in Windows. The switch now turns that effect on and off too, with GG closed. Not
  tried on the headset yet.
- Arctis Pro Wireless: a hint under *After the timeout* tells how the base station's own screensaver and OpenChatMix's
  get along.
- Info Screen: the settings tell right at *CPU temperature* what it needs: PawnIO, and OpenChatMix run as administrator.
  Marking `OpenChatMix.exe` alone is enough, as the add-on gets its rights.
- The equalizer's icon has upright sliders.

## 4.2.2 — 2026-12-27

- App sound in the microphone: *Volume for others* now goes up to 200%, for apps that are too quiet for the others. A
  limiter of its own keeps a loud app from distorting.

## 4.2.1 — 2026-12-26

- The microphone's equalizer no longer has Smart Volume, which did much the same as the microphone's compressor. If you
  used it there, choose *Settings → Microphone → Compressor → Strong* instead. Game, Chat, Media and Aux keep it.

## 4.2.0 — 2026-12-26

- **Nine more languages**: Chinese (Simplified), French, Italian, Japanese, Korean, Polish, Portuguese (Brazil), Russian
  and Spanish, thirteen in all, in the app and in both add-ons (*Settings → General → Language*). Corrections from
  native speakers are welcome.
- **An app's sound in the microphone.** *Settings → Microphone → Add an app's sound* lets others hear one app, such as a
  music player, together with your voice. It joins after the effects, so noise suppression leaves it alone, has a volume
  of its own for others and can get quieter while you speak. A hotkey and a quick action turn it on and off. It needs the
  microphone processing and Windows 10 version 2004 or later.
- **Arctis Pro Wireless: pictures on the base station's screen** (experimental). The screensavers, the visualizer and the
  add-ons (Discord messages, the current track, weather and the PC's figures) now show on its 128×48 screen too, drawn
  the way SteelSeries GG does it in [@Lasfecas](https://github.com/Lasfecas)'s USB captures in
  [#30](https://github.com/Swiftlyx/OpenChatMix/issues/30).
- Arctis Pro Wireless: its equalizer and settings are no longer experimental, as they work on @Lasfecas's headset. Only
  the surround sound switch does not change the sound yet.
- Two hints were cut off: how an add-on starts, in the window, and the sidetone of the Nova Elite's built-in microphone,
  in Ukrainian.
- **DeepFilterNet no longer makes the microphone cut out.** A quiet voice, under about -50 dBFS as headset microphones
  often give it, passed for noise and vanished, sometimes for seconds. OpenChatMix now raises it to the level the model
  knows and takes the gain back after it, so the volume stays the same.
- **DeepFilterNet no longer mutes held sounds.** It got used to a vowel or a note held for more than a second or two and
  took it for steady noise. OpenChatMix now follows the pitch of the voice and brings back what gets lost, on the
  microphone and on Chat. The built-in noise suppression, which lost some hums and high notes the same way, has this
  too. A loud whine at the microphone, such as a vacuum cleaner's, can come through more than before.
- **DeepFilterNet lets whispers through.** It took most of a whisper for noise. OpenChatMix now runs RNNoise beside it,
  which tells whispers from breath, typing and fans, and takes a lost whisper from there. This works on the microphone
  and on Chat. Breath and knocks close to the microphone may be a little easier to hear than before.
- DeepFilterNet: clear speech comes through much closer to the original. The part of the model that restores the voice
  was left out whenever speech was clear, and distorted it on its return; now it always runs, as in DeepFilterNet's own
  plugin. The same goes for the voices on Chat.
- **A plugin that is switched off frees its memory.** It used to stay loaded, hundreds of megabytes for some, and was
  loaded at the start as well. Now it closes with its settings saved, and loads again when you switch it on.
- DeepFilterNet's delay is shown as it is: about 30 ms on the microphone and 40 ms on Chat, 10 ms more than was said.

## 4.1.1 — 2026-12-25

- **Arctis Pro Wireless: the rest of its settings** (experimental). The *Headset* tab has the mute LED brightness, the
  volume limiter, the base station's screen (brightness, timeout and what follows it: dim, off or its screensaver),
  auto power-off up to 120 minutes, and Bluetooth (on with the headset, −12 dB or mute for the game during a call). The
  battery charging in the base station shows beside the headset's.
- Arctis Pro Wireless: the settings are read from the base station when it connects, after a change and every 30
  seconds, so changes made in its own menu show too: the equalizer, sidetone, the mute LED and the screen. *Balanced*,
  *Immersion*, *Performance* and *Voice* show their curves.
- All of this follows SteelSeries GG's own packets, from [@Lasfecas](https://github.com/Lasfecas)'s 56 USB captures in
  [#30](https://github.com/Swiftlyx/OpenChatMix/issues/30).
- Arctis Pro Wireless: a surround sound switch, to find out what DTS Headphone:X does without GG. GG sends the base
  station only whether it is on; its profiles and enhancements never leave the computer, and the base station takes
  stereo at most, so most of it, or all, is likely GG's own processing.

## 4.1.0 — 2026-12-24

- **Arctis Pro Wireless: the headset's own equalizer** (experimental). The *Headset* tab has the base station's six
  presets (Balanced, Immersion, Performance, Entertainment, Music and Voice) and a custom curve of its five bands, 100,
  300, 900, 2500 and 8000 Hz, ±12 dB in steps of 2 dB, as in SteelSeries GG. App profiles can switch it too. The
  commands are the ones GG sends, from [@Lasfecas](https://github.com/Lasfecas)'s USB captures in
  [#30](https://github.com/Swiftlyx/OpenChatMix/issues/30). What the presets sound like is not known, so they show no
  curve.

## 4.0.0 — 2026-12-18

- **Window mode.** Besides the tray panel, OpenChatMix opens as a regular window that can be moved, resized,
  snapped and maximized, with a Material 3 frame of its own: a navigation rail at the left (*Mixer*, *Equalizer*,
  *Headset*, *Settings*, and *Panel* at the bottom to go back to the tray panel) and, on every tab, a top bar with
  the headset's status and battery. The window shows on the taskbar and in Alt + Tab; *Minimize* keeps it there,
  *Close* hides it into the tray, and it opens again where it was, maximized or not, on the same monitor, or on the
  main one when that monitor is gone. It is at least 720 × 640; on a screen too low for that, it scales down as a
  whole, as the panel does.
- **Panel or window.** The button beside the pin opens the window from the panel's *Mixer* and *Settings* tabs (the
  other tabs keep that room for the equalizer's channels and the headset's name); *Panel* on the rail goes back, and
  the tray menu opens whichever of the two a click on the icon does not. Either way the open tab stays. *Settings → General → Open from
  the tray* chooses what a click on the tray icon opens: the one used last (the default), the panel or the window.
- **Pages for a wide screen.** In the window, the settings pages, the *Headset* tab and the add-ons' pages lay their
  sections out in two or three columns, each starting under a title. *Settings → Devices* shows the output devices
  and the microphones side by side, and an app profile its balance beside its equalizers.
- **Equalizer in the window**: a large graph, marked finely from 10 Hz to 20 kHz (the bands still start at 20 Hz),
  with the band editor, the effects and the plugins in columns under it, so a channel fits on the screen without
  scrolling.
- **Mixer in the window**: the groups form a grid of cards when there is room, and a column at the right holds quick
  actions, the switches of the settings pages that differ from a fresh start or the ones picked with the pencil
  beside its title, then the microphone's processing with the microphone it takes and the devices in use, each a
  click away from its page. *Settings → Appearance → Window* turns the column off, leaving ChatMix and the groups.
- **Balance in OpenChatMix** (*Settings → Audio*, Arctis Pro Wireless, Arctis Pro + GameDAC and Arctis 5): their
  ChatMix dial mixes Game and Chat in the headset, but OpenChatMix cannot read where it stands. With this on, the
  slider, the hotkeys and the mouse wheel balance Game and Chat in OpenChatMix as on other headphones, with the dial
  left in the middle. Asked for by [@PhilHM07](https://github.com/PhilHM07) in
  [#30](https://github.com/Swiftlyx/OpenChatMix/issues/30).
- **The tray icon can go**: *Settings → Appearance → Tray icon → Show in the tray*. Without it OpenChatMix keeps
  working, hotkeys and popups included, and starting it again opens it.
- Starting OpenChatMix a second time opens the running one also when that one runs as administrator, as through the
  sign-in task, and the new start does not. Windows dropped the message between them before.
- Dragging a slider or an equalizer band no longer stutters when OpenChatMix starts with Windows through the sign-in
  task: each change asked the Task Scheduler whether it does, which takes tens of milliseconds. The answer is now
  kept, and asked again when it changes or the tray menu opens.
- Menus with checkmarks mark the chosen entries with the checkmark alone, and *Settings* ends with a link to support
  the project on [Ko-fi](https://ko-fi.com/swiftlyx).
- The preview build lays the window out as at another display scale with `--dpi N` (120 = 125%, 144 = 150%), small
  screens included.

## 3.3.0 — 2026-12-17

- The icon at the top of the panel follows the tray icon: its bars turn into the same mark at the even balance and
  back. *Settings → Appearance → Panel icon* can give it a mark of its own instead.
- With the battery as that mark, the panel shows the battery the way Android 16 draws it in the status bar: the
  charge as digits inside, in Android's own digit outlines, green while charging, red at 20% or less, and the bolt
  in place of the terminal. The battery beside the name gives way to it. Its colors can follow the theme instead.
- Arctis Nova 3P Wireless: separate equalizers for 2.4 GHz and Bluetooth, the Extended Range mode, the microphone,
  limiter and power settings read back from the headset, changes made in the Arctis Companion app, and the audio
  source after a Quick-Switch. Its hardware microphone switch shows as muted or not on the *Headset* tab and the
  tray card. By [@kasnder](https://github.com/kasnder) in [#28](https://github.com/Swiftlyx/OpenChatMix/pull/28) and
  [#29](https://github.com/Swiftlyx/OpenChatMix/pull/29).
- Arctis Pro Wireless, Arctis Pro + GameDAC and Arctis 5: while the sound plays on the headset, the *Mixer* card
  says that its ChatMix dial sets the balance, in place of a slider that did nothing there. Asked about by
  [@PhilHM07](https://github.com/PhilHM07) in [#30](https://github.com/Swiftlyx/OpenChatMix/issues/30).

## 3.2.1 — 2026-12-13

- Right-to-left Windows, such as Hebrew or Arabic: the tray card shows above the tray icon instead of on the other
  side of the screen, and the panel opens in the corner on the tray's side. Windows reports the icon's place
  mirrored on such a taskbar, and OpenChatMix now flips it back. Reported by
  [@SegaliJuniorThe3rd](https://github.com/SegaliJuniorThe3rd) in
  [#27](https://github.com/Swiftlyx/OpenChatMix/issues/27).

## 3.2.0 — 2026-12-07

- **MQTT add-on** (optional): `OpenChatMix-MQTT.exe`, a separate download, sends the headset's battery, the spare
  battery, charging, the connection, noise control and Bluetooth to an MQTT broker, and Home Assistant finds them as
  sensors of one device through MQTT discovery. It only sends, speaks plain MQTT 3.1.1 and needs no headset display;
  the line under its name in *Settings → 3rd party add-ons* says whether it reached the broker. Asked for by
  [@Levtos-Acc](https://github.com/Levtos-Acc) in [#25](https://github.com/Swiftlyx/OpenChatMix/issues/25).
- Add-ons: OpenChatMix gives its own add-ons the headset's status and lets them set the line under their name in the
  list. An add-on that draws nothing runs without a headset display, and a password in its settings shows as dots
  and is kept encrypted for the Windows user.

## 3.1.1 — 2026-12-02

- **Arctis Pro + GameDAC** (the first-generation GameDAC, `1280`, sound `1282`): commands of its own instead of the
  Arctis 7's, which it does not take. Sidetone, gain, surround sound, the line out, the screen's brightness and
  dimming, the ten-band equalizer with its presets and a color for each light (earcups, microphone, muted
  microphone) work both ways, so a change made on the GameDAC shows in OpenChatMix too. The dial mixes Game and Chat
  in the GameDAC, and OpenChatMix gives them its two devices. Contributed by [@Omjihn](https://github.com/Omjihn) in
  [#21](https://github.com/Swiftlyx/OpenChatMix/pull/21).
- German: clearer wording and the same terms throughout, such as "Hotkeys" and "Display" for the headset's screen,
  also in the Info Screen add-on's settings. Reviewed by [@chlctt](https://github.com/chlctt) in
  [#23](https://github.com/Swiftlyx/OpenChatMix/pull/23).

## 3.1.0 — 2026-12-02

- German: the interface addresses you with "du" instead of "Sie", and most hints are worded neutrally, as is usual
  in German software; the Info Screen add-on's settings too. Suggested by [@chlctt](https://github.com/chlctt) in
  [#19](https://github.com/Swiftlyx/OpenChatMix/issues/19).

## 3.0.9 — 2026-12-02

- **German interface**: *Settings → General → Language → Deutsch*, also for the settings of the Info Screen add-on.
  The translation is machine-assisted and waits for a German speaker's review. Asked for by
  [@chlctt](https://github.com/chlctt) in [#19](https://github.com/Swiftlyx/OpenChatMix/issues/19).

## 3.0.8 — 2026-12-02

- **Volume hotkeys** (optional): *Settings → Hotkeys → Volume* has Game, Chat, Media, Aux and the microphone louder
  and quieter, 5% a press, with the volume in the popup. The group ones move the group's slider on the mixer; Media
  and Aux show up while their group is in use. The microphone ones change the microphone in use, the one the
  microphone processing records or the Windows default microphone, never a virtual cable. A Stream Deck + dial sends
  them with its Hotkey action. Asked for by [@brendonscript](https://github.com/brendonscript) in
  [#22](https://github.com/Swiftlyx/OpenChatMix/issues/22).
- **Keep levels** in the microphone processing (before: *Keep levels at 100%*) holds the microphone at the level its
  volume hotkeys set, 100% until they set another, and both ends of the cable at 100% as before.

## 3.0.7 — 2026-11-24

- **Updates in a protected folder**: when OpenChatMix sits in a folder only administrators may write to, such as
  Program Files or the root of the Windows drive, *Install* asks Windows for permission and puts the new version in
  place. Before, the update failed there. OpenChatMix checks the download against the release's `SHA256SUMS.txt` as
  before, and the part that runs as administrator checks it once more before it writes. Reported by
  [@Lasfecas](https://github.com/Lasfecas) in [#18](https://github.com/Swiftlyx/OpenChatMix/issues/18).
- **Device priority**: when Windows or a device's driver makes a device the default as it connects, while a device
  placed above it in the list plays, the sound goes back to that device; the microphones work the same way. Before,
  OpenChatMix kept the switch as if you had picked the device. Devices the list does not place yet keep the switch.
  Reported by [@JacobBrown4](https://github.com/JacobBrown4), who found the cause in the source, in
  [#20](https://github.com/Swiftlyx/OpenChatMix/issues/20).

## 3.0.6 — 2026-11-21

- Arctis Pro Wireless: OpenChatMix finds the headset's Game and Chat devices. The base station is two USB devices,
  `1290` for its commands and `1294` for its sound, and OpenChatMix looked for Game and Chat only on the first. So
  it did not send the Chat group to the Chat device and balanced the sound itself, as on other headphones, while the
  base station's knob turned the chat down together with the game. Reported by
  [@Aude-Dog](https://github.com/Aude-Dog) in [#16](https://github.com/Swiftlyx/OpenChatMix/issues/16).

## 3.0.5 — 2026-11-21

- Equalizer frequencies from 1 kHz on show in kHz with the decimals they need, as GG shows them (15.35 kHz, where it
  used to show 15 kHz), and dragging a band or its − and + buttons move it in 10 Hz steps above 1 kHz, where it was
  100 Hz above 10 kHz. Typing an exact value worked before and still does. Asked about by
  [@Lasfecas](https://github.com/Lasfecas) in [#18](https://github.com/Swiftlyx/OpenChatMix/issues/18).
- Nova Elite: the hint for the single press of the headset's button says that a press while ANC is on still turns it
  off. The headset reports that the same way as the base station's menu, so OpenChatMix cannot tell the two apart.

## 3.0.4 — 2026-11-20

- **Nova Elite: what a single press of the headset's button does** (experimental): a choice under *Noise control* on
  the *Headset* tab. The headset's own single press turns ANC on and off; OpenChatMix can turn transparency on and
  off instead, or keep the mode as it was. It tells the press apart from the base station's menu by the ANC level
  the headset reports just before the mode, and switches the mode right after the headset does, so ANC still turns
  on for a moment, and only while OpenChatMix runs. A double press and the menu work as before. Asked for by
  [@Lasfecas](https://github.com/Lasfecas) in [#18](https://github.com/Swiftlyx/OpenChatMix/issues/18), with the
  captures it is built on.

## 3.0.3 — 2026-11-10

- **Keep on while sound plays** (Nova Pro): a switch under the screensaver's *Start after* on the *Headset* tab.
  When it is on, sound no longer counts toward the delay: the screensaver, or an add-on's idle screen such as the
  Info Screen in its place, starts after the chosen delay while a game or music plays too, so the GameDAC's OLED is
  not left on one screen for hours. Turning the knob or a change in OpenChatMix shows the usual screen until the
  delay passes again, and the visualizer, when it is on, still shows first while something plays. Off by default.
  Contributed by [@CharlesMcquade](https://github.com/CharlesMcquade) in
  [#15](https://github.com/Swiftlyx/OpenChatMix/pull/15).
- The Nova 7 Gen 2 protocol's equalizer (Nova 7 `22A1`, Nova 7 Gen 2 `227E`, the Gen 2 7X and 7P models) sends the
  filter frequencies little-endian, the order [@zer0ed](https://github.com/zer0ed) confirmed by ear on both headsets
  in [#7](https://github.com/Swiftlyx/OpenChatMix/issues/7). Until now most bands landed far above what anyone can
  hear, so presets such as Bass Boost did not sound as they should. The equalizer is no longer marked experimental,
  and the `Nova7EqLittleEndian` test switch from 2.9.2 is gone. Filter types other than peaks are still sent as
  peaks.

## 3.0.2 — 2026-11-02

- The visualizer with *Music and video* follows only the apps that play: a voice in Discord, the game or a
  notification sound no longer gets into its bars. It listens to the processes of every app that tells Windows
  it plays (Windows 10 2004 and later); when none of them is found, to the Game device while virtual devices
  run, so Chat stays out, else to the headset as before. With *Any sound* it follows everything the headset
  plays, as before.

## 3.0.1 — 2026-11-02

- OpenChatMix run as administrator (for the Info Screen's PawnIO readings) starts with Windows again. Windows
  starts no program marked this way from its list of startup apps, so *Start with Windows* now goes through a
  Task Scheduler task, *OpenChatMix (user name)*, while OpenChatMix runs as administrator. The task starts it as
  soon as you sign in, without the delay Windows gives startup apps.
- While OpenChatMix runs as administrator, starting it again without those rights no longer starts a second copy.

## 3.0.0 — 2026-11-01

- **Info Screen add-on** (Nova Pro, optional): `OpenChatMix-InfoScreen.exe`, a separate download with each release,
  shows what plays, the weather and the PC's figures on one GameDAC screen while the headset is idle: the track,
  CPU and GPU temperature and load, memory in use (GB, % or both), fan speeds in %, RPM or RPM with % in brackets,
  and the weather from Open-Meteo. Each item turns on and off on its own; the figures are labelled CPU:, GPU:, RAM:
  and FAN1: or with icons, a fan's icon turning while it spins; the fans to show are ticked in a list; the place is
  searched for and picked by its region; and the picture keeps drifting by a few pixels against burn-in. Without the
  track or the weather more figures fit. Add it under *Settings* → *3rd party add-ons*. GPU figures come from
  Windows (NVML only where Windows tells nothing); the CPU temperature and the case fans from HWiNFO or
  LibreHardwareMonitor while they run, else through PawnIO when it is installed and the add-on runs as administrator
  (AMD Ryzen and Intel temperature, the fans of Nuvoton chips), with no driver of its own.
- An add-on can have a screen for idle times: it shows in the screensaver's place, after the same delay, and while
  music plays in the visualizer's place when the visualizer is off. When the music ends it comes back at once. The
  screensaver's delay now shows on the *Headset* tab whenever such an add-on runs, also with no animation chosen.
- Add-ons can send whole 128×64 bitmaps (GameSense image frames), and a program can describe its settings, which
  then show on its page under *3rd party add-ons* (switches, choices, lists of checkmarks, text and searches) and are
  passed to it when it starts; it starts again when they change.
- The log tells more for when the GameDAC's sound stops until its knob is turned: GameDAC events it does not know,
  how long each takeover of the screen took and its slow or failed updates, and a playback device that takes no
  audio for half a second or longer.

## 2.9.4 — 2026-10-29

- The exported settings ZIP shows the time as hours and minutes, for example
  `OpenChatMix settings 2026-10-29 01-07.zip`, instead of `010712`.

## 2.9.3 — 2026-10-29

- Settings backups: the exported ZIP is named with the time as well as the date, so several backups made on one
  day no longer replace each other. *Export* and *Import* open the `Backups` folder of the settings, where the copy
  made before an import already goes (`%APPDATA%\OpenChatMix\Backups`, or next to `OpenChatMix.exe` when the
  settings are kept there), until you pick another folder; after that they open the folder you used last for
  settings. Asked for by [@HaYToKoRaZ](https://github.com/HaYToKoRaZ) in
  [#14](https://github.com/Swiftlyx/OpenChatMix/issues/14).

## 2.9.2 — 2026-10-28

- The panel no longer holds back the mouse wheel, clicks and keys while it animates. When a frame took longer than
  one refresh of the monitor (a slower computer, a 144 or 240 Hz screen), the next frame was already waiting when it
  ended, and Windows hands out such messages before input, so a scroll or the save countdown kept everything else
  waiting until it was over. Reported by [@zer0ed](https://github.com/zer0ed) in
  [#7](https://github.com/Swiftlyx/OpenChatMix/issues/7).
- Scrolling with a touchpad or a mouse wheel that spins freely or scrolls smoothly follows every movement now,
  instead of waiting for a whole notch and then gliding a full row.
- A test switch for the Nova 7 Gen 2 protocol's equalizer (Nova 7 `22A1`, Nova 7 Gen 2 `227E`, the Gen 2 7X and 7P
  models): `Nova7EqLittleEndian=1` under `[ChatMix]` in `OpenChatMix.ini` sends the filter frequencies
  little-endian instead of big-endian, so the two byte orders can be compared by ear. The log says when it is on.
  Asked for by [@zer0ed](https://github.com/zer0ed) in [#7](https://github.com/Swiftlyx/OpenChatMix/issues/7).

## 2.9.1 — 2026-10-28

- **Each channel can have devices of its own, in an order.** Turn off *Same as the output* on a channel's *Plays on*
  page (*Settings → Audio*, Game, Chat, Media or Aux), and it gets a list like the one in *Settings → Devices*: it
  plays on the first device there that is connected and switched on, moves to the next one when that device
  disconnects or its headset turns off, and comes back when it returns. Click a device to put it first, drag it to
  another place, and ⦸ keeps the channel off a device. Devices the list does not order follow the order of *Devices*,
  and with none of its devices left the channel plays on the output. Without virtual devices, each group's device
  works the same way, with the Windows default in place of the output. A device chosen in an earlier version becomes
  the first of the channel's list. Follows [#13](https://github.com/Swiftlyx/OpenChatMix/issues/13) by
  [@HaYToKoRaZ](https://github.com/HaYToKoRaZ).
- Fixed (experimental): on the Arctis 7 and Arctis 1 Wireless, *Reset* and *Flat* on the equalizer could knock out
  the dongle until it was plugged in again. For a band at 0 dB the app now sends only the command that turns the band
  off, as SteelSeries' own code does, instead of also writing a filter that changes nothing. Reported by
  [@HaYToKoRaZ](https://github.com/HaYToKoRaZ) in [#13](https://github.com/Swiftlyx/OpenChatMix/issues/13).
- The Arctis 7's *Earcup lights* switch is now *Blink the dongle's light while the headset is off*: SteelSeries'
  description and Engine show that this is what the command does.
- The READMEs start with a list of contents, fold their long sections away until opened, and link every project
  they mention.

## 2.9.0 — 2026-10-28

- More SteelSeries headsets, all experimental, from the sources the app already follows (HeadsetControl, where it
  has a model, otherwise SteelSeries' own descriptions as Linux-Arctis-Manager carries them):
  - **Arctis Nova 7P** and **7P Gen 2** (`220A`, `22A7`, `2298`): as the Nova 7 and Nova 7 Gen 2, without the
    sidetone; their dial sets the sidetone in the headset, so the app sets the balance.
  - **Arctis Nova 3P / 3X Wireless** (`2269`, `226D`): the battery, the parametric equalizer, microphone volume,
    sidetone, volume limiter and auto power-off.
  - **Arctis Nova 4 / 4X** (`12F2`, `12F6`): the battery, the dial, the equalizer, microphone volume, sidetone, the
    mute light, volume limiter and auto power-off.
  - **Arctis Nova 3**, wired (`12EC`): the six-band equalizer, microphone volume, sidetone and the mute light,
    through feature reports.
  - **Arctis GameBuds / GameBuds X** (`230A`, `2317`): the battery of the buds out of the case, microphone volume,
    sidetone, noise control, volume limiter, in-ear detection and the parametric equalizer (peaks only for now).
  - **Arctis 5** of 2017 and 2019 and its editions (`1250`, `12AA`, `1251`, `12A8`): the five-band equalizer of its
    chip, which the app works out as SteelSeries' own code does (only while the app runs), and sidetone; its dial
    mixes Game and Chat in the headset.
  - **Arctis Nova Pro Omni** (`2290`), with the Nova Elite's protocol; and the new IDs of known models: Nova Pro
    Wired v2 (`12FA`), Nova Pro Wireless X white (`225D`), Nova 5 (`2232`), Arctis 1 Wireless Cyberpunk 2077
    (`12D0`, `12D2`).
- The Nova 5 / 5X get the parametric equalizer HeadsetControl sends them (experimental).
- The Arctis 9 gets surround sound, the choice of its five equalizer presets (numbered, as no source names them)
  and its Bluetooth settings (with the headset, during calls), from SteelSeries' description.
- The GameBuds' charging case (`230C`, `231A`) is read beside the GameBuds: its battery shows where a base station
  shows its spare one, as *case*. It is not taken for a headset.
- Both READMEs list what data from which headsets would make their support complete, with how to capture it, and
  say plainly in the disclaimer that the app comes without warranty and experimental features should be tried at a
  low volume first.
- Headsets without a dial are no longer asked for their status ten times a second, only every 5 seconds.
- Where a description gives no interface number for sure, the app takes the command collection on another
  interface of the headset.

## 2.8.5 — 2026-10-28

- Fixed: on the Nova 7 Gen 2 (`22A1`, `227E`), *Bass Boost* and *Smiley* turned the sound into a loud
  high-pitched whistle, and so did some filter types on some bands of a custom curve. The headset plays peaks
  right but not every shelf and pass, so it now gets peaks only: the built-in presets are sent as peaks, as before
  2.5.6, the *Type* choice is gone from its band editor, and shelves and passes of game presets, preset files and
  saved filters become peaks. The Nova Elite keeps every type. Reported by [@zer0ed](https://github.com/zer0ed) in
  [#7](https://github.com/Swiftlyx/OpenChatMix/issues/7).
- Fixed: the panel became sluggish while a headset save counted down or *Done* faded (Nova 7 Gen 2), as it redrew
  the whole page at the display's refresh rate; they are now drawn about 15 times a second. Reported by
  [@zer0ed](https://github.com/zer0ed) in [#7](https://github.com/Swiftlyx/OpenChatMix/issues/7).
- The equalizer of the Arctis 7 (2017, 2019) and Arctis 1 Wireless (experimental): the six bands SteelSeries
  Engine had (64 Hz to 11 kHz, ±12 dB), in the sound chip of the dongle. OpenChatMix computes each band's filter
  and writes it there, as Engine did; the chip keeps nothing, so the equalizer plays only while the app runs, and it
  is set again whenever the headset connects or turns on. Nothing is sent before you change it. From SteelSeries'
  own description of the chip, as Linux-Arctis-Manager carries it; not yet tried on a headset.
- From the same description: the microphone volume and the mute light (steady or breathing) on the Arctis 7, the
  microphone volume on the Arctis 1 Wireless.
- The Arctis 7 of 2017 is asked whether the headset is on, as the 2019 model is (`03` on, `01` off): SteelSeries
  describes both the same way. Until its dongle answers, two 0% battery replies in a row still count as off.

## 2.8.4 — 2026-10-28

- The original Arctis 7 (2017) counts as switched off when its dongle reports 0% twice in a row: it has no other
  way to tell, and its dongle stays plugged in. Device and microphone priority then move to the next device, and
  the first real battery reading counts as on again. Both Arctis 7 models are now asked for their battery and power
  state every 5 seconds instead of 30, so the sound follows within seconds. The 2017 model is also asked the 2019
  model's power-state query, only so that a log shows whether it answers. Suggested by
  [@HaYToKoRaZ](https://github.com/HaYToKoRaZ) in [#13](https://github.com/Swiftlyx/OpenChatMix/issues/13).

## 2.8.3 — 2026-10-28

- App profiles keep presets per device. A *Device* field above a profile's equalizers chooses *All devices* or one
  of the headsets and speakers the app has seen; a device starts with the settings for all devices, and the first
  change gives it its own (*Use the settings for all devices* drops them). While the game runs, switching to another
  device puts on that device's Game, Chat, Media and Aux presets, and a SteelSeries headset gets its own headset
  equalizer preset, also when it connects after the game started.
- Fixed: after a game whose profile sets the headset equalizer, a different SteelSeries headset connected in the
  meantime got the preset the first one had before the game. Each headset now gets back its own, and one that is
  not connected when the game exits gets it back when it connects again.

## 2.8.2 — 2026-10-28

- *Settings → General → Let the computer sleep* (off by default). Windows stays awake while an audio stream is open,
  and virtual device mode and the microphone processing keep theirs open all the time. With the setting on, the
  bridges close their streams a minute after no app plays into the virtual devices, and the microphone processing a
  minute after no app records the cable (unless it is listened to); the next app that plays or records opens them
  again, with the levels, equalizers and plugins still loaded. The panel shows the pause in the mode's status and on
  the *Microphone* page.

## 2.8.1 — 2026-10-28

- Two pairs of headphones at once: with Bluetooth headphones connected beside the headset (or beside other
  headphones in use), the *Mixer* tab shows both, each on a line of its own with its connection and battery, and a
  lit dot marks the one the sound plays on. The tray card lists both. Before, the battery of Bluetooth headphones
  showed only while no SteelSeries headset was connected. Follows [#13](https://github.com/Swiftlyx/OpenChatMix/issues/13) by [@HaYToKoRaZ](https://github.com/HaYToKoRaZ).
- Microphone priority. *Settings → Output devices* is now *Settings → Devices*, with a list for the output devices and
  one for the microphones. The microphones get the same order of preference, switching when one disconnects or a
  preferred one comes back (a switched-off wireless headset counts as disconnected) and *Never switch to*. The
  microphone switched to becomes the Windows default, unless a virtual cable is the default, and the input of the
  microphone processing when one is chosen there. The *Next microphone* hotkey follows this order. Follows
  [#13](https://github.com/Swiftlyx/OpenChatMix/issues/13) by [@HaYToKoRaZ](https://github.com/HaYToKoRaZ).
- ChatMix works on the output in use while a SteelSeries headset is connected, for example on Bluetooth headphones:
  their apps get the balance too. A headset that mixes by its own dial (Arctis 7, 9, Pro, Pro Wireless) turned the
  app's balance off as long as it was connected, even with the sound on other headphones; now that happens only
  while it plays. Elsewhere the app mixes, and a dial the headset reports (Arctis 7, 9, Pro) drives the balance. Reported by [@HaYToKoRaZ](https://github.com/HaYToKoRaZ) in
  [#13](https://github.com/Swiftlyx/OpenChatMix/issues/13).

## 2.8.0 — 2026-10-27

- Each headset and microphone keeps its own sound settings. The equalizers and plugins of Game, Chat, Media and
  Aux belong to the headset or speakers they play on (the output of virtual device mode), and the noise
  suppression, equalizer, compressor, order and plugins of the microphone chain to the microphone. When another
  device takes over, its own settings come back, or none if it is new, and the plugins of the previous one close.
  The same headset in another USB port counts as the same one. The settings you have now stay with the devices in
  use. Follows [#13](https://github.com/Swiftlyx/OpenChatMix/issues/13) by [@HaYToKoRaZ](https://github.com/HaYToKoRaZ).
- The Arctis models from before the Nova (experimental), with what HeadsetControl and the Linux kernel's driver
  describe of them:
  - Arctis 7: sidetone and earcup lights; the 2019 model also tells whether the headset is on.
  - Arctis Pro and Arctis Pro + GameDAC: sidetone, lights and the dial, with Game and Chat on their own devices as
    on the Arctis 7.
  - Arctis 9: the battery and whether it charges, sidetone, auto power-off and the dial, with Game and Chat on its
    own devices.
  - Arctis Pro Wireless: the battery, whether the headset is on, sidetone and auto power-off; the base station's
    knob mixes Game and Chat itself.
  - Arctis 1 Wireless, Arctis 1 Xbox, Arctis 7X and Arctis 7P: the battery, whether the headset is on, sidetone and
    auto power-off.

## 2.7.5 — 2026-10-27

- Arctis 7: virtual device mode no longer needs virtual cables for Game and Chat, as the headset has Game and
  Chat devices of its own. By default both channels play straight on them, mixed by the dial, while Media and
  Aux take cables of their own; a channel's page offers *Headset's own device* next to the cables. A channel
  with a cable gets the equalizer and plugins, one on the headset's own device plays without them. Follows
  [#9](https://github.com/Swiftlyx/OpenChatMix/issues/9) by [@HaYToKoRaZ](https://github.com/HaYToKoRaZ).

## 2.7.4 — 2026-10-27

- The mixer shows every group without scrolling: when they don't fit at full size, such as all four groups,
  they take compact rows, with the apps beside the group's name and the volume slider right below it. The
  window keeps its height; the virtual device mode card under the groups can still be scrolled to. Asked for
  by [@HaYToKoRaZ](https://github.com/HaYToKoRaZ) in [#12](https://github.com/Swiftlyx/OpenChatMix/issues/12).

## 2.7.3 — 2026-10-26

- Portable mode as a switch: *Settings → General → Keep settings next to the app* moves the settings, presets and
  plugin states next to OpenChatMix.exe, so they travel with it, and back to %APPDATA% when it is turned off;
  OpenChatMix restarts either way. A folder it cannot write to, such as Program Files, is reported and nothing
  changes. Asked for by [@HaYToKoRaZ](https://github.com/HaYToKoRaZ) in [#11](https://github.com/Swiftlyx/OpenChatMix/issues/11).

## 2.7.2 — 2026-10-26

- Arctis 7: without virtual devices, apps that already play move to its Game and Chat devices as soon as the
  headset connects, e.g. after SteelSeries GG lets it go, and back to the default device when it goes away.
  Until now they waited for the next app to start playing.

## 2.7.1 — 2026-10-26

- Arctis 7 of 2017 and 2019 (experimental). Its ChatMix dial mixes the headset's own Game and Chat devices, so
  OpenChatMix now sends Game apps to Arctis 7 Game and Chat apps to Arctis 7 Chat on its own, with or without
  virtual device mode, and adds no balance of its own on top. The mixer shows where the dial stands; the
  *Headset* tab shows the battery and sets the auto power-off. From HeadsetControl's description of the
  protocol; asked for by [@HaYToKoRaZ](https://github.com/HaYToKoRaZ) in [#9](https://github.com/Swiftlyx/OpenChatMix/issues/9).
- Turkish interface, translated with Claude Opus 5.5; asked for by [@HaYToKoRaZ](https://github.com/HaYToKoRaZ) in [#10](https://github.com/Swiftlyx/OpenChatMix/issues/10).
- Without virtual devices, back from a group's output picker returns to *Settings → Audio* instead of a channel
  page, and the group rows there show their icons.

## 2.7.0 — 2026-10-26

- Aux group: a second group like Media, as the Aux channel of SteelSeries Sonar, so the mixer can have all four
  of GG's channels. Its apps ignore ChatMix and get a volume slider and a level meter of their own; the group
  has its own switch in *Settings → Audio*. Without virtual devices OpenChatMix sets its apps' volume and the
  group can play on a device of its own; in virtual device mode it takes a virtual cable of its own, with its
  own equalizer (Sonar's Aux presets) and plugins. A mute hotkey and the Aux equalizer in app profiles come
  with it. Asked for by [@HaYToKoRaZ](https://github.com/HaYToKoRaZ) in
  [#8](https://github.com/Swiftlyx/OpenChatMix/issues/8).

## 2.6.2 — 2026-10-25

- Arctis Nova Elite: the microphone equalizer gets GG's other presets, Broadcast Low Pitch, Clarity Low Pitch
  and Less Nasal, and lists them in GG's order. From [@Lasfecas](https://github.com/Lasfecas)'s USB capture in [#6](https://github.com/Swiftlyx/OpenChatMix/issues/6); every preset matches
  what GG sends.
- Arctis Nova Elite: a custom microphone curve goes to the slot GG uses for it. Until now it took the slot of
  Clarity Low Pitch on the base station; choosing that preset again puts it back.
- The Elite's microphone equalizer works, as [@Lasfecas](https://github.com/Lasfecas) reports in [#6](https://github.com/Swiftlyx/OpenChatMix/issues/6), so it is no longer experimental.

## 2.6.1 — 2026-10-24

- *Equalizer* tab: when the page title does not fit beside the channel switch (in Ukrainian with three or four
  channels), the switch takes the whole row instead of covering the title.

## 2.6.0 — 2026-10-24

- Media group: a volume slider and a level meter on the *Mixer* tab, like Game and Chat.
- Undo for the equalizers: `Ctrl + Z` undoes a change on the *Equalizer* and *Headset* tabs, `Ctrl + Y` or
  `Ctrl + Shift + Z` redoes it, up to 100 steps. In a number field it undoes the typing first.
- Any app can leave its group, from Game too. The trash icon in *Game* leaves an app out of ChatMix: it keeps
  its own volume, belongs to no group and, in virtual device mode, plays past the virtual devices. *Add* in
  any group lists it as "out of ChatMix" and brings it back.
- The trash icon shows next to an app added by hand right away, not only after the panel opens again.
- Without virtual devices the Game, Chat and Media meters show only what their own apps play. Apps that
  record the headset's sound, such as OBS capturing desktop audio or Discord in a call, showed everything
  that played in their group's meter. The same mistake made ducking lower Game for any sound while Discord
  was in a call and kept GG's Discord screen up for music.
- `Ctrl + A` in a text field keeps the text selected, so typing replaces it.

## 2.5.8 — 2026-10-24

- Arctis Nova Elite: the microphone's own equalizer (experimental), the third choice of the switch above the
  equalizer on the *Headset* tab. It works in the headset itself, without a virtual cable or added latency:
  GG's Balanced, Broadcast High Pitch, Clarity High Pitch and Deep Voice presets, Flat and ten band sliders.
  From [@Lasfecas](https://github.com/Lasfecas)'s USB capture in [#6](https://github.com/Swiftlyx/OpenChatMix/issues/6); the presets match what GG sends.
- The Elite's Bluetooth equalizer works, as [@Lasfecas](https://github.com/Lasfecas) reports in [#6](https://github.com/Swiftlyx/OpenChatMix/issues/6).

## 2.5.7 — 2026-10-23

- Arctis Nova Elite: the equalizer of the sound over Bluetooth (experimental), with the SteelSeries presets and
  ten band sliders. A switch above the equalizer on the *Headset* tab chooses between it and the main one
  (*2.4 GHz*).
- Nova Elite and Nova 7 Gen 2: Bass Boost, Focus and Smiley go to the headset the way GG sends them, with
  shelves on the lowest and highest band; on the Elite with their names too. The Elite now gets notch filters
  as notches (in GG's DOOM: The Dark Ages, for one).
- The Focus preset had its 4 kHz, 8 kHz and 16 kHz bands wrong; it now matches GG's. On headsets that store
  their presets themselves (Nova Pro) this only changes how its curve is drawn.
- All of this comes from [@Lasfecas](https://github.com/Lasfecas)'s second USB capture in [#6](https://github.com/Swiftlyx/OpenChatMix/issues/6), which also confirms the shelf and pass
  filter types.

## 2.5.6 — 2026-10-23

- Arctis Nova Elite and Nova 7 Gen 2: the equalizer on the *Headset* tab is parametric, like the one on the
  *Equalizer* tab: ten filters on a response graph, each with its own type, frequency, gain and Q, dragged
  on the graph or set in the band editor below it. The SteelSeries presets and saved curves still apply.
- On these headsets GG's game presets go on with their own filters instead of being fitted to ten bands;
  for the presets in the USB capture from [@Lasfecas](https://github.com/Lasfecas) in [#6](https://github.com/Swiftlyx/OpenChatMix/issues/6) the bytes match what GG sends.
- Saved headset presets keep these filters, along with the closest ten-band curve for other headsets.

## 2.5.5 — 2026-10-23

- Arctis Nova Elite: the equalizer on the *Headset* tab (experimental), with the SteelSeries presets (Flat,
  Bass Boost, Focus, Smiley), the custom 10-band curve, game presets and saved presets. It goes to the base
  station the way SteelSeries GG sends it, as [@Lasfecas](https://github.com/Lasfecas)'s USB capture with GG in [#6](https://github.com/Swiftlyx/OpenChatMix/issues/6) shows.

## 2.5.4 — 2026-10-23

- The hover card over the tray icon no longer gets a small empty box on top of it: Windows 11 sometimes
  showed an empty tooltip of its own there, for example after the app started with Windows. The card
  now stays above anything the taskbar shows while it is up.

## 2.5.3 — 2026-10-22

- Noise control switched with the headset's button (Nova Pro Wireless, Nova Elite) shows a popup with
  the new mode: noise cancelling, transparency or off. On the Nova Pro Wireless the base station screen
  shows it for a moment too, while SteelSeries GG is closed. Each has its own switch in
  *Settings → Notifications*. Requested by [@Katan21](https://github.com/Katan21) in [#5](https://github.com/Swiftlyx/OpenChatMix/issues/5).

## 2.5.2 — 2026-10-22

- Arctis Nova Pro Wireless: noise control on the *Headset* tab (off, transparency or ANC, with the
  transparency level), the Bluetooth options (on together with the headset, lower game audio during
  calls) and the spare battery in the base station next to the headset's, on the *Headset* tab and in the
  tray. The tab follows changes made with the headset's button or on the base station, and the battery
  updates as soon as the base station reports it. Commands as [NovaPanel](https://github.com/thibautgnt/NovaPanel) documents them for this base
  station. Requested by [@Katan21](https://github.com/Katan21) in [#5](https://github.com/Swiftlyx/OpenChatMix/issues/5).

## 2.5.1 — 2026-10-22

- Presets from SteelSeries GG are read again: current GG keeps Sonar's database in a new place. Chat
  presets in their new format, Sonar's media presets for the Media channel and 46 presets that GG wrote
  with trailing commas are read too, and notch filters keep their type.
- GG Engine's game and microphone presets that Sonar lacks join the list (46 game presets, mostly
  console and mobile games); the section is now called *From SteelSeries GG*.
- App profiles: the *Game equalizer* menu starts with GG's presets made for the profile's game
  (*For this game*), found through GG's game library and Sonar's links to games, or by the game's name.
- Preset menus filter as you type, with a *Type to search…* hint at the top; Ctrl+A, Ctrl+C, Ctrl+X,
  Ctrl+V and Ctrl+Backspace work there, and Esc clears the search first. *Manage presets…* moved up,
  above GG's list, and stands out with an icon and a chevron.
- Long menus and pages stay smooth: only the rows in view are drawn, menus scroll three items per notch,
  and scrollbars can be dragged.
- The *Game presets* menu on the *Headset* tab no longer repeats presets the headset has itself (Flat,
  Bass Boost).
- Nova 7 Gen 2: the equalizer's title counts down to the delayed save and then says *Done*.
- Text fields take Ctrl+C, Ctrl+X, Ctrl+V and Ctrl+Backspace.

## 2.5.0 — 2026-10-21

- NVIDIA noise removal for RTX graphics cards, as a plugin: with NVIDIA's Audio Effects redistributable
  installed for the card, add its `NVAudioEffects.dll` under *Plugins* (the microphone, or a channel of
  virtual device mode at 48 kHz). The card below the plugin list chooses noise, room echo or both and the
  strength, and shows the model's state; the model loads on the graphics card in the background, and the
  sound passes unchanged until it is ready. Requested by [@liquidshadowfoxx](https://github.com/liquidshadowfoxx) in [#6](https://github.com/Swiftlyx/OpenChatMix/issues/6).
- The log can be turned on in *Settings → General → Diagnostics*, at once and without editing the
  settings file; *Open the log folder* shows `OpenChatMix.log`. Requested by [@liquidshadowfoxx](https://github.com/liquidshadowfoxx) in [#6](https://github.com/Swiftlyx/OpenChatMix/issues/6).
- Popups for the knob of a GameDAC or base station: turned in volume mode it shows the headset volume,
  in ChatMix mode the balance. Each has its own switch in *Settings → Notifications*, on by default and
  shown only where there is such a knob; the switch for the headset wheel is now shown only for headsets
  with one. Requested by [@liquidshadowfoxx](https://github.com/liquidshadowfoxx) in [#6](https://github.com/Swiftlyx/OpenChatMix/issues/6).
- *Settings → Notifications* has one switch for all popups (the low battery warning keeps its own) and a
  choice of the screen corner they show in.
- The Arctis Nova Elite's spare battery in the base station shows next to the headset's on the
  *Headset* tab and in the tray. Requested by [@liquidshadowfoxx](https://github.com/liquidshadowfoxx) in [#6](https://github.com/Swiftlyx/OpenChatMix/issues/6).
- Nova 7 Gen 2 protocol: the equalizer is saved to the headset once a run of changes has ended (3 seconds
  after the last), so clicking through presets pops once instead of on every click; other headsets save
  as before. Reported by [@zer0ed](https://github.com/zer0ed) in [#7](https://github.com/Swiftlyx/OpenChatMix/issues/7).
- Confirmed: the Gen 2 protocol equalizer and the output switching with the headset's power on both the
  Nova 7 (`22A1`) and the Nova 7 Gen 2 (`227E`), by [@zer0ed](https://github.com/zer0ed) in [#7](https://github.com/Swiftlyx/OpenChatMix/issues/7); the Nova Elite's settings and output
  switching, by [@liquidshadowfoxx](https://github.com/liquidshadowfoxx) in [#6](https://github.com/Swiftlyx/OpenChatMix/issues/6).

## 2.4.1 — 2026-10-21

- Arctis Nova Elite settings on the *Headset* tab, experimental: microphone volume, sidetone for the boom
  and the built-in microphone, mute LED brightness, noise control (off, transparency or ANC) with its
  level, volume limiter, line out with the stream mix, display brightness, screen dimming and home screen,
  auto power-off, and the Bluetooth options. They follow the Elite's protocol description in
  Linux-Arctis-Manager and the base station's events in the log from [#6](https://github.com/Swiftlyx/OpenChatMix/issues/6); auto power-off and saving
  to the headset were confirmed by [@liquidshadowfoxx](https://github.com/liquidshadowfoxx). The tab reads the current values from the base station and
  follows changes made on it or in SteelSeries GG, saves half a second after the last change and says the
  settings are experimental. The Elite's own equalizer is not supported yet.

## 2.4.0 — 2026-10-21

- VST 2 and VST 3 plugins on the Game, Chat and Media channels of virtual device mode: the *Equalizer*
  tab has a *Plugins* list for each channel below *Effects*, like the microphone's (drag to reorder, a
  switch per plugin, click to open its window). A convolver with impulse responses, crossfeed, a loudness
  or a bass plugin you own shapes the sound without a system-wide driver. Plugins run in stereo at the
  channel's own sample rate, before its volume, so a compressor does not undo the ChatMix balance, and
  when a sound stops they get silence until their latency and reverb tail have played out. Nothing loads
  for a channel without plugins; they load with virtual device mode and the equalizer, stay loaded while
  the bridges restart and keep their settings in `PluginStates`.
- DeepFilterNet works on Chat too: added there, [`DeepFilterNet-OpenChatMix.dll`](https://github.com/Swiftlyx/OpenChatMix/releases/latest/download/DeepFilterNet-OpenChatMix.dll) removes noise from the
  voices of others. On a channel it filters the mix of both sides and adds about 30 ms.
- Plugin latency counts: VST 2 and VST 3 plugins that delay the sound (look-ahead, linear phase) are now
  part of the latency shown for the microphone chain and virtual device mode; before, they counted as
  0 ms. The *Plugins* hint shows what a channel's plugins add.
- The audio threads no longer wait for a VST 3 plugin's window: parameter changes made there while a block
  runs reach the next block.
- *Keep levels at 100%* missed the recording end of the cable (*CABLE Output*) when one end had been renamed
  in the Windows sound settings, for example to *CABLE Input (Mic)*: the two ends were paired by name only.
  They are now also paired by the cable's driver device, so the level holds there too.
- Each group can play on a device of its own without virtual cables, for example Game and Chat on the
  headset and Media on the speakers: *Settings → Audio → Audio routing* has a row per group while virtual
  device mode is off. Windows sends the group's apps there through its per-app device, ChatMix still
  balances Game and Chat on whichever device they play, and OpenChatMix clears the choice again when it
  exits. A group whose device is not connected plays on the Windows default meanwhile; sound on those
  other devices no longer keeps the GameDAC screensaver away.
- Output devices follow a wireless SteelSeries headset's power: while the headset is switched off it counts
  as disconnected, so *Switch when a device disconnects* moves the sound to the next device and *Return to a
  device that reconnects* brings it back when the headset is switched on; the *Next output device* hotkey
  skips it meanwhile. The base station or dongle stays in Windows as a playback device, so this goes by the
  headset's own status, which is now asked for the moment the wireless link changes. Requested by [@Katan21](https://github.com/Katan21) in [#5](https://github.com/Swiftlyx/OpenChatMix/issues/5) and
  [@liquidshadowfoxx](https://github.com/liquidshadowfoxx) in [#6](https://github.com/Swiftlyx/OpenChatMix/issues/6).
- The Nova 7 Gen 2 protocol equalizer is confirmed on the Arctis Nova 7 (`22A1`), reported by [@zer0ed](https://github.com/zer0ed) in [#7](https://github.com/Swiftlyx/OpenChatMix/issues/7).

## 2.3.0 — 2026-10-21

- AI noise suppression as an optional plugin: [`DeepFilterNet-OpenChatMix.dll`](https://github.com/Swiftlyx/OpenChatMix/releases/latest/download/DeepFilterNet-OpenChatMix.dll) is OpenChatMix's build
  of [DeepFilterNet](https://github.com/Rikorose/DeepFilterNet) by Hendrik Schröter, with its DeepFilterNet3 model inside. Download it and add it
  in *Settings → Microphone → Plugins* like a VST plugin; *Max noise reduction* and *Post-filter* appear below
  the list. It adds about 20 ms and nothing is loaded until it is added. The plugin section takes any plugin
  now, and the chain's latency includes what plugins add.
- OpenChatMix could stop responding and be closed by Windows while the GameDAC visualizer was set to music
  and video: the check whether media plays asks other processes and ran on the app's main thread. It runs
  on a thread of its own now, so a stalled media app or Windows service can no longer freeze OpenChatMix.
- Plugins that crash in their own unload code, such as Supertone Clear, no longer take OpenChatMix down
  when the microphone chain stops or the app exits: plugin modules stay loaded until the app ends, after
  the app volumes are restored and the settings saved.
- `Log=1` set in `OpenChatMix.ini` while OpenChatMix runs is no longer overwritten when it exits, and a log
  file still held by an instance that is ending no longer leaves the new one without a log (it writes
  `OpenChatMix-<process ID>.log` beside it). Reported by [@liquidshadowfoxx](https://github.com/liquidshadowfoxx) in [#6](https://github.com/Swiftlyx/OpenChatMix/issues/6).
- With the log on, a hang of the app's window thread writes `OpenChatMix-hang-<time>.dmp` next to the log, so
  the cause can be found.
- The Arctis Nova Elite is confirmed: the ChatMix dial and the battery work, reported by [@liquidshadowfoxx](https://github.com/liquidshadowfoxx) in [#6](https://github.com/Swiftlyx/OpenChatMix/issues/6).

## 2.2.0 — 2026-10-20

- Experimental support for the Arctis Nova Elite (`2244`, `2270`): the ChatMix dial and the battery,
  built from published descriptions of its protocol ([HeadsetControl #481](https://github.com/Sapd/HeadsetControl/issues/481) and Linux-Arctis-Manager) and not yet
  tried on the headset. Requested in [#6](https://github.com/Swiftlyx/OpenChatMix/issues/6).
- With the log on and no supported headset connected, a SteelSeries headset OpenChatMix does not know
  is recognized by its audio devices: the log lists its HID collections and the reports it sends, read
  only, so a log is enough to add a new model.

## 2.1.0 — 2026-10-20

- The *Screensaver on/off* hotkey (formerly *Screensaver now*) keeps the GameDAC screensaver on until
  you press it again, also while sound plays. Turning the knob or a change made in OpenChatMix shows the
  GameDAC's own screen for three seconds, then the screensaver comes back. Requested by [@Katan21](https://github.com/Katan21) in [#5](https://github.com/Swiftlyx/OpenChatMix/issues/5).
- Nova Pro Wireless: the battery and 2.4 GHz link reports the base station sends on its own no longer
  count as using the GameDAC, so they no longer end the screensaver.
- The Bluetooth icon on the screensaver follows the headset's LED: steady with a device connected,
  blinking slowly while Bluetooth waits for one and fast while it pairs. Suggested by [@Katan21](https://github.com/Katan21) in [#5](https://github.com/Swiftlyx/OpenChatMix/issues/5).
- Bluetooth headphones show their battery beside the app's name, in the tray tooltip, as the tray icon
  at the even balance and in the low battery popup, when Windows gets the level from them.
- Experimental equalizer for the Nova 7 Gen 2 protocol: the Nova 7 Gen 2 (`227E`) and the Nova 7
  models on the Gen 2 firmware (`22A1`, 7X `229E` / `22A5` / `22AD`, Diablo IV `22A9`, WoW `22AB`)
  ignore the older 10-band command, so the curve is now sent as ten peak filters, as
  Linux-Arctis-Manager describes their protocol. These models also save their settings like the
  Nova 7 Gen 2. Reported by [@zer0ed](https://github.com/zer0ed) in [#7](https://github.com/Swiftlyx/OpenChatMix/issues/7); the *Headset* tab marks it as experimental until it is confirmed.
- After a SteelSeries headset disconnects, the panel no longer shows its last battery level.
- The Ukrainian translation reads more naturally: no repeated words, and the same terms as Windows
  (пристрій виводу, гаряча клавіша, самопрослуховування).

## 2.0.0 — 2026-10-19

- The tray icon animates: at the even balance the two bars turn into the equals sign, widen into the
  square or bend into the ring, and turn back into bars as soon as the balance moves; the bars also
  glide to their new level. Fast Material 3 springs drive it; with reduced motion it changes at once.
- Apps can be removed from a group: the trash icon next to an app in *Chat* or *Media* forgets its
  group, so it follows Game again (in virtual device mode it moves to the Game device), and a closed
  app leaves the list. Requested by [@zer0ed](https://github.com/zer0ed) in [#3](https://github.com/Swiftlyx/OpenChatMix/issues/3).
- The Xbox party chat (`XboxPartyChatHost.exe`) starts in the Chat group, as in SteelSeries GG. Settings
  from an earlier version get it once; removing it later sticks. Suggested by [@zer0ed](https://github.com/zer0ed) in [#4](https://github.com/Swiftlyx/OpenChatMix/issues/4).
- Discord and the Xbox party chat appear in the Chat group only once they are installed (Discord in
  its usual folder, the party chat with the Xbox app); until then nothing is shown, and they still
  go to Chat when they first run.
- Battery level on the Arctis Nova 7, 7 Gen 2, 7X, 7+ and Nova 5X: read from the dongle's status
  every 30 seconds, so the tray tooltip shows it and the low battery warning works on these headsets
  (before, only the Nova Pro Wireless reported it). Older Nova 7 / 7X firmware and the Arctis 7+
  report the level in five steps (0, 25, 50, 75, 100%).
- The Arctis Nova 7 (`22A1`) and Nova 7 Gen 2 (`227E`) are confirmed working: ChatMix dial and
  headset settings, reported by [@zer0ed](https://github.com/zer0ed) in [#1](https://github.com/Swiftlyx/OpenChatMix/issues/1) and [#2](https://github.com/Swiftlyx/OpenChatMix/issues/2).
- The Arctis Nova Pro Wireless is confirmed working, reported by [@Katan21](https://github.com/Katan21) in [#5](https://github.com/Swiftlyx/OpenChatMix/issues/5).
- The microphone level meter no longer stalls while it falls after you stop talking, and it moves at
  the display's frame rate between readings.
- The tray icon can show the headset battery: *Icon when balanced* has a *Battery* choice with a
  headset that reports one. At the even balance the bars close into a battery lying on its side, as in
  Material 3 Expressive: the charge in the theme's color or by the charge, smoothly from green (full)
  through yellow to red (empty), the rest of the body faded, and a bolt while it charges. Headsets that
  report no battery keep the bars.
- Virtual device mode: every channel chooses where it plays, so Game and Chat can stay on the headset
  while Media goes to speakers. Media can have a virtual device of its own (chosen by hand); its apps
  are sent there, ChatMix leaves it alone, its Windows volume applies, and the *Equalizer* tab gets a
  Media channel. *Settings → Audio* is arranged as Groups, Audio routing (a row per channel, the
  output, then the device switches) and Equalizer.
- The tray icon's tooltip is a Material 3 card with the device, its battery and the balance, and the
  right-click menu is a Material 3 menu with icons that also works from the keyboard.
- Icon buttons in the panel have Material 3 tooltips (after a short rest of the pointer, or at once
  with keyboard focus): *Never switch to* and its undo, removing an app from a group, the pin, the
  preset buttons, the tray marks and more.
- The pin fills while it is on.
- GameDAC line out (Nova Pro): *Speakers* or *Streaming* on the *Headset* tab, read from the device;
  in Streaming the stream mix of the main sound, the aux input and the microphone has a slider each.
- The GameDAC screensaver also runs while SteelSeries GG is open, and the new *Screensaver now*
  hotkey shows it at once (or hides it); it then stays until the headset or the app is used.
- The screensaver gives way to SteelSeries GG's own apps for the display (Discord, Now Playing,
  Spotify, Audio Visualizer) that are switched on in GG. It watches their helper processes: the moment
  one hands GG something to show, with or without sound (a message, your own voice or mute in a Discord
  voice channel, a track that starts, pauses or plays on muted), the screensaver stops drawing, even in
  the middle of a frame, and waits for as long as GG shows it: 6 seconds for Discord, 3.5 for a track,
  and as long as someone keeps talking in a voice channel. The heartbeat each helper sends GG is learned,
  kept in the settings and ignored. After something shown without sound the screensaver goes on by itself,
  taking the display back from the device as cleanly as when it starts; a sound still ends it as usual.
  Nothing is watched while GG is closed, its display apps are off or
  the screensaver is off; while the screensaver waits the helpers are checked once a second. Other chat
  apps no longer hold it, since GG does not show them. The *Screensaver* card lists the GG apps it gives
  way to.
- With the Arctis Nova Pro Wireless the screensaver can show the base station's Bluetooth: an icon in
  a corner of your choice (top right by default, or off) while Bluetooth is on, blinking while it pairs
  and moving by a pixel every half minute so it does not burn in. The state is read from the status
  reply the app already asks for, as [Linux-Arctis-Manager](https://github.com/elegos/Linux-Arctis-Manager)
  reads it; it is not tested on a Wireless base station yet.
- **Visualizer** (*Headset* → *Visualizer*, Nova Pro): bars that follow the sound fill the whole GameDAC
  screen while something plays, 32 of them with falling peak marks, at about 17 to 23 frames a second, as
  fast as the GameDAC takes them, across the whole range of hearing from 20 Hz to 20 kHz. It shows for music and video, while an app tells
  Windows it plays (the media controls Windows shows: players, YouTube in the browser and the like), or
  for any sound. OpenChatMix owns the screen meanwhile, so the GameDAC's own screen does not cut in;
  turning the knob shows it for three seconds, add-on screens go on top, and a screensaver started by
  hand goes first. It listens to the headset only while it shows.
- **3rd party add-ons** (*Settings* → *3rd party add-ons*): programs made for SteelSeries GameSense can
  show on the GameDAC screen through OpenChatMix while SteelSeries GG is closed. You add a program you
  already have by choosing its file; OpenChatMix includes none. It runs a GameSense receiver on 127.0.0.1
  only, puts its address where GameSense programs look for GG (`coreProps.json`, put back afterwards),
  starts the programs with itself and ends them with it, and stops them when GG starts. A program for
  Discord, such as GG's (`gamesense-discord-x64.exe` in GG's folder), known by "discord" in its file name,
  gets the same choices as in GG's Engine: for each
  of its eight events (a message, someone talking, you talking, your mic muted, someone joining or
  leaving your channel, you joining or leaving a channel) a screen of displays shown in turn, once, a
  number of times or while the event lasts. A display has one of 18 pixel icons, a bold heading and a
  text with the event's fields ({title}, {message}, {user}, {channel}), or an image or GIF, for a time
  of its own. *Show on the headset* tries a screen with sample text. Other GameSense programs show the
  screens they describe themselves. Add-on screens go over the screensaver, or over the GameDAC's own
  screen for as long as they last.
- The GameSense receiver for add-ons answers programs only: requests a web page in a browser could send
  to it are refused.
- A preview build (`tools\preview\build.bat`) shows the real panel with a simulated headset of each
  family, another headset, speakers or none, with its battery, Bluetooth and SteelSeries GG, so every
  page can be checked without the hardware.
- A *Next microphone* hotkey (*Settings* → *Hotkeys*, shown while the microphone is processed) feeds
  the microphone chain from the next connected microphone, the one the virtual microphone then plays,
  with a popup naming it. Virtual cables are skipped, as in the microphone picker; with a single
  microphone the popup says there is no other.
- **How the headset is connected** shows beside its name on the *Mixer* tab, as a small outlined chip:
  USB for the Nova Pro Wired, 2.4 GHz for the wireless models (2.4 GHz + BT while the Nova Pro Wireless
  also plays from a Bluetooth device), and for other headsets and speakers what Windows tells about the
  device: USB, Bluetooth, 3.5 mm (a jack of the sound card), HDMI or S/PDIF. Built-in speakers and
  virtual devices show none. When the line runs short, the dial mode gives way first, then the name is
  cut.
- **The battery takes the theme's color** by default, on the *Mixer* tab and in the tray: the
  accent you chose, or the Windows one. *Settings* → *Appearance* → *Battery color* colors it by its
  charge instead, from green to red, for the panel and for the tray each; the choice shows with a
  headset that reports its battery.
- **Export and import of all settings** (*Settings* → *General* → *Backup*): *Export* saves every
  setting, the presets and the microphone plugins' states in one ZIP file; *Import* takes them from such
  a file and restarts OpenChatMix. The current settings are kept first in
  `%APPDATA%\OpenChatMix\Backups`, and presets the file does not have stay.
- The screensaver card has a *Test* button that shows the animation for a few seconds; choosing an
  animation no longer shows it right away.
- Texts in the panel are no longer cut off: a subtitle that does not fit wraps onto another line, a
  value too long for its row (such as a long device name) moves below its label, and an app that is
  not running shows that before its file name.
- Hotkeys list *Mute game* before *Mute chat*, and *Mute media* mutes the Media group (shown while the
  group is in use).
- The tray card appears after the standard tooltip delay, and Windows no longer draws an empty
  tooltip next to it.
- Game profiles became *App profiles*: besides the balance and the headset equalizer, each app can set
  the Game, Chat and (with a Media device) Media equalizer presets while it runs.
- A *Mute game* hotkey, next to *Mute chat*.
- A wireless headset's battery shows at the top of the *Mixer* tab, right of the app's name, as an
  icon in the tray icon's style with the percent.
- The language is chosen from a list, ready for more languages.
- The groups on the *Mixer* tab list as many apps as fit beside the volume, then how many more, and
  their volume sliders have more room below.
- Virtual device mode only accepts virtual cables as the Game, Chat and Media devices. Choosing the
  headset as the Media device could switch the headset off in Windows when the mode stopped; now a
  device that is not a virtual cable is never switched off.
- The low battery warning is a popup like the ChatMix one, top right, held for 5 seconds, instead
  of a Windows notification. Batteries that report five steps (older Nova 7 / 7X firmware, Arctis
  7+) warn at 25%, their lowest step above empty.
- Output devices: *Never switch to* keeps a device out of switching after a disconnect and out of
  the *Next output device* hotkey; a click on it still uses it. The page says more clearly that
  disconnected and disabled devices are not listed and that they are turned on in the Windows sound
  settings.
- The ChatMix card on the *Mixer* page stays in place; the groups below it scroll when they don't
  fit.
- New installs start with the Windows accent color and with the Media group and the equalizer turned
  off. Settings from an earlier version keep their choices.
- A short tour on the first start: the balance and hotkeys, groups, the extras that are off, and
  where to make the app your own. *Settings → General → Show the tour* opens it again. Its steps keep
  one layout, so the tiles stay in place from step to step.
- With no game profile and no SteelSeries headset, the app no longer reads the process list every
  5 seconds.

- The whole panel works from the keyboard: `Tab` and `Shift + Tab` move between controls and scroll
  the page to them, `Enter` (or `Space`) presses, the arrows change sliders and values, `Esc` goes
  back. A Material 3 focus ring shows where you are; it hides again once the mouse is used.
- Contrast levels in *Settings → Appearance*: standard, medium or high. Higher levels darken text,
  outlines and containers in the light theme and brighten them in the dark one, and make the panel's
  surfaces less translucent (fully solid at high).
- In the light theme, slider tracks, the *Balanced* chip and the selected navigation item no longer
  fade into the cards over a bright desktop, and menus dim the page behind them as much as in the dark
  theme.
- Button group labels are never cut off: buttons take the width their labels need (*Bass Boost* on
  the headset equalizer), and only a group that is still too tight uses a smaller size.

- ChatMix no longer moves the app sliders of the Windows volume mixer: apps are lowered through the
  per-channel volume of their audio session, so a volume set for an app by hand stays and applies on
  top of the balance. An app that exits while ChatMix lowers it starts at its own volume next time.
- Virtual device mode follows the Windows volume and mute of the Game device (taskbar slider, volume
  keys) for both sides and of the Chat device for the Chat side. Before, the bridges ignored them.
  Levels above 0 dB are not reproduced, and recordings of the two devices keep the full level.
- Microphone chain: noise suppression (RNNoise, Standard or Strong with a voice gate), a compressor,
  a 10-band equalizer with voice presets and VST 2 / VST 3 plugins with their own windows, played
  into a virtual cable that apps use as their microphone. Microphone and cable levels can be held at
  100%, and the processed microphone opts out of Windows' ducking during calls.
- The equalizer page has a *Mic* channel; it also works without virtual device mode.
- Mouse wheel ChatMix: with a chosen key combination held (`Ctrl + Win`, `Alt + Win` or `Ctrl + Alt + Shift`, off by default)
  the wheel moves the balance and a wheel click centers it; other wheel shortcuts are left alone.
- Output devices (*Settings → Output devices*): an order of preference for the connected devices,
  optional switching to the next one when the output disconnects and back when the preferred one
  reconnects. A new hotkey sends the sound to the next device in that order. Disconnected and disabled
  devices and virtual cables are left out; in virtual device mode the bridges' output is switched.
- Lists whose order matters are reordered by dragging: output devices, the microphone's VST plugins
  and the new *Processing order* of the microphone chain (noise suppression, equalizer, compressor
  and plugins in any order). The up and down arrows are gone.
- *Listen to the microphone* plays the processed microphone on the current output device.
  While listening, a level meter shows the processed microphone against 0 dBFS, with a peak hold.
- Game and Chat have their own volume, on top of ChatMix, both with and without virtual device mode;
  app volumes in Windows stay at 100%. The slider is under each group on the mixer, and its track
  also shows what plays on that side right now.
- Saved headset presets are managed right in the equalizer card on the *Headset* tab: a click
  applies one, and its buttons rename it in place, copy it or delete it (to the Recycle Bin).
- Virtual device mode and the microphone no longer crackle. Before, the output was kept only about
  5 ms ahead while sound arrived in 10 ms packets, so it often ran dry, and the clock difference
  between devices was fixed by cutting audio. Now the output keeps a packet plus a period plus 6 ms
  ahead, and the clock difference is absorbed by playing a hair faster or slower (resampling, at most
  1%). The microphone also tops up its outputs every 5 ms, not only when the microphone delivers.
  When an output still runs dry, the log says so.
- After silence, virtual device mode no longer plays off pitch. While nothing played on a Game or
  Chat device, its bridge kept steering toward an empty queue, so the next sound ran about 1% slow for
  a few seconds and then fast; now the bridge holds while its source is silent and starts again at
  its target latency.
- The meters in the Game and Chat sliders follow the volume and ChatMix without virtual devices too.
  Windows reports an app's level before its volume, so the meters now apply it.
- The log no longer counts the first packet after a start or after silence as a capture gap, nor the
  end of a sound as an output that ran dry. The microphone report adds the slowest processing block
  and the longest pass of its thread, to tell a slow plugin from a late system.
- Chat has a color of its own: paired with the main color automatically, or a preset or any color
  from the picker. It always keeps at least 60° of hue from a colorful Game color and enough color
  next to a gray one, so both sides stay easy to tell apart.
- Softer colors: every theme uses pastel accents. A vivid color from the presets, the picker or the
  Windows accent is toned down instead of used as is.
- Menus and dragged rows no longer cast a shadow; they stand out by their raised tone.
- Numbers are set with − and + or typed: click the value (EQ frequency, level, Q, preamp and boosts,
  ducking, battery warning), type it (`1.5k` for 1500 Hz) and press Enter. The field selects the
  number on opening and has a real caret: arrows, Home and End, Shift selection, Ctrl+A, and a click
  to place it.
- *Settings → General* holds the language, startup and Quit; the update check stays at the bottom of
  *Settings*.
- A pin next to the page title keeps the panel open when it loses focus.
- Device lists say that only connected, enabled devices are shown, where to turn on the others, and
  that the output and microphone pickers leave out virtual cables.
- The tray tooltip shows the headset's battery level and charging.
- With reduced motion, scrolling with the wheel no longer jumps past the end and back; scrolling keeps
  a short glide while everything else changes at once.
- New look on Material 3 Expressive (docs/design-system.md): settings are groups of tiles with small
  gaps instead of boxes, choices of up to five options are connected button groups, longer lists are
  dropdowns, and every animation runs on springs with the Material motion values. Rows are denser
  (48 DIP) and spacing is the same on every page. Each setting has one control: Smart Volume, the
  compressor and the other short choices are button groups, and the arrows next to dropdowns are
  gone.
- Dragging a row no longer drifts when the page scrolls, and a dropped row no longer replays its move.
- The square and ring tray marks blend the Game and Chat colors smoothly where they meet.
- The latency shown for virtual device mode and the microphone is labeled as what OpenChatMix adds
  and includes the output stream's own latency.
- The tray icon can show its own mark at the even balance: a square, a ring or an equals sign.
- Without a SteelSeries headset the panel and the tray show the name of the output device instead of
  "No headset".
- The README and the app no longer present OpenChatMix as SteelSeries-only; a Ukrainian README was added.
- Hover highlights of switch rows no longer touch the hint below them, and the navigation bar labels
  have room below their indicator.
- Images and GIFs for the screensaver: oversized frames, images over 100 megapixels and running out
  of memory are refused instead of ending the app; decoding runs at low priority and very long GIFs
  are cut after a decoding budget.
- Removed: the *Headphones* screensaver animation (a saved choice of it becomes *Off*) and the *Next
  EQ preset* hotkey.

## 1.0.0 — 2026-10-14

First public release.

- ChatMix from the headset dial for the Arctis Nova Pro Wired / Wireless, Nova 7 family, Arctis 7+
  family and Nova 5X, without SteelSeries GG or Sonar.
- ChatMix icon on the GameDAC display while the app runs; the dial returns to plain volume control on exit.
- Dial mode (ChatMix or volume) shown in the panel; volume reports are never used for the balance.
- Game, Chat and Media groups with manual assignment of running apps or any `.exe`; the Media group
  can be turned off.
- Global hotkeys with an on-screen popup; works with any output device when no headset is connected.
  Optional hotkeys mute chat and switch to the next EQ preset. A hotkey can be a single key, such as
  a keyboard's volume knob.
- Without a ChatMix headset the balance is set in single percents (slider and arrow keys) or 10%
  steps (wheel and hotkeys); with one it keeps to the dial's 12 steps per side.
- Optional daily update check against the GitHub releases; updates install with one click after a
  SHA-256 check and restart the app.
- Material 3 tray panel with a navigation bar: automatic, light or dark theme; the Windows accent,
  a preset or a custom color; Acrylic, Mica or solid background; reduced motion; colored or
  monochrome tray icon.
- English and Ukrainian interface.
- Detects a running SteelSeries GG, re-initializes the headset when GG exits, after sleep and on
  session unlock; *Reconnect headset* in the tray menu.
- Migrates settings and the startup entry from the NovaChatMix prototype.
- Native headset settings per model: Engine EQ (SteelSeries presets and a 10-band custom curve),
  microphone, sidetone, mic mute LED, gain, volume limiter, GameDAC display, power, wireless and
  Bluetooth options, battery level. The Nova Pro Wired reports its current EQ and microphone settings.
- EQ presets can be saved to and imported from JSON files.
- Optional virtual device mode: Game and Chat come from two virtual audio devices and are mixed into
  the headset, instead of changing app volumes. VB-Audio Hi-Fi Cable, Virtual Audio Cable and VB-CABLE
  A–D are picked automatically; the devices are switched on and made the Windows defaults only while
  the mode runs. Chat apps are sent to the Chat device and other apps to the Game device on their own
  (optional).
- 10-band parametric equalizer for Game and Chat in virtual device mode, with a Sonar-style response
  graph that stays in view while editing, Bass Boost, Voice Clarity, Treble Boost and Smart Volume,
  built-in presets, preset files and the presets of a local SteelSeries Sonar installation. It can be
  turned off in the settings.
- Game presets can be put on the headset's own Engine EQ, converted to its ten bands; an unsaved
  custom curve is backed up first. Presets stored on the headset show their curve.
- Dropdown lists for presets, filter types and game profile settings.
- Balance changes reach the GameDAC reliably: the screensaver hands the display back first, quick
  changes are spaced out, and a change the device missed is sent again.
- Material 3 tray icon: rounded, anti-aliased bars that shrink with their level. The panel and the
  popup mark the even balance.
- Optional ducking (game gets quieter while chat plays), game profiles (balance, Game EQ and headset
  EQ while a game runs), a popup for the ChatMix wheel on headsets without a display, and a low
  battery warning.
- Screensaver for the Nova Pro GameDAC / base station OLED: stars, bouncing headphones, clock, Game of
  Life, screen off, or your own image or GIF while no sound plays.
- Panel and popup animations run at the monitor's refresh rate.
- The SteelSeries GG warning only appears with a SteelSeries headset, once per GG start, and can be
  hidden or turned off.
