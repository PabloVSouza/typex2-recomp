<!-- translated from docs/Game-BlazBlue-CS.md at 733af81 -->

# BlazBlue: Continuum Shift

> **2026-12-23 時点の翻訳です。** このページは最新ではない可能性があります。最も正確で最新の情報は[英語版のページ](../Game-BlazBlue-CS.md)を参照してください。 <!-- i18n-notice -->

![typex2-recomp で動作する BlazBlue: Continuum Shift](../images/bbcs.jpg)

| | |
|---|---|
| ボード | Type X2 (2009、Arc System Works) |
| `games/` id | `bbcs` |
| 状況 | macOS と Android の RetroArch で **プレイ可能**: オープニングムービー、アーケード、対戦が 60 fps。Android アプリは未テストです。 |
| 実行ファイル | `game.exe` (`d3dx9_31.dll`) |
| テスト済みの SHA-256 | `52f22a979460431213ba26c1fa6e59f877cb8b21a5cf466a109a2f1ac5a6c74a` (`game.exe`)。[テスト済みの実行ファイル](Game-Status.md#tested-executables)を参照 |
| 解像度 | 1280×768 (HD)。640×480 (SD: 上下に帯の入った 5:3 の映像) |

## 操作 {#controls}

ボタンは A B C D の 4 つで、筐体の SHOT1-4 にあります。INPUT DEVICE TEST では
BUTTON 1-4 と呼ばれます。

標準の配置は PS3 版のものです (括弧内は Xbox の名前):

| パッドのボタン | ゲームのボタン |
|---|---|
| Square (X)、Triangle (Y)、Circle (B) | A B C |
| Cross (A) | D |
| R1 | B+C (投げ) |
| R2 | A+B (バリア) |
| L1 | A+B+C (ラピッドキャンセル) |
| L2 | A+B+C+D |

段が L1 Y X R1 / L2 B A R2 の 8 ボタンスティックでは:

```
X2_PAD=l1=1,west=2,north=3,r1=123,l2=4,south=23,east=12,r2=1234
```

## 必要だったもの {#what-it-needed}

- **コンパイル済みの D3DX エフェクト。**
  - fx_2_0 のパーサーとプリシェーダーの VM (`gfx/fx.c`)。
  - 自身の vtable を通してデバイスを操作する `ID3DXEffect` (`hle/d3dx_effect.c`)。
  - `tools/fxdump` は実行ファイルに埋め込まれたすべてのエフェクトを一覧表示します。
- **シェーダー。** ps_1_x のバイトコードは、結果シフト修飾子も含めて、変換の前に ps_2_0 に
  書き換えます。ピクセルシェーダーが書き込まれていない出力を読むため、vs_1/2 のシェーダーは
  レガシーの出力をすべて宣言します。
- **`StretchRect`** を GPU のブリットとして。
- **オープニングムービー。** ゲームは独自の DirectShow レンダラーフィルターで再生します。
  ランタイムは自身の RGB24 出力ピンをそのフィルターに接続し、ゲスト側のスレッドがフレームを
  フィルターの入力ピンに送り込みます。
- **リコンパイラ。** MSVC CRT の `_trandisp` ハンドラーテーブルをエントリーポイントにします。
- **読み込み時の停止。**
  - ネイティブのスプライト RLE 展開ルーチン。バイト列で照合し、ピクセル単位で同一である
    ことを確認済みです。
  - BGRA8 のテクスチャはゲームのバイト順のままアップロードし、サンプリング時にチャンネルを
    入れ替えます。
  - `UpdateTexture` はソースから直接アップロードします。
  - 最悪の画面遷移時の停止は約 430 ms から約 230 ms になりました。

## 既知の問題 {#known-issues}

- D3DX エフェクトの `Get*Array`、パラメーターブロック、`CloneEffect` がありません。
  ゲームが呼ぶと名前付きのエラーで停止します。BlazBlue は呼びません。
- エフェクトは Begin / End の前後でデバイスの状態を保存・復元しません。ゲームはそれに
  依存していません。
- タブレットでは、対戦以外の場面で最大約 230 ms の読み込みによる停止が残っています。
