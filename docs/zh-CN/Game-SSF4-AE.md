<!-- translated from docs/Game-SSF4-AE.md at 733af81 -->

# Super Street Fighter IV Arcade Edition

> **本译文对应 2026-12-23 的英文版。** 本页可能不是最新版本，最准确、最新的信息请参阅[英文页面](../Game-SSF4-AE.md)。 <!-- i18n-notice -->

![在 typex2-recomp 中运行的 Super Street Fighter IV Arcade Edition](../images/ssf4ae.jpg)

| | |
|---|---|
| 主板 | Type X2（2010，Capcom） |
| `games/` id | `ssf4ae` |
| 状态 | 在 macOS 上 **可玩**。在 Android 上的 RetroArch 中 **可玩**：使用 Vulkan 时 60 fps（在 Galaxy Tab A11 上对战中每帧 GPU 约 12 ms）。Android 应用未经测试。 |
| 可执行文件 | `game.exe` |
| 测试过的 SHA-256 | `23b91933652b62d35ce86c268bea4d57f7497d786dd267e266416d8df4203f3e` (`game.exe`)；参见[测试过的可执行文件](Game-Status.md#tested-executables) |
| 分辨率 | 1280×720（HD）；640×480（SD，4:3 画面） |

## 操作 {#controls}

六个按键：

| 机台按键 | 招式 |
|---|---|
| SHOT1 | LP |
| SHOT2 | MP |
| SHOT3 | HP |
| SHOT4 | LK |
| SHOT5 | MK |
| SHOT6 | HK |

默认手柄布局：

| 手柄按键 | 招式 |
|---|---|
| Y X R1 | LP MP HP |
| B A R2 | LK MK HK |
| L1 | 三拳同按 |
| L2 | 三脚同按 |

在按键排列为 L1 Y X R1 / L2 B A R2 的 8 键摇杆上，默认布局已经合适（L1 / L2 分别为
三拳 / 三脚同按），与 RetroArch 中相同：

```
X2_PAD=l1=123,west=1,north=2,r1=3,l2=456,south=4,east=5,r2=6
```

## 需要做的工作 {#what-it-needed}

- **Shader。** D3D9 shader 汇编（`gfx/d3dasm.c`），像字节码一样翻译。
- **多渲染目标。** 没有它，泛光效果会缺失。
- **网络。** Winsock 存根报告网络不可用。这个版本是 "stand-alone" 版本，因此联机对战
  是关闭的。
- **帧率限制器。** 游戏会在 `QueryPerformanceCounter` 上空转，直到过去 1/60 s。与
  RetroArch 自己的时钟配合时这会丢帧，所以 `lift.rs` 中的一个字节补丁跳过了这段空转。
- **音频线程。** 混音器以 TIME_CRITICAL 优先级运行。遵循 `SetThreadPriority` 会把它
  放到大核上，因此主线程等待它的锁的时间更少。
- **Android 上的 GPU 优化。**
  - 只在需要的 shader 变体中编译 alpha test，从而保留 early-Z：对战中每帧 GPU 时间从
    15.0 降到 11.6 ms。
  - fp16 像素 shader。
  - 不透明 DXT1 纹理使用 RGB565。

## 已知问题 {#known-issues}

- 使用 OpenGL（`X2_RENDERER=gl`）时，在 Galaxy Tab A11（Mali-G57 MC2）上少数场地受
  GPU 限制，只有 50-55 fps。
- 只支持最终版本（2012，1.1）。早期版本（例如 v1.0 Export）用启动器不会获取的密钥加密
  其数据文件（TXAC），会停在 "Initializing..."
  （[#11](https://github.com/PabloVSouza/typex2-recomp/issues/11)）。
- 联机对战是关闭的：这是 stand-alone 版本。
- 开场影片单独的英语音轨不在这个版本的文件中。
- Android 上的 RetroArch：MP+MK（Focus Attack）和投技需要把 RetroArch 的
  *Input Block Timeout* 设为 2 ms。在默认值 0 下，同一瞬间报告两个按键的摇杆，其按键
  到达 core 时会相隔 16-31 ms（`X2_PADLOG=1` 与 `getevent` 对比），游戏会把它当作两次
  按键（[详情](Android-and-RetroArch.md#the-retroarch-core)）。
