<!-- translated from docs/Game-KOF-XII.md at 94cebc6 -->

# The King of Fighters XII

> **2026-12-17 時点の翻訳です。** このページは最新ではない可能性があります。最も正確で最新の情報は[英語版のページ](../Game-KOF-XII.md)を参照してください。 <!-- i18n-notice -->

![typex2-recomp で動作する The King of Fighters XII](../images/kof12.jpg)

| | |
|---|---|
| ボード | Type X2 (2009、SNK Playmore) |
| `games/` id | `kof12` |
| 状況 | macOS、Android アプリ、Android の RetroArch で **プレイ可能** |
| 実行ファイル | `game.exe` (データは `gamediskimg.arc`、`media/`) |
| 解像度 | 1280×720 (HD)。640×480 (SD: 上下に帯の入った 16:9 の映像) |

## 操作 {#controls}

ボタンは A B C D の 4 つです。KOF XII の I/O テストが示すとおり、筐体では SHOT1-4 ではなく
SHOT1 (A)、SHOT4 (B)、SHOT2 (C)、SHOT5 (D) にあります。標準のパッド配置は FinalBurn Neo の
ネオジオ "Modern" 配置なので、FBNeo の RetroArch リマップがそのまま使えます。
[操作](Controls.md) を参照してください。

## 必要だったもの {#what-it-needed}

プロジェクトで最初のゲームだったので、ランタイムの大部分はここから始まりました:
- Win32、D3D9、DirectSound、COM2 の JVS ボード、GL レンダラー。
- このゲームの "JVS Libraly 1.06" は、ポーリングのたびに最初にノード 0 へ `01 02` を送り、
  応答を待ちます (`jvs.c`)。
- zlib 1.2.3 の `inflate_fast` をネイティブのルーチンに置き換えています (Android での
  読み込み速度のため)。
- `tools/arc` は調査用に `gamediskimg.arc` を展開します。ゲーム自身はアーカイブを直接
  読みます。

## 既知の問題 {#known-issues}

未解決のものはありません。
