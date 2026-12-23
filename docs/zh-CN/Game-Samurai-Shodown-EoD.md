<!-- translated from docs/Game-Samurai-Shodown-EoD.md at 733af81 -->

# Samurai Shodown: Edge of Destiny

> **本译文对应 2026-12-23 的英文版。** 本页可能不是最新版本，最准确、最新的信息请参阅[英文页面](../Game-Samurai-Shodown-EoD.md)。 <!-- i18n-notice -->

![在 typex2-recomp 中运行的 Samurai Shodown: Edge of Destiny](../images/sse.jpg)

Samurai Shodown: Edge of Destiny（サムライスピリッツ閃，*侍魂 闪*），SNK Playmore，
2008，Taito Type X2。`games/sse`。测试使用的 `game.exe` 的 SHA-256 为 `8a004756dc9ee6807738275e0fe247d14339265cb72b98008dc4bfc71555e3ab`（参见[测试过的可执行文件](Game-Status.md#tested-executables)）。

**状态：对战可运行**（macOS 和 Android，脚本输入）。带动画的演示模式、投币和开始、
角色选择、剧情画面和对战都能运行，舞台、卡通着色的角色及其阴影都能渲染：在 macOS 上
以游戏的 HD 模式（1280×720）60 fps 运行，在 Android 测试平板上以其 SD 模式（640×480）
60 fps 运行，应用和 RetroArch 中都是如此。已加入启动器和 Android 应用。在 macOS 上一次
脚本驱动的街机模式（EASY，一回合）赢了两场，输了第三场，续关后再次选择角色继续战斗；
之后的舞台、头目和结局脚本无法到达，有待真人通关。

## 操作 {#controls}

机台有四个按键，A B C R（SHOT1-4）：与 BlazBlue 相同的面板，手柄布局也相同，只是
用 R 代替 D（[操作](Controls.md)）。

## 血 {#blood}

血默认关闭，并且测试菜单的 GAME SETTING 只有在游戏保存过设置（`sv/CONFIG.BIN`）之后
才会列出 BLOOD。这是游戏本身的工作方式，而不是重编译隐藏了什么。要打开它：

1. 打开测试菜单，然后进入 GAME SETTING，再选 SAVE & EXIT。第一次保存会创建设置文件。
2. 重启游戏并再次打开 GAME SETTING：现在 CONTINUE 下面列出了 BLOOD。按右把它设为
   ON，然后 SAVE & EXIT。

## 文件 {#files}

游戏文件夹需要 `game.exe`：运行时重编译的是它，而不是 `launcher.exe`。网格和纹理在
`Bin/` 中（`.K2MP` 归档），编译好的特效在 `Shader/` 中，动画在 `Bin/MOVIE` 中（WMV；
`J_SD` 中是 SD 版本）。

## 需要做的工作 {#what-it-needed}

- **HD 模式。** 启动时游戏查看 I/O 板功能列表中的第一项功能：奇数代码（如开关输入
  0x01）选择 HD，即 1280×720 并使用 HD 动画；否则以 SD，即 640×480（4:3）运行。模拟
  的 I/O 板先列出开关输入，因此游戏以 HD 运行；要用 SD，则先列出投币输入：这是
  Android 上的默认设置，因为在测试平板上一帧 HD 对战需要约 16.5 ms 的 GPU 时间（3D
  场景为 1152×648），屏幕显示 35-40 fps；SD 约需 11 ms。在 `x2.env` 中用 `X2_HD=1` /
  `X2_HD=0` 选择。提供的显示模式包括 1280×720。
- **I/O 板的启动。** 常见的 `game.exe` 副本把设置 I/O 板轮询的调用（`main` 中的
  0x40117a）和等待首个回复的部分替换成了 NOP，于是 `main` 在任何轮询之前就读取开关，
  游戏总是以 SD 运行。重编译器在识别出这些字节时会恢复原始指令（`lift.rs` 中的
  `PATCHES`）。
- **`.X` 网格。** 舞台是 `.X` 网格：`D3DXLoadMeshFromXInMemory` 把二进制 `.X` 文件
  （模板、法线、纹理坐标、顶点颜色、材质、`DeclData`）读入一个 `ID3DXMesh`，游戏调用
  其 `DrawSubset`（`hle/d3dx_mesh.c`）。
- **特效状态。** 不带 `D3DXFX_DONOTSAVESTATE` 的 `ID3DXEffect::Begin` 会保存各 pass
  会改变的设备状态，`End` 再恢复它们，与 D3DX 相同。
- **D3D9 着色器数学。** 角色的着色器会加上一个点光源，没有光源时其 1/范围为无穷大；
  硬件的 `cmp` 不经运算就选中另一侧，但翻译把两侧混合了，inf × 0 让角色变黑。`cmp` /
  `cnd` 现在改为选择（用布尔向量的 `mix`），并且 `pow(0, 0)` 与 D3D9 硬件一样为 1。
- **阴影贴图。** 角色的阴影采样一张深度纹理，在 Type X2 的 NVIDIA GPU 上返回经过
  过滤的深度比较结果。Metal 也这样做（为每个绑定到深度纹理的采样器生成着色器变体，
  使用 `sample_compare`），Vulkan 和 OpenGL 同样如此（`sampler2DShadow`）。游戏把
  采样器的边框设为 1.0f 的位模式，即贴图之外深度为 1（受光照）：比较采样器把边框的
  红色通道当作深度。舞台还会以同样的边框读取贴图的颜色副本（深度在红色通道）：作为
  颜色那是 0.5 的红色，但这样会让位于光源范围一半以外的背景全都处在阴影中（一个随角色
  移动的暗色形状），因此每个渲染器都按游戏的本意返回白色。透明黑曾让贴图外的地面
  到处都是暗的，形成一个跟着角色走的亮方块。在驱动支持 `VK_EXT_custom_border_color`
  时，其他边框颜色在 Vulkan 上也是精确的。
- **帧限制器。** 每次 `Present` 之前，游戏会睡眠到上一次 `Present` 返回后经过 1/60
  秒。运行时自己控制 `Present` 的节奏；在 RetroArch 中，`Present` 在前端的帧开始时
  返回，于是核心的每一帧都要为游戏等满 1/60 秒。重编译器把限制器的速率设为 0，游戏
  将其视为不限制。
- **Direct3D 枚举。** 游戏的 DXUT 风格枚举会丢弃 caps 中带
  `D3DPMISCCAPS_NULLREFERENCE` 的设备；现在 caps 不再设置它，并且只存在 HAL 设备。
- **DirectInput。** `joyGetNumDevs` 像 Windows 一样返回 16（驱动支持的摇杆数）；返回
  0 会让游戏的 DirectInput 初始化失败。
- **DirectSound 通知。** 游戏向缓冲区请求 `IDirectSoundNotify`，释放后再次请求：通知
  接口现在像 DirectSound 中一样与缓冲区共享引用计数，而不是被释放后再次交出。
- **交换链。** `GetSwapChain` / `GetNumberOfSwapChains`：设备的唯一一条交换链。
- 较小的 HLE：空的注册表（找不到键）、`GetAdaptersInfo`、窗口位置和热键、内存 DC、
  D3DX 数学（`D3DXMatrixLookAtRH`、`D3DXMatrixPerspectiveFovRH`、
  `D3DXMatrixAffineTransformation`、四元数、`D3DXVec3Hermite`……）、
  `D3DXFillTexture`、`D3DXFrameFind`、`D3DXCreateEffectFromFileA`、非 Ex 的纹理
  加载函数。

游戏只在这个 `game.exe` 不会运行的代码中打开 `Dic32.dll`（一个智能卡读卡器客户端）。

## 已知问题 {#known-issues}

- **动画闪烁**曾在 Android 上出现：单帧黑屏，有些运行中每分钟几次，另一些运行中完全
  没有。它们显示的是黑色画面上的覆盖层，正如 Vulkan present 只清屏而没有 blit 时的
  样子；present 现在用一个 pass 绘制画面（这也去掉了 Mali GPU 上 4:3 画面旁的一块
  垃圾数据）。此后再未见到，但闪烁从未能按需复现。
- **Android 上的 HD**（`X2_HD=1`）：在测试平板上一帧对战需要约 16.5 ms 的 GPU 时间，
  因此对战大多保持 60 fps，在大型动画（回合开始）时掉帧。`X2_SCENE_SCALE=0.75` 以
  75% 渲染 3D 场景（HUD 保持原尺寸）：12.7 ms，全程 60 fps。
- **过场声音**（在 Linux 上报告，
  [#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)）：在街机模式中，第二
  个舞台之后的过场对白会中断，对战开始时又恢复。尚未复现。
