<!-- translated from docs/Architecture.md at dbe9f70 -->

# 架构

> **本译文对应 2026-12-18 的英文版。** 本页可能不是最新版本，最准确、最新的信息请参阅[英文页面](../Architecture.md)。 <!-- i18n-notice -->

```
game.exe ──x2recomp──► games/<id>/gen/*.c ──clang──► x2gen_<id> (objects) ─┬─► x2-<id> (desktop executable)
                                                                           ├─► x2-<size>-<entry>.so (game pack for the Android app)
runtime/ (C): memory, threads, Win32/D3D9/DSound/DirectShow,               └─► typex2_libretro (all games)
              JVS I/O, GL renderer; SDL3 or libretro platform layer
```

## 重编译器（`recompiler/`，Rust，Capstone） {#recompiler-recompiler-rust-capstone}

1. **发现**（`discover.rs`）。从入口点、导出函数、重定位的代码指针以及已知的表模式出发做递归下降，找出每一个函数。
   - MSVC CRT 的 `_trandisp` 描述符会成为入口点。
   - 已知函数之间的空隙会被当作候选尝试，每处一次。
   - 发现阶段仍然漏掉的代码，会在运行时以 "jump to unknown
     guest address" 的形式出现。传入 `--entry 0xADDR`，或者让发现阶段学会这种模式。
2. **提升（lifting）**（`lift.rs`，SSE 和 MMX 在 `lift_vec.rs`）。每个 x86 函数变成一个 C 函数。
   - **寄存器和标志位。** 通用寄存器和 EFLAGS 都是 C 局部变量；编译器会删掉无用的标志位计算。
   - **FPU 和向量。** x87 用 double 建模；SSE 和 MMX 使用 union。
   - **调用。** 直接调用就是 C 调用；间接调用经过运行时的分派器。
3. **标志位分析**（`Lifter::analyze_flag_exports`）：
   - *标志位导出者*是调用者会读取其标志位的被调用函数，例如 MSVC
     CRT 的 x87 辅助函数。
   - *标志位导入者*是读取调用者所设标志位的函数，例如 MSVC `/RTC` 的 `_RTC_CheckEsp`。它们的调用者在调用前把标志位溢出保存，被调用者在入口处重新载入。
4. **原生实现与补丁。**
   - 热点库例程按字节识别，并替换为 `runtime/src/natives.c` 中的 C 版本：zlib `inflate_fast`、一个字节填充函数，以及 BlazBlue 的两个 sprite RLE 解压函数。
   - 字节补丁修正在运行时下行为不对的地方，例如 SSF4 帧率限制器的自旋等待。
   - `--no-natives` 则改为提升原始代码。
5. **输出**写到 `games/<id>/gen/`：`funcs_*.c`、`funcs.h`、`table.c`，
   以及列出不支持指令的 `report.txt`。被误读为代码的数据会在那里显示为 `outsb` / `insd` / `aas`，无害。

`tools/lifttest` 将 lifter 与 Unicorn 对比，做差分测试。

## 运行时（`runtime/`，C11） {#runtime-runtime-c11}

| 部分 | 文件 |
|---|---|
| 客体内存：预留 4 GiB、PE 加载、导入绑定 | `mem.c`、`loader.c`（`hle_modules[]` 把 DLL 名映射到表） |
| 线程、同步、间接调用的分派器 | `thread.c`、`dispatch.c`、`hle/k32_sync.c` |
| Win32 | `hle/k32_*.c`、`hle/user32.c`、`hle/gdi32.c`…… |
| Direct3D 9、D3DX、effect | `hle/d3d9.c`、`hle/d3dx9.c`、`hle/d3dx_effect.c`、`gfx/fx.c` |
| shader 翻译 | `gfx/sm3_glsl.c`（字节码 → GLSL / MSL / Vulkan GLSL）、`gfx/d3dasm.c`（汇编，ps_1_x → ps_2_0）、`gfx/hlsl_glsl.c`（HLSL 源码）、`gfx/glsl_spv.c`（Vulkan GLSL → SPIR-V，无需外部编译器） |
| 固定功能管线 | `gfx/ffp.c`：FVF → 顶点声明，顶点格式和纹理阶段状态 → 生成的 vs_2_0 / ps_2_0 字节码（在 `hle/d3d9.c` 中按状态缓存）；它的常量放在保留寄存器中（c248-c252，ps c222），在游戏下一次用自己的 shader 绘制之前，这些寄存器会恢复为游戏自己的值 |
| 渲染器 | `gfx/gfx_gl*.c`：客体每帧录制命令，在平台线程上回放 |
| 声音、影片 | `hle/dsound.c`、`hle/dmusic.c`（MIDI 音乐）、`hle/xact.c`、`hle/dshow.c`、`video_ffmpeg.c` |
| 输入 | `jvs.c`（I/O 板）、`padmap.c`（手柄、`X2_PAD`、`X2_INPUT`） |
| 前端 | `platform_sdl.c`（独立版）、`platform_libretro.c`（core）、`boot.c`（共享的启动流程） |
| 性能分析 | `prof.c`（`X2_PROF`），平台层中的帧节奏 / GPU 计时器 |

HLE 函数遵循同一种模式：
- 签名为 `static void Name(X2Cpu *c)`；
- 用 `ARG(n)` 读取参数，用 `RET(v)` 返回结果；
- 连同其 stdcall 参数个数列在模块的 `X2Hle` 表中。

## 线程与帧 {#threads-and-frames}

- **客体线程。** 每个客体线程都是一个宿主线程，它们并行运行。
- **帧。** 游戏的主线程录制每一帧。在独立应用中，平台线程用渲染器（Metal、Vulkan 或 GL）回放它。在 core 中，`retro_run` 既负责回放，也负责为客体计时，同时只有一帧在途：客体计算第 N+1 帧时，RetroArch 显示第 N 帧。
- **结束会话。** 客体线程无法被销毁。libretro 卸载时，它们会停在下一次导入调用处；客体地址空间被重新映射为不可访问（页面被释放），在 ELF 平台上 4 KB 及以上的堆块也一样（`heap.c`，core 以 `--wrap=malloc,...` 链接）。一个已停住的线程如果访问它们就会触发错误，并保持停住。
- **切换游戏。** 运行时的状态是全局的，所以第一款之后的每款游戏都在 core 库的一个全新实例中运行（Android：`ANDROID_DLEXT_FORCE_LOAD`；其他平台用一份临时副本），RetroArch 加载的那个实例的 `retro_*` 入口点会转发给它。
- **重置。** 同样：游戏在一个新实例中重新开始。RetroArch 在重置时会保留它的视频上下文，所以正在运行的实例会先销毁自己的 Vulkan 对象并释放其内存（`gfx_vk_release`），新实例接管这个上下文而不是重新申请一个，被替换的实例则把 RetroArch 的上下文回调转发给它。

## 即时存档 {#save-states}

`savestate.c`；玩家视角的说明见[即时存档](Save-States.md)。

- **存档包含什么。** 生成的代码在每次调用前后都会把客体寄存器溢出到线程的 `X2Cpu` 中，所以在导入调用处，一个线程的客体状态就是它的 `X2Cpu` 加上客体内存。一个存档包含：
  - 每一个已分配的客体页面，以及区域映射和堆链表；
  - 每个线程的寄存器；
  - 句柄表：事件、互斥体和信号量及其状态，文件及其路径和偏移；
  - COM 对象的引用计数；
  - D3D9 设备的状态、DirectSound 缓冲区的播放状态，以及客体时钟。
- **它无法包含什么。** 线程所在的每个客体函数，都是其宿主栈上的一个 C 栈帧。因此，存档只能恢复到宿主栈上持有相同生成代码栈帧链（返回地址，按模块相对地址比较）的线程中。句柄和 COM 对象背后的宿主对象（纹理、缓冲区）也不会被保存：存档需要在创建它的那次运行中使用。存档创建之后被释放的对象会保留一段时间（最多 4096 个 `keep` 对象；它们的客体内存照常释放），因此读档时可以把它们找回来。
- **停住线程。** 每个线程都必须停在一个可复现的位置，否则读档时就找不到它们处于存档所记录的位置。
  - 呈现帧的线程只在 Present 中停住（`gfx_present`，也包括它等待渲染器和前端的地方）。它在那里可能持有临界区。
  - 其他线程会继续运行，直到它停住为止，因为它可能需要它们来完成这一帧。然后它们停在各自等待的地方，不持有任何临界区。
  - 在进入临界区时被阻塞的线程算作已停住。它的栈帧链会在阻塞之前记录下来。
  - 读档时会等待每个线程到达存档中记录的栈帧链和临界区。位于别处的工作线程会在之后的帧重试。
- **前端。** 播放器在一个工作线程中把存档保存到文件（F5 / F7，`X2_STATE_AT`）。core 在 RetroArch 的线程上于内存中序列化。它报告 `SINGLE_SESSION`，并拒绝每帧一次的存档（倒带、run-ahead）。

## libretro core {#the-libretro-core}

- **链接。** 每款游戏生成的代码被部分链接成一个符号已本地化的目标文件。每款游戏一个 `X2GameTables` 描述符，标明是哪款游戏。
- **选择游戏。** core 根据传给它的 `game.exe` 的 PE 头来选择游戏。

## 限制 {#limits}

- **即时存档**只能在创建它的那次运行中、在同一画面上读取，并且不能在影片播放期间读取（见上文）。
- **结构化异常**（`RaiseException`、C++ `throw`）不会分派给客体。
- **内存顺序。** 客体线程真正并行运行。在 ARM 上，共享的（非栈）客体存储是 release 存储（开启 `X2_TSO=1` 时加载为 acquire），所以依赖 x86 内存顺序的代码（游戏的自旋锁）仍然正确。
- **GDI 文本**在 Android 上使用 stb_truetype：粗体只加粗一个像素，所以看起来比 macOS（CoreText）上细。
- **D3DX effect：**`Get*Array`、参数块和 `CloneEffect` 尚未实现，游戏调用它们时会以带名字的错误停止。

各游戏的问题见每款游戏的页面（[游戏状态](Game-Status.md)）。
