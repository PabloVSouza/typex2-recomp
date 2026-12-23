<!-- translated from docs/Progress-Log.md at 0066c46 -->

# 进度日志

> **本译文对应 2026-12-19 的英文版。** 本页可能不是最新版本，最准确、最新的信息请参阅[英文页面](../Progress-Log.md)。 <!-- i18n-notice -->

里程碑，按从新到旧排列。详细内容见 `git log`。

## 2026-12-19：Discord Rich Presence {#2026-12-19-discord-rich-presence}

- 桌面播放器通过 Discord 应用的本地 IPC（Unix 套接字，Windows 上为命名管道）在玩家的 Discord 个人资料中显示游戏和游玩时间，用 C 在独立线程中实现（`runtime/src/discord.c`），而不是使用 Discord 的专有 SDK。每个游戏的描述符现在带有标题（`X2GameTables.title`，来自 `runtime/CMakeLists.txt` 中的标签链）。用 `X2_DISCORD=0` 或启动器的 设置 → 常规 关闭。

## 2026-12-19：无需 fork 即支持机台与街机编码器 {#2026-12-19-cabinets-and-arcade-encoders-without-a-fork}

- 有一个 fork 为了适配自己的摇杆改了输入代码；现在不改代码，按键映射就能适配任何机台：`X2_PAD` 接受投币（`k`）和开始（`s`）作为目标，可以映射 back、start、misc 和四个背键，并把 SDL 没有手柄映射的控制器的按键称为 `b0`-`b31`。这样的控制器以普通摇杆打开（帽子开关或前几个轴作为摇杆）；有映射的手柄的原始按键只有在 `X2_PAD` 点名时才算，而且只在 SDL 没有为同一次按下报告手柄按键时才算。
- 在 RetroArch core 中，Select 和 Start 跟随同一映射中的 `back` 和 `start`。启动器的布局编辑器新增了投币和开始两行，并能通过分配读取原始按键。

## 2026-12-18：自研 GLSL → SPIR-V 编译器；构建中不再有 C++ {#2026-12-18-our-own-glsl-spir-v-compiler-no-c-left-in-the-build}

- `gfx/glsl_spv.c`（约 2,700 行 C）在 Vulkan 后端取代 glslang：为我们的翻译器和后端自身着色器所用的 GLSL 子集（std140 / std430 块、push constant、包括阴影采样器在内的采样器、结构化控制流、在调用处内联的用户函数、常量折叠）提供预处理器、解析器和 SPIR-V 1.3 生成器。构建不再编译我们自己的任何 C++：根项目只有 C，Android core 也不再链接 libc++（SDL 在 Android 上仍会编译它自己的少量 C++ 文件）。
- 已离线与 glslang 对照：从 14 款游戏导出的所有着色器（加上后端的 DXT 和叠加层着色器），在所有 define 组合下，共 3,143 个模块：全部通过 `spirv-val --target-env vulkan1.1`，运算数量也与 glslang（内联其输出后）一致，只有用于无副作用 `?:` 的 select 例外。在 mediump 变体的每个算术运算上，RelaxedPrecision 修饰都与 glslang 一致。
- 在平板（Vulkan）上：KOF XII、XIII、XIII Climax、BlazBlue CS、KOF MI RA 和 KOF 2002 UM 运行演示模式时没有任何编译失败；KOF MI RA 的影片与 GL 渲染器一致。SPIR-V 缓存改为 `vk-spv.pack`（旧的 glslang 缓存会在加载时删除）。

## 2026-12-18：用 Rust 重写的重编译器 {#2026-12-18-the-recompiler-in-rust}

- `x2recomp`（2,300 行 C++）和 C++ 工具（`arc`、`kofarc`、`lifttest`）现在都是 Rust，位于仓库顶层的同一个 Cargo 工作区中（启动器仍是单独的 Cargo 项目）。项目的语言是 C（运行时）和 Rust（重编译器、工具、启动器后端），再加上启动器前端的 TypeScript。为 Vulkan 链接进运行时的 glslang 是唯一剩下的 C++，而且它来自第三方。
- 逐行移植：Capstone 通过其原始 C API 使用（`capstone-sys`，从源码编译随附的 Capstone 5.0.6），相同的映射和集合、相同的顺序、相同的格式字符串。已与链接同一 Capstone 的 C++ 构建对照：全部 13 个游戏和启动器可执行文件生成的 `gen/` 输出逐字节相同（使用 `--no-natives` 和 `--entry` 时也一样），lifter 测试生成器写出相同的 `tests.c` 文件，`lifttest` 在 SSF4 AE 的 2,362 个测试中、相同的随机输入下输出相同的结果（`std::mt19937` 也已移植）。之前用 Homebrew 的 Capstone 5.0.9 构建生成的 `gen/` 文件夹也相同。
- `kofarc` 仍通过运行时的 `txac.c` 解密 TXAC，并自行查找密钥（在 MSVC 下不用 `dirent.h`）；`arc` 用 `flate2` 解压。CMake 为每个程序调用 cargo，并把它复制到原来的路径（`build/recompiler/x2recomp`、`build/tools/arc` 等），因此套件、CI 和文档的路径都不变；`X2_FETCH_CAPSTONE` 和 Capstone 软件包已不再需要。

## 2026-12-17：默认使用家用机手柄布局 {#2026-12-17-console-controller-layouts-by-default}

- 每个游戏的默认手柄布局（`padmap.c`、启动器的 `controls.ts`）现在采用其 PS3 / Xbox 360 版本的布局，依据家用机说明书和攻略：所有 KOF 都按 KOF XII / XIII（A C 在方块 三角，B D 在叉 圆，L1 A+C，L2 B+D，R1 A+B，R2 C+D）；BlazBlue CT / CS、Chaos Breaker 和 Samurai Shodown EoD 使用 BlazBlue CS 的 PS3 面键（A B C D 在方块 三角 圆 叉）；Persona 4 Arena 使用它自己的布局（A B C D 在方块 叉 三角 圆）。SSF4 AE 的默认布局本来就是 PS3 的。
- 没有在任何家用机上找到的：Samurai Shodown Sen 和 Dark Awake（Chaos Breaker 的 PS3 移植版）的完整按键表，KOF '98 UM 和 2002 UM 的肩键；这些游戏沿用其系列的布局。

## 2026-12-14：Chaos Breaker 的 MIDI 音乐（DirectMusic） {#2026-12-14-chaos-breakers-midi-music-directmusic}

- Chaos Breaker 通过 DirectMusic 8 播放它的 38 首 BGM（`sound/midi/NN.mid`）；`CoCreateInstance(CLSID_DirectMusic)` 原先失败，所以除了音效之外游戏没有声音（在 [#12](https://github.com/PabloVSouza/typex2-recomp/issues/12) 中报告）。
- 从游戏代码中读出的用法：`IDirectMusic8`（`SetDirectSound`、`GetDefaultPort`、`Activate`、`EnumPort`）、performance（`InitAudio`、`PlaySegmentEx`、`StopEx`、`CloseDown`、用于音量和淡入淡出的 `GUID_PerfMasterVolume`）、loader（从内存 `GetObject`）和 segment（`SetRepeats`、整段循环）。每次切换曲目都会把这些全部拆掉再重建。
- `hle/dmusic.c` 用基于 TinySoundFont（MIT，`tsf.h` / `tml.h`）的音序器实现这些对象，由 `x2_dsound_mix` 混音，因此音乐跟随音频时钟。SoundFont 是 GeneralUser GS 2.0.3，用 `.incbin`（`x2/embed.h`）嵌入游戏库中，由新的 `X2GameTables` 字段指向；CMake 和启动器从项目的 release 资源下载它并校验 SHA-256。
- 用新的 `X2_AUDIO_DUMP` WAV 转储测量音量：在 0 dB 时，attract 音乐峰值达到 +5 dBFS，比对战音效高约 10 dB；合成器现在以 -12 dB 渲染（音乐约 -21 dB RMS，在游戏默认主音量 -3.7 dB 下峰值 -6 到 -10 dBFS）。

## 2026-12-11：数据文件夹可以移动；桌面 RetroArch 核心支持 Vulkan {#2026-12-11-the-data-folder-can-move-vulkan-in-the-desktop-retroarch-core}

- **关于 → 数据文件夹 → 更改…**（[#15](https://github.com/PabloVSouza/typex2-recomp/issues/15)：设置和构建与游戏放在同一个驱动器上，重装系统后仍保留）：
  - `datadir.rs` 确定文件夹：先 `X2_DATA`，再看应用旁边的 `portable.txt`（Windows：启动器所在文件夹；Linux：AppImage 所在文件夹），使用那里的 `data/`，再看默认文件夹中 `data-folder.txt` 里的路径，最后是默认位置。`x2-player` 的 `data_dir()` 遵循同样的顺序。
  - 更改时只移动启动器自己的项目（在 Linux 上 web view 的存储与默认文件夹共用），跨驱动器时复制并保留 LLVM 的符号链接，删除 `work/build`（CMake 缓存记着自己的路径），然后重启应用。如果目标已有 `config.json`，则直接采用，不移动任何东西。
  - 单元测试：移动、拒绝（外来文件、当前文件夹内的文件夹）、采用、移回。在临时 HOME 下，播放器通过 `data-folder.txt` 找到了库及其设置，文件夹不存在时回退到默认位置。
- **桌面 RetroArch 核心支持 Vulkan**（Linux、Windows；迈向 Raspberry Pi 核心的一步）：
  - 核心的 Vulkan 路径（RetroArch 的协商接口，在其设备上运行 `gfx_vk.c`）原先因构建选择只用于 Android。现在也为 Linux 和 Windows 构建（`X2_CORE_VULKAN`，默认开启）。
  - `gfx/vk_api.h`：开启 `X2_VK_LOAD` 时，核心以 `VK_NO_PROTOTYPES` 编译，它调用的全部 89 个入口点都从 RetroArch 的 `vkGetInstanceProcAddr` 获取（在创建设备时，以及新库实例的 `context_reset` 中再次获取）。不链接任何 Vulkan 库，所以在没有 Vulkan 驱动的地方核心也能加载。头文件：系统的，否则下载 Vulkan-Headers。
  - Linux 核心静态链接 libstdc++（glslang 是 C++），以便在较旧的发行版上加载。
  - 在这里交叉编译了 Windows 版：DLL 不导入任何 Vulkan 或 C++ 运行时 DLL，只导出 `retro_*`。macOS 和 Android 核心照常构建。尚未在 Linux 或 Windows 的 RetroArch 中运行。

## 2026-12-11：游戏不经启动器即可启动；根据游戏代码回答了两份报告 {#2026-12-11-games-start-without-the-launcher-two-reports-answered-from-the-games-code}

- **`x2-player "<游戏文件夹>"`**（[#15](https://github.com/PabloVSouza/typex2-recomp/issues/15)，一台街机机台）：
  - 不带 `--game-lib` 时，播放器读取文件夹中的 `game.exe`（基址、大小、入口），依次打开启动器 `work/games/*/lib/` 中的库直到有一个匹配，并应用那里该游戏的 `x2.env`。该文件中的行不会覆盖已经设置的变量。
  - 启动器在每次设置更改时写入该文件，对旧设置则在启动时写入。它就是 Android 的 `x2.env` 加上 `X2_FULLSCREEN`。
  - 已在 KOF '98 UM 上用构建到临时数据文件夹中的库测试。
- **关于 → 添加到 PATH**（`player_path.rs`）：
  - macOS / Linux：`~/.local/bin` 中一个带标记的脚本，在 macOS 上再加一行带标记的 `~/.zprofile`。
  - AppImage：脚本用 `--x2-player` 运行 AppImage，启动器 exec 它自己的播放器。
  - Windows：通过 PowerShell 把套件的 `bin` 加入用户的 Path。
  - 一个使用临时 HOME 的单元测试覆盖了脚本、profile 行以及不动外来文件。
- **KOF XII 的 DIFFICULTY 生效了**（[#17](https://github.com/PabloVSouza/typex2-recomp/issues/17)）：
  - 它位于 0x6e7458 处的一个设置单例中（+8：0 EASY、1 NORMAL、2 HARD）。这个地址是通过比较有无保存设置的启动的内存转储得到的。
  - 街机代码把 CPU 等级设为 `0.1 × (关卡 − 1) + 0.5 × 难度`，限制在 0..1。在 EASY 下追踪的一场对战读到的是 0.0。
  - 该设置在 SAVE & EXIT 后保留。在“versus”模式中游戏改读 +0x24。
- **Samurai Shodown EoD 的血**（[#16](https://github.com/PabloVSouza/typex2-recomp/issues/16)）：只有当 `sv/CONFIG.BIN` 已加载时（0x18aa9b0 处的标志，由 0x41e0b8 处的加载器设置），GAME SETTING 才会选择带 BLOOD 的菜单。全新安装在第一次 SAVE & EXIT 之后才显示它。BLOOD ON 时对战会画出血。

## 2026-12-08：KOF MI RA 的打击音效 {#2026-12-08-kof-mi-ras-hit-sounds}

- **一次性缓冲区在播放到末尾时回绕。** 报告为“部分打击音效没有声音”（[#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)）。游戏把每个声音复制到一个池中，之后只用 `Play` 再次播放这些副本（一场对战中只有 6 次 `SetCurrentPosition` 调用）。`advance`（`dsound.c`）让播放到末尾的非循环缓冲区的光标停在末尾，所以在一场脚本对战中 133 次播放里有 70 次从末尾开始并立即停止。DirectSound（以及 Wine）会把光标放回 0：这里也这样做了；找回打击音后，对战音频平均响 3.8 dB。

## 2026-12-07：一个键盘上两名玩家 {#2026-12-07-two-players-on-one-keyboard}

- **按键即手柄。** 独立播放器的键盘原本是固定的（方向键和 Z X C V 给玩家 1，玩家 2 只有开始和投币）。现在每个玩家的按键代表一个手柄：方向、开始、投币和手柄的十个按钮，按下的是游戏手柄布局所指定的东西，所以每个游戏都有自己的按钮，自定义的 `X2_PAD` 也适用于按键。按键按位置命名，与浏览器的命名方式相同（KeyboardEvent.code），因此启动器的键盘部分在按下时捕获它们，并把与默认不同的部分保存为 `X2_KEYS`（`keymap_init`，`platform_sdl.c`）。

## 2026-12-07：每个游戏的分辨率、宽高比和显示模式 {#2026-12-07-resolution-aspect-ratio-and-display-mode-for-every-game}

- **SD 模式。** 有人要求在 CRT 上使用 4:3（[#15](https://github.com/PabloVSouza/typex2-recomp/issues/15)）：KOF XII 根据 I/O 板信息中的一个字节（`0x6da3c4`）选择 1280×720 或 640×480，与切换 Samurai Shodown EoD 的是同一个功能列表顺序。`X2_HD=0` 现在适用于每个游戏；在全部 14 个游戏上运行后，SSF4 AE、两款 BlazBlue、KOF XII 和 Persona 4 Arena 也得到 640×480。SSF4 AE 和 BlazBlue CT 排出 4:3 画面（BlazBlue 裁掉美术图的两侧）；KOF XII 在黑边之间画出 16:9 画面，BlazBlue CS 和 Persona 4 Arena 画出 5:3 画面（与它们的 1280×768 一样）。`x2_picture_height`（`boot.c`）把这一带给每个前端，推广了 KOF XIII Climax 的裁切。
- **宽高比和显示模式。** `X2_ASPECT`（拉伸、4:3、16:9）在三个渲染器共用的 `gfx_present_fit` 中；`X2_DISPLAY_MODE` 在全屏时切换显示器的模式。启动器显示每个游戏的分辨率（`games.rs`），RetroArch 核心有一个分辨率选项。

## 2026-12-06：启动器读取游戏输出，不论其编码 {#2026-12-06-the-launcher-reads-game-output-whatever-its-encoding}

- **从启动器启动的游戏会卡住**，一旦它们打印出非 UTF-8 的行：启动器用 Rust 的 `lines()` 读取其输出，遇到无效 UTF-8 会失败，而 `map_while(Ok)` 结束了读取器。此后没有任何东西排空管道，游戏在之后的写入上阻塞。KOF '98 UM 在成员选择时打印 Shift-JIS，并在测试菜单的 SAVE&EXIT 处卡住（[#14](https://github.com/PabloVSouza/typex2-recomp/issues/14)）；从 shell 启动则从不出现。`output_lines`（`lib.rs`）改为替换无效字节，对游戏和构建工具都是如此。

## 2026-12-06：Gouketsuji 的流式音频 {#2026-12-06-gouketsujis-streamed-sound}

- **大小不是整帧的 DirectSound 缓冲区** 作为字节环播放：Gouketsuji 把 22050 字节的块流式写入 56447 字节的 16 位立体声缓冲区，偏移量对大小取模，因此每次回绕都会移动帧的起点（这里移动 3 字节）。混音器跟踪这个相位，并跨缓冲区末尾读取帧；按帧对齐读取会让音乐在第一次回绕后变成噪音（[#13](https://github.com/PabloVSouza/typex2-recomp/issues/13)）。整帧的缓冲区（其他所有游戏）读取方式与以前完全相同。

## 2026-12-05：体积纹理 {#2026-12-05-volume-textures}

- **体积（3D）纹理** 在全部三个渲染器中实现（GL `GL_TEXTURE_3D`、Metal `MTLTextureType3D`、Vulkan 3D 图像），还有 D3D9 / D3D8 的 `CreateVolumeTexture`（LockBox、UnlockBox、GetLevelDesc）和 D3DX 的 `D3DXCreateVolumeTextureFromFileInMemoryEx`。上传时把第 l 级的第 z 片寻址为 `z << 4 | l`，与立方体面相同；前端把体积纹理转换为 BGRA8（或保留 RGBA16F / RGBA32F），所以渲染器不需要处理压缩或 16 位的 3D 格式。Persona 4 Arena 在某些舞台加载一个（128×128×8 DXT1），没有它就会在那里崩溃（[#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)）。

## 2026-12-02：每个游戏都在 macOS 和 Android 上手动测试过 {#2026-12-02-every-game-tested-by-hand-on-macos-and-android}

- 维护者在 macOS 和 Android 应用中玩了每个支持的游戏，Samurai Shodown: Edge of Destiny（进行中）除外；文档去掉了“脚本”和“尚未手动游玩”的说明。RetroArch 的状态不变。

## 2026-12-01：Persona 4 The Ultimate in Mayonaka Arena；XACT 3 {#2026-12-01-persona-4-the-ultimate-in-mayonaka-arena-xact-3}

- **XACT 3**（`hle/xact.c`）：Persona 4 Arena 的声音引擎，通过 COM 创建。它读取全局设置（类别、变量）、声音库（简单和复杂的 cue、sound、track、play-wave 事件、wave 和 sound 变体）以及内存中的 wave 库（MS ADPCM 和 PCM），并把 cue 的声部混入 DirectSound 输出。布局遵循 FAudio 的 FACT。尚未实现：RPC 曲线、DSP、过渡、音量 / 音高事件、通知、流式库。
- **Persona 4 Arena** 通过了它的声音初始化和 NESiCAxLive 启动，并离线播放 attract 模式（“NESiCA can't be used”）：它的 libnesys 先读取每个回复中的状态（1 = 正常：hello、全局 IP、网络设置），把 `card_id` 键当作卡片（这会引向 MSXML 4），并在 hello 之后等待卡片状态，即请求 0x2，用回复 0x106（无卡）应答。投币和开始可用，再回答两个请求之后会显示角色选择（阵容、简介、计时器）：游戏开始（0x4，回复 0x110）和收入日志（0x1d，回复 0x124，回显请求的前 8 字节）；它的场景会等待 NESiCA 任务队列清空。`CreateFontA` 会创建真正的字体（原先是一个替代句柄，使 `GetGlyphOutline` 没有字体，游戏出现 `bad_alloc`）。
- **对战：** 角色脚本是 TXAC 加密的，而这份转储没有 `TypeXmulti/txac` 密钥（KOF XIII Climax 的密钥打不开它们）。TeknoParrot / OpenParrot 和 windowsarcadeloader 在其源码中带有每个游戏的服务密钥；本项目不保存任何密钥（维护者的决定）：启动器下载固定提交的 OpenParrot 源码，校验密钥的 SHA-256，并把它写入游戏文件夹（`keys.rs`）。有了它，对战连同 HUD、解说和声音（最多 8 个 XACT 声部）一起运行。它的面板与 BlazBlue 相同（A B C D 在 SHOT1-4）；Metal 和 GL 绘制的角色选择一致。

## 2026-11-30：Chaos Breaker {#2026-11-30-chaos-breaker}

- **Chaos Breaker**（Type X，2004，`chaosbreaker`），第一款使用 Taito 自家引擎的游戏，在 macOS 上运行：attract 模式、投币 / 开始、How to Play、角色和顺序选择、输入正常的对战、测试菜单；Metal 和 GL 画出相同的帧。它需要两个 Win32 调用（`SystemParametersInfoA` 的工作区、`SearchPathA`）；Direct3D 8 与 KOF MI Regulation A 一样运行在 D3D9 之上，I/O 板是 COM2 上的 JVS。
- 它的面板与 BlazBlue 相同（A B C D 在 SHOT1-4），所以它在 `padmap.c`、核心的摇杆预设和启动器的布局中加入了该系列。今天早些时候加入的 KOF '98 UM FE 之前缺失于核心的 KOF 摇杆预设中。

## 2026-11-30：The King of Fighters '98 Ultimate Match Final Edition；D3DX 中的 BMP 文件 {#2026-11-30-the-king-of-fighters-98-ultimate-match-final-edition-bmp-files-in-d3dx}

- **KOF '98 UM Final Edition**（NESiCAxLive，`kof98umfe`）可以运行：在 macOS 上（Metal 和 GL）的 attract 模式、测试菜单、NESiCA 提示、模式 / 成员 / 顺序选择和对战，以及 Android 应用中 60 fps 的脚本对战（Vulkan，每帧约 3 ms 游戏工作）。它的构造与 KOF 2002 UM 相同，不需要新的 I/O：用于操作的 FAST I/O 板（`iDmacDrv32.dll`）、COM2 上的 NESiCA 读卡器、nesys 管道客户端。它的日文文本需要代码页 932，与其他 NESiCAxLive 游戏一样。
- **D3DX 中的 BMP 文件**（`image.c`：未压缩的 8、24 和 32 位）。attract 模式大约在两分半后因一次通过地址 0x410 的调用而崩溃：游戏用 `D3DXCreateTextureFromFileExA` 从 24 位 BMP 加载其标志画面，并把每个结果不加检查地加入一个列表，取自一个未初始化的变量。失败的加载在那里留下了一个过期指针，即游戏稍后再次释放的一个调色板纹理。KOF 2002 UM 加载同样的文件，在 attract 模式中也有同样的崩溃（现已修复）；KOF MI Regulation A 是另一款使用 BMP 文件名的游戏，它自己加载这些文件（帧不变）。
- 顺便发现：除非设置 `X2_SHOT_EXIT=1`，`X2_SHOT` 在最后一帧之后会让游戏继续运行，而被 SIGTERM 停止的运行会记录 `ExitProcess(0)`；两者都不是游戏退出。

## 2026-11-26：空纹理槽读出透明黑色（BlazBlue CT 的 Bang 舞台） {#2026-11-26-empty-texture-slots-read-transparent-black-blazblue-cts-bang-stage}

- **Bang 舞台上的黑色形状**（issue #7）：神殿、前景的柱子和锁链以及齿轮在每个渲染器上都显示为黑色剪影。它们的像素着色器在采样器 0 中采样一个叠加层（第二组纹理坐标），在采样器 1 中采样漫反射纹理，只在叠加层 alpha 大于 0 的地方使用叠加层。游戏在这些网格上让采样器 0 为空；我们为空槽准备的占位纹理是不透明黑色，于是叠加层把颜色乘成了黑色。占位纹理现在在 GL、Metal 和 Vulkan 中都是 (0, 0, 0, 0)，这显然就是机台返回的值。每个游戏的 attract 模式截图除了运行间的时序差异外没有变化（旧版本重新构建后与自身的差异也同样大）。
- `X2_DRAWLOG_PX=x,y` 选择 GL 绘制日志在每次绘制后报告的像素。

## 2026-11-26：线程运行前就有线程 id；核心在自己的线程上回放（Gouketsuji 在 RetroArch 中 60 fps） {#2026-11-26-thread-ids-before-the-thread-runs-the-core-replays-on-its-own-thread-gouketsuji-60-fps-in-retroarch}

- **KOF 2002 UM 的启动卡死** 出现在服务器认证时（约每 8 次启动 1 次）：libnesys 用 `_beginthreadex(..., &entry->id)` 启动其管道线程，每个线程通过 `GetCurrentThreadId` 在该表中查找自己。`CreateThread` 在启动线程之后才写入 `*lpThreadId`，所以先运行的线程找不到自己而退出。`CreateThread` 和 HLE 的 `_beginthreadex` 现在以挂起状态创建线程，写入 id，然后恢复它。16 次启动全部通过；检查了每个游戏的 attract 模式。
- **Gouketsuji 在 RetroArch 中：60 fps**（对战中原来约 46）。三个限制叠加在一起：
  - **在 `retro_run` 中回放。** 核心在 RetroArch 的线程上回放游戏的帧，与 `video_cb` 中的 vsync 等待和音频同步串行（4-6 ms 回放 + 4-8 + 4-6 ms）。Vulkan 核心现在在自己的线程上回放（`X2_REPLAY_THREAD=0` 恢复旧方式）；`retro_run` 每次调用取一帧回放好的帧，并在与回放共享的锁下把它复制出来。途中有两个陷阱：客体的时钟统计的是回放的帧，而线程会一次回放完，所以客体以两倍速度运行（现在统计交给前端的帧，`gfx_clock_count_shown`）；一次取走所有回放的帧，或在 `gfx_vk_run_frames` 回放两帧时每次调用只计一帧，都会丢掉一帧的领先而回到同步步进（30 fps）。
  - **GPU。** 每帧约 146 次渲染目标切换（精灵以游戏分辨率在 2048x1024 的目标中构建，再复制到后备缓冲区）：2x 时 GPU 15 ms，加上 RetroArch 自己的绘制就太多了。这里 2x 不增加细节，所以这款游戏的后备缓冲区默认为 1x（7-11 ms）。缩小渲染区域让 Mali 上的后备缓冲区 pass 从 6.2 降到 3.8 ms，但 2048x1024 的没有降（未继续）。
  - **游戏的帧限制器**（上一帧之后 15.78 ms）与 RetroArch 的时钟相互干扰：在核心中关闭（`X2_LIMITER=1` 保留它）；开着它时，即使有回放线程，对战每帧也要 18-24 ms。
  - RetroArch 中的 SSF4：有无该线程时迟到帧的比例相同（各运行两次）；在平板上检查了重置、关闭和切换游戏。

## 2026-11-26：0.7.0；NESiCAxLive 游戏的 Shift-JIS {#2026-11-26-070-shift-jis-for-the-nesicaxlive-games}

- **代码页 932** 用于 KOF 2002 UM 和 Gouketsuji（`cp932.c`，一张从主机 iconv 一次性生成的表）：`GetACP`、`GetCPInfo`、`IsDBCSLeadByte`、两个方向的转换、`GetGlyphOutlineA` 以及 D3DX 的 `DrawTextA` 和字体名。KOF 2002 UM 的启动画面显示正确；它显示 NESiCA 的独占控制失败，因为客户端报告没有卡片（卡片 id 会引向 MSXML 4）。
- **Android 上的 Black 字重**：Gouketsuji 要求字重 900；为它合成的粗体把笔画加粗 em / 9（原来是 em / 14）。
- **RetroArch 运行** 在平板上：KOF 2002 UM 对战 60 fps（每帧 1.9 ms 游戏工作）。Gouketsuji 运行在 40-58 fps：它在每次 Present 后等待自己的计时器，与 RetroArch 的时钟串行。两帧并行处理，以及完全不等待帧，都更糟（会回放排队的帧）；留到发布之后。
- 发布 0.7.0：KOF 2002 UM、Gouketsuji、核心的设置和触屏按键、Vulkan 屏障修复、OpenGL ES 16 位纹理。

## 2026-11-25：触屏按键布局；RetroArch 核心获得每一项设置，按游戏保存；OpenGL ES 16 位纹理 {#2026-11-25-touch-button-layouts-the-retroarch-core-gets-every-setting-per-game-opengl-es-16-bit-textures}

- **触屏按键**（独立播放器和应用）：本项目的布局、Neo Geo（A B C D 一排）或两排各四个的自定义按键（`X2_TOUCH_BUTTONS`，启动器的游戏设置）。按键移到更靠近屏幕边缘，COIN / START 移到底部中间（三列或四列没有空间时移到顶部）。
- **叠加层共用**（`overlay.c`）：FPS 计数器和触屏按键离开了 `platform_sdl.c`，行为不变（独立播放器的 GL 帧逐字节相同），所以核心也绘制它们：用 GL 时画进 RetroArch 的帧缓冲，用 Vulkan 时在有叠加层排队时绘制其输出图像而不是复制它（`gfx_vk_output`）。RetroArch 的指针按顺序给触点编号，所以每个触点都匹配到上一帧最近的手指。
- **延伸到屏幕边缘。** RetroArch 给核心的图像加黑边，所以画在画面里的叠加层止于画面边缘。在显示触屏按键或 FPS 计数器时，核心的图像采用显示屏的形状（通过 JNI 向 Android 查询：`getRealMetrics`，每秒一次以应对旋转），画面居中，竖屏时画面在顶部、按键在下方。
- **核心选项** 包含应用游戏页面上的每一项设置。不需要 RetroArch 的“保存游戏选项”即可按游戏保存：核心保存 `<saves>/typex2/<game>.opt`，在游戏启动时把值推送到菜单（`RETRO_ENVIRONMENT_SET_VARIABLE`），并保存每次更改。只列出当前游戏的自定义触屏槽位（每个按键系列八个，用游戏的名称标注）。`x2.env` 保留调试开关；核心的设置优先于它（`x2_env_override`，在 `x2_boot` 再次读取 `x2.env` 之后）。
- **OpenGL ES 把 KOF '98 UM 的精灵画成黑色。** 它的调色板是 A1R5G5B5 纹理，以 `GL_BGRA` + `GL_UNSIGNED_SHORT_1_5_5_5_REV` 上传，而 OpenGL ES 3 拒绝这种格式；调色板保持为空。它们（以及 A4R4G4B4）现在在上传时转换为 `5_5_5_1` / `4_4_4_4`。通过在平板和 Mac 上转储调色板纹理（`X2_DUMPTEX`）发现。
- `retro_host` 增加了核心选项（`--option`、`--option-at`）和触摸（`--touch`），无需 RetroArch 即可测试。

## 2026-11-25：The King of Fighters 2002 Unlimited Match {#2026-11-25-the-king-of-fighters-2002-unlimited-match}

- **同一天的第二款 NESiCAxLive 游戏**，TeknoParrot 格式的转储（[页面](Game-KOF-2002-UM.md)）。补上 24 个缺失的导入（OLE Automation、ANSI GDI 字体、命名管道、调试版 D3DX）之后，没有 NESiCAxLive 客户端它就无法启动：它每秒重试管道 `\\.\pipe\nesys_games`。
- **客户端**（`hle/nesys.c`）：一个管道，其重叠读取会一直挂起直到有回复。启动序列的请求和它们等待的回复来自游戏自己的代码：它的回复解析器把回复类型映射到事件，每个启动状态标记它等待的事件，并调用一个推送请求编号的发送函数。空负载就足够了（不论内容如何，游戏都把这些事件标记为完成）；空的 `card_id` 让它远离 MSXML 4 请求。
- **途中：** iDmacDrv32 函数是 cdecl（HLE 的 stdcall 清理破坏了保存的 `this`）；对非对象的等待与 Windows 上一样立即失败；空白字形是 0 字节，而不是 `GDI_ERROR`（后者变成了 4 GB 的 `new` 和 `std::bad_alloc`；`RaiseException` 现在会给出 C++ 类型和客体调用链）；JVS 上的 NESiCA 读卡器（`0x26`、`0x61`、`0x62`）；它的 A B C D 在机台的 SHOT1-4 上（`padmap.c` 中的 `kof_button`）。
- Metal 和 GL 帧相同；其他十个游戏不变。在平板上：一场脚本对战 60 fps，每帧约 1.3 ms 游戏工作。

## 2026-11-25：Gouketsuji Ichizoku Matsuri Senzo Kuyou；Vulkan 写后写屏障 {#2026-11-25-gouketsuji-ichizoku-matsuri-senzo-kuyou-vulkan-write-after-write-barriers}

- **新游戏**（在 Discord 上请求），NESiCAxLive 版本（版本 1.0.1，2011/12/1）。从首次运行到对战只用了一天；详情见[它的页面](Game-Gouketsuji-Matsuri.md)：
  - 18 个缺失的导入（宽字符的文件、注册表和 ini 调用、文件映射、`d3dx9_39.dll`），然后是 Taito 的 `iDmacDrv32.dll` I/O 板，按寄存器读取（`hle/idmac.c`）：两个节点都必须读作已连接，否则游戏显示 FAST IO INITIALIZE ERROR；每名玩家一个节点。
  - 它的任务系统用 `longjmp` 离开任务。lifter 把每次对 MSVC `_setjmp3` 的调用与一个主机 `setjmp` 配对；客体跳回时调度器在那里恢复。
  - 所有东西都用 `ID3DXSprite` 绘制，测试菜单用 `ID3DXFont`：两者现在都是真正的实现（`hle/d3dx_sprite.c`、`hle/d3dx_font.c`）。
  - 开场动画：sample grabber 不论请求什么都报告 KOF XII 的 1280×720 YV12（游戏把 720 行复制进它 480 行的纹理，用写入监视点发现），而 `WaitForCompletion` 立即说“完成”。
  - Metal 和 GL 帧逐字节相同；其他九个游戏的 attract 模式不变。在平板上：应用中的脚本对战 60 fps。
- **Vulkan 验证（#7）：** `X2_VK_VALIDATE=1` 运行带同步检查的 Khronos 验证层。在平板上（数据文件夹中带有该层的调试版应用），BlazBlue CT 显示 WRITE_AFTER_WRITE：对仍处于 `TRANSFER_DST` 的目标进行 `StretchRect`，以及连续的纹理上传，都没有屏障，因为布局不变时 `transition()` 不记录任何东西。`to_transfer_dst()` 加上写到写的屏障；现在整场对战验证层都没有报告，CT 仍保持 60 fps，没有迟到帧。NVIDIA 的桌面驱动可能一直在乱序执行这些写入。
- **Android 包携带运行时：** 运行时的修复需要重新构建并推送包；只重新构建应用（`x2app`）只会改变启动器。

## 2026-11-23：释放的纹理会释放其级别（BlazBlue CT 崩溃） {#2026-11-23-released-textures-free-their-levels-blazblue-ct-crash}

- **报告（#6，Windows）：** BlazBlue CT 在约 11,000 帧后崩溃：`vm_alloc(00000000, 100020, heap-large) failed`，然后在游戏拿回的 NULL 上出现主机错误。
- **在 macOS 上重现：** 每场 attract 模式对战，已用的客体内存增长约 300 MiB（到第 27,000 帧为 1.25 GB；客体有 2 GB）。存活的大块成对出现，来自同一个加载器（`0x415750`）：一个纹理及其系统内存中的暂存副本，填充后用 `UpdateTexture` 复制。
- **原因：** 纹理的级别表面是 COM 对象，持有来自纹理的一个引用，其像素在客体内存中。释放纹理时纹理本身被释放，但从未放下那个引用，所以每个级别都一直存活。每个游戏都以这种方式泄漏；CT 每场对战都重新加载纹理。
- **修复：** 销毁纹理（或立方体纹理）时会释放其级别（`x2_com_release`），级别在最后一个引用消失时释放其像素。游戏仍然持有的级别（`GetSurfaceLevel`）继续存活。使用即时存档时，纹理像以前一样保留，在离开保留列表时释放其级别。CT 现在在 30,000 帧中稳定在约 400 MiB。

## 2026-11-19：Android 上 RetroArch 的输入，Vulkan 上 SSF4 的文字 {#2026-11-19-retroarch-input-on-android-ssf4s-text-on-vulkan}

- 在 RetroArch 中用街机摇杆时 MP+MK（Focus Attack）失败：摇杆在一个 evdev 报告中报告两个按键，但 Android 一次只把一个按键事件交给 RetroArch，Input Block Timeout 为 0 时第二个晚到 16-31 ms。设为 2 ms 即可解决（RetroArch 的设置，已写入文档）。`X2_PADLOG` 与 `getevent -lt` 对比显示了这一点；它现在也记录方向，结果显示超必杀指令的失误来自摇杆，而不是前端。
- Vulkan 上 SSF4 的小字周围有杂点：字形缓存一次填充一个字母，而新的 Vulkan 图像保留着被释放纹理留在其内存中的内容（GL 和 Metal 给出的是清零的存储）。首次上传是部分上传的纹理现在会先被清除。途中用 `X2_DXT_CHECK=1`（把 GPU 的 DXT 解码读回并与 CPU 解码器比较）排除了解码器的问题。

## 2026-11-18：Samurai Shodown: Edge of Destiny 在 Android 上 60 fps（SD 模式） {#2026-11-18-samurai-shodown-edge-of-destiny-at-60-fps-on-android-sd-mode}

- HD 开关并不是系统开关的第 0 位：`main` 测试的是 I/O 板功能列表中第一个功能代码的第 0 位（开关输入，0x01，所以只要板子应答就是 HD）。把投币输入列在前面就得到 SD 模式，640×480：在平板上每帧对战约 11 ms GPU 时间，HD 则是 16.5 ms，所以对战保持 60 fps。SD 是 Android 的默认值；由 `X2_HD` 选择。
- Vulkan 的 present 先清除交换链图像，再把游戏图像 blit 进去。在 Mali-G57 上，这会在 4:3 画面结束处的屏幕图块里留下一块垃圾，而动画的录屏显示有单帧是叠加层盖在黑色画面上（有清除而没有 blit）。present 现在是一个渲染 pass：清除、把画面作为四边形绘制、叠加层。

## 2026-11-18：Samurai Shodown: Edge of Destiny 上 Android，进入启动器 {#2026-11-18-samurai-shodown-edge-of-destiny-on-android-in-the-launcher}

- **启动器：** 游戏已列出（映像大小 0x3344000，入口 0x4d9fa0；`launcher.exe` 有相同的标识，`game.exe` 先被找到），带一个 8 键摇杆预设。
- **按键：** 测试菜单的 INPUT TEST 显示 A B C R 在机台的 SHOT1-4 上，即 BlazBlue 的面板：默认手柄布局相同，R 代替 D。
- **Vulkan 阴影贴图：** 只通过 `x2_t2d` / `x2_t2dp` 读取的像素 2D 采样器（`Sm3Info.samplers_shadow`）在 `X2_SHADOW<n>` 变体中是 `sampler2DShadow`（像素着色器变体键的第 1-16 位），用比较采样器采样（深度格式支持过滤时为线性）。Metal 使用相同的掩码：也以显式 LOD 读取的采样器永远不会变成 depth2d。每个转储的着色器在有无阴影定义时都能用 glslang 编译。
- **阴影贴图边框：** 游戏把边框设为 1.0f 的位（0x3f800000），即“贴图之外为受光”；作为颜色读取时它是透明黑色，深度 0，所以斗士周围一个方块之外的地面都在阴影中。比较采样器取边框的红色通道（即深度）。
- **Android：** 在测试平板的 Vulkan 上以 60 游戏 fps 运行，但 GPU 每帧对战需要约 16.5 ms（场景为 1152×648，约 9 ms），所以显示会掉帧。

## 2026-11-17：Samurai Shodown: Edge of Destiny 的对战画出来了 {#2026-11-17-samurai-shodown-edge-of-destinys-fights-render}

- **舞台：** 它们是用 `ID3DXMesh::DrawSubset` 绘制的 `.X` 网格，而其中的 `SetStreamSource` 调用少传了一个参数：步长是垃圾值，每个三角形都塌缩了。网格代码的客体调用现在会核对参数个数。
- **斗士：** 黑色剪影。它们的着色器加入一个点光源，没有点光源时其 1/range 常量为无穷大；D3D9 的 `cmp` 选择另一边，但翻译把两边混合，inf × 0 得到 NaN。`cmp` / `cnd` 现在是选择（用布尔向量的 `mix`；一个 MSL 重载），而 `pow(0, 0)` 与 D3D9 硬件一样为 1。774 个转储的着色器中有 136 个改变；全部能编译（Metal，Vulkan 用 glslang）。
- **效果状态：** 不带 `D3DXFX_DONOTSAVESTATE` 的 `Begin` 会记住 pass 改变的每个设备状态，`End` 恢复它们，与 D3DX 一样。
- 再次检查了其他每个游戏的 attract 模式。

## 2026-11-17：Samurai Shodown: Edge of Destiny 启动 {#2026-11-17-samurai-shodown-edge-of-destiny-boots}

- **新游戏：** `games/sse`，来自 `game.exe`。attract 模式、动画、投币、角色选择、剧情画面和对战在 macOS 上以 60 fps 运行。
- **HD 模式：** I/O 板的系统开关第 0 位在启动时选择 HD 显示器（1280×720）。流传的 `game.exe` 副本把 JVS 启动调用及其等待改成了 NOP，所以开关在任何轮询之前就被读取；一个 `kPatches` 条目恢复它们，模拟的板子为这款游戏设置该位。1280×720 现在也在显示模式之列。
- **D3DX 网格：** 二进制 `.X` 读取器和 `ID3DXMesh`（`hle/d3dx_mesh.c`）；启动时加载 38 个网格。
- **与其他游戏共享的修复：** `PrimitiveMiscCaps` 不再声称 `NULLREFERENCE`（DXUT 风格的枚举因此丢弃了设备）；REF 和 SW 设备不可用；`joyGetNumDevs` 与 Windows 一样返回 16；`IDirectSoundNotify` 与其缓冲区共享引用计数（游戏重新查询时得到一个已释放的对象，导致崩溃进一个纹理）；设备交换链。检查了其他每个游戏的 attract 模式；着色器翻译器的 GLSL、ESSL 和 Vulkan 输出在全部 774 个转储着色器上逐字节相同，MSL 能编译。
- **阴影贴图（Metal）：** 2D 采样器上的深度纹理按 NVIDIA 硬件的方式读取，即对 z（z/w）与存储深度做过滤比较：一个 `depth2d` 着色器变体和一个比较采样器。
- **未解决：** 对战的主 3D pass 几乎是黑的（顶点颜色和常量看起来正常；原因仍待查找）。

## 2026-11-17：在 Android 的 RetroArch 中测试了即时存档 {#2026-11-17-save-states-tested-in-retroarch-on-android}

- **测试** 在平板上，BlazBlue CT 的 attract 对战：保存 343-370 MB，暂停约 20 ms，复制 230-270 ms；读取暂停 17 ms，恢复 190 ms。
- **读取被静默拒绝：** RetroArch 在每次读取之前都会序列化一个“撤销读取即时存档”的备份，而核心拒绝 0.5 s 内的任何第二次操作（原本针对回溯和预先运行）。现在只拒绝 1 s 内的第三次，并显示一条消息。
- **动画后暂停一秒：** DirectShow 的供给线程比动画活得更久，且没有停止点，所以每个即时存档都要等 1 s 的后备超时。它现在会在其 33 ms 的睡眠中停下。停止缓慢时会记录拖住它的线程。
- RetroArch 在保存后压缩文件（在平板上 343 MB 约需 20 s）；在此之前读取即时存档什么也不做。

## 2026-11-16：链接时优化；KOF XIII Climax 在 Android 上保持 60 fps {#2026-11-16-link-time-optimisation-kof-xiii-climax-holds-60-fps-on-android}

- **发现：** 在平板上用 `X2_PROF`，Climax 在日本寺庙舞台上的对战。游戏线程的 9 % 花在 `f_0046c970`，即 `return this->field0`。游戏以未优化方式构建，所以它的热路径是对单行 getter 的调用。每次调用都把所有寄存器写回 `X2Cpu` 再重新加载，而生成的文件是彼此独立的 C 文件，所以什么都没有内联。
- **ThinLTO**（`X2_GEN_LTO`，在 Android 上默认开启）跨文件内联。libretro 核心的每个游戏的部分链接（`ld.lld -r`）完成 LTO。
  - 同样舞台上的游戏线程：街道 15.3 → 12.7-13.9 ms，夜市约 17.5 → 10.8-13.0 ms。测试过的每个舞台都在 10.8-13.2 ms，每 120 帧迟到不到 1 帧。
  - SSF4 低约 1.5 ms；其他游戏不变或更快（在平板上的对战中检查）。
  - 同时进行八个 LTO 链接让一台 18 GB 的 Mac 交换了一个多小时，所以它们在 Ninja 的作业池中一次只运行一个。完整的 Android 构建约需 13 分钟。
- **间接调用：** `x2_lookup` 加上 `run` 是接下来的约 8 %。
  - 间接调用点现在缓存其上一个重编译目标（`X2_ICALL`：地址和偏移放在一个 64 位字中）。
  - 结果大多数查找都是导入函数，在 Climax 中每秒约一百万次调用（`InterlockedExchangeAdd`、`D3DXVec4Transform`、D3D9 方法）。它们现在在搜索表之前就被分派，`x2_lookup` 从性能分析中消失了。
- **SSF4 剩下的迟到帧**（在平板上每 120 帧 1-7 帧），用新的 `X2_PROF_SLOW=18` 分析：
  - 在那些 18-42 ms 的帧中，游戏线程是在等待而不是在工作：在它的 `Sleep(0)` 自旋中（`f_00743180`）、在 Present 中等待渲染器，以及在一个临界区上。
  - 它的音频混音器（TIME_CRITICAL）与游戏线程和渲染线程共享两个快核心。把它移开（`X2_PRIO=0`）让慢帧翻倍（每次运行 146 对 63、93 对 44），所以保持不变。
  - 那里已经没有便宜的改进了。
- **即时存档：** 发生争用的 `EnterCriticalSection` 每次都记录其调用链。现在只有在一次运行中用过即时存档后才这样做。

## 2026-11-16：即时存档 {#2026-11-16-save-states}

- **方法**（`savestate.c`，[架构](Architecture.md#save-states)）：每个客体线程都停在一个可重现的点。
  - 负责 Present 的线程停在 Present 中；其他线程在它停下之后，停在各自等待的地方。
  - 然后保存或恢复客体内存、线程的寄存器和运行时的状态。
  - 线程的主机栈（每个客体函数一个 C 栈帧）无法保存。因此读取要求每个线程中生成代码的返回地址链相同：也就是同一个画面。
  - 主机对象（纹理、声音缓冲区）属于这次运行。在存档之后被释放的对象作为僵尸保留，以便读取时复活它们。
- **途中发现：**
  - KOF XII 在对战中每秒创建和释放约 6 个纹理。
  - KOF XIII 和 Climax 在回合结束时打开文件并启动加载线程，所以文件和同步对象按路径和偏移恢复。
  - SSF4 的多媒体计时器线程在一个主机循环中空转，需要一个停止点。
  - KOF '98 UM 在临界区内 Present，并且需要其计时器线程的 tick 才能完成一帧。所以负责 Present 的线程先停下，并且可以持有临界区；阻塞在临界区上的线程算作已停止。
- **结果：** 在脚本对战中，全部八个游戏的保存和读取都能工作：
  - 存档大小从 55 MB（KOF '98 UM）到 540 MB（BlazBlue CT）；
  - 保存需要 50-250 ms，读取 30-300 ms；
  - 用 `retro_host --state` 检查了 RetroArch 的 `retro_serialize` 路径。

## 2026-11-16：KOF XIII 以英语启动 {#2026-11-16-kof-xiii-starts-in-english}

- **发现：** 语言是一项机主设置，Lua 脚本通过 `OwnerSettingLanguage`（`0x49afa0`）读取它：位于 `0x77503c` 的一个静态变量，由默认值例程 `0x43faf0` 设置（0 日语，1 English(US)），然后再在其上读入保存的设置。
- **修复：** lifter 中的一个字节补丁把默认值的写零变成 `mov [0x77503c], ecx`（1）；它所替换的相邻写零写的是之前没有任何东西用到的 BSS。全新启动（没有 `sv/`）时，测试菜单显示 LANGUAGE: ENGLISH，attract 模式显示“INSERT COIN”，而未打补丁的版本显示“0 CREDIT(S)”。该模式只匹配 XIII（不匹配 Climax 或 XII）。

## 2026-11-16：启动器就是 Android 应用；游戏包 {#2026-11-16-the-launcher-is-the-android-app-game-packs}

- **内容：** Android 应用就是用 Tauri 构建的启动器（`launcher/src-tauri/gen/android`，包名 `com.typex2.recomp`，调试版 `.dev`）。SDL 的 activity 在 `:game` 进程中运行游戏，使用来自新的不含游戏的 `x2app` 目标的 `libmain.so` 和 `libSDL3.so`。应用不包含任何游戏代码：`libmain` 加载 `files/packs/x2-<size>-<entry>.so`，以游戏的 PE 标识命名，由 `packs` 目标构建（启动器的“Android 应用的游戏包”导出），并通过“发送到设备”推送到共享存储上的 `TypeX2/packs`（不是 `Android/data/<app>`：在应用首次启动前由 adb 在那里创建的文件夹对应用不可读，文件管理器也打不开），应用再把它们移到私有存储中。旧的一体化 APK（`tools/android` 打包，同一天试过的 Java 设置画面）已经去掉。
- **在 Android 上**（`android.rs`）：库是 ES-DE 的 `ROMs/arcade`（已有的 `x2.env` 行变成设置），“开始游戏”写入 `x2.env` 并通过 JNI 启动游戏 activity，导出和构建工具被隐藏，窗口为沉浸式，启动画面上是我们的图标。
- **先验证可行性：** 从应用的 files 目录（可写，不是 APK）dlopen 的游戏库在 Android 16 上以 60 fps 运行 KOF XII。
- **在平板上测试：** 找到全部八个游戏；从应用和从 ES-DE 风格的 intent 都能玩 KOF XII；它的 `x2.env` 写入后内容不变。
- **不支持的游戏** 按文件夹名列出（`other-<size>-<entry>` id），两个平台都是。

## 2026-11-16：定向唤醒；KOF XIII Climax 在 Android 上受舞台限制 {#2026-11-16-targeted-wakeups-kof-xiii-climax-is-stage-bound-on-android}

- **发现：** 在平板上的一场 Climax 对战中，`X2_PROF` 显示它的 13 个作业线程在 `wait_many` 中各占约 60% 的核心：每个等待共享同一个条件变量，所以每次 SetEvent / ReleaseSemaphore 都会唤醒所有等待的线程，让它们重新检查再睡下。
- **修复：** 被阻塞的线程在自己的条件变量上等待，并与其句柄一起登记；一次变化只唤醒在该对象上等待的线程（`X2_WAKE_ALL=1` 恢复旧行为以便比较）。没有游戏退步：对战中每 120 帧的迟到帧为 BlazBlue CS 15.2、CT 14.9、KOF '98 UM 14.3、KOF XII 17.2、KOF XIII 14.4、KOF MI 14.6。
- **Climax 并没有因此而解决。** 第一次比较（之前每 120 帧迟到 46-74，之后 13-17）是拿一个重的舞台和较轻的绿色舞台比较。Climax 随机选择舞台，通过截图识别后：绿色舞台保持 60 fps（每 120 帧迟到 13.8-14.5）；寺庙、街道、铁笼和日本寺庙舞台在任一种唤醒方式下都约 50 fps（迟到 39-62，游戏线程 16.5-18.2 ms）（寺庙：广播 61.8，定向 59.1）。0.1.1 的说明声称并非如此，已更正。
- **SSF4** 也随舞台变化（游戏线程 14-15.5 ms）：每 120 帧迟到 15-28 帧，两种唤醒方式下大致相同。
- **教训：** 随机选择舞台的游戏，在比较两次运行之前需要先识别舞台（截图）。

## 2026-11-15：客体的时钟每次 Present 前进一帧 {#2026-11-15-the-guests-clock-advances-a-frame-per-present}

- **在平板上的真实对战中发现**（脚本进入对战，并用截图确认）：BlazBlue CS 每 120 帧有 21-41 帧迟到，CT 31-40，尽管输出平均为 60 fps。即使在菜单上，游戏线程的帧也在 16.7-17.9 ms：与 SSF4 和 KOF MI 一样，两款 BlazBlue 在自己的计时器上自旋，直到距上一帧过去 1/60 s，而这个限制器与运行时的节奏（libretro 前端的时钟，或播放器自己的 60 Hz）相互干扰：每当自旋恰好在一个 tick 之后结束，这一帧就错过了它。
- **修复，适用于每个游戏：** 客体的时钟（QueryPerformanceCounter、timeGetTime、GetTickCount）从一次 Present 到下一次至少前进 1/60 s。当 Present 返回时，对游戏来说已经过去了一帧的时间，它的自旋立即结束，节奏完全由运行时决定。长期来看时钟保持真实速度（SSF4 的回合计时器每 300 帧减少 5 s）。`X2_FRAME_CLOCK=0` 关闭它。
- **此后在对战中测得：** BlazBlue CS 每 120 帧迟到 13-18 帧，CT 15，KOF MI 14.6，KOF '98 UM 13-23，SSF4 14-16，即 RetroArch 自身抖动的水平；两款 BlazBlue 的游戏线程帧从 16.7-17.9 ms（自旋）变为 10-14 ms（工作）。
- **脚本：** KOF MI 需要选三个角色及其颜色和顺序（A、B、C）才能进入对战；BlazBlue CS 的按键会落在它的按键设置面板上，由选择计时器替它选择。

## 2026-11-15：已知问题：字体和 BlazBlue CT 的对战开始 {#2026-11-15-known-issues-fonts-and-blazblue-cts-fight-start}

- **KOF XII 的信用计数器（macOS）：** 计数器是按 FOT-Matisse 的数字排版的；Hiragino Sans W8 的数字（0.77 em）把左边计数器的第二位挤了出去。超粗字体现在映射到 W7（0.74 em）。
- **Android 上的粗体文字：** 粗体只以位图方式加粗，而 KOF XII 要求的是轮廓（`GGO_NATIVE`），所以它的粗字以常规字重显示。轮廓现在像 FreeType 的 `FT_Outline_Embolden` 那样加粗。先在 macOS 上用 stb 后端和 Hiragino W3 检查，再在平板上检查。（之前的说明归咎于 KOF XIII，而它并不绘制 GDI 文字。）
- **BlazBlue CT 的对战开始，在平板上测量**，使用 `X2_PACELOG` 的慢回放细分和 `X2_PROF`：
  - `vkAllocateMemory` 每个 64 MB 块约需 25 ms，一次回放五个块（纹理创建的 140 ms 中占 128 ms）。记录器现在在游戏创建纹理时就通告它们（`gfx_tex_create_hook`），一个线程在游戏仍在加载时为它们分配块。
  - 排队（延迟）的上传把其数据（100+ MB）复制到新分配的内存中；现在它们指向自己的帧，像 GL 中一样由 `Frame.refs` 保持存活。
  - 在游戏这一侧，约 230 ms 花在扩大帧的命令缓冲区上：在实例堆上，大的 `realloc` 会复制。现在它使用 `mremap`，大的命令缓冲区留给下一次加载（超过 64 MB 的部分 `MADV_FREE`）。打开文件不再先 `access()`（在 Android 共享存储上是一次 FUSE 往返）。
  - 结果：对战开始时渲染器最差的一帧从 226-252 ms 降到 31-92 ms。游戏的加载帧视舞台需要 0.3-0.6 s，现在主要是游戏自身的工作。
- **RetroArch 重置（Vulkan）：** 游戏像切换时一样在一个新实例中重启。RetroArch 在重置时保留其设备，所以运行中的实例销毁其对象并释放内存（`gfx_vk_release`），新实例接管上下文（`retro_x2_takeover`），旧实例把 RetroArch 的上下文回调转发给它。在平板上测试：KOF XII 重置两次，然后 SSF4 重置一次；内存保持平稳，关闭时归还。OpenGL 仍然显示不支持重置。
- **Android 上的 KOF MI：** 一次脚本运行（`X2_INPUT`，到对战前的场景为止：它没有选三个角色及其顺序）以 57-60 fps 运行，三分之一的帧迟到：主循环按 `timeGetTime` 对照显示器的时钟控制节奏。一个字节补丁让每次循环运行一帧；迟到帧从每 120 帧 25-51 降到 12-17。`mmioOpenA` 现在从内存读取（游戏每播放一个声音就打开一个 WAV；每次打开都是一次 FUSE 往返）。KOF '98 UM 的独立应用以 60 fps 运行了一场脚本对战。随后一个完整的 KOF MI 脚本（三个角色及其颜色，用 A B C 排顺序）进入了真正的对战：59.5-60.5 fps，每 120 帧迟到 13-17；对战开始时加载约 1 s，每换下一名队员 0.3-0.5 s，主要是游戏自身的工作。
- **遗留（2026-11-16 修复）：** 上传环满时会等待 GPU（在角色选择前后出现过一次 76-88 ms）；溢出到第二个暂存缓冲区可以避免。

## 2026-11-15：RetroArch 无需重启即可切换游戏 {#2026-11-15-retroarch-switches-games-without-a-restart}

以前在 RetroArch 中关闭一个游戏再加载另一个会被拒绝（“请重启 RetroArch”）：客体线程无法停止，运行时的状态是全局的，所以第二个游戏无法在同一个库实例中启动。

- **每个游戏一个实例：** RetroArch 加载的核心运行第一个游戏；之后的每个游戏在同一文件的新实例中运行（在 Android 上用 `android_dlopen_ext` 加 `ANDROID_DLEXT_FORCE_LOAD`，在其他地方用临时副本），有自己的全局变量。`retro_*` 入口点转发给它。每个游戏之前都会恢复环境，所以一个游戏的 `x2.env` 不会带到下一个。
- **关闭的游戏归还什么：** 它 4 GiB 的客体空间被重新映射为不可访问（页面被释放），在 ELF 平台上它的大块堆内存也是：核心用 `--wrap=malloc,...` 链接（`runtime/src/heap.c`），256 KiB 及以上的块逐个映射，并在卸载时释放。之后醒来的被停放线程会在已释放的内存上出错并继续停放（用 `x2_spawn` 启动的线程与前端的线程区分开来）。
- **在平板上测量**（一次会话中依次运行 KOF XII、BlazBlue CT、SSF4、KOF XII、BlazBlue CT、SSF4）：每个游戏释放 67-80 MB，留下 4-19 MB 的小块；第六个游戏之后 RetroArch 占 320 MB，而玩一个游戏时为 750-1100 MB。
- **由 ES-DE 启动时**，RetroArch 在游戏关闭时结束进程（开启 `quit_on_close_content` 时也是），所以那条路径总是全新启动。
- **测试：** `retro_host --next <content>` 像 RetroArch 一样在内容之间关闭并重新打开核心。

## 2026-11-14：首次游玩时的着色器卡顿：Metal 批处理，Android 应用缓存 {#2026-11-14-first-play-shader-stalls-metal-batches-android-app-cache}

在 Mac 上首次游玩时，每次会卡顿最长 2 s：Metal 在第一次用到某个着色器的绘制时才编译它，而 Apple 的编译器每个着色器需要 100-450 ms（macOS 按确切的源码缓存编译好的库，所以首次游玩时每个都要编译）。在空缓存（`X2_MTL_COLD=1`、`X2_PACELOG=1`）下测量 SSF4 attract 模式的 75 s：

| | 卡顿时间 | ≥ 200 ms 的卡顿 |
|---|---|---|
| 之前 | 39.7 s | 60 |
| 去掉未使用的纹理重载 | 19.3 s | 72（更短） |
| 创建时批处理 | 9.2 s，其中 8.4 s 在前 10 s | 7，全部在启动时 |

- **更小的着色器：** MSL 前导代码带有每种纹理类型的采样重载；实例化它们占了 450 ms 编译中的 300 ms。`sh_msl_prune` 只保留着色器可能调用的那些（GLSL / Vulkan 输出不变；八个游戏的全部 709 个着色器都通过 Metal 编译器）。
- **批处理：** 着色器在游戏创建它们时、在加载画面期间编译，每个库 64 个（各自在自己的命名空间中，像素着色器还带 alpha 测试版本），在两个后台队列上进行。100 个着色器 0.8 s 编译完，而不是 24 s。游戏每次运行都以同样的批次创建着色器，所以之后的运行会命中 macOS 的缓存：SSF4 第二次运行的启动卡顿从 8.3 s 降到 0.1 s。需要某个未完成批次中着色器的绘制会立即编译它。
- **遗留：** 新的管线每个仍需 5-45 ms（对战场景首次出现时约 20 个，总计 250 ms，即使有 macOS 的缓存）。

**Android（Vulkan）：** 独立应用没有保留着色器或管线缓存：它的缓存文件夹取自 `HOME`，而 Android 不设置它。现在使用应用的 files 文件夹：SSF4 第二次运行时，80 s 中的管线卡顿从 2.1 s 降到 0.1 s（RetroArch 核心本来就有缓存）。首次游玩时，缺少管线的绘制现在会扫描其帧的剩余部分，把所有缺少的管线一起构建（键从记录的绘制中预测：最初几个场景的 65 个全部用上了）。Mali-G57 驱动即使在四个各有缓存的线程上也一个一个地编译，所以首次游玩仍需启动时约 1.2 s、新场景首次出现时 0.5 s。

## 2026-11-14：CI，Linux 和 Windows 构建，带版本号的发布 {#2026-11-14-ci-linux-and-windows-builds-versioned-releases}

- **CI**（`.github/workflows/ci.yml`）：每次 push 时在 Ubuntu 24.04、macOS 和 Windows（MSYS2 CLANG64）上构建重编译器、工具、运行时和 x2-player；版本号在每个文件中必须一致。
- **Linux 和 Windows 独立版：** 默认 Vulkan（glslang 与 Android 上一样下载获取），GL 作为后备；系统没有 SDL3 时从固定的发布版构建。
- **Windows 移植：** 用 VirtualAlloc 分配客体空间，通过向量化处理程序处理异常，游戏库通过 LoadLibrary 加载并链接 x2-player 的导入库，GL 2+ 通过函数指针（opengl32 只有 1.1），POSIX 替代（`compat_win`：带偏移的 pread/pwrite、时间函数、fnmatch、磁盘空间），默认二进制文件模式。启动器在那里下载 llvm-mingw 作为编译器。已在 CI 中构建；尚未运行游戏。
- **发布：** `tools/version.sh` 保持版本号一致；`CHANGELOG.md` 给每次发布提供说明；`v*` 标签为三个系统构建带套件的启动器（`.github/workflows/release.yml`）并发布。

## 2026-11-14：GPU 上的 DXT 和延迟上传（Vulkan） {#2026-11-14-dxt-on-the-gpu-and-lazy-uploads-vulkan}

- **BlazBlue CT 对战开始时停顿的原因：** 对战在一帧内加载约 900 个纹理，超过 100 MB。平板没有 S3TC，所以 DXT 在 CPU 上解码，而这股突发让上传环溢出，随后等待 GPU。
- **在 GPU 上解码 DXT：** 块原样上传，每次上传用一个 pass 以 gfx_dxt_decode 的整数运算把它们解码到 mip 级别中：BlazBlue CT 和 KOF XIII 的帧与 CPU 解码逐像素相同。
- **延迟上传：** 对尚未被任何绘制读取的纹理的上传在队列中等待；当某个绘制或 blit 读取该纹理时清空它自己的等待，其余的每帧 4 MB 慢慢上传。
- **结果：** 对战开始时最差的回放卡顿从 0.5-0.6 s 降到约 0.25 s。仍然是一次停顿，但更短。
- **闪烁的地面（已修复）：** 在平板上用 Vulkan 时，BlazBlue CT 某些舞台上的走道每隔一帧消失一次。游戏每帧发出相同的绘制；一个渲染 pass 继续使用上一个 pass 存储的目标，中间没有布局变化，因此没有屏障，Mali 在图块写入之前就加载了它们。现在这种情况下 pass 会等待之前的存储：在 Arakune 的舞台上，一段录像从 97 次闪烁变为零次，SSF4 的 GPU 时间不变。

## 2026-11-14：Vulkan 上不再有着色器卡顿 {#2026-11-14-no-more-shader-hitches-on-vulkan}

- **原因：** 管线在第一次需要它的绘制时创建。缓存热的时候驱动那部分很快，但从 Android 共享存储上的单独文件读取每个着色器的 SPIR-V 每个文件要几毫秒，而设备上从未见过的着色器当场由 glslang 编译（最多 280 ms）：这就是新打击特效出现时的卡顿。SSF4，150 s attract 模式：95 个管线超过 2 ms，最慢的 291 ms。
- **修复：** SPIR-V 存放在启动时读取的一个包文件中（`vk-spirv.pack`，旧的每着色器一个的文件迁入一次），每个着色器的常用变体在游戏创建它时、即加载期间编译。同样的运行：没有超过 2 ms 的管线；整数输入的顶点变体和带 alpha 测试的像素变体仍在首次使用时创建。
- **Vulkan 上的 SSF4：** 在 Galaxy Tab A11 上，10 分钟的 attract 对战平均每帧约 12 ms GPU 时间，保持 60 fps；50-55 fps 的舞台是 OpenGL 的情况。
- **调试：** Vulkan 的统计行统计新管线及其耗时；超过 2 ms 的会连同其着色器细分一起记录。

## 2026-11-13：Metal 成为 macOS 上的默认 {#2026-11-13-metal-is-the-default-on-macos}

- **默认渲染器：** 独立应用在 macOS 上用 Metal 渲染；`X2_RENDERER=gl` 选择 OpenGL，它也是没有 Metal 设备时的后备。八个游戏的回归帧都与 GL 一致（动画和淡入淡出的帧在任一渲染器上每次运行都会不同）。
- **叠加层：** Metal 也绘制 FPS 计数器和触屏按键。
- **按游戏区分的触屏按键：** SSF4 有六个（LP MP HP 在 LK MK HK 上方），BlazBlue 的 A-D 按下它自己的按钮（之前按下的是 KOF 的，所以 B 是 D）。
- **每个后端上的工具：** `X2_SHADER_DUMP` 移到共用的记录器中；`X2_GPUTIME=1` 报告 Metal 每帧的 GPU 时间。

## 2026-11-13：Vulkan 成为 Android 上的默认；平板上的 KOF MI {#2026-11-13-vulkan-is-the-default-on-android-kof-mi-on-the-tablet}

- **默认渲染器：** RetroArch 核心和独立应用在 Android 上用 Vulkan 渲染；`x2.env` 中的 `X2_RENDERER=gl` 选择 OpenGL ES。在没有 Vulkan 1.3 的设备上，应用会自行回退到 OpenGL。
- **全面检查（平板上的 RetroArch，GL 对比 Vulkan）：** 每个游戏在两者上都以 60 fps 运行，没有错误。在较轻的游戏（BlazBlue CT、KOF XII、XIII Climax、'98 UM）中每帧 GPU 时间与 GL 接近，在 SSF4 的对战中低 18%。
- **Android 上的 KOF Maximum Impact Regulation A：** 开场动画和 attract 模式在 RetroArch 和应用中、在 Vulkan 和 GL 上都以 60 fps 运行。尚未玩过对战。
- **修复：** 对 BGRA 渲染目标的 CPU 上传（KOF MI 的动画叠加层）在 Vulkan 上红蓝颠倒，因为那里的渲染目标是 RGBA8。
- **Vulkan 上的叠加层：** 应用的触屏按键和 FPS 计数器也由 Vulkan 的 present 绘制（之前只有 GL 有），所以 Vulkan 成为默认后应用仍保留它们。

## 2026-11-13：Android 上的 Vulkan 后端 {#2026-11-13-vulkan-backend-on-android}

- **`gfx_vk.c`**（`X2_RENDERER=vulkan`，Android 独立应用），在 Galaxy Tab A11（Mali-G57，Vulkan 1.4 驱动）上开发：
  - 动态渲染、推送描述符、动态的深度 / 模板 / 剔除状态；
  - 着色器：两个翻译器的 Vulkan GLSL 输出，在设备上由 glslang 编译为 SPIR-V；
  - 清除整个目标变成 load op；没有深度测试的 pass 不动深度缓冲；屏障指明确切的阶段。
- **正确性：** KOF '98 UM 的帧与 Mac 上的 GL 逐像素相同；KOF XIII 的与平板上的 GL 相同。SSF4、KOF XII 和 BlazBlue CT 除了时序（淡入淡出、动画）之外与 GL 一致。
- **在 RetroArch 中：** 核心与 RetroArch 协商其 Vulkan 设备（后端需要的特性），并用 `set_image` 交出每一帧；游戏 `x2.env` 中的 `X2_RENDERER=vulkan` 选择它。SSF4 除少数对战场景外以 59-60 fps 运行（GPU 16.6 ms，GL 为 13 ms）；KOF '98 UM 60 fps。
- **速度（平板上 RetroArch 中的 SSF4）：** pass 现在可以重叠（被采样的纹理只会阻挡像素着色器），渲染目标像 GL 一样是 RGBA8。对战：每帧 GPU 时间 10.5 ms，GL 为 13 ms（开场 10 对 11.6），全程 60 fps。`X2_GPUTIME=2` 在 Vulkan 上也给出每个渲染目标的 GPU 时间。
- **缓存：** 编译好的 SPIR-V 和管线缓存保存在着色器缓存文件夹中（与 GL 的程序二进制一起）。在 BlazBlue CS 开场动画期间编译曾让其解码器得不到 CPU 时间（首次运行时出现块状帧）。
- **公平比较：** 对战舞台是随机的，所以 GL 和 Vulkan 在场景序列一致的运行上比较：对战 10.4 ms 对 12.7（GPU 时间少 18%），开场 10.2 对 11.4；轻量的 UI 场景 2.0 对 1.66。

## 2026-11-13：Metal 后端 {#2026-11-13-metal-backend}

- **Metal Shading Language 着色器：** 两个 D3D 着色器翻译器也输出 MSL。八个游戏在回归运行中创建的全部 705 个着色器都能用 Metal 编译器编译，包括警告；GLSL 输出与之前逐字节相同。
- **渲染器拆分：** 记录（`gfx_record.c`）与 GL 回放分开，所以其他后端回放相同的帧。
- **`gfx_metal.m`**（`X2_RENDERER=metal`，macOS 独立版）：八个游戏的每个确定性回归帧都与 GL 逐像素相同。不同的帧是在不同时刻捕获的动画和动画效果。
- **下一步：** 更多试玩之后在 macOS 上默认使用 Metal，然后是面向 Android、Windows 和 Linux 的 Vulkan 后端。

## 2026-11-13：启动器 {#2026-11-13-the-launcher}

- **桌面应用**（`launcher/`，Tauri）：
  - 游戏文件夹库，按其可执行文件识别；
  - 每个游戏的设置；
  - 开始 / 停止，游戏的输出显示在日志中。
- **在用户的电脑上构建：**
  - 游戏被重编译为 `x2-player` 加载的库；
  - RetroArch 核心和 Android 应用通过 CMake 构建导出。
- **构建工具按需下载**（clang、CMake、Ninja、Android NDK）到启动器的文件夹中，并对照其公布的校验和检查。下载的 clang 不需要操作系统 SDK（`runtime/include/sdkless/`）。
- **在 macOS 上验证：** 一个 KOF '98 UM 库的构建，与 CMake 构建逐像素相同，以及只用下载的工具导出 Android 核心。

## 2026-11-13：KOF Maximum Impact Regulation A 可玩 {#2026-11-13-kof-maximum-impact-regulation-a-playable}

- 在 D3D9 实现之上的 **Direct3D 8 层**（声明令牌式顶点着色器、通过纹理阶段状态设置的采样器状态、状态块）。
- 用于开场动画的 **DirectDraw YUY2 叠加层**（`hle/ddraw.c`）。
- **重编译器：** 发现额外的代码段；MMX / SSE2 的饱和、平均、乘加和打包指令；16 位 `pushf` / `popf`。
- **运行时：** 相对于驱动器的路径；释放的表面会被释放。

## 2026-11-13：开始 KOF Maximum Impact Regulation A {#2026-11-13-kof-maximum-impact-regulation-a-started}

- **作为 DLL 的 C 运行时：** 实现了 `MSVCR80.dll` 的 93 个导入（`hle/msvcrt.c`）。加载器绑定 `_acmdln` 这类数据导入。
- **其他 Windows 部分：** 用于其 WAV 的 `mmio*` 文件 I/O（`hle/mmio.c`），窗口 / GDI / `lstr*` 桩函数，`D3DXCreateTextureFromFileA`。
- **状态：** 游戏启动其线程，打开 JVS 并创建窗口，然后需要它的渲染器 Direct3D 8。下一步就是这一层。

## 2026-11-13：KOF '98 Ultimate Match，第一款 Type X 游戏 {#2026-11-13-kof-98-ultimate-match-the-first-type-x-game}

- **在 macOS 上运行：** attract 模式、队伍选择，以及带完整舞台和声音的对战。
- **固定功能管线：** 为 `SetFVF` 绘制和纹理阶段状态生成 vs_2_0 / ps_2_0 着色器（`gfx/ffp.c`）。有顶点着色器但没有像素着色器的绘制以前被跳过，现在也会渲染。
- **预变换（XYZRHW）顶点** 与 D3D9 中一样跳过绑定的顶点着色器。
- **线程和同步：** 线程结束时释放其线程栈，`PulseEvent` 释放此刻正在等待的线程。
- **可执行文件：** 以 `game.exe` 或 `launcher.exe` 找到。16:9 裁切只适用于 KOF XIII Climax，所以真正 4:3 的游戏保留完整画面。
- **在平板上：** KOF '98 UM 在 RetroArch 中 60 fps，五分钟没有卡顿。这需要可重用的计时器线程：一次性计时器耗尽了句柄表。BlazBlue CT 的崩溃修复在三场完整的脚本对战中得到确认；它的加载停顿现在为 0.3-0.5 s。

## 2026-11-13：Android 上的 BlazBlue CT {#2026-11-13-blazblue-ct-on-android}

- **在平板上：** 在 RetroArch 中 attract 模式和对战 60 fps。角色选择和对战开始时仍有 0.3-0.7 s 的加载停顿。
- **精灵解码器：** CT 自己的精灵 RLE 展开器成为原生函数；逐像素相同。
- **效果：** D3DX 纹理参数初始为 NULL。CT 在设置它之前就进行绘制，在平板上对战开始时崩溃。该修复仍需在平板上确认。
- **文档：** 这套文档，包含整个 Type X 和 Type X2 游戏库的状态。

## 2026-11-08：BlazBlue Calamity Trigger {#2026-11-08-blazblue-calamity-trigger}

- **在 macOS 上运行：** attract 模式、角色选择和对战。
- **重编译器：** 用于 MSVC `/RTC` 检查的标志导入器；函数发现不再在被拒绝的空隙上循环。
- **I/O 板：** JVS 应答 CT 与 I/O 板控制器的握手。
- **线程：** 挂起自己的线程现在会阻塞。

## 2026-11-08：BlazBlue Continuum Shift {#2026-11-08-blazblue-continuum-shift}

- **图形：**
  - 编译后的 D3DX 效果（fx_2_0 解析器、预着色器虚拟机、`ID3DXEffect`）；
  - ps_1_x 着色器；
  - 作为 GPU blit 的 `StretchRect`。
- **开场动画：** 通过游戏自己的 DirectShow 渲染器过滤器。
- **操作：** 每个游戏的 8 键布局和玩家 2 的脚本输入。
- **Android：** 原生的精灵 RLE、BGRA 重排上传以及从源纹理 `UpdateTexture`：最差的停顿从约 430 降到约 230 ms。退出是干净的。
- **项目设置：** lint 配置（`.clang-format`、`.clang-tidy`、`tools/lint.sh`），`CLAUDE.md` / `AGENTS.md`。

## 2026-11-07：Super Street Fighter IV Arcade Edition {#2026-11-07-super-street-fighter-iv-arcade-edition}

- **SSF4 需要的东西：** D3D9 着色器汇编、多渲染目标、Winsock 桩函数，以及一个帧限制器补丁。
- **Android 加速：**
  - 只有一帧在处理中；
  - alpha 测试着色器变体；
  - fp16 像素着色器；
  - DXT1 使用 RGB565；
  - 线程优先级。
- **性能分析开关：** `X2_PROF`、`X2_CSPROF`、`X2_GPUTIME`、`X2_AB`。

## 2026-11-06：RetroArch 核心，Android，KOF XIII Climax {#2026-11-06-retroarch-core-android-kof-xiii-climax}

- **RetroArch 核心：** 包含所有游戏的 libretro 核心、共用的启动路径，以及测试前端 `retro_host`。
- **Android：** stb_truetype 字体后端、触屏叠加层和 ES-DE 集成。
- **Climax：**
  - 把标志从 MSVC CRT 的 x87 辅助函数中带出（修复了 `sin`）；
  - 2× 后备缓冲区加 16:9 裁切。
- **操作：**
  - 在 I/O 测试中核对了 KOF 的按键编号；
  - 与 FBNeo 兼容的手柄布局；
  - 按住 Select 进入测试菜单。
- **加载停顿：**
  - 延迟的纹理上传；
  - zlib 和一个字节填充循环的原生函数。

## 2026-11-05：首次发布 {#2026-11-05-first-release}

- **重编译器：** 函数发现和 x86 → C 的 lifter。
- **运行时：**
  - Win32、D3D9 和 DirectSound；
  - 通过 FFmpeg 的 DirectShow 动画；
  - JVS 板；
  - GL 渲染器。
- **游戏：** KOF XII 在 macOS 上以 60 fps 运行 attract 模式和游戏；KOF XIII Climax 正在启动调试中。
