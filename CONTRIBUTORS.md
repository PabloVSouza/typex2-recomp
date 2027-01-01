# Contributors

Who has contributed to typex2-recomp, and with what. Code taken from others keeps its
authorship in the git history; each release's notes thank the people whose work it
carries. Want to be on this list? See [Contributing](docs/Contributing.md).

## Project

| Who | What |
|---|---|
| [PabloVSouza](https://github.com/PabloVSouza) (Pablo Souza) | Author and maintainer: recompiler, runtime, renderers, launcher, Android app, RetroArch core, documentation |

## AI coding assistants

Much of the engineering, testing and documentation was done with an AI coding model working
under the maintainer's direction and review; its commits carry a `Co-Authored-By` line.

| Assistant | What |
|---|---|
| Claude Opus 5.5 (`noreply@anthropic.com`) | Implementation, reverse engineering of the games, testing and documentation, co-author of most commits |

## Code from pull requests and forks

| Who | What | Where |
|---|---|---|
| [neneHC](https://github.com/neneHC) | KOF XII's missing characters on Linux (an evaluation-order bug in the shader translator that GCC exposed); DXT textures loaded at another size or with a colour key (`D3DXLoadSurfaceFromMemory`, which SSF4 uses too); the RetroArch core's Linux build; the launcher's game page on WebKitGTK | Fork commits [`bd13ab6`](https://github.com/neneHC/typex2-recomp/commit/bd13ab6), [`6747bf6`](https://github.com/neneHC/typex2-recomp/commit/6747bf6); in 0.10.0 |
| Ronaldo Barbosa (in [neneHC](https://github.com/neneHC)'s fork) | The idea of mapping the panel's two spare buttons as KOF buttons E and F, for 6-button sticks; reimplemented as `e` / `f` in `X2_PAD` and the launcher | Fork commit [`11c419e`](https://github.com/neneHC/typex2-recomp/commit/11c419e); in 0.9.7 (`8ef5457`) |
| [yazinnnn](https://github.com/yazinnnn) | The RetroArch core's sound by elapsed time, so hit-stop, slow motion and stalls no longer starve the frontend's audio buffer (`platform_libretro.c`); performance-cluster thread affinity (`X2_BIG_CORES=cluster`, `thread.c`); the core's frame pacer (`X2_PACE_HZ`, `platform_libretro.c`); the read-only asset cache and readahead (`X2_FILECACHE_MB`, `hle/k32_file.c`); GLES 3 builds for Linux ARM handhelds (`X2_GLES`, CMake); GL / GLES state caching and `DrawPrimitiveUP` batching (`gfx_gl.c`, `gfx_gl_draw.c`) | PRs [#24](https://github.com/PabloVSouza/typex2-recomp/pull/24), [#25](https://github.com/PabloVSouza/typex2-recomp/pull/25), [#26](https://github.com/PabloVSouza/typex2-recomp/pull/26), [#27](https://github.com/PabloVSouza/typex2-recomp/pull/27), [#28](https://github.com/PabloVSouza/typex2-recomp/pull/28), [#29](https://github.com/PabloVSouza/typex2-recomp/pull/29) |

## Reports that led to fixes

Players whose bug reports and tests found problems that are now fixed.

| Who | What |
|---|---|
| [alex2005jp](https://github.com/alex2005jp) | 4:3 full-screen resolutions ([#15](https://github.com/PabloVSouza/typex2-recomp/issues/15)), Samurai Shodown's missing blood ([#16](https://github.com/PabloVSouza/typex2-recomp/issues/16)), KOF XII's difficulty ([#17](https://github.com/PabloVSouza/typex2-recomp/issues/17)), full screen on a CRT ([#19](https://github.com/PabloVSouza/typex2-recomp/issues/19)), the portable Windows download ([#21](https://github.com/PabloVSouza/typex2-recomp/issues/21)), Gouketsuji's crash on Windows ([#23](https://github.com/PabloVSouza/typex2-recomp/issues/23)), Samurai Shodown's black intro with OpenGL and Vulkan ([#31](https://github.com/PabloVSouza/typex2-recomp/issues/31)), movie sound stopping partway ([#30](https://github.com/PabloVSouza/typex2-recomp/issues/30)) |
| [superm3dic15-ctrl](https://github.com/superm3dic15-ctrl) | Controller input reaching the launcher behind the game ([#18](https://github.com/PabloVSouza/typex2-recomp/issues/18)) |
| [ojenarjayson1126](https://github.com/ojenarjayson1126) | KOF 2002 UM's button layout ([#22](https://github.com/PabloVSouza/typex2-recomp/issues/22)) |
| [gorgiGas1978-max](https://github.com/gorgiGas1978-max) | Gouketsuji's sound ([#13](https://github.com/PabloVSouza/typex2-recomp/issues/13)) |
| [jnanam](https://github.com/jnanam) | Tests of many games on Windows ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)), a Debian Trixie package ([#10](https://github.com/PabloVSouza/typex2-recomp/issues/10)) |
| [evilyashiro666-art](https://github.com/evilyashiro666-art) | Building a game on Windows ([#8](https://github.com/PabloVSouza/typex2-recomp/issues/8)) |
| [th0rig](https://github.com/th0rig) | Android storage access ([#4](https://github.com/PabloVSouza/typex2-recomp/issues/4)), Vulkan on Android ([#3](https://github.com/PabloVSouza/typex2-recomp/issues/3)) |
| A Windows player (account since deleted) | BlazBlue: Calamity Trigger's crash and graphics glitches ([#6](https://github.com/PabloVSouza/typex2-recomp/issues/6), [#7](https://github.com/PabloVSouza/typex2-recomp/issues/7)) |
