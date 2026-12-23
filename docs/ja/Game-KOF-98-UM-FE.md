<!-- translated from docs/Game-KOF-98-UM-FE.md at 733af81 -->

# The King of Fighters '98 Ultimate Match Final Edition

> **2026-12-23 時点の翻訳です。** このページは最新ではない可能性があります。最も正確で最新の情報は[英語版のページ](../Game-KOF-98-UM-FE.md)を参照してください。 <!-- i18n-notice -->

![typex2-recomp で動作する The King of Fighters '98 Ultimate Match Final Edition](../images/kof98umfe.jpg)

| | |
|---|---|
| ボード | Type X2、NESiCAxLive (SNK Playmore、2011。このビルド: バージョン 1.10、2011/11/25) |
| `games/` id | `kof98umfe` |
| 状況 | macOS と Android アプリで **プレイ可能**: アトラクトモード、コイン / スタート、NESiCA の案内、How to Play、モード・メンバー・オーダーの選択、対戦、テストメニュー。テスト用タブレットで対戦が 60 fps で動きます (1 フレームあたり約 3 ms のゲーム処理)。RetroArch はまだ未テストです。 |
| 実行ファイル | `game.exe` (TeknoParrot 形式のダンプも使えます: フォルダ内の追加のファイルは無視されます) |
| テスト済みの SHA-256 | `61948abaaabb1b4dba9fa443936978e053fef15b741d917f287fea0cb38190ca` (`game.exe`)。[テスト済みの実行ファイル](Game-Status.md#tested-executables)を参照 |
| 解像度 | 640×480 |

## 操作 {#controls}

テストメニューの INPUT SETTING では、弱 / 強パンチが筐体のボタン A と B、弱 / 強キックが
D と E にあります (INPUT TEST では SHOT1-6 に A-F が表示されます): KOF XII の配置 (上段
SHOT1 SHOT2、下段 SHOT4 SHOT5) なので、パッドには KOF の配置が割り当てられ、`X2_PAD` の文字
a-d も他の KOF と同じように使えます。テストメニューはテストスイッチ (F2、または Select の
長押し) で開きます。[操作](Controls.md)。

## 必要だったもの {#what-it-needed}

新しいものはほとんどありません: このゲームは KOF 2002 UM と同じ作りで、同じ部品を使います。

- **I/O。** 操作はタイトーの FAST I/O ボード (`iDmacDrv32.dll`。Goketsuji、KOF 2002 UM と同じ)
  から来ます。COM2 の JVS デバイスは NESiCA カードリーダーです (カードなし)。NESiCAxLive
  クライアントのパイプは KOF 2002 UM のものです (`hle/nesys.c`)。
- **Shift-JIS。** NESiCA の案内とテストメニューは `GetGlyphOutlineA` で描かれる日本語の
  テキストです: 他の NESiCAxLive のゲームと同じく、ゲームはコードページ 932 で動きます。
- **D3DX での BMP ファイル。** ロゴ画面は 24 ビットの BMP で、`D3DXCreateTextureFromFileExA` で
  読み込まれますが、これは DDS と PNG しか読めませんでした。ゲームは読み込んだテクスチャを
  結果を確認せずにリストに加えるため、読み込みに失敗すると古いポインター (パレットの
  テクスチャ) がそこに入り、アトラクトモードがループするときに 2 回解放されていました:
  約 2 分後のクラッシュです。現在 D3DX は非圧縮の BMP (8、24、32 ビット) を読めます。
  KOF 2002 UM も同じファイルを読み込み、同じクラッシュがありました。

## 既知の問題 {#known-issues}

- メンバー選択で、約 10 フレームより短いスクリプトの入力が取りこぼされていました (それより
  長いものは動きます)。
