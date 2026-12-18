<!-- translated from docs/Hardware.md at 94cebc6 -->

# ハードウェア

> **2026-12-17 時点の翻訳です。** このページは最新ではない可能性があります。最も正確で最新の情報は[英語版のページ](../Hardware.md)を参照してください。 <!-- i18n-notice -->

## テスト端末 {#test-devices}

このドキュメントにある動作状況と性能の数値は、すべて次の 2 台で計測したものです:

| 端末 | 詳細 | 用途 |
|---|---|---|
| Apple M3 Pro 搭載の Mac | macOS、スタンドアロンの SDL3 ビルドで OpenGL 3.3 | 開発、リグレッション用スクリーンショット、ヘッドレスのテスト実行 |
| Samsung Galaxy Tab A11、RAM 8 GB / 128 GB（SM-X130） | MediaTek Helio G99: 高性能コア 2 + 高効率コア 6、Mali-G57 MC2（GLES 3.2、S3TC なし）、Android 16 | Android での性能: RetroArch（`gl` ドライバー）とスタンドアロンアプリ、ES-DE から起動 |

このタブレットは控えめなミドルレンジ端末なので、「タブレットで 60 fps」なら、現行のほとんどのスマートフォンでは
余裕があります。より高速な GPU なら、ここで GPU がボトルネックになっているステージ（50-55 fps の SSF4 AE の
一部のステージなど）も 60 fps に届くはずです。

## オリジナルの基板 {#original-boards}

仕様は Wikipedia の [Taito Type X](https://en.wikipedia.org/wiki/Taito_Type_X) の記事によります。

### Type X / Type X+（2004–） {#type-x--type-x-2004}

| | |
|---|---|
| OS | Windows XP Embedded |
| CPU | Intel Celeron 2.5 GHz（最大で Pentium 4 3.0 GHz） |
| チップセット | Intel 865G |
| RAM | 256 MB DDR（最大 2 GB） |
| GPU | AGP 8x: ATI Radeon 9600 SE / 9600 XT / X700 PRO |
| ストレージ | PATA / SATA ハードディスク |

Type X+ は同じ基板に、より強力なグラフィックカードを載せたものです。

### Type X2（2007–2015） {#type-x2-20072015}

| | |
|---|---|
| OS | Windows XP Embedded |
| CPU | LGA 775: Celeron D 352、Pentium 4 651、Core 2 Duo E6400 |
| チップセット | Intel Q965 + ICH8 |
| RAM | DDR2 667/800、512 MB – 4 GB |
| GPU | PCIe x16: Radeon X1600 Pro / X1300 LE、GeForce 7900 GS / 7600 GS / 7300 GS |
| 映像出力 | 640×480、1280×720、1920×1080 |
| I/O | JVS 1、USB 2.0 4、シリアル、パラレル、PS/2、SATA |

Wikipedia によると、Windows XP Embedded のドライバーの違いのため、ソフトウェアは Type X と Type X2 の間で
互換性がありません。ゲームはもう Windows 上で動くわけではないので、ここでは関係ありません。

## ランタイムがエミュレートするもの {#what-the-runtime-emulates}

| 筐体の部品 | typex2-recomp での扱い |
|---|---|
| x86 CPU | C にリコンパイルされたコード。ゲストスレッド 1 つにつきホストスレッド 1 つで、並列に動きます。ARM では、x86 のメモリセマンティクスを保つため共有ストアの順序を守ります（`X2_TSO`）。 |
| Windows XP | インポートされる関数のホスト実装: kernel32、user32、gdi32、advapi32 の暗号機能、ole32、winmm、Winsock のスタブ（`runtime/src/hle/`）。 |
| GPU、Direct3D 9 | D3D9 / D3DX オブジェクトはホストの COM オブジェクトになります。フレームはゲームスレッドで記録され、OpenGL 3.3 / GLES 3.2 で再生されます。シェーダーはバイトコード、アセンブリ、HLSL ソース、コンパイル済みエフェクトから GLSL に変換され、固定機能パイプラインは生成されたシェーダーになります。 |
| サウンド | DirectSound をランタイムがミックスし、SDL3 または libretro から出力します。 |
| ムービー | DirectShow のグラフを FFmpeg でデコードします（WMV / WMA）。 |
| JVS I/O ボード | COM2 上でエミュレートします（`runtime/src/jvs.c`）: アドレス割り当て、スイッチ、コイン、アナログ、ランプ。BlazBlue CT が JVS の前に送るコントローラーのハンドシェイクにも応答します。 |
| テスト / サービスボタン、コインシュート | キーボード、パッド（Select = コイン、長押しでテスト）、またはタッチオーバーレイ。 |
| ハードディスク | ゲームフォルダ。セーブはゲームが書き込む場所に保存されます（`sv/`、`Ranking/`、...）。 |
