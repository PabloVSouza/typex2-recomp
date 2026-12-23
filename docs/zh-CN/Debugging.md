<!-- translated from docs/Debugging.md at bcb3efa -->

# 调试

> **本译文对应 2026-12-20 的英文版。** 本页可能不是最新版本，最准确、最新的信息请参阅[英文页面](../Debugging.md)。 <!-- i18n-notice -->

`X2_*` 开关在[本页末尾](#switches)；在那之前是曾经找出真实 bug 的方法。

## 崩溃与错误行为 {#crashes-and-wrong-behaviour}

| 症状 | 从哪里查 |
|---|---|
| "unimplemented import DLL!Name" | 在对应的 `hle/*.c` 表中实现它（`-vv` 会在加载时把它们全部列出）。 |
| "jump to unknown guest address" | 只能通过发现阶段漏掉的某张表到达的代码。找出是谁存储了这个地址，让 `discover.rs` 学会这种模式，或者传入 `--entry 0xADDR`。 |
| 栈不平衡 / 调用约定错误 | 在生成的 C 代码中，于每次调用前后插入 esp 检查。 |
| 程序生成的纹理变成 0/255 网格 | 有一个调用者会读取其标志位的被调用函数被 `analyze_flag_exports` 漏掉了（MSVC CRT x87 辅助函数）。 |
| "the game called DebugBreak" | 通常是 MSVC `/RTC` 检查失败（`_RTC_CheckEsp`、`failwithmessage`）。在怪罪 HLE 之前，先看看这个检查比较的是什么。 |
| "guest memory fault at guest address 0000000x" | 一个其实是索引或句柄的客体指针。错误处理程序会打印宿主回溯；对其做符号化。在 Android 上，使用未剥离符号的 `.sym` 文件，以及从 `on_fault` 栈帧推算出的基地址。 |
| I/O ERROR / 没有输入 | 跟踪游戏自己的 I/O 线程：它写了什么、在等什么、它的应答解析器接受什么。 |
| 只在 ARM 上出现的自旋锁卡死 | 对 x86 内存顺序的假设；参见 `X2_TSO`。 |
| 某个工作线程一直不醒（没有声音、加载器卡住） | 获取客体回溯（`X2_BT=<secs>`），并解析出它所等待的导入函数（`table.c`）。自挂起 / 恢复握手和 `PulseEvent` 定时器需要与 Windows 完全一致的语义。 |
| 运行一段时间后出现 "cannot allocate guest stack" | 线程被创建后从未回收（一次性的 `timeSetEvent` 定时器就是线程）。栈会在线程结束时释放；去找其他按线程分配的资源。 |
| Android 上 Java 线程中出现 "at 0x0" 的错误 | 是 ART 的隐式空指针检查，不是我们的问题。错误处理程序只报告发生在我们的模块中或客体线程上的错误。 |

## 图形 {#graphics}

- **有绘制但黑屏。** 使用 `X2_DRAWLOG=<frame>`，看看是否有空的顶点 shader 主体。检查每次绘制之后的目标像素，以及游戏是否用 `StretchRect` 复制它的场景。
- **查看 shader 和纹理。** `X2_SHADERLOG=<id>` 打印一个翻译后的 shader，`X2_DUMPTEX=<id>` 转储一张纹理，F9 记录下一帧的每一次绘制。
- **已编译的 effect。** `build/tools/fxdump [-v] game.exe` 列出每个内嵌的 D3DX effect：参数、pass、状态、常量表和 preshader。
- **扫描 shader 字节码。** 字节码中可能包含带有自己 END 记号的注释（preshader），所以一定要跳过注释。
- **几何体位置错误或缺失。** 记录这次绘制的几个顶点（位置、颜色、纹理坐标）以及顶点 shader 读取的 shader 常量。像 -0.5、15.5、31.5 这样的位置是 D3D9 预变换的屏幕坐标，它们会绕过顶点 shader。
- **纹理里到底是什么。** `X2_DUMPTEX=<id>@<frame>` 转储它，`X2_UPLOADLOG=1` 列出每一次上传及其矩形区域。

## 重编译器 {#recompiler}

- **Lifter 测试。** 用 `tools/lifttest` 检查 lifter 的改动，它会与 Unicorn 做对比。
- **全部重新生成。** 对重编译器做任何改动后，重新生成每款游戏，然后逐像素比较确定性的画面。
- **原生实现。** 原生替换版本必须与提升出的原始代码给出逐像素一致的截图。

## 性能 {#performance}

参见 [Android 与 RetroArch](Android-and-RetroArch.md#measuring)。热点客体例程在 `X2_PROF` 输出中显示为 `f_xxxxxxxx`。游戏自己的帧率限制器自旋看起来可能像是在干活：它表现为从 QueryPerformanceCounter 循环中调用 `x2_time_ns` 所花的时间。

## 工具陷阱 {#tooling-pitfalls}

- **`perl -0pi`。** 当模式中含有 `|` 或 `.` 时，它曾经在文件开头插入文本。请使用编辑器，或对单行使用 `sed`，并检查 `git diff`。
- **绝不要把 `x2recomp` 用管道接到 `head`。** SIGPIPE 会让它中途停止，留下一个损坏的 `gen/`。
- **搜索大日志。** 交互式 shell 的 `grep` 在含有二进制字节的大日志上可能一声不响地什么都不输出；请使用 `/usr/bin/grep -a`。
- **跨构建比较截图。** 含影片或定时淡入淡出的 attract 模式帧每次运行都不一样。先对同一个构建运行两次，只比较两次之间一致的帧。

## 开关 {#switches}

环境变量，在启动时读取一次。在 Android 上，把它们写进游戏文件夹的 `x2.env`（每行一个 `KEY=VALUE`）；日志以标签 `x2` 输出到 logcat。RetroArch core 从它的 Core Options 而不是 `x2.env` 中获取 `X2_RENDERER`、`X2_BB_SCALE`、`X2_HD`、`X2_FPS`、`X2_PAD`、`X2_TOUCH`、
`X2_TOUCH_BUTTONS` 和 `X2_LOG`。

| 变量 | 作用 |
|---|---|
| `X2_LOG=0..3` | 日志级别（等同于 -v/-vv/-vvv） |
| `X2_ACP=932` / `1252` | 游戏看到的 ANSI 代码页：KOF 2002 UM 和 Gouketsuji 为 932（Shift-JIS，与机台上的日文 Windows 相同），其他游戏为 1252（Latin-1）（`cp932.c`） |
| `X2_SHOT=f1,f2,...` `X2_SHOT_PATH=x.png` `X2_SHOT_EXIT=1` | 将帧保存为 PNG |
| `X2_SHOT_WINDOW=1` | 截图捕获整个窗口（包括叠加层；仅 GL） |
| `X2_STATE_AT=s600,l900,...` | 当帧计数到达每个数字时保存（`s`）或读取（`l`）一个即时存档（播放器） |
| `X2_STATE_PATH=file` | 播放器的存档文件（默认：其数据文件夹中的 `states/<game>.state`） |
| `X2_FPS=1` | 启动时打开 FPS 叠加层 |
| `X2_FRAME_CLOCK=0` | 客体的时钟（QueryPerformanceCounter、timeGetTime、GetTickCount）使用纯粹的真实时间；默认情况下，它们从一次 Present 到下一次至少前进 1/60 s，这样游戏自己的帧率限制器就不会与运行时的帧节奏相互干扰 |
| `X2_WAKE_ALL=1` | 可等待对象的每次变化（SetEvent、ReleaseSemaphore……）都唤醒所有等待中的线程，与引入定向唤醒之前一样（用于 A/B 对比） |
| `X2_RING_SPILL=0` | Vulkan：上传环形缓冲区满时等待 GPU（与以前一样），而不是在新的环形缓冲区中继续 |
| `X2_HEAP_MID=0` | libretro core（ELF）：4-256 KB 的块从系统分配器分配，而不是从实例的可释放分级块中分配（A/B） |
| `X2_TOUCH=0/1` | 屏幕触控手柄 关 / 开 |
| `X2_TOUCH_BUTTONS=neogeo` / `1=a,2=c,5=b,6=d` | 触控手柄按钮：不设置时使用游戏的布局；`neogeo` 为一排 A B C D（不适用于 SSF4）；或者槽位 1-4（上排）和 5-8（下排），每个按 `X2_PAD` 的方式按下按键 |
| `X2_PAD=south=b,east=ab,...` | 手柄按钮（south east west north l1 r1 l2 r2 l3 r3 back start misc p1-p4；SDL 没有映射的控制器用 b0-b31）→ 机台按钮（a-f 中任意一个 = KOF 的 A-F，1-6 = 机台 SHOT1-6，t 测试，v 服务，k 投币（长按：测试），s 开始，`-` 表示无；每款游戏都有默认值，所有游戏中 back = k、start = s）；参见 `runtime/src/padmap.h` 和[操作](Controls.md#cabinets-and-arcade-encoders) |
| `X2_PLAYER1=<name>` / `X2_PLAYER2=<name>` | 每个玩家使用的控制器，按名字指定（忽略大小写，两个名字互相包含即可；`x2-player --list-pads` 会列出它们），或 `keyboard` 表示不用控制器；未设置或未连接时：第 1 / 第 2 个已连接的控制器。仅限 SDL 播放器（RetroArch 自己把控制器分配到端口） |
| `X2_PAD2=...` | 玩家 2 的布局（第二个控制器、键盘玩家 2 的按键），语法与 `X2_PAD` 相同，覆盖在游戏的默认值之上；未设置时：玩家 2 使用 `X2_PAD` |
| `X2_KEYS=1west=KeyQ,2start=Enter,...` | 键盘按键（独立播放器）：`<player 1 or 2><action>=<key>`，动作有 up down left right start coin 以及手柄按钮 south east west north l1 r1 l2 r2 l3 r3（之后按下 `X2_PAD` 所指定的按键）；按键名称与浏览器的命名一致（KeyboardEvent.code：KeyA、Digit1、ArrowUp、Numpad4、Semicolon），`-` 表示无；修改的是[操作](Controls.md)中默认值的单个条目 |
| `X2_PADLOG=1` | 记录控制器按钮的每次变化以及它们在机台上按下了什么：RetroArch core 记录前端报告的方向和 RetroPad 按钮，独立播放器和 Android 应用记录 SDL 手柄按钮（south、west、l1、l2……）以及控制器的名字（用于找出移动了按钮的重映射；与 `adb shell getevent -lt` 对照，可找出前端拆分或丢弃的按键或动作） |
| `X2_INPUT="600:c,606:-,700:s"` | 脚本化输入（c 投币，s 开始，udlr，a b x y 5 6 = 机台 SHOT1-6（KOF：A C - B D -），t 测试，v 服务，p F9 捕获；大写的 C S U D L R A B X Y = 玩家 2） |
| `X2_DRAWLOG=<frame>[-<last>]` | 记录这些帧中的每一次绘制（GL：还有 `X2_DRAWLOG_VERTS=<n>`，每次绘制的前 n 个顶点，以浮点数和十六进制显示；`X2_DRAWLOG_PX=x,y[,x,y...]`，每次绘制后报告最多 4 个目标像素，默认 640,360，按 glReadPixels 读取的结果） |
| `X2_SHADERLOG=<id>` / `X2_DUMPTEX=<id>[@frame]` `X2_DUMPDIR=dir` | 打印一个翻译后的 shader / 转储一张纹理（`tex<id>-f<frame>.png`） |
| `X2_SHADER_DUMP=<dir>` | 保存游戏创建的每个 shader（`<hash>.vs.tok` / `.ps.tok`），供 `build/tools/shadertest <glsl\|essl\|msl> <dir> <out>` 离线全部翻译（msl：每个都经 Metal 编译器检查）。它们属于游戏数据：绝不要提交 |
| `X2_GLPROF=1` / `X2_UPLOADLOG=1` | 按命令类型统计的回放时间 / 纹理与缓冲区上传日志 |
| `X2_PACELOG=1` | 每 120 帧记录一次帧节奏（唤醒间隔、每帧的客体工作量）；Vulkan 还会记录回放超过 100 ms 的帧（`X2_PACELOG=<ms>`：超过这么多毫秒；每秒最多一次），包括它等待 GPU 上一帧的时间、按命令类型的耗时、上传的 MB 数和环形缓冲区刷新次数；Metal 记录每个耗时超过 2 ms 的管线，以及其中的 shader 编译或等待时间（Vulkan 总是记录这些） |
| `X2_MTL_EARLY=0` | Metal：在第一次需要某个 shader 的绘制时才编译它，一次一个，而不是在游戏创建 shader 时于后台批量编译（后者是默认行为，因为在首次游玩时曾测得长达 2 s 的 shader 编译卡顿） |
| `X2_MTL_COLD=1` | Metal：给每次运行的 shader 入口点起不同的名字，让 macOS 的 shader 缓存像首次游玩时一样未命中；配合 `X2_PACELOG=1`（每个超过 2 ms 的管线及其 shader 时间，以及每 120 帧的总计），可以测出新玩家看到的情况 |
| `X2_PREBUILD=0` | Vulkan：在每次绘制时构建缺失的管线，一次一个。默认情况下，缺少管线的绘制会扫描该帧的其余部分，根据录制的状态预测其他绘制的管线，并在工作线程上一起构建缺失的那些（一个场景中的多次卡顿合并为一次；Mali 反正是一个一个编译的） |
| `X2_DXT_GPU=0` / `X2_LAZY_UPLOAD=0` | Vulkan：重新在 CPU 上解码 DXT 纹理（默认：在 GPU 上解码，用于不支持 S3TC 的 GPU）/ 一次性上传每张纹理（默认：尚未被任何绘制读取的纹理的上传会等待，每帧几 MB，直到有东西读取它们） |
| `X2_DXT_CHECK=1` | Vulkan：读回 GPU 解码的每张 DXT 纹理，并与 CPU 解码器的结果比较，记录不同的纹素（"dxt check: ..."）；很慢 |
| `X2_GPUTIME=1` / `=2` | 每帧 / 每个渲染目标 pass 的 GPU 时间（计时器查询；Metal：只支持 `=1`，取自命令缓冲区时间） |
| `X2_AB=<frames>` `X2_AB_TEST=pipeline\|mediump` | 每 `<frames>` 帧切换一次实验；这时 `X2_GPUTIME=1` 和 `X2_PACELOG=1` 会报告同一批场景的两半结果 |
| `X2_PROF=<secs>` `X2_PROF_OUT=file` | 运行时线程的采样分析器（1 ms）；偏移量根据未剥离符号的 `typex2_libretro_android.so.sym` 解析 |
| `X2_PROF_SLOW=<ms>` | 与 `X2_PROF` 一起使用：在客体工作量至少达到 `<ms>` 的每一帧中，记录客体线程最忙的地址（偶发的长帧） |
| `X2_CSPROF=1` | 线程等待最久的临界区，以及当时持有者在做什么 |
| `X2_PIPELINE=0` | libretro：严格步调一致，而不是保持一帧在途（延迟少一帧，当客体 + 回放 + GPU 超过一帧时会掉帧） |
| `X2_REPLAY_THREAD=0` | libretro、Vulkan：在 `retro_run` 内部回放游戏的帧，而不是在单独的线程上（默认在单独线程：回放因此与 RetroArch 的视频和音频等待重叠） |
| `X2_LIMITER=1` | libretro、Gouketsuji：保留游戏自己的帧率限制器（默认情况下 core 会关闭它：它会与 RetroArch 的时钟相互干扰） |
| `X2_PS_MEDIUMP=0` | GLES：全精度像素 shader（默认 fp16） |
| `X2_DXT565=0` | 不支持 S3TC 时，将不透明的 DXT1 解码为 RGBA8 而不是 RGB565 |
| `X2_PRIO=0` | 忽略游戏的 SetThreadPriority（默认：HIGHEST / TIME_CRITICAL 线程获得快核） |
| `X2_WORKERS=little` | 把其他客体线程留在小核上 |
| CMake `-DX2_ASAN=ON` | 对运行时启用 AddressSanitizer |
| `X2_BT=<secs>` `X2_PEEK=addr,...` | 定期的客体回溯（附带每个线程持有或等待的临界区，以及被等待临界区的持有者）/ 内存窥视 |
| `X2_TRACE_READS=1` | 记录文件读取（把偏移量通过管道传给 `arc locate`） |
| `X2_CALL="addr:args"`（+ `X2_POKE`、`X2_CALL_DELAY`） | 调用一个客体函数 |
| `X2_GIL=1` | 串行化客体线程 |
| `X2_RENDERER=gl` / `metal` / `vulkan` | 渲染器。Linux 和 Windows：独立播放器和 RetroArch core 默认使用 Vulkan（core 从 RetroArch 获取 Vulkan 函数，`X2_VK_LOAD`，因此在没有 Vulkan 驱动的电脑上也能加载，此时 core 选项 Renderer 设为 OpenGL 会让它保持使用 GL）；`gl` 选择 OpenGL 3.3。Android：默认 Vulkan（`gfx/gfx_vk.c`，Vulkan 1.3，shader 由 `gfx/glsl_spv.c` 编译为 SPIR-V；应用如此，RetroArch core 则通过 RetroArch 的 Vulkan 驱动，开启驱动切换时它会自己切换过去）；`gl` 选择 OpenGL ES（没有 Vulkan 1.3 时应用也会回退到它）。macOS：默认 Metal（`gfx/gfx_metal.m`，独立应用；没有 Metal 设备时用 GL），`gl` 选择 OpenGL 3.3。Vulkan：`X2_GPUTIME=1`（每帧 GPU 毫秒数）、`X2_PS_MEDIUMP=0`、`X2_DXT565=0` 与 GL 相同。Vulkan 和 Metal 也会绘制 FPS 和触控叠加层。Metal：确定性的回归帧与 GL 逐像素一致。`X2_DRAWLOG`、`X2_DUMPTEX`（BGRA8 / R8）、`X2_SHADERLOG`（打印 MSL）和 `X2_UPLOADLOG` 都能配合它使用 |
| `X2_VK_VALIDATE=1` | Vulkan，独立播放器（Windows、Linux、Android 应用）：Khronos 的验证层，带同步验证，其消息写入我们的日志（"vulkan validation ..."；每个消息 id 最多 3 次，总共 500 条）。需要该验证层：在 Windows / Linux 上是 [Vulkan SDK](https://vulkan.lunarg.com/sdk/home)；在 Android 上是调试版应用，用 `run-as` 把 `libVkLayer_khronos_validation.so`（Khronos 的 `android-binaries` 发布版）复制到其数据文件夹，并设置 `settings put global enable_gpu_debug_layers 1`、`gpu_debug_app com.typex2.recomp.dev`、`gpu_debug_layers VK_LAYER_KHRONOS_validation`（之后删除这三项）。会慢好几倍 |
| `X2_VSYNC=1` / `X2_NOPRESENT=1` | 垂直同步呈现 / 从不呈现（无界面运行、隐藏窗口；加上 `SDL_AUDIO_DRIVER=dummy` 可静音） |
| `X2_BB_SCALE=n` | 以 n× 渲染后台缓冲区（默认：能放进 1280×1024 的最大倍数，所以 640×480 的游戏得到 2×；Gouketsuji 为 1×，因为它按自己的分辨率生成 sprite） |
| `X2_HD=0` / `=1` | Type X2 游戏使用 SD 模式（640×480）或 HD（1280×720 / 1280×768）；默认 HD，但 Android 上的 Samurai Shodown: Edge of Destiny 除外（SD）。游戏根据 I/O 板功能列表中的第一项来决定是否使用 HD，所以要使用 SD 时，模拟的 I/O 板会把投币输入排在最前面。SSF4 AE、BlazBlue CT 和 Samurai Shodown EoD 在 SD 下排出 4:3 的画面；KOF XII（16:9）、BlazBlue CS 和 Persona 4 Arena（5:3）在黑边之间绘制宽屏画面，前端只显示这一条带（`x2_picture_height`）。KOF XIII 只有 1280×768，其他游戏只有 640×480 |
| `X2_ASPECT=stretch` / `4:3` / `16:9` | 画面在窗口中的形状：拉伸填满，或固定形状；默认为画面本身的比例（三个渲染器都支持，`gfx_present_fit`；RetroArch core 不适用，那里使用 RetroArch 自己的宽高比设置） |
| `X2_DISPLAY_MODE=640x480[@60]` | 全屏时把显示器切换到它所支持的最接近的模式（例如以游戏分辨率运行的 CRT）；默认为桌面的模式 |
| `X2_EXCLUSIVE=0` | Windows、OpenGL：未选择显示模式时的全屏改为覆盖屏幕的无边框窗口（默认：以桌面模式独占全屏；旧版 AMD 驱动在无边框窗口下会闪烁，[#19](https://github.com/PabloVSouza/typex2-recomp/issues/19)） |
| `X2_DISCORD=0` | 关闭 Discord Rich Presence（桌面播放器：默认情况下，运行着 Discord 桌面应用的玩家的个人资料会通过其本地套接字 / 管道显示游戏和游玩时间；`discord.c`）；由启动器的 设置 → 常规 写入。`X2_NOPRESENT` 时也关闭 |
| `X2_FULLSCREEN=1` | 不带 `--game-lib` 启动的 x2-player（参见[启动器](Launcher.md#playing-without-the-launcher)）：以全屏启动，与 `-f` 相同；启动器会把它写进为这种情况保存的设置中 |
| `X2_DATA=<folder>` | 启动器的数据文件夹，供启动器和不带 `--game-lib` 启动的 x2-player 使用（播放器也接受 `--data <folder>`）；默认：便携模式的、用户选择的或操作系统的应用数据文件夹（[数据文件夹](Launcher.md#the-data-folder)） |
| `X2_SCENE_SCALE=<0.5-1>` | 可选：以该比例渲染游戏自己的渲染目标和深度缓冲区（3D 场景及其特效），以减少 GPU 工作；与后台缓冲区同尺寸的（HUD、全屏 pass）以及较小的保持原尺寸。测试平板上 HD 模式的 Samurai Shodown EoD：`0.75` 可保持 60 fps（GPU 12.7 ms，对比 16.5） |
| `X2_NO_S3TC=1` | 在 CPU 上解码 DXT 纹理（在不支持 S3TC 的 GPU 上为默认） |
| `X2_FONT=file.ttc` | 在没有 CoreText 的平台上用于 GDI 文本的字体（默认：Noto Sans CJK） |
| `X2_AUDIOLOG=1` | 每 2 s 输出一次音频峰值电平 |
| `X2_AUDIO_DUMP=<file.wav>` | 把游戏混音的所有内容（声音、影片、音乐）写入 32 位浮点立体声 WAV；即使运行被强行终止也可读取。用 ffmpeg 的 `astats` 测量它 |
| `X2_SOUNDFONT=<file.sf2>` | 用于 MIDI 音乐（DirectMusic：Chaos Breaker）的 General MIDI SoundFont，替代游戏构建中内嵌的那个 |
| CMake `-DX2_FN_TRACE=ON` / `-DX2_WATCH=ON` + `X2_WATCH=lo-hi` | 函数入口环形记录 / 存储观察点 |
| CMake `-DX2_TSO=0/1/2` | ARM 上的客体内存顺序：无 / 完整 TSO / 仅 release 存储（Android 默认） |
| CMake `-DX2_GEN_OPT=n` | 生成代码的优化级别（Android 默认 2，桌面 1） |
