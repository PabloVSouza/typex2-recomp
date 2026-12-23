<!-- translated from docs/Game-KOF-MI-Regulation-A.md at 733af81 -->

# The King of Fighters: Maximum Impact Regulation A

> **本译文对应 2026-12-23 的英文版。** 本页可能不是最新版本，最准确、最新的信息请参阅[英文页面](../Game-KOF-MI-Regulation-A.md)。 <!-- i18n-notice -->

![在 typex2-recomp 中运行的 The King of Fighters: Maximum Impact Regulation A](../images/kofmira.jpg)

| | |
|---|---|
| 主板 | Type X2（2007，SNK Playmore） |
| `games/` id | `kofmira` |
| 状态 | 在 macOS 和 Android 应用中 **可玩**：开场动画、演示、测试菜单、角色选择和对战。在 RetroArch 中，对战（脚本驱动：三名角色、颜色和出场顺序）以 60 fps 运行。 |
| 可执行文件 | `game.exe`（PE32，28 MB 映像；RenderWare 引擎；数据在 `data/`、`diskimg/` 中） |
| 测试过的 SHA-256 | `cc40c926e19f17dd373c87a3d83120cb6c22c2f3ca9b492e28a6178813f6256f` (`game.exe`)；参见[测试过的可执行文件](Game-Status.md#tested-executables) |
| 分辨率 | 640×480 |

## 操作 {#controls}

面板和默认布局与 [KOF XII](Game-KOF-XII.md) 相同。游戏的 INPUT TEST 确认 A B C D
位于机台的 SHOT1、SHOT4、SHOT2 和 SHOT5。

**测试菜单。** 上下选择，左右修改数值。在子页面中（在 GAME SETTING 中确认过），
SAVE&EXIT 和 EXIT 只响应 **C**（机台 SHOT2），不响应 A、Start 或测试开关：按 A
什么也不会发生。SAVE&EXIT 把设置写入游戏文件夹中的 `OptionData`，启动时再读回。

## 需要做的工作 {#what-it-needed}

- **帧节奏。** 主循环（0x40a8b0）在 `timeGetTime` 上自旋，每当经过的毫秒数 × 60
  超过 1000 时运行一帧。与显示器的时钟相比，它时不时会连续运行两帧：在 Android 上，
  选择画面和对战前场景中有三分之一的帧迟到（修复后为每 120 帧 12-17 帧）。`lift.rs`
  中的字节补丁让它每次只运行一帧。

- **作为 DLL 的 C 运行时。** 它链接 `MSVCR80.dll`，而不是把 CRT 放进可执行文件。
  `hle/msvcrt.c` 实现了它的 93 个导入。其中两个（`_acmdln`、`_adjust_fdiv`）是变量，
  加载器现在把它们作为数据导入绑定。
- **Direct3D 8。** 游戏用 D3D8 渲染。`hle/d3d9.c` 在 D3D9 实现之上有一个 D3D8 层：
  - IDirect3D8 / IDirect3DDevice8 以及 D3D8 的纹理和表面 vtable；
  - 由 D3D8 声明 token 生成的顶点着色器（输入寄存器由插入的 `dcl` 指令绑定）；
  - 通过纹理阶段状态设置的采样器状态；
  - 带基础顶点的 `SetIndices`、`CopyRects`；
  - 基于 token 的状态块。
- **DirectDraw 覆盖层动画。** 开场动画在 YUY2 覆盖层表面中播放：`hle/ddraw.c` 提供
  表面和翻转。覆盖层在 `Present` 时画在帧上，游戏释放它时消失。
- **重编译器：**
  - 现在能发现第二个节（`PSFD00`，动画中间件）中的代码；
  - 动画解码器使用的 MMX / SSE2 饱和、平均、乘加、打包和字重排指令；
  - 16 位 `pushf` / `popf`（一次 CPUID 探测）。
- **文件：** `mmio*` WAV 读取，以及相对于驱动器的路径（`C:data\x.bmp`，RenderWare
  的文件系统）。
- **内存：** 表面在释放时被回收。游戏每帧都会创建一个图像表面。
- **打击音效：** 游戏从一组复制出的缓冲区中播放每个声音，反复只调用 `Play`。在
  DirectSound 中，一个播放到结尾的一次性缓冲区会把光标放回开头；若留在结尾，一场
  对战中超过一半的打击没有声音
  （[#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)）。日志中的
  `mmioOpen` 失败是游戏在探测每个声音文件夹最后一个文件之后的那一个：并没有缺少
  文件。

## 已知问题 {#known-issues}

- Android：在测试平板上开场动画和演示模式以 60 fps 运行（RetroArch 和应用，Vulkan 和 GL）。RetroArch 中脚本驱动的对战（`X2_INPUT`：投币、开始、选三名角色及颜色、用 A B C 定出场顺序）以 59.5-60.5 fps 运行，每 120 帧有 13-17 帧迟到；游戏线程的帧达到 15-23 ms，接近预算。对战开始在一个约 1 秒的帧内加载，之后每位队员 0.3-0.5 秒：主要是游戏自己的加载。
- 白色的防御（格挡）特效偶尔会短暂地画成黑色形状。一位玩家在 Windows 上用 Vulkan 和
  OpenGL 都见过（[#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)）；
  在 macOS 上的长时间脚本对战中未能复现，也还没有截图。
- 在 C 运行时中，不支持 `longjmp` 以及 C++ / SEH 异常分派；它们会以带名称的错误
  停止。
