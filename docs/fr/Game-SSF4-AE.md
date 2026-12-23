<!-- translated from docs/Game-SSF4-AE.md at 733af81 -->

# Super Street Fighter IV Arcade Edition

> **Traduction à la date du 2026-12-23.** Cette page n'est peut-être pas à jour : la [page en anglais](../Game-SSF4-AE.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

![Super Street Fighter IV Arcade Edition, en fonctionnement dans typex2-recomp](../images/ssf4ae.jpg)

| | |
|---|---|
| Carte | Type X2 (2010, Capcom) |
| id `games/` | `ssf4ae` |
| État | **Jouable** sur macOS. **Jouable** dans RetroArch sur Android : 60 fps avec Vulkan (GPU à environ 12 ms par frame en combat sur la Galaxy Tab A11). L'app Android n'est pas testée. |
| Exécutable | `game.exe` |
| SHA-256 testé | `23b91933652b62d35ce86c268bea4d57f7497d786dd267e266416d8df4203f3e` (`game.exe`) ; voir [exécutables testés](Game-Status.md#tested-executables) |
| Résolutions | 1280×720 (HD) ; 640×480 (SD, une image 4:3) |

## Commandes {#controls}

Six boutons :

| Bouton de la borne | Coup |
|---|---|
| SHOT1 | LP |
| SHOT2 | MP |
| SHOT3 | HP |
| SHOT4 | LK |
| SHOT5 | MK |
| SHOT6 | HK |

Disposition par défaut de la manette :

| Boutons de la manette | Coups |
|---|---|
| Y X R1 | LP MP HP |
| B A R2 | LK MK HK |
| L1 | les trois poings |
| L2 | les trois pieds |

Sur un stick 8 boutons dont les rangées sont L1 Y X R1 / L2 B A R2, la
disposition par défaut convient déjà (L1 / L2 tous les poings / pieds),
comme dans RetroArch :

```
X2_PAD=l1=123,west=1,north=2,r1=3,l2=456,south=4,east=5,r2=6
```

## Ce qu'il a fallu {#what-it-needed}

- **Shaders.** L'assembleur de shaders D3D9 (`gfx/d3dasm.c`), traduit comme
  le bytecode.
- **Plusieurs render targets.** Sans eux, le bloom manquait.
- **Réseau.** Des stubs Winsock indiquent que le réseau est coupé. Cette
  version est la version « stand-alone », donc le jeu en réseau (link) est
  désactivé.
- **Limiteur de frames.** Le jeu boucle sur `QueryPerformanceCounter` jusqu'à
  ce que 1/60 s soit passé. Face à l'horloge de RetroArch, cela faisait
  perdre des frames, donc un patch d'octets dans `lift.rs` saute cette
  boucle.
- **Thread audio.** Le mixeur audio tourne en priorité TIME_CRITICAL.
  Respecter `SetThreadPriority` le place sur les gros cœurs, donc le thread
  principal attend moins sur ses verrous.
- **Travail GPU sur Android.**
  - L'alpha test n'est compilé que dans les variantes de shaders qui en ont
    besoin, ce qui garde l'early-Z actif : les combats sont passés de 15,0 à
    11,6 ms de temps GPU par frame.
  - Pixel shaders en fp16.
  - RGB565 pour les textures DXT1 opaques.

## Problèmes connus {#known-issues}

- Avec OpenGL (`X2_RENDERER=gl`), quelques niveaux sont limités par le GPU à 50-55 fps sur la Galaxy Tab A11 (Mali-G57 MC2).
- Seule la version finale (2012, 1.1) est prise en charge. Les premières versions comme la v1.0 Export chiffrent
  leurs fichiers de données (TXAC) avec une clé que le launcher ne récupère pas, et s'arrêtent sur
  « Initializing... » ([#11](https://github.com/PabloVSouza/typex2-recomp/issues/11)).
- Le jeu en réseau (link) est désactivé : c'est la version stand-alone.
- La piste audio anglaise séparée de la vidéo d'introduction n'est pas dans les fichiers de cette version.
- RetroArch sur Android : MP+MK (Focus Attack) et les chopes demandent l'*Input Block Timeout* de RetroArch
  à 2 ms. À sa valeur par défaut de 0, un stick qui signale les deux boutons au même instant les fait arriver au
  core à 16-31 ms d'écart (`X2_PADLOG=1` comparé à `getevent`), ce que le jeu prend pour deux
  appuis ([détails](Android-and-RetroArch.md#the-retroarch-core)).
