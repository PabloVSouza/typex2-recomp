<!-- translated from docs/Game-KOF-2002-UM.md at 733af81 -->

# The King of Fighters 2002 Unlimited Match

> **本译文对应 2026-12-23 的英文版。** 本页可能不是最新版本，最准确、最新的信息请参阅[英文页面](../Game-KOF-2002-UM.md)。 <!-- i18n-notice -->

![在 typex2-recomp 中运行的 The King of Fighters 2002 Unlimited Match](../images/kof2002um.jpg)

| | |
|---|---|
| 主板 | Type X2，NESiCAxLive（SNK Playmore，2011；此版本：1.20 版，2011/11/24） |
| `games/` id | `kof2002um` |
| 状态 | 在 macOS 和 Android 应用中 **可玩**：有声音的演示模式、投币 / 开始、How to Play、队伍与出场顺序选择、对战、测试菜单。在应用和 RetroArch 核心（脚本驱动的对战；测试平板上每帧游戏工作约 1.3-1.9 ms）中对战以 60 fps 运行。 |
| 可执行文件 | `game.exe`（TeknoParrot 格式的 dump 可以使用：文件夹中多余的 DLL 会被忽略） |
| 测试过的 SHA-256 | `c13d0bc6cca568d5880ee9c6e9e14f5324c21e52e8798e84bcf1e9928a2ea28d` (`game.exe`)；参见[测试过的可执行文件](Game-Status.md#tested-executables) |
| 分辨率 | 640×480 |

## 操作 {#controls}

A B C D 与 KOF XII 一样位于机台的 SHOT1 SHOT4 SHOT2 SHOT5：测试菜单把 SHOT1-6 称为
A-F，INPUT SETTING 的出厂设置“A D B E”把轻拳、轻脚、重拳和重脚放在那里。手柄使用 KOF
布局，`X2_PAD` 的字母 a-d 也遵循它。（0.10.3 之前播放器把 A B C D 发到 SHOT1-4：为此把
INPUT SETTING 改成“A B C D”的玩家可以在那里重新选择 DEFAULT。）测试菜单用测试开关打开
（F2，或长按 Select）。[操作](Controls.md)。

## 需要做的工作 {#what-it-needed}

- **NESiCAxLive 客户端。** 没有它游戏无法启动：游戏连接管道
  `\\.\pipe\nesys_games`，执行一串启动请求（服务器认证、版本、网络设置、收入模式、
  全局 IP），每个都要等待回复。`hle/nesys.c` 就是这个客户端：它用游戏会转换成所等
  事件的回复类型（从游戏位于 `0x7b9e30` 的解析器和启动状态中读出）回应每个请求，
  负载为空（离线机台），并报告没有 NESiCA 卡（`card_id` 为空），使游戏不去发
  MSXML 4 请求。管道上的读取会一直挂起直到有回复，正如游戏的重叠读取器所期望的。
  整个序列不到一秒：没有需要等待或跳过的东西。
- **线程运行之前的线程 id。** libnesys 通过 `_beginthreadex` 存在表中的 id 找到自己
  的每个管道线程；`CreateThread` 现在像 Windows 一样在线程启动前写入它（先运行的
  线程会退出，启动大约每八次有一次卡在服务器认证）。
- **NESiCA 读卡器**，COM2 上的第二个 JVS 设备：通用输入（`0x26`，无卡）、读卡
  （`0x61`）以及 `0x62`。
- **iDmacDrv32.dll 是 cdecl。** 调用方弹出参数；HLE 也弹出了，导致栈错位
  （Gouketsuji 侥幸没出问题）。
- **等待不是对象的句柄会立即失败**（`WAIT_FAILED`），与 Windows 相同：游戏通过等待
  其互斥量来拆除从未打开的客户端连接。
- **当前目录。** 测试菜单的设置保存在 `D:\Setting<日期>.txt`（游戏文件夹中的
  `drive_d/`）；启动时游戏记下当前目录，切换到 `d:\`，按相对名称查找 `Setting*.txt`、
  `Ranking*.txt` 和 `CoinFile*.txt`，然后切回来。播放器忽略了这次切换，所以查找发生在
  游戏文件夹里，什么也找不到，每次启动都用默认值
  （[#22](https://github.com/PabloVSouza/typex2-recomp/issues/22)）。现在
  `SetCurrentDirectory` 会像 Windows 一样切换到存在的文件夹；KOF '98 UM 和 '98 UM FE
  也是如此。
- **空白字形是 0 字节，而不是错误。** 游戏用 `GetGlyphOutlineA` 确定文本缓冲区大小；
  空格返回 `GDI_ERROR` 变成了 4 GB 的分配和 `std::bad_alloc`。`RaiseException` 现在
  会在停止前给出抛出的 C++ 类型和客体的调用链。
- **Windows 部分：** `CreateFontIndirectA`、`GetTextMetricsA`、`GetGlyphOutlineA`、
  `D3DXCreateFontA`、调试版 D3DX `d3dx9d_42.dll`、OLE Automation 字符串和 variant
  （`SysAllocString`、`VariantClear`……）、命名管道调用、`lstrlenW`、
  `IsDBCSLeadByte`。
- **Shift-JIS。** 启动画面的状态行是 Shift-JIS 字符串，用 `IsDBCSLeadByte` 切分，
  再用 `GetGlyphOutlineA` 逐字绘制。游戏看到的是代码页 932，与机台的日文 Windows
  相同（`cp932.c`）。
- **BMP 标志。** 演示模式用 `D3DXCreateTextureFromFileExA` 从 24 位 BMP 加载标志
  画面。在 0.7.7 之前 D3DX 只能读取 DDS 和 PNG：失败的加载在游戏的列表中留下了失效的
  纹理指针，演示模式在约两分半钟后崩溃（是在以同样方式构建的 KOF '98 UM Final
  Edition 中发现的：[其页面](Game-KOF-98-UM-FE.md)）。

## 已知问题 {#known-issues}

- 启动画面报告无法处理 NESiCA 的独占控制
  （NESiCAの排他制御が処理できませんでした），然后正常启动。这一步从 NESiCAxLive
  客户端读取卡 id，而客户端报告没有卡：如果有卡，游戏会继续通过 MSXML 4 发送 XML
  请求，而运行时没有 MSXML 4。
- 排行榜和其他 NESiCAxLive 网络功能处于离线状态。
