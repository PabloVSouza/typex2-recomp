<!-- translated from docs/Controls.md at 924783b -->

# Commandes

> **Traduction à la date du 2026-12-19.** Cette page n'est peut-être pas à jour : la [page en anglais](../Controls.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

## Clavier (application autonome) {#keyboard-standalone-app}

Deux joueurs sur un même clavier. Les touches de chaque joueur font office
de manette : les huit touches de boutons sont les boutons de façade et de
tranche d'une manette, donc elles actionnent ce que dit la disposition de
manette du jeu (ci-dessous, ou votre propre disposition dans le launcher),
et chaque jeu reçoit ses boutons.

| Touches | Joueur 1 | Joueur 2 |
|---|---|---|
| déplacement | W A S D | flèches |
| boutons, rangée du haut (manette X Y R1 L1) | U I O P | pavé numérique 7 8 9 − |
| boutons, rangée du bas (manette A B R2 L2) | J K L ; | pavé numérique 4 5 6 + |
| start / pièce | 1 / 5 | 2 / 6 |

Dans KOF, cela place A C (A+B) (A+C) au-dessus de B D (C+D) (B+D) ; dans
SSF4, LP MP HP au-dessus de LK MK HK. La page du jeu dans le launcher change
les touches (Commandes, onglet Clavier : cliquez sur une touche, appuyez sur
la nouvelle), enregistrées dans `X2_KEYS` (voir
[Débogage](Debugging.md#switches)).

| Touches | |
|---|---|
| F2 / F1 | test / service |
| F5 / F7 | sauvegarder l'état / charger l'état (un emplacement ; voir [Sauvegardes d'état](Save-States.md)) |
| F9 | capture : journalise chaque dessin de la frame suivante |
| F10 | affichage des FPS |
| F11 / F12 / Esc | plein écran / capture d'écran / quitter |

## Manettes {#pads}

- **Joueurs.** Les manettes correspondent aux joueurs 1-2.
- **Select / Back** (sauf si `X2_PAD` l'affecte à autre chose ; voir [Bornes et encodeurs arcade](#cabinets-and-arcade-encoders)) :
  - Appuyé : pièce.
  - Maintenu 2 s : menu de test (chaque jeu valide ses entrées avec son propre bouton : KOF Maximum Impact Regulation A, C dans les sous-pages ; voir les pages des jeux).
  - Avec Start (application autonome) : quitter.
- **L3 / R3** restent libres pour les raccourcis du frontend.
- **Tactile.** Sur les écrans tactiles sans manette, une manette à l'écran
  apparaît avec les boutons du jeu, poings au-dessus des pieds : KOF A C
  au-dessus de B D (poing faible et fort au-dessus de pied faible et fort),
  SSF4 LP MP HP au-dessus de LK MK HK, BlazBlue A B C au-dessus de D,
  Samurai Shodown EoD A B C au-dessus de R. En paysage, elle se superpose à
  l'image ; tenu à la verticale, l'image monte en haut et le stick et les
  boutons se placent en dessous.
  La disposition Neo Geo met A B C D en ligne ; une disposition
  personnalisée attribue à chacun des huit boutons (deux rangées de quatre)
  un bouton ou une combinaison (les réglages du jeu dans le launcher, les
  options du core RetroArch, ou `X2_TOUCH_BUTTONS`). COIN et START sont en
  bas au milieu.

### Dispositions par défaut {#default-layouts}

Chaque jeu démarre avec la manette de sa version console (quand il y en a
une), donc il se joue comme sur PS3 ou Xbox 360.

| Jeu | Disposition |
|---|---|
| KOF XII / XIII / XIII Climax / '98 UM / '98 UM FE / 2002 UM / Maximum Impact RA | La manette Xbox 360 et PS3 de KOF XII / XIII, la même dans tous les KOF : A (poing faible) sur Square / X, C (poing fort) sur Triangle / Y, B (pied faible) sur Cross / A, D (pied fort) sur Circle / B. L1 = A+C, L2 = B+D, R1 = A+B (esquive), R2 = C+D (blowback). |
| SSF4 AE | LP MP HP sur Y X R1, LK MK HK sur B A R2. L1 = trois poings, L2 = trois pieds. |
| BlazBlue CS / CT, Chaos Breaker | La manette PS3 de BlazBlue CS : A sur Square / X, B sur Triangle / Y, C sur Circle / B, D sur Cross / A. R1 = B+C (chope), R2 = A+B (barrier), L1 = A+B+C, L2 = A+B+C+D. |
| Persona 4 Arena | Sa manette PS3 / Xbox 360 : A (attaque faible) sur Square / X, B (attaque forte) sur Cross / A, C (Persona faible) sur Triangle / Y, D (Persona fort) sur Circle / B. Gâchettes et boutons de tranche comme BlazBlue. |
| Samurai Shodown EoD | Comme BlazBlue, avec R à la place de D : A B C sur Square Triangle Circle, R sur Cross. R1 = B+C, R2 = A+B, L1 = A+B+C, L2 = A+B+C+R. |
| Gouketsuji Ichizoku Matsuri | Comme KOF, avec LP LK HP HK pour A B C D : LP sur Square / X, HP sur Triangle / Y, LK sur Cross / A, HK sur Circle / B. L1 = LP+HP, L2 = LK+HK, R1 = LP+LK, R2 = HP+HK. |

### `X2_PAD` {#x2_pad}

`X2_PAD=<pad button>=<cabinet buttons>,...` change la disposition. Il se
met dans l'environnement ou dans le `x2.env` du dossier du jeu. Sur Android,
l'écran de réglages de l'app (ouvrez-le depuis l'écran d'accueil) écrit pour
vous les préréglages ci-dessous.
- **Boutons de la manette :** `south east west north l1 r1 l2 r2 l3 r3`, et `back start misc p1-p4` ; `b0`-`b31` sur une manette sans disposition connue (voir [Bornes et encodeurs arcade](#cabinets-and-arcade-encoders)).
- **Boutons de la borne :**

| Valeur | Signification |
|---|---|
| `a`-`f` | A-D de KOF, plus E F sur les deux boutons libres du panneau (SHOT3 et SHOT6 ; KOF 2002 UM : SHOT5, SHOT6) |
| `1`-`6` | SHOT1-6 de la borne |
| `t` / `v` | test / service |
| `k` / `s` | pièce (maintenu : menu de test) / Start |
| `-` | rien |

Plusieurs valeurs ensemble font qu'un bouton en actionne plusieurs à la fois
(`r2=123`). Dans KOF, `e` et `f` envoient les deux boutons libres du
panneau, pour qui veut les six sur la manette, par exemple E sur L1 et F sur
R1 à la place des A+C et A+B par défaut :

```
X2_PAD=west=a,south=b,north=c,east=d,l1=e,l2=bd,r1=f,r2=cd
```

Sticks 8 boutons dont les rangées sont L1 Y X R1 / L2 B A R2 :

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

`X2_PAD2` donne au joueur 2 (la deuxième manette, et les touches du joueur
2 au clavier) sa propre disposition, avec la même syntaxe ; sans lui, le
joueur 2 utilise `X2_PAD`.

**Réglages → Manettes dans le launcher** configure les commandes une fois
pour tous les jeux : la manette de chaque joueur (l'une de celles
branchées, par son nom, ou le clavier : `X2_PLAYER1` / `X2_PLAYER2`), ses
noms de boutons, la disposition (une manette avec le réglage par défaut du
jeu, ou un stick arcade : 4 en ligne, 3 + 3, 4 + 4, 4 + 4 avec LB / LT
d'abord), les boutons par type de jeu (KOF et autres, Street Fighter IV,
BlazBlue et autres ; le joueur 2 comme le joueur 1 ou avec les siens) et
les touches de clavier des deux joueurs, dessinées sur un clavier aux
couleurs de chaque joueur. Chaque jeu suit ces réglages, sauf si
*Personnaliser pour ce jeu* est activé sur la page du jeu, qui part alors
de ces réglages ; Réglages → Manettes liste ces jeux et peut leur faire
suivre à nouveau les réglages. Le launcher écrit le résultat dans le
`x2.env` de chaque jeu (marqué comme venant des réglages des manettes),
donc ES-DE, RetroArch et `x2-player` lancé seul le reçoivent aussi.

La page du jeu dans le launcher modifie la disposition sans rien taper :
choisissez un préréglage, cliquez sur un bouton de la manette dessinée et
choisissez ce qu'il fait, ou appuyez sur Attribuer à côté d'une action puis
sur le bouton de la manette correspondant. Le dessin utilise les noms de
boutons de votre manette (Xbox ou PlayStation, détectés dès que vous
appuyez sur un de ses boutons, ou choisis à la main) et allume les boutons
que vous maintenez. Pour un stick arcade, choisissez sa disposition sous
*Votre manette* (4 en ligne, 3 + 3, 4 + 4, ou 4 + 4 avec LB / LT en tête de
chaque rangée) : le dessin montre alors le stick, et *Utiliser la
disposition de ce jeu* place les boutons du jeu sur ses rangées (les lignes
8 boutons ci-dessus, et la même idée pour les autres dispositions). Un
stick 4 boutons est dessiné comme envoyant A B X Y de gauche à droite. La
page enregistre toute la disposition sur une seule ligne `X2_PAD`.

Dans RetroArch, les remappages s'appliquent par-dessus, exactement comme
avec FBNeo.

### Bornes et encodeurs arcade {#cabinets-and-arcade-encoders}

Une borne ou un stick fait maison branché sur un encodeur (Zero Delay, Xin-Mo, une
carte Brook ou I-PAC en mode manette) n'a pas besoin d'un fork du projet :

- **Pièce et Start sont des boutons comme les autres.** `k` est la pièce (maintenu
  2 s : le menu de test) et `s` Start, donc les boutons COIN et START du panneau
  peuvent être là où le câblage les met : `X2_PAD=b8=k,b9=s`. Back / Select et
  Start gardent pièce et Start sauf si la ligne les affecte à autre chose
  (`back=-` libère Back).
- **Test et Service** (`t`, `v`) se placent aussi sur n'importe quel bouton, pour un panneau d'opérateur.
- **Les encodeurs que SDL ne connaît pas** fonctionnent aussi : le player les ouvre
  comme un simple joystick, prend le hat (ou les deux premiers axes) comme stick et
  nomme leurs boutons `b0`, `b1`, ... dans la numérotation de l'encodeur. Le
  journal le signale à l'ouverture (« no gamepad mapping: raw, 12 buttons as
  b0-b11 »). *Attribuer* dans le launcher les lit aussi : appuyez sur Attribuer,
  puis sur le bouton du panneau.
- **Trouvez le numéro d'un bouton** avec `X2_PADLOG=1` : chaque appui journalise
  le nom du bouton et ce qu'il envoie au jeu.
- **Deux encodeurs, deux joueurs :** `X2_PLAYER1` / `X2_PLAYER2` choisissent
  chacun par son nom (Réglages → Manettes le fait depuis une liste) ; `X2_PAD2`
  donne au joueur 2 sa propre disposition.

Un panneau à huit boutons sur `b0`-`b7`, COIN sur `b8` et START sur `b9`, pour
KOF XIII avec A C au-dessus de B D :

```
X2_PAD=b0=a,b1=c,b4=b,b5=d,b8=k,b9=s
```

Dans le core RetroArch, Select et Start suivent `back` et `start` de la même façon.
Les boutons supplémentaires d'une manette ont aussi un nom : `back`, `start`,
`misc` (Share / micro) et les palettes `p1`-`p4`.

## Numéros des boutons de la borne {#cabinet-button-numbers}

| Jeu | SHOT1 | SHOT2 | SHOT3 | SHOT4 | SHOT5 | SHOT6 |
|---|---|---|---|---|---|---|
| KOF XII / XIII / Climax / '98 UM / '98 UM FE | A | C | — | B | D | — |
| KOF 2002 UM | A | B | C | D | — | — |
| SSF4 AE | LP | MP | HP | LK | MK | HK |
| BlazBlue CS / CT, Chaos Breaker, Persona 4 Arena | A | B | C | D | — | — |
| Samurai Shodown EoD | A | B | C | R | — | — |
| Gouketsuji Ichizoku Matsuri | LP | HP | — | LK | HK | — |

## Entrées scriptées (`X2_INPUT`) {#scripted-input-x2_input}

`X2_INPUT="600:c,606:-,700:s"` appuie sur des touches à des frames données :

| Touche | Signification |
|---|---|
| `c` | pièce |
| `s` | start |
| `u d l r` | stick |
| `a b x y 5 6` | SHOT1-6 de la borne |
| `t` / `v` | test / service |
| `p` | capture F9 |
| `-` | tout relâcher |

Les majuscules (`C S U D L R A B X Y`) pilotent le joueur 2. Cela fonctionne
dans les deux front ends, et c'est ainsi que les tests automatisés
atteignent la sélection des personnages et les combats.
