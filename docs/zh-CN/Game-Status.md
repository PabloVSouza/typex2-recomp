<!-- translated from docs/Game-Status.md at 733af81 -->

# 游戏状态

> **本译文对应 2026-12-23 的英文版。** 本页可能不是最新版本，最准确、最新的信息请参阅[英文页面](../Game-Status.md)。 <!-- i18n-notice -->

Taito Type X、Type X+ 和 Type X2 主板上每款保存下来的游戏的进展，包括
NESiCAxLive 作品。每款游戏都有一个状态：可玩、已计划或尚未开始。

列表只包含目前已知能在 PC 硬件上运行的游戏。参考来源是
[TeknoParrot 兼容性列表](https://teknoparrot.com/en/Compatibility)
（2026 年 11 月查阅）及其中每款游戏的主板。发行年份来自维基百科的
[Taito Type X](https://en.wikipedia.org/wiki/Taito_Type_X) 条目。只存在于
原始硬件上的游戏不在其列。知道哪款游戏应该列在这里？欢迎提交 issue。

## 状态等级 {#status-levels}

| 等级 | 含义 |
|---|---|
| **可玩** | 演示模式、投币 / 开始、角色选择和完整对战均为 60 fps，没有已知的阻碍问题。 |
| **可玩，有问题** | 能从头玩到尾，但游戏页面上列有问题（掉帧、缺少功能）。 |
| **可启动** | 能进入演示模式或菜单，但游戏过程不完整或有故障。 |
| **已计划** | 已选为下一个移植目标；其需求已在其页面上调研。 |
| 未开始 | 尚未开发。 |

平台：
- **macOS**：独立的 SDL3 可执行文件（`build/x2-<id>`）。
- **Android 应用**：Type X2 应用（`com.typex2.recomp`，即 Android 上的启动器），运行游戏包，也可由 ES-DE 启动。
- **RetroArch**：`typex2_libretro` core。

结果来自两台[测试设备](Hardware.md#test-devices)：macOS 用的是搭载 Apple M3 Pro
的 Mac，Android 用的是 Samsung Galaxy Tab A11（8 GB / 128 GB，Mali-G57 MC2）。

## 已支持的游戏 {#supported-games}

| 游戏 | 主板 | 年份 | `games/` id | macOS | Android 应用 | RetroArch（Android） | 页面 |
|---|---|---|---|---|---|---|---|
| The King of Fighters XII | Type X2 | 2009 | `kof12` | 可玩 | 可玩 | 可玩 | [KOF XII](Game-KOF-XII.md) |
| The King of Fighters XIII | Type X2 | 2010 | `kof13` | 可玩 | 可玩 | 可玩 | [KOF XIII](Game-KOF-XIII.md) |
| The King of Fighters XIII Climax | Type X2 | 2012 | `kof13cl` | 可玩 | 可玩 | 可玩 | [KOF XIII Climax](Game-KOF-XIII-Climax.md) |
| Super Street Fighter IV Arcade Edition | Type X2 | 2010 | `ssf4ae` | 可玩 | 可玩 | 可玩 | [SSF4 AE](Game-SSF4-AE.md) |
| BlazBlue: Continuum Shift | Type X2 | 2009 | `bbcs` | 可玩 | 可玩 | 可玩 | [BlazBlue CS](Game-BlazBlue-CS.md) |
| BlazBlue: Calamity Trigger | Type X2 | 2008 | `bbct` | 可玩 | 可玩 | 可玩，有问题 | [BlazBlue CT](Game-BlazBlue-CT.md) |
| The King of Fighters '98 Ultimate Match | Type X | 2008 | `kof98um` | 可玩 | 可玩 | 可玩 | [KOF '98 UM](Game-KOF-98-UM.md) |
| The King of Fighters: Maximum Impact Regulation A | Type X2 | 2007 | `kofmira` | 可玩 | 可玩 | 对战 60 fps（脚本测试） | [KOF MI Regulation A](Game-KOF-MI-Regulation-A.md) |
| Samurai Shodown: Edge of Destiny | Type X2 | 2008 | `sse` | 街机模式可运行（脚本测试：胜利、失败、接关） | 对战可运行，60 fps（SD 模式） | 对战 60 fps（脚本测试） | [Samurai Shodown EoD](Game-Samurai-Shodown-EoD.md) |
| Gouketsuji Ichizoku Matsuri Senzo Kuyou | Type X2 (NESiCAxLive) | 2012 | `goketsuji` | 可玩 | 可玩 | 未测试 | [Gouketsuji Matsuri](Game-Gouketsuji-Matsuri.md) |
| The King of Fighters 2002 Unlimited Match | Type X2 (NESiCAxLive) | 2011 | `kof2002um` | 可玩 | 可玩 | 未测试 | [KOF 2002 UM](Game-KOF-2002-UM.md) |
| The King of Fighters '98 Ultimate Match Final Edition | Type X2 (NESiCAxLive) | 2011 | `kof98umfe` | 可玩 | 可玩 | 未测试 | [KOF '98 UM FE](Game-KOF-98-UM-FE.md) |
| Chaos Breaker | Type X | 2004 | `chaosbreaker` | 可玩 | 可玩 | 未测试 | [Chaos Breaker](Game-Chaos-Breaker.md) |
| Persona 4 The Ultimate in Mayonaka Arena | Type X2 (NESiCAxLive) | 2012 | `p4u` | 可玩 | 可玩 | 未测试 | [Persona 4 Arena](Game-Persona-4-Arena.md) |

所有已支持的游戏都包含在同一个 RetroArch core 和同一个 Android 应用中。两者都根据
游戏的可执行文件（`game.exe`，KOF '98 UM 则是 `launcher.exe`）识别游戏。

## 测试过的可执行文件 {#tested-executables}

各游戏测试时所用可执行文件的 SHA-256。启动器按可执行文件的大小和入口点识别游戏，所以哈希不同的副本也可能被列出。那可能是另一个修订版或打过补丁的版本，可能在测试版本不会崩溃的地方崩溃（打过补丁的 KOF '98 UM `launcher.exe` 会跳进重编译器从未见过的代码）。如果游戏崩溃，请先比对它的哈希：

- Windows（PowerShell，在游戏文件夹中）：`Get-FileHash game.exe`
- macOS：`shasum -a 256 game.exe`
- Linux 和 Android（Termux）：`sha256sum game.exe`

| 游戏 | 文件 | SHA-256 |
|---|---|---|
| The King of Fighters XII | `game.exe` | `507e057466fd517da90dd19e0fd741d6b630656a352e62570603127f1c8ef395` |
| The King of Fighters XIII | `game.exe` | `48bd1c15976c65cdf059d0fe409af616ac5b443c855e8bf8c84382638ffe6007` |
| The King of Fighters XIII Climax | `game.exe` | `410566560f6cd9ceb1c8cb6e6e5d57a0e26c785694c6884e69ca9be51e98fbb5` |
| Super Street Fighter IV Arcade Edition | `game.exe` | `23b91933652b62d35ce86c268bea4d57f7497d786dd267e266416d8df4203f3e` |
| BlazBlue: Continuum Shift | `game.exe` | `52f22a979460431213ba26c1fa6e59f877cb8b21a5cf466a109a2f1ac5a6c74a` |
| BlazBlue: Calamity Trigger | `game.exe` | `c4d35beddbdc2d86a2ff2b791c911bca9f31100fb7fa70dc05c9118c1c015c47` |
| The King of Fighters '98 Ultimate Match | `launcher.exe` | `34df7228c337bfc37bce881bef384a5bc15136b28c2fd7651c3f99fa03d507fa` |
| The King of Fighters: Maximum Impact Regulation A | `game.exe` | `cc40c926e19f17dd373c87a3d83120cb6c22c2f3ca9b492e28a6178813f6256f` |
| Samurai Shodown: Edge of Destiny | `game.exe` | `8a004756dc9ee6807738275e0fe247d14339265cb72b98008dc4bfc71555e3ab` |
| Gouketsuji Ichizoku Matsuri Senzo Kuyou | `Game.exe` | `49efbf1cc34ce912eec5385224fdd0ea5be9736cd25cf2fb83e59fc5e3bb509d` |
| The King of Fighters 2002 Unlimited Match | `game.exe` | `c13d0bc6cca568d5880ee9c6e9e14f5324c21e52e8798e84bcf1e9928a2ea28d` |
| The King of Fighters '98 Ultimate Match Final Edition | `game.exe` | `61948abaaabb1b4dba9fa443936978e053fef15b741d917f287fea0cb38190ca` |
| Chaos Breaker | `game.exe` | `2bd0d01ebb77d3145e42df401dc10952ac5ffc389f9a97574d3a7301471f3b8f` |
| Persona 4 The Ultimate in Mayonaka Arena | `game.exe` | `c05040a80dc4573dc5b6aee436175f7afffdfacf688cb10659f33c7f803d0326` |

当一个文件夹里同时有 `game.exe` 和 `launcher.exe` 时（BlazBlue: Calamity Trigger、Samurai Shodown: Edge of Destiny、Super Street Fighter IV Arcade Edition），播放器运行 `game.exe`。

## Type X2 游戏库 {#type-x2-library}

| 游戏 | 年份 | 状态 |
|---|---|---|
| Battle Fantasia | 2007 | 未开始 |
| **BlazBlue: Calamity Trigger** | 2008 | **可玩，有问题** |
| **BlazBlue: Continuum Shift** | 2009 | **可玩** |
| Chase H.Q. 2 | 2007 | 未开始 |
| Cyber Diver | 2009 | 未开始 |
| D1GP Arcade | 2007 | 未开始 |
| Darius Burst: Another Chronicle | 2010 | 未开始 |
| Elevator Action Death Parade | 2009 | 未开始 |
| Gaia Attack 4 | 2010 | 未开始 |
| Gouketsuji Ichizoku: Senzo Kuyou | 2009 | 未开始 |
| Haunted Museum | 2009 | 未开始 |
| Haunted Museum II | 2010 | 未开始 |
| **The King of Fighters: Maximum Impact Regulation A** | 2007 | **可玩** |
| **The King of Fighters XII** | 2009 | **可玩** |
| **The King of Fighters XIII** | 2010 | **可玩** |
| **The King of Fighters XIII Climax** | 2012 | **可玩** |
| Music Gun Gun! 2 | 2011 | 未开始 |
| Samurai Shodown: Edge of Destiny (Samurai Spirits Sen) | 2008 | 对战可运行（macOS、Android） |
| Senko no Ronde Duo - Dis-United Order | 2009 | 未开始 |
| Sonic Blast Heroes | 2011 | 未开始 |
| Street Fighter IV | 2008 | 未开始 |
| Super Street Fighter IV Arcade Edition (Ver.1.0) | 2010 | 未开始 |
| **Super Street Fighter IV Arcade Edition (Export)** | 2010 | **可玩，有问题** |
| Super Street Fighter IV Arcade Edition Ver.2012 | 2011 | 未开始 |
| Wacky Races | 2009 | 未开始 |

## NESiCAxLive 游戏库 {#nesicaxlive-library}

NESiCAxLive 是 Taito 面向 Type X2 机台的下载服务（2010 年起）。
这些版本可能需要与上面的光盘 / 硬盘版不同的加载器。

| 游戏 | 年份 | 状态 |
|---|---|---|
| 3D Cosplay Mahjong | — | 未开始 |
| Akai Katana Shin | 2012 | 未开始 |
| Aquapazza: Aquaplus Dream Match | 2011 | 未开始 |
| Arcana Heart 2 | 2012 | 未开始 |
| Arcana Heart 3 Love Max Six Stars!!!!!! | 2014 | 未开始 |
| BlazBlue: Central Fiction | 2015 | 未开始 |
| BlazBlue: Chrono Phantasma | 2012 | 未开始 |
| BlazBlue: Continuum Shift II | 2010 | 未开始 |
| Chaos Breaker | 2012 | 未开始 |
| Chaos Code: New Sign of Catastrophe | 2013 | 未开始 |
| Crimzon Clover | 2013 | 未开始 |
| Daemon Bride - Additional Gain | 2011 | 未开始 |
| Dark Awake: The King Has No Name | 2012 | 未开始 |
| Do Not Fall: Run For Your Drink | 2013 | 未开始 |
| Dragon Dance | 2011 | 未开始 |
| Elevator Action | 2014 | 未开始 |
| EN-Eins Perfektewelt | 2012 | 未开始 |
| Exception | 2011 | 未开始 |
| **Gouketsuji Ichizoku Matsuri Senzo Kuyou** | 2012 | **可玩** |
| Homura | 2012 | 未开始 |
| Hyper Street Fighter II: The Anniversary Edition | 2014 | 未开始 |
| Ikaruga | 2013 | 未开始 |
| **The King of Fighters '98 Ultimate Match Final Edition** | 2011 | **可玩** |
| **The King of Fighters 2002 Unlimited Match** | 2011 | **可玩** |
| The King of Fighters XIII Climax | 2013 | 未开始 |
| Magical Beat | 2012 | 未开始 |
| Nitroplus Blasterz: Heroines Infinite Duel | 2015 | 未开始 |
| **Persona 4: The Ultimate in Mayonaka Arena** | 2012 | **可玩** |
| Persona 4: The Ultimax Ultra Suplex Hold | 2013 | 未开始 |
| Psychic Force 2012 | 2012 | 未开始 |
| Puzzle Bobble | 2012 | 未开始 |
| Raiden III | 2012 | 未开始 |
| Raiden IV | 2012 | 未开始 |
| Rastan Saga | — | 未开始 |
| Senko no Ronde Duo - Dis-United Order | 2011 | 未开始 |
| Skullgirls 2nd Encore | 2015 | 未开始 |
| Space Invaders | 2012 | 未开始 |
| Spica Adventure | 2011 | 未开始 |
| Strania -The Stella Machina- | 2011 | 未开始 |
| Street Fighter III 3rd Strike: Fight for the Future | 2014 | 未开始 |
| Street Fighter Zero 3 | 2014 | 未开始 |
| Suggoi! Arcana Heart 2 | 2012 | 未开始 |
| The Rumble Fish 2 | 2012 | 未开始 |
| Tottemo E Mahjong | 2013 | 未开始 |
| Trouble Witches AC | 2012 | 未开始 |
| Ultra Street Fighter IV | 2014 | 未开始 |
| Vampire Savior: The Lord of Vampire | 2014 | 未开始 |

## Type X / Type X+ 游戏库 {#type-x--type-x-library}

Type X 在更老的硬件上运行同一系列的操作系统（32 位 x86 上的 Windows XP
Embedded）：一块 AGP Radeon 9600 级别的 GPU 和 Intel 865G 芯片组。重编译器应该
可以直接沿用。运行时可能需要更老的 DirectX 接口（Direct3D 8、DirectDraw）以及该
主板的 I/O 设置。Type X+ 是换了更强显卡的 Type X。

| 游戏 | 主板 | 年份 | 状态 |
|---|---|---|---|
| Battle Gear 4 | Type X+ | 2005 | 未开始 |
| Battle Gear 4 Tuned | Type X+ | 2006 | 未开始 |
| **Chaos Breaker** | Type X | 2004 | **可玩** |
| Giga Wing Generations | Type X | 2004 | 未开始 |
| K-On! After School Rhythm Selection | Type X | 2013 | 未开始 |
| **The King of Fighters '98 Ultimate Match** | Type X | 2008 | **可玩** |
| The King of Fighters: Sky Stage | Type X | 2010 | 未开始 |
| New Super Mario Bros. Wii Coin World | Type X | — | 未开始 |
| Raiden III | Type X | 2005 | 未开始 |
| Raiden IV | Type X | 2007 | 未开始 |
| Shikigami no Shiro III | Type X | 2006 | 未开始 |
| Spica Adventure | Type X | 2005 | 未开始 |
| Taisen Hot Gimmick 5: Mirai Eigou | Type X | 2006 | 未开始 |
| Tetris The Grand Master 3: Terror Instinct | Type X | 2005 | 未开始 |
| Trouble Witches AC | Type X | 2009 | 未开始 |
| Valve Limit R | Type X | 2006 | 未开始 |

## 最容易的下一批移植 {#easiest-next-ports}

与已能运行的作品采用相同方式构建的游戏应优先移植：
- Street Fighter IV 以及 SSF4 AE Ver.1.0 / Ver.2012 与 SSF4 AE 共用引擎。
- BlazBlue: Continuum Shift II 与 Continuum Shift 共用引擎。
- NESiCAxLive 版 KOF XIII Climax 与 Climax 共用引擎。
