<!-- translated from docs/Game-KOF-98-UM-FE.md at 733af81 -->

# The King of Fighters '98 Ultimate Match Final Edition

> **Traduction à la date du 2026-12-23.** Cette page n'est peut-être pas à jour : la [page en anglais](../Game-KOF-98-UM-FE.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

![The King of Fighters '98 Ultimate Match Final Edition, en fonctionnement dans typex2-recomp](../images/kof98umfe.jpg)

| | |
|---|---|
| Carte | Type X2, NESiCAxLive (SNK Playmore, 2011 ; cette version : 1.10, 2011/11/25) |
| id `games/` | `kof98umfe` |
| État | **Jouable** sur macOS et dans l'app Android : mode attract, pièce / start, l'invite NESiCA, How to Play, choix du mode, des membres et de l'ordre, combats, menu de test. Les combats tournent à 60 fps sur la tablette de test (environ 3 ms de travail du jeu par frame) ; RetroArch pas encore testé. |
| Exécutable | `game.exe` (les dumps au format TeknoParrot fonctionnent : les fichiers supplémentaires du dossier sont ignorés) |
| SHA-256 testé | `61948abaaabb1b4dba9fa443936978e053fef15b741d917f287fea0cb38190ca` (`game.exe`) ; voir [exécutables testés](Game-Status.md#tested-executables) |
| Résolutions | 640×480 |

## Commandes {#controls}

L'INPUT SETTING du menu de test place poing faible / fort sur les boutons A
et B de la borne et pied faible / fort sur D et E (l'INPUT TEST montre A-F
sur SHOT1-6) : la disposition de KOF XII (SHOT1 SHOT2 au-dessus de SHOT4
SHOT5), donc les manettes reçoivent la disposition KOF et les lettres a-d de
`X2_PAD` fonctionnent comme dans les autres jeux KOF. Le menu de test
s'ouvre avec le switch test (F2, ou maintenir Select).
[Commandes](Controls.md).

## Ce qu'il a fallu {#what-it-needed}

Presque rien de nouveau : le jeu est construit comme KOF 2002 UM et utilise
les mêmes pièces.

- **E/S.** Les commandes viennent de la carte FAST I/O de Taito
  (`iDmacDrv32.dll`, comme Goketsuji et KOF 2002 UM) ; le périphérique JVS
  sur COM2 est le lecteur de cartes NESiCA (sans carte). Le pipe du client
  NESiCAxLive est celui de KOF 2002 UM (`hle/nesys.c`).
- **Shift-JIS.** L'invite NESiCA et le menu de test sont du texte japonais
  dessiné avec `GetGlyphOutlineA` : le jeu tourne avec la page de code 932,
  comme les autres jeux NESiCAxLive.
- **Fichiers BMP dans D3DX.** Les écrans de logo sont des BMP 24 bits
  chargés avec `D3DXCreateTextureFromFileExA`, qui ne lisait que le DDS et
  le PNG. Le jeu ajoute chaque texture chargée à une liste sans vérifier le
  résultat, donc un chargement raté y mettait un pointeur périmé (une
  texture de palette), libéré deux fois quand le mode attract boucle : un
  plantage au bout d'environ deux minutes. D3DX lit maintenant les BMP non
  compressés (8, 24 et 32 bits). KOF 2002 UM charge les mêmes fichiers et
  avait le même plantage.

## Problèmes connus {#known-issues}

- À la sélection des membres, les appuis scriptés de moins d'environ
  10 frames étaient manqués (les plus longs fonctionnent).
