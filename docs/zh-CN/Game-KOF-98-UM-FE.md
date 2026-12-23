<!-- translated from docs/Game-KOF-98-UM-FE.md at 733af81 -->

# The King of Fighters '98 Ultimate Match Final Edition

> **本译文对应 2026-12-23 的英文版。** 本页可能不是最新版本，最准确、最新的信息请参阅[英文页面](../Game-KOF-98-UM-FE.md)。 <!-- i18n-notice -->

![在 typex2-recomp 中运行的 The King of Fighters '98 Ultimate Match Final Edition](../images/kof98umfe.jpg)

| | |
|---|---|
| 主板 | Type X2，NESiCAxLive（SNK Playmore，2011；此版本：1.10 版，2011/11/25） |
| `games/` id | `kof98umfe` |
| 状态 | 在 macOS 和 Android 应用中 **可玩**：演示模式、投币 / 开始、NESiCA 提示、How to Play、模式、成员与出场顺序选择、对战、测试菜单。在测试平板上对战以 60 fps 运行（每帧游戏工作约 3 ms）；RetroArch 尚未测试。 |
| 可执行文件 | `game.exe`（TeknoParrot 格式的 dump 可以使用：文件夹中多余的文件会被忽略） |
| 测试过的 SHA-256 | `61948abaaabb1b4dba9fa443936978e053fef15b741d917f287fea0cb38190ca` (`game.exe`)；参见[测试过的可执行文件](Game-Status.md#tested-executables) |
| 分辨率 | 640×480 |

## 操作 {#controls}

测试菜单的 INPUT SETTING 把轻 / 重拳放在机台按键 A 和 B，轻 / 重脚放在 D 和 E
（INPUT TEST 在 SHOT1-6 上显示 A-F）：即 KOF XII 的布局（SHOT1 SHOT2 在 SHOT4 SHOT5
之上），因此手柄使用 KOF 布局，`X2_PAD` 的字母 a-d 与其他 KOF 游戏一样工作。测试菜单
用测试开关打开（F2，或长按 Select）。[操作](Controls.md)。

## 需要做的工作 {#what-it-needed}

几乎没有新内容：游戏的构建方式与 KOF 2002 UM 相同，使用同样的部件。

- **I/O。** 操作来自 Taito 的 FAST I/O 板（`iDmacDrv32.dll`，与 Goketsuji 和 KOF 2002
  UM 相同）；COM2 上的 JVS 设备是 NESiCA 读卡器（无卡）。NESiCAxLive 客户端管道与
  KOF 2002 UM 的相同（`hle/nesys.c`）。
- **Shift-JIS。** NESiCA 提示和测试菜单是用 `GetGlyphOutlineA` 绘制的日文文本：游戏
  与其他 NESiCAxLive 游戏一样以代码页 932 运行。
- **D3DX 中的 BMP 文件。** 标志画面是用 `D3DXCreateTextureFromFileExA` 加载的 24 位
  BMP，而它原先只能读取 DDS 和 PNG。游戏不检查结果就把每个加载的纹理加入列表，因此
  失败的加载在那里留下一个失效指针（一个调色板纹理），在演示模式循环时被释放两次：
  约两分钟后崩溃。D3DX 现在可以读取未压缩的 BMP（8、24 和 32 位）。KOF 2002 UM
  加载同样的文件，也有同样的崩溃。

## 已知问题 {#known-issues}

- 在成员选择中，短于约 10 帧的脚本按键会被漏掉（更长的可以）。
