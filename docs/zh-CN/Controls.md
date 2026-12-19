<!-- translated from docs/Controls.md at 924783b -->

# 操作

> **本译文对应 2026-12-19 的英文版。** 本页可能不是最新版本，最准确、最新的信息请参阅[英文页面](../Controls.md)。 <!-- i18n-notice -->

## 键盘（独立应用） {#keyboard-standalone-app}

两名玩家共用一个键盘。每名玩家的按键相当于一个手柄：八个按钮键对应手柄的正面键
和肩键，所以它们按下的是游戏的手柄布局所指定的按键（见下文，或你在启动器中设置的
自己的布局），每款游戏都能用上它的全部按键。

| 按键 | 玩家 1 | 玩家 2 |
|---|---|---|
| 移动 | W A S D | 方向键 |
| 按钮，上排（手柄 X Y R1 L1） | U I O P | 小键盘 7 8 9 − |
| 按钮，下排（手柄 A B R2 L2） | J K L ; | 小键盘 4 5 6 + |
| 开始 / 投币 | 1 / 5 | 2 / 6 |

在 KOF 中，这样就是 A C (A+B) (A+C) 在上、B D (C+D) (B+D) 在下；在 SSF4 中是
LP MP HP 在上、LK MK HK 在下。在启动器的游戏页面可以更改按键（按键设置，键盘
标签页：点击一个键，再按下新的键），保存为 `X2_KEYS`（参见
[调试](Debugging.md#switches)）。

| 按键 | |
|---|---|
| F2 / F1 | 测试 / 服务 |
| F5 / F7 | 保存状态 / 读取状态（一个存档位；参见[即时存档](Save-States.md)） |
| F9 | 捕获：记录下一帧的每一次绘制 |
| F10 | FPS 显示 |
| F11 / F12 / Esc | 全屏 / 截图 / 退出 |

## 手柄 {#pads}

- **玩家。** 手柄对应玩家 1-2。
- **Select / Back**（除非 `X2_PAD` 把它设为别的功能；参见[机台与街机编码器](#cabinets-and-arcade-encoders)）：
  - 按下：投币。
  - 按住 2 s：测试菜单（每款游戏用自己的按键确认菜单项：KOF Maximum Impact Regulation A 在子页面中用 C；参见各游戏页面）。
  - 与 Start 同按（独立应用）：退出。
- **L3 / R3** 保留给前端的快捷键。
- **触屏。** 在没有连接手柄的触摸屏上，会出现一个带有游戏按键的屏幕手柄，拳在上、
  脚在下：KOF 是 A C 在上、B D 在下（轻拳和重拳在上，轻脚和重脚在下），SSF4 是
  LP MP HP 在上、LK MK HK 在下，BlazBlue 是 A B C 在上、D 在下，
  Samurai Shodown EoD 是 A B C 在上、R 在下。横屏时它叠加在画面上；竖屏握持时，
  画面移到上方，摇杆和按键位于画面下方。
  Neo Geo 布局把 A B C D 排成一排；自定义布局可以把八个按钮（两排各四个）分别设为
  一个按键或一个组合键（在启动器的游戏设置、RetroArch core 的选项中，或用
  `X2_TOUCH_BUTTONS`）。COIN 和 START 位于底部中间。

### 默认布局 {#default-layouts}

每款游戏都以其家用机版本的手柄布局开始（如果有家用机版本），所以玩起来和在 PS3 或
Xbox 360 上一样。

| 游戏 | 布局 |
|---|---|
| KOF XII / XIII / XIII Climax / '98 UM / '98 UM FE / 2002 UM / Maximum Impact RA | KOF XII / XIII 的 Xbox 360 和 PS3 手柄布局，所有 KOF 都相同：A（轻拳）在 Square / X，C（重拳）在 Triangle / Y，B（轻脚）在 Cross / A，D（重脚）在 Circle / B。L1 = A+C，L2 = B+D，R1 = A+B（回避），R2 = C+D（吹飞攻击）。 |
| SSF4 AE | LP MP HP 在 Y X R1，LK MK HK 在 B A R2。L1 = 三拳同按，L2 = 三脚同按。 |
| BlazBlue CS / CT, Chaos Breaker | BlazBlue CS 的 PS3 手柄布局：A 在 Square / X，B 在 Triangle / Y，C 在 Circle / B，D 在 Cross / A。R1 = B+C（投技），R2 = A+B（屏障），L1 = A+B+C，L2 = A+B+C+D。 |
| Persona 4 Arena | 它的 PS3 / Xbox 360 手柄布局：A（轻攻击）在 Square / X，B（重攻击）在 Cross / A，C（轻 Persona）在 Triangle / Y，D（重 Persona）在 Circle / B。肩键与 BlazBlue 相同。 |
| Samurai Shodown EoD | 与 BlazBlue 相同，用 R 代替 D：A B C 在 Square Triangle Circle，R 在 Cross。R1 = B+C，R2 = A+B，L1 = A+B+C，L2 = A+B+C+R。 |
| Gouketsuji Ichizoku Matsuri | 与 KOF 相同，A B C D 对应 LP LK HP HK：LP 在 Square / X，HP 在 Triangle / Y，LK 在 Cross / A，HK 在 Circle / B。L1 = LP+HP，L2 = LK+HK，R1 = LP+LK，R2 = HP+HK。 |

### `X2_PAD` {#x2_pad}

`X2_PAD=<pad button>=<cabinet buttons>,...` 用于更改布局。它可以写在环境变量中，
或写在游戏文件夹的 `x2.env` 里。在 Android 上，应用的设置界面（从主屏幕打开）会
替你写入下面的预设。
- **手柄按键：** `south east west north l1 r1 l2 r2 l3 r3`，以及 `back start misc p1-p4`；没有已知布局的控制器用 `b0`-`b31`（参见[机台与街机编码器](#cabinets-and-arcade-encoders)）。
- **机台按键：**

| 值 | 含义 |
|---|---|
| `a`-`f` | KOF 的 A-D，外加面板上两个备用按钮 E F（SHOT3 和 SHOT6；KOF 2002 UM：SHOT5、SHOT6） |
| `1`-`6` | 机台的 SHOT1-6 |
| `t` / `v` | 测试 / 服务 |
| `k` / `s` | 投币（长按：测试菜单）/ 开始 |
| `-` | 无 |

多个值写在一起，表示按一个键同时按下多个按键（`r2=123`）。在 KOF 中，`e` 和 `f`
发送面板上的两个备用按钮，适合想把六个键都放到手柄上的玩家，例如把 E 放在 L1、
F 放在 R1，替代默认的 A+C 和 A+B：

```
X2_PAD=west=a,south=b,north=c,east=d,l1=e,l2=bd,r1=f,r2=cd
```

按键排列为 L1 Y X R1 / L2 B A R2 的 8 键摇杆：

```
# SSF4 AE
X2_PAD=l1=123,west=1,north=2,r1=3,l2=456,south=4,east=5,r2=6
# BlazBlue CS / CT, Chaos Breaker, Persona 4 Arena, Samurai Shodown EoD (R in place of D)
X2_PAD=l1=1,west=2,north=3,r1=123,l2=4,south=23,east=12,r2=1234
# KOF (A C over B D)
X2_PAD=l1=a,west=c,north=cd,r1=bcd,l2=b,south=d,east=ab,r2=abc
# Gouketsuji Ichizoku Matsuri (punches over kicks; north HP+HK, east LP+LK, R1 LK+HP+HK, R2 LP+LK+HP)
X2_PAD=l1=1,west=2,north=25,r1=245,l2=4,south=5,east=14,r2=124
```

`X2_PAD2` 以相同的语法为玩家 2（第二个手柄，以及键盘上玩家 2 的按键）指定单独的
布局；没有设置时，玩家 2 使用 `X2_PAD`。

**启动器的 设置 → 控制器** 为所有游戏统一设置一次操作：每名玩家的控制器（已连接的
某个控制器，按名称指定，或者键盘：`X2_PLAYER1` / `X2_PLAYER2`）、它的按键名称、
布局（使用游戏默认布局的手柄，或者街机摇杆：一排 4 键、3 + 3、4 + 4、LB / LT 在前的
4 + 4）、每类游戏的按键（KOF 等、Street Fighter IV、BlazBlue 等；玩家 2 与玩家 1
相同或单独设置），以及两名玩家的键盘按键，它们以各自玩家的颜色画在一个键盘上。
所有游戏都跟随这些设置，除非在游戏页面上开启了 *为此游戏单独设置*，而单独设置也以
这些设置为起点；设置 → 控制器 中列出这些游戏，并可以让它们重新跟随这些设置。
启动器把结果写入每款游戏的 `x2.env`（标注为来自控制器设置），因此 ES-DE、
RetroArch 以及单独启动的 `x2-player` 也都能用上。

启动器的游戏页面无需手动输入即可编辑布局：选择一个预设，点击图中手柄上的某个按钮并
选择它的功能，或者点击某个动作旁边的 分配，再按下要用的手柄按键。图中使用你的手柄的
按键名称（Xbox 或 PlayStation，在你按下手柄上的某个按键后自动识别，也可以手动选择），
并点亮你按住的按键。对于街机摇杆，在 *你的控制器* 下选择它的布局（一排 4 键、3 + 3、
4 + 4，或每排以 LB / LT 开头的 4 + 4）：图中随即显示摇杆，*使用此游戏的布局* 会把
游戏的按键排到它的各排按钮上（即上面的 8 键配置，其他布局也是同样的思路）。4 键摇杆
在图中按从左到右发送 A B X Y 绘制。整个布局保存为一行 `X2_PAD`。

在 RetroArch 中，按键重映射叠加在其上生效，与 FBNeo 完全相同。

### 机台与街机编码器 {#cabinets-and-arcade-encoders}

机台，或接在编码器（Zero Delay、Xin-Mo、手柄模式下的 Brook 或 I-PAC 板）上的自制摇杆，都不需要
fork 本项目：

- **投币和开始与其他按键一样。** `k` 是投币（长按 2 秒：测试菜单），`s` 是开始，因此面板上的 COIN
  和 START 按键可以放在接线所在的任何位置：`X2_PAD=b8=k,b9=s`。除非这一行把它们设为别的功能，
  Back / Select 和 Start 仍是投币和开始（`back=-` 可以空出 Back）。
- **测试和服务**（`t`、`v`）也可以放在任何按键上，用作操作员面板。
- **SDL 没有映射的编码器**同样可用：播放器把它当作普通摇杆打开，用帽子开关（没有时用前两个轴）作为
  摇杆，并按编码器的编号把按键称为 `b0`、`b1`……打开时日志会说明（"no gamepad mapping: raw,
  12 buttons as b0-b11"）。启动器的*分配*也能读取它们：按下分配，再按面板上的按键。
- **查找按键编号**用 `X2_PADLOG=1`：每次按下都会记录按键名称以及它发送给游戏的内容。
- **两个编码器，两名玩家：** `X2_PLAYER1` / `X2_PLAYER2` 按名称分别选择（设置 → 控制器可以从列表中选）；
  `X2_PAD2` 为玩家 2 设置单独的布局。

一个面板在 `b0`-`b7` 上有八个按键，COIN 在 `b8`，START 在 `b9`，以 A C 在上、B D 在下的方式玩
KOF XIII：

```
X2_PAD=b0=a,b1=c,b4=b,b5=d,b8=k,b9=s
```

在 RetroArch core 中，Select 和 Start 也同样跟随 `back` 和 `start`。手柄的额外按键也有名称：
`back`、`start`、`misc`（Share / 麦克风）和背键 `p1`-`p4`。

## 机台按键编号 {#cabinet-button-numbers}

| 游戏 | SHOT1 | SHOT2 | SHOT3 | SHOT4 | SHOT5 | SHOT6 |
|---|---|---|---|---|---|---|
| KOF XII / XIII / Climax / '98 UM / '98 UM FE | A | C | — | B | D | — |
| KOF 2002 UM | A | B | C | D | — | — |
| SSF4 AE | LP | MP | HP | LK | MK | HK |
| BlazBlue CS / CT, Chaos Breaker, Persona 4 Arena | A | B | C | D | — | — |
| Samurai Shodown EoD | A | B | C | R | — | — |
| Gouketsuji Ichizoku Matsuri | LP | HP | — | LK | HK | — |

## 脚本输入（`X2_INPUT`） {#scripted-input-x2_input}

`X2_INPUT="600:c,606:-,700:s"` 在指定的帧按下按键：

| 键 | 含义 |
|---|---|
| `c` | 投币 |
| `s` | 开始 |
| `u d l r` | 摇杆 |
| `a b x y 5 6` | 机台的 SHOT1-6 |
| `t` / `v` | 测试 / 服务 |
| `p` | F9 捕获 |
| `-` | 松开所有按键 |

大写字母（`C S U D L R A B X Y`）控制玩家 2。它在两种前端中都能使用，自动化测试就是
用它进入角色选择和对战的。
