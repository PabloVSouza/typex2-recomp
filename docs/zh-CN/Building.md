<!-- translated from docs/Building.md at 4f5b983 -->

# 从源码构建

> **本译文对应 2026-12-18 的英文版。** 本页可能不是最新版本，最准确、最新的信息请参阅[英文页面](../Building.md)。 <!-- i18n-notice -->

大多数玩家用不到这些：[启动器](Launcher.md)会从发布版本构建一切。本页面向开发：从代码检出构建重编译器、运行时和游戏。

## 桌面（macOS、Linux、Windows） {#desktop-macos-linux-windows}

重编译器及其工具是 Rust 写的：无论哪个系统，都先用 [rustup](https://rustup.rs)（stable）安装 Rust。
CMake 会为它们调用 cargo，所以 `cmake --build` 仍像以前一样构建全部内容；在检出目录的顶层运行
`cargo build --release` 只构建 Rust 程序（输出到 `target/`）。

macOS：

```sh
brew install sdl3 ffmpeg ninja pkg-config     # unicorn too, for tools/lifttest
cmake -S . -B build -G Ninja
cmake --build build --target x2recomp
build/recompiler/x2recomp "<game dir>/game.exe" games/kof12/gen
cmake -S . -B build && cmake --build build
```

Linux（Ubuntu 24.04；其他发行版需要相同的软件包）：软件包列表见
[`.github/workflows/ci.yml`](../../.github/workflows/ci.yml) 中的 `linux` 任务。系统没有 SDL3 时，会从固定的发布版本构建 SDL3。

Windows：使用 MSYS2 的 CLANG64 环境，安装同一文件中 `windows` 任务列出的软件包，再加上 rustup 的 MSVC 工具链（CMake 会在 `%USERPROFILE%\.cargo\bin` 中找到 `cargo`）。Windows 移植版能在 CI 中构建，但还没有运行过任何游戏。

游戏被重编译到 `games/<id>/gen`：`kof12`、`kof13`、`kof13cl`（XIII
Climax）、`kof98um`、`kofmira`、`ssf4ae`、`bbcs`、`bbct`（BlazBlue Continuum
Shift / Calamity Trigger）。KOF '98 UM 从 `launcher.exe` 启动：把这个文件交给 x2recomp；运行时两个名字都能找到。生成的代码永远不会提交（那是游戏的代码）。

构建会为每个 `games/<game>/gen` 生成 `build/x2-<game>`，生成 RetroArch
core `build/typex2_libretro.dylib` / `.so`（用 `-DX2_LIBRETRO=OFF` /
`-DX2_STANDALONE=OFF` 跳过其中之一），以及 `build/x2-player`，即启动器的宿主程序（`x2-player <game dir> --game-lib <library>`）。`-DX2_GAMES_DIR=<folder>`
从 `games/` 以外的文件夹获取生成的代码。
`-DX2_GEN_LTO=ON` 用 ThinLTO 构建生成的代码（Android 上的默认设置，在那里能节省游戏线程 10-30 % 的时间）。每款游戏的 LTO 链接会占用所有核心和数 GB 内存，所以链接一次只运行一个。

Chaos Breaker 的音乐是 MIDI：它的构建内嵌了一个 General MIDI SoundFont
（GeneralUser GS，32 MB），CMake 会将其下载一次到 `build/soundfont`，并校验其 SHA-256。`-DX2_SOUNDFONT_FILE=<GeneralUser-GS.sf2>`
改用本地副本（离线构建）。

渲染器：macOS 上是 Metal，Linux 和 Windows 上是 Vulkan（OpenGL 作为后备）；`X2_RENDERER=gl` 在任何平台上选择 OpenGL。当 RetroArch 的视频驱动为 `vulkan` 时，RetroArch core 用 Vulkan 绘制（Android、Linux、Windows；它从 RetroArch 获取 Vulkan 函数，不链接任何 Vulkan 库，`-DX2_CORE_VULKAN=OFF` 可将其去掉），否则用 OpenGL；在 macOS 上只用 OpenGL。

## 运行 {#running}

```sh
build/x2-kof12 "<KOF XII folder>"     # -f fullscreen, -v / -vv / -vvv logs
build/tools/retro_host build/typex2_libretro.dylib "<game folder>"   # the core, without RetroArch
```

按键、手柄和按键布局：[操作](Controls.md)。用于日志、捕获和实验的环境开关：[调试](Debugging.md#switches)。

桌面版 RetroArch core：把它和
[`tools/libretro/typex2_libretro.info`](../../tools/libretro/typex2_libretro.info)
复制到 RetroArch 的 cores 文件夹。

## Android {#android}

[Android 与 RetroArch](Android-and-RetroArch.md#building)：NDK 和 SDK
build-tools，不需要 Gradle；所有游戏共用一个 APK，外加 RetroArch core。

## 工具（`tools/`） {#tools-tools}

- `arc`：解包 `gamediskimg.arc`。
- `kofarc`：列出并提取 KOF XIII 的 `media.kof`，用游戏的 `TypeXmulti/txac` 密钥解密 TXAC 条目。
- `lifttest`：将 lifter 与 Unicorn 对比的差分测试（Unicorn 通过 pkg-config 查找）。先从游戏生成测试，再构建并运行：
  `build/recompiler/x2recomp <game.exe> build/lifttest/tests.c`,
  `cmake -S . -B build && cmake --build build --target lifttest`,
  `build/tools/lifttest <game.exe> [trials] [filter]`.
- `fxdump`：列出文件（例如 `game.exe`）中已编译的 D3DX effect。
- `shadertest`：离线翻译一个文件夹中转储出的 shader
  （[调试](Debugging.md#switches)，`X2_SHADER_DUMP`）。
- `retro_host`：一个用于测试 core 的极简 libretro 前端；
  `--next <game folder>`（可重复）在游戏之间像 RetroArch 那样关闭并重新打开 core，用来测试切换游戏；`--reset N,M` 在这些帧调用 Restart；`--state s600,l900` 保存并读取状态；`--option K=V` /
  `--option-at N:K=V` 像菜单那样修改 core 选项；`--touch F1-F2:x,y` 在这些帧之间保持一个触摸（以画面比例表示）。
- `android/`（APK 打包、FFmpeg 交叉构建）、`es-de/`（ES-DE 系统文件）、`libretro/`（core 的 info 文件）、`version.sh`、`lint.sh`。

启动器：[启动器 → 开发](Launcher.md#developing)。带工具包（kit）的发布式应用：`launcher/scripts/stage-kit.sh && cd launcher && npx tauri build --config src-tauri/tauri.release.conf.json`。

## 参与贡献 {#contributing}

欢迎提交改动：[参与贡献](Contributing.md) 说明了如何提交、拉取请求在打开前需要满足什么，以及为什么提交到主仓库比维护一个分叉更好。

AI 代理和人类：请阅读 [`CLAUDE.md`](../../CLAUDE.md)（也是 `AGENTS.md`）了解项目规则。代码风格是只对新增和修改的行应用 `.clang-format`
（`tools/lint.sh format`、`tools/lint.sh fix`）；查找 bug 的检查是
`.clang-tidy`（配置 `build/` 后运行 `tools/lint.sh tidy`）；编辑器遵循
`.editorconfig`。CI 为每个发布标签构建 Linux、macOS 和 Windows（或手动触发：Actions → CI → Run workflow）。

## 版本与发布 {#versions-and-releases}

`tools/version.sh` 在每个包含版本号的文件中保持同一个版本（CI 会检查它们是否一致）。一次发布：`tools/version.sh set X.Y.Z`，在
[`CHANGELOG.md`](../../CHANGELOG.md) 中加一个带日期的小节，一次提交，然后 `git tag vX.Y.Z` 并推送该标签。[`.github/workflows/release.yml`](../../.github/workflows/release.yml) 会将标签与版本号核对，为 macOS、Linux 和 Windows 构建启动器，并以 changelog 中的该小节作为说明发布版本。
`vX.Y.Z-rc.N` 标签生成预发布版本。之后 `tools/discord_release.sh` 将其发布到 Discord 服务器的 #releases 频道（`DISCORD_RELEASES_WEBHOOK` secret）：内容为同一小节中的摘要、What's new（每个 `**Label:**` 段落或列表一个要点）和 Known
issues。`DRY_RUN=1 tools/discord_release.sh vX.Y.Z` 显示帖子内容；`gh workflow run discord-release.yml -f tag=vX.Y.Z` 再发一次。
