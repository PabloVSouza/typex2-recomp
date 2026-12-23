<!-- translated from docs/Game-SSF4-AE.md at 733af81 -->

# Super Street Fighter IV Arcade Edition

> **2026-12-23 時点の翻訳です。** このページは最新ではない可能性があります。最も正確で最新の情報は[英語版のページ](../Game-SSF4-AE.md)を参照してください。 <!-- i18n-notice -->

![typex2-recomp で動作する Super Street Fighter IV Arcade Edition](../images/ssf4ae.jpg)

| | |
|---|---|
| ボード | Type X2 (2010、Capcom) |
| `games/` id | `ssf4ae` |
| 状況 | macOS で **プレイ可能**。Android の RetroArch で **プレイ可能**: Vulkan で 60 fps (Galaxy Tab A11 の対戦中、GPU は 1 フレーム約 12 ms)。Android アプリは未テストです。 |
| 実行ファイル | `game.exe` |
| テスト済みの SHA-256 | `23b91933652b62d35ce86c268bea4d57f7497d786dd267e266416d8df4203f3e` (`game.exe`)。[テスト済みの実行ファイル](Game-Status.md#tested-executables)を参照 |
| 解像度 | 1280×720 (HD)。640×480 (SD、4:3 の映像) |

## 操作 {#controls}

ボタンは 6 つです:

| 筐体のボタン | 技 |
|---|---|
| SHOT1 | LP |
| SHOT2 | MP |
| SHOT3 | HP |
| SHOT4 | LK |
| SHOT5 | MK |
| SHOT6 | HK |

標準のパッド配置:

| パッドのボタン | 技 |
|---|---|
| Y X R1 | LP MP HP |
| B A R2 | LK MK HK |
| L1 | パンチ 3 つ同時 |
| L2 | キック 3 つ同時 |

段が L1 Y X R1 / L2 B A R2 の 8 ボタンスティックでは、RetroArch と同じく標準の配置が
そのまま合います (L1 / L2 がパンチ / キック 3 つ同時):

```
X2_PAD=l1=123,west=1,north=2,r1=3,l2=456,south=4,east=5,r2=6
```

## 必要だったもの {#what-it-needed}

- **シェーダー。** D3D9 のシェーダーアセンブリ (`gfx/d3dasm.c`)。バイトコードと同じように
  変換します。
- **マルチレンダーターゲット。** これがないとブルームが出ませんでした。
- **ネットワーク。** Winsock のスタブはネットワークが切断されていると報告します。この
  ビルドは "stand-alone" ビルドなので、通信対戦はオフです。
- **フレームリミッター。** ゲームは 1/60 s が経つまで `QueryPerformanceCounter` で空回り
  します。RetroArch 自身のクロックと競合してフレームを落としていたため、`lift.rs` の
  バイトパッチでこの空回りを飛ばします。
- **オーディオスレッド。** オーディオミキサーは TIME_CRITICAL の優先度で動きます。
  `SetThreadPriority` を尊重するとビッグコアに載るので、メインスレッドがそのロックを待つ
  時間が減ります。
- **Android の GPU 処理。**
  - アルファテストは必要なシェーダーバリアントにだけコンパイルし、early-Z を有効に保ちます:
    対戦の GPU 時間は 1 フレーム 15.0 ms から 11.6 ms になりました。
  - fp16 のピクセルシェーダー。
  - 不透明な DXT1 テクスチャに RGB565。

## 既知の問題 {#known-issues}

- OpenGL (`X2_RENDERER=gl`) では、Galaxy Tab A11 (Mali-G57 MC2) でいくつかのステージが GPU 律速で 50-55 fps になります。
- 対応しているのは最終版 (2012、1.1) だけです。v1.0 Export などの初期ビルドはデータファイル
  (TXAC) をランチャーが取得しないキーで暗号化しており、"Initializing..." で止まります
  ([#11](https://github.com/PabloVSouza/typex2-recomp/issues/11))。
- 通信対戦はオフです: これは stand-alone ビルドです。
- オープニングムービーの別トラックの英語音声は、このビルドのファイルに含まれていません。
- Android の RetroArch: MP+MK (セービングアタック) と投げには、RetroArch の *Input Block Timeout*
  を 2 ms にする必要があります。標準の 0 では、両方のボタンを同時に報告するスティックでも、
  コアには 16-31 ms 離れて届き (`X2_PADLOG=1` と `getevent` の比較)、ゲームはそれを 2 回の
  押下と受け取ります ([詳細](Android-and-RetroArch.md#the-retroarch-core))。
