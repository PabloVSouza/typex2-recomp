<!-- translated from docs/Porting-a-Game.md at 4f5b983 -->

# Porter un jeu

> **Traduction à la date du 2026-12-18.** Cette page n'est peut-être pas à jour : la [page en anglais](../Porting-a-Game.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

Voici, étape par étape, ce qu'il a fallu pour porter les six jeux pris en
charge. Gardez en tête les [règles du projet](../../CLAUDE.md) : uniquement les langages du projet (C, Rust, TypeScript,
shell), rien de protégé par le droit d'auteur dans git, et ne jamais
écrire dans le dossier du jeu.

## 1. Recompiler {#1-recompile}

```sh
cmake --build build --target x2recomp
build/recompiler/x2recomp "<game dir>/game.exe" games/<id>/gen
```

- **Vérifiez `report.txt`.** Il liste les instructions non prises en charge.
  `outsb` / `insd` / `aas` viennent de données lues à tort comme du code et
  sont sans danger.
- **Ne redirigez pas `x2recomp` vers `head`.** SIGPIPE l'arrête à mi-chemin,
  et `funcs.h` et `table.c` ne concordent alors plus.

## 2. Compiler {#2-build}

1. Ajoutez le libellé du jeu dans la chaîne `if(game STREQUAL ...)` de
   `runtime/CMakeLists.txt`.
2. Configurez et compilez :

```sh
cmake -S . -B build && cmake --build build --target x2-<id>
```

## 3. Lancer sans affichage et compléter les imports {#3-run-headless-and-fill-in-imports}

```sh
cd "<game dir>"
SDL_AUDIO_DRIVER=dummy X2_NOPRESENT=1 X2_SHOT=300,600 X2_SHOT_PATH=$TMPDIR/s.png \
    /path/to/build/x2-<id> . -vv
```

- **Imports manquants.** `-vv` les liste (« unimplemented import DLL!Name »).
  Le premier appel à l'un d'eux arrête le jeu et nomme l'appelant.
  Implémentez-le dans la table `runtime/src/hle/*.c` correspondante.
- **Nouvelles versions de DLL.** Une nouvelle version d'une DLL
  (`d3dx9_31.dll`, ...) est un alias dans `hle_modules[]` (`loader.c`) et dans
  `fake_modules[]` (`hle/k32_misc.c`).
- **Suivez le code du jeu.** Avant de deviner un protocole, lisez ce que fait
  le jeu. Le désassemblage de `game.exe` et le C généré côte à côte répondent
  à la plupart des questions.

## 4. Entrées {#4-inputs}

- **Trouvez la disposition des boutons.** Ouvrez l'INPUT TEST du jeu dans son
  menu de test. `X2_INPUT=900:t,910:-,...` automatise le bouton de test et les
  boutons.
- **Si la carte d'E/S ne démarre jamais**, regardez comment le jeu l'ouvre.
  BlazBlue CT dialogue avec un contrôleur de carte d'E/S avant le JVS, et son
  thread d'E/S se suspend lui-même à chaque frame.
- **Ajoutez une disposition de manette par défaut** dans `padmap.c` si le
  panneau ne ressemble pas à celui de KOF. Documentez la ligne `X2_PAD` pour
  les sticks à 8 boutons.

## 5. Android {#5-android}

1. Ajoutez le jeu à `X2_GAMES` et compilez le core :
   `cmake --build build-android --target typex2_libretro`. Un simple
   `cmake --build build-android` ne recompile **pas** le core.
2. Copiez le jeu dans `ROMs/arcade/<Game>.x2/`.
3. Mesurez avec `X2_PACELOG` et `X2_PROF`. Voir
   [Android et RetroArch](Android-and-RetroArch.md).

## 6. Vérification de non-régression et documentation {#6-regression-check-and-docs}

- **Modifications du recompilateur.** Après toute modification du
  recompilateur, régénérez le `gen/` de chaque jeu.
- **Vérifiez les autres jeux.** Au moins leur mode attract. Utilisez des
  captures d'écran identiques au pixel près d'un écran déterministe (titre,
  sélection des personnages) quand une modification ne doit pas changer le
  rendu.
- **Mettez à jour la documentation :**
  - la page du jeu et l'[état des jeux](Game-Status.md) ;
  - le tableau des jeux du README, et [Débogage](Debugging.md#switches) pour les nouveaux switches ;
  - `CLAUDE.md` (tableau des jeux).
- **Commitez et poussez.**
