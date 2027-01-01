# Controls

## Keyboard (standalone app)

Two players on one keyboard. Each player's keys work as a controller: the
eight button keys are a pad's face and shoulder buttons, so they press what
the game's pad layout says (below, or your own layout in the launcher), and
every game gets its buttons.

| Keys | Player 1 | Player 2 |
|---|---|---|
| move | W A S D | arrows |
| buttons, top row (pad X Y R1 L1) | U I O P | numpad 7 8 9 − |
| buttons, bottom row (pad A B R2 L2) | J K L ; | numpad 4 5 6 + |
| start / coin | 1 / 5 | 2 / 6 |

In KOF that puts A C (A+B) (A+C) over B D (C+D) (B+D); in SSF4 LP MP HP
over LK MK HK. The launcher's game page changes the keys (Controls, Keyboard tab: click a
key, press the new one), saved as `X2_KEYS` (see
[Debugging](Debugging.md#switches)).

| Keys | |
|---|---|
| F2 / F1 | test / service |
| F5 / F7 | save state / load state (one slot; see [Save states](Save-States.md)) |
| F9 | capture: log every draw of the next frame |
| F10 | FPS overlay |
| F11 / F12 / Esc | fullscreen / screenshot / quit |

## Pads

- **Players.** Pads map to players 1-2.
- **Select / Back** (unless `X2_PAD` maps it to something else; see [Cabinets and arcade encoders](#cabinets-and-arcade-encoders)):
  - Pressed: coin.
  - Held for 2 s: test menu (each game confirms its items with its own button: KOF Maximum Impact Regulation A, C in the sub-pages; see the game pages).
  - With Start (standalone app): quit.
- **L3 / R3** stay free for frontend hotkeys.
- **Touch.** On touch screens without a pad, an on-screen pad appears with
  the game's buttons, punches over kicks: KOF A C over B D (light and heavy
  punch over light and heavy kick), SSF4 LP MP HP over LK MK HK,
  BlazBlue A B C over D (Arcana Heart 3 too: E is in the custom layouts), Samurai Shodown EoD A B C over R. Sideways it lies
  over the picture; held upright, the picture moves to the top and the
  stick and buttons sit below it.
  The Neo Geo layout puts A B C D in a row; a custom one sets each of eight
  buttons (two rows of four) to a button or a combination (the launcher's
  game settings, the RetroArch core's options, or `X2_TOUCH_BUTTONS`). COIN and START sit at the bottom
  in the middle.

### Default layouts

Each game starts with the pad of its console version (where there is one), so
it plays as it does on PS3 or Xbox 360.

| Game | Layout |
|---|---|
| KOF XII / XIII / XIII Climax / '98 UM / '98 UM FE / 2002 UM / Maximum Impact RA | KOF XII / XIII's Xbox 360 and PS3 pad, the same in every KOF: A (light punch) on Square / X, C (heavy punch) on Triangle / Y, B (light kick) on Cross / A, D (heavy kick) on Circle / B. L1 = A+C, L2 = B+D, R1 = A+B (evade), R2 = C+D (blowback). |
| SSF4 AE | LP MP HP on Y X R1, LK MK HK on B A R2. L1 = three punches, L2 = three kicks. |
| BlazBlue CS / CT, Chaos Breaker | BlazBlue CS's PS3 pad: A on Square / X, B on Triangle / Y, C on Circle / B, D on Cross / A. R1 = B+C (throw), R2 = A+B (barrier), L1 = A+B+C, L2 = A+B+C+D. |
| Persona 4 Arena | Its PS3 / Xbox 360 pad: A (light attack) on Square / X, B (heavy attack) on Cross / A, C (light Persona) on Triangle / Y, D (heavy Persona) on Circle / B. Shoulders as BlazBlue. |
| Samurai Shodown EoD | As BlazBlue, with R in place of D: A B C on Square Triangle Circle, R on Cross. R1 = B+C, R2 = A+B, L1 = A+B+C, L2 = A+B+C+R. |
| Arcana Heart 3 LMSS | As BlazBlue, with E on R1: A B C on Square Triangle Circle, D on Cross. R1 = E, R2 = A+B, L1 = A+B+C, L2 = A+B+C+D. |
| Gouketsuji Ichizoku Matsuri | As KOF, with LP LK HP HK for A B C D: LP on Square / X, HP on Triangle / Y, LK on Cross / A, HK on Circle / B. L1 = LP+HP, L2 = LK+HK, R1 = LP+LK, R2 = HP+HK. |

### `X2_PAD`

`X2_PAD=<pad button>=<cabinet buttons>,...` changes the layout. It goes in the
environment or in the game folder's `x2.env`. On Android, the app's settings
screen (open it from the home screen) writes the presets below for you.
- **Pad buttons:** `south east west north l1 r1 l2 r2 l3 r3`, and `back start misc p1-p4`; `b0`-`b31` on a controller with no known layout (see [Cabinets and arcade encoders](#cabinets-and-arcade-encoders)).
- **Cabinet buttons:**

| Value | Meaning |
|---|---|
| `a`-`f` | KOF's A-D, plus E F on the panel's two spare buttons (SHOT3 and SHOT6) |
| `1`-`6` | cabinet SHOT1-6 |
| `t` / `v` | test / service |
| `k` / `s` | coin (held: test menu) / Start |
| `-` | nothing |

Several values together make one button press several at once
(`r2=123`). In KOF, `e` and `f` send the panel's two spare buttons, for
anyone who wants all six on the pad, e.g. E on L1 and F on R1 in place of
the default A+C and A+B:

```
X2_PAD=west=a,south=b,north=c,east=d,l1=e,l2=bd,r1=f,r2=cd
```

8-button sticks whose rows are L1 Y X R1 / L2 B A R2:

```
# SSF4 AE
X2_PAD=l1=123,west=1,north=2,r1=3,l2=456,south=4,east=5,r2=6
# BlazBlue CS / CT, Chaos Breaker, Persona 4 Arena, Samurai Shodown EoD (R in place of D)
X2_PAD=l1=1,west=2,north=3,r1=123,l2=4,south=23,east=12,r2=1234
# KOF (A C over B D)
X2_PAD=l1=a,west=c,north=cd,r1=bcd,l2=b,south=d,east=ab,r2=abc
# Gouketsuji Ichizoku Matsuri (punches over kicks; north HP+HK, east LP+LK, R1 LK+HP+HK, R2 LP+LK+HP)
X2_PAD=l1=1,west=2,north=25,r1=245,l2=4,south=5,east=14,r2=124
# Arcana Heart 3 LMSS (A B C over D, E under C, as the cabinet; south A+B, R1 A+B+C, R2 A+B+C+D)
X2_PAD=l1=1,west=2,north=3,r1=123,l2=4,south=12,east=6,r2=1234
```

`X2_PAD2` gives player 2 (the second controller, and the keyboard's player 2
keys) a layout of their own, in the same syntax; without it player 2 uses
`X2_PAD`.

**The launcher's Settings → Controllers** sets controls up once for every
game: each player's controller (one of those connected, by name, or the
keyboard: `X2_PLAYER1` / `X2_PLAYER2`), its button names, the layout (a
controller with the game's default, or an arcade stick: 4 in a row, 3 + 3,
4 + 4, 4 + 4 with LB / LT leading), the buttons per kind of
game (KOF and others, Street Fighter IV, BlazBlue and others; player 2 the
same as player 1 or their own) and both players' keyboard keys, drawn on a
keyboard in each player's colour. Every game follows it unless *Customize for
this game* is on on the game's page, which starts from these settings;
Settings → Controllers lists those games and can make them follow it again.
The launcher writes the result to each game's `x2.env` (marked as coming
from the controller settings), so ES-DE, RetroArch and `x2-player` started on
its own get it too.

The launcher's game page edits the layout without typing it: pick a preset,
click a button on the drawn controller and choose what it does, or press
Assign next to an action and then the controller button for it. The drawing
uses your controller's button names (Xbox or PlayStation, detected once you
press a button on it, or chosen by hand) and lights up the buttons you hold. For an
arcade stick, pick its layout under *Your controller* (4 in a row, 3 + 3,
4 + 4, or 4 + 4 with LB / LT leading each row): the drawing then shows the
stick, and *Use this game's layout* sets up the game's buttons on its rows
(the 8-button lines above, and the same idea for the other layouts). A
4-button stick is drawn as sending A B X Y from left to right. It
saves the whole layout as one `X2_PAD` line.

In RetroArch, remaps apply on top, exactly as with FBNeo.

### Cabinets and arcade encoders

A cabinet or a home-built stick wired to an encoder (Zero Delay, Xin-Mo, a
Brook or I-PAC board in gamepad mode) needs no fork of the project:

- **Coin and Start are buttons like the others.** `k` is coin (held for 2 s:
  the test menu) and `s` is Start, so a panel's own COIN and START buttons can
  be wherever the wiring puts them: `X2_PAD=b8=k,b9=s`. Back / Select and
  Start keep coin and Start unless the line maps them to something else
  (`back=-` frees Back).
- **Test and Service** (`t`, `v`) go on any button too, for an operator panel.
- **Encoders SDL has no mapping for** still work: the player opens them as a
  plain joystick, takes the hat (or the first two axes) as the stick, and
  names their buttons `b0`, `b1`, ... as the encoder numbers them. The log
  says so when it opens one ("no gamepad mapping: raw, 12 buttons as b0-b11").
  The launcher's *Assign* reads these too: press Assign, then the panel
  button.
- **Find a button's number** with `X2_PADLOG=1`: each press logs the button's
  name and what it sends to the game.
- **Two encoders, two players:** `X2_PLAYER1` / `X2_PLAYER2` pick each by
  name (Settings → Controllers does it from a list); `X2_PAD2` gives player 2
  a layout of their own.

A panel with eight buttons on `b0`-`b7`, COIN on `b8` and START on `b9`,
playing KOF XIII with A C over B D:

```
X2_PAD=b0=a,b1=c,b4=b,b5=d,b8=k,b9=s
```

In the RetroArch core, Select and Start follow `back` and `start` the same way. A pad's extra buttons have names as well: `back`, `start`, `misc` (Share /
mic) and the paddles `p1`-`p4`.

## Cabinet button numbers

| Game | SHOT1 | SHOT2 | SHOT3 | SHOT4 | SHOT5 | SHOT6 |
|---|---|---|---|---|---|---|
| KOF XII / XIII / Climax / '98 UM / '98 UM FE / 2002 UM | A | C | — | B | D | — |
| SSF4 AE | LP | MP | HP | LK | MK | HK |
| BlazBlue CS / CT, Chaos Breaker, Persona 4 Arena | A | B | C | D | — | — |
| Samurai Shodown EoD | A | B | C | R | — | — |
| Arcana Heart 3 LMSS | A | B | C | D | — | E |
| Gouketsuji Ichizoku Matsuri | LP | HP | — | LK | HK | — |

## Scripted input (`X2_INPUT`)

`X2_INPUT="600:c,606:-,700:s"` presses keys at given frames:

| Key | Meaning |
|---|---|
| `c` | coin |
| `s` | start |
| `u d l r` | stick |
| `a b x y 5 6` | cabinet SHOT1-6 |
| `t` / `v` | test / service |
| `p` | F9 capture |
| `-` | release everything |

Upper case (`C S U D L R A B X Y`) drives player 2. It works in both front
ends and is how automated tests reach character select and fights.
