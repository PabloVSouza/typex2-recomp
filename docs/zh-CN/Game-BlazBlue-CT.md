<!-- translated from docs/Game-BlazBlue-CT.md at 733af81 -->

# BlazBlue: Calamity Trigger

> **本译文对应 2026-12-23 的英文版。** 本页可能不是最新版本，最准确、最新的信息请参阅[英文页面](../Game-BlazBlue-CT.md)。 <!-- i18n-notice -->

![在 typex2-recomp 中运行的 BlazBlue: Calamity Trigger](../images/bbct.jpg)

| | |
|---|---|
| 主板 | Type X2（2008，Arc System Works） |
| `games/` id | `bbct` |
| 状态 | 在 macOS 上 **可玩**，在 Windows 上也可玩（一位玩家用 0.6.5 的报告：Windows 10，NVIDIA RTX 4060 Ti，[#6](https://github.com/PabloVSouza/typex2-recomp/issues/6)）。在 Android 上的 RetroArch 中 **可玩，有问题**：演示模式和对战中 60 fps，角色选择和对战开始时有 0.3-0.7 s 的停顿。Android 应用未经测试。 |
| 可执行文件 | `game.exe`：即街机版的 `launcher.exe`，只改了存档路径（`d:\` → `sv\`）；代码完全相同 |
| 测试过的 SHA-256 | `c4d35beddbdc2d86a2ff2b791c911bca9f31100fb7fa70dc05c9118c1c015c47` (`game.exe`)；参见[测试过的可执行文件](Game-Status.md#tested-executables) |
| 分辨率 | 1280×768（HD）；640×480（SD，4:3 画面） |

## 操作 {#controls}

面板和默认布局与 [Continuum Shift](Game-BlazBlue-CS.md) 相同。输入测试确认
SHOT1-4 = A B C D。

## 需要做的工作 {#what-it-needed}

- **I/O 板握手。** 在 JVS 之前，游戏会与 I/O 板上的一个控制器通信：向地址 0 发送
  命令 0-8 的数据包。每条命令它都要接收一个状态字节以及一到两个报告字节。没有回复时，
  它会一直显示 "I/O ERROR"。`jvs.c` 会一直回复，直到板子获得 JVS 地址。
- **会自我挂起的 I/O 线程。** 游戏的 I/O 线程每一帧都会挂起自己，再由主线程恢复它，
  因此对调用线程自身执行的 `SuspendThread` 必须阻塞。
- **MSVC 运行时检查。** 这个版本是用 `/RTC` 编译的。`_RTC_CheckEsp` 会读取调用它的
  代码中的 ZF。重编译器的“标志位导入者”（flag importers）让调用点溢出其标志位，并让
  被调用者重新加载它们。检查失败会以 DebugBreak 结束，报告为 "the game called
  DebugBreak"。
- **函数发现。** 它不再会在被拒绝的间隙候选上无限循环，这种情况只有这个可执行文件
  触发过。
- **原生精灵 RLE。** CT 自己版本的 Continuum Shift 精灵解码器，只支持 4 字节和 1 字节
  像素；逐像素一致。
- **效果。** 纹理参数初始为 NULL，与 D3DX 一致。CT 有时会在其加载器设置纹理之前就开始
  一个 pass。过去这会把效果的对象索引当作纹理指针传入，在平板上于对战开始时崩溃。
- **空纹理槽。** Bang 的场地用一个 shader 绘制神殿、柱子和锁链，这个 shader 只在叠加
  纹理的 alpha 大于 0 的地方应用叠加纹理，并让叠加纹理的槽保持为空。空槽读出的是透明
  黑色（过去读出的是不透明黑色，于是它们被画成了黑色剪影）。

## 已知问题 {#known-issues}

- 在平板上，对战开始时仍会停顿 0.3-0.6 s，取决于场地：游戏在一帧内加载整场对战（约
  900 张纹理，超过 100 MB）。现在其中大部分是游戏自身的工作；渲染器增加的时间不到
  0.1 s（过去会在本来就更长的加载帧之上再增加 0.25 s）：纹理内存在游戏加载时分配，
  排队的上传不再复制数据，命令缓冲区增长时也不再复制。
