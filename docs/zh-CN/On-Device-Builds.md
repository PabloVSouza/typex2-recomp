<!-- translated from docs/On-Device-Builds.md at 94cebc6 -->

# 提案：在 Android 设备上构建游戏

> **本译文对应 2026-12-17 的英文版。** 本页可能不是最新版本，最准确、最新的信息请参阅[英文页面](../On-Device-Builds.md)。 <!-- i18n-notice -->

**状态：未定，有待决定。** 这是一个可能的方向，而不是已计划的工作：我们需要决定是否要走这条路。欢迎在 [Discord](https://discord.gg/bEQYMsEe9A) 或
[GitHub issues](https://github.com/PabloVSouza/typex2-recomp/issues) 上发表意见。

## 设想 {#the-idea}

目前，游戏要经由电脑才能到达 Android：[启动器](Launcher.md)在电脑上重编译游戏，并导出 RetroArch core 或应用，然后再复制到设备上。一个自包含的 Android 应用则可以在设备上完成一切：找到游戏文件夹、重编译每款游戏、编译结果并运行，完全不需要电脑。

## 需要什么 {#what-it-takes}

- **Android 上的重编译器。** `x2recomp`（C++20 和 Capstone）以及运行时库（runtime、glslang、FFmpeg）都可以顺利交叉编译到 Android。运行时会以预构建的形式随应用提供，因此设备只需编译每款游戏生成的 C 代码并链接。
- **设备上的 C 编译器。** 应用携带为 Android 构建的 clang 和 lld，大约 150-250 MB（作为应用的一部分，或在首次使用时下载）。Android 不允许应用运行其可写存储中的程序，所以它们以应用原生库的形式提供（APK 中的 `lib*.so`，从原生库文件夹运行），就像 Termux 那样。
- **加载构建出的内容。** 应用从自己的存储中加载它编译出的游戏库，这是 Android 允许的。
- **界面。** 启动器的前端大概可以沿用：Tauri 2 可在 Android 上运行。读取游戏文件夹需要广泛的存储访问权限，现有应用已经具备。
- **RetroArch。** 在设备上构建的 core 仍然需要手动安装（Load Core → Install or Restore a Core）：RetroArch 的文件夹是它私有的。直接加载自己构建结果的独立应用才是自然的目标。

## 风险：设备上的构建时间 {#the-risk-build-time-on-the-device}

每款游戏生成的 C 代码为 24-75 MB（KOF '98 UM 和 BlazBlue CT 最小，KOF MI 和 SSF4 最大）。Apple M3 Pro 编译一款游戏需要一两分钟。测试平板（Helio G99：2 个快核、6 个慢核、8 GB）应该会慢 15-30 倍：估计**每款游戏 30-60 分钟甚至更久**。平板会发热降频，内存也限制了同时能运行多少个编译器。较低的优化级别构建更快，但游戏运行更慢；对于一台勉强维持 60 fps 的设备来说，这一点很重要。

## 成本 {#cost}

几周的工作量，大部分在于打包编译器和设备上的构建流程，构建时间则是悬而未决的风险。

## 决定之前 {#before-deciding}

先做一天的测量：为平板构建 clang，在上面编译一款游戏生成的 C 代码，并在我们使用的各个优化级别下计时（以及记录峰值内存）。如果每款游戏低于大约 20-30 分钟，其余工作就值得去做；如果需要几个小时，这个想法就放弃。
