<!-- translated from docs/Porting-a-Game.md at 4f5b983 -->

# 移植一款游戏

> **本译文对应 2026-12-18 的英文版。** 本页可能不是最新版本，最准确、最新的信息请参阅[英文页面](../Porting-a-Game.md)。 <!-- i18n-notice -->

以下是移植这六款受支持游戏所需的步骤。请牢记[项目规则](../../CLAUDE.md)：只用项目的语言（C、Rust、TypeScript、shell），git 中不放任何受版权保护的内容，并且绝不往游戏文件夹里写东西。

## 1. 重编译 {#1-recompile}

```sh
cmake --build build --target x2recomp
build/recompiler/x2recomp "<game dir>/game.exe" games/<id>/gen
```

- **检查 `report.txt`。** 它列出不支持的指令。`outsb` /
  `insd` / `aas` 来自被误读为代码的数据，无害。
- **不要把 `x2recomp` 的输出用管道接到 `head`。** SIGPIPE 会让它中途停止，之后 `funcs.h` 和 `table.c` 就会不一致。

## 2. 构建 {#2-build}

1. 在 `runtime/CMakeLists.txt` 的 `if(game STREQUAL ...)` 链中添加游戏的标签。
2. 配置并构建：

```sh
cmake -S . -B build && cmake --build build --target x2-<id>
```

## 3. 无界面运行并补全导入函数 {#3-run-headless-and-fill-in-imports}

```sh
cd "<game dir>"
SDL_AUDIO_DRIVER=dummy X2_NOPRESENT=1 X2_SHOT=300,600 X2_SHOT_PATH=$TMPDIR/s.png \
    /path/to/build/x2-<id> . -vv
```

- **缺失的导入函数。** `-vv` 会列出它们（"unimplemented import DLL!Name"）。
  第一次调用其中之一时游戏会停止，并给出调用者。在对应的 `runtime/src/hle/*.c` 表中实现它。
- **新的 DLL 版本。** DLL 的新版本（`d3dx9_31.dll`……）是 `hle_modules[]`（`loader.c`）和 `fake_modules[]`
  （`hle/k32_misc.c`）中的一个别名。
- **跟着游戏的代码走。** 在猜测某个协议之前，先读读游戏做了什么。把 `game.exe` 的反汇编和生成的 C 代码并排对照，能回答大多数问题。

## 4. 输入 {#4-inputs}

- **找到按键布局。** 打开游戏测试菜单中的 INPUT TEST。
  `X2_INPUT=900:t,910:-,...` 可以用脚本操作测试开关和按钮。
- **如果 I/O 板始终没有启动**，看看游戏是如何打开它的。BlazBlue
  CT 在 JVS 之前会先与一个 I/O 板控制器通信，而且它的 I/O 线程每一帧都会挂起自己。
- 如果面板不像 KOF 那样，**在 `padmap.c` 中添加默认手柄布局**。为 8 键摇杆记录 `X2_PAD` 行。

## 5. Android {#5-android}

1. 把游戏加入 `X2_GAMES` 并构建 core：
   `cmake --build build-android --target typex2_libretro`。单纯的
   `cmake --build build-android` **不会**重新构建 core。
2. 把游戏复制到 `ROMs/arcade/<Game>.x2/`。
3. 用 `X2_PACELOG` 和 `X2_PROF` 测量。参见
   [Android 与 RetroArch](Android-and-RetroArch.md)。

## 6. 回归检查与文档 {#6-regression-check-and-docs}

- **重编译器的改动。** 对重编译器做任何改动后，重新生成每款游戏的 `gen/`。
- **检查其他游戏。** 至少检查它们的 attract 模式（待机演示）。当某个改动不应改变输出时，对一个确定性画面（标题、角色选择）做逐像素一致的截图对比。
- **更新文档：**
  - 该游戏的页面和[游戏状态](Game-Status.md)；
  - README 的游戏表格，新开关则更新[调试](Debugging.md#switches)；
  - `CLAUDE.md`（游戏表格）。
- **提交并推送。**
