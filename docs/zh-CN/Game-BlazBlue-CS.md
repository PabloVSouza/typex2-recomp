<!-- translated from docs/Game-BlazBlue-CS.md at 733af81 -->

# BlazBlue: Continuum Shift

> **本译文对应 2026-12-23 的英文版。** 本页可能不是最新版本，最准确、最新的信息请参阅[英文页面](../Game-BlazBlue-CS.md)。 <!-- i18n-notice -->

![在 typex2-recomp 中运行的 BlazBlue: Continuum Shift](../images/bbcs.jpg)

| | |
|---|---|
| 主板 | Type X2（2009，Arc System Works） |
| `games/` id | `bbcs` |
| 状态 | 在 macOS 和 Android 上的 RetroArch 中 **可玩**：开场影片、街机模式和对战模式均为 60 fps。Android 应用未经测试。 |
| 可执行文件 | `game.exe`（`d3dx9_31.dll`） |
| 测试过的 SHA-256 | `52f22a979460431213ba26c1fa6e59f877cb8b21a5cf466a109a2f1ac5a6c74a` (`game.exe`)；参见[测试过的可执行文件](Game-Status.md#tested-executables) |
| 分辨率 | 1280×768（HD）；640×480（SD：上下带黑边的 5:3 画面） |

## 操作 {#controls}

四个按键，A B C D，位于机台的 SHOT1-4。INPUT DEVICE TEST 中称它们为 BUTTON 1-4。

默认布局采用 PS3 版的布局（括号中为 Xbox 的名称）：

| 手柄按键 | 游戏按键 |
|---|---|
| Square (X), Triangle (Y), Circle (B) | A B C |
| Cross (A) | D |
| R1 | B+C（投技） |
| R2 | A+B（屏障） |
| L1 | A+B+C（rapid cancel） |
| L2 | A+B+C+D |

在按键排列为 L1 Y X R1 / L2 B A R2 的 8 键摇杆上：

```
X2_PAD=l1=1,west=2,north=3,r1=123,l2=4,south=23,east=12,r2=1234
```

## 需要做的工作 {#what-it-needed}

- **编译后的 D3DX 效果。**
  - 一个 fx_2_0 解析器和一个 preshader 虚拟机（`gfx/fx.c`）。
  - `ID3DXEffect` 通过设备自己的 vtable 驱动设备（`hle/d3dx_effect.c`）。
  - `tools/fxdump` 列出可执行文件中嵌入的所有效果。
- **Shader。** ps_1_x 字节码在翻译前被改写为 ps_2_0，并带上结果移位修饰符。vs_1/2
  shader 声明所有旧式输出，因为像素 shader 会读取未写入的输出。
- **`StretchRect`** 实现为 GPU blit。
- **开场影片。** 游戏通过它自己的 DirectShow 渲染器 filter 播放影片。运行时把自己的
  RGB24 输出 pin 连接到该 filter，由一个客体线程把帧推入该 filter 的输入 pin。
- **重编译器。** MSVC CRT 的 `_trandisp` 处理函数表成为入口点。
- **加载停顿。**
  - 一个原生的精灵 RLE 展开器，按字节匹配，并已验证逐像素一致。
  - BGRA8 纹理按游戏的字节顺序上传，在采样时交换通道。
  - `UpdateTexture` 直接从源数据上传。
  - 最严重的场景切换停顿从约 430 ms 降到约 230 ms。

## 已知问题 {#known-issues}

- D3DX 效果的 `Get*Array`、参数块和 `CloneEffect` 尚未实现。如果游戏调用它们，会以
  带名称的错误停止；BlazBlue 不会调用。
- 效果不会在 Begin / End 前后保存或恢复设备状态。游戏并不依赖这一点。
- 在平板上，对战之外仍有最长约 230 ms 的加载停顿。
