<!-- translated from docs/Game-Status.md at 733af81 -->

# Estado de los juegos

> **Traducción a fecha de 2026-12-23.** Puede que esta página no esté al día: la [página en inglés](../Game-Status.md) es la referencia más precisa y actual. <!-- i18n-notice -->

El avance de cada juego preservado de las placas Taito Type X, Type X+ y
Type X2, incluidos los títulos de NESiCAxLive. Cada juego tiene un estado:
jugable, planificado o aún no empezado.

La lista solo incluye los juegos que hoy se sabe que funcionan en hardware de
PC. La referencia es la [lista de compatibilidad de TeknoParrot](https://teknoparrot.com/en/Compatibility),
consultada en noviembre de 2026, y su placa para cada juego. Los años de
lanzamiento vienen del artículo
[Taito Type X](https://en.wikipedia.org/wiki/Taito_Type_X) de Wikipedia. Se
dejan fuera los juegos que solo existen en el hardware original. ¿Conoces un
juego que debería estar aquí? Abre un issue, por favor.

## Niveles de estado {#status-levels}

| Nivel | Significado |
|---|---|
| **Jugable** | Modo attract, moneda / start, selección de personaje y combates completos a 60 fps, sin ningún bloqueo conocido. |
| **Jugable, con problemas** | Se juega de principio a fin, con problemas listados en la página del juego (ralentizaciones, funciones que faltan). |
| **Arranca** | Llega al modo attract o a un menú, pero el juego está incompleto o roto. |
| **Planificado** | Elegido como próximo port; sus requisitos se investigan en su página. |
| No empezado | Aún no desarrollado. |

Plataformas:
- **macOS**: el ejecutable SDL3 independiente (`build/x2-<id>`).
- **App de Android**: la app Type X2 (`com.typex2.recomp`, el launcher en Android) que ejecuta los paquetes de los juegos, también abierta por ES-DE.
- **RetroArch**: el core `typex2_libretro`.

Los resultados vienen de los dos [dispositivos de prueba](Hardware.md#test-devices):
un Mac con un Apple M3 Pro para macOS, y una Samsung Galaxy Tab A11 (8 GB /
128 GB, Mali-G57 MC2) para Android.

## Juegos compatibles {#supported-games}

| Juego | Placa | Año | id en `games/` | macOS | App de Android | RetroArch (Android) | Página |
|---|---|---|---|---|---|---|---|
| The King of Fighters XII | Type X2 | 2009 | `kof12` | Jugable | Jugable | Jugable | [KOF XII](Game-KOF-XII.md) |
| The King of Fighters XIII | Type X2 | 2010 | `kof13` | Jugable | Jugable | Jugable | [KOF XIII](Game-KOF-XIII.md) |
| The King of Fighters XIII Climax | Type X2 | 2012 | `kof13cl` | Jugable | Jugable | Jugable | [KOF XIII Climax](Game-KOF-XIII-Climax.md) |
| Super Street Fighter IV Arcade Edition | Type X2 | 2010 | `ssf4ae` | Jugable | Jugable | Jugable | [SSF4 AE](Game-SSF4-AE.md) |
| BlazBlue: Continuum Shift | Type X2 | 2009 | `bbcs` | Jugable | Jugable | Jugable | [BlazBlue CS](Game-BlazBlue-CS.md) |
| BlazBlue: Calamity Trigger | Type X2 | 2008 | `bbct` | Jugable | Jugable | Jugable, con problemas | [BlazBlue CT](Game-BlazBlue-CT.md) |
| The King of Fighters '98 Ultimate Match | Type X | 2008 | `kof98um` | Jugable | Jugable | Jugable | [KOF '98 UM](Game-KOF-98-UM.md) |
| The King of Fighters: Maximum Impact Regulation A | Type X2 | 2007 | `kofmira` | Jugable | Jugable | Combates a 60 fps (automatizados) | [KOF MI Regulation A](Game-KOF-MI-Regulation-A.md) |
| Samurai Shodown: Edge of Destiny | Type X2 | 2008 | `sse` | El arcade funciona (automatizado: victorias, derrotas, continuar) | Los combates funcionan, 60 fps (modo SD) | Combates a 60 fps (automatizados) | [Samurai Shodown EoD](Game-Samurai-Shodown-EoD.md) |
| Gouketsuji Ichizoku Matsuri Senzo Kuyou | Type X2 (NESiCAxLive) | 2012 | `goketsuji` | Jugable | Jugable | no probado | [Gouketsuji Matsuri](Game-Gouketsuji-Matsuri.md) |
| The King of Fighters 2002 Unlimited Match | Type X2 (NESiCAxLive) | 2011 | `kof2002um` | Jugable | Jugable | no probado | [KOF 2002 UM](Game-KOF-2002-UM.md) |
| The King of Fighters '98 Ultimate Match Final Edition | Type X2 (NESiCAxLive) | 2011 | `kof98umfe` | Jugable | Jugable | no probado | [KOF '98 UM FE](Game-KOF-98-UM-FE.md) |
| Chaos Breaker | Type X | 2004 | `chaosbreaker` | Jugable | Jugable | no probado | [Chaos Breaker](Game-Chaos-Breaker.md) |
| Persona 4 The Ultimate in Mayonaka Arena | Type X2 (NESiCAxLive) | 2012 | `p4u` | Jugable | Jugable | no probado | [Persona 4 Arena](Game-Persona-4-Arena.md) |

Todos los juegos compatibles vienen en el mismo core de RetroArch y en la misma
app de Android. Ambos identifican el juego por su ejecutable (`game.exe`, o
`launcher.exe` en KOF '98 UM).

## Ejecutables probados {#tested-executables}

Los ejecutables con los que se probaron los juegos, por SHA-256. El launcher reconoce un juego por el tamaño y el punto de entrada de su ejecutable, así que también puede ofrecer una copia con otro hash. Puede tratarse de otra revisión o de una versión parcheada, que puede fallar donde la probada no falla (un `launcher.exe` parcheado de KOF '98 UM salta a código que el recompilador nunca vio). Si un juego se cierra, compara primero su hash:

- Windows (PowerShell, en la carpeta del juego): `Get-FileHash game.exe`
- macOS: `shasum -a 256 game.exe`
- Linux y Android (Termux): `sha256sum game.exe`

| Juego | Archivo | SHA-256 |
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

Cuando una carpeta tiene a la vez `game.exe` y `launcher.exe` (BlazBlue: Calamity Trigger, Samurai Shodown: Edge of Destiny, Super Street Fighter IV Arcade Edition), el player ejecuta `game.exe`.

## Catálogo de Type X2 {#type-x2-library}

| Juego | Año | Estado |
|---|---|---|
| Battle Fantasia | 2007 | No empezado |
| **BlazBlue: Calamity Trigger** | 2008 | **Jugable, con problemas** |
| **BlazBlue: Continuum Shift** | 2009 | **Jugable** |
| Chase H.Q. 2 | 2007 | No empezado |
| Cyber Diver | 2009 | No empezado |
| D1GP Arcade | 2007 | No empezado |
| Darius Burst: Another Chronicle | 2010 | No empezado |
| Elevator Action Death Parade | 2009 | No empezado |
| Gaia Attack 4 | 2010 | No empezado |
| Gouketsuji Ichizoku: Senzo Kuyou | 2009 | No empezado |
| Haunted Museum | 2009 | No empezado |
| Haunted Museum II | 2010 | No empezado |
| **The King of Fighters: Maximum Impact Regulation A** | 2007 | **Jugable** |
| **The King of Fighters XII** | 2009 | **Jugable** |
| **The King of Fighters XIII** | 2010 | **Jugable** |
| **The King of Fighters XIII Climax** | 2012 | **Jugable** |
| Music Gun Gun! 2 | 2011 | No empezado |
| Samurai Shodown: Edge of Destiny (Samurai Spirits Sen) | 2008 | Los combates funcionan (macOS, Android) |
| Senko no Ronde Duo - Dis-United Order | 2009 | No empezado |
| Sonic Blast Heroes | 2011 | No empezado |
| Street Fighter IV | 2008 | No empezado |
| Super Street Fighter IV Arcade Edition (Ver.1.0) | 2010 | No empezado |
| **Super Street Fighter IV Arcade Edition (Export)** | 2010 | **Jugable, con problemas** |
| Super Street Fighter IV Arcade Edition Ver.2012 | 2011 | No empezado |
| Wacky Races | 2009 | No empezado |

## Catálogo de NESiCAxLive {#nesicaxlive-library}

NESiCAxLive era el servicio de descargas de Taito para las recreativas Type X2
(desde 2010). Estas versiones pueden necesitar un cargador distinto del de las
versiones en disco / HDD de arriba.

| Juego | Año | Estado |
|---|---|---|
| 3D Cosplay Mahjong | — | No empezado |
| Akai Katana Shin | 2012 | No empezado |
| Aquapazza: Aquaplus Dream Match | 2011 | No empezado |
| Arcana Heart 2 | 2012 | No empezado |
| Arcana Heart 3 Love Max Six Stars!!!!!! | 2014 | No empezado |
| BlazBlue: Central Fiction | 2015 | No empezado |
| BlazBlue: Chrono Phantasma | 2012 | No empezado |
| BlazBlue: Continuum Shift II | 2010 | No empezado |
| Chaos Breaker | 2012 | No empezado |
| Chaos Code: New Sign of Catastrophe | 2013 | No empezado |
| Crimzon Clover | 2013 | No empezado |
| Daemon Bride - Additional Gain | 2011 | No empezado |
| Dark Awake: The King Has No Name | 2012 | No empezado |
| Do Not Fall: Run For Your Drink | 2013 | No empezado |
| Dragon Dance | 2011 | No empezado |
| Elevator Action | 2014 | No empezado |
| EN-Eins Perfektewelt | 2012 | No empezado |
| Exception | 2011 | No empezado |
| **Gouketsuji Ichizoku Matsuri Senzo Kuyou** | 2012 | **Jugable** |
| Homura | 2012 | No empezado |
| Hyper Street Fighter II: The Anniversary Edition | 2014 | No empezado |
| Ikaruga | 2013 | No empezado |
| **The King of Fighters '98 Ultimate Match Final Edition** | 2011 | **Jugable** |
| **The King of Fighters 2002 Unlimited Match** | 2011 | **Jugable** |
| The King of Fighters XIII Climax | 2013 | No empezado |
| Magical Beat | 2012 | No empezado |
| Nitroplus Blasterz: Heroines Infinite Duel | 2015 | No empezado |
| **Persona 4: The Ultimate in Mayonaka Arena** | 2012 | **Jugable** |
| Persona 4: The Ultimax Ultra Suplex Hold | 2013 | No empezado |
| Psychic Force 2012 | 2012 | No empezado |
| Puzzle Bobble | 2012 | No empezado |
| Raiden III | 2012 | No empezado |
| Raiden IV | 2012 | No empezado |
| Rastan Saga | — | No empezado |
| Senko no Ronde Duo - Dis-United Order | 2011 | No empezado |
| Skullgirls 2nd Encore | 2015 | No empezado |
| Space Invaders | 2012 | No empezado |
| Spica Adventure | 2011 | No empezado |
| Strania -The Stella Machina- | 2011 | No empezado |
| Street Fighter III 3rd Strike: Fight for the Future | 2014 | No empezado |
| Street Fighter Zero 3 | 2014 | No empezado |
| Suggoi! Arcana Heart 2 | 2012 | No empezado |
| The Rumble Fish 2 | 2012 | No empezado |
| Tottemo E Mahjong | 2013 | No empezado |
| Trouble Witches AC | 2012 | No empezado |
| Ultra Street Fighter IV | 2014 | No empezado |
| Vampire Savior: The Lord of Vampire | 2014 | No empezado |

## Catálogo de Type X / Type X+ {#type-x--type-x-library}

Type X usa la misma familia de sistema operativo (Windows XP Embedded en x86 de
32 bits) en hardware más antiguo: una GPU AGP de la clase Radeon 9600 y un
chipset Intel 865G. El recompilador debería funcionar tal cual. El runtime
puede necesitar interfaces de DirectX más antiguas (Direct3D 8, DirectDraw) y
la configuración de E/S de la placa. Type X+ es una Type X con una tarjeta
gráfica más potente.

| Juego | Placa | Año | Estado |
|---|---|---|---|
| Battle Gear 4 | Type X+ | 2005 | No empezado |
| Battle Gear 4 Tuned | Type X+ | 2006 | No empezado |
| **Chaos Breaker** | Type X | 2004 | **Jugable** |
| Giga Wing Generations | Type X | 2004 | No empezado |
| K-On! After School Rhythm Selection | Type X | 2013 | No empezado |
| **The King of Fighters '98 Ultimate Match** | Type X | 2008 | **Jugable** |
| The King of Fighters: Sky Stage | Type X | 2010 | No empezado |
| New Super Mario Bros. Wii Coin World | Type X | — | No empezado |
| Raiden III | Type X | 2005 | No empezado |
| Raiden IV | Type X | 2007 | No empezado |
| Shikigami no Shiro III | Type X | 2006 | No empezado |
| Spica Adventure | Type X | 2005 | No empezado |
| Taisen Hot Gimmick 5: Mirai Eigou | Type X | 2006 | No empezado |
| Tetris The Grand Master 3: Terror Instinct | Type X | 2005 | No empezado |
| Trouble Witches AC | Type X | 2009 | No empezado |
| Valve Limit R | Type X | 2006 | No empezado |

## Los próximos ports más fáciles {#easiest-next-ports}

Los juegos construidos igual que títulos que ya funcionan deberían ir primero:
- Street Fighter IV y SSF4 AE Ver.1.0 / Ver.2012 comparten el motor de SSF4 AE.
- BlazBlue: Continuum Shift II comparte el motor de Continuum Shift.
- KOF XIII Climax para NESiCAxLive comparte el motor de Climax.
