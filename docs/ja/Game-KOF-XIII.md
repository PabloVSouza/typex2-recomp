<!-- translated from docs/Game-KOF-XIII.md at 733af81 -->

# The King of Fighters XIII

> **2026-12-23 時点の翻訳です。** このページは最新ではない可能性があります。最も正確で最新の情報は[英語版のページ](../Game-KOF-XIII.md)を参照してください。 <!-- i18n-notice -->

![typex2-recomp で動作する The King of Fighters XIII](../images/kof13.jpg)

| | |
|---|---|
| ボード | Type X2 (2010、SNK Playmore) |
| `games/` id | `kof13` |
| 状況 | macOS、Android アプリ、Android の RetroArch で **プレイ可能** |
| 実行ファイル | `game.exe` (展開済みのデータフォルダ: `bg/`、`fighter/`、`ui/`、...) |
| テスト済みの SHA-256 | `48bd1c15976c65cdf059d0fe409af616ac5b443c855e8bf8c84382638ffe6007` (`game.exe`)。[テスト済みの実行ファイル](Game-Status.md#tested-executables)を参照 |
| 解像度 | 1280×768 |

## 操作 {#controls}

[KOF XII](Game-KOF-XII.md) と同じパネルです: A B C D は筐体の SHOT1、SHOT4、SHOT2、SHOT5
にあります (XIII のオーダー選択で確認)。

## 必要だったもの {#what-it-needed}

- zlib の `inflate_fast` のネイティブ版。XII、Climax と共通です。
- GDI のテキスト。macOS では CoreText、Android では stb_truetype で描画します。
  stb_truetype のバックエンドは日本語のテキスト用に CJK フォントを探します。
- 標準で英語: リコンパイラが、オーナー設定の工場出荷時の値 (`0x43faf0`) を日本語から英語に
  書き換えます。テストメニュー (SYSTEM SETTINGS → LANGUAGE) で選んだ言語は保存され、
  そちらが優先されます。すでに日本語を保存したコピーは、そこで変更するまで日本語のままです。

## 既知の問題 {#known-issues}

- 知られているものはありません。
