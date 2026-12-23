<!-- translated from docs/Game-Status.md at 733af81 -->

# 게임 현황

> **2026-12-23 기준 번역입니다.** 이 페이지는 최신이 아닐 수 있습니다. 가장 정확한 최신 정보는 [영어 페이지](../Game-Status.md)를 참고하세요. <!-- i18n-notice -->

NESiCAxLive 타이틀을 포함해 Taito Type X, Type X+, Type X2 보드에서 보존된 모든
게임의 진행 상황입니다. 각 게임에는 플레이 가능, 계획됨, 아직 시작 안 함 중 하나의
상태가 있습니다.

목록에는 현재 PC 하드웨어에서 실행되는 것으로 알려진 게임만 들어 있습니다. 기준은
2026년 11월에 확인한 [TeknoParrot 호환성 목록](https://teknoparrot.com/en/Compatibility)과
그 목록의 게임별 보드입니다. 출시 연도는 Wikipedia의
[Taito Type X](https://en.wikipedia.org/wiki/Taito_Type_X) 문서에서 가져왔습니다.
원래 하드웨어에만 존재하는 게임은 제외했습니다. 여기에 들어가야 할 게임을 알고
계신가요? 이슈를 열어 주세요.

## 상태 단계 {#status-levels}

| 단계 | 의미 |
|---|---|
| **플레이 가능** | 어트랙트 모드, 코인 / 시작, 캐릭터 선택, 전체 대전이 60 fps로 동작하며 알려진 차단 문제가 없음. |
| **플레이 가능, 문제 있음** | 처음부터 끝까지 플레이되지만, 게임 페이지에 적힌 문제가 있음(속도 저하, 빠진 기능). |
| **부팅됨** | 어트랙트 모드나 메뉴까지는 가지만, 게임플레이가 불완전하거나 깨져 있음. |
| **계획됨** | 다음 포팅 대상으로 선정됨; 필요한 사항을 해당 페이지에서 조사함. |
| 시작 안 함 | 아직 개발하지 않음. |

플랫폼:
- **macOS**: 독립 실행형 SDL3 실행 파일(`build/x2-<id>`).
- **Android 앱**: 게임 팩을 실행하는 Type X2 앱(`com.typex2.recomp`, Android용 런처). ES-DE에서도 실행됩니다.
- **RetroArch**: `typex2_libretro` core.

결과는 두 대의 [테스트 기기](Hardware.md#test-devices)에서 얻었습니다: macOS용으로
Apple M3 Pro를 탑재한 Mac, Android용으로 Samsung Galaxy Tab A11(8 GB / 128 GB,
Mali-G57 MC2).

## 지원 게임 {#supported-games}

| 게임 | 보드 | 연도 | `games/` id | macOS | Android 앱 | RetroArch (Android) | 페이지 |
|---|---|---|---|---|---|---|---|
| The King of Fighters XII | Type X2 | 2009 | `kof12` | 플레이 가능 | 플레이 가능 | 플레이 가능 | [KOF XII](Game-KOF-XII.md) |
| The King of Fighters XIII | Type X2 | 2010 | `kof13` | 플레이 가능 | 플레이 가능 | 플레이 가능 | [KOF XIII](Game-KOF-XIII.md) |
| The King of Fighters XIII Climax | Type X2 | 2012 | `kof13cl` | 플레이 가능 | 플레이 가능 | 플레이 가능 | [KOF XIII Climax](Game-KOF-XIII-Climax.md) |
| Super Street Fighter IV Arcade Edition | Type X2 | 2010 | `ssf4ae` | 플레이 가능 | 플레이 가능 | 플레이 가능 | [SSF4 AE](Game-SSF4-AE.md) |
| BlazBlue: Continuum Shift | Type X2 | 2009 | `bbcs` | 플레이 가능 | 플레이 가능 | 플레이 가능 | [BlazBlue CS](Game-BlazBlue-CS.md) |
| BlazBlue: Calamity Trigger | Type X2 | 2008 | `bbct` | 플레이 가능 | 플레이 가능 | 플레이 가능, 문제 있음 | [BlazBlue CT](Game-BlazBlue-CT.md) |
| The King of Fighters '98 Ultimate Match | Type X | 2008 | `kof98um` | 플레이 가능 | 플레이 가능 | 플레이 가능 | [KOF '98 UM](Game-KOF-98-UM.md) |
| The King of Fighters: Maximum Impact Regulation A | Type X2 | 2007 | `kofmira` | 플레이 가능 | 플레이 가능 | 대전 60 fps(스크립트 실행) | [KOF MI Regulation A](Game-KOF-MI-Regulation-A.md) |
| Samurai Shodown: Edge of Destiny | Type X2 | 2008 | `sse` | 아케이드 모드 진행(스크립트 실행: 승리, 패배, 컨티뉴) | 대전 동작, 60 fps(SD 모드) | 대전 60 fps(스크립트 실행) | [Samurai Shodown EoD](Game-Samurai-Shodown-EoD.md) |
| Gouketsuji Ichizoku Matsuri Senzo Kuyou | Type X2 (NESiCAxLive) | 2012 | `goketsuji` | 플레이 가능 | 플레이 가능 | 테스트 안 함 | [Gouketsuji Matsuri](Game-Gouketsuji-Matsuri.md) |
| The King of Fighters 2002 Unlimited Match | Type X2 (NESiCAxLive) | 2011 | `kof2002um` | 플레이 가능 | 플레이 가능 | 테스트 안 함 | [KOF 2002 UM](Game-KOF-2002-UM.md) |
| The King of Fighters '98 Ultimate Match Final Edition | Type X2 (NESiCAxLive) | 2011 | `kof98umfe` | 플레이 가능 | 플레이 가능 | 테스트 안 함 | [KOF '98 UM FE](Game-KOF-98-UM-FE.md) |
| Chaos Breaker | Type X | 2004 | `chaosbreaker` | 플레이 가능 | 플레이 가능 | 테스트 안 함 | [Chaos Breaker](Game-Chaos-Breaker.md) |
| Persona 4 The Ultimate in Mayonaka Arena | Type X2 (NESiCAxLive) | 2012 | `p4u` | 플레이 가능 | 플레이 가능 | 테스트 안 함 | [Persona 4 Arena](Game-Persona-4-Arena.md) |

지원하는 모든 게임은 같은 RetroArch core와 같은 Android 앱에 들어 있습니다. 둘 다
실행 파일(`game.exe`, KOF '98 UM은 `launcher.exe`)로 게임을 식별합니다.

## 테스트한 실행 파일 {#tested-executables}

게임을 테스트할 때 쓴 실행 파일의 SHA-256입니다. 런처는 실행 파일의 크기와 진입점으로 게임을 알아보므로, 해시가 다른 사본도 목록에 나올 수 있습니다. 그런 사본은 다른 리비전이거나 패치된 빌드일 수 있고, 테스트한 것에서는 나지 않는 크래시가 날 수 있습니다(패치된 KOF '98 UM `launcher.exe`는 리컴파일러가 본 적 없는 코드로 점프합니다). 게임이 크래시하면 먼저 해시를 비교하세요:

- Windows(PowerShell, 게임 폴더에서): `Get-FileHash game.exe`
- macOS: `shasum -a 256 game.exe`
- Linux와 Android(Termux): `sha256sum game.exe`

| 게임 | 파일 | SHA-256 |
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

한 폴더에 `game.exe`와 `launcher.exe`가 모두 있으면(BlazBlue: Calamity Trigger, Samurai Shodown: Edge of Destiny, Super Street Fighter IV Arcade Edition), 플레이어는 `game.exe`를 실행합니다.

## Type X2 라이브러리 {#type-x2-library}

| 게임 | 연도 | 상태 |
|---|---|---|
| Battle Fantasia | 2007 | 시작 안 함 |
| **BlazBlue: Calamity Trigger** | 2008 | **플레이 가능, 문제 있음** |
| **BlazBlue: Continuum Shift** | 2009 | **플레이 가능** |
| Chase H.Q. 2 | 2007 | 시작 안 함 |
| Cyber Diver | 2009 | 시작 안 함 |
| D1GP Arcade | 2007 | 시작 안 함 |
| Darius Burst: Another Chronicle | 2010 | 시작 안 함 |
| Elevator Action Death Parade | 2009 | 시작 안 함 |
| Gaia Attack 4 | 2010 | 시작 안 함 |
| Gouketsuji Ichizoku: Senzo Kuyou | 2009 | 시작 안 함 |
| Haunted Museum | 2009 | 시작 안 함 |
| Haunted Museum II | 2010 | 시작 안 함 |
| **The King of Fighters: Maximum Impact Regulation A** | 2007 | **플레이 가능** |
| **The King of Fighters XII** | 2009 | **플레이 가능** |
| **The King of Fighters XIII** | 2010 | **플레이 가능** |
| **The King of Fighters XIII Climax** | 2012 | **플레이 가능** |
| Music Gun Gun! 2 | 2011 | 시작 안 함 |
| Samurai Shodown: Edge of Destiny (Samurai Spirits Sen) | 2008 | 대전 동작(macOS, Android) |
| Senko no Ronde Duo - Dis-United Order | 2009 | 시작 안 함 |
| Sonic Blast Heroes | 2011 | 시작 안 함 |
| Street Fighter IV | 2008 | 시작 안 함 |
| Super Street Fighter IV Arcade Edition (Ver.1.0) | 2010 | 시작 안 함 |
| **Super Street Fighter IV Arcade Edition (Export)** | 2010 | **플레이 가능, 문제 있음** |
| Super Street Fighter IV Arcade Edition Ver.2012 | 2011 | 시작 안 함 |
| Wacky Races | 2009 | 시작 안 함 |

## NESiCAxLive 라이브러리 {#nesicaxlive-library}

NESiCAxLive는 Type X2 기판용 Taito의 다운로드 서비스였습니다(2010년부터).
이 빌드들은 위의 디스크 / HDD 릴리스와는 다른 로더가 필요할 수 있습니다.

| 게임 | 연도 | 상태 |
|---|---|---|
| 3D Cosplay Mahjong | — | 시작 안 함 |
| Akai Katana Shin | 2012 | 시작 안 함 |
| Aquapazza: Aquaplus Dream Match | 2011 | 시작 안 함 |
| Arcana Heart 2 | 2012 | 시작 안 함 |
| Arcana Heart 3 Love Max Six Stars!!!!!! | 2014 | 시작 안 함 |
| BlazBlue: Central Fiction | 2015 | 시작 안 함 |
| BlazBlue: Chrono Phantasma | 2012 | 시작 안 함 |
| BlazBlue: Continuum Shift II | 2010 | 시작 안 함 |
| Chaos Breaker | 2012 | 시작 안 함 |
| Chaos Code: New Sign of Catastrophe | 2013 | 시작 안 함 |
| Crimzon Clover | 2013 | 시작 안 함 |
| Daemon Bride - Additional Gain | 2011 | 시작 안 함 |
| Dark Awake: The King Has No Name | 2012 | 시작 안 함 |
| Do Not Fall: Run For Your Drink | 2013 | 시작 안 함 |
| Dragon Dance | 2011 | 시작 안 함 |
| Elevator Action | 2014 | 시작 안 함 |
| EN-Eins Perfektewelt | 2012 | 시작 안 함 |
| Exception | 2011 | 시작 안 함 |
| **Gouketsuji Ichizoku Matsuri Senzo Kuyou** | 2012 | **플레이 가능** |
| Homura | 2012 | 시작 안 함 |
| Hyper Street Fighter II: The Anniversary Edition | 2014 | 시작 안 함 |
| Ikaruga | 2013 | 시작 안 함 |
| **The King of Fighters '98 Ultimate Match Final Edition** | 2011 | **플레이 가능** |
| **The King of Fighters 2002 Unlimited Match** | 2011 | **플레이 가능** |
| The King of Fighters XIII Climax | 2013 | 시작 안 함 |
| Magical Beat | 2012 | 시작 안 함 |
| Nitroplus Blasterz: Heroines Infinite Duel | 2015 | 시작 안 함 |
| **Persona 4: The Ultimate in Mayonaka Arena** | 2012 | **플레이 가능** |
| Persona 4: The Ultimax Ultra Suplex Hold | 2013 | 시작 안 함 |
| Psychic Force 2012 | 2012 | 시작 안 함 |
| Puzzle Bobble | 2012 | 시작 안 함 |
| Raiden III | 2012 | 시작 안 함 |
| Raiden IV | 2012 | 시작 안 함 |
| Rastan Saga | — | 시작 안 함 |
| Senko no Ronde Duo - Dis-United Order | 2011 | 시작 안 함 |
| Skullgirls 2nd Encore | 2015 | 시작 안 함 |
| Space Invaders | 2012 | 시작 안 함 |
| Spica Adventure | 2011 | 시작 안 함 |
| Strania -The Stella Machina- | 2011 | 시작 안 함 |
| Street Fighter III 3rd Strike: Fight for the Future | 2014 | 시작 안 함 |
| Street Fighter Zero 3 | 2014 | 시작 안 함 |
| Suggoi! Arcana Heart 2 | 2012 | 시작 안 함 |
| The Rumble Fish 2 | 2012 | 시작 안 함 |
| Tottemo E Mahjong | 2013 | 시작 안 함 |
| Trouble Witches AC | 2012 | 시작 안 함 |
| Ultra Street Fighter IV | 2014 | 시작 안 함 |
| Vampire Savior: The Lord of Vampire | 2014 | 시작 안 함 |

## Type X / Type X+ 라이브러리 {#type-x--type-x-library}

Type X는 같은 OS 계열(32비트 x86의 Windows XP Embedded)을 더 오래된 하드웨어에서
실행합니다: AGP Radeon 9600급 GPU와 Intel 865G 칩셋. 리컴파일러는 그대로 가져다 쓸
수 있을 것입니다. 런타임에는 더 오래된 DirectX 인터페이스(Direct3D 8, DirectDraw)와
보드의 I/O 설정이 필요할 수 있습니다. Type X+는 그래픽 카드가 더 강력한 Type X입니다.

| 게임 | 보드 | 연도 | 상태 |
|---|---|---|---|
| Battle Gear 4 | Type X+ | 2005 | 시작 안 함 |
| Battle Gear 4 Tuned | Type X+ | 2006 | 시작 안 함 |
| **Chaos Breaker** | Type X | 2004 | **플레이 가능** |
| Giga Wing Generations | Type X | 2004 | 시작 안 함 |
| K-On! After School Rhythm Selection | Type X | 2013 | 시작 안 함 |
| **The King of Fighters '98 Ultimate Match** | Type X | 2008 | **플레이 가능** |
| The King of Fighters: Sky Stage | Type X | 2010 | 시작 안 함 |
| New Super Mario Bros. Wii Coin World | Type X | — | 시작 안 함 |
| Raiden III | Type X | 2005 | 시작 안 함 |
| Raiden IV | Type X | 2007 | 시작 안 함 |
| Shikigami no Shiro III | Type X | 2006 | 시작 안 함 |
| Spica Adventure | Type X | 2005 | 시작 안 함 |
| Taisen Hot Gimmick 5: Mirai Eigou | Type X | 2006 | 시작 안 함 |
| Tetris The Grand Master 3: Terror Instinct | Type X | 2005 | 시작 안 함 |
| Trouble Witches AC | Type X | 2009 | 시작 안 함 |
| Valve Limit R | Type X | 2006 | 시작 안 함 |

## 가장 쉬운 다음 포팅 대상 {#easiest-next-ports}

이미 실행되는 타이틀과 같은 방식으로 만든 게임을 먼저 다뤄야 합니다.
- Street Fighter IV와 SSF4 AE Ver.1.0 / Ver.2012는 SSF4 AE의 엔진을 공유합니다.
- BlazBlue: Continuum Shift II는 Continuum Shift의 엔진을 공유합니다.
- NESiCAxLive용 KOF XIII Climax는 Climax의 엔진을 공유합니다.
