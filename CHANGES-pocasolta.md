# Changes in this modified version of Apollo

This program, **Apollo (pocasolta build)**, is a **modified version of Apollo**, changed by **pocasolta** in December
2026. It is not the official Apollo: please don't ask the official Apollo or Sunshine projects for help with it.

- Apollo: Copyright (C) ClassicOldSong and the Apollo contributors, <https://github.com/ClassicOldSong/Apollo>.
- Apollo is a fork of Sunshine: Copyright (C) LizardByte and the Sunshine contributors, <https://github.com/LizardByte/Sunshine>.
- The live bitrate endpoint is a port of Vibepollo's runtime bitrate endpoint (Nonary/Vibepollo, pull request #273).

Like the original, it is free software under the **GNU General Public License, version 3** (see `LICENSE`). It comes
with **no warranty**. Every original copyright and licence notice is kept unchanged; the third-party notices are in
`NOTICE` and in each folder under `third-party/`.

Base: Apollo `master` at commit `adc5c5a0` (Apollo 0.4.8 plus later fixes, May 2026).
Code changed by this version is marked with `pocasolta:` comments in the source.

## What was changed, and when

| Date | Change | Files |
|---|---|---|
| 2026-12-18 | **Live bitrate for NVENC.** `GET /bitrate?bitrate=<kbps>` on the paired HTTPS port (47984) changes the running stream's encoder bitrate with `nvEncReconfigureEncoder`, without a new encoder, a new stream or a forced key frame (reset + key frame only if the driver refuses). Needs a paired client with the "View" permission. Clamped to 500..500000 kbps and to `max_bitrate`; a raise within 2 s of the last change answers 429. Other encoders ignore it. Also `GET /api/abr/capabilities` = `{"supported":false}` (the client runs its own adaptive loop). | `src/nvhttp.cpp`, `src/stream.cpp/.h`, `src/video.cpp/.h`, `src/nvenc/nvenc_base.cpp/.h`, `src/globals.h` |
| 2026-12-18 | Build fixes for current MSYS2: OpenSSL 4 (opaque `ASN1_STRING` / const X509 names), and an AMD-only H.264 `profile` option from an upstream commit that referred to a field Apollo doesn't have. | `src/crypto.cpp`, `src/video.cpp` |
| 2026-12-18 | `/bitrate` with the value already in use does nothing (lets the client re-send its target after a capture restart). | `src/video.cpp` |
| 2026-12-19 | **Several devices, one extended desktop.** A device that joins an app already running on another device gets its own virtual display (its own resolution and frame rate) placed to the right of the others, so all devices share one Windows desktop instead of mirroring the first screen. Each extra display has its own capture and is removed when that device's stream ends. Config option `extend_displays` (on by default; `extend_displays = disabled` gives Apollo's mirroring back). | `src/process.cpp/.h`, `src/display_device.cpp/.h`, `src/video.cpp/.h`, `src/stream.cpp`, `src/rtsp.cpp/.h`, `src/nvhttp.cpp`, `src/config.cpp/.h` |
| 2026-12-19 | Fix: the reference counter of `safe::shared_t` starts at 0, so a capture held on the heap (an extra display) starts its thread. | `src/thread_safe.h` |
| 2026-12-19 | This notice, the credit in `README.md` and in the web UI's home page; log lines of the extended desktop start with `Extend:`. | `CHANGES-pocasolta.md`, `README.md`, `NOTICE`, `src_assets/common/assets/web/index.html` |
| 2026-12-19 | Named **Apollo (pocasolta build)**: the first log line ("Apollo (pocasolta build), not the official Apollo; version: ... commit: ..."), the web UI home page, `README.md`, `NOTICE`. Local builds put their own commit in that line, and a new commit re-runs CMake's configure step so the version is never an older commit's. Executable, service, install folder and the name devices see are unchanged (`Apollo`), so pairing keeps working. | `src/main.cpp`, `cmake/prep/build_version.cmake`, `src_assets/common/assets/web/index.html`, `README.md`, `NOTICE` |
| 2026-12-19 | The start-up log's support link ("Get support: ...") points to this version's own issues page, <https://github.com/pocasolta01/apollo-pocasolta/issues>, not the official Apollo's. | `cmake/prep/options.cmake` |
| 2026-12-21 | **Paced video sending (off by default).** `pacing_max_bitrate_kbps` spreads the packets of each frame under a rate, never longer than `pacing_max_delay_ms` (default 2 ms) per frame, shared between the devices streaming. `video_send_critical` raises the sending thread's priority. While pacing is on, the log says how long frames took to send and how many packets the device missed. The idea comes from Vibepollo (Nonary/Vibepollo, commits `90b02a16` and `48ad70f6`). | `src/send_pacer.h`, `src/stream.cpp`, `src/config.*`, `tests/unit/test_send_pacer.cpp`, `docs/configuration.md` |
| 2026-12-21 | With no display connected, the wait to restore the display settings logs its state once instead of an error every 5 seconds. | `src/display_device.cpp`, `src/logging.*` |
| 2026-12-21 | `/bitrate` keeps the connection open for a client that asks for it with `Connection: keep-alive`; every other request is closed after the reply as before. | `src/nvhttp.cpp` |
| 2026-12-21 | Closing an HTTPS connection no longer waits for the client's goodbye on the only HTTPS thread (it finishes in the background, 2 s at most): one client that kept its connection open, or lost its link, held up every other HTTPS request. | `src/nvhttp.{h,cpp}` |

## Building

As upstream Apollo (`docs/building.md`). On Windows this version was built with MSYS2 UCRT64 and Node.js:

```
cmake -B build -G Ninja -S . -DCMAKE_BUILD_TYPE=Release -DBUILD_DOCS=OFF -DBUILD_TESTS=OFF
ninja -C build
```

With CMake 4.5, if `build/` is created anew, comment out the `source_group` lines (235-237) of
`build/_deps/boost-src/libs/locale/CMakeLists.txt` before running ninja. The result is `build/sunshine.exe` plus
`build/assets/`. To use it, install the official Apollo first (it brings the service, the SudoVDA virtual display
driver and the controller driver), then replace its `sunshine.exe` and `assets` folder with the built ones.
