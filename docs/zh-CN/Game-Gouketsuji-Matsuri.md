<!-- translated from docs/Game-Gouketsuji-Matsuri.md at 733af81 -->

# Gouketsuji Ichizoku Matsuri Senzo Kuyou

> **本译文对应 2026-12-23 的英文版。** 本页可能不是最新版本，最准确、最新的信息请参阅[英文页面](../Game-Gouketsuji-Matsuri.md)。 <!-- i18n-notice -->

![在 typex2-recomp 中运行的 Gouketsuji Ichizoku Matsuri Senzo Kuyou](../images/goketsuji.jpg)

| | |
|---|---|
| 主板 | Type X2，NESiCAxLive（Atlus / Noise Factory；此版本：1.0.1 版，2011/12/1） |
| `games/` id | `goketsuji` |
| 状态 | 在 macOS 和 Android 应用中 **可玩**：带开场动画的演示模式、投币 / 开始、角色选择、有声音的对战以及测试菜单。在测试平板上，应用和 RetroArch 核心（脚本驱动的对战）中对战都以 60 fps 运行。 |
| 可执行文件 | `Game.exe`（运行时和启动器不区分大小写都能找到）。 |
| 测试过的 SHA-256 | `49efbf1cc34ce912eec5385224fdd0ea5be9736cd25cf2fb83e59fc5e3bb509d` (`Game.exe`)；参见[测试过的可执行文件](Game-Status.md#tested-executables) |
| 分辨率 | 640×480 |

## 操作 {#controls}

游戏自己的 BUTTON SETTINGS 把弱 / 强拳放在机台按键 1 和 2，弱 / 强脚放在 4 和 5，
与 KOF 的 A C 在 B D 之上是同样的按键，因此手柄使用 KOF 布局，按键名称为
LP HP / LK HK。每个玩家是一个独立的 I/O 节点；测试开关（F2，或长按 Select）打开
日文的测试菜单。布局：[操作](Controls.md)。

## 需要做的工作 {#what-it-needed}

- **iDmacDrv32.dll。** NESiCAxLive 机台通过 Taito 的 "FAST I/O" 板读取操作，该板
  通过序号从 `iDmacDrv32.dll` 打开并作为寄存器轮询：0x4000 / 0x4004 的节点状态字
  （两个节点都必须读为已连接，否则游戏停在 FAST IO INITIALIZE ERROR），0x4120 /
  0x41a0 的每位玩家一个输入字，0x4140 / 0x41c0 的投币计数器。`hle/idmac.c` 从与
  JVS 板相同的输入状态（`jvs_get_switches`）提供这些值。`GetProcAddress` 现在能解析
  序号。
- **setjmp / longjmp。** 游戏的任务系统通过 `longjmp` 回到调度器来结束一个任务。
  重编译器识别 MSVC 的 `_setjmp3`，并把每次调用与同一栈帧中的宿主 `setjmp` 配对；
  当客体的 `longjmp` 跳回该调用的返回地址时，调度器把宿主 `longjmp` 到那里
  （`X2_SETJMP`，`dispatch.c`）。KOF XII、XIII、XIII Climax 和 SSF4 也调用
  `_setjmp3`（它们的图像解码器），并无影响。
- **ID3DXSprite 和 ID3DXFont。** 所有内容都用 `ID3DXSprite` 绘制
  （`hle/d3dx_sprite.c`：`Draw` 排队的屏幕空间四边形，在 `End` 时通过设备自己的
  方法绘制），测试菜单则用 `ID3DXFont`（`hle/d3dx_font.c`：来自宿主字体后端的字形
  放在图集纹理中，作为精灵绘制）。
- **开场动画。** 请求动画尺寸 RGB24 的 sample grabber（原先固定为 KOF XII 的
  1280×720 YV12：游戏把 720 行复制进 480 行的纹理）、一个 `IVideoWindow`，以及只在
  结束时报告完成的 `IMediaEvent::WaitForCompletion`（它原先立即报告"完成"，于是
  动画在一帧后就停了）。
- **NESiCAxLive 客户端。** 游戏通过命名管道、共享内存和
  `HKLM\SOFTWARE\TAITO\NESiCAxLive` 查找客户端；都没有时就用默认设置运行。为此实现了
  文件映射和宽字符注册表调用。
- **作为字节环的声音缓冲区。** 音乐和语音以 22050 字节的块流入 56447 字节（16 位
  立体声）和 14111 字节（16 位单声道）的 DirectSound 缓冲区，这些大小不是整帧，
  偏移按缓冲区大小回绕。每次回绕后，帧的起点后移几个字节；`hle/dsound.c` 跟踪这一点
  （`phase`），并跨越缓冲区末尾读取帧。从按帧对齐的偏移读取时，播放出来的是宽带噪声
  （[#13](https://github.com/PabloVSouza/typex2-recomp/issues/13)）。
- **设置。** `Debug.ini` 通过 `GetPrivateProfileIntW` / `WritePrivateProfileStringW`
  读取（并由测试菜单写入）。
- **大小写。** 游戏在 `Data/Effect` 文件夹中请求 `data\effect\...`：在区分大小写的
  存储上（Android、Linux），路径匹配时不区分大小写。
- **RetroArch 中的 60 fps** 需要三处改动（对战中原本约 46 fps）：
  - 游戏把每组精灵以自身分辨率画进一个 2048x1024 的目标，再复制到后缓冲区，每帧
    切换目标约 146 次。更大的后缓冲区不会带来更多细节，因此以 1 倍渲染
    （`X2_BB_SCALE` 仍可覆盖）：在平板的 Mali-G57 上每帧 GPU 时间减少约 4 ms。
  - 核心在自己的线程上回放帧（所有游戏），这样这部分工作与 RetroArch 的视频和音频
    等待重叠，而不是叠加。
  - 游戏自己的帧限制器（其位于 `0x4be530` 的主循环会等到上一帧之后 15.78 ms）在
    核心中被关闭：它与 RetroArch 的时钟产生拍频（`X2_LIMITER=1` 保留它）。

## 已知问题 {#known-issues}
