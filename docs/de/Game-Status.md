<!-- translated from docs/Game-Status.md at 94cebc6 -->

# Spielstatus

> **Übersetzung vom Stand 2026-12-17.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Game-Status.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

Der Fortschritt für jedes erhaltene Spiel auf Taitos Boards Type X, Type X+ und Type X2,
einschließlich der NESiCAxLive-Titel. Jedes Spiel hat einen Status: spielbar,
geplant oder noch nicht begonnen.

Die Liste enthält nur Spiele, von denen bekannt ist, dass sie heute auf PC-Hardware laufen. Die
Referenz ist die [Kompatibilitätsliste von TeknoParrot](https://teknoparrot.com/en/Compatibility),
gelesen im November 2026, mit ihrem Board für jedes Spiel. Die Erscheinungsjahre stammen aus
dem Wikipedia-Artikel [Taito Type X](https://en.wikipedia.org/wiki/Taito_Type_X).
Spiele, die es nur auf der Originalhardware gibt, fehlen. Sie kennen ein
Spiel, das hierher gehört? Bitte eröffnen Sie ein Issue.

## Statusstufen {#status-levels}

| Stufe | Bedeutung |
|---|---|
| **Spielbar** | Attract-Modus, Münze / Start, Charakterauswahl und vollständige Kämpfe mit 60 fps, ohne bekanntes Hindernis. |
| **Spielbar, mit Problemen** | Spielbar von Anfang bis Ende, mit Problemen, die auf der Seite des Spiels aufgeführt sind (Einbrüche, fehlende Funktion). |
| **Startet** | Erreicht den Attract-Modus oder ein Menü, aber das Gameplay ist unvollständig oder defekt. |
| **Geplant** | Als nächste Portierung ausgewählt; seine Anforderungen sind auf seiner Seite recherchiert. |
| Nicht begonnen | Noch nicht entwickelt. |

Plattformen:
- **macOS**: die eigenständige SDL3-Programmdatei (`build/x2-<id>`).
- **Android-App**: die Type-X2-App (`com.typex2.recomp`, der Launcher unter Android), die Spielpakete abspielt, auch von ES-DE gestartet.
- **RetroArch**: der Core `typex2_libretro`.

Die Ergebnisse stammen von den beiden [Testgeräten](Hardware.md#test-devices): einem Mac
mit Apple M3 Pro für macOS und einem Samsung Galaxy Tab A11 (8 GB / 128 GB,
Mali-G57 MC2) für Android.

## Unterstützte Spiele {#supported-games}

| Spiel | Board | Jahr | `games/`-ID | macOS | Android-App | RetroArch (Android) | Seite |
|---|---|---|---|---|---|---|---|
| The King of Fighters XII | Type X2 | 2009 | `kof12` | Spielbar | Spielbar | Spielbar | [KOF XII](Game-KOF-XII.md) |
| The King of Fighters XIII | Type X2 | 2010 | `kof13` | Spielbar | Spielbar | Spielbar | [KOF XIII](Game-KOF-XIII.md) |
| The King of Fighters XIII Climax | Type X2 | 2012 | `kof13cl` | Spielbar | Spielbar | Spielbar | [KOF XIII Climax](Game-KOF-XIII-Climax.md) |
| Super Street Fighter IV Arcade Edition | Type X2 | 2010 | `ssf4ae` | Spielbar | Spielbar | Spielbar | [SSF4 AE](Game-SSF4-AE.md) |
| BlazBlue: Continuum Shift | Type X2 | 2009 | `bbcs` | Spielbar | Spielbar | Spielbar | [BlazBlue CS](Game-BlazBlue-CS.md) |
| BlazBlue: Calamity Trigger | Type X2 | 2008 | `bbct` | Spielbar | Spielbar | Spielbar, mit Problemen | [BlazBlue CT](Game-BlazBlue-CT.md) |
| The King of Fighters '98 Ultimate Match | Type X | 2008 | `kof98um` | Spielbar | Spielbar | Spielbar | [KOF '98 UM](Game-KOF-98-UM.md) |
| The King of Fighters: Maximum Impact Regulation A | Type X2 | 2007 | `kofmira` | Spielbar | Spielbar | Kämpfe mit 60 fps (geskriptet) | [KOF MI Regulation A](Game-KOF-MI-Regulation-A.md) |
| Samurai Shodown: Edge of Destiny | Type X2 | 2008 | `sse` | Arcade läuft (geskriptet: Siege, Niederlagen, Continue) | Kämpfe laufen, 60 fps (SD-Modus) | Kämpfe mit 60 fps (geskriptet) | [Samurai Shodown EoD](Game-Samurai-Shodown-EoD.md) |
| Gouketsuji Ichizoku Matsuri Senzo Kuyou | Type X2 (NESiCAxLive) | 2012 | `goketsuji` | Spielbar | Spielbar | nicht getestet | [Gouketsuji Matsuri](Game-Gouketsuji-Matsuri.md) |
| The King of Fighters 2002 Unlimited Match | Type X2 (NESiCAxLive) | 2011 | `kof2002um` | Spielbar | Spielbar | nicht getestet | [KOF 2002 UM](Game-KOF-2002-UM.md) |
| The King of Fighters '98 Ultimate Match Final Edition | Type X2 (NESiCAxLive) | 2011 | `kof98umfe` | Spielbar | Spielbar | nicht getestet | [KOF '98 UM FE](Game-KOF-98-UM-FE.md) |
| Chaos Breaker | Type X | 2004 | `chaosbreaker` | Spielbar | Spielbar | nicht getestet | [Chaos Breaker](Game-Chaos-Breaker.md) |
| Persona 4 The Ultimate in Mayonaka Arena | Type X2 (NESiCAxLive) | 2012 | `p4u` | Spielbar | Spielbar | nicht getestet | [Persona 4 Arena](Game-Persona-4-Arena.md) |

Jedes unterstützte Spiel steckt im selben RetroArch-Core und in derselben Android-App.
Beide erkennen das Spiel an seiner ausführbaren Datei (`game.exe`, bzw. `launcher.exe`
bei KOF '98 UM).

## Type-X2-Bibliothek {#type-x2-library}

| Spiel | Jahr | Status |
|---|---|---|
| Battle Fantasia | 2007 | Nicht begonnen |
| **BlazBlue: Calamity Trigger** | 2008 | **Spielbar, mit Problemen** |
| **BlazBlue: Continuum Shift** | 2009 | **Spielbar** |
| Chase H.Q. 2 | 2007 | Nicht begonnen |
| Cyber Diver | 2009 | Nicht begonnen |
| D1GP Arcade | 2007 | Nicht begonnen |
| Darius Burst: Another Chronicle | 2010 | Nicht begonnen |
| Elevator Action Death Parade | 2009 | Nicht begonnen |
| Gaia Attack 4 | 2010 | Nicht begonnen |
| Gouketsuji Ichizoku: Senzo Kuyou | 2009 | Nicht begonnen |
| Haunted Museum | 2009 | Nicht begonnen |
| Haunted Museum II | 2010 | Nicht begonnen |
| **The King of Fighters: Maximum Impact Regulation A** | 2007 | **Spielbar** |
| **The King of Fighters XII** | 2009 | **Spielbar** |
| **The King of Fighters XIII** | 2010 | **Spielbar** |
| **The King of Fighters XIII Climax** | 2012 | **Spielbar** |
| Music Gun Gun! 2 | 2011 | Nicht begonnen |
| Samurai Shodown: Edge of Destiny (Samurai Spirits Sen) | 2008 | Kämpfe laufen (macOS, Android) |
| Senko no Ronde Duo - Dis-United Order | 2009 | Nicht begonnen |
| Sonic Blast Heroes | 2011 | Nicht begonnen |
| Street Fighter IV | 2008 | Nicht begonnen |
| Super Street Fighter IV Arcade Edition (Ver.1.0) | 2010 | Nicht begonnen |
| **Super Street Fighter IV Arcade Edition (Export)** | 2010 | **Spielbar, mit Problemen** |
| Super Street Fighter IV Arcade Edition Ver.2012 | 2011 | Nicht begonnen |
| Wacky Races | 2009 | Nicht begonnen |

## NESiCAxLive-Bibliothek {#nesicaxlive-library}

NESiCAxLive war Taitos Download-Dienst für Type-X2-Automaten (ab 2010).
Diese Builds brauchen möglicherweise einen anderen Loader als die Disc- / HDD-Versionen oben.

| Spiel | Jahr | Status |
|---|---|---|
| 3D Cosplay Mahjong | — | Nicht begonnen |
| Akai Katana Shin | 2012 | Nicht begonnen |
| Aquapazza: Aquaplus Dream Match | 2011 | Nicht begonnen |
| Arcana Heart 2 | 2012 | Nicht begonnen |
| Arcana Heart 3 Love Max Six Stars!!!!!! | 2014 | Nicht begonnen |
| BlazBlue: Central Fiction | 2015 | Nicht begonnen |
| BlazBlue: Chrono Phantasma | 2012 | Nicht begonnen |
| BlazBlue: Continuum Shift II | 2010 | Nicht begonnen |
| Chaos Breaker | 2012 | Nicht begonnen |
| Chaos Code: New Sign of Catastrophe | 2013 | Nicht begonnen |
| Crimzon Clover | 2013 | Nicht begonnen |
| Daemon Bride - Additional Gain | 2011 | Nicht begonnen |
| Dark Awake: The King Has No Name | 2012 | Nicht begonnen |
| Do Not Fall: Run For Your Drink | 2013 | Nicht begonnen |
| Dragon Dance | 2011 | Nicht begonnen |
| Elevator Action | 2014 | Nicht begonnen |
| EN-Eins Perfektewelt | 2012 | Nicht begonnen |
| Exception | 2011 | Nicht begonnen |
| **Gouketsuji Ichizoku Matsuri Senzo Kuyou** | 2012 | **Spielbar** |
| Homura | 2012 | Nicht begonnen |
| Hyper Street Fighter II: The Anniversary Edition | 2014 | Nicht begonnen |
| Ikaruga | 2013 | Nicht begonnen |
| **The King of Fighters '98 Ultimate Match Final Edition** | 2011 | **Spielbar** |
| **The King of Fighters 2002 Unlimited Match** | 2011 | **Spielbar** |
| The King of Fighters XIII Climax | 2013 | Nicht begonnen |
| Magical Beat | 2012 | Nicht begonnen |
| Nitroplus Blasterz: Heroines Infinite Duel | 2015 | Nicht begonnen |
| **Persona 4: The Ultimate in Mayonaka Arena** | 2012 | **Spielbar** |
| Persona 4: The Ultimax Ultra Suplex Hold | 2013 | Nicht begonnen |
| Psychic Force 2012 | 2012 | Nicht begonnen |
| Puzzle Bobble | 2012 | Nicht begonnen |
| Raiden III | 2012 | Nicht begonnen |
| Raiden IV | 2012 | Nicht begonnen |
| Rastan Saga | — | Nicht begonnen |
| Senko no Ronde Duo - Dis-United Order | 2011 | Nicht begonnen |
| Skullgirls 2nd Encore | 2015 | Nicht begonnen |
| Space Invaders | 2012 | Nicht begonnen |
| Spica Adventure | 2011 | Nicht begonnen |
| Strania -The Stella Machina- | 2011 | Nicht begonnen |
| Street Fighter III 3rd Strike: Fight for the Future | 2014 | Nicht begonnen |
| Street Fighter Zero 3 | 2014 | Nicht begonnen |
| Suggoi! Arcana Heart 2 | 2012 | Nicht begonnen |
| The Rumble Fish 2 | 2012 | Nicht begonnen |
| Tottemo E Mahjong | 2013 | Nicht begonnen |
| Trouble Witches AC | 2012 | Nicht begonnen |
| Ultra Street Fighter IV | 2014 | Nicht begonnen |
| Vampire Savior: The Lord of Vampire | 2014 | Nicht begonnen |

## Type-X- / Type-X+-Bibliothek {#type-x--type-x-library}

Type X verwendet dieselbe Betriebssystemfamilie (Windows XP Embedded auf 32-Bit-x86) auf älterer
Hardware: eine AGP-GPU der Klasse Radeon 9600 und einen Intel-865G-Chipsatz. Der
Recompiler sollte unverändert funktionieren. Die Runtime braucht womöglich ältere DirectX-Schnittstellen
(Direct3D 8, DirectDraw) und die I/O-Einrichtung des Boards. Type X+ ist
Type X mit einer stärkeren Grafikkarte.

| Spiel | Board | Jahr | Status |
|---|---|---|---|
| Battle Gear 4 | Type X+ | 2005 | Nicht begonnen |
| Battle Gear 4 Tuned | Type X+ | 2006 | Nicht begonnen |
| **Chaos Breaker** | Type X | 2004 | **Spielbar** |
| Giga Wing Generations | Type X | 2004 | Nicht begonnen |
| K-On! After School Rhythm Selection | Type X | 2013 | Nicht begonnen |
| **The King of Fighters '98 Ultimate Match** | Type X | 2008 | **Spielbar** |
| The King of Fighters: Sky Stage | Type X | 2010 | Nicht begonnen |
| New Super Mario Bros. Wii Coin World | Type X | — | Nicht begonnen |
| Raiden III | Type X | 2005 | Nicht begonnen |
| Raiden IV | Type X | 2007 | Nicht begonnen |
| Shikigami no Shiro III | Type X | 2006 | Nicht begonnen |
| Spica Adventure | Type X | 2005 | Nicht begonnen |
| Taisen Hot Gimmick 5: Mirai Eigou | Type X | 2006 | Nicht begonnen |
| Tetris The Grand Master 3: Terror Instinct | Type X | 2005 | Nicht begonnen |
| Trouble Witches AC | Type X | 2009 | Nicht begonnen |
| Valve Limit R | Type X | 2006 | Nicht begonnen |

## Die einfachsten nächsten Portierungen {#easiest-next-ports}

Spiele, die genauso gebaut sind wie bereits laufende Titel, sollten zuerst kommen:
- Street Fighter IV und SSF4 AE Ver.1.0 / Ver.2012 teilen sich die Engine von SSF4 AE.
- BlazBlue: Continuum Shift II teilt sich die Engine von Continuum Shift.
- KOF XIII Climax für NESiCAxLive teilt sich die Engine von Climax.
