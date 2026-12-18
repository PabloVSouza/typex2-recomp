<!-- translated from docs/Hardware.md at 94cebc6 -->

# Matériel

> **Traduction à la date du 2026-12-17.** Cette page n'est peut-être pas à jour : la [page en anglais](../Hardware.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

## Appareils de test {#test-devices}

Tous les états et toutes les mesures de performances de cette documentation
ont été relevés sur ces deux machines :

| Appareil | Détails | Utilisé pour |
|---|---|---|
| Mac avec Apple M3 Pro | macOS, OpenGL 3.3 via la version autonome SDL3 | Développement, captures d'écran de non-régression, tests sans affichage |
| Samsung Galaxy Tab A11, 8 Go de RAM / 128 Go (SM-X130) | MediaTek Helio G99 : 2 gros cœurs + 6 petits, Mali-G57 MC2 (GLES 3.2, sans S3TC), Android 16 | Performances sur Android : RetroArch (pilote `gl`) et l'application autonome, lancés depuis ES-DE |

La tablette est un appareil milieu de gamme modeste : « 60 fps sur la
tablette » laisse donc de la marge sur la plupart des téléphones actuels. Des
GPU plus rapides devraient aussi venir à bout des stages limités par le GPU
ici, comme certains stages de SSF4 AE à 50-55 fps.

## Cartes d'origine {#original-boards}

Les caractéristiques viennent de l'article
[Taito Type X](https://en.wikipedia.org/wiki/Taito_Type_X) de Wikipédia.

### Type X / Type X+ (2004–) {#type-x--type-x-2004}

| | |
|---|---|
| OS | Windows XP Embedded |
| CPU | Intel Celeron 2,5 GHz (jusqu'à un Pentium 4 3,0 GHz) |
| Chipset | Intel 865G |
| RAM | 256 Mo DDR (jusqu'à 2 Go) |
| GPU | AGP 8x : ATI Radeon 9600 SE / 9600 XT / X700 PRO |
| Stockage | Disque dur PATA / SATA |

La Type X+ est la même carte avec une carte graphique plus puissante.

### Type X2 (2007–2015) {#type-x2-20072015}

| | |
|---|---|
| OS | Windows XP Embedded |
| CPU | LGA 775 : Celeron D 352, Pentium 4 651, Core 2 Duo E6400 |
| Chipset | Intel Q965 + ICH8 |
| RAM | DDR2 667/800, 512 Mo – 4 Go |
| GPU | PCIe x16 : Radeon X1600 Pro / X1300 LE, GeForce 7900 GS / 7600 GS / 7300 GS |
| Sortie vidéo | 640×480, 1280×720, 1920×1080 |
| E/S | 1 JVS, 4 USB 2.0, série, parallèle, PS/2, SATA |

Selon Wikipédia, les logiciels ne passent pas d'une Type X à une Type X2, à
cause de différences de pilotes de Windows XP Embedded. Cela n'a aucune
importance ici, puisque les jeux ne tournent plus sous Windows.

## Ce que le runtime émule {#what-the-runtime-emulates}

| Élément de la borne | Dans typex2-recomp |
|---|---|
| CPU x86 | Code recompilé en C ; un thread hôte par thread invité, exécutés en parallèle. Sur ARM, les écritures partagées sont ordonnées pour conserver la sémantique mémoire x86 (`X2_TSO`). |
| Windows XP | Implémentations hôtes des fonctions importées : kernel32, user32, gdi32, crypto d'advapi32, ole32, winmm, stubs Winsock (`runtime/src/hle/`). |
| GPU, Direct3D 9 | Objets D3D9 / D3DX sous forme d'objets COM hôtes. Les frames sont enregistrées sur le thread du jeu et rejouées avec OpenGL 3.3 / GLES 3.2. Les shaders sont traduits en GLSL depuis le bytecode, l'assembleur, le source HLSL ou les effets compilés ; le pipeline fixe devient des shaders générés. |
| Son | DirectSound mixé par le runtime, sorti via SDL3 ou libretro. |
| Vidéos | Graphes DirectShow décodés avec FFmpeg (WMV / WMA). |
| Carte d'E/S JVS | Émulée sur COM2 (`runtime/src/jvs.c`) : adressage, boutons, pièces, analogique, lampes. Elle répond aussi à la poignée de main avec le contrôleur que BlazBlue CT envoie avant le JVS. |
| Boutons test / service, monnayeur | Clavier, manette (Select = pièce, maintenu pour le test) ou overlay tactile. |
| Disque dur | Le dossier du jeu. Les sauvegardes vont là où le jeu les écrit (`sv/`, `Ranking/`, ...). |
