<!-- translated from docs/Game-KOF-XII.md at 733af81 -->

# The King of Fighters XII

> **本译文对应 2026-12-23 的英文版。** 本页可能不是最新版本，最准确、最新的信息请参阅[英文页面](../Game-KOF-XII.md)。 <!-- i18n-notice -->

![在 typex2-recomp 中运行的 The King of Fighters XII](../images/kof12.jpg)

| | |
|---|---|
| 主板 | Type X2（2009，SNK Playmore） |
| `games/` id | `kof12` |
| 状态 | 在 macOS、Android 应用以及 Android 上的 RetroArch 中 **可玩** |
| 可执行文件 | `game.exe`（数据在 `gamediskimg.arc`、`media/` 中） |
| 测试过的 SHA-256 | `507e057466fd517da90dd19e0fd741d6b630656a352e62570603127f1c8ef395` (`game.exe`)；参见[测试过的可执行文件](Game-Status.md#tested-executables) |
| 分辨率 | 1280×720（HD）；640×480（SD：上下带黑边的 16:9 画面） |

## 操作 {#controls}

四个按键，A B C D。在机台上它们位于 SHOT1（A）、SHOT4（B）、SHOT2（C）和
SHOT5（D），而不是 SHOT1-4，这一点可以从 KOF XII 的 I/O 测试中看出。默认手柄布局
是 FinalBurn Neo 的 Neo Geo "Modern" 布局，因此 FBNeo 的 RetroArch 重映射无需修改
即可使用。参见[操作](Controls.md)。

## 需要做的工作 {#what-it-needed}

这是本项目的第一款游戏，因此运行时的大部分内容都从这里起步：
- Win32、D3D9、DirectSound、COM2 上的 JVS 板以及 GL 渲染器。
- 这款游戏中的 "JVS Libraly 1.06" 在每次轮询开始时向节点 0 发送 `01 02` 并等待
  回复（`jvs.c`）。
- zlib 1.2.3 的 `inflate_fast` 被替换为原生例程（为了 Android 上的加载速度）。
- `tools/arc` 可以解包 `gamediskimg.arc` 以便查看；游戏本身直接读取该归档。

## 已知问题 {#known-issues}

目前没有未解决的问题。
