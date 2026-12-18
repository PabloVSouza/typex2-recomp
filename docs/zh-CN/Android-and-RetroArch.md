<!-- translated from docs/Android-and-RetroArch.md at 94cebc6 -->

# Android 与 RetroArch

> **本译文对应 2026-12-17 的英文版。** 本页可能不是最新版本，最准确、最新的信息请参阅[英文页面](../Android-and-RetroArch.md)。 <!-- i18n-notice -->

## 构建 {#building}

运行时需要 NDK；应用（即用 Tauri 构建的启动器）还需要 SDK、JDK 以及 Rust 的
`aarch64-linux-android` target。

```sh
git clone -b release-3.4.20 --depth 1 https://github.com/libsdl-org/SDL.git third_party/SDL
git clone -b n7.1.1 --depth 1 https://git.ffmpeg.org/ffmpeg.git third_party/ffmpeg   # movies (optional)
tools/android/build_ffmpeg.sh third_party/ffmpeg third_party/ffmpeg-android
cmake -S . -B build-android -G Ninja -DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK/build/cmake/android.toolchain.cmake \
      -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-33
cmake --build build-android --target x2app packs typex2_libretro
# the app: its game side comes from build-android/app (X2_APP_NATIVE to use another folder)
cd launcher && ANDROID_HOME=... NDK_HOME=$ANDROID_NDK npx tauri android build --apk --target aarch64 [--debug]
```

- **构建目标。**
  - `x2app`：应用的游戏端，不含游戏：`libmain.so`、`libSDL3.so` 以及 SDL 的 Java
    activity，位于 `build-android/app`。
  - `packs`：每款游戏一个游戏包，`build-android/packs/x2-<size>-<entry>.so`。
  - `typex2_libretro`：core。需要显式指定它：默认目标不会重新构建它。构建还会保留一个
    未剥离符号的 `typex2_libretro_android.so.sym`，供性能分析器使用。
- **Android 项目** 是 `launcher/src-tauri/gen/android`。Tauri 每次构建都会重写它的
  `app/build.gradle.kts`，所以应用自己的 Gradle 设置放在根目录的 `build.gradle.kts` 中。
- **调试版本** 是 `com.typex2.recomp.dev`，与正式版应用并存安装。设置了 `X2_KEYSTORE` 和
  `X2_KEYSTORE_PASSWORD` 时（CI），正式版本会被签名。

## 设备上的游戏 {#games-on-the-device}

- **文件夹。** 每款游戏放在自己的文件夹中，名为 `<Game>.x2`，例如
  `ROMs/arcade/The King of Fighters XIII.x2/game.exe`。
- **`x2.env`。** 游戏文件夹中的这个文件包含若干 `KEY=VALUE` 行。它们设置 `X2_*` 开关，
  例如手柄布局或 `X2_FPS=1`。应用根据每款游戏的设置写入它。
- **日志** 输出到 logcat，标签为 `x2`。

## 应用 {#the-app}

**Type X2**（`com.typex2.recomp`）是为 Android 构建的启动器。它不包含任何游戏代码：
每款游戏的代码以 **游戏包** 的形式提供，在电脑上构建。

<table>
  <tr>
    <td><img src="../images/android-library.jpg" width="400" alt="Android 应用的游戏库"></td>
    <td><img src="../images/android-game.jpg" width="400" alt="Android 应用中的游戏页面"></td>
  </tr>
  <tr>
    <td><img src="../images/android-settings.jpg" width="400" alt="显示设置：FPS 计数器、渲染倍数、触控手柄和触屏按钮"></td>
    <td><img src="../images/android-controls.jpg" width="400" alt="按键设置：布局预设以及每个按键的分配"></td>
  </tr>
</table>

1. **安装应用**：从发布页面下载（`typex2-android.apk`）。首次启动时，允许“所有文件
   访问权限”：应用需要读取 ROMs 文件夹，并写入每款游戏的 `x2.env`。如果你之前装的是
   0.2.0 之前的 Type X2 应用，请先卸载它：新应用使用正式版密钥签名，Android 不会在旧
   应用之上安装它（存档和设置都在游戏文件夹中）。
2. **在电脑上制作游戏包**：在启动器中，导出 → **Android 应用的游戏包**，选择你拥有的
   游戏。
3. **发送游戏包：** 导出 → 最近导出 → **发送到设备**，设备需已连接（开启 USB 调试）。
   也可以自己把 `x2-*.so` 文件复制到设备内部存储的 `TypeX2/packs` 中。
4. **打开应用。** 它会安装游戏包，在 ES-DE 的 ROMs 文件夹（`ROMs/arcade`，或 ES-DE
   自己的 ROM 目录设置）中找到游戏并列出它们。暂时无法游玩的游戏也会列出，标为
   *暂不支持*。

- **游戏页面：** 开始游戏、FPS 计数器、渲染倍数、屏幕触控手柄（自动、始终、从不）、手柄
  布局以及额外的 `X2_*` 开关。这些设置写入游戏的 `x2.env`。
- **从 ES-DE 启动** 时游戏会直接开始，使用相同的设置：ES-DE 启动应用的游戏 activity
  （`es_find_rules.xml`）。
- **游戏如何运行：** 在自己的进程中、在 SDL 的 activity 里运行。`libmain` 根据可执行
  文件识别游戏，并从应用的私有存储中加载其游戏包，这是 Android 除 APK 之外唯一允许
  加载代码的位置。
- **更新游戏**：运行时修复之后，只需发送新的游戏包，无需重新安装应用。

## RetroArch core {#the-retroarch-core}

1. 把 `typex2_libretro_android.so` 复制到共享存储上的 `RetroArch/downloads/`，或者让
   启动器来做：导出 → 最近导出 → **发送到设备**，设备需已连接（开启 USB 调试）。
2. 在 RetroArch 中：*Load Core → Install or Restore a Core*，然后选择该文件。Android
   只从 RetroArch 自己的数据文件夹加载 core。

设置与限制：
- **设置** 位于 *Quick Menu → Core Options*，内容与应用游戏页面上提供的相同：渲染器、
  渲染倍数、FPS 计数器、按键布局（游戏默认或 8 键摇杆）、屏幕触控手柄、触屏按钮（本
  项目的布局、Neo Geo 或逐个按钮自定义）以及日志详细程度。每款游戏保留自己的设置：
  core 会把每次更改保存到 `<saves>/typex2/<game>.opt`，并在游戏启动时加载（从未更改
  过的游戏则使用默认值），因此不需要使用 RetroArch 的 "Save Game Options"。core 不读取
  应用的设置：在 `x2.env` 中，只有调试开关仍然有效。渲染器、渲染倍数和日志详细程度在
  下次启动时生效；其余立即生效。需要 RetroArch 1.15 或更高版本（更早的版本对所有游戏
  只保留一份设置）。
- **触控手柄。** core 绘制与应用相同的触控手柄，一直延伸到屏幕边缘。要使用它，请关闭
  RetroArch 自己的 overlay（*Settings → On-Screen Display → On-Screen Overlay*）。设为
  *Automatic* 时，触摸屏幕后显示，按下手柄按键时隐藏。
- **视频。** core 和应用使用 Vulkan 1.3 渲染（2022 年以后的大多数设备，Android 13 或
  更高版本）。在 "Allow driver switching"（Settings → Drivers）开启时（默认开启），
  RetroArch 会自行切换到它的 `vulkan` 驱动。较老的设备改用 OpenGL ES：缺少 Vulkan 1.3
  时应用会自行切换；在 RetroArch 中，请把视频驱动设为 `gl`，并把 core 选项 Renderer
  设为 OpenGL。两种渲染器绘制的内容相同；在同一 GPU 上 OpenGL ES 通常更慢。
- **时钟。** 由 RetroArch 的帧循环驱动游戏时钟，因此暂停、快进和慢动作都可用。
- **即时存档** 在一次游戏运行中、在保存时所在的画面上可用（[即时存档](Save-States.md)）。
  不支持倒带和 run-ahead。重置（Quick Menu → Restart）会重新启动游戏，Vulkan 和
  OpenGL 下都可以。
- **切换游戏。** 关闭一款游戏（Quick Menu → Close Content）再加载另一款，无需重启。
  关闭的游戏会归还几乎所有内存；有 1-3 MB 会保留到 RetroArch 退出。从 ES-DE 启动时，
  游戏关闭后 RetroArch 会退出（与 Settings → User Interface → "Quit on Close Content"
  的效果相同）。
- **延迟。** 有一帧在途：RetroArch 显示第 N 帧时，游戏计算第 N+1 帧，与机台驱动程序
  的做法相同。`X2_PIPELINE=0` 以锁步方式运行（延迟少一帧，但当一帧的工作超过 16.7 ms
  时会掉帧）。
- **重映射。** RetroArch 的重映射与 FinalBurn Neo 的用法相同：把
  `remaps/FinalBurn Neo/FinalBurn Neo.rmp` 复制为 `remaps/Type X2/Type X2.rmp`
  （并设置 `input_libretro_device_p1/p2 = "1"`），即可共用一套布局。每款游戏的按键
  布局：[操作](Controls.md)。
- **同时按两个键**（Focus Attack、投技、KOF 的 AB / CD）。Android 每次只向应用传递一个
  手柄事件，而 RetroArch 的 *Settings → Input → Input Block Timeout* 默认值为 0 时，
  同一瞬间按下的第二个按键会晚一两帧才到达 core：SSF4 于是把 MP 和 MK 视为两次分开
  的按键。请把它设为 2 ms（`retroarch.cfg` 中的 `input_block_timeout = "2"`）。独立应用
  不需要这项设置也能同时读取两个按键。

## ES-DE {#es-de}

1. 把 `tools/es-de/android/es_systems.xml` 中的 `<system>` 块复制到
   `ES-DE/custom_systems/es_systems.xml`。
2. 把 `es_find_rules.xml` 复制到 `ES-DE/custom_systems/`。
3. 对每款 Type X2 游戏设置 "Alternative emulator"。

这个块会替换内置的 Arcade 系统。它保留 MAME / FBNeo 的命令，并添加
"Type X2 recomp (Standalone)" 和 "Type X2 (RetroArch)"。MAME 仍是默认选项，所以需要
第 3 步。

## 针对分块渲染 GPU（Mali）的性能优化 {#performance-work-on-tile-based-gpus-mali}

每项改动都在测试平板 Samsung Galaxy Tab A11（8 GB / 128 GB，Mali-G57 MC2；参见
[测试设备](Hardware.md#test-devices)）上用 `X2_AB` 测量过，它在同一次会话中运行两个
变体，因为游戏会随机选择场地。

| 改动 | 效果 |
|---|---|
| 一帧在途（core） | 收益最大：重场景中的延迟帧从每 60 帧 37-59 帧降到 7-9 帧。 |
| 只在需要的 shader 变体中做 alpha test | 保留 early-Z：SSF4 对战中每帧 GPU 时间 15.0 → 11.6 ms。 |
| fp16 像素 shader | 对战中 2.5-4 %，轻场景中约 10 %。 |
| 没有 S3TC 时，不透明 DXT1 使用 RGB565 | 上传大小和内存减半。 |
| 遵循 `SetThreadPriority` | HIGHEST / TIME_CRITICAL 的客体线程在大核上运行。 |
| 超出每帧预算的纹理上传延后进行 | 加载停顿更少。 |
| BGRA8 不交换通道直接上传，采样时再 swizzle；`UpdateTexture` 直接从源数据上传 | BlazBlue 最严重的停顿约 430 → 约 230 ms。 |
| 热点例程改为原生实现（zlib、精灵 RLE、填充） | 加载更短。 |
| 生成代码使用 ThinLTO（`X2_GEN_LTO`，Android 上开启） | 客体函数可以跨生成文件内联。Climax 在重场地上的游戏线程：每帧 15.3-17.5 → 10.8-13.2 ms；SSF4 约少 1.5 ms。 |
| 间接调用的逐调用点缓存（`X2_ICALL`）；导入函数在代码表之前分派 | 去掉了虚函数调用和每秒约一百万次导入调用（Climax）中对 27 MB 表的查找：`x2_lookup` 占游戏线程的 4.2 % → 消失。 |

### 测量 {#measuring}

| 开关 | 显示内容 |
|---|---|
| `X2_PACELOG=1` | 每 2 s：retro_run 的间隔、最慢的客体帧（"guest work max"）、最慢的重放。 |
| `X2_PROF=1` `X2_PROF_OUT=<file>` | 每秒、每个线程的采样性能分析。用 `.sym` 文件对偏移量进行符号化。 |
| `X2_PROF_SLOW=<ms>` | 与 `X2_PROF` 一起使用：游戏线程在每一个慢于 `<ms>` 的帧中做了什么。 |
| `X2_GPUTIME=1` / `=2` | 每帧 / 每个 pass 的 GPU 时间。 |
| `X2_CSPROF=1` | 锁竞争。 |

只在平板处于唤醒且解锁状态时测量：锁屏或休眠时它会降频。用
`dumpsys window | grep isKeyguardShowing` 检查。
