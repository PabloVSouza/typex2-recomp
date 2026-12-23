<!-- translated from docs/Game-Persona-4-Arena.md at 733af81 -->

# Persona 4 The Ultimate in Mayonaka Arena

> **2026-12-23 時点の翻訳です。** このページは最新ではない可能性があります。最も正確で最新の情報は[英語版のページ](../Game-Persona-4-Arena.md)を参照してください。 <!-- i18n-notice -->

![typex2-recomp で動作する Persona 4 The Ultimate in Mayonaka Arena](../images/p4u.jpg)

| | |
|---|---|
| ボード | Type X2、NESiCAxLive (Atlus / Arc System Works。このビルド: バージョン 1.03、2012/9/20) |
| `games/` id | `p4u` |
| 状況 | macOS と Android アプリで **プレイ可能**: ムービー付きのアトラクトモード、タイトル、コイン / スタート、キャラクター選択、カラー選択、サウンド付きの対戦、テストメニュー。テスト用タブレットで対戦が 60 fps で動きます (1 フレームあたり約 8.5 ms のゲーム処理)。RetroArch はまだ未テストです。 |
| 実行ファイル | `game.exe` (TeknoParrot 形式のダンプも使えます) |
| テスト済みの SHA-256 | `c05040a80dc4573dc5b6aee436175f7afffdfacf688cb10659f33c7f803d0326` (`game.exe`)。[テスト済みの実行ファイル](Game-Status.md#tested-executables)を参照 |
| 解像度 | 1280×768 (HD)。640×480 (SD: 上下に帯の入った 5:3 の映像) |
| 必要なもの | 復号キー: ランチャーが `TypeXmulti/txac/` に取得します ([ランチャー](Launcher.md#decryption-keys)) |

## 操作 {#controls}

A B C D (弱・強攻撃、弱・強ペルソナ) は、BlazBlue と同じく筐体の SHOT1-4 に順に並んでいます
(テストメニューの INPUT DEVICE TEST ではボタン 1-5 が表示されます): パッドには BlazBlue の
配置が割り当てられ、`X2_PAD` は番号 1-4 を使います。ゲームの How to Play のカードでは、上段に
A C、下段に B D と描かれています。テストメニューはテストスイッチ (F2、または Select の長押し)
で開きます。[操作](Controls.md)。

## 必要だったもの {#what-it-needed}

- **XACT 3**。ゲームが COM を通して作成する Microsoft のサウンドエンジンです: `hle/xact.c` が
  グローバル設定、サウンドバンク (キュー、サウンド、トラック、ウェーブイベント、バリエーション)、
  メモリ上のウェーブバンク (MS ADPCM) を読み込み、キューを DirectSound の出力にミックスします。
  バンクは `.pac` ファイル (`FPAC`: それぞれウェーブバンクとサウンドバンクを 1 つずつ) に
  入っています。
- **NESiCAxLive クライアント** は KOF 2002 UM のものより多くの要求に応答します: 各応答は
  ゲームが確認するステータス (1 = ok) で始まり、hello には `card_id` を含めず (キーだけでカード
  ありとみなされ、MSXML 4 に進んでしまうため)、カードの状態 (要求 0x2) には "カードなし"
  (0x106)、ゲーム開始 (0x4) には 0x110、インカムログ (0x1d) には要求の最初の 8 バイトを返した
  0x124 を返します。その後ゲームはオフラインで動きます ("NESiCA can't be used")。シーンは NESiCA
  のタスクキューが空になるまで待つため、応答のない要求があると画面が黒いままになります。
- **復号キー。** キャラクターのスクリプトなどのデータは TXAC で暗号化されています。キーは
  ダンプではなく筐体に属するものです。プロジェクトにキーは含まれていません: ランチャーが
  ダウンロードします (上記参照)。
- **Windows の細かな機能:** `d3dx9_40.dll`、`CreateFontA` (本物のフォント: 代わりのハンドルでは
  `GetGlyphOutline` にフォントがなく、ゲームが `bad_alloc` を投げていました)、`crypt32.dll` の
  base64、プライベートフォントファイル (`AddFontResourceExA`: ゲームの Rodin と Skip のフォントは
  フォルダになく、システムフォントで代用します)。
- **ボリュームテクスチャ** (`D3DXCreateVolumeTextureFromFileInMemoryEx`、128×128×8 の DXT1
  ファイル): テレビスタジオなど、いくつかのステージがこれを読み込みます。ボリュームに対応する
  前は読み込みに失敗し、ステージの開始時にゲームがそのテクスチャを使った時点でクラッシュして
  いました ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12))。

## 既知の問題 {#known-issues}

- 専用のフォント (FOT-NewRodinPro、FOT-Skip) はダンプに含まれていません: メニューのテキストは
  システムフォントを使います。
- XACT: RPC カーブ、DSP エフェクト、音楽のトランジションはまだ実装していません。
