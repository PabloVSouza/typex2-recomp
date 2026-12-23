<!-- translated from docs/Launcher.md at 79c41eb -->

# ランチャー

> **2026-12-21 時点の翻訳です。** このページは最新ではない可能性があります。最も正確で最新の情報は[英語版のページ](../Launcher.md)を参照してください。 <!-- i18n-notice -->

![Mac でのランチャーのライブラリ](../images/launcher-library.jpg)

ランチャーは macOS、Linux、Windows 向けのデスクトップアプリで、Android では Type X2 アプリです。
コンピューターでは、お持ちのゲームをターミナルを使わずにネイティブのビルドに変えます:

- **このコンピューター向け**: ランチャーからプレイするため;
- **ほかのプラットフォーム向け**: Android 用の RetroArch の core、Android アプリ用のゲームパック、
  またはこのコンピューター用の RetroArch の core。

Android ではゲームをプレイします: ライブラリは ES-DE の ROMs フォルダから、各ゲームのコードはその
パックから来ます（[Android と RetroArch](Android-and-RetroArch.md#the-app)）。

`launcher/` にある Tauri のアプリです（バックエンドは Rust、フロントエンドは React）。

## できること {#what-it-does}

| ページ | |
|---|---|
| ライブラリ | ゲームフォルダを追加するか、複数のゲームを含むフォルダをスキャンします（4 階層まで探索。隠しフォルダは飛ばし、各ゲームは最初のコピーが有効）。ゲームは `game.exe` / `launcher.exe`（PE のイメージサイズとエントリポイント）で識別されるので、フォルダ名は関係ありません。まだ対応していないゲームも、フォルダ名で *未対応* として一覧に出ます。 |
| 設定 | タブに分かれています。**一般:** 言語、アップデート（下記）、**変更…** のあるデータフォルダ（[データフォルダ](#the-data-folder)）、`x2-player` をユーザーの PATH に入れる **PATH に追加**（[ランチャーなしでプレイする](#playing-without-the-launcher)）。**ビルド**（デスクトップ）: ビルドのジョブと Android NDK。**コントローラー:** すべてのゲームの操作（`pages/settings/ControlsSettings.tsx`、`config.json` に `Controls` として保存）: 各プレイヤーのコントローラー（`device`、`device2`: `x2-player --list-pads` が示す名前によるコントローラー、またはキーボード。すべてのゲームに `X2_PLAYER1` / `X2_PLAYER2` として書かれます）、ボタン名、配置（ゲームのデフォルトを使うコントローラー、またはアーケードスティック: 横一列 4、3 + 3、4 + 4、L1 / L2 が先頭の 4 + 4、`STICK_PRESETS`。すべての種類のゲームに一度に設定し、図もそれに従います: `art`、`art2`）、ゲームの種類ごとの配置（`games::family`: kof、sf4、bb。`pads`、プレイヤー 2 が独自の配置を持つときは `pads2`、`own2`）、キーボード（`keys`、プレイヤーごとにキーボードに描かれます、`KeyboardMap`）。ゲームは独自の操作を持たない限りこれに従います（`GameSettings::own_controls`。古い設定で未設定のとき: 配置かキーが設定されていれば独自のもの）。`GameSettings::resolved` が実際に使う設定を返し、それがゲームの `x2.env` に書かれます。その最初の行（`FROM_CONTROLS`）により、Android がファイルを読み戻したときもゲームは従ったままになります。このページを保存すると、従っているすべてのゲームが書き直されます。カスタマイズしたゲームは一覧に出て、それぞれ再び従わせることができます。 |
| ゲーム | このコンピューター向けのビルドまたは再ビルド、プレイ / 停止、表示のオプション（フルスクリーン、vsync、FPS カウンター、描画スケール、SD モードのあるゲームの解像度、アスペクト比、CRT 用のフルスクリーン時の表示モード。Android ではタッチパッドとそのボタン: このプロジェクトの配置、Neo Geo、または 4 個 2 列のカスタム、`X2_TOUCH_BUTTONS` として保存）、コントローラーの配置（ゲームごとのプリセット。プレイヤーのコントローラーまたはアーケードスティックの図（横一列 4、3 + 3、4 + 4、L1 / L2 が先頭の 4 + 4: `padArt.ts` の `STICK_ROWS`。スティックごとの各ゲーム系列の配置もここにあり、*このゲームの配置を使う* で適用されます）、ゲームでの各ボタンの役割を示すコントローラーの図。押しているボタンは点灯し、ボタンをクリックするとその動作を選べます。狭いページ（縦向きのスマートフォンやタブレット）では、パッドだけを表示し、その下にボタンの一覧を出します。あるいは動作ごとに: 割り当てを押してから、コントローラーのボタンを押します。`X2_PAD` の行として保存。ボタン名は接続したコントローラーに合わせます: Xbox か PlayStation かを Gamepad API の名前で区別する（`gamepad.ts` の `padKind`）か、手で選んで記憶します。コントローラーが見つからなければ両方を表示します。Android ではアプリがコントローラーのすべてのボタンとトリガーをページ自体に渡すので、Android が知らないスティック（L2 / R2 がトリガーのもの）も割り当てられます）、デスクトップではコントローラーの横のキーボードタブで両プレイヤーのキー（キーをクリックして新しいキーを押す。デフォルトと異なる項目を `X2_KEYS` として保存。矢印キーはページの移動ではなく入力の取得に届きます）、ログの詳細度、追加の `X2_*` スイッチ。 |
| エクスポート | ターゲットとゲームを選びます。結果はランチャーの `exports/<target>/` フォルダに置かれます。Android のエクスポートは接続したデバイス（USB デバッグ、または `adb` とペアリングしたワイヤレスデバッグ）へ直接送れます: **デバイスに送信** はゲームパックを Type X2 アプリのフォルダに置くか（アプリが開くときにインストールします）、RetroArch の *Install or Restore a Core* 用に core を `RetroArch/downloads/` にコピーします。 |
| ビルドツール | ビルドに必要なもの、各ツールの入手元、ダウンロードとその削除。Android の platform tools（`adb`、デバイスに送信用）もここでダウンロードするか、Android SDK から使います。 |
| ログ | ゲームの出力とビルドツールの出力。**問題を報告** はレポート（ランチャーのバージョン、システム、各ゲームのビルド状態、両方のログの最後の 200 行。ホームフォルダは `~` と表示）をコピーし、それを貼り付ける新しい GitHub の issue を開きます。 |
| このアプリについて | ランチャーとは何か: 海賊版禁止の方針（[方針](Policy.md)）、プロジェクトを支援する任意のリンク（`.github/FUNDING.yml` と同じ）、インストールの情報（バージョン、キット）。設定は設定ページにあります。 |

**ゲームのアート。** ライブラリのカードとゲームのページには各ゲームのアートが表示されます: まずユーザー自身が
ES-DE でスクレイピングしたメディア（ファンアート、スクリーンショット、タイトル画面、miximage、次にカバー。
ゲームのフォルダ名にちなんだ名前で、ES-DE のメディアフォルダにあるもの: `~/ES-DE/downloaded_media`、
Android では `/storage/emulated/0/ES-DE/downloaded_media`、または ES-DE で設定した MediaDirectory）、
なければ libretro のサムネイルサーバー（`thumbnails.libretro.com`、RetroArch のもの。リクエストに含まれる
のはゲーム名だけです）にあるゲームの家庭用移植版の画像を、データフォルダの `art/` に一度だけ取得します。
どちらもなければカードは無地の背景になります。更新でアートを読み直します。狭いウィンドウ（縦向きの
タブレット）ではサイドバーがアイコンの列になります。ロゴの横のボタンでそれを隠すと（フルスクリーン
モード、記憶されます）、ロゴとそのボタン（元に戻すボタン）だけが残り、ライブラリが幅いっぱいに広がります。
`art.rs`。

**コントローラー。** ランチャーはコントローラー（または矢印キー）で操作できます: 十字キーか左スティックで
その方向の最も近いコントロールに移動し、A で押し、B でメニューを閉じるかライブラリに戻ります（Android の
戻るも同じで、アプリを抜けるのはライブラリからだけです）。ゲームのカードは 1 つの停止位置です: A でゲームを
プレイし（ここで起動できないときはそのページ）、X でそのページを開きます。コントローラーのボタン（または
矢印キー）を押すと、すべてのコントロールがフォーカスの枠なしで同じ方法で強調されます: フォーカスのある
ものは元の濃さのまま少し大きくなり、ページやサイドバーのほかのものは薄くなります。次にタッチするか
クリックするまで続きます。フォーカスのあるコントロールはスクロールしてもページの中央に保たれます。上下に
その方向のコントロールがなければページがスクロールします。コントローラーを使うとランチャーはフルスクリーン
モードになり（セッションごとに 1 回）、メニューが一瞬ページの上に表示されます: ページの一番左のコントロール
から左、または Y でメニューを開いて中に移動し、ページに戻る（右、B、Y、またはページを選ぶ）と再び隠れます。
ロゴの横のメニューボタン（十字キーで届きます）でメニューを開いたままにできます。ゲームの実行中、または
ランチャーがフォーカスのあるウィンドウでない間は、コントローラーを無視します: Gamepad API はバックグラウンドの
ウィンドウにも押下を伝えるためです（[#18](https://github.com/PabloVSouza/typex2-recomp/issues/18)）。
`useControllerNav.ts`、`spatialNav.ts`。Android ではランチャーはディスプレイの最も速いリフレッシュレートを
要求します（テスト用タブレットで 90 Hz）。ゲームは 60 のままです。

**アップデート。** ランチャーは起動時と 6 時間ごとに GitHub に最新のリリースを問い合わせます（設定 → 一般 →
アップデートでオフにできます。今すぐ確認はどちらでも使えます）。新しいものがあると、そのノート（HTML や画像を
含まない Markdown）とリリースページへのボタンを持つバナーを表示します。ランチャーは何もダウンロードも
インストールもしません。リリース候補のビルド（`release.yml` が `X2_RELEASE_TAG` としてタグを埋め込みます）は、
より新しい候補も知らせます。`updates.rs`。

**Discord。** デスクトップでゲームが動いている間、Discord のデスクトップアプリが起動していれば、プレイヤーの Discord プロフィールに「Type X2 Recomp をプレイ中」とゲームのタイトル、プレイ時間が表示されます（ローカル IPC による Rich Presence、`runtime/src/discord.c`。ほかにはどこにも送りません）。設定 → 一般 → Discordにゲームを表示 でオフにできます（各ゲームの設定に `X2_DISCORD=0`）。

## ゲームのビルドの流れ {#how-a-game-is-built}

1. **生成:** `x2recomp` が実行ファイルを C に変換し、ランチャーのデータフォルダ（`work/games/<id>/gen`）に
   置きます。この手順は実行ファイルかキットが変わったときだけやり直されます。キットの同一性は、
   リコンパイラーのバイナリと `recomp.h` で決まります。
2. **このコンピューター向け:** 生成された C を、CMake が生成コードに使うフラグでコンパイルし、1 つの
   ライブラリ（`game.dylib` / `.so`）にリンクします。ランタイムを実行ファイルとしてビルドした
   `x2-player` が `--game-lib` でそれを読み込みます:
   - ライブラリはシンボルを 1 つ、`x2_game_tables` だけをエクスポートします: 複数ゲームのビルドと同じく、
     生成された表を新しい名前で持ちます。
   - macOS では `x2-player` に対するバンドルとしてリンクされるので、ランタイムのシンボル（スレッド
     ローカルも含む）はリンク時にプレイヤーに結びつきます。
   - KOF '98 UM は M3 Pro で約 7 秒でコンパイルでき、そのフレームは CMake の実行ファイルとピクセル単位で
     同一です。
3. **エクスポート:** 生成コードに対するプロジェクト自身の CMake ビルド（`-DX2_GAMES_DIR`、`-DX2_GAMES`）。
   Android では NDK のツールチェーンを使います。

### ランチャーなしでプレイする {#playing-without-the-launcher}

ゲームをビルドしたら、フロントエンドや筐体からランチャーのウィンドウなしで起動できます:

```
x2-player "<game folder>"
```

**設定 → 一般 → PATH に追加** は、新しく開いたどのターミナルでも `x2-player` をコマンドとして使えるように
します（`player_path.rs`）。同じボタンで取り除けます:

- **macOS と Linux:** スクリプト `~/.local/bin/x2-player` がアプリのプレイヤーを実行します。そのフォルダが
  デフォルトで PATH にない macOS では、`~/.zprofile` の印の付いた行がそれを追加します。
- **AppImage:** スクリプトは AppImage ファイルを `--x2-player` 付きで実行します。AppImage は起動のたびに
  新しいパスにマウントされるので、ランチャーはそこから自分のプレイヤーに処理を渡します。
- **Windows:** キットの `bin` フォルダがユーザーの Path に入ります。

取り除くときは、ランチャーの印があるものだけを消します。起動のたびに、アプリが移動した場合に備えて
スクリプトの参照先を更新します。ボタンを使わなくても、プレイヤーはアプリの `kit/bin` フォルダにあります
（macOS: `/Applications/Type X Recomp.app/Contents/Resources/kit/bin/x2-player`）。

フォルダだけを渡して起動すると、プレイヤーはランチャーのデータフォルダを探します:

- **ライブラリ:** ランチャーと同じ方法でフォルダの `game.exe` からゲームを識別し、そのゲーム用にビルドした
  ライブラリ（`work/games/<id>/lib/`）を読み込みます。
- **設定:** `work/games/<id>/x2.env` からゲームの設定を適用します。ランチャーは設定が変わるたびにこの
  ファイルを書き（`recomp::write_player_env`）、0.9.1 より前に保存した設定は起動時に書きます。
- **順序:** 環境にすでに設定されている変数がそのファイルより優先されます。ゲームフォルダ自身の `x2.env` は
  その後に適用されます。

プレイヤーはランチャーと同じ方法でデータフォルダを見つけます（下記）。`--data <folder>` で別のフォルダを
指定できます。ランチャー自身は今も `--game-lib` でプレイヤーを起動し、設定を直接渡します。

### データフォルダ {#the-data-folder}

ランチャーは設定（`config.json`）、ゲームのビルド（`work/`）、エクスポート、ダウンロードしたツール、
カバーアートを 1 つのフォルダに置きます。ランチャーと `x2-player` は次の順に探します（`datadir.rs`、
`runtime/src/main.c` の `data_dir()`）:

1. **`X2_DATA`**（設定されていれば）。
2. **ポータブル:** アプリの隣に `portable.txt` というファイルがあると、すべてをその隣の `data/` に置きます。
   Windows ではランチャーのフォルダ（`Type X Recomp.exe` の隣、書き込める場所にインストールしたもの。各リリースの `x64-portable.zip` はこの形で、インストーラーがなく、レジストリにも「プログラムの追加と削除」にも何も残しません）、
   Linux では AppImage ファイルのフォルダです。アプリの `kit\bin` にあるプレイヤーは 2 つ上のフォルダを
   調べます。
3. **ランチャーで選んだフォルダ:** 設定 → 一般 → データフォルダ → **変更…** は、ランチャー自身の項目を
   そこへ移し（別のドライブなら: コピーしてから削除）、`work/build` を削除し（CMake のビルドフォルダは
   自分のパスを記録しています。エクスポートで再生成されます）、フォルダのパスをデフォルトのフォルダの
   `data-folder.txt` に書いてランチャーを再起動します。移動先は空であるか、すでにランチャーのデータ
   （`config.json`）を持っている必要があります: 後者なら何も移さずにそちらに切り替えます。OS を
   再インストールしたときはこの方法ですべてを取り戻せます。**デフォルトを使う** ですべてを元に戻します。
   選んだフォルダが見つからない（ドライブが接続されていない）ときは、戻るまでデフォルトのフォルダを使います。
4. **デフォルト:** macOS では `~/Library/Application Support/io.github.typex2-recomp.launcher`、Windows では
   `%APPDATA%\io.github.typex2-recomp.launcher`、Linux では `~/.local/share/io.github.typex2-recomp.launcher`
   （設定されていれば `$XDG_DATA_HOME`）。

ポータブルモードや `X2_DATA` のときは、このアプリについてのページにフォルダを決めたものが表示され、変更
ボタンは出ません。Android はデータをアプリの中に置きます。

### 復号鍵 {#decryption-keys}

NESiCAxLive のゲームの中にはデータファイルを暗号化しているもの（TXAC）があります。筐体では Taito の暗号
サービスが、筐体の持つ RSA 鍵でそれを解くので、ゲームフォルダのダンプには通常その鍵がありません。ランタイムは
`<game>/TypeXmulti/txac/*.key` の鍵でサービスの仕事をします。鍵が必要なゲーム（Persona 4 Arena）をビルドまたは
エクスポートするときにフォルダに鍵がなければ、ランチャーは固定したコミットの OpenParrot の公開ソースを
ダウンロードし、そこからゲームの鍵を取り出し、`keys.rs` に保存された SHA-256 と照合して、そのフォルダに
書きます。プロジェクト自体には鍵は含まれていません。Android デバイスには、`TypeXmulti` を含むゲームフォルダ
全体をコピーしてください。

## コンピューターでの RetroArch {#retroarch-on-a-computer}

core はビルドするまでゲームを含みません: どんな `game.exe` でも読むエミュレーターではなく、エクスポート時に
選んだゲームのリコンパイル済みコードです。

1. ランチャーでゲームフォルダを追加します（選べるのは対応しているゲームだけです。ほかは *未対応* として
   一覧に出ます）。
2. エクスポート → **このコンピューター用の RetroArch の core** で、ゲームを選びます。
3. `typex2_libretro.dll`（Windows）、`.so`（Linux）または `.dylib`（macOS）を RetroArch の `cores` フォルダに、
   `typex2_libretro.info` を `info` フォルダにコピーします。
4. RetroArch で Load Core → *Taito - Type X2 (Type X2 recomp)*、次に Load Content → ゲームの `game.exe`
   （KOF '98 UM では `launcher.exe`）。core はそこからゲームを識別し、そのゲームのコードを実行します。

Linux と Windows では、RetroArch の映像ドライバーが `vulkan` のとき core は Vulkan で描画し（ドライバーの
切り替えがオンなら RetroArch が自分で切り替えます）、それ以外では OpenGL で描画します。core オプションの
Renderer で OpenGL を選べます。macOS では OpenGL（`glcore`）を使います。

あとでゲームを追加するには、そのゲームを含めて core を再びエクスポートします。コンピューターでの core は
まだテストされていません（開発とテストは Android の core で行っています）。

## ビルドツールはランチャーの中に {#build-tools-kept-inside-the-launcher}

ランチャーは固定したバージョンを自分の `tools/` フォルダにダウンロードし、公開されているチェックサムで
検証し、ワンクリックで削除します。ビルドはそれらのツールと OS の基本フォルダだけを `PATH` に置いて実行します。

| ツール | バージョン | 用途 | チェックサムの出所 |
|---|---|---|---|
| LLVM clang + ld64.lld（macOS arm64） | 23.1.4、縮小版 | このコンピューターでのプレイ | SHA-256、固定 |
| CMake | 4.5.0 | エクスポート | GitHub のリリースの SHA-256 |
| Ninja | 1.13.2 | エクスポート | GitHub のリリースの SHA-256 |
| Android NDK | r30 | Android へのエクスポート | Google の SDK リポジトリのマニフェストの SHA-1 |
| Android platform tools（adb） | 37.0.3 | エクスポートをデバイスに送る | Google の SDK リポジトリのマニフェストの SHA-1 |

Google は同じ名前のままファイルを作り直すことがあります（2026-11-16 の platform-tools 37.0.3）。Google の
ダウンロードが固定値と一致しないとき、ランチャーはマニフェスト（dl.google.com の `repository2-3.xml`）を読み、
そこに載っている SHA-1 と一致すればファイルを受け入れます。`launcher/src-tauri` で `cargo test -- --ignored`
を実行すると、固定値を現在のマニフェストと照合します。

ダウンロードした clang には OS の SDK がありません:
- 生成コードは clang 自身のヘッダーと、`math.h` と `string.h` の小さな代用品（`runtime/include/sdkless/`）で
  コンパイルします。
- C ライブラリの関数は、プレイヤーがゲームを読み込むときに解決されます。

ダウンロードしなければ、すでにインストールされているツールを使います（Xcode Command Line Tools、CMake、
Ninja、Android SDK の下にある NDK）。Windows では、`PATH` 上の clang は `x2-player` と同じく MinGW 向けに
ビルドする場合だけ使います。LLVM 自身の Windows 版 clang は MSVC 向けにビルドするので、ランチャーは代わりに
ダウンロードを求めます。

## リリースの中身 {#what-a-release-contains}

アプリ、`x2recomp`、`x2-player`、この 2 つがリンクするライブラリ、エクスポートのビルド元になるランタイムの
ソース。`launcher/scripts/stage-kit.sh` がこれらを `src-tauri/kit` に集めます。

リリースにはゲームのコードもデータも含まれません。ゲームから生成されたものはすべて、ユーザーが作る
エクスポートを除き、ランチャーのデータフォルダに残ります。

## 状況 {#status}

- **macOS（Apple Silicon）:** 検証済み。
  - ダウンロードした clang でのビルド: KOF '98 UM。
  - ダウンロードした CMake、Ninja、NDK での Android 用 RetroArch の core のエクスポート。
- **Linux:** CI でビルド。未テスト。
- **Windows:** CI でビルドし、`x2-player.exe` でゲームをプレイできます。これまでにプレイヤーからの報告が 1 件
  （BlazBlue: Calamity Trigger、[#6](https://github.com/PabloVSouza/typex2-recomp/issues/6)）。このコンピューター用の
  RetroArch の core（`typex2_libretro.dll`）はビルドできます（0.8.1 までは Windows でエクスポートが失敗して
  いました）。OpenGL でも（0.9.1 の次のリリースからの）Vulkan でも、私たちはまだ RetroArch で実行していません。
- **Android:** アプリは CI で Tauri によりビルドされます（`launcher/src-tauri/gen/android`）。デバイスでは
  エクスポートとビルドツールを隠し、ゲームのページにはビルドの代わりにパックを表示します。

## 開発 {#developing}

```sh
cd launcher && npm install
npm run tauri dev       # チェックアウトの build/recompiler/x2recomp と build/x2-player を使います
npm run dev             # モックデータでブラウザにページを表示（#tools、#export、#game:kof13）
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> tools llvm
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> library "<game dir>"
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> scan "<folder>"
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> export android-retroarch "<game dir>"...
```

コミットの前に: `npm run check`（型、ESLint、ロケール）と `npm run build`。`src-tauri` で `cargo clippy`。
CI はフロントエンドのチェックを実行します。

### フロントエンドの規約 {#front-end-conventions}

ESLint（`eslint.config.js`）が強制できるものは強制します:

- **1 ファイルに 1 コンポーネント**（`react/no-multi-comp`）。shadcn が生成する `src/components/ui` は除外。
- **インポートは `@/` エイリアス**（`src/`）を通します。相対パスは使いません。
- **すべてのフォルダに `index.ts`** があり、中身をエクスポートします。フォルダの外のコードはフォルダを
  インポートし（`@/components/common`、`@/hooks`、`@/lib`）、フォルダ内のファイルは兄弟をフルパスで
  インポートします（`@/pages/game/ActionRow`）。
- **フォルダは 1 つの機能とその部品を持ちます:** `pages/<page>/` にはページとその行やセクション、
  `components/sidebar` にはサイドバーとその項目、`components/games` にはビルド / プレイボタンと状態バッジ。
- **状態:** バックエンドのデータは TanStack Query で（`src/hooks`: `useAppState`、コマンド用の `useAction`、
  バックエンドのイベント用の `useEvents`）。クライアントの状態は Zustand のストアに（`src/stores`: 表示中の
  ページ、ジョブの進捗、ログ）。コンポーネントの状態は `useState` に。
- **すべてのテキストは i18n から**（`src/i18n/locales/*.json`、react-i18next）。`en.json` が基準で、その
  キーは型付けされている（`i18next.d.ts`）ので、キーがなければ型エラーになります。翻訳がなければ英語に
  なります。`scripts/check-locales.mjs` がすべてのロケールをそれと照合します（キー、`{{values}}`、タグ）。
  バックエンドが送る名前（配置、エクスポートのターゲット、ツール）は `src/lib/data/names.ts` で ID ごとに
  翻訳します。バックエンドのエラーメッセージは英語です。
- **UI コンポーネントは shadcn から**（`npx shadcn@latest add <name>` のあと、`src/components/ui/index.ts`
  からエクスポートします）。

言語: 英語、スペイン語、フランス語、ポルトガル語（ブラジルとポルトガル）、ドイツ語、日本語、韓国語、
簡体字中国語。About で選ばない限り、システムの言語を使います。新しい言語は `locales/` のファイル 1 つと、
`LAUNCHER_LANGUAGES`（`src/i18n/i18n.ts`）の 1 行です。
