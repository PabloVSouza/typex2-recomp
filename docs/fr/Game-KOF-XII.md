<!-- translated from docs/Game-KOF-XII.md at 733af81 -->

# The King of Fighters XII

> **Traduction à la date du 2026-12-23.** Cette page n'est peut-être pas à jour : la [page en anglais](../Game-KOF-XII.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

![The King of Fighters XII, en fonctionnement dans typex2-recomp](../images/kof12.jpg)

| | |
|---|---|
| Carte | Type X2 (2009, SNK Playmore) |
| id `games/` | `kof12` |
| État | **Jouable** sur macOS, dans l'app Android et dans RetroArch sur Android |
| Exécutable | `game.exe` (données dans `gamediskimg.arc`, `media/`) |
| SHA-256 testé | `507e057466fd517da90dd19e0fd741d6b630656a352e62570603127f1c8ef395` (`game.exe`) ; voir [exécutables testés](Game-Status.md#tested-executables) |
| Résolutions | 1280×720 (HD) ; 640×480 (SD : l'image 16:9 entre des bandes) |

## Commandes {#controls}

Quatre boutons, A B C D. Sur la borne, ils sont sur SHOT1 (A), SHOT4 (B),
SHOT2 (C) et SHOT5 (D), et non SHOT1-4, comme le montre le test d'E/S de
KOF XII. La disposition par défaut de la manette est la disposition Neo Geo
« Modern » de FinalBurn Neo, donc les remappages FBNeo de RetroArch
fonctionnent sans changement. Voir [Commandes](Controls.md).

## Ce qu'il a fallu {#what-it-needed}

Le premier jeu du projet, donc la plus grande partie du runtime a commencé
ici :
- Win32, D3D9, DirectSound, la carte JVS sur COM2 et le moteur de rendu GL.
- La « JVS Libraly 1.06 » de ce jeu envoie `01 02` au nœud 0 au début de
  chaque interrogation et attend une réponse (`jvs.c`).
- `inflate_fast` de zlib 1.2.3 est remplacé par une routine native (vitesse
  de chargement sur Android).
- `tools/arc` décompresse `gamediskimg.arc` pour l'examiner ; le jeu lit
  l'archive lui-même.

## Problèmes connus {#known-issues}

Aucun en cours.
