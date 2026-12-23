<!-- translated from docs/Debugging.md at bcb3efa -->

# デバッグ

> **2026-12-20 時点の翻訳です。** このページは最新ではない可能性があります。最も正確で最新の情報は[英語版のページ](../Debugging.md)を参照してください。 <!-- i18n-notice -->

`X2_*` スイッチは [このページの最後](#switches) にあります。その前に、実際のバグを見つけた方法を紹介します。

## クラッシュと誤動作 {#crashes-and-wrong-behaviour}

| 症状 | 調べる場所 |
|---|---|
| "unimplemented import DLL!Name" | 対応する `hle/*.c` のテーブルに実装します（`-vv` で読み込み時にすべて一覧表示されます）。 |
| "jump to unknown guest address" | 検出処理が見落としたテーブル経由でしか到達しないコードです。そのアドレスを格納している箇所を見つけ、`discover.rs` にそのパターンを教えるか、`--entry 0xADDR` を渡します。 |
| スタックの不整合 / 呼び出し規約の誤り | 生成された C の各呼び出しの前後に esp のチェックを仕込みます。 |
| プロシージャルなテクスチャが 0/255 の格子になる | 呼び出し元がそのフラグを読む呼び出し先を `analyze_flag_exports` が見落としています（MSVC CRT の x87 ヘルパー）。 |
| "the game called DebugBreak" | 多くの場合、MSVC `/RTC` のチェックの失敗です（`_RTC_CheckEsp`、`failwithmessage`）。HLE を疑う前に、そのチェックが何を比較しているかを見てください。 |
| "guest memory fault at guest address 0000000x" | 実際にはインデックスやハンドルであるゲストのポインタです。フォールトハンドラーがホストのバックトレースを表示するので、シンボル解決します。Android では、strip されていない `.sym` ファイルと、`on_fault` のフレームから求まるベースアドレスを使います。 |
| I/O ERROR / 入力がない | ゲーム自身の I/O スレッドを追います: 何を書き込み、何を待ち、応答パーサーが何を受け付けるか。 |
| ARM でだけスピンロックが固まる | x86 のメモリオーダリングを前提にしています。`X2_TSO` を参照してください。 |
| ワーカースレッドが起きない（音が出ない、ローダーが止まる） | ゲストのバックトレースを取り（`X2_BT=<secs>`）、待っているインポートを解決します（`table.c`）。自己サスペンド / レジュームのハンドシェイクや `PulseEvent` のタイマーには、Windows と完全に同じセマンティクスが必要です。 |
| しばらくすると "cannot allocate guest stack" | スレッドが作られたまま回収されていません（ワンショットの `timeSetEvent` タイマーもスレッドです）。スタックはスレッドの終了時に解放されるので、スレッドごとの他の割り当てを探します。 |
| Android の Java スレッドでの "at 0x0" のフォールト | ART の暗黙の null チェックで、こちらの問題ではありません。ハンドラーは、このモジュール内またはゲストスレッド上のフォールトだけを報告します。 |

## グラフィックス {#graphics}

- **描画が行われているのに画面が黒い。** `X2_DRAWLOG=<frame>` を使い、頂点シェーダーの本体が空になっていないかを
  見ます。各描画の後のターゲットのピクセルと、ゲームがシーンを `StretchRect` でコピーしているかどうかも確認します。
- **シェーダーとテクスチャの調査。** `X2_SHADERLOG=<id>` は変換後のシェーダーを表示し、`X2_DUMPTEX=<id>` は
  テクスチャをダンプし、F9 は次のフレームのすべての描画をログに出します。
- **コンパイル済みエフェクト。** `build/tools/fxdump [-v] game.exe` は、埋め込まれたすべての D3DX エフェクトを
  一覧表示します: パラメータ、パス、ステート、定数テーブル、プリシェーダー。
- **シェーダーのバイトコードの走査。** バイトコードには独自の END トークンを持つコメント（プリシェーダー）が
  含まれることがあるので、コメントは必ず読み飛ばします。
- **ジオメトリの位置がおかしい、または表示されない。** その描画の頂点をいくつか（位置、色、テクスチャ座標）と、
  頂点シェーダーが読むシェーダー定数をログに出します。-0.5、15.5、31.5 のような位置は D3D9 の変換済みスクリーン
  座標で、頂点シェーダーを通りません。
- **テクスチャの実際の中身。** `X2_DUMPTEX=<id>@<frame>` でダンプし、`X2_UPLOADLOG=1` ですべてのアップロードを
  その矩形とともに一覧表示します。

## リコンパイラ {#recompiler}

- **リフターのテスト。** リフターの変更は、Unicorn と比較する `tools/lifttest` で確認します。
- **すべてを再生成。** リコンパイラを変更したら、すべてのゲームを再生成し、決定的な画面をピクセル単位で比較します。
- **ネイティブ関数。** ネイティブの置き換えは、リフトした元のコードとピクセル単位で同一のスクリーンショットに
  ならなければなりません。

## パフォーマンス {#performance}

[Android と RetroArch](Android-and-RetroArch.md#measuring) を参照してください。よく実行されるゲストのルーチンは、
`X2_PROF` の出力に `f_xxxxxxxx` として現れます。ゲーム自身のフレームリミッターのスピンは処理のように見えることが
あります: QueryPerformanceCounter のループから呼ばれる `x2_time_ns` の時間として現れます。

## ツールの落とし穴 {#tooling-pitfalls}

- **`perl -0pi`。** パターンに `|` や `.` を含めると、ファイルの先頭にテキストを挿入したことがあります。
  エディタか、1 行ずつの `sed` を使い、`git diff` で確認してください。
- **`x2recomp` の出力を決して `head` にパイプしないでください。** SIGPIPE で途中で止まり、壊れた `gen/` が残ります。
- **大きなログの検索。** 対話シェルの `grep` は、バイナリのバイトを含む大きなログで何も出力しないことがあります。
  `/usr/bin/grep -a` を使ってください。
- **ビルド間でのスクリーンショットの比較。** ムービーや時間制御のフェードがあるアトラクトモードのフレームは、
  実行ごとに変わります。まず同じビルドで 2 回実行し、その 2 回で一致するフレームだけを比較します。

## スイッチ {#switches}

環境変数で、起動時に一度だけ読み込まれます。Android ではゲームフォルダの `x2.env` に書きます
（1 行に `KEY=VALUE` を 1 つ）。ログはタグ `x2` で logcat に出ます。RetroArch の core は、`X2_RENDERER`、
`X2_BB_SCALE`、`X2_HD`、`X2_FPS`、`X2_PAD`、`X2_TOUCH`、`X2_TOUCH_BUTTONS`、`X2_LOG` を `x2.env` ではなく
Core Options から受け取ります。

| 変数 | 効果 |
|---|---|
| `X2_LOG=0..3` | ログレベル（-v/-vv/-vvv と同じ） |
| `X2_ACP=932` / `1252` | ゲームから見える ANSI コードページ: KOF 2002 UM と Gouketsuji は 932（Shift-JIS。筐体の日本語版 Windows と同じ）、それ以外は 1252（Latin-1）（`cp932.c`） |
| `X2_SHOT=f1,f2,...` `X2_SHOT_PATH=x.png` `X2_SHOT_EXIT=1` | フレームを PNG で保存 |
| `X2_SHOT_WINDOW=1` | スクリーンショットでウィンドウをキャプチャ（オーバーレイ込み。GL のみ） |
| `X2_STATE_AT=s600,l900,...` | フレーム数がそれぞれの数値に達したときにステートを保存（`s`）またはロード（`l`）（プレイヤー） |
| `X2_STATE_PATH=file` | プレイヤーのステートファイル（デフォルト: データフォルダ内の `states/<game>.state`） |
| `X2_FPS=1` | FPS オーバーレイをオンにして起動 |
| `X2_FRAME_CLOCK=0` | ゲストのクロック（QueryPerformanceCounter、timeGetTime、GetTickCount）をそのままの実時間にします。デフォルトでは Present から次の Present までに少なくとも 1/60 秒進むので、ゲーム自身のフレームリミッターがランタイムのペーシングと干渉しません |
| `X2_WAKE_ALL=1` | 待機可能オブジェクトの変化（SetEvent、ReleaseSemaphore など）のたびに、待機中のすべてのスレッドを起こします。対象を絞った起床を導入する前の動作です（A/B 比較用） |
| `X2_RING_SPILL=0` | Vulkan: アップロードリングが一杯になったとき、新しいリングで続ける代わりに GPU を待ちます（以前の動作） |
| `X2_HEAP_MID=0` | libretro core（ELF）: 4-256 KB のブロックを、インスタンスの解放可能なサイズクラス別チャンクではなくシステムのアロケーターから確保（A/B） |
| `X2_TOUCH=0/1` | 画面上のタッチパッドをオフ / オン |
| `X2_TOUCH_BUTTONS=neogeo` / `1=a,2=c,5=b,6=d` | タッチパッドのボタン: 未設定ならゲームの配置。`neogeo` は A B C D を 1 列に（SSF4 以外）。またはスロット 1-4（上段）と 5-8（下段）がそれぞれ `X2_PAD` と同じ書き方でキーを押します |
| `X2_PAD=south=b,east=ab,...` | ゲームパッドのボタン（south east west north l1 r1 l2 r2 l3 r3 back start misc p1-p4。SDL にマッピングのないコントローラーでは b0-b31）→ 筐体のボタン（a-f のいずれか = KOF の A-F、1-6 = 筐体の SHOT1-6、t テスト、v サービス、k コイン（長押しでテスト）、s スタート、`-` はなし。ゲームごとにデフォルトがあり、どのゲームでも back = k、start = s）。`runtime/src/padmap.h` と[操作](Controls.md#cabinets-and-arcade-encoders)を参照 |
| `X2_PLAYER1=<name>` / `X2_PLAYER2=<name>` | 各プレイヤーが使うコントローラーを名前で指定（大文字小文字は無視、どちらかの名前がもう一方を含めば一致。`x2-player --list-pads` で一覧表示）。`keyboard` ならコントローラーなし。未設定または未接続の場合: 1 台目 / 2 台目に接続されたもの。SDL プレイヤーのみ（RetroArch はコントローラーを自分でポートに割り当てます） |
| `X2_PAD2=...` | プレイヤー 2 の配置（2 台目のコントローラー、キーボードのプレイヤー 2 のキー）。書き方は `X2_PAD` と同じで、ゲームのデフォルトに上書きします。未設定の場合、プレイヤー 2 は `X2_PAD` を使います |
| `X2_KEYS=1west=KeyQ,2start=Enter,...` | キーボードのキー（スタンドアロンプレイヤー）: `<player 1 or 2><action>=<key>`。アクションは up down left right start coin と、パッドのボタン south east west north l1 r1 l2 r2 l3 r3（その場合 `X2_PAD` で指定したものを押します）。キーはブラウザーでの名前（KeyboardEvent.code: KeyA、Digit1、ArrowUp、Numpad4、Semicolon）、`-` はなし。[操作](Controls.md) のデフォルトの個々の項目を変更します |
| `X2_PADLOG=1` | コントローラーのボタンの変化と、それが筐体で何を押すかをログに出します: RetroArch の core はフロントエンドが報告する方向と RetroPad のボタンを、スタンドアロンプレイヤーと Android アプリは SDL のゲームパッドボタン（south、west、l1、l2 ...）とコントローラーの名前をログに出します（ボタンを動かすリマップを見つけたり、`adb shell getevent -lt` と比べて、フロントエンドが分割したり落としたりした押下や動きを見つけたりできます） |
| `X2_INPUT="600:c,606:-,700:s"` | スクリプトによる入力（c コイン、s スタート、udlr、a b x y 5 6 = 筐体の SHOT1-6（KOF: A C - B D -）、t テスト、v サービス、p F9 キャプチャ。大文字の C S U D L R A B X Y = プレイヤー 2） |
| `X2_DRAWLOG=<frame>[-<last>]` | それらのフレームのすべての描画をログに出します（GL: `X2_DRAWLOG_VERTS=<n>` で各描画の最初の n 個の頂点を float と 16 進で、`X2_DRAWLOG_PX=x,y[,x,y...]` で各描画の後に最大 4 つのターゲットピクセルを glReadPixels が読む値で報告。デフォルトは 640,360） |
| `X2_SHADERLOG=<id>` / `X2_DUMPTEX=<id>[@frame]` `X2_DUMPDIR=dir` | 変換後のシェーダーを表示 / テクスチャをダンプ（`tex<id>-f<frame>.png`） |
| `X2_SHADER_DUMP=<dir>` | ゲームが作成するすべてのシェーダーを保存します（`<hash>.vs.tok` / `.ps.tok`）。`build/tools/shadertest <glsl\|essl\|msl> <dir> <out>` がそれらをすべてオフラインで変換します（msl: それぞれを Metal コンパイラで検査）。ゲームのデータなので、決してコミットしないでください |
| `X2_GLPROF=1` / `X2_UPLOADLOG=1` | コマンドの種類ごとの再生時間 / テクスチャとバッファのアップロードのログ |
| `X2_PACELOG=1` | 120 フレームごとのフレームペーシング（起床間隔、フレームごとのゲストの処理）。Vulkan では 100 ms を超えた再生フレームもログに出します（`X2_PACELOG=<ms>`: その値を超えたもの。最大で 1 秒に 1 回）。GPU の前のフレームを待った時間、コマンドの種類ごとの時間、アップロードの MB、リングのフラッシュを含みます。Metal は 2 ms を超えたパイプラインをすべて、その中のシェーダーのコンパイルや待ちとともにログに出します（Vulkan は常にログに出します） |
| `X2_MTL_EARLY=0` | Metal: 各シェーダーを、ゲームが作成した時点でバックグラウンドでまとめてコンパイルする代わりに、それが必要になった最初の描画で 1 つずつコンパイルします（初回プレイで最大 2 秒のシェーダーコンパイルによる停止が計測されたため、まとめてコンパイルするのがデフォルトです） |
| `X2_MTL_COLD=1` | Metal: 実行ごとにシェーダーのエントリポイントに別の名前を付け、初回プレイと同じように macOS のシェーダーキャッシュをミスさせます。`X2_PACELOG=1`（2 ms を超えた各パイプラインとそのシェーダー時間、120 フレームごとの合計）と組み合わせると、新しいプレイヤーが体験するものを計測できます |
| `X2_PREBUILD=0` | Vulkan: 足りないパイプラインを、その描画の時点で 1 つずつビルドします。デフォルトでは、パイプラインが足りない描画があるとそのフレームの残りを走査し、記録されたステートから他の描画のパイプラインを予測して、足りないものをワーカースレッドでまとめてビルドします（シーンの停止が 1 回にまとまります。Mali はどのみち 1 つずつコンパイルします） |
| `X2_DXT_GPU=0` / `X2_LAZY_UPLOAD=0` | Vulkan: DXT テクスチャを再び CPU でデコード（デフォルト: S3TC のない GPU 向けに GPU 上で）/ すべてのテクスチャを即座にアップロード（デフォルト: まだどの描画も読んでいないテクスチャへのアップロードは、何かがそれを読むまで待ちます。1 フレームあたり数 MB） |
| `X2_DXT_CHECK=1` | Vulkan: GPU がデコードした各 DXT テクスチャを読み戻して CPU のデコーダーと比較し、異なるテクセルをログに出します（"dxt check: ..."）。遅いです |
| `X2_GPUTIME=1` / `=2` | フレームごと / レンダーターゲットのパスごとの GPU 時間（タイマークエリ。Metal: `=1` のみ、コマンドバッファの時間から） |
| `X2_AB=<frames>` `X2_AB_TEST=pipeline\|mediump` | `<frames>` ごとに 1 つの実験を切り替えます。その場合 `X2_GPUTIME=1` と `X2_PACELOG=1` は、同じシーンの両方の半分を報告します |
| `X2_PROF=<secs>` `X2_PROF_OUT=file` | ランタイムのスレッドのサンプリングプロファイラー（1 ms）。オフセットは strip されていない `typex2_libretro_android.so.sym` に対して解決します |
| `X2_PROF_SLOW=<ms>` | `X2_PROF` と併用: ゲストの処理が `<ms>` 以上かかった各フレームで、ゲストスレッドが最も多く実行したアドレスをログに出します（ときどき発生する長いフレーム向け） |
| `X2_CSPROF=1` | スレッドが最も長く待っているクリティカルセクションと、そのときオーナーがしていたこと |
| `X2_PIPELINE=0` | libretro: 処理中のフレームを 1 つ持つ代わりに、厳密なロックステップにします（遅延が 1 フレーム減りますが、ゲスト + 再生 + GPU が 1 フレームを超えるとフレームが落ちます） |
| `X2_REPLAY_THREAD=0` | libretro、Vulkan: ゲームのフレームを専用のスレッド（デフォルト。再生が RetroArch のビデオとオーディオの待ちと重なります）ではなく `retro_run` の中で再生します |
| `X2_LIMITER=1` | libretro、Gouketsuji: ゲーム自身のフレームリミッターを残します（デフォルトでは core がオフにします: RetroArch のクロックと干渉するため） |
| `X2_PS_MEDIUMP=0` | GLES: ピクセルシェーダーを完全精度に（デフォルトは fp16） |
| `X2_DXT565=0` | S3TC がない場合、不透明な DXT1 を RGB565 ではなく RGBA8 にデコード |
| `X2_PRIO=0` | ゲームの SetThreadPriority を無視します（デフォルト: HIGHEST / TIME_CRITICAL のスレッドが高速コアを使います） |
| `X2_WORKERS=little` | その他のゲストスレッドを高効率コアに置きます |
| CMake `-DX2_ASAN=ON` | ランタイムで AddressSanitizer を有効化 |
| `X2_BT=<secs>` `X2_PEEK=addr,...` | 定期的なゲストのバックトレース（各スレッドが保持している、または待っているクリティカルセクションと、待っているセクションのオーナーを含む）/ メモリの覗き見 |
| `X2_TRACE_READS=1` | ファイルの読み込みをログに出します（オフセットを `arc locate` にパイプ） |
| `X2_CALL="addr:args"`（+ `X2_POKE`、`X2_CALL_DELAY`） | ゲストの関数を呼び出します |
| `X2_GIL=1` | ゲストスレッドを直列化します |
| `X2_RENDERER=gl` / `metal` / `vulkan` | レンダラー。Linux と Windows: スタンドアロンプレイヤーと RetroArch の core では Vulkan がデフォルト（core は Vulkan の関数を RetroArch から受け取るので（`X2_VK_LOAD`）、Vulkan ドライバーのないコンピューターでも読み込めます。その場合は core オプションの Renderer を OpenGL にすると GL のままになります）。`gl` は OpenGL 3.3 を選びます。Android: Vulkan がデフォルト（`gfx/gfx_vk.c`、Vulkan 1.3、シェーダーは `gfx/glsl_spv.c` で SPIR-V にコンパイル。アプリと、RetroArch の Vulkan ドライバー経由の RetroArch core。ドライバーの切り替えがオンなら core が自分で切り替えます）。`gl` は OpenGL ES を選びます（Vulkan 1.3 がない場合、アプリもこれにフォールバックします）。macOS: Metal がデフォルト（`gfx/gfx_metal.m`、スタンドアロンアプリ。Metal デバイスがなければ GL）、`gl` で OpenGL 3.3。Vulkan: `X2_GPUTIME=1`（フレームごとの GPU の ms）、`X2_PS_MEDIUMP=0`、`X2_DXT565=0` は GL と同様です。Vulkan と Metal も FPS とタッチのオーバーレイを描画します。Metal: 決定的なリグレッション用フレームは GL とピクセル単位で一致します。`X2_DRAWLOG`、`X2_DUMPTEX`（BGRA8 / R8）、`X2_SHADERLOG`（MSL を表示）、`X2_UPLOADLOG` も使えます |
| `X2_VK_VALIDATE=1` | Vulkan、スタンドアロンプレイヤー（Windows、Linux、Android アプリ）: 同期検証付きの Khronos のバリデーションレイヤーを使い、そのメッセージをこちらのログに出します（"vulkan validation ..."。メッセージ ID ごとに最大 3 回、全体で 500 件）。レイヤーが必要です: Windows / Linux では [Vulkan SDK](https://vulkan.lunarg.com/sdk/home)。Android ではデバッグ版アプリで、`libVkLayer_khronos_validation.so`（Khronos の `android-binaries` リリース）を `run-as` でそのデータフォルダにコピーし、`settings put global enable_gpu_debug_layers 1`、`gpu_debug_app com.typex2.recomp.dev`、`gpu_debug_layers VK_LAYER_KHRONOS_validation` を設定します（終わったら 3 つとも削除）。数倍遅くなります |
| `X2_VSYNC=1` / `X2_NOPRESENT=1` | 垂直同期した表示 / 一切表示しない（ヘッドレス実行、非表示のウィンドウ。無音にするには `SDL_AUDIO_DRIVER=dummy` を追加） |
| `X2_BB_SCALE=n` | バックバッファを n 倍で描画します（デフォルト: 1280×1024 に収まる最大の倍率なので、640×480 のゲームは 2 倍。Gouketsuji は自身の解像度でスプライトを組み立てるので 1 倍） |
| `X2_HD=0` / `=1` | Type X2 のゲームを SD モード（640×480）または HD（1280×720 / 1280×768）で動かします。デフォルトは HD で、Android の Samurai Shodown: Edge of Destiny のみ SD です。ゲームは I/O ボードの機能一覧の最初の機能から HD を判断するので、SD ではエミュレートしたボードがコイン入力を先に並べます。SSF4 AE、BlazBlue CT、Samurai Shodown EoD は SD で 4:3 の画面を組みます。KOF XII（16:9）、BlazBlue CS、Persona 4 Arena（5:3）はワイドスクリーンの画面を帯の間に描画し、フロントエンドはその帯だけを表示します（`x2_picture_height`）。KOF XIII は 1280×768 のみ、その他のゲームは 640×480 のみです |
| `X2_ASPECT=stretch` / `4:3` / `16:9` | ウィンドウ内での画面の形: ウィンドウいっぱいに引き伸ばすか、固定の形。デフォルトは画面本来の形です（3 つのレンダラーすべて、`gfx_present_fit`。RetroArch の core では RetroArch 自身のアスペクト設定が適用されるため対象外） |
| `X2_DISPLAY_MODE=640x480[@60]` | フルスクリーン時に、ディスプレイを持っているモードのうち最も近いものに切り替えます（ゲームの解像度の CRT など）。デフォルトはデスクトップのモード |
| `X2_EXCLUSIVE=0` | Windows、OpenGL: 表示モードを選んでいないフルスクリーンを、画面を覆う枠なしウィンドウにします（既定: デスクトップのモードでの排他フルスクリーン。古い AMD ドライバーは枠なしウィンドウでちらつきます、[#19](https://github.com/PabloVSouza/typex2-recomp/issues/19)） |
| `X2_DISCORD=0` | Discord の Rich Presence を使わない（デスクトップのプレイヤー: 既定では、Discord のデスクトップアプリを起動しているプレイヤーのプロフィールに、そのローカルのソケット / パイプ経由でゲームとプレイ時間が表示されます。`discord.c`）。ランチャーの 設定 → 一般 が書き込みます。`X2_NOPRESENT` でもオフ |
| `X2_FULLSCREEN=1` | `--game-lib` なしで起動した x2-player（[ランチャー](Launcher.md#playing-without-the-launcher) を参照）: `-f` と同様にフルスクリーンで起動します。ランチャーはこの場合用に保存する設定にこれを書き込みます |
| `X2_DATA=<folder>` | ランチャーのデータフォルダ。ランチャーと、`--game-lib` なしで起動した x2-player が使います（プレイヤーは `--data <folder>` も受け付けます）。デフォルト: ポータブル、選択したもの、または OS のアプリデータフォルダ（[データフォルダ](Launcher.md#the-data-folder)） |
| `X2_SCENE_SCALE=<0.5-1>` | オプトイン: ゲーム自身のレンダーターゲットと深度バッファ（3D シーンとそのエフェクト）をそのサイズの指定割合で描画し、GPU の負荷を減らします。バックバッファと同じサイズのもの（HUD、全画面のパス）と小さいものは元のサイズのままです。テスト用タブレットで HD の Samurai Shodown EoD: `0.75` で 60 fps を保ちます（GPU 12.7 ms、元は 16.5 ms） |
| `X2_NO_S3TC=1` | DXT テクスチャを CPU でデコードします（S3TC のない GPU ではデフォルト） |
| `X2_FONT=file.ttc` | CoreText が使えない環境での GDI テキストのフォント（デフォルト: Noto Sans CJK） |
| `X2_AUDIOLOG=1` | 2 秒ごとのオーディオのピークレベル |
| `X2_AUDIO_DUMP=<file.wav>` | ゲームがミックスするすべての音（効果音、ムービー、音楽）を 32 ビット float ステレオの WAV に書き出します。実行が強制終了されても読めます。ffmpeg の `astats` で計測してください |
| `X2_SOUNDFONT=<file.sf2>` | MIDI 音楽（DirectMusic: Chaos Breaker）用の General MIDI SoundFont。ゲームのビルドに埋め込まれたものの代わりに使います |
| CMake `-DX2_FN_TRACE=ON` / `-DX2_WATCH=ON` + `X2_WATCH=lo-hi` | 関数の入口のリングバッファ / ストアのウォッチポイント |
| CMake `-DX2_TSO=0/1/2` | ARM でのゲストのメモリオーダリング: なし / 完全な TSO / リリースストアのみ（Android のデフォルト） |
| CMake `-DX2_GEN_OPT=n` | 生成コードの最適化レベル（Android のデフォルトは 2、デスクトップは 1） |
