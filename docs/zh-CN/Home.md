<!-- translated from docs/Home.md at 94cebc6 -->

# typex2-recomp 文档

> **本译文对应 2026-12-17 的英文版。** 本页可能不是最新版本，最准确、最新的信息请参阅[英文页面](../Home.md)。 <!-- i18n-notice -->

typex2-recomp 把 Taito Type X2 街机游戏（32 位 x86 Windows XP 程序）转换成
macOS 和 Android 上的原生程序。它是静态重编译，而不是模拟：
- `x2recomp` 提前把游戏的 `game.exe` 一次性翻译成 C 代码。
- 一个 C 运行时提供游戏期望从 Windows 获得的一切：内存、线程、Win32、
  Direct3D 9、D3DX、DirectSound、DirectShow 以及街机 I/O 板。

之后每款游戏可以用以下两种方式之一运行：
- 独立应用（SDL3；在 Android 上由 ES-DE 启动）；
- 一个包含所有已支持游戏的 RetroArch core。

### 与 TeknoParrot 的比较 {#compared-with-teknoparrot}

| | TeknoParrot / OpenParrot | typex2-recomp |
|---|---|---|
| 方式 | 在 Windows 上运行原版 `game.exe`，并在其周围模拟机台硬件（I/O 板、加密狗、NESiCAxLive 服务） | 把 `game.exe` 一次性翻译成原生代码；重新实现 Windows、Direct3D 9、声音和机台硬件 |
| 运行平台 | Windows PC（x86） | Android（ARM）、macOS（Apple Silicon）；也有 Windows 和 Linux 版本 |
| 图形 | PC 自身的 Direct3D | Vulkan、Metal 或 OpenGL，通过我们自己的 Direct3D 9 |
| 前端 | 自带的启动器 | 自带的启动器和应用、RetroArch、ES-DE |
| 游戏 | 数百款，覆盖多种街机 PC | 本项目已移植的游戏（[游戏状态](Game-Status.md)）；每款都需要单独的工作 |
| 游戏文件 | 你自己的转储 | 你自己的转储；TeknoParrot 格式的转储也可使用 |

凡是 TeknoParrot 需要替代机台某个部件的地方，本项目也同样需要，并且是根据
游戏自身的代码编写的：JVS 和 "FAST I/O" 板、NESiCA 读卡器、NESiCAxLive
客户端（[架构](Architecture.md)）。

## 页面 {#pages}

| 页面 | 内容 |
|---|---|
| [游戏状态](Game-Status.md) | 每款 Type X / X+ 和 Type X2 游戏的状态，以及下一批候选游戏 |
| [已知问题](Known-Issues.md) | 当前版本中尚不能正常工作的内容 |
| [启动器](Launcher.md) | 桌面应用：游玩、导出到 Android / RetroArch、下载的构建工具 |
| [硬件](Hardware.md) | Type X 和 Type X2 主板，以及运行时如何替代它们 |
| [从源码构建](Building.md) | 桌面构建、工具、参与贡献、发布 |
| [架构](Architecture.md) | 重编译器和运行时的内部实现 |
| [移植游戏](Porting-a-Game.md) | 让一款新游戏跑起来的步骤 |
| [操作](Controls.md) | 键盘、手柄、`X2_PAD` / `X2_INPUT`、每款游戏的按键布局 |
| [即时存档](Save-States.md) | 保存和读取对战中的某一时刻，以及其限制 |
| [Android 与 RetroArch](Android-and-RetroArch.md) | 构建、安装、ES-DE、性能优化 |
| [调试](Debugging.md) | 过去找到 bug 的方法，以及调试开关 |
| [进展日志](Progress-Log.md) | 每个里程碑的变化 |
| [提案：在设备上构建](On-Device-Builds.md) | 一个开放问题：一个能自行重编译游戏的独立 Android 应用 |

游戏页面：
- [KOF XII](Game-KOF-XII.md)
- [KOF XIII](Game-KOF-XIII.md)
- [KOF XIII Climax](Game-KOF-XIII-Climax.md)
- [SSF4 AE](Game-SSF4-AE.md)
- [BlazBlue CS](Game-BlazBlue-CS.md)
- [BlazBlue CT](Game-BlazBlue-CT.md)
- [KOF '98 UM](Game-KOF-98-UM.md)
- [KOF MI Regulation A](Game-KOF-MI-Regulation-A.md)
- [Samurai Shodown EoD](Game-Samurai-Shodown-EoD.md)
- [Gouketsuji Ichizoku Matsuri](Game-Gouketsuji-Matsuri.md)
- [KOF 2002 UM](Game-KOF-2002-UM.md)

## 快速上手 {#quick-start}

玩家：先看仓库的 [README](../../README.md)（下载、入门），然后是
[Android 与 RetroArch](Android-and-RetroArch.md) 和 [操作](Controls.md)。
开发者：[从源码构建](Building.md)，以及 [调试](Debugging.md#switches) 中
`X2_*` 开关的完整列表。贡献者和编程智能体须遵守的规则见
[CLAUDE.md](../../CLAUDE.md)。

## 法律声明 {#legal}

本仓库只包含项目自己的代码和文档。每款游戏你都需要自己的一份拷贝。游戏可执行
文件、素材和生成的 C 代码（`games/*/gen/`）从不提交；截图展示的是游戏运行时的画面。
