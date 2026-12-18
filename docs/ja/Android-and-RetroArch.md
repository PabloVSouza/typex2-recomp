<!-- translated from docs/Android-and-RetroArch.md at 0b52e36 -->

# Android と RetroArch

> **2026-12-17 時点の翻訳です。** このページは最新ではない可能性があります。最も正確で最新の情報は[英語版のページ](../Android-and-RetroArch.md)を参照してください。 <!-- i18n-notice -->

## ビルド {#building}

ランタイムには NDK が必要です。アプリ（Tauri でビルドしたランチャー）には、さらに SDK、JDK、Rust の
`aarch64-linux-android` ターゲットが必要です。

```sh
git clone -b release-3.4.20 --depth 1 https://github.com/libsdl-org/SDL.git third_party/SDL
git clone -b n7.1.1 --depth 1 https://git.ffmpeg.org/ffmpeg.git third_party/ffmpeg   # ムービー（任意）
tools/android/build_ffmpeg.sh third_party/ffmpeg third_party/ffmpeg-android
cmake -S . -B build-android -G Ninja -DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK/build/cmake/android.toolchain.cmake \
      -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-33
cmake --build build-android --target x2app packs typex2_libretro
# アプリ: ゲーム側は build-android/app から（別のフォルダを使うには X2_APP_NATIVE）
cd launcher && ANDROID_HOME=... NDK_HOME=$ANDROID_NDK npx tauri android build --apk --target aarch64 [--debug]
```

- **CMake のターゲット。**
  - `x2app`: ゲームを含まないアプリのゲーム側。`libmain.so`、`libSDL3.so` と SDL の Java の
    アクティビティで、`build-android/app` に出力されます。
  - `packs`: ゲームごとに 1 つのゲームパック、`build-android/packs/x2-<size>-<entry>.so`。
  - `typex2_libretro`: core。名前を指定してください: デフォルトのターゲットでは再ビルドされません。
    ビルドはプロファイラー用に、シンボルを残した `typex2_libretro_android.so.sym` も保存します。
- **Android プロジェクト**は `launcher/src-tauri/gen/android` です。Tauri はビルドのたびにその
  `app/build.gradle.kts` を書き換えるので、アプリ独自の Gradle 設定はルートの `build.gradle.kts` にあります。
- **デバッグビルド**は `com.typex2.recomp.dev` で、リリース版のアプリと並べてインストールされます。
  リリースビルドは `X2_KEYSTORE` と `X2_KEYSTORE_PASSWORD` が設定されているとき（CI）に署名されます。

## デバイス上のゲーム {#games-on-the-device}

- **フォルダ。** 各ゲームは `<Game>.x2` という名前の専用フォルダに置きます。例:
  `ROMs/arcade/The King of Fighters XIII.x2/game.exe`。
- **`x2.env`。** ゲームフォルダのこのファイルに `KEY=VALUE` の行を書きます。パッドの配置や
  `X2_FPS=1` などの `X2_*` スイッチを設定します。アプリは各ゲームの設定からこのファイルを書きます。
- **ログ**は logcat にタグ `x2` で出力されます。

## アプリ {#the-app}

**Type X2**（`com.typex2.recomp`）は Android 向けにビルドしたランチャーです。ゲームのコードは含みません:
各ゲームのコードは、コンピューターでビルドする**ゲームパック**として届きます。

<table>
  <tr>
    <td><img src="../images/android-library.jpg" width="400" alt="Android アプリのライブラリ"></td>
    <td><img src="../images/android-game.jpg" width="400" alt="Android アプリのゲームのページ"></td>
  </tr>
  <tr>
    <td><img src="../images/android-settings.jpg" width="400" alt="表示の設定: FPS カウンター、描画スケール、タッチパッド、タッチボタン"></td>
    <td><img src="../images/android-controls.jpg" width="400" alt="操作の設定: 配置のプリセットと各ボタンの割り当て"></td>
  </tr>
</table>

1. **アプリをインストール**します。リリースページの `typex2-android.apk` です。初回起動時に
   「すべてのファイルへのアクセス」を許可してください: アプリは ROMs フォルダを読み、各ゲームの
   `x2.env` を書きます。0.2.0 より古い Type X2 アプリから移る場合は、先にそれをアンインストールして
   ください: 新しいアプリはリリース鍵で署名されており、Android は古いアプリの上にインストールしません
   （セーブと設定はゲームフォルダにあります）。
2. コンピューターで**パックを作ります**: ランチャーで、エクスポート → **Android アプリ用のゲームパック**、
   持っているゲームを選びます。
3. **送ります:** デバイスを接続した状態で（USB デバッグをオン）、エクスポート → 最近のエクスポート →
   **デバイスに送信**。または `x2-*.so` ファイルを自分でデバイスの内部ストレージの `TypeX2/packs`
   にコピーします。
4. **アプリを開きます。** アプリはパックをインストールし、ES-DE の ROMs フォルダ（`ROMs/arcade`、
   または ES-DE 自身の ROM ディレクトリ設定）でゲームを見つけて一覧にします。まだ遊べないゲームも
   *未対応* として一覧に出ます。

- **ゲームのページ:** プレイ、FPS カウンター、描画スケール、画面上のタッチパッド（自動、常に、
  表示しない）、パッドの配置、追加の `X2_*` スイッチ。設定はゲームの `x2.env` に書かれます。
- **ES-DE から**はゲームがすぐに、同じ設定で始まります: ES-DE はアプリのゲームアクティビティを
  起動します（`es_find_rules.xml`）。
- **ゲームの動き方:** 専用のプロセスで、SDL のアクティビティの中で動きます。`libmain` は実行ファイルから
  ゲームを識別し、そのパックをアプリのプライベートストレージから読み込みます。APK 以外で Android が
  コードを読み込める唯一の場所です。
- ランタイムの修正後に**ゲームを更新**するには、新しいパックを送ります。アプリの再インストールは不要です。

## RetroArch の core {#the-retroarch-core}

1. `typex2_libretro_android.so` を共有ストレージの `RetroArch/downloads/` にコピーします。または
   ランチャーに任せます: デバイスを接続した状態で（USB デバッグをオン）、エクスポート → 最近の
   エクスポート → **デバイスに送信**。
2. RetroArch で: *Load Core → Install or Restore a Core* を選び、ファイルを選びます。Android は
   RetroArch 自身のデータフォルダからしか core を読み込みません。

設定と制限:
- **設定**は *Quick Menu → Core Options* にあり、アプリのゲームのページと同じ項目があります: レンダラー、
  描画スケール、FPS カウンター、ボタン配置（ゲームのデフォルトか 8 ボタンのスティック）、画面上の
  タッチパッド、タッチボタン（このプロジェクトの配置、Neo Geo、またはボタンごとのカスタム）、ログの
  詳細度。各ゲームが自分の設定を持ちます: core は変更のたびに `<saves>/typex2/<game>.opt` に保存し、
  ゲームの開始時に読み込みます（一度も変更していないゲームはデフォルト）。そのため RetroArch の
  「Save Game Options」は不要です。core はアプリの設定を読みません: `x2.env` ではデバッグ用の
  スイッチだけが有効です。レンダラー、描画スケール、ログの詳細度は次の起動から、それ以外はすぐに
  反映されます。RetroArch 1.15 以降が必要です（それより古い版はすべてのゲームで 1 つの設定を使います）。
- **タッチパッド。** core はアプリと同じタッチパッドを画面の端まで描きます。使うには RetroArch 自身の
  オーバーレイをオフにします（*Settings → On-Screen Display → On-Screen Overlay*）。*自動* では画面に
  触れると表示され、コントローラーのボタンが押されると隠れます。
- **映像。** core とアプリは Vulkan 1.3 で描画します（2022 年以降の多くのデバイス、Android 13 以降）。
  「Allow driver switching」（Settings → Drivers）がオンの間（デフォルト）、RetroArch は自分で `vulkan`
  ドライバーに切り替えます。古いデバイスは代わりに OpenGL ES を使います: Vulkan 1.3 がなければアプリは
  自分で切り替えます。RetroArch では映像ドライバーを `gl` にし、core オプションの Renderer を OpenGL に
  します。どちらのレンダラーも同じものを描きます。同じ GPU では、たいてい OpenGL ES のほうが遅いです。
- **クロック。** RetroArch のフレームループがゲームの時間を刻むので、ポーズ、早送り、スローモーションが
  使えます。
- **ステートセーブ**はゲームの 1 回の実行の中で、保存したのと同じ画面で使えます（[ステートセーブ](Save-States.md)）。
  巻き戻しと run-ahead はありません。リセット（Quick Menu → Restart）はゲームを再起動します。Vulkan でも
  OpenGL でも使えます。
- **ゲームの切り替え。** ゲームを閉じて（Quick Menu → Close Content）別のゲームを読み込めます。再起動は
  不要です。閉じたゲームはメモリのほぼすべてを返します。1-3 MB は RetroArch が終了するまで残ります。
  ES-DE から起動した場合、ゲームを閉じると RetroArch も終了します（Settings → User Interface →
  「Quit on Close Content」と同じ）。
- **遅延。** 1 フレームの先行処理: 筐体のドライバーと同じく、RetroArch がフレーム N を表示している間に
  ゲームはフレーム N+1 を計算します。`X2_PIPELINE=0` は同期して動きます（遅延が 1 フレーム減りますが、
  1 フレームの処理が 16.7 ms を超えるとフレームを落とします）。
- **リマップ。** RetroArch のリマップは FinalBurn Neo と同じように使えます: `remaps/FinalBurn Neo/FinalBurn Neo.rmp`
  を `remaps/Type X2/Type X2.rmp` にコピーすると（`input_libretro_device_p1/p2 = "1"` 付き）、1 つの
  配置を共有できます。ゲームごとのボタン配置: [操作](Controls.md)。
- **2 つのボタンの同時押し**（セービングアタック、投げ、KOF の AB / CD）。Android はアプリにコントローラーの
  イベントを 1 つずつ渡します。RetroArch のデフォルトの *Settings → Input → Input Block Timeout* が 0 だと、
  同じ瞬間に押した 2 つ目のボタンが 1-2 フレーム遅れて core に届きます: すると SSF4 は MP と MK を
  別々の 2 回の押下として受け取ります。2 ms に設定してください（`retroarch.cfg` の
  `input_block_timeout = "2"`）。スタンドアロンアプリはこの設定なしで両方を同時に読み取ります。

## ES-DE {#es-de}

1. `tools/es-de/android/es_systems.xml` の `<system>` ブロックを `ES-DE/custom_systems/es_systems.xml`
   にコピーします。
2. `es_find_rules.xml` を `ES-DE/custom_systems/` にコピーします。
3. 各 Type X2 のゲームで「Alternative emulator」を設定します。

このブロックは組み込みの Arcade システムを置き換えます。MAME / FBNeo のコマンドはそのまま残し、
「Type X2 recomp (Standalone)」と「Type X2 (RetroArch)」を追加します。MAME がデフォルトのままなので、
手順 3 が必要です。

## タイルベース GPU（Mali）向けの性能改善 {#performance-work-on-tile-based-gpus-mali}

各変更はテスト用タブレット Samsung Galaxy Tab A11（8 GB / 128 GB、Mali-G57 MC2。
[テスト機](Hardware.md#test-devices) を参照）で `X2_AB` を使って測定しました。ゲームはステージを
ランダムに選ぶので、`X2_AB` は同じセッションで両方の版を実行します。

| 変更 | 効果 |
|---|---|
| 1 フレームの先行処理（core） | 最大の改善: 重い場面の遅延フレームが 60 フレームあたり 37-59 から 7-9 に。 |
| アルファテストは必要なシェーダーバリアントだけに | early-Z を保つ: SSF4 の対戦が 1 フレームあたり GPU 15.0 → 11.6 ms。 |
| fp16 のピクセルシェーダー | 対戦で 2.5-4 %、軽い場面で約 10 %。 |
| S3TC なしでは不透明な DXT1 に RGB565 | アップロードのサイズとメモリが半分。 |
| `SetThreadPriority` を尊重 | HIGHEST / TIME_CRITICAL のゲストスレッドが大コアで動く。 |
| フレームごとの予算を超えたテクスチャのアップロードを遅延 | ロードの停止が減る。 |
| BGRA8 は入れ替えずにアップロードし、サンプリング時にスウィズル。元データからの `UpdateTexture` | BlazBlue の最悪の停止 約 430 → 約 230 ms。 |
| よく使うルーチンのネイティブ化（zlib、スプライト RLE、塗りつぶし） | ロードが短くなる。 |
| 生成コードの ThinLTO（`X2_GEN_LTO`、Android でオン） | ゲストの関数が生成ファイルをまたいでインライン化される。重いステージでの Climax のゲームスレッド: 1 フレームあたり 15.3-17.5 → 10.8-13.2 ms。SSF4 は約 1.5 ms 減。 |
| 間接呼び出しの呼び出し元ごとのキャッシュ（`X2_ICALL`）。インポートはコード表より先にディスパッチ | 仮想呼び出しと、毎秒約 100 万回のインポート呼び出し（Climax）から 27 MB の表の検索がなくなる: `x2_lookup` はゲームスレッドの 4.2 % → なし。 |

### 測定 {#measuring}

| スイッチ | 表示内容 |
|---|---|
| `X2_PACELOG=1` | 2 秒ごと: retro_run の間隔、最も遅いゲストのフレーム（「guest work max」）、最も遅いリプレイ。 |
| `X2_PROF=1` `X2_PROF_OUT=<file>` | 1 秒ごと、スレッドごとのサンプリングプロファイル。オフセットは `.sym` ファイルでシンボル化します。 |
| `X2_PROF_SLOW=<ms>` | `X2_PROF` と併用: `<ms>` より遅い各フレームでゲームスレッドが何をしていたか。 |
| `X2_GPUTIME=1` / `=2` | フレームごと / パスごとの GPU 時間。 |
| `X2_CSPROF=1` | ロックの競合。 |

測定はタブレットが起きていてロックが解除されている間だけにしてください: ロック中やスリープ中は
性能が落とされます。`dumpsys window | grep isKeyguardShowing` で確認できます。
