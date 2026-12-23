<!-- translated from docs/Game-KOF-XIII-Climax.md at 733af81 -->

# The King of Fighters XIII Climax

> **2026-12-23 時点の翻訳です。** このページは最新ではない可能性があります。最も正確で最新の情報は[英語版のページ](../Game-KOF-XIII-Climax.md)を参照してください。 <!-- i18n-notice -->

![typex2-recomp で動作する The King of Fighters XIII Climax](../images/kof13cl.jpg)

| | |
|---|---|
| ボード | Type X2 (2012、SNK Playmore) |
| `games/` id | `kof13cl` |
| 状況 | macOS、Android アプリ、Android の RetroArch で **プレイ可能** |
| 実行ファイル | `game.exe` (データは `media.kof`、キーは `TypeXmulti/`) |
| テスト済みの SHA-256 | `410566560f6cd9ceb1c8cb6e6e5d57a0e26c785694c6884e69ca9be51e98fbb5` (`game.exe`)。[テスト済みの実行ファイル](Game-Status.md#tested-executables)を参照 |
| 解像度 | 640×480 (上下に帯の入った 16:9 の映像) |

## 操作 {#controls}

[KOF XII](Game-KOF-XII.md) と同じパネルです。

## 必要だったもの {#what-it-needed}

- **呼び出しをまたぐフラグ。** `sin` などの MSVC CRT の x87 数学ヘルパーは、呼び出し側が
  テストする EFLAGS で結果を返します。リコンパイラはフラグを C のローカル変数に持つため、
  `sin()` がでたらめな値を返していました。そのせいで燃焼のテクスチャが壊れ、ステージの要素が
  点滅していました。現在は `Lifter::analyze_flag_exports` がそれらのヘルパーからフラグを
  持ち出します。
- **4:3 の中の 16:9。** Climax は 1280×720 のシーンを 640×480 のバックバッファに合成します。
  バックバッファを 2 倍 (`X2_BB_SCALE`) で描画し、両方のフロントエンドが 16:9 の帯を切り出す
  ので、画面には本物の 1280×720 の映像が出ます。
- **ネイティブ化。** zlib の `inflate_fast` に加え、Android で読み込み時間の大半を占めていた
  最適化されていないバイト埋めループ。
- **リンク時最適化。** このゲームは最適化なしでビルドされていました: ホットパスが 1 行の
  getter を呼び、その呼び出しのたびに全レジスタの退避と再読み込みが起きていました。ThinLTO が
  生成ファイルをまたいでそれらをインライン化します。Galaxy Tab A11 では、重いステージが
  1 フレーム 16.5-18 ms (約 50 fps) から 11-13 ms になり、テストしたすべてのステージで 60 を
  保ちます。
- **アーカイブツール。** `tools/kofarc` は `media.kof` の一覧と展開を行い、TXAC のエントリを
  `TypeXmulti/txac` のキーで復号します。

## 既知の問題 {#known-issues}

未解決のものはありません。
