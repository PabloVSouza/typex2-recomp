<!-- translated from docs/Building.md at 4f5b983 -->

# ソースからのビルド

> **2026-12-18 時点の翻訳です。** このページは最新ではない可能性があります。最も正確で最新の情報は[英語版のページ](../Building.md)を参照してください。 <!-- i18n-notice -->

ほとんどのプレイヤーには不要です: [ランチャー](Launcher.md) がリリースからすべてをビルドします。このページは
開発向けで、チェックアウトからリコンパイラ、ランタイム、ゲームをビルドする方法を説明します。

## デスクトップ（macOS、Linux、Windows） {#desktop-macos-linux-windows}

リコンパイラーとそのツールは Rust です。どのシステムでも、まず [rustup](https://rustup.rs)（stable）で
Rust を入れてください。CMake がそれらのために cargo を実行するので、`cmake --build` で以前どおり
すべてビルドされます。チェックアウトの最上位で `cargo build --release` を実行すると、Rust のプログラムだけを
（`target/` に）ビルドします。

macOS:

```sh
brew install sdl3 ffmpeg ninja pkg-config     # unicorn too, for tools/lifttest
cmake -S . -B build -G Ninja
cmake --build build --target x2recomp
build/recompiler/x2recomp "<game dir>/game.exe" games/kof12/gen
cmake -S . -B build && cmake --build build
```

Linux（Ubuntu 24.04。他のディストリビューションでも同じパッケージが必要です）: パッケージの一覧は
[`.github/workflows/ci.yml`](../../.github/workflows/ci.yml) の `linux` ジョブを参照してください。
システムに SDL3 がない場合は、固定されたリリースからビルドされます。

Windows: MSYS2 の CLANG64 環境に、同じファイルの `windows` ジョブにあるパッケージと、rustup の MSVC
ツールチェーンを入れます（CMake は `%USERPROFILE%\.cargo\bin` から `cargo` を見つけます）。
Windows 版は CI でビルドされますが、まだゲームを動かしたことはありません。

ゲームは `games/<id>/gen` にリコンパイルされます: `kof12`、`kof13`、`kof13cl`（XIII Climax）、
`kof98um`、`kofmira`、`ssf4ae`、`bbcs`、`bbct`（BlazBlue Continuum Shift / Calamity Trigger）。
KOF '98 UM は `launcher.exe` から始まります: x2recomp にはそのファイルを渡してください。ランタイムは
どちらの名前でも見つけます。生成されたコードは決してコミットしません（ゲームのコードだからです）。

ビルドでは、`games/<game>/gen` ごとに `build/x2-<game>` が作られ、さらに RetroArch の core
`build/typex2_libretro.dylib` / `.so`（どちらかを省くには `-DX2_LIBRETRO=OFF` /
`-DX2_STANDALONE=OFF`）と、ランチャーのホストである `build/x2-player`
（`x2-player <game dir> --game-lib <library>`）が作られます。`-DX2_GAMES_DIR=<folder>` を指定すると、
`games/` 以外のフォルダから生成コードを読み込みます。
`-DX2_GEN_LTO=ON` は生成コードを ThinLTO でビルドします（Android ではこれがデフォルトで、ゲームスレッドの
時間を 10-30 % 削減します）。各ゲームの LTO リンクは全コアと数 GB のメモリを使うので、リンクは 1 つずつ実行されます。

Chaos Breaker の音楽は MIDI です: そのビルドには General MIDI SoundFont（GeneralUser GS、32 MB）が
埋め込まれ、CMake が一度だけ `build/soundfont` にダウンロードして SHA-256 で検証します。
`-DX2_SOUNDFONT_FILE=<GeneralUser-GS.sf2>` を指定すると、代わりにローカルのコピーを使います（オフラインビルド向け）。

レンダラー: macOS では Metal、Linux と Windows では Vulkan（フォールバックは OpenGL）です。
`X2_RENDERER=gl` はどこでも OpenGL を選びます。RetroArch の core は、RetroArch のビデオドライバーが
`vulkan` のとき Vulkan で描画し（Android、Linux、Windows。Vulkan の関数は RetroArch から受け取り、
Vulkan ライブラリはリンクしません。`-DX2_CORE_VULKAN=OFF` でこれを除外します）、それ以外では OpenGL で
描画します。macOS では OpenGL のみです。

## 実行 {#running}

```sh
build/x2-kof12 "<KOF XII folder>"     # -f fullscreen, -v / -vv / -vvv logs
build/tools/retro_host build/typex2_libretro.dylib "<game folder>"   # the core, without RetroArch
```

キー、パッド、ボタン配置: [操作](Controls.md)。ログ、キャプチャ、実験用の環境スイッチ:
[デバッグ](Debugging.md#switches)。

デスクトップ版の RetroArch core: core と
[`tools/libretro/typex2_libretro.info`](../../tools/libretro/typex2_libretro.info)
を RetroArch の cores フォルダにコピーします。

## Android {#android}

[Android と RetroArch](Android-and-RetroArch.md#building): NDK と SDK の build-tools を使い、
Gradle は使いません。全ゲーム共通の APK 1 つと、RetroArch の core です。

## ツール（`tools/`） {#tools-tools}

- `arc`: `gamediskimg.arc` を展開します。
- `kofarc`: KOF XIII の `media.kof` を一覧・展開し、TXAC エントリをゲームの `TypeXmulti/txac` キーで復号します。
- `lifttest`: リフターを Unicorn と比較する差分テストです（Unicorn は pkg-config で見つけます）。
  ゲームからテストを生成し、ビルドして実行します:
  `build/recompiler/x2recomp <game.exe> build/lifttest/tests.c`,
  `cmake -S . -B build && cmake --build build --target lifttest`,
  `build/tools/lifttest <game.exe> [trials] [filter]`.
- `fxdump`: ファイル（`game.exe` など）内のコンパイル済み D3DX エフェクトを一覧表示します。
- `shadertest`: ダンプしたシェーダーのフォルダをオフラインで変換します
  （[デバッグ](Debugging.md#switches)、`X2_SHADER_DUMP`）。
- `retro_host`: core をテストするための最小限の libretro フロントエンドです。
  `--next <game folder>`（繰り返し指定可）は、RetroArch と同様にゲームの間で core を閉じて開き直し、
  ゲームの切り替えをテストします。`--reset N,M` はそれらのフレームで Restart を呼びます。
  `--state s600,l900` はステートを保存・ロードします。`--option K=V` / `--option-at N:K=V` は
  メニューと同じように core オプションを変更します。`--touch F1-F2:x,y` はそれらのフレームの間、
  タッチ（画面に対する割合）を押し続けます。
- `android/`（APK のパッケージング、FFmpeg のクロスビルド）、`es-de/`（ES-DE のシステムファイル）、
  `libretro/`（core の info ファイル）、`version.sh`、`lint.sh`。

ランチャー: [ランチャー → 開発](Launcher.md#developing)。キットを含むリリース形式のアプリ:
`launcher/scripts/stage-kit.sh && cd launcher && npx tauri build --config src-tauri/tauri.release.conf.json`。

## コントリビュート {#contributing}

変更を歓迎します: 送り方、プルリクエストを開く前に満たすべきこと、フォークを持ち続けるより本家に送るほうがよい理由は [コントリビュート](Contributing.md) にあります。

エージェントも人間も、プロジェクトのルールについては [`CLAUDE.md`](../../CLAUDE.md)（`AGENTS.md` も同じ）を
読んでください。スタイルは新規・変更行のみに適用する `.clang-format`（`tools/lint.sh format`、
`tools/lint.sh fix`）、バグ検出のチェックは `.clang-tidy`（`build/` を configure した後に
`tools/lint.sh tidy`）、エディタは `.editorconfig` に従います。CI はリリースタグごとに Linux、macOS、
Windows をビルドします（手動でも可: Actions → CI → Run workflow）。

## バージョンとリリース {#versions-and-releases}

`tools/version.sh` は、バージョンを持つすべてのファイルで 1 つのバージョンを保ちます（CI が一致を確認します）。
リリースの手順: `tools/version.sh set X.Y.Z`、[`CHANGELOG.md`](../../CHANGELOG.md) に日付入りのセクション、
コミット、そして `git tag vX.Y.Z` でタグを付けて push します。
[`.github/workflows/release.yml`](../../.github/workflows/release.yml) がタグとバージョンを照合し、
macOS、Linux、Windows 向けにランチャーをビルドして、changelog のセクションをノートとしてリリースを公開します。
`vX.Y.Z-rc.N` タグはプレリリースになります。その後 `tools/discord_release.sh` が Discord サーバーの
#releases チャンネルに投稿します（`DISCORD_RELEASES_WEBHOOK` シークレット）: 同じセクションから概要、
What's new（`**Label:**` の段落またはリストごとに 1 項目）、Known issues を載せます。
`DRY_RUN=1 tools/discord_release.sh vX.Y.Z` は投稿内容を表示し、
`gh workflow run discord-release.yml -f tag=vX.Y.Z` は投稿をやり直します。
