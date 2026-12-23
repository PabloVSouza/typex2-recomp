<!-- translated from docs/Game-Chaos-Breaker.md at 733af81 -->

# Chaos Breaker

> **本译文对应 2026-12-23 的英文版。** 本页可能不是最新版本，最准确、最新的信息请参阅[英文页面](../Game-Chaos-Breaker.md)。 <!-- i18n-notice -->

![在 typex2-recomp 中运行的 Chaos Breaker](../images/chaosbreaker.jpg)

| | |
|---|---|
| 主板 | Type X（Taito，2004；此版本：2.02A 版，2004/12/07） |
| `games/` id | `chaosbreaker` |
| 状态 | 在 macOS 和 Android 应用中 **可玩**：演示模式、投币 / 开始、How to Play、角色与出场顺序选择、对战、测试菜单。在测试平板上对战以 60 fps 运行（每帧游戏工作约 2.5 ms）；RetroArch 尚未测试。 |
| 可执行文件 | `game.exe`（部分 dump 附带的 `dinput8.dll` 和 `Detoured.dll` 会被忽略） |
| 测试过的 SHA-256 | `2bd0d01ebb77d3145e42df401dc10952ac5ffc389f9a97574d3a7301471f3b8f` (`game.exe`)；参见[测试过的可执行文件](Game-Status.md#tested-executables) |
| 分辨率 | 640×480 |

## 操作 {#controls}

四个按键，A B C D（弱、中、强攻击，Blow），在机台的 SHOT1-4 上排成一行：与
BlazBlue 相同的面板，因此手柄使用 BlazBlue 的布局，`X2_PAD` 使用按键编号 1-4。
援护攻击是 A+B 和 B+C，道具是 C+D。测试菜单用测试开关打开（F2，或长按 Select）。
[操作](Controls.md)。

## 需要做的工作 {#what-it-needed}

很少：这是 Taito 自家引擎的第一款游戏，也是这里最老的一款。

- **Direct3D 8**，与 KOF Maximum Impact Regulation A 一样：D3D8 接口运行在 D3D9
  接口之上。
- **COM2 上的 JVS**：SEGA 类型的 I/O 板，与其他 Type X 游戏相同。
- **两个 Win32 调用：** `SystemParametersInfoA`（桌面工作区）和 `SearchPathA`
  （查找自己的文件）。
- **用于音乐的 DirectMusic。** 背景音乐是 38 个 MIDI 文件（`sound/midi`），通过
  DirectMusic 的 performance、loader 和 segment 播放；Windows 使用其 GS 音色库
  （`gm.dls`）合成，而该音色库不能再分发。`hle/dmusic.c` 使用 TinySoundFont 和
  GeneralUser GS 播放它们，后者是嵌入游戏构建中的免费 General MIDI SoundFont
  （32 MB），因此乐器听起来与机台接近但并不相同。游戏每次换曲都会重建
  DirectMusic，设置主音量并淡出。在加入这一功能之前，游戏完全没有音乐。
