<!-- translated from docs/Android-and-RetroArch.md at 94cebc6 -->

# Android et RetroArch

> **Traduction à la date du 2026-12-17.** Cette page n'est peut-être pas à jour : la [page en anglais](../Android-and-RetroArch.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

## Compilation {#building}

Le runtime a besoin du NDK ; l'app (le launcher, compilé avec Tauri) a aussi
besoin du SDK, d'un JDK et de la cible Rust `aarch64-linux-android`.

```sh
git clone -b release-3.4.20 --depth 1 https://github.com/libsdl-org/SDL.git third_party/SDL
git clone -b n7.1.1 --depth 1 https://git.ffmpeg.org/ffmpeg.git third_party/ffmpeg   # movies (optional)
tools/android/build_ffmpeg.sh third_party/ffmpeg third_party/ffmpeg-android
cmake -S . -B build-android -G Ninja -DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK/build/cmake/android.toolchain.cmake \
      -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-33
cmake --build build-android --target x2app packs typex2_libretro
# the app: its game side comes from build-android/app (X2_APP_NATIVE to use another folder)
cd launcher && ANDROID_HOME=... NDK_HOME=$ANDROID_NDK npx tauri android build --apk --target aarch64 [--debug]
```

- **Cibles.**
  - `x2app` : la partie jeu de l'app, sans jeux : `libmain.so`, `libSDL3.so`
    et l'activité Java de SDL, dans `build-android/app`.
  - `packs` : un paquet de jeu par jeu, `build-android/packs/x2-<size>-<entry>.so`.
  - `typex2_libretro` : le core. Nommez-le : la cible par défaut ne le
    recompile pas. La compilation garde aussi un
    `typex2_libretro_android.so.sym` non strippé pour le profileur.
- **Le projet Android** est `launcher/src-tauri/gen/android`. Tauri réécrit
  son `app/build.gradle.kts` à chaque compilation, donc les réglages Gradle
  propres à l'app se trouvent dans le `build.gradle.kts` racine.
- **Les versions de débogage** sont `com.typex2.recomp.dev`, installées à
  côté de l'app de release. Les versions de release sont signées quand
  `X2_KEYSTORE` et `X2_KEYSTORE_PASSWORD` sont définis (CI).

## Les jeux sur l'appareil {#games-on-the-device}

- **Dossiers.** Chaque jeu vit dans son propre dossier nommé `<Game>.x2`,
  par exemple `ROMs/arcade/The King of Fighters XIII.x2/game.exe`.
- **`x2.env`.** Un fichier dans le dossier du jeu contient des lignes
  `KEY=VALUE`. Elles définissent des options `X2_*`, comme une disposition
  de manette ou `X2_FPS=1`. L'app l'écrit à partir des réglages de chaque
  jeu.
- **Les journaux** vont dans logcat avec le tag `x2`.

## L'app {#the-app}

**Type X2** (`com.typex2.recomp`) est le launcher, compilé pour Android. Elle
ne contient aucun code de jeu : le code de chaque jeu arrive sous forme de
**paquet de jeu**, compilé sur un ordinateur.

<table>
  <tr>
    <td><img src="../images/android-library.jpg" width="400" alt="La bibliothèque de l'app Android"></td>
    <td><img src="../images/android-game.jpg" width="400" alt="La page d'un jeu dans l'app Android"></td>
  </tr>
  <tr>
    <td><img src="../images/android-settings.jpg" width="400" alt="Réglages d'affichage : compteur de FPS, échelle de rendu, manette tactile et boutons tactiles"></td>
    <td><img src="../images/android-controls.jpg" width="400" alt="Réglages des commandes : un préréglage de disposition et l'attribution de chaque bouton"></td>
  </tr>
</table>

1. **Installez l'app** depuis la page des versions (`typex2-android.apk`).
   Au premier démarrage, autorisez « Accès à tous les fichiers » : l'app lit
   le dossier ROMs et écrit le `x2.env` de chaque jeu. Si vous venez d'une
   app Type X2 antérieure à la 0.2.0, désinstallez-la d'abord : la nouvelle
   app est signée avec la clé de release, et Android refuse de l'installer
   par-dessus l'ancienne (les sauvegardes et les réglages sont dans les
   dossiers des jeux).
2. **Créez les paquets** sur un ordinateur : dans le launcher, Exporter →
   **Paquets de jeu pour l’app Android**, avec les jeux que vous possédez.
3. **Envoyez-les :** Exporter → Derniers exports → **Envoyer sur
   l'appareil**, avec l'appareil connecté (débogage USB activé). Ou copiez
   vous-même les fichiers `x2-*.so` dans `TypeX2/packs` sur le stockage
   interne de l'appareil.
4. **Ouvrez l'app.** Elle installe les paquets, trouve les jeux dans le
   dossier ROMs d'ES-DE (`ROMs/arcade`, ou le réglage de dossier des ROM
   d'ES-DE lui-même) et les liste. Les jeux qu'elle ne peut pas encore faire
   tourner sont aussi listés, comme *Pas encore pris en charge*.

- **La page d'un jeu :** Jouer, le compteur de FPS, l'échelle de rendu, la
  manette tactile à l'écran (automatique, toujours, jamais), la disposition
  de la manette et des options `X2_*` supplémentaires. Les réglages vont
  dans le `x2.env` du jeu.
- **Depuis ES-DE**, un jeu démarre directement, avec les mêmes réglages :
  ES-DE lance l'activité de jeu de l'app (`es_find_rules.xml`).
- **Comment un jeu tourne :** dans son propre processus, dans l'activité de
  SDL. `libmain` identifie le jeu à son exécutable et charge son paquet
  depuis le stockage privé de l'app, le seul endroit, en dehors de l'APK,
  d'où Android charge du code.
- **Mettre à jour un jeu** après une correction du runtime veut dire envoyer
  un nouveau paquet, pas réinstaller l'app.

## Le core RetroArch {#the-retroarch-core}

1. Copiez `typex2_libretro_android.so` dans `RetroArch/downloads/` sur le
   stockage partagé, ou laissez le launcher le faire : Exporter → Derniers
   exports → **Envoyer sur l'appareil**, avec l'appareil connecté (débogage
   USB activé).
2. Dans RetroArch : *Load Core → Install or Restore a Core*, puis choisissez
   le fichier. Android ne charge les cores que depuis le dossier de données
   de RetroArch lui-même.

Réglages et limites :
- **Les réglages** sont dans *Quick Menu → Core Options*, avec ce que l'app
  propose sur la page d'un jeu : moteur de rendu, échelle de rendu, compteur
  de FPS, disposition des boutons (celle du jeu par défaut ou le stick
  8 boutons), manette tactile à l'écran, boutons tactiles (la disposition du
  projet, Neo Geo ou personnalisée, bouton par bouton) et niveau de détail
  du journal. Chaque jeu garde les siens : le core enregistre chaque
  changement dans `<saves>/typex2/<game>.opt` et le charge au démarrage du
  jeu (les valeurs par défaut pour un jeu jamais modifié), donc inutile
  d'utiliser le « Save Game Options » de RetroArch. Le core ne lit pas les
  réglages de l'app : dans `x2.env`, seules les options de débogage
  s'appliquent encore. Le moteur de rendu, l'échelle de rendu et le niveau
  de détail du journal prennent effet au démarrage suivant ; le reste tout
  de suite. Nécessite RetroArch 1.15 ou plus récent (les versions plus
  anciennes gardent un seul réglage pour tous les jeux).
- **Manette tactile.** Le core dessine la même manette tactile que l'app,
  jusqu'aux bords de l'écran. Désactivez l'overlay de RetroArch lui-même
  (*Settings → On-Screen Display → On-Screen Overlay*) pour l'utiliser. En
  *Automatique*, elle apparaît dès qu'on touche l'écran et se cache quand un
  bouton de manette est pressé.
- **Vidéo.** Le core et l'app font leur rendu avec Vulkan 1.3 (la plupart
  des appareils à partir de 2022, avec Android 13 ou plus récent). RetroArch
  passe tout seul à son driver `vulkan` tant que « Allow driver switching »
  (Settings → Drivers) est activé, ce qui est le cas par défaut. Les
  appareils plus anciens utilisent OpenGL ES à la place : l'app bascule
  d'elle-même quand Vulkan 1.3 manque ; dans RetroArch, réglez le driver
  vidéo sur `gl` et l'option du core Renderer sur OpenGL. Les deux moteurs
  de rendu dessinent la même chose ; OpenGL ES est généralement plus lent
  sur le même GPU.
- **Horloge.** La boucle de frames de RetroArch cadence le jeu, donc la
  pause, l'avance rapide et le ralenti fonctionnent.
- **Les sauvegardes d'état** fonctionnent au sein d'une session du jeu, sur
  l'écran où elles ont été faites ([Sauvegardes d'état](Save-States.md)).
  Pas de rembobinage ni de run-ahead. Reset (Quick Menu → Restart)
  redémarre le jeu, avec Vulkan comme avec OpenGL.
- **Changer de jeu.** Fermez un jeu (Quick Menu → Close Content) et chargez
  en un autre, sans redémarrage. Un jeu fermé rend presque toute sa
  mémoire ; 1-3 MB restent jusqu'à ce que RetroArch quitte. Lancé depuis
  ES-DE, RetroArch quitte quand le jeu se ferme (comme avec Settings → User
  Interface → « Quit on Close Content »).
- **Latence.** Une frame en vol : le jeu calcule la frame N+1 pendant que
  RetroArch affiche la frame N, comme avec le pilote de la borne.
  `X2_PIPELINE=0` tourne en lockstep (une frame de latence en moins, des
  frames perdues quand le travail d'une frame dépasse 16,7 ms).
- **Remappages.** Les remappages de RetroArch fonctionnent comme avec
  FinalBurn Neo : copiez `remaps/FinalBurn Neo/FinalBurn Neo.rmp` vers
  `remaps/Type X2/Type X2.rmp` (avec `input_libretro_device_p1/p2 = "1"`)
  pour partager une disposition. Les dispositions de boutons par jeu :
  [Commandes](Controls.md).
- **Deux boutons à la fois** (Focus Attack, chopes, AB / CD de KOF).
  Android transmet à une app un événement de manette à la fois, et avec
  l'*Settings → Input → Input Block Timeout* par défaut de RetroArch à 0, un
  second bouton pressé au même instant arrive au core une ou deux frames
  plus tard : SSF4 voit alors MP et MK comme deux appuis séparés. Réglez-le
  à 2 ms (`input_block_timeout = "2"` dans `retroarch.cfg`). L'application
  autonome lit les deux ensemble sans cela.

## ES-DE {#es-de}

1. Copiez le bloc `<system>` de `tools/es-de/android/es_systems.xml` dans
   `ES-DE/custom_systems/es_systems.xml`.
2. Copiez `es_find_rules.xml` dans `ES-DE/custom_systems/`.
3. Sur chaque jeu Type X2, réglez « Alternative emulator ».

Le bloc remplace le système Arcade intégré. Il garde les commandes MAME /
FBNeo et ajoute « Type X2 recomp (Standalone) » et « Type X2 (RetroArch) ».
MAME reste le choix par défaut, c'est pourquoi l'étape 3 est nécessaire.

## Travail sur les performances des GPU à tuiles (Mali) {#performance-work-on-tile-based-gpus-mali}

Chaque changement a été mesuré sur la tablette de test, une Samsung Galaxy
Tab A11 (8 GB / 128 GB, Mali-G57 MC2 ; voir
[appareils de test](Hardware.md#test-devices)), avec `X2_AB`, qui fait
tourner les deux variantes dans la même session parce que les jeux
choisissent leurs niveaux au hasard.

| Changement | Effet |
|---|---|
| Une frame en vol (core) | Le plus gros gain : les frames en retard dans les scènes lourdes sont passées de 37-59 sur 60 à 7-9. |
| Alpha test seulement dans les variantes de shaders qui en ont besoin | Garde l'early-Z : combats de SSF4 15,0 → 11,6 ms de GPU par frame. |
| Pixel shaders en fp16 | 2,5-4 % en combat, ~10 % dans les scènes légères. |
| RGB565 pour les DXT1 opaques sans S3TC | Moitié moins de taille d'envoi et de mémoire. |
| Respecter `SetThreadPriority` | Les threads invités HIGHEST / TIME_CRITICAL tournent sur les gros cœurs. |
| Envois de textures différés au-delà d'un budget par frame | Moins de pauses de chargement. |
| BGRA8 envoyé sans échange, swizzlé à l'échantillonnage ; `UpdateTexture` depuis la source | La pire pause de BlazBlue ~430 → ~230 ms. |
| Natives pour les routines critiques (zlib, RLE de sprites, remplissages) | Chargements plus courts. |
| ThinLTO pour le code généré (`X2_GEN_LTO`, activé pour Android) | Les fonctions invitées sont intégrées (inline) d'un fichier généré à l'autre. Le thread du jeu de Climax sur les niveaux lourds : 15,3-17,5 → 10,8-13,2 ms par frame ; SSF4 environ 1,5 ms de moins. |
| Cache par site pour les appels indirects (`X2_ICALL`) ; imports distribués avant la table de code | Supprime la recherche dans la table de 27 MB des appels virtuels et d'environ un million d'appels d'imports par seconde (Climax) : `x2_lookup` 4,2 % du thread du jeu → disparu. |

### Mesurer {#measuring}

| Option | Montre |
|---|---|
| `X2_PACELOG=1` | Toutes les 2 s : intervalles de retro_run, la frame invitée la plus lente (« guest work max »), le replay le plus lent. |
| `X2_PROF=1` `X2_PROF_OUT=<file>` | Un profil par échantillonnage par seconde et par thread. Symbolisez les offsets avec le fichier `.sym`. |
| `X2_PROF_SLOW=<ms>` | Avec `X2_PROF` : ce que le thread du jeu a fait dans chaque frame plus lente que `<ms>`. |
| `X2_GPUTIME=1` / `=2` | Temps GPU par frame / par passe. |
| `X2_CSPROF=1` | Contention des verrous. |

Ne mesurez que lorsque la tablette est réveillée et déverrouillée : elle
bride ses performances quand elle est verrouillée ou en veille. Vérifiez
avec `dumpsys window | grep isKeyguardShowing`.
