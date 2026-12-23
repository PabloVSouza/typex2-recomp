<!-- translated from docs/Game-KOF-2002-UM.md at 733af81 -->

# The King of Fighters 2002 Unlimited Match

> **2026-12-23 時点の翻訳です。** このページは最新ではない可能性があります。最も正確で最新の情報は[英語版のページ](../Game-KOF-2002-UM.md)を参照してください。 <!-- i18n-notice -->

![typex2-recomp で動作する The King of Fighters 2002 Unlimited Match](../images/kof2002um.jpg)

| | |
|---|---|
| ボード | Type X2、NESiCAxLive (SNK Playmore、2011。このビルド: バージョン 1.20、2011/11/24) |
| `games/` id | `kof2002um` |
| 状況 | macOS と Android アプリで **プレイ可能**: サウンド付きのアトラクトモード、コイン / スタート、How to Play、チームとオーダーの選択、対戦、テストメニュー。アプリでも RetroArch のコアでも (そちらはスクリプトによる対戦) 対戦が 60 fps で動きます (テスト用タブレットで 1 フレームあたり約 1.3-1.9 ms のゲーム処理)。 |
| 実行ファイル | `game.exe` (TeknoParrot 形式のダンプも使えます: フォルダ内の追加の DLL は無視されます) |
| テスト済みの SHA-256 | `c13d0bc6cca568d5880ee9c6e9e14f5324c21e52e8798e84bcf1e9928a2ea28d` (`game.exe`)。[テスト済みの実行ファイル](Game-Status.md#tested-executables)を参照 |
| 解像度 | 640×480 |

## 操作 {#controls}

A B C D は KOF XII と同じく筐体の SHOT1 SHOT4 SHOT2 SHOT5 にあります。テストメニューは
SHOT1-6 を A-F と呼び、INPUT SETTING の工場出荷設定「A D B E」がそこに弱パンチ、弱キック、
強パンチ、強キックを割り当てます。パッドには KOF の配置が割り当てられ、`X2_PAD` の文字 a-d
もそれに従います。(0.10.3 より前のプレイヤーは A B C D を SHOT1-4 に送っていました。その
埋め合わせに INPUT SETTING を「A B C D」にした人は、そこで DEFAULT を選び直してください。)
テストメニューはテストスイッチ (F2、または Select の長押し) で開きます。[操作](Controls.md)。

## 必要だったもの {#what-it-needed}

- **NESiCAxLive クライアント。** これがないとゲームは起動しません: ゲームはパイプ
  `\\.\pipe\nesys_games` に接続し、起動時の一連の要求 (サーバー認証、バージョン、ネットワーク
  設定、インカムモード、グローバル IP) を、それぞれ応答を待ちながら実行します。`hle/nesys.c` が
  そのクライアントです: 各要求に対し、ゲームが待っているイベントに変換する応答の種類 (ゲームの
  `0x7b9e30` にあるパーサーと起動時の状態から読み取ったもの) を空のペイロード (オフラインの
  筐体) で返し、NESiCA カードなし (`card_id` が空) と報告します。これでゲームが MSXML 4 の
  要求に進まずに済みます。ゲームのオーバーラップ読み込みが期待するとおり、パイプの読み込みは
  応答ができるまで保留されます。一連の処理全体は 1 秒もかからず、待つものも飛ばすものも
  ありません。
- **スレッドの実行前のスレッド ID。** libnesys は各パイプスレッドを、`_beginthreadex` が
  テーブルに格納した ID で探します。現在 `CreateThread` は Windows と同じく、スレッドの開始前に
  それを書き込みます (先に動いたスレッドが終了してしまい、約 8 回に 1 回、起動がサーバー認証で
  止まっていました)。
- **NESiCA カードリーダー**。COM2 上の 2 台目の JVS デバイスです: 汎用入力 (`0x26`、カード
  なし)、カード読み取り (`0x61`)、`0x62`。
- **iDmacDrv32.dll は cdecl。** 呼び出し側が引数を取り除きますが、HLE も取り除いていたため、
  スタックがずれていました (Gouketsuji は運よく問題になりませんでした)。
- **オブジェクトでないハンドルへの待機は即座に失敗します** (`WAIT_FAILED`)。Windows と同じ
  です: ゲームは一度も開いていないクライアント接続を、そのミューテックスを待つことで解体します。
- **カレントディレクトリ。** テストメニューの設定は `D:\Setting<日付>.txt`（ゲームフォルダの
  `drive_d/`）に保存されます。起動時にゲームはカレントディレクトリを保存して `d:\` に移り、
  `Setting*.txt`、`Ranking*.txt`、`CoinFile*.txt` を相対名で探してから戻ります。プレイヤーが
  この移動を無視していたため、検索はゲームフォルダで行われて何も見つからず、毎回の起動が既定値
  になっていました（[#22](https://github.com/PabloVSouza/typex2-recomp/issues/22)）。
  `SetCurrentDirectory` は Windows と同じく、存在するフォルダへ移るようになりました。
  KOF '98 UM と '98 UM FE も同じことをします。
- **空白のグリフは 0 バイトで、エラーではありません。** ゲームは `GetGlyphOutlineA` で
  テキストバッファのサイズを決めます。スペースに対する `GDI_ERROR` が 4 GB の確保と
  `std::bad_alloc` になっていました。現在 `RaiseException` は、停止する前に投げられた C++ の型と
  ゲストの呼び出しの連鎖を示します。
- **Windows の細かな機能:** `CreateFontIndirectA`、`GetTextMetricsA`、`GetGlyphOutlineA`、
  `D3DXCreateFontA`、デバッグ版 D3DX の `d3dx9d_42.dll`、OLE オートメーションの文字列と
  バリアント (`SysAllocString`、`VariantClear`、...)、名前付きパイプの呼び出し、`lstrlenW`、
  `IsDBCSLeadByte`。
- **Shift-JIS。** 起動画面のステータス行は Shift-JIS の文字列で、`IsDBCSLeadByte` で分割され、
  `GetGlyphOutlineA` で 1 文字ずつ描かれます。ゲームには、筐体の日本語版 Windows と同じく
  コードページ 932 が見えます (`cp932.c`)。
- **BMP のロゴ。** アトラクトモードは、ロゴ画面を 24 ビットの BMP から
  `D3DXCreateTextureFromFileExA` で読み込みます。0.7.7 までの D3DX は DDS と PNG しか読めません
  でした: 読み込みに失敗すると古いテクスチャポインターがゲームのリストに残り、アトラクト
  モードが約 2 分半後にクラッシュしていました (同じ作りの KOF '98 UM Final Edition で発見:
  [そのページ](Game-KOF-98-UM-FE.md))。

## 既知の問題 {#known-issues}

- 起動画面に NESiCA の排他制御を処理できなかったという表示 (NESiCAの排他制御が処理できません
  でした) が出た後、通常どおり起動します。この段階では NESiCAxLive クライアントからカード ID を
  読みますが、クライアントはカードなしと報告します: カードがあると、ゲームは MSXML 4 による
  XML の要求に進みますが、ランタイムには MSXML 4 がありません。
- ランキングなどの NESiCAxLive のネットワーク機能はオフラインです。
