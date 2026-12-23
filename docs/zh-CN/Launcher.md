<!-- translated from docs/Launcher.md at 79c41eb -->

# 启动器

> **本译文对应 2026-12-21 的英文版。** 本页可能不是最新版本，最准确、最新的信息请参阅[英文页面](../Launcher.md)。 <!-- i18n-notice -->

![Mac 上启动器的游戏库](../images/launcher-library.jpg)

启动器是一个适用于 macOS、Linux 和 Windows 的桌面应用，在 Android 上则是 Type X2
应用。在电脑上，它无需终端就能把你拥有的游戏转换成原生构建：

- **用于本机**，从启动器中游玩；
- **用于其他平台**：Android 版 RetroArch core、Android 应用的游戏包，或本机的
  RetroArch core。

在 Android 上它负责游玩：游戏库来自 ES-DE 的 ROMs 文件夹，每款游戏的代码来自其
游戏包（[Android 与 RetroArch](Android-and-RetroArch.md#the-app)）。

它是一个 Tauri 应用（Rust 后端，React 前端），位于 `launcher/`。

## 功能 {#what-it-does}

| 页面 | |
|---|---|
| 游戏库 | 添加游戏文件夹，或扫描一个包含多个游戏文件夹的文件夹（向下搜索 4 层；跳过隐藏文件夹；每款游戏以找到的第一份为准）。游戏通过其 `game.exe` / `launcher.exe`（PE 映像大小和入口点）识别，因此文件夹名称无关紧要。尚不支持的游戏也会以其文件夹名称列出，标为 *暂不支持*。 |
| 设置 | 分为几个标签页。**常规：** 语言、更新（见下文）、带有 **更改…** 的数据文件夹（[数据文件夹](#the-data-folder)）以及 **添加到 PATH**，它把 `x2-player` 加入用户的 PATH（[不通过启动器游玩](#playing-without-the-launcher)）。**构建**（桌面版）：构建任务和 Android NDK。**控制器：** 所有游戏的操作设置（`pages/settings/ControlsSettings.tsx`，在 `config.json` 中保存为 `Controls`）：每名玩家的控制器（`device`、`device2`：按 `x2-player --list-pads` 给出的名称指定的控制器，或键盘；对每款游戏写为 `X2_PLAYER1` / `X2_PLAYER2`）、按键名称、布局（使用游戏默认布局的手柄，或者街机摇杆：一排 4 键、3 + 3、4 + 4、L1 / L2 在前的 4 + 4，`STICK_PRESETS`；对所有类别的游戏一次设置，图示随之变化：`art`、`art2`）、每类游戏的布局（`games::family`：kof、sf4、bb；`pads`，以及玩家 2 单独设置时的 `pads2`，`own2`）和键盘（`keys`，每名玩家画在一个键盘上，`KeyboardMap`）。游戏会跟随这些设置，除非它有自己的操作设置（`GameSettings::own_controls`；在旧版设置中未设置时：若设置过布局或按键，则视为自己的设置）；`GameSettings::resolved` 给出它实际使用的设置，写入其 `x2.env`，第一行（`FROM_CONTROLS`）让 Android 读回该文件时游戏仍保持跟随。保存此页面会重写所有跟随它的游戏。单独设置的游戏会被列出，每一个都可以重新跟随。 |
| 游戏 | 为本机构建或重新构建、开始游戏 / 停止、显示选项（全屏、垂直同步、FPS 计数器、渲染倍数、有 SD 模式的游戏的分辨率、宽高比、用于 CRT 的全屏显示模式；在 Android 上还有触控手柄及其按钮：本项目的布局、Neo Geo 或自定义，两排各四个，保存为 `X2_TOUCH_BUTTONS`）、手柄布局（每款游戏的预设；玩家手柄或街机摇杆的图示（一排 4 键、3 + 3、4 + 4、L1 / L2 在前的 4 + 4：`padArt.ts` 中的 `STICK_ROWS`，其中还有每个游戏类别在各种摇杆上的布局，由 *使用此游戏的布局* 应用），图中的手柄标出每个按键在游戏中的功能，按住的按键会点亮，点击某个按键可选择它的动作；在窄页面中，即竖屏握持的手机和平板上，只显示手柄，下方是它的按键列表；或者逐个动作设置：分配，然后按下手柄按键；保存为一行 `X2_PAD`。按键名称跟随所连接的手柄：Xbox 或 PlayStation，根据 Gamepad API 给出的名称区分（`gamepad.ts` 中的 `padKind`），或手动选择并记住；尚未检测到手柄时两者都显示。在 Android 上，应用会把每个手柄按键和扳机直接传给页面，因此 Android 不认识的、L2 / R2 为扳机的摇杆也能分配），在桌面版上，在手柄旁边的键盘标签页中设置两名玩家的按键（点击一个键，再按下新的键；保存为 `X2_KEYS`，只包含与默认值不同的条目；方向键会被捕获，而不会触发页面导航），日志详细程度以及额外的 `X2_*` 开关。 |
| 导出 | 选择一个目标和若干游戏；结果放在启动器的 `exports/<target>/` 文件夹中。Android 导出可以直接发送到已连接的设备（USB 调试，或已与 `adb` 配对的无线调试）：**发送到设备** 把游戏包放进 Type X2 应用的文件夹（应用打开时会安装它们），或把 core 复制到 `RetroArch/downloads/`，供 RetroArch 的 *Install or Restore a Core* 使用。 |
| 构建工具 | 构建所需的工具、每个工具的来源、下载以及删除。Android 的 platform tools（`adb`，用于发送到设备）也在这里下载，或者来自 Android SDK。 |
| 日志 | 游戏的输出和构建工具的输出。**报告问题** 会复制一份报告（启动器版本、系统、每款游戏的构建状态、两份日志的最后 200 行；主文件夹显示为 `~`），并打开一个新的 GitHub issue 以便粘贴。 |
| 关于 | 介绍启动器是什么：禁止盗版的政策（[政策](Policy.md)）、可选的支持本项目的链接（与 `.github/FUNDING.yml` 相同），以及当前安装（版本、套件）。它的设置在设置页面中。 |

**游戏图片。** 游戏库卡片和游戏页面会为每款游戏显示图片：优先使用用户自己用 ES-DE 抓取的媒体（fanart、截图、标题画面、miximage，然后是封面，以游戏文件夹命名，位于 ES-DE 的媒体文件夹：`~/ES-DE/downloaded_media`，Android 上为 `/storage/emulated/0/ES-DE/downloaded_media`，或 ES-DE 中设置的 MediaDirectory），否则使用 libretro 缩略图服务器（`thumbnails.libretro.com`，RetroArch 所用的服务器；请求中只包含游戏名称）上该游戏家用机移植版的图片，只获取一次，保存到数据文件夹的 `art/` 中。两者都没有时，卡片显示纯色背景；刷新会重新加载图片。窄窗口（竖屏握持的平板）中，侧边栏显示为一列图标；标志旁的按钮可以把它收起（全屏模式，会被记住），只留下标志和这个按钮，再按一次即可恢复，游戏库则占满宽度。`art.rs`。

**控制器。** 启动器可以用手柄（或方向键）操作：十字键或左摇杆移动到该方向上最近的控件，A 按下它，B 关闭菜单或返回游戏库（Android 的返回键作用相同，并且只有在游戏库中才会退出应用）。一张游戏卡片是一个停靠点：A 开始游戏（无法在此启动时打开其页面），X 打开其页面。按下手柄按键（或方向键）后，所有控件都以相同方式突出显示，而不显示焦点轮廓：获得焦点的控件保持完全不透明并略微放大，页面或侧边栏中的其他控件变淡，直到下一次触摸或点击。获得焦点的控件在页面滚动时保持在页面中间；向上或向下而该方向已没有控件时，页面会滚动；手柄会让启动器进入全屏模式（每次会话一次）；此后菜单会在页面上短暂显示：从页面最左侧的控件向左或按 Y 打开菜单并移入其中，回到页面（向右、B、Y 或选择一个页面）会再次隐藏它。标志旁的菜单按钮（可以用十字键到达）可让它保持打开。在游戏运行时，或启动器不是当前焦点窗口时，它会忽略手柄：Gamepad API 也会把按键报告给后台窗口（[#18](https://github.com/PabloVSouza/typex2-recomp/issues/18)）。`useControllerNav.ts`、`spatialNav.ts`。在 Android 上，启动器会请求显示屏的最高刷新率（测试平板上为 90 Hz），游戏仍保持 60。

**更新。** 启动器在启动时以及每六小时向 GitHub 查询最新发布（设置 → 常规 → 更新 可以关闭此功能；立即检查 在任何情况下都可用）。有更新版本时会显示一个横幅，附带其更新说明（不含 HTML 和图片的 Markdown）以及一个指向其发布页面的按钮；启动器不会下载或安装任何东西。候选发布版本（其标签由 `release.yml` 以 `X2_RELEASE_TAG` 写入）也会得知更新的候选版本。`updates.rs`。

**Discord。** 游戏在桌面上运行时，如果 Discord 桌面应用正在运行，玩家的 Discord 个人资料会显示“正在玩 Type X2 Recomp”以及游戏标题和游玩时间（通过其本地 IPC 的 Rich Presence，`runtime/src/discord.c`；不会发送到任何其他地方）。设置 → 常规 → 在 Discord 上显示游戏 可以关闭它（每个游戏设置中的 `X2_DISCORD=0`）。

## 游戏是如何构建的 {#how-a-game-is-built}

1. **生成：** `x2recomp` 把可执行文件转换成 C 代码，放在启动器的数据文件夹中
   （`work/games/<id>/gen`）。只有当可执行文件或套件变化时才会重做这一步。套件的
   标识是重编译器二进制文件加上 `recomp.h`。
2. **用于本机：** 生成的 C 代码以 CMake 编译生成代码时使用的参数编译，然后链接成
   一个库（`game.dylib` / `.so`）。`x2-player`，即构建为可执行文件的运行时，用
   `--game-lib` 加载它：
   - 该库只导出一个符号 `x2_game_tables`：改名后的生成表，与多游戏构建的做法相同。
   - 在 macOS 上，它作为 bundle 针对 `x2-player` 链接，因此运行时符号（包括线程局部
     变量）在链接时绑定到播放器。
   - KOF '98 UM 在 M3 Pro 上编译大约需要 7 秒，其画面与 CMake 可执行文件的画面
     逐像素一致。
3. **导出：** 对生成代码使用项目自己的 CMake 构建（`-DX2_GAMES_DIR`、`-DX2_GAMES`）。
   Android 使用 NDK 工具链。

### 不通过启动器游玩 {#playing-without-the-launcher}

游戏构建完成后，前端或机台可以不打开启动器窗口直接启动它：

```
x2-player "<game folder>"
```

**设置 → 常规 → 添加到 PATH** 让 `x2-player` 在任何新终端中都成为一个命令（`player_path.rs`）；同一个按钮也可以将其移除：

- **macOS 和 Linux：** 一个脚本 `~/.local/bin/x2-player` 运行应用中的播放器。在 macOS 上，该文件夹默认不在 PATH 中，因此会在 `~/.zprofile` 中加一行带标记的内容把它加入。
- **AppImage：** 脚本用 `--x2-player` 运行 AppImage 文件。AppImage 每次启动都挂载到新的路径，因此启动器会从那里转交给它自己的播放器。
- **Windows：** 套件的 `bin` 文件夹加入用户的 Path。

移除时只删除带有启动器标记的内容。每次启动时脚本都会重新指向应用，以防应用被移动过。不使用这个按钮时，播放器位于应用的 `kit/bin` 文件夹中（macOS：`/Applications/Type X Recomp.app/Contents/Resources/kit/bin/x2-player`）。

只指定文件夹启动时，播放器会在启动器的数据文件夹中查找：

- **库：** 它像启动器一样根据文件夹中的 `game.exe` 识别游戏，并加载为其构建的库（`work/games/<id>/lib/`）。
- **设置：** 它应用 `work/games/<id>/x2.env` 中的游戏设置。每当设置改变时，启动器都会写入该文件（`recomp::write_player_env`），对于 0.9.1 之前保存的设置，则在启动时写入。
- **顺序：** 环境中已设置的变量优先于该文件。游戏文件夹自己的 `x2.env` 在其之后应用。

播放器以与启动器相同的方式找到数据文件夹（见下文）；`--data <folder>` 可以指定另一个。启动器自身仍以 `--game-lib` 启动播放器，并直接传递设置。

### 数据文件夹 {#the-data-folder}

启动器把它的设置（`config.json`）、游戏构建（`work/`）、导出、下载的工具和封面图片保存在一个文件夹中。启动器和 `x2-player` 按以下顺序查找它（`datadir.rs`、`runtime/src/main.c` 中的 `data_dir()`）：

1. **`X2_DATA`**，如果已设置。
2. **便携模式：** 应用旁边的 `portable.txt` 文件会让所有内容保存在其旁边的 `data/` 中。在 Windows 上就是启动器所在的文件夹（`Type X Recomp.exe` 旁边，安装在可写的位置；每个版本的 `x64-portable.zip` 就是这样，无需安装程序，也不会在注册表或“添加或删除程序”中留下任何内容）；在 Linux 上是 AppImage 文件所在的文件夹。位于应用 `kit\bin` 中的播放器会向上检查两级文件夹。
3. **在启动器中选择的文件夹：** 设置 → 常规 → 数据文件夹 → **更改…** 会把启动器自己的内容移到那里（在另一个驱动器上：先复制再删除），删除 `work/build`（CMake 构建文件夹记录了自己的路径；导出时会重建），把该文件夹的路径写入默认文件夹中的 `data-folder.txt`，然后重启启动器。目标文件夹必须为空，或者已经存有启动器的数据（`config.json`）：此时不会移动任何东西，启动器直接切换到该文件夹，重装操作系统后就是这样找回所有内容的。**使用默认** 会把一切移回去。如果所选文件夹不存在（驱动器未插入），则在它回来之前使用默认文件夹。
4. **默认位置：** macOS 上为 `~/Library/Application Support/io.github.typex2-recomp.launcher`，Windows 上为 `%APPDATA%\io.github.typex2-recomp.launcher`，Linux 上为 `~/.local/share/io.github.typex2-recomp.launcher`（如果设置了 `$XDG_DATA_HOME` 则用它）。

在便携模式或设置了 `X2_DATA` 时，关于 页面会显示是什么设定了该文件夹，并且不提供更改按钮。Android 把数据保存在应用内部。

### 解密密钥 {#decryption-keys}

部分 NESiCAxLive 游戏会加密数据文件（TXAC）。在机台上，Taito 的加密服务使用机台
持有的 RSA 密钥解开它们，因此游戏文件夹的转储通常缺少该密钥；运行时会用
`<game>/TypeXmulti/txac/*.key` 中的密钥完成该服务的工作。当需要密钥的游戏
（Persona 4 Arena）被构建或导出而其文件夹中没有密钥时，启动器会下载 OpenParrot
在某个固定提交上的公开源码，从中取出该游戏的密钥，用 `keys.rs` 中存储的 SHA-256
校验，再写入该文件夹。项目本身不包含任何密钥。请把整个游戏文件夹（包括
`TypeXmulti`）复制到 Android 设备上。

## 电脑上的 RetroArch {#retroarch-on-a-computer}

在你构建它之前，core 中不含任何游戏：它不是一个能读取任意 `game.exe` 的模拟器，
而是导出时所选游戏的重编译代码。

1. 在启动器中添加你的游戏文件夹（只能选择已支持的游戏；其他游戏标为 *暂不支持*）。
2. 导出 → **本机 RetroArch 核心**，选择游戏。
3. 把 `typex2_libretro.dll`（Windows）、`.so`（Linux）或 `.dylib`（macOS）复制到
   RetroArch 的 `cores` 文件夹，把 `typex2_libretro.info` 复制到其 `info` 文件夹。
4. 在 RetroArch 中，Load Core → *Taito - Type X2 (Type X2 recomp)*，然后 Load
   Content → 游戏的 `game.exe`（KOF '98 UM 为 `launcher.exe`）。core 会据此识别
   游戏并运行该游戏的代码。

在 Linux 和 Windows 上，当 RetroArch 的视频驱动为 `vulkan` 时，core 用 Vulkan 绘制
（开启驱动切换时 RetroArch 会自行切换到它），否则用 OpenGL；core 选项 Renderer
可以选择 OpenGL。在 macOS 上它使用 OpenGL（`glcore`）。

以后要添加游戏，就带上它重新导出 core。在电脑上，core 目前尚未经过测试（开发和测试
都使用 Android core）。

## 构建工具，保存在启动器内部 {#build-tools-kept-inside-the-launcher}

启动器把固定版本下载到它自己的 `tools/` 文件夹中，按官方公布的校验和进行校验，
并可一键删除。之后的构建只使用这些工具以及 `PATH` 上操作系统的基础文件夹。

| 工具 | 版本 | 用途 | 校验和来源 |
|---|---|---|---|
| LLVM clang + ld64.lld (macOS arm64) | 23.1.4，精简版 | 在本机游玩 | SHA-256，固定 |
| CMake | 4.5.0 | 导出 | GitHub release 中的 SHA-256 |
| Ninja | 1.13.2 | 导出 | GitHub release 中的 SHA-256 |
| Android NDK | r30 | Android 导出 | Google SDK 仓库清单中的 SHA-1 |
| Android platform tools (adb) | 37.0.3 | 将导出内容发送到设备 | Google SDK 仓库清单中的 SHA-1 |

Google 有时会以相同的文件名重新构建文件（2026-11-16 的 platform-tools 37.0.3）。
当 Google 的下载与固定值不符时，启动器会读取清单（dl.google.com 上的
`repository2-3.xml`），如果文件与其中列出的 SHA-1 一致就接受它。在
`launcher/src-tauri` 中运行 `cargo test -- --ignored` 会用在线清单检查这些固定值。

下载的 clang 没有操作系统 SDK：
- 生成的代码针对 clang 自带的头文件以及 `math.h` 和 `string.h` 的小型替代品
  （`runtime/include/sdkless/`）编译。
- C 库的函数在播放器加载游戏时查找。

不下载时，会改用已经安装的工具（Xcode Command Line Tools、CMake、Ninja、在
Android SDK 下找到的 NDK）。在 Windows 上，`PATH` 上的 clang 只有在面向 MinGW
构建时才会使用，与 `x2-player` 的构建方式一致；LLVM 官方的 Windows clang 面向 MSVC
构建，因此启动器会要求改为下载。

## 发布版包含什么 {#what-a-release-contains}

应用、`x2recomp`、`x2-player`、这两者链接的库，以及导出时用于构建的运行时源码。
`launcher/scripts/stage-kit.sh` 把它们汇集到 `src-tauri/kit` 中。

发布版不包含任何游戏代码或数据。从游戏生成的所有内容都保存在启动器的数据文件夹中，
用户自己做的导出除外。

## 状态 {#status}

- **macOS（Apple Silicon）：** 已验证。
  - 用下载的 clang 构建：KOF '98 UM。
  - 用下载的 CMake、Ninja 和 NDK 导出 Android RetroArch core。
- **Linux：** 在 CI 中构建；未经测试。
- **Windows：** 在 CI 中构建，并可用 `x2-player.exe` 玩游戏；目前有一位玩家的报告
  （BlazBlue: Calamity Trigger，
  [#6](https://github.com/PabloVSouza/typex2-recomp/issues/6)）。本机 RetroArch
  core（`typex2_libretro.dll`）可以构建（0.8.1 及之前在 Windows 上导出会失败）；我们
  尚未在 RetroArch 中运行过它，无论是 OpenGL 还是（自 0.9.1 之后的版本起）Vulkan。
- **Android：** 应用在 CI 中用 Tauri 构建（`launcher/src-tauri/gen/android`）；在设备上
  它隐藏导出和构建工具，游戏页面显示游戏包而不是构建。

## 开发 {#developing}

```sh
cd launcher && npm install
npm run tauri dev       # uses the checkout's build/recompiler/x2recomp and build/x2-player
npm run dev             # the pages in a browser with mock data (#tools, #export, #game:kof13)
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> tools llvm
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> library "<game dir>"
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> scan "<folder>"
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> export android-retroarch "<game dir>"...
```

提交之前：`npm run check`（类型、ESLint、语言文件）和 `npm run build`；在 `src-tauri`
中运行 `cargo clippy`。CI 会运行前端检查。

### 前端约定 {#front-end-conventions}

ESLint（`eslint.config.js`）会强制执行它能检查的规则：

- **每个文件一个组件**（`react/no-multi-comp`）；shadcn 生成的 `src/components/ui`
  除外。
- **导入一律通过 `@/` 别名**（`src/`），绝不使用相对路径。
- **每个文件夹都有一个 `index.ts`** 导出其内容。文件夹外的代码导入该文件夹
  （`@/components/common`、`@/hooks`、`@/lib`）；文件夹内的文件以完整路径导入同级
  文件（`@/pages/game/ActionRow`）。
- **一个文件夹包含一个功能及其组成部分：** `pages/<page>/` 包含页面及其行和区块，
  `components/sidebar` 包含侧边栏及其条目，`components/games` 包含构建 / 开始游戏
  按钮和状态徽标。
- **状态：** 后端数据通过 TanStack Query（`src/hooks`：`useAppState`，用于命令的
  `useAction`，用于后端事件的 `useEvents`）；客户端状态放在 Zustand store 中
  （`src/stores`：显示的页面、任务进度和日志）；组件状态用 `useState`。
- **所有文本都来自 i18n**（`src/i18n/locales/*.json`，react-i18next）。`en.json` 是
  参考，其键有类型定义（`i18next.d.ts`），所以缺少键会产生类型错误；缺少翻译时回退
  到英语。`scripts/check-locales.mjs` 以它为准检查每个语言文件（键、`{{values}}` 和
  标签）。后端发送的名称（布局、导出目标、工具）在 `src/lib/data/names.ts` 中按 id
  翻译；后端的错误消息为英语。
- **UI 组件来自 shadcn**（`npx shadcn@latest add <name>`，然后从
  `src/components/ui/index.ts` 导出）。

语言：英语、西班牙语、法语、葡萄牙语（巴西和葡萄牙）、德语、日语、韩语和简体中文。
除非在 关于 中选择了某种语言，否则使用系统语言；新增一种语言就是在 `locales/` 中加一个
文件，再在 `LAUNCHER_LANGUAGES`（`src/i18n/i18n.ts`）中加一行。
