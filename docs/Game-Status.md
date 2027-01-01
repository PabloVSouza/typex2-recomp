# Game status

Progress for every preserved game on the Taito Type X, Type X+ and Type X2
boards, including NESiCAxLive titles. Each game has a status: playable,
planned, or not started yet.

The list includes only games known to run on PC hardware today. The
reference is the [TeknoParrot compatibility list](https://teknoparrot.com/en/Compatibility),
read November 2026, and its board for each game. Release years come from
Wikipedia's [Taito Type X](https://en.wikipedia.org/wiki/Taito_Type_X)
article. Games that only exist on the original hardware are left out. Know a
game that belongs here? Please open an issue.

## Status levels

| Level | Meaning |
|---|---|
| **Playable** | Attract mode, coin / start, character select and full matches at 60 fps, with no known blocker. |
| **Playable, issues** | Plays start to finish, with problems listed on the game's page (slowdown, missing feature). |
| **Boots** | Reaches attract mode or a menu, but gameplay is incomplete or broken. |
| **Planned** | Chosen as a next port; its requirements are researched on its page. |
| Not started | Not developed yet. |

Platforms:
- **macOS**: the standalone SDL3 executable (`build/x2-<id>`).
- **Android app**: the Type X2 app (`com.typex2.recomp`, the launcher on Android) playing game packs, also launched by ES-DE.
- **RetroArch**: the `typex2_libretro` core.

Results come from the two [test devices](Hardware.md#test-devices): a Mac
with an Apple M3 Pro for macOS, and a Samsung Galaxy Tab A11 (8 GB / 128 GB,
Mali-G57 MC2) for Android.

## Supported games

| Game | Board | Year | `games/` id | macOS | Android app | RetroArch (Android) | Page |
|---|---|---|---|---|---|---|---|
| The King of Fighters XII | Type X2 | 2009 | `kof12` | Playable | Playable | Playable | [KOF XII](Game-KOF-XII.md) |
| The King of Fighters XIII | Type X2 | 2010 | `kof13` | Playable | Playable | Playable | [KOF XIII](Game-KOF-XIII.md) |
| The King of Fighters XIII Climax | Type X2 | 2012 | `kof13cl` | Playable | Playable | Playable | [KOF XIII Climax](Game-KOF-XIII-Climax.md) |
| Super Street Fighter IV Arcade Edition | Type X2 | 2010 | `ssf4ae` | Playable | Playable | Playable | [SSF4 AE](Game-SSF4-AE.md) |
| BlazBlue: Continuum Shift | Type X2 | 2009 | `bbcs` | Playable | Playable | Playable | [BlazBlue CS](Game-BlazBlue-CS.md) |
| BlazBlue: Calamity Trigger | Type X2 | 2008 | `bbct` | Playable | Playable | Playable, issues | [BlazBlue CT](Game-BlazBlue-CT.md) |
| The King of Fighters '98 Ultimate Match | Type X | 2008 | `kof98um` | Playable | Playable | Playable | [KOF '98 UM](Game-KOF-98-UM.md) |
| The King of Fighters: Maximum Impact Regulation A | Type X2 | 2007 | `kofmira` | Playable | Playable | Fights at 60 fps (scripted) | [KOF MI Regulation A](Game-KOF-MI-Regulation-A.md) |
| Samurai Shodown: Edge of Destiny | Type X2 | 2008 | `sse` | Arcade runs (scripted: wins, losses, continue) | Fights run, 60 fps (SD mode) | Fights at 60 fps (scripted) | [Samurai Shodown EoD](Game-Samurai-Shodown-EoD.md) |
| Gouketsuji Ichizoku Matsuri Senzo Kuyou | Type X2 (NESiCAxLive) | 2012 | `goketsuji` | Playable | Playable | not tested | [Gouketsuji Matsuri](Game-Gouketsuji-Matsuri.md) |
| The King of Fighters 2002 Unlimited Match | Type X2 (NESiCAxLive) | 2011 | `kof2002um` | Playable | Playable | not tested | [KOF 2002 UM](Game-KOF-2002-UM.md) |
| The King of Fighters '98 Ultimate Match Final Edition | Type X2 (NESiCAxLive) | 2011 | `kof98umfe` | Playable | Playable | not tested | [KOF '98 UM FE](Game-KOF-98-UM-FE.md) |
| Chaos Breaker | Type X | 2004 | `chaosbreaker` | Playable | Playable | not tested | [Chaos Breaker](Game-Chaos-Breaker.md) |
| Persona 4 The Ultimate in Mayonaka Arena | Type X2 (NESiCAxLive) | 2012 | `p4u` | Playable | Playable | not tested | [Persona 4 Arena](Game-Persona-4-Arena.md) |
| Arcana Heart 3 LOVE MAX SIX STARS!!!!!! | Type X2 (NESiCAxLive) | 2014 | `ah3` | Fights run | Fights run, 60 fps | not tested | [Arcana Heart 3](Game-Arcana-Heart-3.md) |

Every supported game ships in the same RetroArch core and the same Android
app. Both identify the game from its executable (`game.exe`, or `launcher.exe`
for KOF '98 UM).

## Tested executables

The executables the games were tested with, by SHA-256. The launcher recognises a game by the
size and entry point of its executable, so a copy with a different hash can still be offered.
It may then be another revision or a patched build, which can crash where the tested one does
not (a patched KOF '98 UM `launcher.exe` jumps into code the recompiler never saw). If a game
crashes, compare its hash first:

- Windows (PowerShell, in the game folder): `Get-FileHash game.exe`
- macOS: `shasum -a 256 game.exe`
- Linux and Android (Termux): `sha256sum game.exe`

| Game | File | SHA-256 |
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
| Arcana Heart 3 LOVE MAX SIX STARS!!!!!! | `game.exe` | `3e532387ceee5cd46c7bd98886db6de5326fb64f28ce7b54c64c7a87bbfdcaee` |

Where a folder holds both `game.exe` and `launcher.exe` (BlazBlue: Calamity Trigger, Samurai
Shodown: Edge of Destiny, Super Street Fighter IV Arcade Edition), the player runs `game.exe`.

## Type X2 library

| Game | Year | Status |
|---|---|---|
| Battle Fantasia | 2007 | Not started |
| **BlazBlue: Calamity Trigger** | 2008 | **Playable, issues** |
| **BlazBlue: Continuum Shift** | 2009 | **Playable** |
| Chase H.Q. 2 | 2007 | Not started |
| Cyber Diver | 2009 | Not started |
| D1GP Arcade | 2007 | Not started |
| Darius Burst: Another Chronicle | 2010 | Not started |
| Elevator Action Death Parade | 2009 | Not started |
| Gaia Attack 4 | 2010 | Not started |
| Gouketsuji Ichizoku: Senzo Kuyou | 2009 | Not started |
| Haunted Museum | 2009 | Not started |
| Haunted Museum II | 2010 | Not started |
| **The King of Fighters: Maximum Impact Regulation A** | 2007 | **Playable** |
| **The King of Fighters XII** | 2009 | **Playable** |
| **The King of Fighters XIII** | 2010 | **Playable** |
| **The King of Fighters XIII Climax** | 2012 | **Playable** |
| Music Gun Gun! 2 | 2011 | Not started |
| Samurai Shodown: Edge of Destiny (Samurai Spirits Sen) | 2008 | Fights run (macOS, Android) |
| Senko no Ronde Duo - Dis-United Order | 2009 | Not started |
| Sonic Blast Heroes | 2011 | Not started |
| Street Fighter IV | 2008 | Not started |
| Super Street Fighter IV Arcade Edition (Ver.1.0) | 2010 | Not started |
| **Super Street Fighter IV Arcade Edition (Export)** | 2010 | **Playable, issues** |
| Super Street Fighter IV Arcade Edition Ver.2012 | 2011 | Not started |
| Wacky Races | 2009 | Not started |

## NESiCAxLive library

NESiCAxLive was Taito's download service for Type X2 cabinets (2010 on).
These builds may need a different loader than the disc / HDD releases above.

| Game | Year | Status |
|---|---|---|
| 3D Cosplay Mahjong | — | Not started |
| Akai Katana Shin | 2012 | Not started |
| Aquapazza: Aquaplus Dream Match | 2011 | Not started |
| Arcana Heart 2 | 2012 | Not started |
| Arcana Heart 3 Love Max Six Stars!!!!!! | 2014 | Fights run (macOS, Android app): [page](Game-Arcana-Heart-3.md) |
| BlazBlue: Central Fiction | 2015 | Not started |
| BlazBlue: Chrono Phantasma | 2012 | Not started |
| BlazBlue: Continuum Shift II | 2010 | Not started |
| Chaos Breaker | 2012 | Not started |
| Chaos Code: New Sign of Catastrophe | 2013 | Not started |
| Crimzon Clover | 2013 | Not started |
| Daemon Bride - Additional Gain | 2011 | Not started |
| Dark Awake: The King Has No Name | 2012 | Not started |
| Do Not Fall: Run For Your Drink | 2013 | Not started |
| Dragon Dance | 2011 | Not started |
| Elevator Action | 2014 | Not started |
| EN-Eins Perfektewelt | 2012 | Not started |
| Exception | 2011 | Not started |
| **Gouketsuji Ichizoku Matsuri Senzo Kuyou** | 2012 | **Playable** |
| Homura | 2012 | Not started |
| Hyper Street Fighter II: The Anniversary Edition | 2014 | Not started |
| Ikaruga | 2013 | Not started |
| **The King of Fighters '98 Ultimate Match Final Edition** | 2011 | **Playable** |
| **The King of Fighters 2002 Unlimited Match** | 2011 | **Playable** |
| The King of Fighters XIII Climax | 2013 | Not started |
| Magical Beat | 2012 | Not started |
| Nitroplus Blasterz: Heroines Infinite Duel | 2015 | Not started |
| **Persona 4: The Ultimate in Mayonaka Arena** | 2012 | **Playable** |
| Persona 4: The Ultimax Ultra Suplex Hold | 2013 | Not started |
| Psychic Force 2012 | 2012 | Not started |
| Puzzle Bobble | 2012 | Not started |
| Raiden III | 2012 | Not started |
| Raiden IV | 2012 | Not started |
| Rastan Saga | — | Not started |
| Senko no Ronde Duo - Dis-United Order | 2011 | Not started |
| Skullgirls 2nd Encore | 2015 | Not started |
| Space Invaders | 2012 | Not started |
| Spica Adventure | 2011 | Not started |
| Strania -The Stella Machina- | 2011 | Not started |
| Street Fighter III 3rd Strike: Fight for the Future | 2014 | Not started |
| Street Fighter Zero 3 | 2014 | Not started |
| Suggoi! Arcana Heart 2 | 2012 | Not started |
| The Rumble Fish 2 | 2012 | Not started |
| Tottemo E Mahjong | 2013 | Not started |
| Trouble Witches AC | 2012 | Not started |
| Ultra Street Fighter IV | 2014 | Not started |
| Vampire Savior: The Lord of Vampire | 2014 | Not started |

## Type X / Type X+ library

Type X runs the same OS family (Windows XP Embedded on 32-bit x86) on older
hardware: an AGP Radeon 9600-class GPU and an Intel 865G chipset. The
recompiler should carry over as is. The runtime may need older DirectX
interfaces (Direct3D 8, DirectDraw) and the board's I/O setup. Type X+ is
Type X with a stronger graphics card.

| Game | Board | Year | Status |
|---|---|---|---|
| Battle Gear 4 | Type X+ | 2005 | Not started |
| Battle Gear 4 Tuned | Type X+ | 2006 | Not started |
| **Chaos Breaker** | Type X | 2004 | **Playable** |
| Giga Wing Generations | Type X | 2004 | Not started |
| K-On! After School Rhythm Selection | Type X | 2013 | Not started |
| **The King of Fighters '98 Ultimate Match** | Type X | 2008 | **Playable** |
| The King of Fighters: Sky Stage | Type X | 2010 | Not started |
| New Super Mario Bros. Wii Coin World | Type X | — | Not started |
| Raiden III | Type X | 2005 | Not started |
| Raiden IV | Type X | 2007 | Not started |
| Shikigami no Shiro III | Type X | 2006 | Not started |
| Spica Adventure | Type X | 2005 | Not started |
| Taisen Hot Gimmick 5: Mirai Eigou | Type X | 2006 | Not started |
| Tetris The Grand Master 3: Terror Instinct | Type X | 2005 | Not started |
| Trouble Witches AC | Type X | 2009 | Not started |
| Valve Limit R | Type X | 2006 | Not started |

## Easiest next ports

Games built the same way as titles that already run should come first:
- Street Fighter IV and SSF4 AE Ver.1.0 / Ver.2012 share SSF4 AE's engine.
- BlazBlue: Continuum Shift II shares Continuum Shift's engine.
- KOF XIII Climax for NESiCAxLive shares Climax's engine.
