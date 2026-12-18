# Third-party software

typex2-recomp is licensed under the GNU General Public License, version 3 or
(at your option) any later version: see [LICENSE](LICENSE). Its builds include
or link the following projects, under their own licenses.

| Project | Used for | License |
|---|---|---|
| [SDL 3](https://github.com/libsdl-org/SDL) (release-3.4.20) | windows, input, audio; the Android game activity | zlib |
| [FFmpeg](https://ffmpeg.org) | game movies (WMV) | LGPL-2.1-or-later as built for Android (`tools/android/build_ffmpeg.sh`, no GPL parts); desktop builds use the platform's package, whose configuration may make it GPL |
| [Capstone](https://github.com/capstone-engine/capstone) (5.0.6, built into `x2recomp` from the copy in the [`capstone-sys`](https://crates.io/crates/capstone-sys) crate) | x86 disassembly in the recompiler | BSD-3-Clause |
| The recompiler's and tools' Rust crates: `capstone-sys`, [`flate2`](https://crates.io/crates/flate2) (zlib streams in `arc`), [`cc`](https://crates.io/crates/cc) (build scripts) | the recompiler, `arc`, `kofarc` | MIT and/or Apache-2.0 (see `Cargo.lock`) |
| [Unicorn](https://www.unicorn-engine.org) and its [`unicorn-engine`](https://crates.io/crates/unicorn-engine) bindings | `tools/lifttest` only, a developer test linked against the system's Unicorn (not part of any release) | GPL-2.0 |
| [glslang](https://github.com/KhronosGroup/glslang) (16.6.0) | shader compilation for Vulkan | BSD-3-Clause, with parts under Apache-2.0 and other permissive licenses (see its `LICENSE.txt`) |
| [Vulkan-Headers](https://github.com/KhronosGroup/Vulkan-Headers) (vulkan-sdk-1.4.363.0) | the Vulkan API declarations for the desktop RetroArch core, fetched when the system has none | Apache-2.0 or MIT |
| [stb_truetype](https://github.com/nothings/stb) (`runtime/src/third_party`) | font rendering on Android, Linux and Windows | public domain or MIT |
| [zlib](https://zlib.net) (1.3.1) | PNG reading and writing; the system's when present, else built from its release (the launcher's Windows toolchain has none) | zlib |
| [TinySoundFont](https://github.com/schellingb/TinySoundFont) (`runtime/src/third_party`: `tsf.h`, `tml.h`) | MIDI music (DirectMusic): the synthesizer and the MIDI file reader | MIT |
| [GeneralUser GS](https://schristiancollins.com/generaluser.php) 2.0.3 by S. Christian Collins | the General MIDI SoundFont embedded in games with MIDI music (Chaos Breaker); downloaded at build time from the project's own copy | GeneralUser GS License v2.0: free to use, modify and redistribute |
| [libretro API headers](https://github.com/libretro/RetroArch) (`runtime/src/libretro`) | the RetroArch core | MIT |
| [VitePress](https://vitepress.dev) and its npm packages | building the documentation site from `docs/` (not part of any release) | MIT (see `docs/package-lock.json`) |
| [Tauri](https://tauri.app) and the launcher's Rust crates and npm packages | the launcher and the Android app | mostly MIT and/or Apache-2.0 (see `launcher/src-tauri/Cargo.lock` and `launcher/package-lock.json`) |

No game files and no recompiled game code are part of this project or its
releases: games are recompiled on your own computer from your own files.
