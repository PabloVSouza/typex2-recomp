<!-- translated from docs/Game-Gouketsuji-Matsuri.md at 733af81 -->

# Gouketsuji Ichizoku Matsuri Senzo Kuyou

> **2026-12-23 時点の翻訳です。** このページは最新ではない可能性があります。最も正確で最新の情報は[英語版のページ](../Game-Gouketsuji-Matsuri.md)を参照してください。 <!-- i18n-notice -->

![typex2-recomp で動作する Gouketsuji Ichizoku Matsuri Senzo Kuyou](../images/goketsuji.jpg)

| | |
|---|---|
| ボード | Type X2、NESiCAxLive (Atlus / Noise Factory。このビルド: バージョン 1.0.1、2011/12/1) |
| `games/` id | `goketsuji` |
| 状況 | macOS と Android アプリで **プレイ可能**: オープニングムービー付きのアトラクトモード、コイン / スタート、キャラクター選択、サウンド付きの対戦、テストメニュー。テスト用タブレットでは、アプリでも RetroArch のコアでも (そちらはスクリプトによる対戦) 対戦が 60 fps で動きます。 |
| 実行ファイル | `Game.exe` (ランタイムとランチャーは大文字小文字に関係なく見つけます)。 |
| テスト済みの SHA-256 | `49efbf1cc34ce912eec5385224fdd0ea5be9736cd25cf2fb83e59fc5e3bb509d` (`Game.exe`)。[テスト済みの実行ファイル](Game-Status.md#tested-executables)を参照 |
| 解像度 | 640×480 |

## 操作 {#controls}

ゲーム自身の BUTTON SETTINGS では、弱 / 強パンチが筐体のボタン 1 と 2、弱 / 強キックが 4 と 5
にあります。KOF の上段 A C / 下段 B D と同じボタンなので、パッドには LP HP / LK HK と呼ぶ
ボタンで KOF の配置が割り当てられます。各プレイヤーは別々の I/O ノードです。テストスイッチ
(F2、または Select の長押し) で日本語のテストメニューが開きます。配置: [操作](Controls.md)。

## 必要だったもの {#what-it-needed}

- **iDmacDrv32.dll。** NESiCAxLive の筐体は、タイトーの "FAST I/O" ボードを通して操作を
  読み込みます。これは `iDmacDrv32.dll` から序数で開かれ、レジスタとしてポーリングされます:
  0x4000 / 0x4004 のノードのステータスワード (両方のノードが接続済みとして読めないと、
  ゲームは FAST IO INITIALIZE ERROR で止まります)、0x4120 / 0x41a0 のプレイヤーごとの入力
  ワード、0x4140 / 0x41c0 のコインカウンター。`hle/idmac.c` は JVS ボードと同じ入力状態
  (`jvs_get_switches`) からそれらを返します。`GetProcAddress` は序数も解決するようになりました。
- **setjmp / longjmp。** ゲームのタスクシステムは、スケジューラーに `longjmp` で戻ることで
  タスクを終了します。リコンパイラは MSVC の `_setjmp3` を認識し、その呼び出しすべてを同じ
  フレーム内のホストの `setjmp` と対にします。ゲストの `longjmp` がその呼び出しの戻りアドレスに
  ジャンプすると、ディスパッチャーがホストをそこへ `longjmp` させます (`X2_SETJMP`、
  `dispatch.c`)。KOF XII、XIII、XIII Climax、SSF4 も (画像デコーダーで) `_setjmp3` を呼びますが、
  害はありません。
- **ID3DXSprite と ID3DXFont。** すべてが `ID3DXSprite` で描かれ (`hle/d3dx_sprite.c`: `Draw` で
  キューに入れたスクリーン空間の四角形を、`End` でデバイス自身のメソッドを通して描画)、
  テストメニューは `ID3DXFont` で描かれます (`hle/d3dx_font.c`: ホストのフォントバックエンドから
  得たグリフをアトラステクスチャに入れ、スプライトとして描画)。
- **オープニングムービー。** ムービーのサイズで RGB24 を要求するサンプルグラバー (以前は
  KOF XII の 1280×720 の YV12 に固定されており、ゲームが 480 行のテクスチャに 720 行を
  コピーしていました)、`IVideoWindow`、そして最後にだけ完了を報告する
  `IMediaEvent::WaitForCompletion` (以前はすぐに "complete" と返していたため、ムービーが
  1 フレームで止まっていました)。
- **NESiCAxLive クライアント。** ゲームは名前付きパイプ、共有メモリ、
  `HKLM\SOFTWARE\TAITO\NESiCAxLive` を通してクライアントを探します。どれもなければ初期設定で
  動きます。そのためにファイルマッピングとワイド文字版のレジストリ呼び出しを実装しています。
- **バイトのリングとしてのサウンドバッファ。** 音楽と音声は 22050 バイトのチャンクで、56447
  バイト (16 ビットステレオ) と 14111 バイト (16 ビットモノラル) の DirectSound バッファに
  ストリーミングされます。これは整数個のフレームにならないサイズで、オフセットはバッファ
  サイズで折り返されます。折り返すたびにフレームの始まりが数バイトずつずれていきます。
  `hle/dsound.c` はそれを追跡し (`phase`)、バッファの末尾をまたいでフレームを読みます。
  フレーム境界に揃えたオフセットから読むと、広帯域のノイズとして再生されていました
  ([#13](https://github.com/PabloVSouza/typex2-recomp/issues/13))。
- **設定。** `Debug.ini` は `GetPrivateProfileIntW` / `WritePrivateProfileStringW` で読み込まれます
  (テストメニューが書き込みます)。
- **大文字小文字。** ゲームは `Data/Effect` フォルダにある `data\effect\...` を要求します:
  大文字小文字を区別するストレージ (Android、Linux) では、パスを大文字小文字を区別せずに
  照合します。
- **RetroArch での 60 fps** には 3 つの変更が必要でした (対戦中は約 46 で動いていました):
  - ゲームはスプライトのグループごとに、自身の解像度で 2048x1024 のターゲットに組み立てて
    バックバッファにコピーし、1 フレームに約 146 回ターゲットを切り替えます。バックバッファを
    大きくしても細部は増えないので、1x で描画します (`X2_BB_SCALE` で上書き可能): タブレットの
    Mali-G57 で 1 フレームあたり約 4 ms の GPU 時間の削減です。
  - コアはフレームを専用のスレッドで再生する (すべてのゲーム) ので、その処理は RetroArch の
    映像と音声の待ち時間に加算されず、重なります。
  - ゲーム自身のフレームリミッター (`0x4be530` のメインループが前のフレームから 15.78 ms
    経つまで待つ) はコアではオフにしています: RetroArch のクロックとうなりを起こしていました
    (`X2_LIMITER=1` で残せます)。

## 既知の問題 {#known-issues}
