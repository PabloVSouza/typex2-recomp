<!-- translated from docs/Launcher.md at 79c41eb -->

# Launcher

> **Traduction à la date du 2026-12-21.** Cette page n'est peut-être pas à jour : la [page en anglais](../Launcher.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

![La bibliothèque du launcher sur un Mac](../images/launcher-library.jpg)

Le launcher est une application de bureau pour macOS, Linux et Windows, et
l'app Type X2 sur Android. Sur un ordinateur, il transforme les jeux que
vous possédez en versions natives, sans terminal :

- **pour cet ordinateur**, pour y jouer depuis le launcher ;
- **pour d'autres plateformes** : le core RetroArch pour Android, les
  paquets de jeu pour l'app Android, ou le core RetroArch pour cet
  ordinateur.

Sur Android, il les fait tourner : la bibliothèque vient du dossier ROMs
d'ES-DE et le code de chaque jeu de son paquet
([Android et RetroArch](Android-and-RetroArch.md#the-app)).

C'est une app Tauri (back end en Rust, front end en React) dans
`launcher/`.

## Ce qu'il fait {#what-it-does}

| Page | |
|---|---|
| Bibliothèque | Ajoutez des dossiers de jeux, ou analysez un dossier qui en contient plusieurs (recherche sur 4 niveaux de profondeur ; dossiers cachés ignorés ; la première copie de chaque jeu compte). Un jeu est reconnu à son `game.exe` / `launcher.exe` (taille de l'image PE et point d'entrée), donc le nom du dossier n'a pas d'importance. Les jeux pas encore pris en charge sont aussi listés, sous le nom de leur dossier, comme *Pas encore pris en charge*. |
| Réglages | Des onglets. **Général :** la langue, les mises à jour (ci-dessous), le dossier des données avec **Changer…** ([Le dossier des données](#the-data-folder)) et **Ajouter au PATH**, qui met `x2-player` dans le PATH de l'utilisateur ([Jouer sans le launcher](#playing-without-the-launcher)). **Compilation** (bureau) : les tâches de compilation et l'Android NDK. **Manettes :** les commandes pour tous les jeux (`pages/settings/ControlsSettings.tsx`, enregistrées sous `Controls` dans `config.json`) : la manette de chaque joueur (`device`, `device2` : une manette par son nom tel que le donne `x2-player --list-pads`, ou le clavier ; écrite en `X2_PLAYER1` / `X2_PLAYER2` pour chaque jeu), les noms des boutons, la disposition (une manette avec le réglage par défaut du jeu, ou un stick arcade : 4 en ligne, 3 + 3, 4 + 4, 4 + 4 avec L1 / L2 en tête, `STICK_PRESETS` ; réglée pour tous les types de jeux à la fois, le dessin la suit : `art`, `art2`), une disposition par type de jeu (`games::family` : kof, sf4, bb ; `pads`, et `pads2` quand le joueur 2 a la sienne, `own2`) et le clavier (`keys`, dessiné sur un clavier par joueur, `KeyboardMap`). Un jeu suit ces réglages sauf s'il a ses propres commandes (`GameSettings::own_controls` ; absent dans les anciens réglages : propres si une disposition ou des touches avaient été définies) ; `GameSettings::resolved` donne ce avec quoi il tourne, écrit dans son `x2.env` avec une première ligne (`FROM_CONTROLS`) qui garde le jeu en mode suivi quand Android relit le fichier. Enregistrer la page réécrit chaque jeu qui la suit. Les jeux personnalisés sont listés, chacun peut à nouveau suivre les réglages. |
| Jeu | Compiler ou recompiler pour cet ordinateur, Jouer / Arrêter, les options d'affichage (plein écran, vsync, compteur de FPS, échelle de rendu, la résolution pour les jeux qui ont un mode SD, le format d'image, le mode d'affichage plein écran pour un écran CRT ; sur Android la manette tactile et ses boutons : la disposition du projet, Neo Geo ou personnalisée, deux rangées de quatre, enregistrée en `X2_TOUCH_BUTTONS`), la disposition de la manette (des préréglages par jeu ; un dessin de la manette ou du stick arcade du joueur (4 en ligne, 3 + 3, 4 + 4, 4 + 4 avec L1 / L2 en tête : `STICK_ROWS` dans `padArt.ts`, qui contient aussi la disposition de chaque famille de jeux par stick, appliquée par *Utiliser la disposition de ce jeu*), une manette dessinée avec ce que fait chaque bouton dans le jeu, les boutons maintenus allumés, où cliquer sur un bouton choisit son action ; dans une page étroite, téléphones et tablettes à la verticale, la manette seule avec la liste de ses boutons en dessous ; ou action par action : Attribuer, puis appuyer sur le bouton de la manette ; enregistrée sur une ligne `X2_PAD`. Les noms des boutons suivent la manette branchée : Xbox ou PlayStation, distinguées par le nom que donne la Gamepad API (`padKind` dans `gamepad.ts`), ou choisis à la main et mémorisés ; sans manette détectée, les deux sont affichés. Sur Android, l'app transmet chaque bouton et gâchette de manette à la page elle-même, donc les sticks qu'Android ne connaît pas, dont L2 / R2 sont des gâchettes, peuvent aussi être attribués), sur le bureau, dans un onglet Clavier à côté de la manette, les touches des deux joueurs (cliquez sur une touche, appuyez sur la nouvelle ; enregistrées en `X2_KEYS` avec les entrées qui diffèrent des valeurs par défaut ; les flèches vont à la capture, pas à la navigation de la page), le niveau de détail du journal et des options `X2_*` supplémentaires. |
| Exporter | Choisissez une cible et des jeux ; le résultat arrive dans le dossier `exports/<target>/` du launcher. Un export Android peut aller directement sur un appareil connecté (débogage USB, ou débogage sans fil appairé avec `adb`) : **Envoyer sur l'appareil** met les paquets de jeu dans le dossier de l'app Type X2 (elle les installe à son ouverture), ou copie le core dans `RetroArch/downloads/` pour l'*Install or Restore a Core* de RetroArch. |
| Outils | Ce qu'il faut pour compiler, d'où vient chaque outil, les téléchargements et leur suppression. Les outils de plateforme d'Android (`adb`, pour Envoyer sur l'appareil) se téléchargent ici aussi, ou viennent de l'Android SDK. |
| Journal | La sortie du jeu et celle des outils de compilation. **Signaler un problème** copie un rapport (version du launcher, système, état de compilation de chaque jeu, les 200 dernières lignes des deux journaux ; dossiers personnels affichés en `~`) et ouvre une nouvelle issue GitHub où le coller. |
| À propos | Ce qu'est le launcher : la politique contre le piratage ([Politique](Policy.md)), des liens facultatifs pour soutenir le projet (les mêmes que `.github/FUNDING.yml`), et l'installation (version, kit). Ses réglages sont sur la page Réglages. |

**Illustrations des jeux.** Les cartes de la bibliothèque et la page du jeu
montrent une illustration pour chaque jeu : d'abord les médias ES-DE
récupérés par l'utilisateur lui-même (fanart, captures d'écran, écrans
titres, miximages, puis jaquettes, nommés d'après le dossier du jeu, dans le
dossier des médias d'ES-DE : `~/ES-DE/downloaded_media`,
`/storage/emulated/0/ES-DE/downloaded_media` sur Android, ou le
MediaDirectory défini dans ES-DE), sinon l'image du portage console du jeu
sur le serveur de vignettes de libretro (`thumbnails.libretro.com`, celui de
RetroArch ; la requête ne nomme que le jeu), récupérée une fois dans le
dossier `art/` du dossier des données. Sans l'un ni l'autre, la carte
affiche un fond uni ; Actualiser recharge les illustrations. Les fenêtres
étroites (une tablette tenue à la verticale) affichent la barre latérale
sous forme de rail d'icônes ; le bouton près du logo la fait glisser hors
de vue (mode plein écran, mémorisé), en laissant le logo et ce bouton, qui
la fait revenir, et la bibliothèque prend toute la largeur. `art.rs`.

**Manettes.** Le launcher peut s'utiliser avec une manette (ou les
flèches) : la croix ou le stick gauche va vers le contrôle le plus proche
dans cette direction, A l'active, B ferme un menu ou revient à la
bibliothèque (le Retour d'Android fait de même, et ne quitte l'app que
depuis la bibliothèque). Une carte de jeu est un seul arrêt : A lance le jeu
(sa page quand il ne peut pas démarrer ici), X ouvre sa page. Dès qu'un
bouton de manette (ou une flèche) est pressé, chaque contrôle est mis en
évidence de la même façon, sans contour de focus : celui qui a le focus
reste à pleine intensité et grossit légèrement, les autres de la page ou de
la barre latérale s'estompent, jusqu'au prochain toucher ou clic. Le
contrôle qui a le focus est gardé au milieu de la page pendant le
défilement ; haut ou bas sans autre contrôle dans cette direction fait
défiler la page ; une manette passe le launcher en plein écran (une fois
par session) ; le menu s'affiche alors un instant par-dessus la page :
gauche depuis le contrôle le plus à gauche de la page ou Y l'ouvre et y
entre, et revenir à la page (droite, B, Y ou choisir une page) le cache à
nouveau. Le bouton de menu près du logo, accessible avec la croix, le garde
ouvert. Pendant qu'un jeu tourne, ou quand le launcher n'est pas la fenêtre
active, il ignore les manettes : la Gamepad API signale aussi les appuis à
une fenêtre en arrière-plan
([#18](https://github.com/PabloVSouza/typex2-recomp/issues/18)).
`useControllerNav.ts`, `spatialNav.ts`. Sur Android, le launcher demande la
fréquence de rafraîchissement la plus élevée de l'écran (90 Hz sur la
tablette de test), les jeux gardent 60.

**Mises à jour.** Le launcher demande à GitHub la dernière version au
démarrage et toutes les six heures (Réglages → Général → Mises à jour
désactive cela ; Vérifier maintenant fonctionne dans les deux cas). Une
version plus récente affiche une bannière avec ses notes (Markdown sans HTML
ni images) et un bouton vers sa page de version ; le launcher ne télécharge
ni n'installe rien. Une version release candidate (son tag intégré en
`X2_RELEASE_TAG` par `release.yml`) est aussi informée des candidates plus
récentes. `updates.rs`.

**Discord.** Pendant qu'un jeu tourne sur le bureau, le profil Discord du joueur affiche « Joue à Type X2 Recomp » avec le titre du jeu et le temps de jeu, si l'app Discord de bureau est ouverte (Rich Presence par son IPC local, `runtime/src/discord.c` ; rien ne part ailleurs). Réglages → Général → Afficher le jeu sur Discord le désactive (`X2_DISCORD=0` dans les réglages de chaque jeu).

## Comment un jeu est compilé {#how-a-game-is-built}

1. **Génération :** `x2recomp` transforme l'exécutable en C dans le dossier
   des données du launcher (`work/games/<id>/gen`). Cette étape n'est refaite
   que lorsque l'exécutable ou le kit change. L'identité du kit est le
   binaire du recompilateur plus `recomp.h`.
2. **Pour cet ordinateur :** le C généré est compilé avec les options que
   CMake utilise pour le code généré, puis lié en une seule bibliothèque
   (`game.dylib` / `.so`). `x2-player`, le runtime compilé en exécutable, la
   charge avec `--game-lib` :
   - La bibliothèque exporte un seul symbole, `x2_game_tables` : les tables
     générées sous de nouveaux noms, comme le font les versions multi-jeux.
   - Sur macOS, elle est liée en bundle contre `x2-player`, donc les
     symboles du runtime (thread-locals compris) se lient au player à
     l'édition des liens.
   - KOF '98 UM met environ 7 secondes à compiler sur une M3 Pro, et ses
     frames sont identiques au pixel près à celles de l'exécutable CMake.
3. **Exports :** la compilation CMake du projet lui-même sur le code généré
   (`-DX2_GAMES_DIR`, `-DX2_GAMES`). Pour Android, elle utilise la chaîne
   d'outils du NDK.

### Jouer sans le launcher {#playing-without-the-launcher}

Une fois un jeu compilé, un front end ou une borne peut le lancer sans la
fenêtre du launcher :

```
x2-player "<game folder>"
```

**Réglages → Général → Ajouter au PATH** fait de `x2-player` une commande
dans tout nouveau terminal (`player_path.rs`) ; le même bouton la retire :

- **macOS et Linux :** un script `~/.local/bin/x2-player` lance le player de l'app. Sur macOS, où ce dossier n'est pas dans le PATH par défaut, une ligne marquée dans `~/.zprofile` l'y ajoute.
- **AppImage :** le script lance le fichier AppImage avec `--x2-player`. L'AppImage se monte sur un nouveau chemin à chaque démarrage, donc le launcher passe la main à son propre player depuis là.
- **Windows :** le dossier `bin` du kit va dans le Path de l'utilisateur.

Le retrait n'enlève que ce qui porte la marque du launcher. À chaque
démarrage, le script est de nouveau pointé vers l'app, au cas où elle aurait
été déplacée. Sans le bouton, le player se trouve dans le dossier `kit/bin`
de l'app (macOS : `/Applications/Type X Recomp.app/Contents/Resources/kit/bin/x2-player`).

Lancé avec seulement le dossier, le player regarde dans le dossier des
données du launcher :

- **Bibliothèque :** il identifie le jeu au `game.exe` du dossier, comme le fait le launcher, et charge la bibliothèque compilée pour lui (`work/games/<id>/lib/`).
- **Réglages :** il applique les réglages du jeu depuis `work/games/<id>/x2.env`. Le launcher écrit ce fichier chaque fois que les réglages changent (`recomp::write_player_env`), et au démarrage pour les réglages enregistrés avant la 0.9.1.
- **Ordre :** les variables déjà définies dans l'environnement l'emportent sur ce fichier. Le `x2.env` du dossier du jeu lui-même est appliqué après lui.

Le player trouve le dossier des données de la même façon que le launcher
(ci-dessous) ; `--data <folder>` en désigne un autre. Le launcher lui-même
lance toujours le player avec `--game-lib` et lui passe directement les
réglages.

### Le dossier des données {#the-data-folder}

Le launcher garde ses réglages (`config.json`), les compilations des jeux
(`work/`), les exports, les outils téléchargés et les illustrations dans un
seul dossier. Le launcher et `x2-player` le cherchent dans cet ordre
(`datadir.rs`, `data_dir()` dans `runtime/src/main.c`) :

1. **`X2_DATA`**, s'il est défini.
2. **Portable :** un fichier `portable.txt` à côté de l'app garde tout dans `data/` à côté d'elle. Sous Windows, c'est le dossier du launcher (à côté de `Type X Recomp.exe`, installé dans un endroit accessible en écriture ; le `x64-portable.zip` de chaque version est livré ainsi, sans installateur et sans rien dans le registre ni dans Ajout/suppression de programmes) ; sous Linux, le dossier du fichier AppImage. Le player, dans le `kit\bin` de l'app, regarde deux dossiers plus haut.
3. **Un dossier choisi dans le launcher :** Réglages → Général → Dossier des données → **Changer…** y déplace les éléments propres au launcher (sur un autre disque : copiés, puis supprimés), supprime `work/build` (les dossiers de compilation CMake enregistrent leur chemin ; les exports le recompilent), écrit le chemin du dossier dans `data-folder.txt` dans le dossier par défaut et redémarre le launcher. La cible doit être vide, ou contenir déjà les données d'un launcher (`config.json`) : alors rien n'est déplacé et le launcher bascule dessus, ce qui permet de tout récupérer après une réinstallation du système. **Par défaut** ramène tout. Si le dossier choisi manque (un disque non branché), le dossier par défaut est utilisé jusqu'à son retour.
4. **Par défaut :** `~/Library/Application Support/io.github.typex2-recomp.launcher` sur macOS, `%APPDATA%\io.github.typex2-recomp.launcher` sous Windows et `~/.local/share/io.github.typex2-recomp.launcher` sous Linux (`$XDG_DATA_HOME` s'il est défini).

En mode portable ou avec `X2_DATA`, À propos indique ce qui a défini le
dossier et ne propose pas de bouton Changer. Android garde ses données dans
l'app.

### Clés de déchiffrement {#decryption-keys}

Certains jeux NESiCAxLive chiffrent des fichiers de données (TXAC). Sur une
borne, le service de chiffrement de Taito les déchiffre avec une clé RSA que
détient la borne, donc les dumps du dossier du jeu ne l'ont généralement
pas ; le runtime fait le travail du service avec la clé de
`<game>/TypeXmulti/txac/*.key`. Quand un jeu qui en a besoin (Persona 4
Arena) est compilé ou exporté et que son dossier n'a pas de clé, le launcher
télécharge la source publique d'OpenParrot à un commit fixé, en extrait la
clé du jeu, la vérifie avec le SHA-256 stocké dans `keys.rs`, et l'écrit
dans ce dossier. Le projet lui-même ne contient aucune clé. Copiez tout le
dossier du jeu, `TypeXmulti` compris, sur un appareil Android.

## RetroArch sur un ordinateur {#retroarch-on-a-computer}

Le core ne contient aucun jeu tant que vous ne l'avez pas compilé : ce
n'est pas un émulateur qui lit n'importe quel `game.exe`, mais le code
recompilé des jeux choisis à l'export.

1. Dans le launcher, ajoutez vos dossiers de jeux (seuls les jeux pris en
   charge peuvent être choisis ; les autres sont listés comme *Pas encore
   pris en charge*).
2. Exporter → **Core RetroArch pour cet ordinateur**, choisissez les jeux.
3. Copiez `typex2_libretro.dll` (Windows), `.so` (Linux) ou `.dylib`
   (macOS) dans le dossier `cores` de RetroArch, et `typex2_libretro.info`
   dans son dossier `info`.
4. Dans RetroArch, Load Core → *Taito - Type X2 (Type X2 recomp)*, puis
   Load Content → le `game.exe` du jeu (`launcher.exe` pour KOF '98 UM). Le
   core y reconnaît le jeu et exécute le code de ce jeu.

Sous Linux et Windows, le core dessine avec Vulkan quand le driver vidéo de
RetroArch est `vulkan` (RetroArch y passe tout seul quand le changement de
driver est activé) et avec OpenGL sinon ; l'option du core Renderer choisit
OpenGL. Sur macOS, il utilise OpenGL (`glcore`).

Pour ajouter un jeu plus tard, exportez de nouveau le core avec lui. Sur
ordinateur, le core n'est pas encore testé (le développement et les tests se
font avec le core Android).

## Les outils de compilation, gardés dans le launcher {#build-tools-kept-inside-the-launcher}

Le launcher télécharge des versions fixées dans son propre dossier
`tools/`, les vérifie avec leurs sommes de contrôle publiées, et les
supprime en un clic. Les compilations tournent ensuite avec seulement ces
outils et les dossiers de base du système dans le `PATH`.

| Outil | Version | Pour | Source de la somme de contrôle |
|---|---|---|---|
| LLVM clang + ld64.lld (macOS arm64) | 23.1.4, allégé | Jouer sur cet ordinateur | SHA-256, fixé |
| CMake | 4.5.0 | Exports | SHA-256 de la release GitHub |
| Ninja | 1.13.2 | Exports | SHA-256 de la release GitHub |
| Android NDK | r30 | Exports Android | SHA-1 du manifeste du dépôt SDK de Google |
| Android platform tools (adb) | 37.0.3 | Envoyer des exports sur un appareil | SHA-1 du manifeste du dépôt SDK de Google |

Google recompile parfois un fichier sous le même nom (platform-tools 37.0.3
le 2026-11-16). Quand un téléchargement Google ne correspond pas à sa
valeur fixée, le launcher lit le manifeste (`repository2-3.xml` sur
dl.google.com) et accepte le fichier s'il correspond au SHA-1 qui y est
listé. `cargo test -- --ignored` dans `launcher/src-tauri` vérifie les
valeurs fixées avec le manifeste en ligne.

Le clang téléchargé n'a pas de SDK système :
- Le code généré se compile avec les en-têtes propres à clang plus de
  petits substituts de `math.h` et `string.h` (`runtime/include/sdkless/`).
- Les fonctions de la bibliothèque C sont résolues quand le player charge le
  jeu.

Sans téléchargements, les outils déjà installés sont utilisés à la place
(Xcode Command Line Tools, CMake, Ninja, un NDK trouvé dans l'Android SDK).
Sous Windows, un clang dans le `PATH` n'est utilisé que s'il compile pour
MinGW, comme l'est `x2-player` ; le clang Windows de LLVM lui-même compile
pour MSVC, donc le launcher demande plutôt le téléchargement.

## Ce que contient une release {#what-a-release-contains}

L'app, `x2recomp`, `x2-player`, les bibliothèques auxquelles ces deux-là
sont liés, et les sources du runtime à partir desquelles les exports sont
compilés. `launcher/scripts/stage-kit.sh` les rassemble dans
`src-tauri/kit`.

Une release ne contient aucun code ni aucune donnée de jeu. Tout ce qui est
généré à partir d'un jeu reste dans le dossier des données du launcher, à
part les exports que l'utilisateur fait.

## État {#status}

- **macOS (Apple Silicon) :** vérifié.
  - Compilation avec le clang téléchargé : KOF '98 UM.
  - Export du core RetroArch Android avec les CMake, Ninja et NDK
    téléchargés.
- **Linux :** compile en CI ; pas testé.
- **Windows :** compile en CI et fait tourner les jeux avec
  `x2-player.exe` ; le retour d'un seul joueur pour l'instant (BlazBlue:
  Calamity Trigger,
  [#6](https://github.com/PabloVSouza/typex2-recomp/issues/6)). Le core
  RetroArch pour cet ordinateur (`typex2_libretro.dll`) compile (jusqu'à la
  0.8.1, son export échouait sous Windows) ; nous ne l'avons pas encore fait
  tourner dans RetroArch, ni avec OpenGL ni (depuis la version qui suit la
  0.9.1) avec Vulkan.
- **Android :** l'app est compilée en CI avec Tauri (`launcher/src-tauri/gen/android`) ; sur l'appareil, elle masque Exporter et Outils, et la page du jeu montre le paquet au lieu de la compilation.

## Développer {#developing}

```sh
cd launcher && npm install
npm run tauri dev       # uses the checkout's build/recompiler/x2recomp and build/x2-player
npm run dev             # the pages in a browser with mock data (#tools, #export, #game:kof13)
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> tools llvm
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> library "<game dir>"
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> scan "<folder>"
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> export android-retroarch "<game dir>"...
```

Avant de commiter : `npm run check` (types, ESLint, locales) et
`npm run build` ; `cargo clippy` dans `src-tauri`. La CI lance les
vérifications du front end.

### Conventions du front end {#front-end-conventions}

ESLint (`eslint.config.js`) impose ce qu'il peut :

- **Un composant par fichier** (`react/no-multi-comp`) ; le
  `src/components/ui` généré par shadcn en est exempté.
- **Les imports passent par l'alias `@/`** (`src/`), jamais par des chemins
  relatifs.
- **Chaque dossier a un `index.ts`** qui exporte son contenu. Le code hors
  d'un dossier importe le dossier (`@/components/common`, `@/hooks`,
  `@/lib`) ; les fichiers à l'intérieur importent leurs voisins par chemin
  complet (`@/pages/game/ActionRow`).
- **Un dossier contient une fonctionnalité et ses parties :**
  `pages/<page>/` contient la page et ses rangées et sections,
  `components/sidebar` la barre latérale et ses éléments,
  `components/games` le bouton Compiler / Jouer et le badge d'état.
- **État :** les données du back end via TanStack Query (`src/hooks` :
  `useAppState`, `useAction` pour les commandes, `useEvents` pour les
  événements du back end) ; l'état client dans des stores Zustand
  (`src/stores` : la page affichée, la progression de la tâche et les
  journaux) ; l'état des composants dans `useState`.
- **Tout le texte vient de l'i18n** (`src/i18n/locales/*.json`,
  react-i18next). `en.json` est la référence et ses clés sont typées
  (`i18next.d.ts`), donc une clé manquante est une erreur de type ; une
  traduction manquante se rabat sur l'anglais. `scripts/check-locales.mjs`
  vérifie chaque locale par rapport à lui (clés, `{{values}}` et balises).
  Les noms que le back end envoie (dispositions, cibles d'export, outils)
  sont traduits par id dans `src/lib/data/names.ts` ; les messages d'erreur
  du back end sont en anglais.
- **Les composants d'interface viennent de shadcn**
  (`npx shadcn@latest add <name>`, puis exportez-les depuis
  `src/components/ui/index.ts`).

Langues : anglais, espagnol, français, portugais (Brésil et Portugal),
allemand, japonais, coréen et chinois simplifié. La langue du système est
utilisée sauf si une autre est choisie dans À propos ; une nouvelle langue
est un fichier dans `locales/` plus une ligne dans `LAUNCHER_LANGUAGES`
(`src/i18n/i18n.ts`).
