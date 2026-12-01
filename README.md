<p align="center">
  <img src="docs/banner.png" alt="GT5 Recomp: Gran Turismo 5, PS3 to PC static recompilation" width="100%">
</p>

<p align="center">
  <a href="https://github.com/MormonFTP-hub/gt5-recomp/releases"><img src="https://img.shields.io/github/v/release/MormonFTP-hub/gt5-recomp?style=for-the-badge&color=34C759&label=version" alt="Newest version"></a>
  <img src="https://img.shields.io/badge/Windows_x64-Direct3D_12_/_Vulkan-5CC8FF?style=for-the-badge" alt="Windows x64, Direct3D 12 or Vulkan">
  <img src="https://img.shields.io/badge/Linux_x64-Vulkan-5CC8FF?style=for-the-badge" alt="Linux x64, Vulkan">
  <img src="https://img.shields.io/badge/license-MIT-E8312F?style=for-the-badge" alt="MIT license">
  <a href="https://discord.gg/9cVPS7r5Ha"><img src="https://img.shields.io/badge/Discord-join_the_Workshop-5865F2?style=for-the-badge&logo=discord&logoColor=white" alt="Discord: join the Workshop"></a>
</p>
<p align="center">
  <a href="#install"><b>Install</b></a> ·
  <a href="#launcher"><b>Launcher</b></a> ·
  <a href="#updating"><b>Updating</b></a> ·
  <a href="#faq"><b>FAQ</b></a> ·
  <a href="CHANGELOG.md"><b>Changelog</b></a> ·
  <a href="STATUS.md"><b>Status</b></a> ·
  <a href="MODDING.md"><b>Modding</b></a> ·
  <a href="https://discord.gg/9cVPS7r5Ha"><b>Discord</b></a>
</p>
<p align="center">
  <a href="https://discord.gg/9cVPS7r5Ha"><img src="docs/discord.png" width="100%" alt="Join MormonFTP's Workshop on Discord: install help, test reports, new releases and racing talk"></a>
</p>

# GT5 Recomp

An unofficial PC port of **Gran Turismo 5** (PS3), made by static recompilation. The game's PowerPC and
SPU code is translated to C++ and compiled for x64; the PS3's graphics, sound, input and system calls are
reimplemented (Direct3D 12 or Vulkan for the RSX). It runs on Windows, and a native [Linux build](#linux)
is available.

It is built on [ps3recomp](https://github.com/sp00nznet/ps3recomp) and borrows from the
[GT5 Prologue port](https://github.com/sp00nznet/GT5P), both by Ned Heller (sp00nznet).

**You need your own GT5 disc.** Nothing from the game is in this repository: the installer builds the game
on your PC from your own dump. The Europe (BCES00569), North America (BCUS98114) and Asia (BCAS20108)
releases run, on the disc version 1.00 or with game updates up to 2.17. See
[Which copy of GT5](#which-copy-of-gt5).

## Contents

- **Getting started:** [Install](#install) · [The launcher](#launcher) · [Updating](#updating) · [Controls](#controls) · [LAN play](#lan-play) · [Linux](#linux)
- **Help:** [Current state](#current-state) · [Feedback](#feedback) · [FAQ](#faq)
- **By hand:** [Requirements](#requirements) · [Which copy of GT5](#which-copy-of-gt5) · [Game updates](#game-updates) · [Setup](#setup) · [Switches](#switches)
- **About:** [What this repository contains](#repo-contents) · [Modding](#modding) · [Credits](#credits) · [License](#license)
- **More pages:** [Version history](VERSIONS.md) · [Changelog](CHANGELOG.md) · [Status](STATUS.md) · [Modding guide](MODDING.md) · [Contributing](CONTRIBUTING.md)

<a id="install"></a>

## Install

On Windows 10 or 11:

1. Download **[GT5-Installer.bat](https://github.com/MormonFTP-hub/gt5-recomp/releases/latest/download/GT5-Installer.bat)**
   and double-click it. If Windows warns about a downloaded file, choose **More info**, then **Run anyway**.
2. Pick your GT5 game (the folder of your disc dump with `PS3_GAME` in it, or an `.iso`) and press **Install**.

The installer downloads this code and puts everything it needs in the install folder: Git (only if the
PC has none), Python and the compiler tools (about 1.5 GB). Nothing is installed into Windows, and Visual
Studio is not installed or changed. It unlocks your game's executable with the port's own tool (no RPCS3,
no PS3 system software file), builds the game (about an hour the first time), adds AMD FSR and, on an
NVIDIA RTX card, NVIDIA DLSS, and puts **Gran Turismo 5 (PC)** on your desktop. Nothing from the game is
uploaded. The line next to **Install** names the third-party licences that apply (Microsoft's C++
libraries, NVIDIA DLSS); pressing Install accepts them.

To do it by hand, see [Setup](#setup). For Linux, see [Linux](#linux).

<a id="launcher"></a>

## The launcher

<p align="center">
  <img src="docs/launcher.png" alt="The GT5 launcher: Display settings, with a big Play button" width="80%">
</p>

The desktop shortcut (or `GT5Launcher.exe` in the install folder) opens the launcher: all settings in one
window, then **Play**.

- **Display:** renderer, resolution (up to 5K), anti-aliasing (SMAA and AMD FSR on any card, NVIDIA DLSS
  on RTX cards), shadows, frame generation, borderless full screen or a window, screen shape (ultrawide),
  frame rate (60 or 30) and [asynchronous shader loading](#shaders).
- **Controls:** trigger layout, steering wheel, force feedback, [mouse steering](#mouse-steering),
  [keyboard keys](#keyboard-keys).
- **Game:** [cockpit and outside camera](#cockpit-view), [player name](#player-name), language, volume,
  mods from `GT5\mods`.
- **LAN play:** [racing other PCs on your network](#lan-play).
- **Updates:** your version, the newest one and what changed. **Update now** installs it.
- **Help:** **Save logs for a report** (one `.zip` on the desktop, with your Windows user name, PC name and
  folders removed), the shader cache, game updates, DLC and the Master Mod.

The same settings are in the game's own menu: **F1**, or hold **Select + Start** on a controller. Both write
`GT5\settings.bat`, which `play.bat` reads, so `play.bat` still works. The launcher is compiled on your PC
from [`launcher/GT5Launcher.cs`](launcher/GT5Launcher.cs) each time the game is built.

<a id="updating"></a>

## Updating

Releases are numbered (v0.1.0, v0.1.1, ...) and listed on the
[Releases page](https://github.com/MormonFTP-hub/gt5-recomp/releases). To be told about new ones, click
**Watch** > **Custom** > **Releases** at the top of this page.

- **Launcher:** the **Updates** page shows a new version when there is one. **Update now** installs it and
  opens the launcher again. If it stops, the reason is in `GT5\logs\update.log`.
- **Or** double-click `Update.bat`, or run in the install folder:

```
powershell -ExecutionPolicy Bypass -File update.ps1
```

An update downloads the new version, regenerates the game code only when needed, and rebuilds what
changed. Your saves (`GT5\gamedata`), game update data (`GT5\hdd0`), game files, shader cache and
settings are kept. The previous `gt5.exe` is kept as `GT5\build\gt5.previous.exe`. If a file you edited
clashes with the new version, your copy is saved in `backups\`. Several versions behind is fine: it goes
straight to the newest.

| Command | What it does |
|---|---|
| `update.ps1 -List` | List every version; marks yours and the newest. |
| `update.ps1 -Version v0.1.0` | Go back (or forward) to that version. |
| `update.ps1 -Test` | The current [test build](#test-builds). A plain update goes back. |
| `update.ps1 -Dev` | The newest changes, before they're released. |
| `update.ps1 -NoBuild` | Switch versions without building; build later with `GT5\scripts\build.cmd gt5`. |
| `update.ps1 -Force` | Regenerate and rebuild everything. |

No `update.ps1` in your folder (set up before v0.1.0)? Run `git pull` first (if it complains about local
changes, `git stash`, `git pull`, `git stash pop`). A ZIP download can't update: clone the repository as in
[Setup](#setup) and move `GT5\input`, `GT5\vfs`, `GT5\gamedata` and `GT5\hdd0` over from the old copy.

<a id="test-builds"></a>

### Test builds

Changes that are still being tried go into a numbered **test build** first. Releases and **Update now**
never install one; you only get it if you ask.

- **Try it:** launcher > **Updates** > **Try test build N** (greyed when there is none), or
  `update.ps1 -Test`.
- **Go back:** **Back to the release** on the same page, or a plain `update.ps1`. Saves and settings stay.
- **Notes:** the **Test build N** tab on the Updates page, the pre-release on the
  [Releases page](https://github.com/MormonFTP-hub/gt5-recomp/releases) (tag `test-build-N`), and the
  Discord's **#gt5-test-builds** channel. [Discussion #49](https://github.com/MormonFTP-hub/gt5-recomp/discussions/49)
  has the overview. Please say "test build N" when you report something.

<a id="controls"></a>

## Controls

DualSense, DualShock 4 (USB or Bluetooth), Xbox and other XInput pads and the keyboard all work, together
or alone. Steering wheels and [mouse steering](#mouse-steering) work too.

**Pad:** the buttons are GT5's own, as on a PS3 pad (Cross / A accelerates, Square / X brakes, R2 / L2
shift); change them in the game's options. The in-game menu's Controls page has:

- **Triggers:** *Throttle and brake* makes the right and left triggers analog throttle and brake while
  driving, with the bumpers shifting. It follows your button assignment in the game. Menus and replays
  keep the PS3 layout.
- **Button symbols:** PlayStation (the game's own), Xbox, Keyboard (your bound keys) or Automatic.

**Keyboard defaults:** Z = Cross, X = Circle, A = Square, S = Triangle, Q / W = L1 / R1, 1 / 2 = L2 / R2,
arrow keys = d-pad, Enter = Start, Tab = Select. Esc quits after asking (`PS3_ESC_CONFIRM=0` quits at once).

| Button | GT5's default action | Default key |
|---|---|---|
| Cross | Accelerate (OK in menus) | Z |
| Square | Brake | A |
| R2 / L2 | Shift up / down | 2 / 1 |
| Circle | Handbrake (Back in menus) | X |
| Triangle | Reverse | S |
| L1 | Look back | Q |
| R1 | Headlights (flash, high/low beam) | W |
| L3 / R3 | Horn / Wipers | none |
| Select / Start | Change view / Pause | Tab / Enter |
| D-pad up | Ghost | Up |
| D-pad left / right | Steering | Left / Right |
| Right stick up / down | Accelerate / Brake | none |

The actions are GT5's own setting (**Options > Hardware > Change Button Assignments**). Left View, Right
View and the separate light controls have no button by default: assign them to a free button there
(d-pad down, left stick up/down, right stick left/right), then bind a key to that button.

<a id="keyboard-keys"></a>

### Your own keys

Launcher > **Controls** > **Keyboard keys**: click a row and press a key (Esc cancels), right-click to add
a second key, **×** to clear, **Reset to defaults** to start over. Or in `GT5\settings.bat`:

```bat
set "PS3_KEYS=cross:W,square:Space,l2:Q,r2:E,circle:LAlt"
```

`button:key` pairs separated by commas; `cross:W/Up` gives two keys, `l1:none` none. A key you bind stops
doing its old job. On Linux, put `export PS3_KEYS="..."` in `GT5/settings.sh`.

- **Buttons:** `cross` `circle` `square` `triangle` `l1` `r1` `l2` `r2` `l3` `r3` `start` `select`, the d-pad
  `up` `down` `left` `right`, and full stick pushes `lstick_up` `lstick_down` `lstick_left` `lstick_right`
  `rstick_up` `rstick_down` `rstick_left` `rstick_right`.
- **Keys:** `A`-`Z`, `0`-`9`, `F1`-`F24`, `Num0`-`Num9`, `Space` `Enter` `Tab` `Backspace` `CapsLock`
  `LShift` `RShift` `LCtrl` `RCtrl` `LAlt` `RAlt` `Up` `Down` `Left` `Right` `Insert` `Delete` `Home` `End`
  `PageUp` `PageDown` `NumPlus` `NumMinus` `NumMultiply` `NumDivide` `NumDecimal` `Comma` `Period` `Slash`
  `Semicolon` `Apostrophe` `LBracket` `RBracket` `Backslash` `Minus` `Equals` `Grave` `IntlBackslash`
  `Mouse4` `Mouse5`, any case. Esc stays the quit key. Unknown names are skipped with a `[keys]` line in
  `logs\play.err`.

<a id="mouse-steering"></a>

### Mouse steering

Off by default. Turn on *Steer with the mouse* on the launcher's Controls page (or `PS3_MOUSE_STEER=1`).
In races, move the mouse to steer: **left button throttle, right button brake, middle button straightens
the wheel**. The cursor is hidden and kept in the window while you steer; Alt+Tab frees it. At the menus
the mouse clicks OK (left) and Back (right) and the wheel scrolls (`PS3_MOUSE_MENU=0` turns that off). The
keyboard and pads keep working. The game sees an emulated steering wheel, so a real wheel isn't used at
the same time.

| Setting | Default | What it does |
|---|---|---|
| Mouse steering speed, `PS3_MOUSE_STEER_SENS` | 100 | Percent (1-1000). At 100, about a 1080p screen's width of movement goes from straight to full lock. Windows' pointer speed doesn't affect it. |
| Wheel straightens by itself, `PS3_MOUSE_STEER_CENTER` | off | When the mouse stops, the wheel returns to centre at this percent of full lock per second (the launcher's Slowly / Medium / Quickly = 50 / 100 / 200). |

<a id="lan-play"></a>

## LAN play

Two or more PCs on the same network race each other in the game's **LAN Battle**. Every PC needs the game
at update 2.11 with the [Master Mod](#game-mods) (the same Master Mod version on each) and a car in the
garage.

1. Launcher > **LAN play**: tick **Play on a local network**, type your name, and pick **This PC**: the
   network the other PCs are on. The page is greyed until the game is at 2.11 with the Master Mod.
2. **Play**. Windows may ask once whether the game may use the network: allow it.
3. **To host:** **Online Race** > **LAN Battle** > **Create New**, set up the race, **OK**. When everyone is
   in, each player picks **Go to Track**, and the host **Start Race**.
4. **To join:** **Online Race** > **LAN Battle**, pick the room (**Triangle** refreshes the list), **Yes**.
5. **To leave a race:** **Start** > **Exit**. You go back to the room.

The others see your name with the last number of this PC's address, for example `Jess-23`: letters A-Z,
digits, `-` and `_` (other characters are left out).

If a room doesn't show up (another network, a VPN, some Wi-Fi networks, a PC on Linux), type the host's
address in **Other PCs** on the joining PC: the address the host's launcher shows under **This PC**. Several
addresses go with commas between them.

Not available: voice chat, text chat, rankings and the other online services, and play over the internet
without a VPN that puts the PCs on one network. The game sends nothing to the internet during LAN play.

Without the launcher, in `settings.bat`: `set "GT5_LAN=1"`, `set "GT5_LAN_IP=<this PC's address>"`,
`set "GT5_LAN_ID=Jess-23"` (your name in the room; without it, `Player-` and the address's last number)
and, if needed, `set "GT5_LAN_PEERS=<other addresses>"`. On Linux the same as `export` lines in
`GT5/settings.sh`; there, without `GT5_LAN_ID`, the name comes from `PS3_USER_NAME`.

<a id="current-state"></a>

## Current state

<p align="center">
  <img src="docs/status.png" alt="Playable: 45 to 58 fps in races on an i9-14900KF and RTX 4070 Ti SUPER" width="100%">
</p>

**Playable.** Most of the game's modes work. [STATUS.md](STATUS.md) has the tested PC, what works and the
known issues; [CHANGELOG.md](CHANGELOG.md) has every change with dates. Releases are also posted in
[Announcements](https://github.com/MormonFTP-hub/gt5-recomp/discussions/categories/announcements).

<a id="feedback"></a>

## Feedback

Every report helps, good or bad, especially from laptops, integrated graphics and AMD cards.

| To... | Use |
|---|---|
| Say how it went | [Tried it](https://github.com/MormonFTP-hub/gt5-recomp/issues/new?template=1-tried-it.yml) |
| Report a problem | [Something's broken](https://github.com/MormonFTP-hub/gt5-recomp/issues/new?template=2-problem.yml) |
| Suggest a change | [Suggest a change](https://github.com/MormonFTP-hub/gt5-recomp/issues/new?template=3-idea.yml) |
| Share results or ask for help | [Discussions](https://github.com/MormonFTP-hub/gt5-recomp/discussions/1) |
| Chat | [The Workshop Discord](https://discord.gg/9cVPS7r5Ha): #gt5-help, #gt5-test-reports, #gt5-chat (**mormonftp** there) |

<a id="faq"></a>

## FAQ

| Question | Short answer |
|---|---|
| Steering wheels and force feedback? | Yes. Several wheels run, see [below](#wheels). |
| Ultrawide (21:9, 32:9)? | Yes: a wider 3D view, HUD kept 16:9 in the middle. |
| Resolution above 1080p? | Yes: up to 5K (launcher, Display, Resolution). |
| Cockpit field of view, seat position, level horizon? | Yes: launcher, Game, Camera ([more](#cockpit-view)). |
| Free camera? | Yes: **F6** in a race or replay ([more](#free-camera)). |
| US or Asian copy? | Yes. Japanese untried. |
| Game updates (2.xx), DLC, Master Mod? | Yes: the launcher installs them ([more](#game-updates)). |
| Vulkan? | Yes, as an option. DirectX 12 is the default and faster. |
| Linux, Steam Deck? | Yes, native build ([Linux](#linux), [Steam Deck](#steam-deck)). Proton and Wine untried. |
| Online? | No. |
| A ready-made download? | No. The [installer](#install) builds it from your disc. |
| Slow PC or laptop? | See [below](#slow-pc). |
| A processor without AVX2? | Yes, more slowly ([older processors](#older-processors)). |

<a id="wheels"></a>

**Q: Do steering wheels and force feedback work?**

Yes. Your PC wheel appears to the game as a Logitech G27 (900°, three pedals, paddles, H-shifter), and the
game's force feedback is played on it through DirectInput. Plug the wheel in before starting the game; it
is found automatically. Players have used a Logitech G923, a Logitech Driving Force Pro, a Thrustmaster
T-GT and a Genius Speed Wheel 3. Buttons and pedals are preset for Logitech G29 / G923 / G920;
Thrustmaster wheels get Thrustmaster's pedal layout. A wheel without a d-pad moves through the menus with
the rim (left / right) and pedals (down / up).

Most fixes are in the game's menu: **F1** > **Controls** > **Wheel buttons and pedals** (pedals and buttons
on separate USB devices, per-pedal devices, a reverse button). Otherwise add a line to `GT5\settings.bat`:

| Problem | Fix |
|---|---|
| Wheel not found | `set "PS3_WHEEL=<part of its name>"` or its VID:PID (`play.err` lists every controller in `[wheel] found` lines) |
| Forces push the wrong way | `set "PS3_WHEEL_FFB_INVERT=1"` |
| Forces too strong or weak | `set "PS3_WHEEL_FFB=60"` (percent, 0 = off) |
| Steering too quick or slow | Set the wheel to 900° in its software, or `set "PS3_WHEEL_RANGE=1080"` |
| Pedals or buttons on their own USB device | `set "PS3_WHEEL_PEDAL_DEVICE=<name>"`, `set "PS3_WHEEL_BUTTON_DEVICE=<name>"`; per pedal: `PS3_WHEEL_THROTTLE_DEVICE`, `PS3_WHEEL_BRAKE_DEVICE`, `PS3_WHEEL_CLUTCH_DEVICE` |
| A pedal does nothing or the wrong thing | `set "PS3_WHEEL_TRACE=1"`, see which axis moves in `play.err`, then e.g. `set "PS3_WHEEL_PEDALS=throttle=Y,brake=RZ,clutch=Z"` (`inv` reverses one: `brake=RZinv`) |
| No clutch pedal | `set "PS3_WHEEL_PEDALS=throttle=Y,brake=RZ,clutch=none"` (usually detected automatically) |
| Throttle and brake on one axis, swapped | `set "PS3_WHEEL_PEDALS=throttle=Yinv"` |
| Buttons wrong or missing | `set "PS3_WHEEL_BUTTONS=cross=1,circle=3,start=10"` with the numbers Windows' `joy.cpl` shows. Names: cross square circle triangle r1 l1 r2 l2 select start r3 l3 gear1..gear6 gearr plus minus dialcw dialccw up down left right, and throttle / brake / clutch to use a button as a pedal |
| No H-shifter, need reverse | `set "PS3_WHEEL_BUTTONS=gearr=6"` (manual gearbox: hold it with a little throttle) |
| Don't use the wheel | `set "PS3_WHEEL=off"` |

If something is wrong, [report it](https://github.com/MormonFTP-hub/gt5-recomp/issues/new?template=2-problem.yml)
with `GT5\logs\play.err`: its `[wheel]` lines show the wheel, its axes and what the game sent.

**Q: Widescreen and ultrawide?**

GT5 is a 16:9 game, so 16:9 monitors are filled as on a PS3. On ultrawide monitors the port draws a wider
3D view (more of the track, nothing stretched) and keeps the HUD and menus as a 16:9 block in the middle.
The launcher's Screen shape (or `PS3_ASPECT`) picks the shape:

| Setting | Result |
|---|---|
| `set "PS3_ASPECT=auto"` | Your monitor's shape (default) |
| `set "PS3_ASPECT=21:9"` (or `32:9`, `3440x1440`, `2.37`) | That shape |
| `set "PS3_ASPECT=16:9"` | The PS3's picture |
| `set "PS3_WINDOW_SIZE=2560x1080"` | Opens the window at that size |

If a release isn't supported, the picture stays 16:9 and `logs\play.err` says so in a `[widescreen]` line.

<a id="cockpit-view"></a>
**Q: Can I change the cockpit view?**

Yes: launcher, **Game**, **Camera** (or the F1 menu). Everything is off by default. Only the cockpit view
changes, except `PS3_OUTSIDE_FOV`.

| Setting | Effect |
|---|---|
| `set "PS3_COCKPIT_FOV=20"` | 20° wider view (default 52.4° top to bottom); negative is narrower |
| `set "PS3_COCKPIT_SEAT=10"` | Eye 10 cm forward; negative is back |
| `set "PS3_COCKPIT_HEIGHT=5"` | Eye 5 cm up; negative is down |
| `set "PS3_COCKPIT_LEVEL=1"` | Horizon stays level (the cockpit tilts around you); removes the sideways shake |
| `set "PS3_COCKPIT_LOOK=30"` | View turns toward the steering, up to 30° at full lock; follows a wheel, mouse steering or the left stick |
| `set "PS3_COCKPIT_HEAD=0"` | Percent of the driver's head movement kept (unset = all) |
| `set "PS3_OUTSIDE_FOV=20"` | Bumper, roof and chase views 20° wider; negative is narrower |

`logs\play.err` has a `[cockpit]` line with the old and new values.

<a id="free-camera"></a>
**Q: Is there a free camera?**

Yes: **F6** in a race or replay, F6 again to return. It starts where the game's camera was; the car gets
no input while it's on. Pause first to look around a frozen moment. The F1 menu's Game page can turn it
off or change the key.

| | Keyboard and mouse | Controller |
|---|---|---|
| Move | `W` `A` `S` `D`, `Q` / `E` down / up | Left stick, triggers down / up |
| Look | Mouse | Right stick |
| Faster / slower | `Shift` / `Ctrl` | R1 / L1 |
| Zoom | Mouse wheel, `+` / `-` | D-pad up / down |
| Reset zoom | Middle button, `R` | R3 |

**Q: What resolution does it render at?**

The game runs its own 1080p mode (`PS3_VIDEO_MODE=1080`, the default) and the picture is drawn at the
launcher's **Resolution**: 720p, 1080p, 1440p, 4K or 5K. Higher costs only graphics card time. On a
screen smaller than the picture it is scaled down, which smooths edges further.

**Q: Vulkan instead of DirectX 12?**

Launcher > **Display** > **Renderer**. DirectX 12 is the default and is faster on Windows; Vulkan is what
the Linux build uses. A few settings are DirectX 12 only, and the launcher greys them with Vulkan. Both
renderers are built by default; if Vulkan's parts couldn't be downloaded, the next update retries.
`add_vulkan.ps1` adds Vulkan by hand, `add_vulkan.ps1 -Remove` leaves it out.

**Q: My copy has a game update (2.xx). What about DLC and the Master Mod?**

Updates up to 2.17 work. Launcher > **Help** > **Game version and DLC** brings the game to any version
from Sony's servers, and **Help** > **GT5 Master Mod** installs the Master Mod. See
[Game updates](#game-updates), [Game mods](#game-mods) and [DLC](#dlc).

**Q: Is there a ready-made download?**

No, and there can't be: a built `gt5.exe` contains GT5's code, so sharing it would mean sharing the game.
Please don't ask for builds or share them. The [installer](#install) builds it for you.

<a id="slow-pc"></a>
**Q: It's slow on my PC or laptop.**

On most PCs the CPU sets the pace, so lower graphics settings rarely help. In races with many cars,
**Car detail** at 50 % (F1 menu, Performance page) takes work off the CPU: on one 6-core processor a
16-car race went from 19 to 39 fps. The launcher's **Speed: 30 fps**
helps only when the graphics card is the limit. On a laptop, plug it in and set Windows' power mode to
*Best performance* (and the maker's performance mode): a tester's laptop CPU was held at 2.9 GHz instead of
4.2 by its power limit. On a CPU with few cores the race itself keeps real time: when it falls behind, its
thread is put first.

**Q: Setup says "venv\Scripts\python.exe is not recognized" or "cannot find analysis\version.json".**

Setup hasn't finished. Run `powershell -ExecutionPolicy Bypass -File setup.ps1` in the install folder (the
one with `setup.ps1`): it lists anything missing and builds once everything is there.

**Q: The window stays black.**

Look in `GT5\logs\play.err` for `open FAIL '/dev_bdvd/PS3_GAME/USRDIR/GT.VOL'`: the game's 12 GB data file
isn't in `GT5\vfs\PS3_GAME\USRDIR`. Copy it from your dump (pieces from a FAT32 drive, `GT.VOL.66600` and
so on, are joined automatically). Otherwise, [report it](https://github.com/MormonFTP-hub/gt5-recomp/issues/new?template=2-problem.yml)
with `play.err`.

**Q: The picture froze, but the menu sounds still react.**

Restart, then attach that run's log to [issue #10](https://github.com/MormonFTP-hub/gt5-recomp/issues/10)
with your graphics card. After a restart it's `GT5\logs\play.prev.err`. Its `[d3d-fail]`, `[HANG]` or
`[SLOW]` lines say what happened.

**Q: How do I attach my log? GitHub won't take it.**

Launcher > **Help** > **Save logs for a report** (or **Save a report** after a crash) makes a `.zip` on the
desktop that GitHub accepts, with your user name, PC name and folders removed. For a graphics problem,
say the mode, track and weather too.

<a id="move"></a>
**Q: Can I move the game to another drive?**

Yes. Close the launcher and game, move the whole install folder, and start `GT5Launcher.exe` from the new
place once (it fixes the desktop shortcut). The next update rebuilds the parts that remember the old path.

**Q: How do I clear the shader cache?**

Launcher > **Help** > **Clear the shader cache**, or `ClearShaders.bat` (close the game first). Shaders are
cached in `GT5\scratch\rsx_shader_cache_v2` (Linux: `GT5/shadercache`) so they're built once. Clearing frees
space; the first visit to each car and track then stutters again. A stale cache can't cause a wrong
picture. Saves and settings are untouched.

<a id="shaders"></a>
**Q: What are "Preparing shaders" and "Asynchronous shader loading"?**

Two ways to keep new shaders from pausing the game.

- **Preparing shaders:** after an update or a setting that changes shaders, the launcher builds the shaders
  your game has used before, in a short step before the game starts (`GT5\logs\prepare.log`).
- **Asynchronous shader loading** (Display, on by default, DirectX 12): a part whose shader isn't ready is
  drawn with a stand-in until it is, instead of pausing. **Off** waits. Vulkan always works this way.

<a id="player-name"></a>
**Q: The game calls me "User". Can I change it?**

Launcher > **Game** > **Player name** (up to 16 characters, from the next start), or
`set "PS3_USER_NAME=Jess"` in `settings.bat`. It changes what GT Life and races show, not your save.

<a id="saves"></a>
**Q: Where are my saves? Can I use an RPCS3 save?**

```
GT5\gamedata\dev_hdd0\home\00000001\savedata\BCES00569-GAME     (Europe)
GT5\gamedata\dev_hdd0\home\00000001\savedata\BCUS98114-GAME     (US)
```

Same layout as a PS3 and RPCS3. To bring a save over, close the game, back up the port's folder, and copy
the whole `<title ID>-GAME` folder (and `-BKUP` if there is one) from RPCS3's
`dev_hdd0\home\00000001\savedata`. Copy the folder, not the files in it; the title ID must match your disc.
Updates never touch `GT5\gamedata`.

<a id="linux"></a>

## Linux

A native x86-64 build with Vulkan and SDL2. Players have raced on it (for example on a Radeon RX 7900
XTX, [#20](https://github.com/MormonFTP-hub/gt5-recomp/issues/20)), but it gets less testing than Windows.

**1. Build dependencies**

```bash
git clone https://github.com/MormonFTP-hub/gt5-recomp
cd gt5-recomp
bash setup.sh --install-deps
```

`--install-deps` uses apt, dnf, pacman or zypper and may ask for your password. Two `[missing]` game files
on the first run are expected.

**2. Game data**

```bash
mkdir -p GT5/vfs/PS3_GAME
cp -a "/path/to/your/disc/PS3_GAME/." GT5/vfs/PS3_GAME/
```

Check that `GT5/vfs/PS3_GAME/USRDIR/EBOOT.BIN`, `GT5/vfs/PS3_GAME/PARAM.SFO` and
`GT5/vfs/PS3_GAME/USRDIR/GT.VOL` exist (no nested `PS3_GAME`). Setup unlocks the executable itself. For a
game update, see [Game updates](#game-updates).

**3. Build**

```bash
bash setup.sh --no-build && bash setup.sh
```

The first build takes 20 to 60 minutes and makes `GT5/build-linux/gt5`.

**Play:** `bash GT5/play.sh`. Logs are in `GT5/logs`. Put your own settings in `GT5/settings.sh` as
`export NAME=value` lines; they survive updates. Full screen: `echo 'export PS3RECOMP_VK_FULLSCREEN=1' >> GT5/settings.sh`.
Any controller SDL2 knows works, and the keyboard as on Windows.

**Update:** `git pull`, then `bash setup.sh`.

**Not on Linux yet:** the launcher and installer, steering wheels, ultrawide. Movies and the on-screen
keyboard are untried. Please report picture bugs with a screenshot.

<a id="steam-deck"></a>

### Steam Deck

The Linux build runs on a Steam Deck in a distrobox (builds, boots, races, sound in time). SteamOS's
system files are read-only, so build inside an Ubuntu box. In desktop mode, in Konsole:

```
distrobox create --name gt5 --image ubuntu:24.04
distrobox enter gt5
git clone https://github.com/MormonFTP-hub/gt5-recomp
cd gt5-recomp
bash setup.sh --install-deps
```

Then copy your game files in as above and run `bash setup.sh` inside the box. It needs about 30 GB on the
internal drive; the first build takes one to two hours.

To play from Game Mode: Steam > *Add a Non-Steam Game* > `/usr/bin/distrobox-enter`, with launch options
`-n gt5 -- bash /home/deck/gt5-recomp/GT5/play.sh` (setup prints the exact line). Leave full screen off.
Expect about 25-30 fps in menus and 8-10 in races: the Deck's CPU is the limit. Watch mode
(`export LD_WATCH=1`) suits B-Spec races and replays.

<a id="requirements"></a>

## Requirements

- **Windows:** Windows 10 or 11 (x64), a Direct3D 12 graphics card.
- **Linux:** x86-64 with FFmpeg 6.1 or newer (Ubuntu 24.04, Linux Mint 22 or similar) and a Vulkan driver.
- A 64-bit processor with SSE4.2 (Intel from 2008, AMD from 2011; fastest with AVX2, see
  [older processors](#older-processors)) and 16 GB of RAM for the first build.
- About 25 GB free (30 GB on Linux), including about 17 GB of game files.
- Your own GT5 disc dump. No PS3 system software file and no RPCS3 are needed.
- Compiler: the installer fetches standalone tools ([no Visual Studio needed](#no-visual-studio)), or use an
  installed Visual Studio 2022 with *Desktop development with C++*, *C++ Clang tools for Windows* and a
  Windows SDK. Git and Python are fetched into the install folder when needed.

<a id="older-processors"></a>

### Older processors

The game is built on your PC for its processor; setup and updates pick the level, nothing to choose.

| Processor | Built for |
|---|---|
| Intel Core 4th generation (2013) and newer, AMD Ryzen, other AMD from 2015 | AVX2 (fastest) |
| AMD FX-4300 / 6300 / 8300, A8 / A10 from 2012 to 2014 | AVX and FMA |
| Intel Core 2nd and 3rd generation, AMD FX-4100 / 6100 / 8100 | AVX |
| Intel Core 1st generation; most Pentium, Celeron and Atom without AVX | SSE4.2 |

Below AVX2 the game is the same but runs more slowly. A copy moved to a PC with an older processor says so
when it starts; **Update now** (or `Update.bat`) then builds it for that PC. To pick a level by hand,
`set GT5_CPU=avx` (or `avx2`, `avx-fma`, `sse42`) before `GT5\scripts\build.cmd gt5`; on Linux
`GT5_CPU=avx bash setup.sh`.

<a id="pc-check"></a>

### A processor that calculates wrongly

Some PCs have one or two logical processors that give wrong results (seen on a 14th generation Intel
desktop CPU), which breaks the long build with errors that make no sense. Setup tests every processor
first and leaves out any that fail, and tells you which. Run the test by hand with
`powershell -ExecutionPolicy Bypass -File pc-check.ps1`. The PC still has the fault: the newest BIOS (for
Intel 13th and 14th generation it includes Intel's fix), default CPU settings and standard memory speed
usually cure it.

<a id="no-visual-studio"></a>

### No Visual Studio needed

Without Visual Studio, setup runs `get-toolchain.ps1`, which puts the compiler tools in the install folder
(`tools\toolchain`): LLVM 19.1.5 (clang-cl), CMake, Ninja, and Microsoft's C++ libraries and Windows SDK
(via [mmozeiko's portable-msvc.py](https://gist.github.com/mmozeiko)). About 1.5 GB, every download
checked, no administrator rights; delete the folder to remove it. Microsoft's part is under Microsoft's
licence, which the script shows before it continues.

<a id="which-copy-of-gt5"></a>

## Which copy of GT5

Use your disc's own executable (`PS3_GAME\USRDIR\EBOOT.BIN`, version 01.00 in `PARAM.SFO`), or a game
update's executable together with its data (see [Game updates](#game-updates)).

| Release | Title ID | Status | SHA-1 |
|---|---|---|---|
| Europe | **BCES00569** | tested | `EBOOT.BIN` `1FFABF4C029CF3099579B73425C91C1FD48CAFCA`, decrypted `EBOOT.elf` `1535B865EC7DD58E7704B378B8621532ECF844E1` |
| North America | **BCUS98114** | run by players | decrypted `EBOOT.elf` `40126D2D14B0A95B9601BB11E3A6E778186067AC` |
| Asia | **BCAS20108** | tested | decrypted `EBOOT.elf` `49A3662D4B541BB4E0C2E72D2602F89FEB710E71` |
| Asia, update 2.01 | **BCAS20108** | tested | decrypted `EBOOT.elf` `96DEA35B194AA80E993CAD9EBE42E96072F3A3D5` |
| North America, update 2.17 | **BCUS98114** | tested | decrypted `EBOOT.elf` `12EF249F9B95591E08251AC85F103B1451DA23BF` |
| Europe, update 2.17 | **BCES00569** | tested | decrypted `EBOOT.elf` `306F86C62B9F03041C903BE96AC59E5C3F130452` |

The recompiled code is generated from your own executable, so most things work on any release. The few
addresses that differ are found by `GT5\scripts\version_addrs.py` (run by setup). If it prints
`NOT FOUND`, please open an issue with its output (text only, never game files). Check a hash with
`Get-FileHash <file> -Algorithm SHA1`.

<a id="game-updates"></a>

### Game updates (2.xx)

An update brings a new executable and data (in `PDIPFS`); the port needs both, matched.

<a id="game-version"></a>

**Easiest:** launcher > **Help** > **Game version and DLC**. Pick 1.00, any update up to 2.17, or 2.11 for the
[Master Mod](#game-mods). The launcher downloads Sony's official packages, checks them against Sony's list
(`GT5\scripts\gt5_updates.txt`), installs them and rebuilds the game (about 20 minutes after the download;
1.05 to 2.17 is about 4.6 GB). If anything fails, the game is put back as it was. Packages are kept in
`downloads\game-updates`. Remove a game mod before changing versions. Without the launcher:
`powershell -ExecutionPolicy Bypass -File GT5\scripts\game_version.ps1 -To 2.11`.

**From your own `.pkg` files:** launcher > **Help** > **Install a game update or DLC (.pkg)**. Pick every
update from 1.05 up to the one you want (they install in order). Without the launcher:
`GT5\scripts\install_pkg.ps1 <folder with the .pkg files>`, then `Update.bat`.

**By hand:** copy `dev_hdd0\game\<title ID>` from your PS3 (or unpack each package in order with
`venv\Scripts\python GT5\scripts\ps3_unlock.py pkg <the .pkg> GT5\hdd0\game`) to `GT5\hdd0\game\<title ID>`,
then run `setup.ps1`. It unlocks the update's executable and rebuilds. With the update's data but the
disc's executable, the game stops on a black screen before the main menu.

<a id="game-mods"></a>

### Game mods (the GT5 Master Mod)

Launcher > **Help** > **GT5 Master Mod** > **Install it**. It brings the game to 2.11 if needed, downloads
the newest [Master Mod](https://gt5mm.gt-mod.site/) (by Nenkai and ddm) for your release from the mod's site
(about 400 MB), checks that it fits your game, installs it and rebuilds. When a new version comes out the
button reads **Update to x.y.z**; **Remove it** restores the game's own files. **From a zip...** installs
another `PDIPFS` mod or a zip you downloaded.

Replaced files are kept in `USRDIR\PDIPFS_before_mod`, and nothing in the zip is run. The first start
afterwards takes longer. A save made with the mod may not load without it, so back up `GT5\gamedata`
first. Without the launcher: `GT5\scripts\master_mod.ps1 -Get` (game at 2.11) or `-Remove`.

<a id="dlc"></a>

### DLC

DLC you bought works with update 2.17: the car packs, the Course Pack, Speed Test, Twin Ring Motegi and the
gift cars.

1. **Vouchers:** pick the DLC `.pkg` files in launcher > **Help** > **Install a game update or DLC (.pkg)**,
   or copy `dev_hdd0\game\<title ID>\USRDIR\vou` from your PS3 to `GT5\hdd0\game\<title ID>\USRDIR\vou`.
2. **Licence keys:** each voucher needs the 16-byte key of your licence, saved as
   `GT5\hdd0\home\00000001\exdata\<content ID>.rifkey` (the content ID is the `.rap` file's name). This
   repository holds no keys and doesn't make them.
3. Start the game. Gift cars arrive at the first start; the packs are under **Downloadable Content** on
   the main menu. The port tells the game it's signed in to PSN when it finds vouchers (nothing connects).

<a id="setup"></a>

## Setup

`setup.ps1` does almost everything and can be run as often as you like: it checks your files, says what's
missing, and builds once everything is there.

1. Get the port (Git needed for updates; the ZIP can't update):

   ```
   git clone https://github.com/MormonFTP-hub/gt5-recomp
   cd gt5-recomp
   powershell -ExecutionPolicy Bypass -File setup.ps1
   ```

   (Or double-click `setup.bat`.) It fetches and patches ps3recomp, Python and FFmpeg, offers the compiler
   tools if there's no Visual Studio, then lists the game files you still need as `[missing]`.
2. Copy your disc dump's `PS3_GAME` folder to `GT5\vfs`, so that `GT5\vfs\PS3_GAME\USRDIR` exists. Setup
   unlocks the executable itself.
3. Run setup again. It generates the game code (about 10 minutes) and builds `gt5.exe` (20 to 50 minutes the
   first time).
4. Play with the launcher or `GT5\play.bat`. Saves are in `GT5\gamedata`, logs in `GT5\logs`.

If setup stops with an error, post its output in the
[discussions](https://github.com/MormonFTP-hub/gt5-recomp/discussions) or the
[problem form](https://github.com/MormonFTP-hub/gt5-recomp/issues/new?template=2-problem.yml).

```
gt5-recomp\
  setup.bat, setup.ps1, update.ps1
  ps3recomp\, ffmpeg\, venv\, tools\   fetched or made by setup
  GT5\
    vfs\PS3_GAME\                      YOU ADD: the PS3_GAME folder from your disc
    input\                             EBOOT.elf, unlocked from your disc by setup
    generated\, src\gen\, analysis\    generated from your EBOOT.elf
    build\                             gt5.exe
    gamedata\, hdd0\, logs\            made when you play
```

<a id="switches"></a>

## Switches

`play.bat` sets defaults, then reads `GT5\settings.bat` (what the launcher and F1 menu write), so those
settings win. Put your own `set "NAME=value"` lines in `settings.bat`; updates keep them. Most are also in
the launcher.

| Variable | Effect |
|---|---|
| `PS3_VIDEO_MODE=1080` | The game's 1080p mode (default). |
| `LD_RES_TARGET=2160` | Render resolution in lines (launcher: Resolution). |
| `LD_A2C=0.5` | Hard edges on fences and tree leaves, as before v0.1.140 (`0`: drawn solid). |
| `PAD_BACKGROUND=1` | Pads keep working when another window has focus. |
| `PAD_TRIGGERS=drive` | Triggers as analog throttle and brake while driving (launcher: Triggers). `PAD_TRACE=2` logs what the game reads. |
| `PAD_STICK_DEADZONE=8` | Round stick dead zone in percent (0-30). Try 12-15 for a drifting stick. |
| `PAD_MENU_ALL_PADS=0` | The F1 menu reads only the first controller. |
| `PAD_RUMBLE_GUARD=0` | Don't stop rumble while the F1 menu is open or the game pauses. `PAD_DS_RUMBLE=0`: no rumble on DualSense / DualShock 4. |
| `PAD_CURSOR_CLIP=1` | Keep the mouse in the window while a controller is used. |
| `PS3_KEYS=...` | Your own keys, see [Your own keys](#keyboard-keys). |
| `PS3_KEYS_ARROWS=split` | Left/Right push the left stick (full lock at once) instead of the d-pad. `both`: always both. |
| `PS3_KEYS_WITH_PAD=0` | Keyboard off while a pad is connected. |
| `PS3_ESC_CONFIRM=0` | Esc quits without asking. |
| `PS3_WHEEL=off` | Don't look for a wheel. Other wheel settings: [wheels](#wheels). |
| `PS3_MOUSE_STEER=1` | [Mouse steering](#mouse-steering). |
| `PS3_COCKPIT_*`, `PS3_OUTSIDE_FOV` | Camera settings, see [Cockpit view](#cockpit-view). |
| `PS3_ASPECT`, `PS3_WINDOW_SIZE` | Screen shape and window size, see the [FAQ](#faq). |
| `PS3_USER_NAME=Jess` | Player name instead of "User". |
| `GT5_LAN=1`, `GT5_LAN_IP`, `GT5_LAN_PEERS`, `GT5_LAN_ID` | [LAN play](#lan-play): on, this PC's address, other PCs' addresses, your name in the room. |
| `PS3_MUTE=1` | No sound. |
| `PS3_CAR_DETAIL=50` | Cars switch to their simpler models at half the game's distance: less work for the processor in races with many cars. `200` = at twice the distance (more detail); 25-400. Also in the F1 menu, Performance page. |
| `LD_WATCH=1` (or **F9**) | Watch mode for B-Spec and replays: draws every other frame, nothing while minimized, lower priority. Turns on after 10 s without input. |
| `LD_SHADERS=wait` | Asynchronous shader loading off. |
| `LD_ASYNC_SHADERS=0` | Build new shaders one at a time on the graphics thread. |
| `LD_FG_ALWAYS=0` | Frame generation only on 3D scenes (by default on every screen). |
| `RSX_SHADER_CACHE_DIR=<dir>` | Shader cache folder (default `scratch\rsx_shader_cache_v2`). |
| `PS3_TEX_DUMP=1` | Dump every texture to `GT5\textures\dump` for texture packs (DirectX 12). See [MODDING.md](MODDING.md#2-textures-and-hd-texture-packs). |
| `PS3_TEX_REPLACE=0` | Ignore `GT5\textures\replace` (HD texture packs). |
| `GT5_MOD_<NAME>=1` | Turn on a game-code mod from `GT5\mods` ([MODDING.md](MODDING.md)). |
| `PS3_THREAD_STATS=0` | No `[threads]` line in `play.err` (by default every 5 s: how busy each kind of thread is; a number sets the period). |
| `GCM_DRAIN_STAT=1` | Timing lines every 5 s in `play.err`. |
| `PS3_HANG_S=8` | Seconds without a new picture before a `[HANG]` report (`0` = none). |
| `PS3_SLOW_FPS=6` / `PS3_SLOW_S=6` | A `[SLOW]` report below that frame rate for that long (`PS3_SLOW_FPS=0` = none). |
| `PS3_VBLANK_THREAD=0` | Frame timing from the drawing loop instead of its own thread. |
| `GT5_TICK_PRIO=0` | Don't put the race's own thread first when the race falls behind real time on a small CPU (`1` = always first). `GT5_TICK_LOG=1` logs the race clock's speed in `play.err`. |
| `SPURS_SLOT_WAKE=0` | Wake every SPU worker for each job. |
| `GT5_NATIVE_MIXER=0`, `GT5_NATIVE_SND=0`, `GT5_NATIVE_GEO=0` | Use the translated PS3 code instead of native PC code for the sound mixer, reverb/EQ or geometry jobs. `=2` runs both and logs differences. |
| `LD_VX_RUN=0`, `LD_REC_BATCH=0`, `LD_REC_WAKE=0` | Turn off three drawing speed-ups (same result, slower). |
| `LD_VX_ASYNC=1`, `LD_VC_RANGE=1` | Two extra drawing speed-ups, off by default. |

Most speed-ups in the patch can be switched off one by one to rule them out; each is described next to its
`getenv` in the patch.

<a id="repo-contents"></a>

## What this repository contains

Only code and scripts written for the port:

- `GT5/patches/ps3recomp.patch`: the changes to ps3recomp (runtime, graphics, SPU, audio, input).
- `GT5/CMakeLists.txt`, `GT5/play.bat`, `GT5/src/`, `GT5/config/`, `launcher/`: the GT5 build and launcher.
- `GT5/scripts/`: the lift, build, test and analysis tools.

It does **not** contain, and must never be given: any part of the game (executables, disc or installed
files, music, textures, models, shaders, save data); code generated from the game (`generated/`, `spu/`,
`src/gen/`); PS3 firmware, system modules or decryption keys. It doesn't link to or explain how to get
any of those.

**Never share what you build.** `gt5.exe` and the generated code contain code recompiled from the game.
Use this only with a game you own. Questions about downloaded copies won't be answered.

**Gran Turismo** is a trademark of Sony Interactive Entertainment. This project is not affiliated with,
endorsed by or connected to Sony Interactive Entertainment or Polyphony Digital.

<a id="modding"></a>

## Modding

Forks are welcome (MIT license). If you make something good, open a pull request or
[show it here](https://github.com/MormonFTP-hub/gt5-recomp/issues/new?template=4-my-fork-or-mod.yml).
[MODDING.md](MODDING.md) covers texture dumps and HD texture packs, game-code mods in `GT5\mods`, and the
graphics, controller and sound code. [CONTRIBUTING.md](CONTRIBUTING.md) has the rules.

<a id="credits"></a>

## Credits

- [ps3recomp](https://github.com/sp00nznet/ps3recomp) and [GT5P](https://github.com/sp00nznet/GT5P) by Ned
  Heller (sp00nznet), MIT licensed; licences in `licenses/`.
- ps3recomp's live D3D12 renderer began as caner (canersaka)'s work for Yakuza: Dead Souls.
- [Project Tourline 5](https://github.com/mathewdouglas/Project-Tourline-5) by Mathew Douglas, another GT5
  port built on ps3recomp, MIT licensed (licence and authors in `licenses/`). From it: freeing the runtime's
  lock slots in long sessions (adapted from its fix), the job system's state in the `[HANG]` report (after
  its stall dump), full hashing of textures the game keeps (after its finding), and the size of the help
  bars' button pictures used by Button symbols. Each place says so in its source.
- [SMAA](https://github.com/iryoku/smaa) by Jorge Jimenez, Jose I. Echevarria, Belen Masia, Fernando Navarro
  and Diego Gutierrez, MIT licensed, unmodified in `GT5/third_party/smaa`.
- [Dear ImGui](https://github.com/ocornut/imgui) by Omar Cornut, MIT licensed, unmodified in
  `GT5/third_party/imgui`: the in-game menu.
- RPCS3, envytools and Mesa's nv30 driver were consulted as references for hardware behaviour.

<a id="license"></a>

## License

MIT (`LICENSE`). The patch modifies ps3recomp, also MIT licensed. FFmpeg is not included; setup downloads an
LGPL build.
