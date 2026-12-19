<!-- translated from docs/Known-Issues.md at 6de485e -->

# 已知问题

> **本译文对应 2026-12-19 的英文版。** 本页可能不是最新版本，最准确、最新的信息请参阅[英文页面](../Known-Issues.md)。 <!-- i18n-notice -->

当前版本中尚不能工作、或能工作但有附加条件的内容。每款游戏的页面上有详细说明；
已修复的问题会从这个列表中移除。发现了这里没有列出的问题？请在
[GitHub issues](https://github.com/PabloVSouza/typex2-recomp/issues) 或
[Discord](https://discord.gg/bEQYMsEe9A) 上反馈。

## 所有平台 {#everywhere}

- **Linux 和 Windows：** 在这两个平台上玩游戏几乎没有经过测试：开发是在 Mac 上
  进行的。在 Windows 上，有一位玩家报告 BlazBlue: Calamity Trigger 可以正常运行
  （[#6](https://github.com/PabloVSouza/typex2-recomp/issues/6)）；其他游戏以及
  Linux 都未经测试。无论能否运行，都欢迎反馈。
- **即时存档** 只能在保存时所在的画面读取，并且只在游戏关闭之前有效；播放影片时
  无法使用。不支持倒带和 run-ahead（[详情](Save-States.md)）。
- **RetroArch 中切换游戏：** 关闭的游戏会残留 1-3 MB 内存，直到 RetroArch 退出。

## 游戏 {#games}

- **BlazBlue: Calamity Trigger：** 在较慢的 Android 设备上，对战开始时游戏加载会
  停顿 0.3-0.6 s，主要是游戏自身的工作
  （[详情](Game-BlazBlue-CT.md#known-issues)）。
- **BlazBlue: Continuum Shift：** 在较慢的 Android 设备上，对战之外会有最长约
  230 ms 的加载停顿
  （[详情](Game-BlazBlue-CS.md#known-issues)）。
- **The King of Fighters: Maximum Impact Regulation A：** 在 Android 上，对战在
  约 1 s 的加载后开始，之后每位队员出场前要加载 0.3-0.5 s（游戏自身的加载）。
  极少数情况下，白色的防御特效会短暂地被画成一个黑色形状；一位玩家在 Windows
  上用 Vulkan 和 OpenGL 都遇到过，目前尚未复现
  （[#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)，
  [详情](Game-KOF-MI-Regulation-A.md#known-issues)）。
- **Samurai Shodown: Edge of Destiny**（开发中）：Android 上以 SD 模式
  （640×480）运行以保持 60 fps；在 HD 模式（`X2_HD=1`）下，大型动画期间对战会
  掉帧，除非用 `X2_SCENE_SCALE=0.75` 降低 3D 分辨率。在一次渲染器修复之前，
  Android 上的影片会闪烁；此后未再出现。在街机模式中，第二关之后过场动画的对白
  声音会中断，直到对战开始
  （[#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)，尚未复现）
  （[详情](Game-Samurai-Shodown-EoD.md#known-issues)）。
- **Super Street Fighter IV Arcade Edition：** 在较慢的 Android 设备上，部分场地的
  对战仍会掉帧：在测试平板上每 120 帧有 1-7 帧延迟。这些来自偶尔出现的
  20-30 ms 帧；游戏线程平均 12-13.5 ms，GPU 平均 10-12.5 ms。使用 OpenGL 时
  （没有 Vulkan 1.3 的设备），少数场地以 50-55 fps 运行。测试新的 Vulkan shader 编译器时，测试平板上一次脚本驱动的演示模式运行在加载时卡住，另一次变慢；同一构建的其他运行都正常。原因仍在调查（不一定是编译器）：如果你遇到这种情况，欢迎报告。不支持联机对战；开场
  影片的英语音轨不在游戏文件中
  （[详情](Game-SSF4-AE.md#known-issues)）。
- **Android 上的 RetroArch，同时按两个键**（SSF4 的 Focus Attack 和投技）：
  把 *Settings → Input → Input Block Timeout* 设为 2 ms，否则第二个按键会晚到
  一两帧
  （[详情](Android-and-RetroArch.md#the-retroarch-core)）。
