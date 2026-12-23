<!-- translated from docs/Game-Chaos-Breaker.md at 733af81 -->

# Chaos Breaker

> **Traduction à la date du 2026-12-23.** Cette page n'est peut-être pas à jour : la [page en anglais](../Game-Chaos-Breaker.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

![Chaos Breaker, en fonctionnement dans typex2-recomp](../images/chaosbreaker.jpg)

| | |
|---|---|
| Carte | Type X (Taito, 2004 ; cette version : 2.02A, 2004/12/07) |
| id `games/` | `chaosbreaker` |
| État | **Jouable** sur macOS et dans l'app Android : mode attract, pièce / start, How to Play, sélection des personnages et de l'ordre, combats, menu de test. Les combats tournent à 60 fps sur la tablette de test (environ 2,5 ms de travail du jeu par frame) ; RetroArch pas encore testé. |
| Exécutable | `game.exe` (les `dinput8.dll` et `Detoured.dll` que portent certains dumps sont ignorés) |
| SHA-256 testé | `2bd0d01ebb77d3145e42df401dc10952ac5ffc389f9a97574d3a7301471f3b8f` (`game.exe`) ; voir [exécutables testés](Game-Status.md#tested-executables) |
| Résolutions | 640×480 |

## Commandes {#controls}

Quatre boutons, A B C D (attaque faible, moyenne et forte, blow), sur
SHOT1-4 de la borne, en ligne : le même panneau que BlazBlue, donc les
manettes reçoivent la disposition de BlazBlue et `X2_PAD` utilise les
numéros de boutons 1-4. Les attaques d'assistant sont A+B et B+C, les objets
C+D. Le menu de test s'ouvre avec le switch test (F2, ou maintenir Select).
[Commandes](Controls.md).

## Ce qu'il a fallu {#what-it-needed}

Très peu : le premier jeu du moteur propre à Taito, et le plus ancien ici.

- **Direct3D 8**, comme KOF Maximum Impact Regulation A : les interfaces
  D3D8 tournent par-dessus celles de D3D9.
- **JVS sur COM2** : une carte d'E/S de type SEGA, comme les autres jeux
  Type X.
- **Deux appels Win32 :** `SystemParametersInfoA` (la zone de travail du
  bureau) et `SearchPathA` (pour trouver ses propres fichiers).
- **DirectMusic pour la musique.** La musique de fond est faite de 38
  fichiers MIDI (`sound/midi`), joués via la performance, le loader et les
  segments de DirectMusic ; Windows les synthétise avec son jeu de sons GS
  (`gm.dls`), qui ne peut pas être redistribué. `hle/dmusic.c` les joue avec
  TinySoundFont et GeneralUser GS, une SoundFont General MIDI libre intégrée
  à la compilation du jeu (32 MB), donc les instruments sonnent proches de
  ceux de la borne mais pas identiques. Le jeu reconstruit DirectMusic à
  chaque changement de morceau, définit un volume général et le fait varier
  en fondu. Avant cet ajout, le jeu n'avait aucune musique.
