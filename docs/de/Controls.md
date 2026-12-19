<!-- translated from docs/Controls.md at 924783b -->

# Steuerung

> **Übersetzung vom Stand 2026-12-19.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Controls.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

## Tastatur (eigenständige App) {#keyboard-standalone-app}

Zwei Spieler an einer Tastatur. Die Tasten jedes Spielers wirken wie ein Controller: Die
acht Aktionstasten sind die Front- und Schultertasten eines Pads, sie drücken also, was
die Pad-Belegung des Spiels vorgibt (unten, oder Ihre eigene Belegung im Launcher), und
jedes Spiel bekommt seine Tasten.

| Tasten | Spieler 1 | Spieler 2 |
|---|---|---|
| Bewegen | W A S D | Pfeiltasten |
| Aktionstasten, obere Reihe (Pad X Y R1 L1) | U I O P | Ziffernblock 7 8 9 − |
| Aktionstasten, untere Reihe (Pad A B R2 L2) | J K L ; | Ziffernblock 4 5 6 + |
| Start / Münze | 1 / 5 | 2 / 6 |

In KOF liegen damit A C (A+B) (A+C) über B D (C+D) (B+D); in SSF4 LP MP HP
über LK MK HK. Auf der Spielseite des Launchers lassen sich die Tasten ändern (Steuerung, Tab Tastatur: eine
Taste anklicken, die neue drücken), gespeichert als `X2_KEYS` (siehe
[Debugging](Debugging.md#switches)).

| Tasten | |
|---|---|
| F2 / F1 | Test / Service |
| F5 / F7 | State speichern / State laden (ein Slot; siehe [Save States](Save-States.md)) |
| F9 | Aufzeichnung: jeden Draw des nächsten Frames protokollieren |
| F10 | FPS-Anzeige |
| F11 / F12 / Esc | Vollbild / Screenshot / Beenden |

## Pads {#pads}

- **Spieler.** Pads werden den Spielern 1-2 zugeordnet.
- **Select / Back** (sofern `X2_PAD` die Taste nicht anders belegt; siehe [Automaten und Arcade-Encoder](#cabinets-and-arcade-encoders)):
  - Gedrückt: Münze.
  - 2 s gehalten: Testmenü (jedes Spiel bestätigt seine Einträge mit seiner eigenen Taste: KOF Maximum Impact Regulation A mit C in den Unterseiten; siehe die Spielseiten).
  - Mit Start (eigenständige App): beenden.
- **L3 / R3** bleiben frei für Hotkeys des Frontends.
- **Touch.** Auf Touchscreens ohne Pad erscheint ein Bildschirm-Pad mit
  den Tasten des Spiels, Schläge über Tritten: KOF A C über B D (leichter und schwerer
  Schlag über leichtem und schwerem Tritt), SSF4 LP MP HP über LK MK HK,
  BlazBlue A B C über D, Samurai Shodown EoD A B C über R. Im Querformat liegt es
  über dem Bild; im Hochformat rückt das Bild nach oben, und
  Stick und Tasten sitzen darunter.
  Das Neo-Geo-Layout legt A B C D in eine Reihe; ein eigenes legt für jede der acht
  Tasten (zwei Reihen zu vier) eine Taste oder eine Kombination fest (in den Spieleinstellungen
  des Launchers, den Core-Optionen von RetroArch oder mit `X2_TOUCH_BUTTONS`). COIN und START sitzen unten
  in der Mitte.

### Standardbelegungen {#default-layouts}

Jedes Spiel beginnt mit dem Pad seiner Konsolenversion (wo es eine gibt), damit
es sich so spielt wie auf PS3 oder Xbox 360.

| Spiel | Belegung |
|---|---|
| KOF XII / XIII / XIII Climax / '98 UM / '98 UM FE / 2002 UM / Maximum Impact RA | Das Xbox-360- und PS3-Pad von KOF XII / XIII, in jedem KOF gleich: A (leichter Schlag) auf Square / X, C (schwerer Schlag) auf Triangle / Y, B (leichter Tritt) auf Cross / A, D (schwerer Tritt) auf Circle / B. L1 = A+C, L2 = B+D, R1 = A+B (Ausweichen), R2 = C+D (Blowback). |
| SSF4 AE | LP MP HP auf Y X R1, LK MK HK auf B A R2. L1 = alle drei Schläge, L2 = alle drei Tritte. |
| BlazBlue CS / CT, Chaos Breaker | Das PS3-Pad von BlazBlue CS: A auf Square / X, B auf Triangle / Y, C auf Circle / B, D auf Cross / A. R1 = B+C (Wurf), R2 = A+B (Barriere), L1 = A+B+C, L2 = A+B+C+D. |
| Persona 4 Arena | Sein PS3- / Xbox-360-Pad: A (leichter Angriff) auf Square / X, B (schwerer Angriff) auf Cross / A, C (leichte Persona) auf Triangle / Y, D (schwere Persona) auf Circle / B. Schultertasten wie bei BlazBlue. |
| Samurai Shodown EoD | Wie BlazBlue, mit R anstelle von D: A B C auf Square Triangle Circle, R auf Cross. R1 = B+C, R2 = A+B, L1 = A+B+C, L2 = A+B+C+R. |
| Gouketsuji Ichizoku Matsuri | Wie KOF, mit LP LK HP HK für A B C D: LP auf Square / X, HP auf Triangle / Y, LK auf Cross / A, HK auf Circle / B. L1 = LP+HP, L2 = LK+HK, R1 = LP+LK, R2 = HP+HK. |

### `X2_PAD` {#x2_pad}

`X2_PAD=<pad button>=<cabinet buttons>,...` ändert die Belegung. Die Zeile gehört in die
Umgebung oder in die `x2.env` des Spielordners. Unter Android schreibt der Einstellungsbildschirm
der App (vom Startbildschirm aus zu öffnen) die Voreinstellungen unten für Sie.
- **Pad-Tasten:** `south east west north l1 r1 l2 r2 l3 r3` sowie `back start misc p1-p4`; `b0`-`b31` an einem Controller ohne bekanntes Layout (siehe [Automaten und Arcade-Encoder](#cabinets-and-arcade-encoders)).
- **Automatentasten:**

| Wert | Bedeutung |
|---|---|
| `a`-`f` | A-D von KOF, dazu E F auf den beiden freien Tasten des Panels (SHOT3 und SHOT6; KOF 2002 UM: SHOT5, SHOT6) |
| `1`-`6` | Automatentasten SHOT1-6 |
| `t` / `v` | Test / Service |
| `k` / `s` | Münze (gehalten: Testmenü) / Start |
| `-` | nichts |

Mehrere Werte zusammen lassen eine Taste mehrere auf einmal drücken
(`r2=123`). In KOF senden `e` und `f` die beiden freien Tasten des Panels, für
alle, die alle sechs auf dem Pad haben wollen, z. B. E auf L1 und F auf R1 anstelle
der Standardbelegung A+C und A+B:

```
X2_PAD=west=a,south=b,north=c,east=d,l1=e,l2=bd,r1=f,r2=cd
```

8-Tasten-Sticks mit den Reihen L1 Y X R1 / L2 B A R2:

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

`X2_PAD2` gibt Spieler 2 (dem zweiten Controller und den Spieler-2-Tasten der
Tastatur) eine eigene Belegung, in derselben Syntax; ohne sie verwendet Spieler 2
`X2_PAD`.

**Einstellungen → Controller im Launcher** richtet die Steuerung einmal für alle
Spiele ein: den Controller jedes Spielers (einen der angeschlossenen, nach Name, oder die
Tastatur: `X2_PLAYER1` / `X2_PLAYER2`), seine Tastennamen, die Bauform (ein
Controller mit der Standardbelegung des Spiels oder ein Arcade-Stick: 4 in einer Reihe, 3 + 3,
4 + 4, 4 + 4 mit LB / LT vorne), die Tasten pro Art von
Spiel (KOF und andere, Street Fighter IV, BlazBlue und andere; Spieler 2
wie Spieler 1 oder mit eigener Belegung) und die Tastaturtasten beider Spieler, gezeichnet auf einer
Tastatur in der Farbe jedes Spielers. Jedes Spiel folgt diesen Einstellungen, außer *Für dieses Spiel anpassen*
ist auf der Seite des Spiels eingeschaltet, was von diesen Einstellungen ausgeht;
Einstellungen → Controller listet diese Spiele auf und kann sie wieder folgen lassen.
Der Launcher schreibt das Ergebnis in die `x2.env` jedes Spiels (gekennzeichnet als aus den
Controller-Einstellungen stammend), sodass ES-DE, RetroArch und ein eigenständig gestarteter `x2-player`
es ebenfalls bekommen.

Die Spielseite des Launchers bearbeitet die Belegung, ohne sie eintippen zu müssen: eine Voreinstellung wählen,
eine Taste am gezeichneten Controller anklicken und wählen, was sie tut, oder
neben einer Aktion auf Zuweisen klicken und dann die Controller-Taste dafür drücken. Die Zeichnung
verwendet die Tastennamen Ihres Controllers (Xbox oder PlayStation, erkannt, sobald Sie
eine Taste darauf drücken, oder von Hand gewählt) und lässt die gehaltenen Tasten aufleuchten. Für einen
Arcade-Stick wählen Sie dessen Bauform unter *Dein Controller* (4 in einer Reihe, 3 + 3,
4 + 4 oder 4 + 4 mit LB / LT vorne in jeder Reihe): Die Zeichnung zeigt dann den
Stick, und *Belegung dieses Spiels verwenden* legt die Tasten des Spiels auf seine Reihen
(die 8-Tasten-Zeilen oben, und dieselbe Idee für die anderen Bauformen). Ein
4-Tasten-Stick wird so gezeichnet, dass er von links nach rechts A B X Y sendet. Die
ganze Belegung wird als eine `X2_PAD`-Zeile gespeichert.

In RetroArch gelten Remaps zusätzlich, genau wie bei FBNeo.

### Automaten und Arcade-Encoder {#cabinets-and-arcade-encoders}

Ein Automat oder ein selbstgebauter Stick an einem Encoder (Zero Delay, Xin-Mo, eine
Brook- oder I-PAC-Platine im Gamepad-Modus) braucht keinen Fork des Projekts:

- **Münze und Start sind Tasten wie alle anderen.** `k` ist Münze (2 s gehalten:
  das Testmenü) und `s` Start, also können die COIN- und START-Tasten des Panels
  liegen, wo die Verkabelung sie hinlegt: `X2_PAD=b8=k,b9=s`. Back / Select und
  Start bleiben Münze und Start, sofern die Zeile sie nicht anders belegt
  (`back=-` gibt Back frei).
- **Test und Service** (`t`, `v`) lassen sich ebenfalls auf jede Taste legen, für ein Bedienpanel.
- **Encoder, für die SDL keine Zuordnung hat,** funktionieren trotzdem: Der Player
  öffnet sie als einfachen Joystick, nimmt den Hat (oder die ersten beiden Achsen)
  als Stick und nennt ihre Tasten `b0`, `b1`, ... so, wie der Encoder sie
  nummeriert. Das Log meldet es beim Öffnen ("no gamepad mapping: raw, 12 buttons
  as b0-b11"). *Zuweisen* im Launcher liest sie auch: Zuweisen drücken, dann die
  Taste am Panel.
- **Die Nummer einer Taste finden** Sie mit `X2_PADLOG=1`: Jeder Druck loggt den
  Namen der Taste und was sie an das Spiel sendet.
- **Zwei Encoder, zwei Spieler:** `X2_PLAYER1` / `X2_PLAYER2` wählen jeden per
  Namen (Einstellungen → Controller tut das aus einer Liste); `X2_PAD2` gibt
  Spieler 2 ein eigenes Layout.

Ein Panel mit acht Tasten auf `b0`-`b7`, COIN auf `b8` und START auf `b9`, für
KOF XIII mit A C über B D:

```
X2_PAD=b0=a,b1=c,b4=b,b5=d,b8=k,b9=s
```

Im RetroArch-Core folgen Select und Start ebenso `back` und `start`. Die
zusätzlichen Tasten eines Pads haben auch Namen: `back`, `start`, `misc`
(Share / Mikrofon) und die Paddles `p1`-`p4`.

## Nummern der Automatentasten {#cabinet-button-numbers}

| Spiel | SHOT1 | SHOT2 | SHOT3 | SHOT4 | SHOT5 | SHOT6 |
|---|---|---|---|---|---|---|
| KOF XII / XIII / Climax / '98 UM / '98 UM FE | A | C | — | B | D | — |
| KOF 2002 UM | A | B | C | D | — | — |
| SSF4 AE | LP | MP | HP | LK | MK | HK |
| BlazBlue CS / CT, Chaos Breaker, Persona 4 Arena | A | B | C | D | — | — |
| Samurai Shodown EoD | A | B | C | R | — | — |
| Gouketsuji Ichizoku Matsuri | LP | HP | — | LK | HK | — |

## Geskriptete Eingabe (`X2_INPUT`) {#scripted-input-x2_input}

`X2_INPUT="600:c,606:-,700:s"` drückt Tasten in bestimmten Frames:

| Taste | Bedeutung |
|---|---|
| `c` | Münze |
| `s` | Start |
| `u d l r` | Stick |
| `a b x y 5 6` | Automatentasten SHOT1-6 |
| `t` / `v` | Test / Service |
| `p` | F9-Aufzeichnung |
| `-` | alles loslassen |

Großbuchstaben (`C S U D L R A B X Y`) steuern Spieler 2. Das funktioniert in beiden
Frontends, und so erreichen automatisierte Tests die Charakterauswahl und Kämpfe.
