<!-- translated from docs/Game-KOF-XIII.md at 733af81 -->

# The King of Fighters XIII

> **本译文对应 2026-12-23 的英文版。** 本页可能不是最新版本，最准确、最新的信息请参阅[英文页面](../Game-KOF-XIII.md)。 <!-- i18n-notice -->

![在 typex2-recomp 中运行的 The King of Fighters XIII](../images/kof13.jpg)

| | |
|---|---|
| 主板 | Type X2（2010，SNK Playmore） |
| `games/` id | `kof13` |
| 状态 | 在 macOS、Android 应用以及 Android 上的 RetroArch 中 **可玩** |
| 可执行文件 | `game.exe`（解包后的数据文件夹：`bg/`、`fighter/`、`ui/`……） |
| 测试过的 SHA-256 | `48bd1c15976c65cdf059d0fe409af616ac5b443c855e8bf8c84382638ffe6007` (`game.exe`)；参见[测试过的可执行文件](Game-Status.md#tested-executables) |
| 分辨率 | 1280×768 |

## 操作 {#controls}

面板与 [KOF XII](Game-KOF-XII.md) 相同：A B C D 位于机台的 SHOT1、SHOT4、SHOT2 和
SHOT5（已在 XIII 的出场顺序选择画面中确认）。

## 需要做的工作 {#what-it-needed}

- 原生的 zlib `inflate_fast`，与 XII 和 Climax 共用。
- GDI 文字，在 macOS 上用 CoreText 渲染，在 Android 上用 stb_truetype 渲染。
  stb_truetype 后端会为日文文字找到一款 CJK 字体。
- 默认英语：重编译器把店主设置的出厂默认值（`0x43faf0`）从日语改为英语。在测试菜单
  （SYSTEM SETTINGS → LANGUAGE）中选择的语言会被保存，并且仍然优先；已经保存为日语的
  拷贝会保持日语，直到在那里更改。

## 已知问题 {#known-issues}

- 目前没有已知问题。
