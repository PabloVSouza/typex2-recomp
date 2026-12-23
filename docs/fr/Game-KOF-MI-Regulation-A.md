<!-- translated from docs/Game-KOF-MI-Regulation-A.md at 733af81 -->

# The King of Fighters: Maximum Impact Regulation A

> **Traduction à la date du 2026-12-23.** Cette page n'est peut-être pas à jour : la [page en anglais](../Game-KOF-MI-Regulation-A.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

![The King of Fighters: Maximum Impact Regulation A, en fonctionnement dans typex2-recomp](../images/kofmira.jpg)

| | |
|---|---|
| Carte | Type X2 (2007, SNK Playmore) |
| id `games/` | `kofmira` |
| État | **Jouable** sur macOS et dans l'app Android : vidéo d'introduction, démo attract, menu de test, sélection des personnages et combats. Dans RetroArch, combats (scriptés : trois personnages, couleurs et ordre) à 60 fps. |
| Exécutable | `game.exe` (PE32, image de 28 MB ; moteur RenderWare ; données dans `data/`, `diskimg/`) |
| SHA-256 testé | `cc40c926e19f17dd373c87a3d83120cb6c22c2f3ca9b492e28a6178813f6256f` (`game.exe`) ; voir [exécutables testés](Game-Status.md#tested-executables) |
| Résolutions | 640×480 |

## Commandes {#controls}

Même panneau et même disposition par défaut que [KOF XII](Game-KOF-XII.md).
L'INPUT TEST du jeu confirme A B C D sur SHOT1, SHOT4, SHOT2 et SHOT5 de la
borne.

**Menu de test.** Haut et bas choisissent, gauche et droite changent une
valeur. Dans les sous-pages (vérifié dans GAME SETTING), SAVE&EXIT et EXIT ne
réagissent qu'à **C** (SHOT2 de la borne), pas à A, Start ni au switch test :
avec A, rien ne se passe. SAVE&EXIT écrit les réglages dans
`OptionData` dans le dossier du jeu, relu au démarrage.

## Ce qu'il a fallu {#what-it-needed}

- **Cadence des frames.** La boucle principale (0x40a8b0) boucle sur
  `timeGetTime` et exécute une frame chaque fois que les ms écoulées × 60
  dépassent 1000. Face à l'horloge de l'écran, cela exécutait de temps en
  temps deux frames d'affilée : sur Android, un tiers des frames des écrans
  de sélection et de la scène d'avant-combat arrivaient en retard (12-17 sur
  120 après la correction). Un patch d'octets dans `lift.rs` lui fait
  exécuter une frame par passage.

- **Le runtime C en DLL.** Il lie `MSVCR80.dll` au lieu d'embarquer la CRT
  dans l'exécutable. `hle/msvcrt.c` implémente ses 93 imports. Deux d'entre
  eux (`_acmdln`, `_adjust_fdiv`) sont des variables, que le loader lie
  maintenant comme imports de données.
- **Direct3D 8.** Le jeu fait son rendu avec D3D8. `hle/d3d9.c` contient une
  couche D3D8 par-dessus l'implémentation D3D9 :
  - IDirect3D8 / IDirect3DDevice8 et les vtables D3D8 des textures et des
    surfaces ;
  - les vertex shaders à partir des tokens de déclaration D3D8 (registres
    d'entrée liés par des instructions `dcl` insérées) ;
  - les sampler states définis via les texture stage states ;
  - `SetIndices` avec un sommet de base, `CopyRects` ;
  - les state blocks à base de tokens.
- **Vidéos en overlay DirectDraw.** La vidéo d'introduction est lue dans une
  surface overlay YUY2 : `hle/ddraw.c` fournit les surfaces et le flipping.
  L'overlay est dessiné par-dessus la frame au `Present` et disparaît quand
  le jeu le libère.
- **Recompilateur :**
  - le code d'une seconde section (`PSFD00`, le middleware vidéo) est
    maintenant découvert ;
  - les instructions MMX / SSE2 de saturation, de moyenne, de
    multiplication-addition, de pack et de mélange de mots, utilisées par le
    décodeur vidéo ;
  - `pushf` / `popf` 16 bits (une détection CPUID).
- **Fichiers :** lecture WAV `mmio*`, et chemins relatifs à un lecteur
  (`C:data\x.bmp`, le système de fichiers de RenderWare).
- **Mémoire :** les surfaces sont libérées quand elles sont relâchées. Le
  jeu crée une surface image à chaque frame.
- **Sons des coups :** le jeu joue chaque son depuis un pool de buffers
  dupliqués, encore et encore avec `Play` seul. Un buffer à usage unique
  joué jusqu'au bout a son curseur revenu au début dans DirectSound ; laissé
  à la fin, plus de la moitié des coups d'un combat ne jouaient rien
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)). Les échecs
  de `mmioOpen` dans le journal viennent du jeu qui teste un fichier au-delà
  du dernier de chaque dossier de sons : rien ne manque.

## Problèmes connus {#known-issues}

- Android : la vidéo d'introduction et le mode attract tournent à 60 fps sur la tablette de test (RetroArch et l'app, Vulkan et GL). Les combats scriptés dans RetroArch (`X2_INPUT` : pièce, start, trois personnages avec leurs couleurs, l'ordre avec A B C) tournent à 59,5-60,5 fps avec 13-17 frames en retard sur 120 ; les frames du thread du jeu atteignent 15-23 ms, près du budget. Le début du combat se charge en une frame d'environ 1 s, et chaque membre suivant de l'équipe en 0,3-0,5 s : surtout le chargement du jeu lui-même.
- Rarement, l'effet blanc de garde est dessiné un instant comme une forme noire. Un joueur l'a vu
  sous Windows avec Vulkan comme avec OpenGL ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)) ;
  pas reproduit dans de longs combats scriptés sur macOS, et pas encore de capture d'écran.
- Dans le runtime C, `longjmp` et la distribution des exceptions C++ / SEH ne
  sont pas pris en charge ; ils s'arrêtent avec une erreur nommée.
