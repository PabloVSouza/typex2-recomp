<!-- translated from docs/Game-KOF-MI-Regulation-A.md at 733af81 -->

# The King of Fighters: Maximum Impact Regulation A

> **2026-12-23 時点の翻訳です。** このページは最新ではない可能性があります。最も正確で最新の情報は[英語版のページ](../Game-KOF-MI-Regulation-A.md)を参照してください。 <!-- i18n-notice -->

![typex2-recomp で動作する The King of Fighters: Maximum Impact Regulation A](../images/kofmira.jpg)

| | |
|---|---|
| ボード | Type X2 (2007、SNK Playmore) |
| `games/` id | `kofmira` |
| 状況 | macOS と Android アプリで **プレイ可能**: オープニングムービー、アトラクトデモ、テストメニュー、キャラクター選択、対戦。RetroArch では対戦 (スクリプト実行: 3 キャラクター、カラー、オーダー) が 60 fps。 |
| 実行ファイル | `game.exe` (PE32、28 MB のイメージ。RenderWare エンジン。データは `data/`、`diskimg/`) |
| テスト済みの SHA-256 | `cc40c926e19f17dd373c87a3d83120cb6c22c2f3ca9b492e28a6178813f6256f` (`game.exe`)。[テスト済みの実行ファイル](Game-Status.md#tested-executables)を参照 |
| 解像度 | 640×480 |

## 操作 {#controls}

[KOF XII](Game-KOF-XII.md) と同じパネル、同じ標準配置です。ゲームの INPUT TEST で、
A B C D が筐体の SHOT1、SHOT4、SHOT2、SHOT5 にあることを確認済みです。

**テストメニュー。** 上下で選択、左右で値を変更します。サブページ (GAME SETTING で確認) の
SAVE&EXIT と EXIT は、A、Start、テストスイッチではなく **C** (筐体の SHOT2) にだけ反応します:
A では何も起きません。SAVE&EXIT は設定をゲームフォルダの `OptionData` に書き込み、
起動時に再び読み込まれます。

## 必要だったもの {#what-it-needed}

- **フレームペーシング。** メインループ (0x40a8b0) は `timeGetTime` で空回りし、経過 ms × 60
  が 1000 を超えるたびに 1 フレームを実行します。ディスプレイのクロックと合わせると、
  ときどき 2 フレームを連続で実行していました: Android では、選択画面と対戦前のシーンで
  フレームの 3 分の 1 が遅れていました (修正後は 120 中 12-17)。`lift.rs` のバイトパッチで、
  1 回ごとに 1 フレームだけ実行するようにしています。

- **DLL としての C ランタイム。** CRT を実行ファイルに含めず、`MSVCR80.dll` をリンクします。
  `hle/msvcrt.c` がその 93 個のインポートを実装しています。そのうち 2 つ (`_acmdln`、
  `_adjust_fdiv`) は変数で、ローダーは現在これをデータのインポートとしてバインドします。
- **Direct3D 8。** ゲームは D3D8 で描画します。`hle/d3d9.c` には D3D9 実装の上に D3D8 の層が
  あります:
  - IDirect3D8 / IDirect3DDevice8 と、D3D8 のテクスチャとサーフェスの vtable;
  - D3D8 の宣言トークンからの頂点シェーダー (入力レジスタは挿入した `dcl` 命令でバインド);
  - テクスチャステージステート経由で設定するサンプラーステート;
  - ベース頂点付きの `SetIndices`、`CopyRects`;
  - トークンベースのステートブロック。
- **DirectDraw のオーバーレイムービー。** オープニングムービーは YUY2 のオーバーレイサーフェスで
  再生されます: `hle/ddraw.c` がサーフェスとフリップを提供します。オーバーレイは `Present` の
  時点でフレームの上に描かれ、ゲームがそれを解放すると消えます。
- **リコンパイラ:**
  - 2 つ目のセクション (`PSFD00`、ムービーのミドルウェア) のコードも発見するようになりました;
  - ムービーデコーダーが使う MMX / SSE2 の飽和演算、平均、積和、パック、ワードシャッフルの
    命令;
  - 16 ビットの `pushf` / `popf` (CPUID の検査)。
- **ファイル:** `mmio*` による WAV の読み込みと、ドライブ相対のパス (`C:data\x.bmp`、
  RenderWare のファイルシステム)。
- **メモリ:** サーフェスは解放時に破棄されます。ゲームは毎フレームイメージサーフェスを
  作ります。
- **ヒット音:** ゲームは各サウンドを複製したバッファのプールから、`Play` だけを繰り返して
  再生します。DirectSound では、最後まで再生したワンショットのバッファはカーソルが先頭に
  戻ります。末尾のままにしていたところ、対戦中のヒットの半分以上で何も鳴りませんでした
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12))。ログに出る `mmioOpen` の
  失敗は、ゲームが各サウンドフォルダの最後のファイルの次を試しているだけで、欠けているものは
  ありません。

## 既知の問題 {#known-issues}

- Android: テスト用タブレットでは、オープニングムービーとアトラクトモードが 60 fps で動きます (RetroArch とアプリ、Vulkan と GL)。RetroArch でのスクリプトによる対戦 (`X2_INPUT`: コイン、スタート、カラー付きの 3 キャラクター、A B C でのオーダー) は 59.5-60.5 fps で、120 フレーム中 13-17 フレームが遅れます。ゲームスレッドのフレームは 15-23 ms に達し、予算に近い状態です。対戦開始は約 1 s の 1 フレームで読み込まれ、次のチームメンバーごとに 0.3-0.5 s かかります: ほとんどはゲーム自身の読み込みです。
- まれに、白いガード (防御) エフェクトが一瞬黒い形で描かれます。Windows の Vulkan と OpenGL の
  両方でプレイヤーが確認しました ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12))。
  macOS での長時間のスクリプト対戦では再現せず、スクリーンショットもまだありません。
- C ランタイムでは、`longjmp` と C++ / SEH の例外ディスパッチに対応していません。名前付きの
  エラーで停止します。
