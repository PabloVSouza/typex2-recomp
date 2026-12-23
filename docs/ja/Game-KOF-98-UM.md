<!-- translated from docs/Game-KOF-98-UM.md at 733af81 -->

# The King of Fighters '98 Ultimate Match

> **2026-12-23 時点の翻訳です。** このページは最新ではない可能性があります。最も正確で最新の情報は[英語版のページ](../Game-KOF-98-UM.md)を参照してください。 <!-- i18n-notice -->

![typex2-recomp で動作する The King of Fighters '98 Ultimate Match](../images/kof98um.jpg)

| | |
|---|---|
| ボード | Type X (2008、SNK Playmore): プロジェクトで最初の Type X のゲーム |
| `games/` id | `kof98um` |
| 状況 | macOS と Android の RetroArch で **プレイ可能**: アトラクトモード、コイン / スタート、チーム選択、ステージとサウンドが揃った対戦。テスト用タブレットで 60 fps (5 分間の実行で最悪の停止は約 120 ms)。Android アプリではスクリプトによる対戦が 60 fps で動きます。 |
| 実行ファイル | `launcher.exe`。ランタイムは `game.exe` を探し、次に `launcher.exe` を探します。 |
| テスト済みの SHA-256 | `34df7228c337bfc37bce881bef384a5bc15136b28c2fd7651c3f99fa03d507fa` (`launcher.exe`)。[テスト済みの実行ファイル](Game-Status.md#tested-executables)を参照 |
| 解像度 | 640×480 |

## 操作 {#controls}

[KOF XII](Game-KOF-XII.md) と同じパネル、同じ標準配置です。ゲームの INPUT TEST で、
A B C D が筐体の SHOT1、SHOT4、SHOT2、SHOT5 にあることを確認済みです。テストメニューは
テストボタン (F2、または Select の長押し) で開きます。

## 必要だったもの {#what-it-needed}

- **固定機能のグラフィックス。** このゲームは一部を Direct3D の固定機能パイプライン
  (`SetFVF` とテクスチャステージステート、シェーダーなし) で描画します。`gfx/ffp.c` が
  同等の vs_2_0 / ps_2_0 シェーダーを生成し、それが通常のシェーダーの経路を通ります。
  [アーキテクチャ](Architecture.md) を参照してください。
- **変換済みの頂点は頂点シェーダーを通りません。** ステージは、ゲーム自身の頂点シェーダーが
  バインドされたまま `SetFVF(XYZRHW | DIFFUSE | TEX1)` で描かれます。D3D9 では変換済み
  (XYZRHW) の頂点は頂点処理を通らないため、幅 320 の空間に写すシェーダーの行列を、これらの
  640×480 のピクセル座標に適用してはいけません。
- **パレット化されたグラフィックス。** スプライトとステージのタイルは L8 のインデックス
  テクスチャで、ゲームのピクセルシェーダーが 16×256 の A4R4G4B4 パレットを参照します。
- **短命なスレッド。** サウンドのタイマーはすべて、16 ms ごとに再設定されるワンショットの
  `timeSetEvent` です。現在は各タイマースロットが再利用可能なスレッドを 1 つ持ちます。
  タイマーごとにスレッドを作っていたときは、タブレットで数分のうちにハンドルテーブルを
  使い切っていました。スレッドのスタックとスレッドブロックもスレッドの終了時に解放
  されます。以前は約 30 秒でアドレス空間が尽きていました。
- **PulseEvent。** サウンドのスレッドはタイマーの `PulseEvent` を待ちます。以前の
  set-yield-reset による実装ではそれらが待たされ続け、音が出ませんでした。現在、待機側は
  パルスの回数を比較します。
- **Windows の細かな機能。** `PostMessageA`、`wsprintfA`、`GetMessageA`、描画とダイアログの
  スタブ (誰も開けないメニューの奥にある About ボックス)、`SetCurrentDirectoryA`、
  デバッグ版 D3DX の `d3dx9d_36.dll` のエイリアス、`D3DXGetShaderVersion`。

## 既知の問題 {#known-issues}

- ゲームは毎フレーム、パレットを 9 段階のミップレベルすべて再アップロードします。今のところ
  害はありません: タブレットは 1 フレームあたり約 3 ms のゲーム処理で 60 fps を保ちます。
