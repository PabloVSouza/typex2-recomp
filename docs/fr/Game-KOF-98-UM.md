<!-- translated from docs/Game-KOF-98-UM.md at 733af81 -->

# The King of Fighters '98 Ultimate Match

> **Traduction à la date du 2026-12-23.** Cette page n'est peut-être pas à jour : la [page en anglais](../Game-KOF-98-UM.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

![The King of Fighters '98 Ultimate Match, en fonctionnement dans typex2-recomp](../images/kof98um.jpg)

| | |
|---|---|
| Carte | Type X (2008, SNK Playmore) : le premier jeu Type X du projet |
| id `games/` | `kof98um` |
| État | **Jouable** sur macOS et dans RetroArch sur Android : mode attract, pièce / start, sélection d'équipe et combats avec les niveaux complets et le son ; 60 fps sur la tablette de test (pire pause d'environ 120 ms sur une session de 5 minutes). L'app Android fait tourner un combat scripté à 60 fps. |
| Exécutable | `launcher.exe`. Le runtime cherche `game.exe`, puis `launcher.exe`. |
| SHA-256 testé | `34df7228c337bfc37bce881bef384a5bc15136b28c2fd7651c3f99fa03d507fa` (`launcher.exe`) ; voir [exécutables testés](Game-Status.md#tested-executables) |
| Résolutions | 640×480 |

## Commandes {#controls}

Même panneau et même disposition par défaut que [KOF XII](Game-KOF-XII.md).
L'INPUT TEST du jeu confirme A B C D sur SHOT1, SHOT4, SHOT2 et SHOT5 de la
borne. Le menu de test s'ouvre avec le bouton test (F2, ou maintenir
Select).

## Ce qu'il a fallu {#what-it-needed}

- **Graphismes en pipeline fixe.** Le jeu dessine en partie avec le pipeline
  fixe de Direct3D (`SetFVF` et les états des étages de texture, sans
  shaders). `gfx/ffp.c` génère les shaders vs_2_0 / ps_2_0 équivalents, qui
  suivent ensuite le chemin normal des shaders. Voir
  [Architecture](Architecture.md).
- **Les sommets pré-transformés sautent le vertex shader.** Les niveaux sont
  dessinés avec `SetFVF(XYZRHW | DIFFUSE | TEX1)` alors que le vertex shader
  du jeu est toujours lié. En D3D9, les sommets pré-transformés (XYZRHW)
  contournent le traitement des sommets, donc la matrice du shader, qui
  projette un espace de 320 de large, ne doit pas s'appliquer à ces positions
  en pixels 640×480.
- **Graphismes palettisés.** Les sprites et les tuiles des niveaux sont des
  textures d'index L8, cherchées dans une palette A4R4G4B4 de 16×256 par les
  pixel shaders du jeu.
- **Threads à courte durée de vie.** Chaque minuterie sonore est un
  `timeSetEvent` à usage unique réarmé toutes les 16 ms. Chaque emplacement
  de minuterie garde maintenant un thread réutilisable ; un thread par
  minuterie épuisait la table des handles sur la tablette en quelques
  minutes. Les piles et les blocs des threads sont aussi libérés à la fin
  d'un thread ; avant, l'espace d'adressage s'épuisait au bout d'environ
  30 secondes.
- **PulseEvent.** Les threads sonores attendent le `PulseEvent` de la
  minuterie. L'ancienne version set-yield-reset les affamait, donc il n'y
  avait pas de son. Les threads en attente comparent maintenant un compteur
  d'impulsions.
- **Morceaux de Windows.** `PostMessageA`, `wsprintfA`, `GetMessageA`, des
  stubs de dessin et de boîtes de dialogue (une boîte À propos derrière un
  menu que personne ne peut ouvrir), `SetCurrentDirectoryA`, l'alias D3DX de
  débogage `d3dx9d_36.dll`, `D3DXGetShaderVersion`.

## Problèmes connus {#known-issues}

- Le jeu renvoie sa palette, avec ses neuf niveaux de mip, à chaque frame.
  C'est sans conséquence pour l'instant : la tablette tient 60 fps avec
  environ 3 ms de travail du jeu par frame.
