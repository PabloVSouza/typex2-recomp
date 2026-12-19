<!-- translated from docs/Building.md at 4f5b983 -->

# Compiler depuis les sources

> **Traduction à la date du 2026-12-18.** Cette page n'est peut-être pas à jour : la [page en anglais](../Building.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

La plupart des joueurs n'en ont pas besoin : le [launcher](Launcher.md) compile
tout à partir d'une release. Cette page concerne le développement : le
recompilateur, le runtime et les jeux compilés depuis un checkout.

## Ordinateur (macOS, Linux, Windows) {#desktop-macos-linux-windows}

Le recompilateur et ses outils sont en Rust : installez-le d'abord avec [rustup](https://rustup.rs)
(stable), sur tous les systèmes. CMake lance cargo pour eux, donc `cmake --build`
compile tout comme avant ; `cargo build --release` à la racine du checkout ne
compile que les programmes Rust (dans `target/`).

macOS :

```sh
brew install sdl3 ffmpeg ninja pkg-config     # unicorn too, for tools/lifttest
cmake -S . -B build -G Ninja
cmake --build build --target x2recomp
build/recompiler/x2recomp "<game dir>/game.exe" games/kof12/gen
cmake -S . -B build && cmake --build build
```

Linux (Ubuntu 24.04 ; les autres distributions ont besoin des mêmes paquets) :
voir le job `linux` dans [`.github/workflows/ci.yml`](../../.github/workflows/ci.yml)
pour la liste des paquets. SDL3 est compilé depuis la release épinglée quand le
système n'en a pas.

Windows : l'environnement CLANG64 de MSYS2 avec les paquets listés dans le job
`windows` du même fichier, et la toolchain MSVC de rustup (CMake trouve `cargo`
dans `%USERPROFILE%\.cargo\bin`). Le portage Windows se compile en CI mais n'a encore
lancé aucun jeu.

Les jeux sont recompilés dans `games/<id>/gen` : `kof12`, `kof13`, `kof13cl`
(XIII Climax), `kof98um`, `kofmira`, `ssf4ae`, `bbcs`, `bbct` (BlazBlue
Continuum Shift / Calamity Trigger). KOF '98 UM démarre depuis `launcher.exe` :
donnez ce fichier à x2recomp ; le runtime trouve l'un ou l'autre nom. Le code
généré n'est jamais commité (c'est le code du jeu).

La compilation produit `build/x2-<game>` pour chaque `games/<game>/gen`, le
core RetroArch `build/typex2_libretro.dylib` / `.so` (`-DX2_LIBRETRO=OFF` /
`-DX2_STANDALONE=OFF` pour sauter l'un ou l'autre), et `build/x2-player`,
l'hôte du launcher (`x2-player <game dir> --game-lib <library>`).
`-DX2_GAMES_DIR=<folder>` prend le code généré dans un autre dossier que
`games/`. `-DX2_GEN_LTO=ON` compile le code généré avec ThinLTO (par défaut sur
Android, où cela fait gagner 10-30 % du temps du thread du jeu). L'édition des
liens LTO de chaque jeu prend tous les cœurs et plusieurs Go : les éditions de
liens s'exécutent donc une par une.

La musique de Chaos Breaker est en MIDI : sa compilation embarque une
SoundFont General MIDI (GeneralUser GS, 32 Mo), que CMake télécharge une fois
dans `build/soundfont` et vérifie avec son SHA-256.
`-DX2_SOUNDFONT_FILE=<GeneralUser-GS.sf2>` utilise une copie locale à la place
(compilations hors ligne).

Moteurs de rendu : Metal sur macOS, Vulkan sur Linux et Windows (avec OpenGL
en solution de repli) ; `X2_RENDERER=gl` choisit OpenGL partout. Le core
RetroArch dessine avec Vulkan quand le pilote vidéo de RetroArch est `vulkan`
(Android, Linux, Windows ; il prend les fonctions Vulkan de RetroArch et ne lie
aucune bibliothèque Vulkan, `-DX2_CORE_VULKAN=OFF` le retire), sinon avec
OpenGL ; sur macOS, avec OpenGL uniquement.

## Lancement {#running}

```sh
build/x2-kof12 "<KOF XII folder>"     # -f fullscreen, -v / -vv / -vvv logs
build/tools/retro_host build/typex2_libretro.dylib "<game folder>"   # the core, without RetroArch
```

Touches, manettes et dispositions des boutons : [Contrôles](Controls.md). Les
switches d'environnement pour les journaux, les captures et les expériences :
[Débogage](Debugging.md#switches).

Le core RetroArch pour ordinateur : copiez-le avec
[`tools/libretro/typex2_libretro.info`](../../tools/libretro/typex2_libretro.info)
dans le dossier des cores de RetroArch.

## Android {#android}

[Android et RetroArch](Android-and-RetroArch.md#building) : le NDK et les
build-tools du SDK, sans Gradle ; un APK pour tous les jeux, plus le core
RetroArch.

## Outils (`tools/`) {#tools-tools}

- `arc` : décompresse `gamediskimg.arc`.
- `kofarc` : liste et extrait le `media.kof` de KOF XIII, en déchiffrant les
  entrées TXAC avec la clé `TypeXmulti/txac` du jeu.
- `lifttest` : test différentiel du lifter contre Unicorn (installé avec
  pkg-config). Générez ses tests à partir d'un jeu, puis compilez-le et lancez-le :
  `build/recompiler/x2recomp <game.exe> build/lifttest/tests.c`,
  `cmake -S . -B build && cmake --build build --target lifttest`,
  `build/tools/lifttest <game.exe> [trials] [filter]`.
- `fxdump` : liste les effets D3DX compilés d'un fichier (par exemple un
  `game.exe`).
- `shadertest` : traduit hors ligne un dossier de shaders extraits
  ([Débogage](Debugging.md#switches), `X2_SHADER_DUMP`).
- `retro_host` : un frontend libretro minimal pour tester le core ;
  `--next <game folder>` (répétable) ferme et rouvre le core entre les jeux
  comme le fait RetroArch, pour tester le changement de jeu ; `--reset N,M`
  appelle Restart à ces frames ; `--state s600,l900` sauvegarde et charge un
  état ; `--option K=V` / `--option-at N:K=V` changent une option du core
  comme le fait le menu ; `--touch F1-F2:x,y` maintient un toucher (en
  fractions de l'image) entre ces frames.
- `android/` (empaquetage de l'APK, compilation croisée de FFmpeg), `es-de/`
  (fichiers système d'ES-DE), `libretro/` (le fichier info du core),
  `version.sh`, `lint.sh`.

Le launcher : [Launcher → Développement](Launcher.md#developing). Une
application de type release avec son kit : `launcher/scripts/stage-kit.sh && cd launcher && npx tauri build --config src-tauri/tauri.release.conf.json`.

## Contribuer {#contributing}

Les contributions sont les bienvenues : [Contribuer](Contributing.md) explique comment en proposer une, ce qu'une pull request doit remplir avant d'être ouverte et pourquoi c'est mieux que de garder un fork.

Agents et humains : lisez [`CLAUDE.md`](../../CLAUDE.md) (aussi `AGENTS.md`)
pour les règles du projet. Le style est `.clang-format`, sur les lignes
nouvelles et modifiées uniquement (`tools/lint.sh format`, `tools/lint.sh fix`) ;
les vérifications de recherche de bugs sont `.clang-tidy` (`tools/lint.sh tidy`
après avoir configuré `build/`) ; les éditeurs suivent `.editorconfig`. La CI
compile Linux, macOS et Windows pour chaque tag de release (ou à la main :
Actions → CI → Run workflow).

## Versions et releases {#versions-and-releases}

`tools/version.sh` garde une seule version dans chaque fichier qui en contient
une (la CI vérifie qu'ils concordent). Une release : `tools/version.sh set X.Y.Z`,
une section datée dans [`CHANGELOG.md`](../../CHANGELOG.md), un commit, puis
`git tag vX.Y.Z` et le push du tag.
[`.github/workflows/release.yml`](../../.github/workflows/release.yml) compare
le tag à la version, compile le launcher pour macOS, Linux et Windows et publie
la release avec la section du changelog comme notes. Les tags `vX.Y.Z-rc.N`
créent des pré-releases. Ensuite `tools/discord_release.sh` la publie dans le
salon #releases du serveur Discord (le secret `DISCORD_RELEASES_WEBHOOK`) : le
résumé, What's new (une puce par paragraphe ou liste `**Label:**`) et Known
issues de la même section. `DRY_RUN=1 tools/discord_release.sh vX.Y.Z` montre
le message ; `gh workflow run discord-release.yml -f tag=vX.Y.Z` le publie à
nouveau.
