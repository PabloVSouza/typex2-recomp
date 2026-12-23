<!-- translated from docs/Game-Status.md at 733af81 -->

# Estado dos jogos

> **Tradução de 2026-12-23.** Esta página pode estar desatualizada: a [página em inglês](../Game-Status.md) é a referência mais exata e atual. <!-- i18n-notice -->

Progresso de todos os jogos preservados das placas Taito Type X, Type X+ e
Type X2, incluindo os títulos NESiCAxLive. Cada jogo tem um estado: jogável,
planeado ou ainda não iniciado.

A lista inclui apenas jogos que se sabe correrem hoje em hardware de PC. A
referência é a [lista de compatibilidade do TeknoParrot](https://teknoparrot.com/en/Compatibility),
consultada em novembro de 2026, e a placa que indica para cada jogo. Os anos
de lançamento vêm do artigo da Wikipédia sobre a
[Taito Type X](https://en.wikipedia.org/wiki/Taito_Type_X). Os jogos que só
existem no hardware original ficam de fora. Conhece um jogo que deveria
estar aqui? Abra uma issue.

## Níveis de estado {#status-levels}

| Nível | Significado |
|---|---|
| **Jogável** | Modo attract, moeda / start, seleção de personagens e combates completos a 60 fps, sem nenhum bloqueio conhecido. |
| **Jogável, com problemas** | Joga-se do início ao fim, com problemas listados na página do jogo (abrandamentos, funcionalidade em falta). |
| **Arranca** | Chega ao modo attract ou a um menu, mas a jogabilidade está incompleta ou avariada. |
| **Planeado** | Escolhido como um dos próximos ports; os seus requisitos estão estudados na sua página. |
| Não iniciado | Ainda não desenvolvido. |

Plataformas:
- **macOS**: o executável SDL3 autónomo (`build/x2-<id>`).
- **App Android**: a app Type X2 (`com.typex2.recomp`, o launcher no Android) a jogar pacotes de jogo, também iniciada pelo ES-DE.
- **RetroArch**: o core `typex2_libretro`.

Os resultados vêm dos dois [dispositivos de teste](Hardware.md#test-devices):
um Mac com um Apple M3 Pro para macOS, e um Samsung Galaxy Tab A11 (8 GB /
128 GB, Mali-G57 MC2) para Android.

## Jogos suportados {#supported-games}

| Jogo | Placa | Ano | id em `games/` | macOS | App Android | RetroArch (Android) | Página |
|---|---|---|---|---|---|---|---|
| The King of Fighters XII | Type X2 | 2009 | `kof12` | Jogável | Jogável | Jogável | [KOF XII](Game-KOF-XII.md) |
| The King of Fighters XIII | Type X2 | 2010 | `kof13` | Jogável | Jogável | Jogável | [KOF XIII](Game-KOF-XIII.md) |
| The King of Fighters XIII Climax | Type X2 | 2012 | `kof13cl` | Jogável | Jogável | Jogável | [KOF XIII Climax](Game-KOF-XIII-Climax.md) |
| Super Street Fighter IV Arcade Edition | Type X2 | 2010 | `ssf4ae` | Jogável | Jogável | Jogável | [SSF4 AE](Game-SSF4-AE.md) |
| BlazBlue: Continuum Shift | Type X2 | 2009 | `bbcs` | Jogável | Jogável | Jogável | [BlazBlue CS](Game-BlazBlue-CS.md) |
| BlazBlue: Calamity Trigger | Type X2 | 2008 | `bbct` | Jogável | Jogável | Jogável, com problemas | [BlazBlue CT](Game-BlazBlue-CT.md) |
| The King of Fighters '98 Ultimate Match | Type X | 2008 | `kof98um` | Jogável | Jogável | Jogável | [KOF '98 UM](Game-KOF-98-UM.md) |
| The King of Fighters: Maximum Impact Regulation A | Type X2 | 2007 | `kofmira` | Jogável | Jogável | Combates a 60 fps (com script) | [KOF MI Regulation A](Game-KOF-MI-Regulation-A.md) |
| Samurai Shodown: Edge of Destiny | Type X2 | 2008 | `sse` | O modo arcade corre (com script: vitórias, derrotas, continue) | Os combates correm, 60 fps (modo SD) | Combates a 60 fps (com script) | [Samurai Shodown EoD](Game-Samurai-Shodown-EoD.md) |
| Gouketsuji Ichizoku Matsuri Senzo Kuyou | Type X2 (NESiCAxLive) | 2012 | `goketsuji` | Jogável | Jogável | não testado | [Gouketsuji Matsuri](Game-Gouketsuji-Matsuri.md) |
| The King of Fighters 2002 Unlimited Match | Type X2 (NESiCAxLive) | 2011 | `kof2002um` | Jogável | Jogável | não testado | [KOF 2002 UM](Game-KOF-2002-UM.md) |
| The King of Fighters '98 Ultimate Match Final Edition | Type X2 (NESiCAxLive) | 2011 | `kof98umfe` | Jogável | Jogável | não testado | [KOF '98 UM FE](Game-KOF-98-UM-FE.md) |
| Chaos Breaker | Type X | 2004 | `chaosbreaker` | Jogável | Jogável | não testado | [Chaos Breaker](Game-Chaos-Breaker.md) |
| Persona 4 The Ultimate in Mayonaka Arena | Type X2 (NESiCAxLive) | 2012 | `p4u` | Jogável | Jogável | não testado | [Persona 4 Arena](Game-Persona-4-Arena.md) |

Todos os jogos suportados vêm no mesmo core do RetroArch e na mesma app
Android. Ambos identificam o jogo pelo seu executável (`game.exe`, ou
`launcher.exe` no KOF '98 UM).

## Executáveis testados {#tested-executables}

Os executáveis com que os jogos foram testados, por SHA-256. O launcher reconhece um jogo pelo tamanho e pelo ponto de entrada do executável, por isso também pode propor uma cópia com outro hash. Pode tratar-se de outra revisão ou de uma versão modificada, que pode falhar onde a testada não falha (um `launcher.exe` modificado do KOF '98 UM salta para código que o recompilador nunca viu). Se um jogo falhar, compare primeiro o hash:

- Windows (PowerShell, na pasta do jogo): `Get-FileHash game.exe`
- macOS: `shasum -a 256 game.exe`
- Linux e Android (Termux): `sha256sum game.exe`

| Jogo | Ficheiro | SHA-256 |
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

Quando uma pasta tem ao mesmo tempo `game.exe` e `launcher.exe` (BlazBlue: Calamity Trigger, Samurai Shodown: Edge of Destiny, Super Street Fighter IV Arcade Edition), o player executa o `game.exe`.

## Biblioteca Type X2 {#type-x2-library}

| Jogo | Ano | Estado |
|---|---|---|
| Battle Fantasia | 2007 | Não iniciado |
| **BlazBlue: Calamity Trigger** | 2008 | **Jogável, com problemas** |
| **BlazBlue: Continuum Shift** | 2009 | **Jogável** |
| Chase H.Q. 2 | 2007 | Não iniciado |
| Cyber Diver | 2009 | Não iniciado |
| D1GP Arcade | 2007 | Não iniciado |
| Darius Burst: Another Chronicle | 2010 | Não iniciado |
| Elevator Action Death Parade | 2009 | Não iniciado |
| Gaia Attack 4 | 2010 | Não iniciado |
| Gouketsuji Ichizoku: Senzo Kuyou | 2009 | Não iniciado |
| Haunted Museum | 2009 | Não iniciado |
| Haunted Museum II | 2010 | Não iniciado |
| **The King of Fighters: Maximum Impact Regulation A** | 2007 | **Jogável** |
| **The King of Fighters XII** | 2009 | **Jogável** |
| **The King of Fighters XIII** | 2010 | **Jogável** |
| **The King of Fighters XIII Climax** | 2012 | **Jogável** |
| Music Gun Gun! 2 | 2011 | Não iniciado |
| Samurai Shodown: Edge of Destiny (Samurai Spirits Sen) | 2008 | Os combates correm (macOS, Android) |
| Senko no Ronde Duo - Dis-United Order | 2009 | Não iniciado |
| Sonic Blast Heroes | 2011 | Não iniciado |
| Street Fighter IV | 2008 | Não iniciado |
| Super Street Fighter IV Arcade Edition (Ver.1.0) | 2010 | Não iniciado |
| **Super Street Fighter IV Arcade Edition (Export)** | 2010 | **Jogável, com problemas** |
| Super Street Fighter IV Arcade Edition Ver.2012 | 2011 | Não iniciado |
| Wacky Races | 2009 | Não iniciado |

## Biblioteca NESiCAxLive {#nesicaxlive-library}

O NESiCAxLive era o serviço de transferências da Taito para as máquinas
Type X2 (a partir de 2010). Estas builds podem precisar de um loader diferente
das versões em disco / HDD acima.

| Jogo | Ano | Estado |
|---|---|---|
| 3D Cosplay Mahjong | — | Não iniciado |
| Akai Katana Shin | 2012 | Não iniciado |
| Aquapazza: Aquaplus Dream Match | 2011 | Não iniciado |
| Arcana Heart 2 | 2012 | Não iniciado |
| Arcana Heart 3 Love Max Six Stars!!!!!! | 2014 | Não iniciado |
| BlazBlue: Central Fiction | 2015 | Não iniciado |
| BlazBlue: Chrono Phantasma | 2012 | Não iniciado |
| BlazBlue: Continuum Shift II | 2010 | Não iniciado |
| Chaos Breaker | 2012 | Não iniciado |
| Chaos Code: New Sign of Catastrophe | 2013 | Não iniciado |
| Crimzon Clover | 2013 | Não iniciado |
| Daemon Bride - Additional Gain | 2011 | Não iniciado |
| Dark Awake: The King Has No Name | 2012 | Não iniciado |
| Do Not Fall: Run For Your Drink | 2013 | Não iniciado |
| Dragon Dance | 2011 | Não iniciado |
| Elevator Action | 2014 | Não iniciado |
| EN-Eins Perfektewelt | 2012 | Não iniciado |
| Exception | 2011 | Não iniciado |
| **Gouketsuji Ichizoku Matsuri Senzo Kuyou** | 2012 | **Jogável** |
| Homura | 2012 | Não iniciado |
| Hyper Street Fighter II: The Anniversary Edition | 2014 | Não iniciado |
| Ikaruga | 2013 | Não iniciado |
| **The King of Fighters '98 Ultimate Match Final Edition** | 2011 | **Jogável** |
| **The King of Fighters 2002 Unlimited Match** | 2011 | **Jogável** |
| The King of Fighters XIII Climax | 2013 | Não iniciado |
| Magical Beat | 2012 | Não iniciado |
| Nitroplus Blasterz: Heroines Infinite Duel | 2015 | Não iniciado |
| **Persona 4: The Ultimate in Mayonaka Arena** | 2012 | **Jogável** |
| Persona 4: The Ultimax Ultra Suplex Hold | 2013 | Não iniciado |
| Psychic Force 2012 | 2012 | Não iniciado |
| Puzzle Bobble | 2012 | Não iniciado |
| Raiden III | 2012 | Não iniciado |
| Raiden IV | 2012 | Não iniciado |
| Rastan Saga | — | Não iniciado |
| Senko no Ronde Duo - Dis-United Order | 2011 | Não iniciado |
| Skullgirls 2nd Encore | 2015 | Não iniciado |
| Space Invaders | 2012 | Não iniciado |
| Spica Adventure | 2011 | Não iniciado |
| Strania -The Stella Machina- | 2011 | Não iniciado |
| Street Fighter III 3rd Strike: Fight for the Future | 2014 | Não iniciado |
| Street Fighter Zero 3 | 2014 | Não iniciado |
| Suggoi! Arcana Heart 2 | 2012 | Não iniciado |
| The Rumble Fish 2 | 2012 | Não iniciado |
| Tottemo E Mahjong | 2013 | Não iniciado |
| Trouble Witches AC | 2012 | Não iniciado |
| Ultra Street Fighter IV | 2014 | Não iniciado |
| Vampire Savior: The Lord of Vampire | 2014 | Não iniciado |

## Biblioteca Type X / Type X+ {#type-x--type-x-library}

A Type X corre a mesma família de sistemas operativos (Windows XP Embedded
em x86 de 32 bits) em hardware mais antigo: uma GPU AGP da classe Radeon 9600
e um chipset Intel 865G. O recompilador deverá servir tal como está. O runtime
pode precisar de interfaces DirectX mais antigas (Direct3D 8, DirectDraw) e da
configuração de I/O da placa. A Type X+ é uma Type X com uma placa gráfica
mais potente.

| Jogo | Placa | Ano | Estado |
|---|---|---|---|
| Battle Gear 4 | Type X+ | 2005 | Não iniciado |
| Battle Gear 4 Tuned | Type X+ | 2006 | Não iniciado |
| **Chaos Breaker** | Type X | 2004 | **Jogável** |
| Giga Wing Generations | Type X | 2004 | Não iniciado |
| K-On! After School Rhythm Selection | Type X | 2013 | Não iniciado |
| **The King of Fighters '98 Ultimate Match** | Type X | 2008 | **Jogável** |
| The King of Fighters: Sky Stage | Type X | 2010 | Não iniciado |
| New Super Mario Bros. Wii Coin World | Type X | — | Não iniciado |
| Raiden III | Type X | 2005 | Não iniciado |
| Raiden IV | Type X | 2007 | Não iniciado |
| Shikigami no Shiro III | Type X | 2006 | Não iniciado |
| Spica Adventure | Type X | 2005 | Não iniciado |
| Taisen Hot Gimmick 5: Mirai Eigou | Type X | 2006 | Não iniciado |
| Tetris The Grand Master 3: Terror Instinct | Type X | 2005 | Não iniciado |
| Trouble Witches AC | Type X | 2009 | Não iniciado |
| Valve Limit R | Type X | 2006 | Não iniciado |

## Próximos ports mais fáceis {#easiest-next-ports}

Os jogos feitos da mesma forma que títulos que já correm devem vir primeiro:
- Street Fighter IV e SSF4 AE Ver.1.0 / Ver.2012 partilham o motor do SSF4 AE.
- BlazBlue: Continuum Shift II partilha o motor do Continuum Shift.
- KOF XIII Climax para NESiCAxLive partilha o motor do Climax.
