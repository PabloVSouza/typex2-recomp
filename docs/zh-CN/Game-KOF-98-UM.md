<!-- translated from docs/Game-KOF-98-UM.md at 733af81 -->

# The King of Fighters '98 Ultimate Match

> **本译文对应 2026-12-23 的英文版。** 本页可能不是最新版本，最准确、最新的信息请参阅[英文页面](../Game-KOF-98-UM.md)。 <!-- i18n-notice -->

![在 typex2-recomp 中运行的 The King of Fighters '98 Ultimate Match](../images/kof98um.jpg)

| | |
|---|---|
| 主板 | Type X（2008，SNK Playmore）：本项目的第一款 Type X 游戏 |
| `games/` id | `kof98um` |
| 状态 | 在 macOS 和 Android 上的 RetroArch 中 **可玩**：演示模式、投币 / 开始、队伍选择，以及带完整舞台和声音的对战；在测试平板上 60 fps（5 分钟运行中最长停顿约 120 ms）。Android 应用以 60 fps 运行脚本驱动的对战。 |
| 可执行文件 | `launcher.exe`。运行时先找 `game.exe`，再找 `launcher.exe`。 |
| 测试过的 SHA-256 | `34df7228c337bfc37bce881bef384a5bc15136b28c2fd7651c3f99fa03d507fa` (`launcher.exe`)；参见[测试过的可执行文件](Game-Status.md#tested-executables) |
| 分辨率 | 640×480 |

## 操作 {#controls}

面板和默认布局与 [KOF XII](Game-KOF-XII.md) 相同。游戏的 INPUT TEST 确认 A B C D
位于机台的 SHOT1、SHOT4、SHOT2 和 SHOT5。测试菜单用测试按键打开（F2，或长按
Select）。

## 需要做的工作 {#what-it-needed}

- **固定功能图形。** 游戏部分使用 Direct3D 的固定功能管线绘制（`SetFVF` 和纹理阶段
  状态，没有着色器）。`gfx/ffp.c` 生成等效的 vs_2_0 / ps_2_0 着色器，之后走普通的
  着色器路径。参见[架构](Architecture.md)。
- **预变换顶点跳过顶点着色器。** 舞台用 `SetFVF(XYZRHW | DIFFUSE | TEX1)` 绘制，而
  游戏自己的顶点着色器仍处于绑定状态。在 D3D9 中，预变换（XYZRHW）顶点会绕过顶点
  处理，因此着色器中映射 320 宽空间的矩阵不能作用于这些 640×480 的像素位置。
- **调色板图形。** 精灵和舞台图块是 L8 索引纹理，由游戏的像素着色器在 16×256 的
  A4R4G4B4 调色板中查找颜色。
- **短命线程。** 每个声音定时器都是每 16 ms 重新设置一次的一次性 `timeSetEvent`。
  现在每个定时器槽保留一个可复用的线程；每个定时器一个线程会在几分钟内耗尽平板上的
  句柄表。线程结束时也会释放线程栈和线程块；之前地址空间在约 30 秒后就耗尽了。
- **PulseEvent。** 声音线程等待定时器的 `PulseEvent`。旧的"置位-让出-复位"实现让它们
  饿死，所以没有声音。现在等待者比较脉冲计数。
- **Windows 部分。** `PostMessageA`、`wsprintfA`、`GetMessageA`、绘制和对话框桩
  （一个藏在没人能打开的菜单后面的 About 窗口）、`SetCurrentDirectoryA`、调试版
  D3DX `d3dx9d_36.dll` 别名、`D3DXGetShaderVersion`。

## 已知问题 {#known-issues}

- 游戏每帧都重新上传其调色板的全部九级 mip。目前无害：平板在每帧约 3 ms 游戏工作下
  保持 60 fps。
