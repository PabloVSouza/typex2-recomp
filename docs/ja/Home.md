<!-- translated from docs/Home.md at 94cebc6 -->

# typex2-recomp ドキュメント

> **2026-12-17 時点の翻訳です。** このページは最新ではない可能性があります。最も正確で最新の情報は[英語版のページ](../Home.md)を参照してください。 <!-- i18n-notice -->

typex2-recomp は、32 ビット x86 の Windows XP プログラムであるタイトーの
Type X2 アーケードゲームを、macOS と Android のネイティブプログラムに変換します。
これはエミュレーションではなく、静的再コンパイルです:
- `x2recomp` がゲームの `game.exe` を、事前に一度だけ C に変換します。
- C のランタイムが、ゲームが Windows に期待するものを提供します: メモリ、スレッド、
  Win32、Direct3D 9、D3DX、DirectSound、DirectShow、そしてアーケードの I/O ボード。

各ゲームは次のどちらかの方法で動きます:
- スタンドアロンアプリ (SDL3。Android では ES-DE から起動);
- 対応ゲームをすべて収めた RetroArch のコア。

### TeknoParrot との比較 {#compared-with-teknoparrot}

| | TeknoParrot / OpenParrot | typex2-recomp |
|---|---|---|
| 方式 | Windows 上で元の `game.exe` を実行し、その周りの筐体ハードウェア (I/O ボード、ドングル、NESiCAxLive サービス) をエミュレートします | `game.exe` を一度だけネイティブコードに変換し、Windows、Direct3D 9、サウンド、筐体のハードウェアを再実装します |
| 動作環境 | Windows PC (x86) | Android (ARM)、macOS (Apple Silicon)。Windows と Linux のビルドもあります |
| グラフィックス | PC 自身の Direct3D | 独自の Direct3D 9 を通して Vulkan、Metal または OpenGL |
| フロントエンド | 独自のランチャー | 独自のランチャーとアプリ、RetroArch、ES-DE |
| ゲーム | 多数のアーケード PC にわたる数百本 | ここで移植したもの ([ゲームの状況](Game-Status.md))。それぞれに個別の作業が必要です |
| ゲームファイル | ご自身のダンプ | ご自身のダンプ。TeknoParrot 形式のダンプも使えます |

TeknoParrot が筐体の部品の代わりを必要とする箇所では、このプロジェクトも同様に、
ゲーム自身のコードをもとに代わりを書いています: JVS と "FAST I/O" ボード、
NESiCA カードリーダー、NESiCAxLive クライアントです ([アーキテクチャ](Architecture.md))。

## ページ一覧 {#pages}

| ページ | 内容 |
|---|---|
| [ゲームの状況](Game-Status.md) | Type X / X+ と Type X2 の全ゲームの状況、次の候補 |
| [既知の問題](Known-Issues.md) | 現在のバージョンでまだ動かないもの |
| [ランチャー](Launcher.md) | デスクトップアプリ: プレイ、Android / RetroArch 向けエクスポート、ダウンロードされるビルドツール |
| [ハードウェア](Hardware.md) | Type X と Type X2 のボード、ランタイムがそれをどう代替するか |
| [ソースからのビルド](Building.md) | デスクトップ向けビルド、ツール、コントリビュート、リリース |
| [アーキテクチャ](Architecture.md) | リコンパイラとランタイムの内部構造 |
| [ゲームの移植](Porting-a-Game.md) | 新しいゲームを動かすための手順 |
| [操作](Controls.md) | キーボード、パッド、`X2_PAD` / `X2_INPUT`、各ゲームのボタン配置 |
| [セーブステート](Save-States.md) | 対戦中のある瞬間の保存と読み込み、その制限 |
| [Android と RetroArch](Android-and-RetroArch.md) | ビルド、インストール、ES-DE、パフォーマンス改善 |
| [デバッグ](Debugging.md) | 過去のバグを見つけた方法と、デバッグ用スイッチ |
| [進捗ログ](Progress-Log.md) | マイルストーンごとの変更点 |
| [提案: 端末上でのビルド](On-Device-Builds.md) | 未解決の検討事項: ゲームを自ら再コンパイルする自己完結型の Android アプリ |

ゲームのページ:
- [KOF XII](Game-KOF-XII.md)
- [KOF XIII](Game-KOF-XIII.md)
- [KOF XIII Climax](Game-KOF-XIII-Climax.md)
- [SSF4 AE](Game-SSF4-AE.md)
- [BlazBlue CS](Game-BlazBlue-CS.md)
- [BlazBlue CT](Game-BlazBlue-CT.md)
- [KOF '98 UM](Game-KOF-98-UM.md)
- [KOF MI Regulation A](Game-KOF-MI-Regulation-A.md)
- [Samurai Shodown EoD](Game-Samurai-Shodown-EoD.md)
- [Gouketsuji Ichizoku Matsuri](Game-Gouketsuji-Matsuri.md)
- [KOF 2002 UM](Game-KOF-2002-UM.md)

## クイックスタート {#quick-start}

プレイヤーの方: まずリポジトリの [README](../../README.md) (ダウンロード、はじめに)、
次に [Android と RetroArch](Android-and-RetroArch.md) と
[操作](Controls.md) をご覧ください。開発者の方: [ソースからのビルド](Building.md) と、
[デバッグ](Debugging.md#switches) にある `X2_*` スイッチの一覧をご覧ください。
コントリビューターとコーディングエージェント向けのルールは [CLAUDE.md](../../CLAUDE.md) にあります。

## 法的事項 {#legal}

リポジトリにはプロジェクト自身のコードとドキュメントしか含まれていません。各ゲームは
ご自身でお持ちのものが必要です。ゲームの実行ファイル、アセット、生成された C コード
(`games/*/gen/`) がコミットされることはありません。スクリーンショットはゲームの実行中の様子です。
