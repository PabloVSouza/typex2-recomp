<!-- translated from docs/Game-BlazBlue-CS.md at 733af81 -->

# BlazBlue: Continuum Shift

> **Traduction à la date du 2026-12-23.** Cette page n'est peut-être pas à jour : la [page en anglais](../Game-BlazBlue-CS.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

![BlazBlue: Continuum Shift, en fonctionnement dans typex2-recomp](../images/bbcs.jpg)

| | |
|---|---|
| Carte | Type X2 (2009, Arc System Works) |
| id `games/` | `bbcs` |
| État | **Jouable** sur macOS et dans RetroArch sur Android : vidéo d'introduction, arcade et versus à 60 fps. L'app Android n'est pas testée. |
| Exécutable | `game.exe` (`d3dx9_31.dll`) |
| SHA-256 testé | `52f22a979460431213ba26c1fa6e59f877cb8b21a5cf466a109a2f1ac5a6c74a` (`game.exe`) ; voir [exécutables testés](Game-Status.md#tested-executables) |
| Résolutions | 1280×768 (HD) ; 640×480 (SD : l'image 5:3 entre des bandes) |

## Commandes {#controls}

Quatre boutons, A B C D, sur SHOT1-4 de la borne. L'INPUT DEVICE TEST les
appelle BUTTON 1-4.

La disposition par défaut est celle de la version PS3 (noms Xbox entre
crochets) :

| Boutons de la manette | Boutons du jeu |
|---|---|
| Square (X), Triangle (Y), Circle (B) | A B C |
| Cross (A) | D |
| R1 | B+C (chope) |
| R2 | A+B (barrier) |
| L1 | A+B+C (rapid cancel) |
| L2 | A+B+C+D |

Sur un stick 8 boutons dont les rangées sont L1 Y X R1 / L2 B A R2 :

```
X2_PAD=l1=1,west=2,north=3,r1=123,l2=4,south=23,east=12,r2=1234
```

## Ce qu'il a fallu {#what-it-needed}

- **Effets D3DX compilés.**
  - Un parseur fx_2_0 et une VM de preshaders (`gfx/fx.c`).
  - `ID3DXEffect` qui pilote le device à travers sa propre vtable
    (`hle/d3dx_effect.c`).
  - `tools/fxdump` liste chaque effet intégré à l'exécutable.
- **Shaders.** Le bytecode ps_1_x est réécrit en ps_2_0 avant la traduction,
  avec les modificateurs de décalage du résultat. Les shaders vs_1/2 déclarent
  toutes les sorties héritées, parce que les pixel shaders lisent celles qui
  ne sont pas écrites.
- **`StretchRect`** sous forme de blit GPU.
- **Vidéo d'introduction.** Le jeu la lit à travers son propre filtre de
  rendu DirectShow. Le runtime connecte sa broche de sortie RGB24 à ce
  filtre, et un thread invité pousse les images dans la broche d'entrée du
  filtre.
- **Recompilateur.** Les tables de handlers `_trandisp` de la CRT MSVC
  deviennent des points d'entrée.
- **Pauses de chargement.**
  - Un décompresseur RLE de sprites natif, reconnu à ses octets et vérifié
    identique au pixel près.
  - Les textures BGRA8 sont envoyées dans l'ordre d'octets du jeu et
    échangent leurs canaux à l'échantillonnage.
  - `UpdateTexture` envoie directement depuis la source.
  - La pire pause de transition est passée d'environ 430 ms à environ 230 ms.

## Problèmes connus {#known-issues}

- `Get*Array` des effets D3DX, les blocs de paramètres et `CloneEffect`
  manquent. Ils s'arrêtent avec une erreur nommée si un jeu les appelle ;
  BlazBlue ne le fait pas.
- Les effets ne sauvegardent ni ne restaurent l'état du device autour de
  Begin / End. Le jeu n'en dépend pas.
- Des pauses de chargement allant jusqu'à environ 230 ms restent sur la
  tablette, hors des combats.
