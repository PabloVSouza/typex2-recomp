<!-- translated from docs/Hardware.md at 94cebc6 -->

# 硬件

> **本译文对应 2026-12-17 的英文版。** 本页可能不是最新版本，最准确、最新的信息请参阅[英文页面](../Hardware.md)。 <!-- i18n-notice -->

## 测试设备 {#test-devices}

本文档中的所有状态和性能数据都是在这两台设备上测得的：

| 设备 | 详情 | 用途 |
|---|---|---|
| 搭载 Apple M3 Pro 的 Mac | macOS，通过独立 SDL3 版本使用 OpenGL 3.3 | 开发、回归截图、无界面（headless）测试运行 |
| Samsung Galaxy Tab A11，8 GB RAM / 128 GB（SM-X130） | MediaTek Helio G99：2 个大核 + 6 个小核，Mali-G57 MC2（GLES 3.2，不支持 S3TC），Android 16 | Android 性能：RetroArch（`gl` 驱动）和独立应用，从 ES-DE 启动 |

这台平板只是一款普通的中端设备，所以“在平板上 60 fps”意味着在大多数现今的手机上还有余量。更快的 GPU 应该也能跑满那些在这里受 GPU 限制的场景，例如 SSF4 AE 中只有 50-55 fps 的几个场景。

## 原始基板 {#original-boards}

规格来自 Wikipedia 的
[Taito Type X](https://en.wikipedia.org/wiki/Taito_Type_X) 条目。

### Type X / Type X+（2004–） {#type-x--type-x-2004}

| | |
|---|---|
| 操作系统 | Windows XP Embedded |
| CPU | Intel Celeron 2.5 GHz（最高 Pentium 4 3.0 GHz） |
| 芯片组 | Intel 865G |
| 内存 | 256 MB DDR（最高 2 GB） |
| GPU | AGP 8x：ATI Radeon 9600 SE / 9600 XT / X700 PRO |
| 存储 | PATA / SATA 硬盘 |

Type X+ 是同一块基板，配了更强的显卡。

### Type X2（2007–2015） {#type-x2-20072015}

| | |
|---|---|
| 操作系统 | Windows XP Embedded |
| CPU | LGA 775：Celeron D 352、Pentium 4 651、Core 2 Duo E6400 |
| 芯片组 | Intel Q965 + ICH8 |
| 内存 | DDR2 667/800，512 MB – 4 GB |
| GPU | PCIe x16：Radeon X1600 Pro / X1300 LE、GeForce 7900 GS / 7600 GS / 7300 GS |
| 视频输出 | 640×480、1280×720、1920×1080 |
| I/O | 1 个 JVS、4 个 USB 2.0、串口、并口、PS/2、SATA |

Wikipedia 提到，由于 Windows XP Embedded 驱动的差异，软件不能在 Type X 和 Type X2 之间通用。这在这里无关紧要，因为这些游戏已经不在 Windows 上运行了。

## 运行时模拟了什么 {#what-the-runtime-emulates}

| 机台部件 | 在 typex2-recomp 中 |
|---|---|
| x86 CPU | 代码重编译为 C；每个客体（guest）线程对应一个宿主线程，并行运行。在 ARM 上，共享的存储操作会被排序，以保持 x86 的内存语义（`X2_TSO`）。 |
| Windows XP | 被导入函数的宿主实现：kernel32、user32、gdi32、advapi32 crypto、ole32、winmm、Winsock 桩函数（`runtime/src/hle/`）。 |
| GPU、Direct3D 9 | D3D9 / D3DX 对象作为宿主 COM 对象实现。帧在游戏线程上录制，再用 OpenGL 3.3 / GLES 3.2 回放。shader 从字节码、汇编、HLSL 源码或编译后的 effect 翻译为 GLSL；固定功能管线变成生成的 shader。 |
| 声音 | DirectSound 由运行时混音，通过 SDL3 或 libretro 输出。 |
| 影片 | DirectShow 图由 FFmpeg 解码（WMV / WMA）。 |
| JVS I/O 板 | 在 COM2 上模拟（`runtime/src/jvs.c`）：寻址、开关、投币、模拟量、灯。它还会应答 BlazBlue CT 在 JVS 之前发送的控制器握手。 |
| 测试 / 服务按钮、投币口 | 键盘、手柄（Select = 投币，按住进入测试）或触屏叠加层。 |
| 硬盘 | 游戏文件夹。存档写到游戏自己写入的位置（`sv/`、`Ranking/`……）。 |
