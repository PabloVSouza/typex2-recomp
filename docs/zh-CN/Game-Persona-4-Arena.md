<!-- translated from docs/Game-Persona-4-Arena.md at 733af81 -->

# Persona 4 The Ultimate in Mayonaka Arena

> **本译文对应 2026-12-23 的英文版。** 本页可能不是最新版本，最准确、最新的信息请参阅[英文页面](../Game-Persona-4-Arena.md)。 <!-- i18n-notice -->

![在 typex2-recomp 中运行的 Persona 4 The Ultimate in Mayonaka Arena](../images/p4u.jpg)

| | |
|---|---|
| 主板 | Type X2，NESiCAxLive（Atlus / Arc System Works；此版本：1.03 版，2012/9/20） |
| `games/` id | `p4u` |
| 状态 | 在 macOS 和 Android 应用中 **可玩**：带动画的演示模式、标题、投币 / 开始、角色选择、颜色选择、有声音的对战、测试菜单。在测试平板上对战以 60 fps 运行（每帧游戏工作约 8.5 ms）；RetroArch 尚未测试。 |
| 可执行文件 | `game.exe`（TeknoParrot 格式的 dump 可以使用） |
| 测试过的 SHA-256 | `c05040a80dc4573dc5b6aee436175f7afffdfacf688cb10659f33c7f803d0326` (`game.exe`)；参见[测试过的可执行文件](Game-Status.md#tested-executables) |
| 分辨率 | 1280×768（HD）；640×480（SD：上下带黑边的 5:3 画面） |
| 需要 | 它的解密密钥：启动器会将其下载到 `TypeXmulti/txac/`（[启动器](Launcher.md#decryption-keys)） |

## 操作 {#controls}

A B C D（弱、强攻击，弱、强 Persona）像 BlazBlue 一样在机台的 SHOT1-4 上排成一行
（测试菜单的 INPUT DEVICE TEST 显示按键 1-5）：手柄使用 BlazBlue 的布局，`X2_PAD`
使用编号 1-4。游戏的 How to Play 卡片把它们画成 A C 在 B D 之上。测试菜单用测试开关
打开（F2，或长按 Select）。[操作](Controls.md)。

## 需要做的工作 {#what-it-needed}

- **XACT 3**，微软的声音引擎，游戏通过 COM 创建它：`hle/xact.c` 读取全局设置、
  声音库（cue、sound、track、wave 事件、variation）和内存中的 wave 库（MS ADPCM），
  并把 cue 混合到 DirectSound 输出中。这些库装在 `.pac` 文件中（`FPAC`：各含一个
  wave 库和一个声音库）。
- **它的 NESiCAxLive 客户端** 比 KOF 2002 UM 的回复更多：每个回复以游戏会检查的状态
  开头（1 = 正常），hello 中不带 `card_id`（仅有键就表示有卡，会导致 MSXML 4），卡片
  状态（请求 0x2）得到"无卡"（0x106），游戏开始（0x4）得到 0x110，收入日志（0x1d）
  得到 0x124 并回显请求的前 8 个字节。之后游戏以离线方式运行（"NESiCA can't be
  used"）。它的场景会等到 NESiCA 任务队列为空，因此一个没有回复的请求会让屏幕保持
  黑色。
- **它的解密密钥。** 角色脚本和其他数据用 TXAC 加密；密钥属于机台，而不是 dump。
  项目中不包含任何密钥：由启动器下载（见上）。
- **Windows 部分：** `d3dx9_40.dll`、`CreateFontA`（真正的字体：替代句柄让
  `GetGlyphOutline` 没有字体可用，游戏抛出 `bad_alloc`）、`crypt32.dll` 中的
  base64、私有字体文件（`AddFontResourceExA`：游戏的 Rodin 和 Skip 字体不在文件夹
  中，由系统字体替代）。
- **体积纹理**（`D3DXCreateVolumeTextureFromFileInMemoryEx`，一个 128×128×8 的 DXT1
  文件）：一些舞台会加载它，其中包括电视演播室。在支持体积纹理之前，加载会失败，游戏
  在舞台开始使用该纹理时崩溃
  （[#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)）。

## 已知问题 {#known-issues}

- 它自己的字体（FOT-NewRodinPro、FOT-Skip）不在 dump 中：菜单文字使用系统字体。
- XACT：RPC 曲线、DSP 效果和音乐过渡尚未实现。
