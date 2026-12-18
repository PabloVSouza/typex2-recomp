<!-- translated from docs/Game-Status.md at 94cebc6 -->

# État des jeux

> **Traduction à la date du 2026-12-17.** Cette page n'est peut-être pas à jour : la [page en anglais](../Game-Status.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

L'avancement de chaque jeu préservé sur les cartes Taito Type X, Type X+ et
Type X2, titres NESiCAxLive compris. Chaque jeu a un état : jouable, prévu,
ou pas encore commencé.

La liste ne contient que les jeux connus pour tourner aujourd'hui sur du
matériel PC. La référence est la [liste de compatibilité de TeknoParrot](https://teknoparrot.com/en/Compatibility),
consultée en novembre 2026, et la carte qu'elle indique pour chaque jeu. Les
années de sortie viennent de l'article [Taito Type X](https://en.wikipedia.org/wiki/Taito_Type_X)
de Wikipédia. Les jeux qui n'existent que sur le matériel d'origine sont
laissés de côté. Vous connaissez un jeu qui a sa place ici ? Ouvrez une issue.

## Niveaux d'état {#status-levels}

| Niveau | Signification |
|---|---|
| **Jouable** | Mode attract, pièce / start, sélection des personnages et matchs complets à 60 fps, sans blocage connu. |
| **Jouable, problèmes** | Se joue du début à la fin, avec des problèmes listés sur la page du jeu (ralentissements, fonction manquante). |
| **Démarre** | Atteint le mode attract ou un menu, mais le jeu est incomplet ou cassé. |
| **Prévu** | Choisi comme prochain portage ; ses besoins sont étudiés sur sa page. |
| Pas commencé | Pas encore développé. |

Plateformes :
- **macOS** : l'exécutable SDL3 autonome (`build/x2-<id>`).
- **App Android** : l'app Type X2 (`com.typex2.recomp`, le launcher sur Android) qui joue les paquets de jeu, lancée aussi par ES-DE.
- **RetroArch** : le core `typex2_libretro`.

Les résultats viennent des deux [appareils de test](Hardware.md#test-devices) :
un Mac avec une Apple M3 Pro pour macOS, et une Samsung Galaxy Tab A11
(8 GB / 128 GB, Mali-G57 MC2) pour Android.

## Jeux pris en charge {#supported-games}

| Jeu | Carte | Année | id `games/` | macOS | App Android | RetroArch (Android) | Page |
|---|---|---|---|---|---|---|---|
| The King of Fighters XII | Type X2 | 2009 | `kof12` | Jouable | Jouable | Jouable | [KOF XII](Game-KOF-XII.md) |
| The King of Fighters XIII | Type X2 | 2010 | `kof13` | Jouable | Jouable | Jouable | [KOF XIII](Game-KOF-XIII.md) |
| The King of Fighters XIII Climax | Type X2 | 2012 | `kof13cl` | Jouable | Jouable | Jouable | [KOF XIII Climax](Game-KOF-XIII-Climax.md) |
| Super Street Fighter IV Arcade Edition | Type X2 | 2010 | `ssf4ae` | Jouable | Jouable | Jouable | [SSF4 AE](Game-SSF4-AE.md) |
| BlazBlue: Continuum Shift | Type X2 | 2009 | `bbcs` | Jouable | Jouable | Jouable | [BlazBlue CS](Game-BlazBlue-CS.md) |
| BlazBlue: Calamity Trigger | Type X2 | 2008 | `bbct` | Jouable | Jouable | Jouable, problèmes | [BlazBlue CT](Game-BlazBlue-CT.md) |
| The King of Fighters '98 Ultimate Match | Type X | 2008 | `kof98um` | Jouable | Jouable | Jouable | [KOF '98 UM](Game-KOF-98-UM.md) |
| The King of Fighters: Maximum Impact Regulation A | Type X2 | 2007 | `kofmira` | Jouable | Jouable | Combats à 60 fps (scriptés) | [KOF MI Regulation A](Game-KOF-MI-Regulation-A.md) |
| Samurai Shodown: Edge of Destiny | Type X2 | 2008 | `sse` | Le mode arcade tourne (scripté : victoires, défaites, continue) | Les combats tournent, 60 fps (mode SD) | Combats à 60 fps (scriptés) | [Samurai Shodown EoD](Game-Samurai-Shodown-EoD.md) |
| Gouketsuji Ichizoku Matsuri Senzo Kuyou | Type X2 (NESiCAxLive) | 2012 | `goketsuji` | Jouable | Jouable | pas testé | [Gouketsuji Matsuri](Game-Gouketsuji-Matsuri.md) |
| The King of Fighters 2002 Unlimited Match | Type X2 (NESiCAxLive) | 2011 | `kof2002um` | Jouable | Jouable | pas testé | [KOF 2002 UM](Game-KOF-2002-UM.md) |
| The King of Fighters '98 Ultimate Match Final Edition | Type X2 (NESiCAxLive) | 2011 | `kof98umfe` | Jouable | Jouable | pas testé | [KOF '98 UM FE](Game-KOF-98-UM-FE.md) |
| Chaos Breaker | Type X | 2004 | `chaosbreaker` | Jouable | Jouable | pas testé | [Chaos Breaker](Game-Chaos-Breaker.md) |
| Persona 4 The Ultimate in Mayonaka Arena | Type X2 (NESiCAxLive) | 2012 | `p4u` | Jouable | Jouable | pas testé | [Persona 4 Arena](Game-Persona-4-Arena.md) |

Tous les jeux pris en charge sont livrés dans le même core RetroArch et la
même app Android. Les deux identifient le jeu à son exécutable (`game.exe`,
ou `launcher.exe` pour KOF '98 UM).

## Ludothèque Type X2 {#type-x2-library}

| Jeu | Année | État |
|---|---|---|
| Battle Fantasia | 2007 | Pas commencé |
| **BlazBlue: Calamity Trigger** | 2008 | **Jouable, problèmes** |
| **BlazBlue: Continuum Shift** | 2009 | **Jouable** |
| Chase H.Q. 2 | 2007 | Pas commencé |
| Cyber Diver | 2009 | Pas commencé |
| D1GP Arcade | 2007 | Pas commencé |
| Darius Burst: Another Chronicle | 2010 | Pas commencé |
| Elevator Action Death Parade | 2009 | Pas commencé |
| Gaia Attack 4 | 2010 | Pas commencé |
| Gouketsuji Ichizoku: Senzo Kuyou | 2009 | Pas commencé |
| Haunted Museum | 2009 | Pas commencé |
| Haunted Museum II | 2010 | Pas commencé |
| **The King of Fighters: Maximum Impact Regulation A** | 2007 | **Jouable** |
| **The King of Fighters XII** | 2009 | **Jouable** |
| **The King of Fighters XIII** | 2010 | **Jouable** |
| **The King of Fighters XIII Climax** | 2012 | **Jouable** |
| Music Gun Gun! 2 | 2011 | Pas commencé |
| Samurai Shodown: Edge of Destiny (Samurai Spirits Sen) | 2008 | Les combats tournent (macOS, Android) |
| Senko no Ronde Duo - Dis-United Order | 2009 | Pas commencé |
| Sonic Blast Heroes | 2011 | Pas commencé |
| Street Fighter IV | 2008 | Pas commencé |
| Super Street Fighter IV Arcade Edition (Ver.1.0) | 2010 | Pas commencé |
| **Super Street Fighter IV Arcade Edition (Export)** | 2010 | **Jouable, problèmes** |
| Super Street Fighter IV Arcade Edition Ver.2012 | 2011 | Pas commencé |
| Wacky Races | 2009 | Pas commencé |

## Ludothèque NESiCAxLive {#nesicaxlive-library}

NESiCAxLive était le service de téléchargement de Taito pour les bornes
Type X2 (à partir de 2010). Ces versions peuvent demander un autre loader que
les versions disque / HDD ci-dessus.

| Jeu | Année | État |
|---|---|---|
| 3D Cosplay Mahjong | — | Pas commencé |
| Akai Katana Shin | 2012 | Pas commencé |
| Aquapazza: Aquaplus Dream Match | 2011 | Pas commencé |
| Arcana Heart 2 | 2012 | Pas commencé |
| Arcana Heart 3 Love Max Six Stars!!!!!! | 2014 | Pas commencé |
| BlazBlue: Central Fiction | 2015 | Pas commencé |
| BlazBlue: Chrono Phantasma | 2012 | Pas commencé |
| BlazBlue: Continuum Shift II | 2010 | Pas commencé |
| Chaos Breaker | 2012 | Pas commencé |
| Chaos Code: New Sign of Catastrophe | 2013 | Pas commencé |
| Crimzon Clover | 2013 | Pas commencé |
| Daemon Bride - Additional Gain | 2011 | Pas commencé |
| Dark Awake: The King Has No Name | 2012 | Pas commencé |
| Do Not Fall: Run For Your Drink | 2013 | Pas commencé |
| Dragon Dance | 2011 | Pas commencé |
| Elevator Action | 2014 | Pas commencé |
| EN-Eins Perfektewelt | 2012 | Pas commencé |
| Exception | 2011 | Pas commencé |
| **Gouketsuji Ichizoku Matsuri Senzo Kuyou** | 2012 | **Jouable** |
| Homura | 2012 | Pas commencé |
| Hyper Street Fighter II: The Anniversary Edition | 2014 | Pas commencé |
| Ikaruga | 2013 | Pas commencé |
| **The King of Fighters '98 Ultimate Match Final Edition** | 2011 | **Jouable** |
| **The King of Fighters 2002 Unlimited Match** | 2011 | **Jouable** |
| The King of Fighters XIII Climax | 2013 | Pas commencé |
| Magical Beat | 2012 | Pas commencé |
| Nitroplus Blasterz: Heroines Infinite Duel | 2015 | Pas commencé |
| **Persona 4: The Ultimate in Mayonaka Arena** | 2012 | **Jouable** |
| Persona 4: The Ultimax Ultra Suplex Hold | 2013 | Pas commencé |
| Psychic Force 2012 | 2012 | Pas commencé |
| Puzzle Bobble | 2012 | Pas commencé |
| Raiden III | 2012 | Pas commencé |
| Raiden IV | 2012 | Pas commencé |
| Rastan Saga | — | Pas commencé |
| Senko no Ronde Duo - Dis-United Order | 2011 | Pas commencé |
| Skullgirls 2nd Encore | 2015 | Pas commencé |
| Space Invaders | 2012 | Pas commencé |
| Spica Adventure | 2011 | Pas commencé |
| Strania -The Stella Machina- | 2011 | Pas commencé |
| Street Fighter III 3rd Strike: Fight for the Future | 2014 | Pas commencé |
| Street Fighter Zero 3 | 2014 | Pas commencé |
| Suggoi! Arcana Heart 2 | 2012 | Pas commencé |
| The Rumble Fish 2 | 2012 | Pas commencé |
| Tottemo E Mahjong | 2013 | Pas commencé |
| Trouble Witches AC | 2012 | Pas commencé |
| Ultra Street Fighter IV | 2014 | Pas commencé |
| Vampire Savior: The Lord of Vampire | 2014 | Pas commencé |

## Ludothèque Type X / Type X+ {#type-x--type-x-library}

Le Type X utilise la même famille de systèmes (Windows XP Embedded sur x86
32 bits) sur du matériel plus ancien : un GPU AGP de la classe Radeon 9600 et
un chipset Intel 865G. Le recompilateur devrait s'appliquer tel quel. Le
runtime peut avoir besoin d'interfaces DirectX plus anciennes (Direct3D 8,
DirectDraw) et de la configuration d'E/S de la carte. Le Type X+ est un
Type X avec une carte graphique plus puissante.

| Jeu | Carte | Année | État |
|---|---|---|---|
| Battle Gear 4 | Type X+ | 2005 | Pas commencé |
| Battle Gear 4 Tuned | Type X+ | 2006 | Pas commencé |
| **Chaos Breaker** | Type X | 2004 | **Jouable** |
| Giga Wing Generations | Type X | 2004 | Pas commencé |
| K-On! After School Rhythm Selection | Type X | 2013 | Pas commencé |
| **The King of Fighters '98 Ultimate Match** | Type X | 2008 | **Jouable** |
| The King of Fighters: Sky Stage | Type X | 2010 | Pas commencé |
| New Super Mario Bros. Wii Coin World | Type X | — | Pas commencé |
| Raiden III | Type X | 2005 | Pas commencé |
| Raiden IV | Type X | 2007 | Pas commencé |
| Shikigami no Shiro III | Type X | 2006 | Pas commencé |
| Spica Adventure | Type X | 2005 | Pas commencé |
| Taisen Hot Gimmick 5: Mirai Eigou | Type X | 2006 | Pas commencé |
| Tetris The Grand Master 3: Terror Instinct | Type X | 2005 | Pas commencé |
| Trouble Witches AC | Type X | 2009 | Pas commencé |
| Valve Limit R | Type X | 2006 | Pas commencé |

## Les prochains portages les plus simples {#easiest-next-ports}

Les jeux construits de la même façon que des titres qui tournent déjà
devraient passer en premier :
- Street Fighter IV et SSF4 AE Ver.1.0 / Ver.2012 partagent le moteur de SSF4 AE.
- BlazBlue: Continuum Shift II partage le moteur de Continuum Shift.
- KOF XIII Climax pour NESiCAxLive partage le moteur de Climax.
