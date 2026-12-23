<!-- translated from docs/Game-KOF-XIII-Climax.md at 733af81 -->

# The King of Fighters XIII Climax

> **本译文对应 2026-12-23 的英文版。** 本页可能不是最新版本，最准确、最新的信息请参阅[英文页面](../Game-KOF-XIII-Climax.md)。 <!-- i18n-notice -->

![在 typex2-recomp 中运行的 The King of Fighters XIII Climax](../images/kof13cl.jpg)

| | |
|---|---|
| 主板 | Type X2（2012，SNK Playmore） |
| `games/` id | `kof13cl` |
| 状态 | 在 macOS、Android 应用以及 Android 上的 RetroArch 中 **可玩** |
| 可执行文件 | `game.exe`（数据在 `media.kof` 中，密钥在 `TypeXmulti/` 中） |
| 测试过的 SHA-256 | `410566560f6cd9ceb1c8cb6e6e5d57a0e26c785694c6884e69ca9be51e98fbb5` (`game.exe`)；参见[测试过的可执行文件](Game-Status.md#tested-executables) |
| 分辨率 | 640×480（上下带黑边的 16:9 画面） |

## 操作 {#controls}

面板与 [KOF XII](Game-KOF-XII.md) 相同。

## 需要做的工作 {#what-it-needed}

- **跨调用的标志位。** MSVC CRT 的 x87 数学辅助函数（例如 `sin`）在 EFLAGS 中返回
  结果，由调用者检测。重编译器把标志位保存在 C 局部变量中，所以 `sin()` 返回的是
  垃圾值。这破坏了灼烧纹理，并让场地元素闪烁。现在 `Lifter::analyze_flag_exports`
  会把标志位从这些辅助函数中传递出来。
- **4:3 中的 16:9。** Climax 把一个 1280×720 的场景合成到 640×480 的后台缓冲区中。
  后台缓冲区以 2×（`X2_BB_SCALE`）渲染，两个前端都裁出 16:9 的区域，因此屏幕上得到的
  是真正的 1280×720 画面。
- **原生例程。** zlib `inflate_fast`，以及一个未经优化、在 Android 上占据了大部分加载
  时间的字节填充循环。
- **链接时优化。** 这款游戏是未经优化构建的：它的热点路径调用只有一行的 getter，每次
  调用都要把所有寄存器溢出再重新加载。ThinLTO 会跨生成文件内联它们。在 Galaxy Tab
  A11 上，重场地从每帧 16.5-18 ms（约 50 fps）降到 11-13 ms，因此测试过的每个场地都能
  保持 60。
- **归档工具。** `tools/kofarc` 可以列出并解包 `media.kof`，用 `TypeXmulti/txac` 中的
  密钥解密 TXAC 条目。

## 已知问题 {#known-issues}

目前没有未解决的问题。
