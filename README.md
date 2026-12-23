# Apollo (pocasolta build)

**Apollo for Windows with live bitrate changes and several devices on one extended desktop.**

> [!WARNING]
> **This is not the official Apollo.** It is a modified version of [Apollo](https://github.com/ClassicOldSong/Apollo)
> (ClassicOldSong), itself a fork of [Sunshine](https://github.com/LizardByte/Sunshine) (LizardByte). **Modified by
> pocasolta (2026).** Please don't ask the official Apollo or Sunshine projects for help with it: report problems in
> [this repository's issues](https://github.com/pocasolta01/apollo-pocasolta/issues). An official Apollo update replaces
> it. Free software under the GNU GPL v3, with no warranty.

**[⬇ Windows build](https://github.com/pocasolta01/epsilon/releases/latest)** (`apollo-pocasolta-<build>-windows.zip`, in
Epsilon's releases) · [Install](#install) · [Español](#español) · [Credits](#credits) · [Tested on](#tested-on) ·
[All changes](CHANGES-pocasolta.md)

## What you get over the official Apollo

- **Live bitrate (NVIDIA NVENC).** A paired client can change the running stream's bitrate with
  `GET /bitrate?bitrate=<kbps>`. The encoder is reconfigured in place: no new stream, no black screen, no forced key
  frame. Answers in milliseconds; a raise within 2 s of the last change is refused (429) so the driver is never
  hammered. Used by [Epsilon](https://github.com/pocasolta01/epsilon) for its manual and automatic bitrate.
- **Several devices, one extended desktop.** When a second device joins a running app it gets **its own virtual display**
  (its resolution and frame rate) to the right of the first, instead of a scaled copy of the first screen. All screens
  form one Windows desktop: drag a window from the phone's screen to the tablet's. Each device keeps the same monitor
  identity, so Windows remembers its scale. Turn it off with `extend_displays = disabled`.
- **Steadier sending, off by default** (idea from [Vibepollo](https://github.com/Nonary/Vibepollo)). Apollo sends each video
  frame as one very fast burst, which a slow connection can drop. `pacing_max_bitrate_kbps = 150000` in `sunshine.conf`
  spreads it out. In our tests it cut lost video parts by about two thirds behind a slow link with a small buffer; on a
  good home network it only added about 2 ms a frame. So try it only if your connection loses frames.
- **One slow client no longer holds up the others:** closing a secure connection happens in the background.
- **Newer base:** Apollo `master` of May 2026 (0.4.8 plus later fixes), built with current MSYS2 (OpenSSL 4).
- **Same as Apollo otherwise:** virtual display, permissions, clipboard, server commands. Moonlight, Artemis and other
  clients work as before; they just don't use `/bitrate`.

## Install

You need Windows and the official Apollo installed first (it brings the service, the SudoVDA virtual display driver
and the controller driver). Live bitrate needs an NVIDIA GPU.

1. Install the official [Apollo](https://github.com/ClassicOldSong/Apollo/releases).
2. Download and unzip `apollo-pocasolta-<build>-windows.zip` from
   [Epsilon's releases](https://github.com/pocasolta01/epsilon/releases/latest).
3. In PowerShell **as administrator** (first line: where you unzipped it):
   ```powershell
   $new = "C:\Users\<you>\Downloads\apollo-pocasolta-5"
   Stop-Service ApolloService
   cd "C:\Program Files\Apollo"
   Rename-Item sunshine.exe sunshine.exe.orig
   Rename-Item assets assets.orig
   Copy-Item "$new\sunshine.exe" .
   Copy-Item "$new\assets" . -Recurse
   Start-Service ApolloService
   ```
   Settings and paired devices (`config`) are not touched.
4. Apollo web page → Clients: give each new device "Launch Apps" (and mouse / keyboard if wanted).
5. Allow Apollo through the firewall on private networks if Windows asks.

**To go back:** stop the service, delete `sunshine.exe` and `assets`, rename the `.orig` ones back, start the service.
**Updates:** new builds come with Epsilon's releases; repeat steps 2–3.

**Tip, no black bars:** `headless_mode = enabled` in `sunshine.conf` makes every device stream on a virtual display
shaped like its screen (an Apollo option).

## Español

**Apollo (pocasolta build)** es una versión modificada de Apollo **por pocasolta (2026)**. **No es el Apollo oficial:**
no pidas ayuda a los proyectos oficiales de Apollo o Sunshine; los problemas, en
[las issues de este repositorio](https://github.com/pocasolta01/apollo-pocasolta/issues). Añade la tasa de bits en vivo
(NVIDIA NVENC, para [Epsilon](https://github.com/pocasolta01/epsilon)) y varios dispositivos en un mismo escritorio
extendido.

**Instalar:**
1. Instala primero el [Apollo](https://github.com/ClassicOldSong/Apollo/releases) oficial.
2. Descarga y descomprime `apollo-pocasolta-<build>-windows.zip` de las
   [versiones de Epsilon](https://github.com/pocasolta01/epsilon/releases/latest).
3. En PowerShell **como administrador**, los mismos comandos de arriba, con
   `$new = "C:\Users\<tu usuario>\Downloads\apollo-pocasolta-5"`. Los ajustes y dispositivos emparejados no se tocan.
4. Web de Apollo → Clients: da a cada dispositivo nuevo "Launch Apps" (y ratón / teclado si quieres).
5. Si Windows pregunta, deja pasar Apollo por el cortafuegos en redes privadas.

**Volver atrás:** para el servicio, borra `sunshine.exe` y `assets`, quita el `.orig` a los antiguos y arranca el
servicio. **Actualizar:** las versiones nuevas van con las de Epsilon; repite los pasos 2 y 3.

## Credits

| Feature | Original work by pocasolta | Code or idea from (licence) |
|---|---|---|
| The program itself | Naming, notices, build fixes for OpenSSL 4 | [Apollo](https://github.com/ClassicOldSong/Apollo) by ClassicOldSong ([GPL-3.0](https://github.com/ClassicOldSong/Apollo/blob/master/LICENSE)), a fork of [Sunshine](https://github.com/LizardByte/Sunshine) by LizardByte ([GPL-3.0](https://github.com/LizardByte/Sunshine/blob/master/LICENSE)) |
| Live bitrate `/bitrate` | Hand port onto Apollo; no forced key frame on a change, raises limited to one per 2 s, the same value again does nothing | Ported from [Vibepollo](https://github.com/Nonary/Vibepollo)'s runtime bitrate endpoint (Nonary's Apollo fork; endpoint by AsafMah, [PR #273](https://github.com/Nonary/Vibepollo/pull/273); [GPL-3.0](https://github.com/Nonary/Vibepollo/blob/master/LICENSE)) |
| Several devices, one extended desktop | Design and code: a virtual display per joining device, extended topology, one capture per screen, clean removal, fix for a crash when a second device joins | Idea of one virtual display per client from Vibepollo's "Remote Monitor" (rebuilt, not ported); Apollo's virtual display code (ClassicOldSong); [libdisplaydevice](https://github.com/LizardByte/libdisplaydevice) (LizardByte, [AGPL-3.0](https://github.com/LizardByte/libdisplaydevice/blob/master/LICENSE)) |
| Steadier sending | Written for Apollo, shared between the devices streaming, with a delay limit per frame | Idea from [Vibepollo](https://github.com/Nonary/Vibepollo) (Nonary, commits 90b02a16 and 48ad70f6; [GPL-3.0](https://github.com/Nonary/Vibepollo/blob/master/LICENSE)) |
| Virtual displays | | [SudoVDA](https://github.com/SudoMaker/SudoVDA) by SudoMaker (MIT / CC0), installed by the official Apollo |
| Testing | All tests below | |

Changed code is marked with `pocasolta:` comments; the dated list is in [`CHANGES-pocasolta.md`](CHANGES-pocasolta.md).
Thank you to all of them.

**How it was made:** code written with an AI assistant (Claude, by Anthropic), directed, reviewed and tested on
real devices by pocasolta.

## Tested on

Tests by pocasolta, December 2026, builds 2 to 5, with [Epsilon](https://github.com/pocasolta01/epsilon) as the client.

**Equipment**

| Device | Role | Screen / stream | Network |
|---|---|---|---|
| Gaming PC, Windows 11, NVIDIA RTX 5080 | Host, NVENC H.264 / HEVC / AV1 (HEVC used) | Main monitor 2560×1440; virtual displays per device | 2.5 GbE wired |
| Samsung Galaxy S26 Ultra | Client | 3120×1440 @ 120 fps | Wi-Fi 7, mobile data |
| Samsung Galaxy A16 | Client | 2340×1080 @ 90 fps | Wi-Fi 5 |
| Android emulator | Second device, throttled links | 1280×720 @ 60 fps | Emulated |
| UniFi Dream Router 7 + Express 7 | Home network | Wi-Fi 7, 5 and 6 GHz | 2.5 GbE wired backhaul |

**Results**

| Test | Result |
|---|---|
| Live bitrate on the RTX 5080 | **59 changes in two streams, none needed a reset or key frame**; answers in 6–29 ms (emulator on the same PC) |
| Manual changes from the S26 Ultra through Tailscale | Encoder 7.3 → 50 Mbps in 181 ms and 50 → 5 Mbps in 160 ms; 0 frames lost, no key frame |
| Automatic bitrate on mobile data with game-like motion | Every cut reached the encoder within a second, also with the link full; **0 frames lost in 90 s** |
| Automatic bitrate on Wi-Fi | Climbed to 80 Mbps at 3120×1440 @ 120 fps; 0 loss |
| Two devices, one extended desktop | A16 (2340×1080) + emulator (1280×720): **one 3620×1080 desktop**, a window half on each device; either device can leave first, the other keeps streaming; the main monitor comes back at the end |
| Rumble through Apollo's virtual Xbox 360 pad | Felt on an Xbox Wireless Controller on the S26 Ultra |
| Swap into a real Apollo install | Up in 3 s, all 5 paired devices kept, NVENC H.264 / HEVC / AV1 found |
| Public Windows zip from the release | First log line names the build; A16 streamed full screen with no bars, a live cut applied (encoder 7.3 → 4.6 Mbps), 0 lost |

**Not tested yet:** two real phones or tablets on one extended desktop at the same time (tested with a phone and the
Android emulator), AMD or Intel encoders, HDR on the extra screens.

**Known limits**

- Live bitrate works with NVENC only; other encoders ignore `/bitrate`.
- Extended desktop: input (mouse, keyboard, touch) and audio are shared by all devices, as in Apollo. A new screen always
  goes to the right. If the first device leaves, its screen stays (unseen) until the app ends. No HDR on extra screens.
  Up to 10 virtual displays (SudoVDA's limit).

## Licence

GNU General Public License v3 ([`LICENSE`](LICENSE)), like Apollo and Sunshine. **No warranty.** Modified by pocasolta
(2026); every original copyright notice is kept, third-party notices in [`NOTICE`](NOTICE) and `third-party/`. Source:
this repository, and `apollo-pocasolta-source.zip` in [Epsilon's releases](https://github.com/pocasolta01/epsilon/releases).

## Original README

This build is based on Apollo: see [Apollo's own README](https://github.com/ClassicOldSong/Apollo#readme) for
everything it does, and [Sunshine's documentation](https://docs.lizardbyte.dev/projects/sunshine) for configuration.
Their support and download links are for the official programs, not this build.
