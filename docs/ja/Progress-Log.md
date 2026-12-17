<!-- translated from docs/Progress-Log.md at 94cebc6 -->

# 進捗ログ

マイルストーンを新しい順に並べています。詳細は `git log` にあります。

## 2026-12-17: コントローラーはデフォルトでコンソール版の配置に {#2026-12-17-console-controller-layouts-by-default}

- 各ゲームのデフォルトのパッド配置（`padmap.c`、ランチャーの `controls.ts`）は、コンソールのマニュアルや攻略情報に基づき、PS3 / Xbox 360 版の配置になりました: KOF はすべて KOF XII / XIII と同じ（A C を Square Triangle、B D を Cross Circle、L1 A+C、L2 B+D、R1 A+B、R2 C+D）。BlazBlue CT / CS、Chaos Breaker、Samurai Shodown EoD は BlazBlue CS の PS3 版のフェイスボタン（A B C D を Square Triangle Circle Cross）。Persona 4 Arena は自身の配置（A B C D を Square Cross Triangle Circle）。SSF4 AE のデフォルトはもともと PS3 版のものでした。
- どのコンソール版でも見つからなかったもの: Samurai Shodown Sen と Dark Awake（Chaos Breaker の PS3 移植版）の完全なボタン配置、KOF '98 UM と 2002 UM のショルダーボタン。これらのゲームは同じシリーズの配置に従います。

## 2026-12-14: Chaos Breaker の MIDI 音楽（DirectMusic） {#2026-12-14-chaos-breakers-midi-music-directmusic}

- Chaos Breaker は 38 曲の BGM（`sound/midi/NN.mid`）を DirectMusic 8 で再生します。`CoCreateInstance(CLSID_DirectMusic)` が失敗していたため、ゲームは効果音以外は無音でした（[#12](https://github.com/PabloVSouza/typex2-recomp/issues/12) で報告）。
- ゲームのコードから読み取った使い方: `IDirectMusic8`（`SetDirectSound`、`GetDefaultPort`、`Activate`、`EnumPort`）、パフォーマンス（`InitAudio`、`PlaySegmentEx`、`StopEx`、`CloseDown`、音量とフェード用の `GUID_PerfMasterVolume`）、ローダー（メモリからの `GetObject`）、セグメント（`SetRepeats`、セグメント全体のループ）。曲が変わるたびに、これらすべてを破棄して作り直します。
- `hle/dmusic.c` は、TinySoundFont（MIT、`tsf.h` / `tml.h`）上のシーケンサーでこれらのオブジェクトを実装し、`x2_dsound_mix` でミックスするので、音楽はオーディオのクロックに従います。SoundFont は GeneralUser GS 2.0.3 で、`.incbin`（`x2/embed.h`）でゲームのライブラリに埋め込み、`X2GameTables` の新しいフィールドから参照します。CMake とランチャーはそれをプロジェクトのリリースアセットからダウンロードし、SHA-256 を検証します。
- 新しい `X2_AUDIO_DUMP` の WAV ダンプで計測したレベル: 0 dB ではアトラクトの音楽のピークが +5 dBFS で、対戦の効果音より約 10 dB 大きくなっていました。シンセサイザーは現在 -12 dB で出力します（ゲームのデフォルトのマスター音量 -3.7 dB で、音楽は約 -21 dB RMS、ピークは -6 から -10 dBFS）。
## 2026-12-11: データフォルダの移動、デスクトップ版 RetroArch core の Vulkan {#2026-12-11-the-data-folder-can-move-vulkan-in-the-desktop-retroarch-core}

- **About → Data folder → Change…**（[#15](https://github.com/PabloVSouza/typex2-recomp/issues/15): 設定とビルドをゲームと同じドライブに置き、OS を再インストールしても残す）:
  - `datadir.rs` がフォルダを決定します: `X2_DATA`、次にアプリの隣の `portable.txt`（Windows: ランチャーのフォルダ、Linux: AppImage のフォルダ）があればそこの `data/`、次にデフォルトのフォルダにある `data-folder.txt` のパス、最後にデフォルト。`x2-player` の `data_dir()` も同じ順序に従います。
  - 変更時はランチャーの項目だけを移動し（Linux では Web ビューのストレージがデフォルトのフォルダを共有するため）、ドライブをまたぐ場合は LLVM のシンボリックリンクを保ったままコピーし、`work/build` を削除して（CMake のキャッシュがパスを保持しているため）、アプリを再起動します。移動先にすでに `config.json` がある場合は、何も移動せずにそれを採用します。
  - ユニットテスト: 移動、拒否（無関係なファイル、現在のフォルダ内のフォルダ）、採用、元に戻す移動。プレイヤーは一時的な HOME の下で `data-folder.txt` を通じてライブラリとその設定を見つけ、フォルダがない場合はデフォルトにフォールバックしました。
- **デスクトップ版 RetroArch core の Vulkan**（Linux、Windows。Raspberry Pi 向け core への一歩）:
  - core の Vulkan パス（RetroArch のネゴシエーションインターフェース、そのデバイス上の `gfx_vk.c`）は、ビルドの設定で Android 専用になっていました。現在は Linux と Windows 向けにもビルドされます（`X2_CORE_VULKAN`、オン）。
  - `gfx/vk_api.h`: `X2_VK_LOAD` では core を `VK_NO_PROTOTYPES` でコンパイルし、呼び出す 89 個のエントリポイントすべてを RetroArch の `vkGetInstanceProcAddr` から取得します（デバイス作成時と、新しいライブラリインスタンスでは `context_reset` でもう一度）。Vulkan ライブラリはリンクしないので、Vulkan ドライバーがない環境でも core を読み込めます。ヘッダー: システムのもの、なければ取得した Vulkan-Headers。
  - Linux の core は、古いディストリビューションでも読み込めるよう libstdc++ を静的リンクします（glslang は C++ のため）。
  - ここで Windows 向けにクロスビルドしました: DLL は Vulkan や C++ ランタイムの DLL をインポートせず、`retro_*` だけをエクスポートします。macOS と Android の core は変更なくビルドできます。Linux や Windows の RetroArch ではまだ動かしていません。

## 2026-12-11: ランチャーなしでのゲーム起動、ゲームのコードから答えた 2 つの報告 {#2026-12-11-games-start-without-the-launcher-two-reports-answered-from-the-games-code}

- **`x2-player "<game folder>"`**（[#15](https://github.com/PabloVSouza/typex2-recomp/issues/15)、アーケード筐体）:
  - `--game-lib` がない場合、プレイヤーはフォルダの `game.exe`（ベース、サイズ、エントリ）を読み、ランチャーの `work/games/*/lib/` にあるライブラリを一致するものが見つかるまで開き、そこにあるそのゲームの `x2.env` を適用します。このファイルの行は、すでに設定されている変数を上書きしません。
  - ランチャーは設定を変更するたびに、また古い設定の場合は起動時にこのファイルを書き出します。中身は Android の `x2.env` に `X2_FULLSCREEN` を加えたものです。
  - 一時的なデータフォルダにビルドしたライブラリで、KOF '98 UM でテストしました。
- **About → Add to PATH**（`player_path.rs`）:
  - macOS / Linux: `~/.local/bin` に目印付きのスクリプトを置き、macOS では `~/.zprofile` に目印付きの行も追加します。
  - AppImage: スクリプトは AppImage を `--x2-player` 付きで実行し、ランチャーは自身のプレイヤーを exec します。
  - Windows: PowerShell を通じて、キットの `bin` をユーザーの Path に追加します。
  - 一時的な HOME を使うユニットテストで、スクリプト、プロファイルの行、無関係なファイルに手を触れないことを確認しています。
- **KOF XII の DIFFICULTY が効くように**（[#17](https://github.com/PabloVSouza/typex2-recomp/issues/17)）:
  - この設定は 0x6e7458 にある設定のシングルトンにあります（+8: 0 EASY、1 NORMAL、2 HARD）。このアドレスは、保存済みの設定がある起動とない起動のメモリダンプの差分から見つけました。
  - アーケードのコードは CPU のレベルを `0.1 × (stage − 1) + 0.5 × difficulty` に設定し、0..1 に制限します。EASY でトレースした対戦では 0.0 を読んでいました。
  - 設定は SAVE & EXIT の後も残ります。"versus" モードでは、ゲームは代わりに +0x24 を読みます。
- **Samurai Shodown EoD の血しぶき**（[#16](https://github.com/PabloVSouza/typex2-recomp/issues/16)）: GAME SETTING は、`sv/CONFIG.BIN` が読み込まれたとき（0x18aa9b0 のフラグ。0x41e0b8 のローダーが設定）にだけ BLOOD のあるメニューを選びます。新規インストールでは最初の SAVE & EXIT の後に表示されます。BLOOD ON にすると、対戦で血しぶきが描画されます。

## 2026-12-08: KOF MI RA のヒット音 {#2026-12-08-kof-mi-ras-hit-sounds}

- **ワンショットのバッファは終端で巻き戻ります。** 「打撃の効果音の一部が鳴らない」と報告されていました
  （[#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)）。ゲームは各サウンドをプールに複製し、
  そのコピーを `Play` だけで再び再生します（対戦中の `SetCurrentPosition` の呼び出しは 6 回）。`advance`（`dsound.c`）は、
  最後まで再生したループしないバッファのカーソルを終端に置いたままにしていたので、スクリプトで動かした対戦では
  133 回の再生のうち 70 回が終端から始まり、すぐに止まっていました。DirectSound（と Wine）はカーソルを 0 に戻します:
  ここでも同じようにしました。ヒット音が戻ったことで、対戦の音声は平均で 3.8 dB 大きくなりました。

## 2026-12-07: 1 台のキーボードで 2 人プレイ {#2026-12-07-two-players-on-one-keyboard}

- **キーをパッドとして扱う。** スタンドアロンプレイヤーのキーボードは固定でした（プレイヤー 1 は矢印キーと
  Z X C V、プレイヤー 2 はスタートとコインだけ）。現在は各プレイヤーのキーがゲームパッドを表します: 方向、
  スタート、コイン、パッドの 10 個のボタンで、ボタンはゲームのパッド配置が指定するものを押すので、どのゲームでも
  ボタンが揃い、カスタムの `X2_PAD` もキーに適用されます。キーはブラウザーと同じく位置で名前を付けている
  （KeyboardEvent.code）ので、ランチャーの Keyboard セクションは押されたとおりにキーを取得し、デフォルトとの差分を
  `X2_KEYS` に保存します（`keymap_init`、`platform_sdl.c`）。

## 2026-12-07: 全ゲームで解像度、アスペクト比、ディスプレイモード {#2026-12-07-resolution-aspect-ratio-and-display-mode-for-every-game}

- **SD モード。** CRT で 4:3 にしたいという要望がありました（[#15](https://github.com/PabloVSouza/typex2-recomp/issues/15)）:
  KOF XII は I/O ボードの情報の 1 バイト（`0x6da3c4`）から 1280×720 か 640×480 を選びます。Samurai Shodown EoD を
  切り替えるのと同じ、機能一覧の順序です。`X2_HD=0` は現在すべてのゲームに適用されます。14 本すべてで実行すると、
  SSF4 AE、両方の BlazBlue、KOF XII、Persona 4 Arena でも 640×480 になります。SSF4 AE と BlazBlue CT は 4:3 の画面を
  組みます（BlazBlue はアートの左右を切り取ります）。KOF XII は 16:9 の画面を帯の間に描画し、BlazBlue CS と
  Persona 4 Arena は 5:3 の画面を描画します（1280×768 のときと同じ）。`x2_picture_height`（`boot.c`）が各フロントエンドに
  その帯を伝え、KOF XIII Climax のクロップを一般化しています。
- **アスペクトとディスプレイモード。** 3 つのレンダラーが共有する `gfx_present_fit` に `X2_ASPECT`（stretch、4:3、16:9）を
  追加し、`X2_DISPLAY_MODE` はフルスクリーンでディスプレイを切り替えます。ランチャーは各ゲームの解像度を表示し
  （`games.rs`）、RetroArch の core には Resolution オプションがあります。

## 2026-12-06: ランチャーはエンコーディングに関係なくゲームの出力を読みます {#2026-12-06-the-launcher-reads-game-output-whatever-its-encoding}

- **ランチャーから起動したゲームが固まっていました**。UTF-8 でない行を出力した時点でです: ランチャーは Rust の
  `lines()` で出力を読んでいましたが、これは不正な UTF-8 で失敗し、`map_while(Ok)` が読み取りを終了させていました。
  その後はパイプを読む者がいなくなるので、ゲームは次の書き込みでブロックしていました。KOF '98 UM はメンバー選択で
  Shift-JIS を出力し、テストメニューの SAVE&EXIT で固まっていました（[#14](https://github.com/PabloVSouza/typex2-recomp/issues/14)）。
  シェルから起動した場合は固まりませんでした。`output_lines`（`lib.rs`）は、代わりに不正なバイトを置き換えます。
  ゲームにもビルドツールにも適用されます。

## 2026-12-06: Gouketsuji のストリーミング音声 {#2026-12-06-gouketsujis-streamed-sound}

- **サイズがフレームの整数倍でない DirectSound バッファ**は、バイトのリングとして再生されます: Gouketsuji は
  22050 バイトのチャンクを 56447 バイトの 16 ビットステレオのバッファに、サイズで剰余を取ったオフセットで
  ストリーミングするので、折り返すたびにフレームの開始位置がずれます（この場合 3 バイト）。ミキサーはその位相を追跡し、
  バッファの終端をまたいでフレームを読みます。フレーム境界に揃えた読み込みでは、最初の折り返しの後に音楽がノイズに
  なっていました（[#13](https://github.com/PabloVSouza/typex2-recomp/issues/13)）。フレームの整数倍のバッファ
  （他のすべてのゲーム）は、以前とまったく同じように読まれます。

## 2026-12-05: ボリュームテクスチャ {#2026-12-05-volume-textures}

- 3 つのレンダラーすべてで**ボリューム（3D）テクスチャ**に対応しました（GL `GL_TEXTURE_3D`、Metal `MTLTextureType3D`、
  Vulkan の 3D イメージ）。D3D9 / D3D8 の `CreateVolumeTexture`（LockBox、UnlockBox、GetLevelDesc）と D3DX の
  `D3DXCreateVolumeTextureFromFileInMemoryEx` も実装しました。アップロードでは、キューブの面と同じように、レベル l の
  スライス z を `z << 4 | l` で指定します。フロントエンドがボリュームを BGRA8 に変換する（または RGBA16F /
  RGBA32F のまま保つ）ので、レンダラーは圧縮や 16 ビットの 3D フォーマットを扱いません。Persona 4 Arena は一部の
  ステージで 1 つ（128×128×8 DXT1）を読み込み、これがない状態ではそこでクラッシュしていました
  （[#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)）。

## 2026-12-02: 全ゲームを macOS と Android で手動テスト {#2026-12-02-every-game-tested-by-hand-on-macos-and-android}

- メンテナーは、対応しているすべてのゲームを macOS と Android アプリでプレイしました（Samurai Shodown: Edge of Destiny
  は作業中のため除く）。ドキュメントから「スクリプトで確認」「まだ手動でプレイしていない」という注記を削除しました。
  RetroArch での状況は変わりません。

## 2026-12-01: Persona 4 The Ultimate in Mayonaka Arena、XACT 3 {#2026-12-01-persona-4-the-ultimate-in-mayonaka-arena-xact-3}

- **XACT 3**（`hle/xact.c`）: COM 経由で作成される Persona 4 Arena のサウンドエンジンです。グローバル設定
  （カテゴリ、変数）、サウンドバンク（シンプルおよび複合のキュー、サウンド、トラック、play-wave イベント、
  ウェーブとサウンドのバリエーション）、メモリ上のウェーブバンク（MS ADPCM と PCM）を読み、キューのボイスを
  DirectSound の出力にミックスします。レイアウトは FAudio の FACT に従っています。未対応: RPC カーブ、DSP、
  トランジション、音量 / ピッチのイベント、通知、ストリーミングバンク。
- **Persona 4 Arena** はサウンドの初期化と NESiCAxLive の起動を通過し、アトラクトモードをオフラインで再生します
  （"NESiCA can't be used"）: その libnesys は各応答の最初でステータスを読み（1 = ok: hello、グローバル IP、
  ネットワーク設定）、`card_id` キーをカードとして扱い（これが MSXML 4 につながります）、hello の後はカードの状態
  （リクエスト 0x2）を待つので、応答 0x106（カードなし）で答えます。コインとスタートが効き、さらに 2 つのリクエストに
  答えるとキャラクター選択が表示されます（ロスター、プロフィール、タイマー）: ゲーム開始（0x4、応答 0x110）と
  インカムログ（0x1d、リクエストの最初の 8 バイトを返す応答 0x124）。そのシーンは NESiCA のタスクキューが空になるのを
  待ちます。`CreateFontA` は本物のフォントを作るようになりました（以前は代用のハンドルで、`GetGlyphOutline` が
  フォントなしになり、ゲームは `bad_alloc` になっていました）。
- **対戦:** キャラクターのスクリプトは TXAC で暗号化されていて、このダンプには `TypeXmulti/txac` キーがありません
  （KOF XIII Climax のキーでは開けません）。TeknoParrot / OpenParrot と windowsarcadeloader は、ゲームごとの
  サービスキーをソースに含んでいます。プロジェクトはキーを一切保存しません（メンテナーの決定）: ランチャーは固定した
  コミットの OpenParrot のソースをダウンロードし、キーの SHA-256 を確認して、ゲームフォルダに書き込みます（`keys.rs`）。
  キーがあれば、対戦は HUD、実況、サウンド（最大 8 つの XACT ボイス）付きで動きます。
  パネルは BlazBlue と同じ（A B C D を SHOT1-4 に）です。キャラクター選択は Metal と GL で同じように描画されます。

## 2026-11-30: Chaos Breaker {#2026-11-30-chaos-breaker}

- **Chaos Breaker**（Type X、2004、`chaosbreaker`）は、タイトー自社エンジンの最初のゲームで、macOS で動きます:
  アトラクトモード、コイン / スタート、How to Play、キャラクターとオーダーの選択、入力が効く対戦、テストメニュー。
  Metal と GL は同じフレームを描画します。必要だったのは Win32 の呼び出し 2 つ（`SystemParametersInfoA` の
  作業領域、`SearchPathA`）です。Direct3D 8 は KOF MI Regulation A と同じく D3D9 の上で動き、I/O ボードは COM2 上の JVS です。
- パネルは BlazBlue と同じ（A B C D を SHOT1-4 に）なので、`padmap.c`、core のスティックプリセット、ランチャーの
  配置で BlazBlue のグループに加わりました。今日先に追加した KOF '98 UM FE が、core の KOF スティックプリセットから
  漏れていました。

## 2026-11-30: The King of Fighters '98 Ultimate Match Final Edition、D3DX の BMP ファイル {#2026-11-30-the-king-of-fighters-98-ultimate-match-final-edition-bmp-files-in-d3dx}

- **KOF '98 UM Final Edition**（NESiCAxLive、`kof98umfe`）が動きます: macOS（Metal と GL）でアトラクトモード、
  テストメニュー、NESiCA の案内、モード / メンバー / オーダーの選択と対戦、Android アプリではスクリプトで動かした
  対戦が 60 fps（Vulkan、1 フレームあたり約 3 ms のゲーム処理）。KOF 2002 UM と同じ作りで、新しい I/O は不要でした:
  操作用の FAST I/O ボード（`iDmacDrv32.dll`）、COM2 上の NESiCA カードリーダー、nesys パイプのクライアント。
  日本語のテキストには、他の NESiCAxLive のゲームと同じくコードページ 932 が必要でした。
- **D3DX の BMP ファイル**（`image.c`: 非圧縮の 8、24、32 ビット）。アトラクトモードが約 2 分半後に、アドレス
  0x410 を経由する呼び出しでクラッシュしていました: ゲームはロゴ画面を 24 ビット BMP から
  `D3DXCreateTextureFromFileExA` で読み込み、各結果を確認せずにリストに追加します。その値は初期化されていない
  変数から来ます。読み込みが失敗すると、そこに古いポインタ（ゲームが後で再び解放したパレットテクスチャ）が入って
  いました。KOF 2002 UM も同じファイルを読み込み、アトラクトモードで同じクラッシュをしていました（修正済み）。
  BMP の名前を持つもう 1 つのゲーム KOF MI Regulation A は、自分でそれらを読み込みます（フレームは変化なし）。
- 途中で分かったこと: `X2_SHOT` は `X2_SHOT_EXIT=1` を設定しない限り最後のフレームの後もゲームを動かし続け、
  SIGTERM で止めた実行は `ExitProcess(0)` をログに出します。どちらもゲームが終了したわけではありません。

## 2026-11-26: 空のテクスチャスロットは透明な黒を返す（BlazBlue CT の Bang のステージ） {#2026-11-26-empty-texture-slots-read-transparent-black-blazblue-cts-bang-stage}

- **Bang のステージの黒い形**（issue #7）: 寺院、手前の柱と鎖、歯車が、どのレンダラーでも黒いシルエットになって
  いました。それらのピクセルシェーダーはサンプラー 0 でオーバーレイ（2 つ目のテクスチャ座標）を、サンプラー 1 で
  ディフューズテクスチャをサンプリングし、オーバーレイはアルファが 0 より大きいところでだけ使います。ゲームは
  これらのメッシュでサンプラー 0 を空のままにします。空のスロット用の代用テクスチャが不透明な黒だったので、
  オーバーレイが色を掛けて黒にしていました。代用テクスチャは GL、Metal、Vulkan で (0, 0, 0, 0) になりました。
  これが筐体が返す値であることは明らかです。全ゲームのアトラクトモードのスクリーンショットに、実行ごとのタイミング
  以外の変化はありません（古いビルドを再ビルドしても、同じくらい自分自身と食い違います）。
- `X2_DRAWLOG_PX=x,y` で、GL の描画ログが各描画の後に報告するピクセルを指定できます。

## 2026-11-26: スレッドの実行前にスレッド ID、core は専用スレッドで再生（RetroArch で Gouketsuji が 60 fps） {#2026-11-26-thread-ids-before-the-thread-runs-the-core-replays-on-its-own-thread-gouketsuji-60-fps-in-retroarch}

- **KOF 2002 UM の起動時のハング**（サーバー認証で、約 8 回に 1 回）: libnesys はパイプのスレッドを
  `_beginthreadex(..., &entry->id)` で開始し、各スレッドは `GetCurrentThreadId` でそのテーブルから自分を探します。
  `CreateThread` はスレッドを開始した後に `*lpThreadId` を書き込んでいたので、先に動いたスレッドは自分を見つけられずに
  終了していました。`CreateThread` と HLE の `_beginthreadex` は、スレッドをサスペンド状態で作成し、ID を書き込んでから
  レジュームするようになりました。16 回中 16 回起動に成功し、全ゲームのアトラクトモードを確認しました。
- **RetroArch の Gouketsuji: 60 fps**（以前は対戦中に約 46）。3 つの制約が重なっていました:
  - **`retro_run` 内での再生。** core はゲームのフレームを RetroArch のスレッドで再生しており、`video_cb` での
    垂直同期の待ちやオーディオの同期と直列になっていました（4-6 ms の再生 + 4-8 + 4-6 ms）。Vulkan の core は
    専用のスレッドで再生するようになりました（以前の方式は `X2_REPLAY_THREAD=0`）。`retro_run` は呼び出しごとに
    再生済みのフレームを 1 つ取り、再生と共有するロックの下でコピーします。途中の落とし穴が 2 つ: ゲストのクロックは
    再生済みのフレームを数えていて、スレッドはそれを一度に再生するので、ゲストが 2 倍の速度で動いていました
    （現在はフロントエンドに渡したフレームを数えます。`gfx_clock_count_shown`）。また、再生済みのフレームを一度に
    すべて取ったり、2 つ再生する `gfx_vk_run_frames` の呼び出しを 1 つと数えたりすると、1 フレームの先行が失われて
    ロックステップ（30 fps）に戻っていました。
  - **GPU。** 1 フレームあたり約 146 回のレンダーターゲットの切り替え（スプライトをゲームの解像度で 2048x1024 の
    ターゲットに組み立て、それをバックバッファにコピー）: 2 倍では GPU が 15 ms で、RetroArch 自身の描画と合わせると
    多すぎます。ここでは 2 倍にしても細部は増えないので、このゲームのバックバッファはデフォルトで 1 倍です（7-11 ms）。
    描画領域を小さくすると Mali でバックバッファのパスが 6.2 ms から 3.8 ms に減りましたが、2048x1024 のパスは
    減りませんでした（追求せず）。
  - **ゲームのフレームリミッター**（前のフレームから 15.78 ms）が RetroArch のクロックと干渉していました: core では
    オフです（`X2_LIMITER=1` で残せます）。オンのままだと、再生スレッドがあっても対戦は 1 フレーム 18-24 ms でした。
  - RetroArch の SSF4: スレッドのありなしで遅れたフレームの割合は同じでした（それぞれ 2 回実行）。リセット、終了、
    ゲームの切り替えをタブレットで確認しました。

## 2026-11-26: 0.7.0、NESiCAxLive のゲームに Shift-JIS {#2026-11-26-070-shift-jis-for-the-nesicaxlive-games}

- KOF 2002 UM と Gouketsuji 向けの**コードページ 932**（`cp932.c`。ホストの iconv から一度だけ生成したテーブル）:
  `GetACP`、`GetCPInfo`、`IsDBCSLeadByte`、双方向の変換、`GetGlyphOutlineA`、D3DX の `DrawTextA` とフォント名。
  KOF 2002 UM の起動画面が正しく読めるようになりました。クライアントがカードなしと報告するので、NESiCA の排他制御に
  失敗したことが表示されます（カード ID があると MSXML 4 につながります）。
- **Android での Black ウェイト**: Gouketsuji はウェイト 900 を要求します。その合成ボールドは線を em / 9 太らせます
  （以前は em / 14）。
- タブレットの **RetroArch での実行**: KOF 2002 UM の対戦は 60 fps（1 フレームあたり 1.9 ms のゲーム処理）。
  Gouketsuji は 40-58 fps です: 各 Present の後に自身のタイマーを待ち、それが RetroArch のクロックと直列になります。
  処理中のフレームを 2 つにする方法も、フレームをまったく待たない方法も、どちらも悪化しました（キューに入った
  フレームを再生するため）。リリース後に回しました。
- 0.7.0 をリリース: KOF 2002 UM、Gouketsuji、core の設定とタッチパッド、Vulkan のバリアの修正、OpenGL ES の
  16 ビットテクスチャ。

## 2026-11-25: タッチボタンの配置、RetroArch の core に全設定をゲームごとに、OpenGL ES の 16 ビットテクスチャ {#2026-11-25-touch-button-layouts-the-retroarch-core-gets-every-setting-per-game-opengl-es-16-bit-textures}

- **タッチボタン**（スタンドアロンとアプリ）: このプロジェクトの配置、Neo Geo（A B C D を 1 列に）、または 4 個 × 2 列の
  カスタムパッド（`X2_TOUCH_BUTTONS`、ランチャーのゲーム設定）。ボタンを画面の端に近づけ、COIN / START を下部中央に
  移しました（3 列か 4 列で場所がない場合は上部に）。
- **オーバーレイの共通化**（`overlay.c`）: FPS カウンターとタッチパッドを変更なしで `platform_sdl.c` から切り出した
  ので（スタンドアロンの GL のフレームはバイト単位で同一）、core もそれらを描画します: GL では RetroArch の
  フレームバッファに、Vulkan ではオーバーレイがキューにあるとき出力イメージをコピーする代わりに描画することで
  （`gfx_vk_output`）。RetroArch のポインターはタッチを順番で番号付けするので、それぞれを前のフレームで最も近い指に
  対応付けます。
- **画面の端まで。** RetroArch は core の画像をレターボックス表示するので、画面内に描いたオーバーレイはその端で
  途切れていました。タッチパッドか FPS カウンターが表示されている間は、core の画像がディスプレイの形になり
  （JNI で Android に問い合わせます: `getRealMetrics`、回転のため 1 秒に 1 回）、画面はその中央に、縦向きの場合は
  上部に置かれてパッドがその下に来ます。
- **Core options** は、アプリのゲームページのすべての設定を持ちます。RetroArch の "Save Game Options" なしでゲームごとに:
  core は `<saves>/typex2/<game>.opt` を保持し、ゲームの開始時にその値をメニューに送り
  （`RETRO_ENVIRONMENT_SET_VARIABLE`）、変更のたびに保存します。現在のゲームのカスタムタッチスロットだけが一覧に出ます
  （ボタンのグループごとに 8 つ、ゲームでの名前でラベル付け）。`x2.env` にはデバッグ用のスイッチが残ります。core の
  設定がそれに優先します（`x2_env_override`。`x2_boot` が `x2.env` を読み直した後）。
- **OpenGL ES で KOF '98 UM のスプライトが黒く描画されていました。** パレットは A1R5G5B5 のテクスチャで、
  `GL_BGRA` + `GL_UNSIGNED_SHORT_1_5_5_5_REV` としてアップロードされますが、OpenGL ES 3 はこれを拒否するので、パレットが
  空のままでした。これら（と A4R4G4B4）は、アップロード時に `5_5_5_1` / `4_4_4_4` に変換するようになりました。
  タブレットと Mac でパレットテクスチャをダンプ（`X2_DUMPTEX`）して見つけました。
- `retro_host` に core オプション（`--option`、`--option-at`）とタッチ（`--touch`）を追加し、RetroArch なしで
  テストできるようにしました。

## 2026-11-25: The King of Fighters 2002 Unlimited Match {#2026-11-25-the-king-of-fighters-2002-unlimited-match}

- **同じ日に 2 本目の NESiCAxLive のゲーム**で、TeknoParrot 形式のダンプです（[ページ](Game-KOF-2002-UM.md)）。
  24 個の足りないインポート（OLE Automation、ANSI の GDI フォント、名前付きパイプ、デバッグ版 D3DX）を実装した後も、
  NESiCAxLive のクライアントなしでは起動しませんでした: パイプ `\\.\pipe\nesys_games` を毎秒再試行します。
- **クライアント**（`hle/nesys.c`）: 応答ができるまでオーバーラップ読み込みが保留されたままになるパイプです。起動
  シーケンスのリクエストと、それが待つ応答は、ゲーム自身のコードから得ました: その応答パーサーは応答の種類を
  イベントに対応付け、起動の各状態は待つイベントに印を付けて、リクエスト番号を送る送信関数を呼びます。中身は空で
  十分です（ゲームは内容に関係なくそれらのイベントを完了とします）。`card_id` を空にすると、MSXML 4 のリクエストに
  進みません。
- **途中で:** iDmacDrv32 の関数は cdecl です（HLE の stdcall の後片付けが、保存された `this` を壊していました）。
  オブジェクトでないものへの待機は、Windows と同じく即座に失敗します。空白のグリフは `GDI_ERROR` ではなく 0 バイトです
  （`GDI_ERROR` は 4 GB の `new` と `std::bad_alloc` になっていました。`RaiseException` は C++ の型とゲストの呼び出しの
  連なりを表示するようになりました）。JVS 上の NESiCA カードリーダー（`0x26`、`0x61`、`0x62`）。A B C D は筐体の
  SHOT1-4 に（`padmap.c` の `kof_button`）。
- Metal と GL のフレームは同一で、他の 10 本のゲームは変化なし。タブレットでは、スクリプトで動かした対戦が 60 fps、
  1 フレームあたり約 1.3 ms のゲーム処理でした。

## 2026-11-25: Gouketsuji Ichizoku Matsuri Senzo Kuyou、Vulkan の write-after-write バリア {#2026-11-25-gouketsuji-ichizoku-matsuri-senzo-kuyou-vulkan-write-after-write-barriers}

- **新しいゲーム**（Discord でのリクエスト）で、NESiCAxLive 版（バージョン 1.0.1、2011/12/1）です。初回実行から対戦まで
  1 日でした。詳細は [ゲームのページ](Game-Gouketsuji-Matsuri.md) にあります:
  - 18 個の足りないインポート（ワイド文字のファイル、レジストリ、ini の呼び出し、ファイルマッピング、
    `d3dx9_39.dll`）、次にタイトーの `iDmacDrv32.dll` の I/O ボードで、レジスタとして読まれます（`hle/idmac.c`）:
    両方のノードがリンク済みとして読めないと、ゲームは FAST IO INITIALIZE ERROR を表示します。ノードはプレイヤーごとに 1 つです。
  - タスクシステムは `longjmp` でタスクを抜けます。リフターは MSVC の `_setjmp3` の各呼び出しをホストの `setjmp` と
    対にし、ゲストが戻ってジャンプしたときにディスパッチャがそこから再開します。
  - すべてが `ID3DXSprite` で描画され、テストメニューは `ID3DXFont` です: どちらも本物の実装になりました
    （`hle/d3dx_sprite.c`、`hle/d3dx_font.c`）。
  - オープニングムービー: サンプルグラバーは要求に関係なく KOF XII の 1280×720 YV12 を報告していました（ゲームは 720 行を
    480 行のテクスチャにコピーしていました。ストアのウォッチポイントで発見）。また `WaitForCompletion` が即座に
    「完了」を返していました。
  - Metal と GL のフレームはバイト単位で同一で、他の 9 本のゲームのアトラクトモードは変化なし。タブレットでは、
    アプリでスクリプトで動かした対戦が 60 fps でした。
- **Vulkan のバリデーション（#7）:** `X2_VK_VALIDATE=1` は、同期のチェック付きで Khronos のレイヤーを動かします。
  タブレット（データフォルダにレイヤーを置いたデバッグ版アプリ）では、BlazBlue CT で WRITE_AFTER_WRITE が出ました:
  まだ `TRANSFER_DST` にあるターゲットへの `StretchRect` と、連続するテクスチャのアップロードにバリアがありません
  でした。レイアウトが変わらないとき `transition()` は何も記録しないためです。`to_transfer_dst()` が書き込みから
  書き込みへのバリアを追加します。レイヤーは対戦を通して何も出さなくなり、CT は遅れたフレームなしで 60 fps を
  保っています。NVIDIA のデスクトップ用ドライバーは、それらの書き込みを順不同で実行していたのかもしれません。
- **Android のパックはランタイムを含みます:** ランタイムの修正にはパックの再ビルドと push が必要です。アプリ
  （`x2app`）だけを再ビルドしても、変わるのはランチャーだけです。

## 2026-11-23: 解放されたテクスチャはレベルも解放（BlazBlue CT のクラッシュ） {#2026-11-23-released-textures-free-their-levels-blazblue-ct-crash}

- **報告（#6、Windows）:** BlazBlue CT が約 11,000 フレーム後にクラッシュしていました:
  `vm_alloc(00000000, 100020, heap-large) failed`、続いてゲームが受け取った NULL でホストのフォールト。
- **macOS で再現:** 使用中のゲストメモリが、アトラクトモードの対戦 1 回ごとに約 300 MiB 増えていました（フレーム
  27,000 で 1.25 GB。ゲストには 2 GB あります）。生きている大きなブロックは 1 つのローダー（`0x415750`）から対で
  来ていました: テクスチャと、そのシステムメモリ上のステージング用コピーで、内容を埋めて `UpdateTexture` でコピー
  されます。
- **原因:** テクスチャのレベルのサーフェスは、テクスチャからの参照を持つ COM オブジェクトで、ピクセルはゲストメモリに
  あります。テクスチャを解放するとテクスチャ自体は解放されますが、その参照は外されないので、すべてのレベルが
  生き残っていました。すべてのゲームがこの形でリークしていました。CT は対戦ごとにテクスチャを新たに読み込みます。
- **修正:** テクスチャ（またはキューブテクスチャ）を破棄するとそのレベルを解放し（`x2_com_release`）、レベルは最後の
  参照がなくなったときにピクセルを解放します。ゲームがまだ保持しているレベル（`GetSurfaceLevel`）は生き続けます。
  セーブステートを使っているときは以前と同じくテクスチャを保持し、keep リストから外れたときにレベルを解放します。
  CT は 30,000 フレームにわたって約 400 MiB で安定するようになりました。

<!--CONTINUE-->
