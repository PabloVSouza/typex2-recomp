<!-- translated from docs/Progress-Log.md at 0066c46 -->

# Journal des progrès

> **Traduction à la date du 2026-12-19.** Cette page n'est peut-être pas à jour : la [page en anglais](../Progress-Log.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

Les étapes, de la plus récente à la plus ancienne. `git log` a les détails.

## 2026-12-19 : Rich Presence Discord {#2026-12-19-discord-rich-presence}

- Le player de bureau affiche le jeu et le temps de jeu sur le profil Discord du joueur, par l'IPC local de l'app Discord (un socket Unix, un named pipe sous Windows), écrit en C dans son propre thread (`runtime/src/discord.c`) plutôt qu'avec le SDK propriétaire de Discord. Le descripteur de chaque jeu porte désormais son titre (`X2GameTables.title`, issu de la chaîne de libellés de `runtime/CMakeLists.txt`). Désactivé avec `X2_DISCORD=0` ou dans Réglages → Général du launcher.

## 2026-12-19 : bornes et encodeurs arcade sans fork {#2026-12-19-cabinets-and-arcade-encoders-without-a-fork}

- Un fork avait modifié le code d'entrée pour l'adapter à son propre stick ; désormais la table des boutons convient à n'importe quelle borne sans toucher au code : `X2_PAD` accepte la pièce (`k`) et Start (`s`) comme cibles, affecte back, start, misc et les quatre palettes, et nomme `b0`-`b31` les boutons d'une manette que SDL ne connaît pas. Une telle manette s'ouvre comme un simple joystick (hat ou premiers axes comme stick) ; les boutons bruts d'une manette reconnue ne comptent que là où `X2_PAD` les nomme, et seulement quand SDL ne signale aucun bouton de manette pour le même appui.
- Dans le core RetroArch, Select et Start suivent `back` et `start` de la même table. L'éditeur de disposition du launcher a des lignes Pièce et Start et lit les boutons bruts via Attribuer.

## 2026-12-18 : notre propre compilateur GLSL → SPIR-V ; plus de C++ dans le build {#2026-12-18-our-own-glsl-spir-v-compiler-no-c-left-in-the-build}

- `gfx/glsl_spv.c` (environ 2 700 lignes de C) remplace glslang dans le backend Vulkan : un préprocesseur, un parseur et un générateur SPIR-V 1.3 pour le sous-ensemble de GLSL qu'utilisent nos traducteurs et les shaders propres au backend (blocs std140 / std430, push constants, samplers y compris d'ombre, flot de contrôle structuré, fonctions utilisateur intégrées à leurs appels, repli des constantes). Le build ne compile plus de C++ à nous : le projet racine est en C uniquement, et le core Android ne lie plus libc++ (SDL compile encore ses quelques fichiers C++ sur Android).
- Vérifié hors ligne contre glslang : tous les shaders extraits des 14 jeux (plus les shaders DXT et d'overlay du backend), dans toutes leurs variantes de defines, 3 143 modules : tous passent `spirv-val --target-env vulkan1.1`, et le nombre d'opérations correspond à celui de glslang (après intégration de sa sortie) sauf les selects utilisés pour des `?:` sans effet de bord. Les décorations RelaxedPrecision correspondent à celles de glslang sur chaque opération arithmétique des variantes mediump.
- Sur la tablette (Vulkan) : KOF XII, XIII, XIII Climax, BlazBlue CS, KOF MI RA et KOF 2002 UM font tourner leur mode attract sans aucun échec de compilation ; la vidéo de KOF MI RA correspond au rendu GL. Le cache SPIR-V passe à `vk-spv.pack` (les anciens caches glslang sont supprimés au chargement).

## 2026-12-18 : le recompilateur en Rust {#2026-12-18-the-recompiler-in-rust}

- `x2recomp` (2 300 lignes de C++) et les outils C++ (`arc`, `kofarc`, `lifttest`) sont désormais en Rust, dans un seul workspace Cargo à la racine du dépôt (le launcher reste un projet Cargo séparé). Les langages du projet sont le C (runtime) et Rust (recompilateur, outils, back end du launcher), plus TypeScript pour le front end du launcher. glslang, lié au runtime pour Vulkan, est le seul C++ restant, et il vient d'un tiers.
- Un portage ligne à ligne : Capstone via son API C brute (`capstone-sys`, qui compile le Capstone 5.0.6 fourni depuis les sources), les mêmes tables et ensembles dans le même ordre, les mêmes chaînes de format. Vérifié contre le build C++ lié au même Capstone : les 13 exécutables de jeux et de launchers donnent une sortie `gen/` identique à l'octet près (aussi avec `--no-natives` et `--entry`), le générateur de tests du lifter écrit des fichiers `tests.c` identiques, et `lifttest` affiche des résultats identiques pour les 2 362 tests de SSF4 AE avec les mêmes entrées aléatoires (`std::mt19937` porté). Les dossiers `gen/` produits par l'ancien build avec le Capstone 5.0.9 de Homebrew sont identiques aussi.
- `kofarc` déchiffre TXAC via le `txac.c` du runtime comme avant, en trouvant la clé lui-même (pas de `dirent.h` sous MSVC) ; `arc` décompresse avec `flate2`. CMake lance cargo pour chaque programme et le copie à son ancien chemin (`build/recompiler/x2recomp`, `build/tools/arc`, ...), donc le kit, la CI et la documentation gardent leurs chemins ; `X2_FETCH_CAPSTONE` et les paquets Capstone disparaissent.

## 2026-12-17 : dispositions de manette des consoles par défaut {#2026-12-17-console-controller-layouts-by-default}

- La disposition de manette par défaut de chaque jeu (`padmap.c`, le `controls.ts` du launcher) est désormais celle de sa version PS3 / Xbox 360, d'après les manuels et guides des consoles : tous les KOF comme KOF XII / XIII (A C sur Square Triangle, B D sur Cross Circle, L1 A+C, L2 B+D, R1 A+B, R2 C+D) ; les boutons de façade PS3 de BlazBlue CS pour BlazBlue CT / CS, Chaos Breaker et Samurai Shodown EoD (A B C D sur Square Triangle Circle Cross) ; celle de Persona 4 Arena lui-même (A B C D sur Square Cross Triangle Circle). La disposition par défaut de SSF4 AE était déjà celle de la PS3.
- Introuvables pour toute console : les assignations complètes de Samurai Shodown Sen et de Dark Awake (le portage PS3 de Chaos Breaker), les gâchettes de KOF '98 UM et de 2002 UM ; ces jeux suivent leur famille.

## 2026-12-14 : la musique MIDI de Chaos Breaker (DirectMusic) {#2026-12-14-chaos-breakers-midi-music-directmusic}

- Chaos Breaker joue ses 38 pistes de BGM (`sound/midi/NN.mid`) via DirectMusic 8 ; `CoCreateInstance(CLSID_DirectMusic)` échouait, le jeu tournait donc en silence en dehors de ses effets sonores (signalé dans [#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)).
- L'usage qu'en fait le jeu, lu dans son code : `IDirectMusic8` (`SetDirectSound`, `GetDefaultPort`, `Activate`, `EnumPort`), la performance (`InitAudio`, `PlaySegmentEx`, `StopEx`, `CloseDown`, `GUID_PerfMasterVolume` pour le volume et les fondus), le loader (`GetObject` depuis la mémoire) et les segments (`SetRepeats`, boucles sur le segment entier). Chaque changement de piste détruit tout cela et le reconstruit.
- `hle/dmusic.c` implémente ces objets avec un séquenceur sur TinySoundFont (MIT, `tsf.h` / `tml.h`), mixé par `x2_dsound_mix` pour que la musique suive l'horloge audio. La SoundFont est GeneralUser GS 2.0.3, embarquée dans la bibliothèque du jeu avec `.incbin` (`x2/embed.h`) et désignée par de nouveaux champs de `X2GameTables` ; CMake et le launcher la téléchargent depuis l'asset de release du projet et vérifient son SHA-256.
- Niveaux mesurés avec le nouvel export WAV `X2_AUDIO_DUMP` : à 0 dB, la musique du mode attract culminait à +5 dBFS, environ 10 dB au-dessus des effets sonores des combats ; le synthétiseur rend désormais à -12 dB (musique autour de -21 dB RMS, crêtes de -6 à -10 dBFS au volume principal par défaut du jeu de -3,7 dB).

## 2026-12-11 : le dossier de données peut être déplacé ; Vulkan dans le core RetroArch pour ordinateur {#2026-12-11-the-data-folder-can-move-vulkan-in-the-desktop-retroarch-core}

- **À propos → Dossier des données → Changer…** ([#15](https://github.com/PabloVSouza/typex2-recomp/issues/15) : réglages et compilations sur le même disque que les jeux, conservés lors d'une réinstallation de l'OS) :
  - `datadir.rs` détermine le dossier : `X2_DATA`, puis `portable.txt` à côté de l'application (Windows : le dossier du launcher ; Linux : celui de l'AppImage) pour `data/` à cet endroit, puis le chemin dans `data-folder.txt` du dossier par défaut, puis le dossier par défaut. Le `data_dir()` de `x2-player` suit le même ordre.
  - Le changement ne déplace que les éléments du launcher (le stockage de la web view partage le dossier par défaut sous Linux), copie d'un disque à l'autre en gardant les liens symboliques de LLVM, supprime `work/build` (les caches CMake contiennent leur chemin), puis redémarre l'application. Une cible qui a déjà un `config.json` est adoptée sans rien déplacer.
  - Test unitaire : déplacement, refus (fichiers étrangers, un dossier à l'intérieur de l'actuel), adoption, retour. Le player a trouvé une bibliothèque et ses réglages via `data-folder.txt` sous un HOME temporaire et s'est replié sur le dossier par défaut quand le dossier manquait.
- **Vulkan dans le core RetroArch pour ordinateur** (Linux, Windows ; un pas vers un core pour Raspberry Pi) :
  - Le chemin Vulkan du core (l'interface de négociation de RetroArch, `gfx_vk.c` sur son device) était réservé à Android par choix de compilation. Il est désormais aussi compilé pour Linux et Windows (`X2_CORE_VULKAN`, activé).
  - `gfx/vk_api.h` : avec `X2_VK_LOAD`, le core est compilé avec `VK_NO_PROTOTYPES` et prend les 89 points d'entrée qu'il appelle dans le `vkGetInstanceProcAddr` de RetroArch (à la création du device, puis à nouveau dans `context_reset` pour une nouvelle instance de la bibliothèque). Aucune bibliothèque Vulkan n'est liée : le core se charge donc là où il n'y a pas de pilote Vulkan. En-têtes : ceux du système, sinon Vulkan-Headers téléchargé.
  - Le core Linux lie libstdc++ statiquement (glslang est en C++) pour se charger sur des distributions plus anciennes.
  - Compilé en croisé pour Windows ici : la DLL n'importe aucune DLL Vulkan ni de runtime C++ et n'exporte que `retro_*`. Les cores macOS et Android se compilent sans changement. Pas encore lancé dans RetroArch sous Linux ni Windows.

## 2026-12-11 : les jeux démarrent sans le launcher ; deux signalements résolus grâce au code des jeux {#2026-12-11-games-start-without-the-launcher-two-reports-answered-from-the-games-code}

- **`x2-player "<game folder>"`** ([#15](https://github.com/PabloVSouza/typex2-recomp/issues/15), une borne d'arcade) :
  - Sans `--game-lib`, le player lit le `game.exe` du dossier (base, taille, point d'entrée), ouvre les bibliothèques de `work/games/*/lib/` du launcher jusqu'à ce que l'une corresponde, et applique le `x2.env` de ce jeu qui s'y trouve. Les lignes du fichier n'écrasent pas les variables déjà définies.
  - Le launcher écrit ce fichier à chaque changement de réglage, et au démarrage pour des réglages plus anciens. C'est le `x2.env` d'Android plus `X2_FULLSCREEN`.
  - Testé sur KOF '98 UM avec une bibliothèque compilée dans un dossier de données temporaire.
- **À propos → Ajouter au PATH** (`player_path.rs`) :
  - macOS / Linux : un script marqué dans `~/.local/bin`, plus une ligne marquée dans `~/.zprofile` sur macOS.
  - AppImage : le script lance l'AppImage avec `--x2-player`, et le launcher exécute son propre player.
  - Windows : le `bin` du kit dans le Path de l'utilisateur, via PowerShell.
  - Un test unitaire avec un HOME temporaire couvre le script, la ligne du profil et le fait de laisser les fichiers étrangers intacts.
- **La DIFFICULTY de KOF XII fonctionne** ([#17](https://github.com/PabloVSouza/typex2-recomp/issues/17)) :
  - Elle se trouve dans un singleton de réglages à 0x6e7458 (+8 : 0 EASY, 1 NORMAL, 2 HARD). Cette adresse vient de la comparaison de dumps mémoire de démarrages avec et sans le réglage sauvegardé.
  - Le code arcade fixe le niveau du CPU à `0.1 × (stage − 1) + 0.5 × difficulty`, borné à 0..1. Un combat tracé en EASY a lu 0.0.
  - Le réglage survit à SAVE & EXIT. En mode « versus », le jeu lit +0x24 à la place.
- **Le sang de Samurai Shodown EoD** ([#16](https://github.com/PabloVSouza/typex2-recomp/issues/16)) : GAME SETTING ne choisit le menu avec BLOOD que lorsque `sv/CONFIG.BIN` a été chargé (le flag à 0x18aa9b0, positionné par le loader à 0x41e0b8). Une installation neuve l'affiche après le premier SAVE & EXIT. Avec BLOOD ON, un combat affiche du sang.

## 2026-12-08 : les sons d'impact de KOF MI RA {#2026-12-08-kof-mi-ras-hit-sounds}

- **Les buffers à usage unique se rembobinent à leur fin.** Signalé comme « certains effets
  sonores de coups muets »
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)). Le jeu duplique chaque
  son dans un pool et rejoue les copies avec `Play` seul (6 appels à `SetCurrentPosition`
  dans un combat). `advance` (`dsound.c`) laissait un buffer non bouclé joué jusqu'au bout
  avec son curseur à la fin : 70 des 133 lectures d'un combat scripté commençaient donc à la
  fin et s'arrêtaient aussitôt. DirectSound (et Wine) remettent le curseur à 0 : c'est
  désormais fait ici aussi ; l'audio du combat est en moyenne 3,8 dB plus fort avec le retour
  des coups.

## 2026-12-07 : deux joueurs sur un clavier {#2026-12-07-two-players-on-one-keyboard}

- **Les touches comme manettes.** Le clavier du player autonome était figé (flèches et
  Z X C V pour le joueur 1, seulement start et pièce pour le joueur 2). Les touches de chaque
  joueur représentent désormais une manette : directions, start, pièce et les dix boutons de
  la manette, qui actionnent ce que dit la disposition de manette du jeu ; chaque jeu obtient
  donc ses boutons et un `X2_PAD` personnalisé s'applique aussi aux touches. Les touches sont
  nommées par position comme dans les navigateurs (KeyboardEvent.code) : la section Clavier
  du launcher les capture au moment où on les appuie et enregistre `X2_KEYS` avec ce qui
  diffère des valeurs par défaut (`keymap_init`, `platform_sdl.c`).

## 2026-12-07 : résolution, format d'image et mode d'affichage pour chaque jeu {#2026-12-07-resolution-aspect-ratio-and-display-mode-for-every-game}

- **Modes SD.** Demandé pour du 4:3 sur un CRT ([#15](https://github.com/PabloVSouza/typex2-recomp/issues/15)) :
  KOF XII choisit 1280×720 ou 640×480 d'après un octet des infos de la carte d'E/S
  (`0x6da3c4`), le même ordre de la liste des fonctionnalités qui bascule Samurai Shodown EoD.
  `X2_HD=0` s'applique désormais à chaque jeu ; essayé sur les 14, il donne aussi du 640×480
  dans SSF4 AE, les deux BlazBlue, KOF XII et Persona 4 Arena. SSF4 AE et BlazBlue CT
  composent une image 4:3 (BlazBlue rogne les côtés de ses illustrations) ; KOF XII dessine
  son image 16:9 entre des bandes, BlazBlue CS et Persona 4 Arena une image 5:3 (comme leur
  1280×768). `x2_picture_height` (`boot.c`) donne cette bande à chaque front-end, ce qui
  généralise le recadrage de KOF XIII Climax.
- **Format d'image et mode d'affichage.** `X2_ASPECT` (stretch, 4:3, 16:9) dans
  `gfx_present_fit`, que partagent les trois moteurs de rendu ; `X2_DISPLAY_MODE` change le
  mode de l'affichage en plein écran. Le launcher montre les résolutions de chaque jeu
  (`games.rs`), le core RetroArch a une option Résolution.

## 2026-12-06 : le launcher lit la sortie des jeux quel que soit son encodage {#2026-12-06-the-launcher-reads-game-output-whatever-its-encoding}

- **Les jeux se figeaient quand ils étaient lancés depuis le launcher** dès qu'ils
  affichaient une ligne qui n'était pas en UTF-8 : le launcher lisait leur sortie avec le
  `lines()` de Rust, qui échoue sur de l'UTF-8 invalide, et `map_while(Ok)` arrêtait le
  lecteur. Plus rien ne vidait ensuite le pipe, et le jeu se bloquait sur une écriture
  suivante. KOF '98 UM affiche du Shift-JIS à la sélection des membres et se figeait à
  SAVE&EXIT dans son menu de test
  ([#14](https://github.com/PabloVSouza/typex2-recomp/issues/14)) ; lancé depuis un shell, il
  ne se figeait jamais. `output_lines` (`lib.rs`) remplace désormais les octets invalides,
  pour le jeu et pour les outils de compilation.

## 2026-12-06 : le son en streaming de Gouketsuji {#2026-12-06-gouketsujis-streamed-sound}

- **Les buffers DirectSound dont la taille n'est pas un nombre entier de frames** sont
  joués comme un anneau d'octets : Gouketsuji envoie des morceaux de 22050 octets dans des
  buffers stéréo 16 bits de 56447 octets, à des positions prises modulo la taille ; chaque
  tour déplace donc l'endroit où commencent les frames (de 3 octets ici). Le mixeur suit
  cette phase et lit les frames à cheval sur la fin du buffer ; des lectures alignées sur les
  frames avaient changé la musique en bruit après le premier tour
  ([#13](https://github.com/PabloVSouza/typex2-recomp/issues/13)). Les buffers d'un nombre
  entier de frames (tous les autres jeux) sont lus exactement comme avant.

## 2026-12-05 : textures volumiques {#2026-12-05-volume-textures}

- **Textures volumiques (3D)** dans les trois moteurs de rendu (GL `GL_TEXTURE_3D`, Metal
  `MTLTextureType3D`, images 3D Vulkan), `CreateVolumeTexture` de D3D9 / D3D8 (LockBox,
  UnlockBox, GetLevelDesc) et `D3DXCreateVolumeTextureFromFileInMemoryEx` de D3DX. Les
  envois adressent la tranche z du niveau l sous la forme `z << 4 | l`, comme pour les faces
  de cube ; le front-end convertit les volumes en BGRA8 (ou garde RGBA16F / RGBA32F), les
  moteurs de rendu ne gèrent donc aucun format 3D compressé ou 16 bits. Persona 4 Arena en
  charge une (128×128×8 DXT1) pour certains stages et y plantait sans cela
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)).

## 2026-12-02 : chaque jeu testé à la main sur macOS et Android {#2026-12-02-every-game-tested-by-hand-on-macos-and-android}

- Le mainteneur a joué à chaque jeu pris en charge sur macOS et dans l'application Android,
  sauf Samurai Shodown: Edge of Destiny (en cours) ; la documentation abandonne les mentions
  « scripté » et « pas encore joué à la main ». Les états sous RetroArch sont inchangés.

## 2026-12-01 : Persona 4 The Ultimate in Mayonaka Arena ; XACT 3 {#2026-12-01-persona-4-the-ultimate-in-mayonaka-arena-xact-3}

- **XACT 3** (`hle/xact.c`) : le moteur sonore de Persona 4 Arena, créé via COM. Il lit
  les réglages globaux (catégories, variables), les sound banks (cues simples et complexes,
  sons, pistes, événements play-wave, variations de waves et de sons) et les wave banks en
  mémoire (MS ADPCM et PCM), et mixe les voix des cues dans la sortie DirectSound. Les
  structures suivent le FACT de FAudio. Pas encore : courbes RPC, DSP, transitions,
  événements de volume / hauteur, notifications, banks en streaming.
- **Persona 4 Arena** passe son démarrage du son et son démarrage NESiCAxLive et joue son
  mode attract hors ligne (« NESiCA can't be used ») : sa libnesys lit d'abord un état dans
  chaque réponse (1 = ok : hello, IP globale, réglages réseau), prend une clé `card_id`
  comme une carte (ce qui mène à MSXML 4), et après le hello attend l'état de la carte,
  requête 0x2, à laquelle répond la réponse 0x106 (pas de carte). Pièce et start
  fonctionnent, et la sélection des personnages s'affiche (roster, profils, minuteur) une
  fois que deux requêtes de plus reçoivent une réponse : le début de partie (0x4, réponse
  0x110) et le journal des recettes (0x1d, réponse 0x124 qui renvoie les 8 premiers octets
  de la requête) ; sa scène attend une file de tâches NESiCA vide. `CreateFontA` crée une
  vraie police (c'était un handle factice, qui laissait `GetGlyphOutline` sans police et le
  jeu avec un `bad_alloc`).
- **Combats :** les scripts des personnages sont chiffrés en TXAC et ce dump n'a pas de clé
  `TypeXmulti/txac` (la clé de KOF XIII Climax ne les ouvre pas). TeknoParrot / OpenParrot
  et windowsarcadeloader contiennent les clés de service par jeu dans leur source ; le projet
  n'en stocke aucune (décision du mainteneur) : le launcher télécharge la source
  d'OpenParrot à un commit épinglé, vérifie le SHA-256 de la clé et l'écrit dans le dossier
  du jeu (`keys.rs`). Avec elle, les combats tournent avec leur HUD, les commentaires et le
  son (jusqu'à 8 voix XACT). Son panneau est celui de BlazBlue (A B C D sur SHOT1-4) ; Metal
  et GL dessinent la sélection des personnages de la même façon.

## 2026-11-30 : Chaos Breaker {#2026-11-30-chaos-breaker}

- **Chaos Breaker** (Type X, 2004, `chaosbreaker`), le premier jeu sur le moteur maison de
  Taito, tourne sur macOS : mode attract, pièce / start, How to Play, sélection des
  personnages et de l'ordre, combats avec des entrées qui fonctionnent, le menu de test ;
  Metal et GL dessinent les mêmes frames. Il a fallu deux appels Win32 (la zone de travail
  de `SystemParametersInfoA`, `SearchPathA`) ; Direct3D 8 tourne par-dessus D3D9 comme pour
  KOF MI Regulation A, et la carte d'E/S est du JVS sur COM2.
- Son panneau est celui de BlazBlue (A B C D sur SHOT1-4) : il rejoint donc cette famille
  dans `padmap.c`, les préréglages de stick du core et les dispositions du launcher.
  KOF '98 UM FE, ajouté plus tôt dans la journée, manquait au préréglage de stick KOF du
  core.

## 2026-11-30 : The King of Fighters '98 Ultimate Match Final Edition ; fichiers BMP dans D3DX {#2026-11-30-the-king-of-fighters-98-ultimate-match-final-edition-bmp-files-in-d3dx}

- **KOF '98 UM Final Edition** (NESiCAxLive, `kof98umfe`) tourne : mode attract, le menu
  de test, l'invite NESiCA, la sélection du mode / des membres / de l'ordre et les combats
  sur macOS (Metal et GL), et un combat scripté à 60 fps dans l'application Android
  (Vulkan, environ 3 ms de travail du jeu par frame). Il est construit comme KOF 2002 UM et
  n'a demandé aucune nouvelle E/S : la carte d'E/S FAST (`iDmacDrv32.dll`) pour les
  commandes, le lecteur de cartes NESiCA sur COM2, le client du pipe nesys. Son texte
  japonais demandait la page de code 932, comme les autres jeux NESiCAxLive.
- **Fichiers BMP dans D3DX** (`image.c` : 8, 24 et 32 bits non compressés). Le mode
  attract plantait au bout d'environ deux minutes et demie sur un appel via l'adresse
  0x410 : le jeu charge ses écrans de logo depuis des BMP 24 bits avec
  `D3DXCreateTextureFromFileExA` et ajoute chaque résultat à une liste sans le vérifier,
  depuis une variable non initialisée. Les chargements ratés y laissaient un pointeur
  périmé, une texture de palette que le jeu libérait à nouveau plus tard. KOF 2002 UM charge
  les mêmes fichiers et avait le même plantage en mode attract (désormais corrigé) ; KOF MI
  Regulation A, l'autre jeu avec des noms BMP, les charge lui-même (frames inchangées).
- Trouvé en chemin : `X2_SHOT` laisse le jeu tourner après la dernière frame sauf si
  `X2_SHOT_EXIT=1` est défini, et une exécution arrêtée par SIGTERM journalise
  `ExitProcess(0)` ; ni l'un ni l'autre n'est le jeu qui quitte.

## 2026-11-26 : les emplacements de texture vides se lisent en noir transparent (le stage de Bang dans BlazBlue CT) {#2026-11-26-empty-texture-slots-read-transparent-black-blazblue-cts-bang-stage}

- **Formes noires sur le stage de Bang** (issue #7) : le temple, les poteaux et chaînes du
  premier plan et les engrenages sortaient en silhouettes noires sur tous les moteurs de
  rendu. Leur pixel shader échantillonne un overlay dans le sampler 0 (deuxièmes
  coordonnées de texture) et la texture diffuse dans le sampler 1, et n'utilise l'overlay
  que là où son alpha est supérieur à 0. Le jeu laisse le sampler 0 vide sur ces maillages ;
  notre substitut pour un emplacement vide était noir opaque, l'overlay multipliait donc la
  couleur jusqu'au noir. Le substitut est désormais (0, 0, 0, 0) en GL, Metal et Vulkan, ce
  que renvoie manifestement la borne. Les captures du mode attract de chaque jeu ne montrent
  aucun changement au-delà du timing d'une exécution à l'autre (l'ancienne compilation,
  recompilée, diffère d'elle-même tout autant).
- `X2_DRAWLOG_PX=x,y` choisit le pixel que le journal des draws GL signale après chaque
  draw.

## 2026-11-26 : identifiants de thread avant que le thread ne tourne ; le core rejoue sur son propre thread (Gouketsuji à 60 fps dans RetroArch) {#2026-11-26-thread-ids-before-the-thread-runs-the-core-replays-on-its-own-thread-gouketsuji-60-fps-in-retroarch}

- **Le blocage au démarrage de KOF 2002 UM** à l'authentification serveur (environ 1
  démarrage sur 8) : libnesys démarre ses threads de pipe avec
  `_beginthreadex(..., &entry->id)`, et chaque thread se cherche dans cette table par
  `GetCurrentThreadId`. `CreateThread` écrivait `*lpThreadId` après avoir démarré le thread :
  un thread qui s'exécutait en premier ne se trouvait donc pas et se terminait.
  `CreateThread` et le `_beginthreadex` HLE créent désormais le thread suspendu, écrivent
  l'identifiant, puis le reprennent. 16 démarrages sur 16 sont passés ; le mode attract de
  chaque jeu vérifié.
- **Gouketsuji dans RetroArch : 60 fps** (environ 46 en combat auparavant). Trois limites
  s'empilaient :
  - **Rejeu dans `retro_run`.** Le core rejouait les frames du jeu sur le thread de
    RetroArch, en série avec son attente de vsync dans `video_cb` et sa synchronisation
    audio (4-6 ms de rejeu + 4-8 + 4-6 ms). Le core Vulkan rejoue désormais sur son propre
    thread (`X2_REPLAY_THREAD=0` pour l'ancienne méthode) ; `retro_run` prend une frame
    rejouée par appel et la copie sous un verrou partagé avec le rejeu. Deux pièges en
    chemin : l'horloge de l'invité comptait les frames rejouées, que le thread rejoue d'un
    coup, l'invité tournait donc à double vitesse (il compte désormais les frames données
    au frontend, `gfx_clock_count_shown`) ; et prendre toutes les frames rejouées d'un
    coup, ou en compter une par appel à `gfx_vk_run_frames` quand il en rejoue deux,
    perdait l'avance d'une frame et revenait au lockstep (30 fps).
  - **GPU.** Environ 146 changements de render target par frame (sprites construits dans
    une cible de 2048x1024 à la résolution du jeu, puis copiés dans le backbuffer) : 15 ms
    de GPU en 2x, trop à côté du rendu propre de RetroArch. Le 2x n'ajoute aucun détail
    ici : le backbuffer est donc en 1x par défaut pour ce jeu (7-11 ms). Une zone de rendu
    plus petite a réduit les passes du backbuffer de 6,2 à 3,8 ms sur le Mali, mais pas
    celles en 2048x1024 (pas poursuivi).
  - **Le limiteur de frames du jeu** (15,78 ms après la frame précédente) entrait en
    battement avec l'horloge de RetroArch : désactivé dans le core (`X2_LIMITER=1` le
    garde) ; avec lui, les combats tournaient à 18-24 ms par frame même avec le thread de
    rejeu.
  - SSF4 dans RetroArch : la même proportion de frames en retard avec et sans le thread
    (deux exécutions chacun) ; réinitialisation, fermeture et changement de jeu vérifiés
    sur la tablette.

## 2026-11-26 : 0.7.0 ; Shift-JIS pour les jeux NESiCAxLive {#2026-11-26-070-shift-jis-for-the-nesicaxlive-games}

- **Page de code 932** pour KOF 2002 UM et Gouketsuji (`cp932.c`, une table générée une
  fois depuis l'iconv de l'hôte) : `GetACP`, `GetCPInfo`, `IsDBCSLeadByte`, les deux
  conversions, `GetGlyphOutlineA` ainsi que `DrawTextA` et les noms de police de D3DX.
  L'écran de démarrage de KOF 2002 UM s'affiche correctement ; il indique que le contrôle
  exclusif de NESiCA a échoué, parce que le client ne signale aucune carte (un identifiant
  de carte mènerait à MSXML 4).
- **Graisse Black sur Android** : Gouketsuji demande la graisse 900 ; le gras synthétique
  correspondant épaissit les traits de em / 9 (auparavant em / 14).
- **RetroArch tourne** sur la tablette : KOF 2002 UM combat à 60 fps (1,9 ms de travail du
  jeu par frame). Gouketsuji tourne à 40-58 fps : il attend son propre minuteur après
  chaque Present, en série avec l'horloge de RetroArch. Deux frames en vol, et ne pas
  attendre la frame du tout, étaient tous deux pires (rejeu des frames en file) ; laissé
  pour après la release.
- 0.7.0 publiée : KOF 2002 UM, Gouketsuji, les réglages et le pavé tactile du core, la
  correction des barrières Vulkan, les textures 16 bits d'OpenGL ES.

## 2026-11-25 : dispositions des boutons tactiles ; le core RetroArch reçoit chaque réglage, par jeu ; textures 16 bits sous OpenGL ES {#2026-11-25-touch-button-layouts-the-retroarch-core-gets-every-setting-per-game-opengl-es-16-bit-textures}

- **Boutons tactiles** (autonome et application) : la disposition de ce projet, Neo Geo
  (A B C D en ligne) ou un pavé personnalisé de deux rangées de quatre
  (`X2_TOUCH_BUTTONS`, les réglages du jeu dans le launcher). Les boutons se sont
  rapprochés du bord de l'écran, COIN / START en bas au milieu (en haut quand trois ou
  quatre colonnes ne laissent pas de place).
- **Les overlays sont partagés** (`overlay.c`) : le compteur FPS et le pavé tactile ont
  quitté `platform_sdl.c` sans changement (les frames GL de la version autonome sont
  identiques à l'octet près), le core les dessine donc aussi : dans le framebuffer de
  RetroArch avec GL, et avec Vulkan en dessinant son image de sortie au lieu de la copier
  quand des overlays sont en file (`gfx_vk_output`). Le pointeur de RetroArch numérote les
  touchers dans l'ordre : chacun est donc associé au doigt le plus proche de la frame
  précédente.
- **Jusqu'aux bords de l'écran.** RetroArch met l'image du core en letterbox, les overlays
  dessinés dans l'image s'arrêtaient donc à ses bords. Tant que le pavé tactile ou le
  compteur FPS est affiché, l'image du core prend la forme de l'écran (demandée à Android
  via JNI : `getRealMetrics`, une fois par seconde pour la rotation), l'image centrée
  dedans, ou en haut avec le pavé en dessous en portrait.
- **Les options du core** contiennent chaque réglage de la page du jeu de l'application.
  Par jeu sans le « Save Game Options » de RetroArch : le core garde
  `<saves>/typex2/<game>.opt`, pousse ses valeurs dans le menu au démarrage du jeu
  (`RETRO_ENVIRONMENT_SET_VARIABLE`) et enregistre chaque changement. Seuls les
  emplacements tactiles personnalisés du jeu en cours sont listés (huit par famille de
  boutons, étiquetés avec les noms du jeu). `x2.env` garde les switches de débogage ; les
  réglages du core l'emportent sur lui (`x2_env_override`, après que `x2_boot` a relu
  `x2.env`).
- **OpenGL ES dessinait les sprites de KOF '98 UM en noir.** Ses palettes sont des textures
  A1R5G5B5, envoyées en `GL_BGRA` + `GL_UNSIGNED_SHORT_1_5_5_5_REV`, ce qu'OpenGL ES 3
  refuse ; la palette restait vide. Elles (et A4R4G4B4) sont désormais converties en
  `5_5_5_1` / `4_4_4_4` à l'envoi. Trouvé en extrayant la texture de palette
  (`X2_DUMPTEX`) sur la tablette et sur le Mac.
- `retro_host` a reçu les options du core (`--option`, `--option-at`) et les touchers
  (`--touch`) pour le tester sans RetroArch.

## 2026-11-25 : The King of Fighters 2002 Unlimited Match {#2026-11-25-the-king-of-fighters-2002-unlimited-match}

- **Deuxième jeu NESiCAxLive le même jour**, un dump au format TeknoParrot
  ([page](Game-KOF-2002-UM.md)). Après 24 imports manquants (OLE Automation, polices GDI
  ANSI, pipes nommés, la D3DX de debug), il ne démarrait pas sans le client NESiCAxLive : il
  réessaie le pipe `\\.\pipe\nesys_games` chaque seconde.
- **Le client** (`hle/nesys.c`) : un pipe dont les lectures overlapped restent en attente
  tant qu'aucune réponse n'existe. Les requêtes de la séquence de démarrage et les réponses
  qu'elles attendent viennent du code du jeu lui-même : son analyseur de réponses associe
  les types de réponse à des événements, chaque état du démarrage marque l'événement qu'il
  attend et appelle un émetteur qui pousse le numéro de requête. Des charges utiles vides
  suffisent (le jeu marque ces événements comme faits quoi qu'ils disent) ; un `card_id`
  vide le tient à l'écart de ses requêtes MSXML 4.
- **En chemin :** les fonctions d'iDmacDrv32 sont en cdecl (le nettoyage stdcall du HLE
  corrompait un `this` sauvegardé) ; les attentes sur des non-objets échouent aussitôt
  comme sous Windows ; un glyphe vide fait 0 octet, pas `GDI_ERROR` (qui devenait un `new`
  de 4 Go et un `std::bad_alloc` ; `RaiseException` nomme désormais le type C++ et la
  chaîne d'appels invitée) ; le lecteur de cartes NESiCA sur JVS (`0x26`, `0x61`, `0x62`) ;
  ses A B C D sur les SHOT1-4 de la borne (`kof_button` dans `padmap.c`).
- Frames Metal et GL identiques ; les dix autres jeux inchangés. Sur la tablette : un
  combat scripté à 60 fps avec environ 1,3 ms de travail du jeu par frame.

## 2026-11-25 : Gouketsuji Ichizoku Matsuri Senzo Kuyou ; barrières Vulkan write-after-write {#2026-11-25-gouketsuji-ichizoku-matsuri-senzo-kuyou-vulkan-write-after-write-barriers}

- **Nouveau jeu** (demandé sur Discord), la version NESiCAxLive (version 1.0.1,
  2011/12/1). Du premier lancement aux combats en une journée ; détails sur
  [sa page](Game-Gouketsuji-Matsuri.md) :
  - 18 imports manquants (appels de fichiers, de registre et d'ini en caractères larges,
    mappages de fichiers, `d3dx9_39.dll`), puis la carte d'E/S `iDmacDrv32.dll` de Taito,
    lue comme des registres (`hle/idmac.c`) : les deux nœuds doivent apparaître comme
    connectés, sinon le jeu affiche FAST IO INITIALIZE ERROR ; un nœud par joueur.
  - Son système de tâches quitte les tâches avec `longjmp`. Le lifter associe chaque appel
    au `_setjmp3` de MSVC à un `setjmp` hôte ; le dispatcher reprend là quand l'invité
    revient en arrière.
  - Tout est dessiné avec `ID3DXSprite`, le menu de test avec `ID3DXFont` : les deux sont
    désormais réels (`hle/d3dx_sprite.c`, `hle/d3dx_font.c`).
  - La vidéo d'ouverture : le sample grabber signalait le YV12 1280×720 de KOF XII quoi
    qu'on lui demande (le jeu copiait 720 lignes dans sa texture de 480 lignes, trouvé avec
    un watchpoint sur les écritures), et `WaitForCompletion` répondait « terminé »
    aussitôt.
  - Les frames Metal et GL sont identiques à l'octet près ; les modes attract des neuf
    autres jeux inchangés. Sur la tablette : combats scriptés à 60 fps dans l'application.
- **Validation Vulkan (#7) :** `X2_VK_VALIDATE=1` exécute la couche de Khronos avec les
  vérifications de synchronisation. Sur la tablette (l'application de debug avec la couche
  dans son dossier de données), BlazBlue CT montrait WRITE_AFTER_WRITE : un `StretchRect`
  vers une cible encore en `TRANSFER_DST`, et des envois de textures à la suite, n'avaient
  pas de barrière, puisque `transition()` n'enregistre rien quand le layout ne change pas.
  `to_transfer_dst()` ajoute la barrière écriture-écriture ; la couche est désormais
  silencieuse pendant tout un combat, et CT tient toujours 60 fps sans frame en retard. Le
  pilote NVIDIA pour ordinateur exécutait peut-être ces écritures dans le désordre.
- **Les packs Android contiennent le runtime :** une correction du runtime demande de
  recompiler et pousser les packs ; recompiler l'application (`x2app`) seule ne change que
  le launcher.

## 2026-11-23 : les textures libérées libèrent leurs niveaux (plantage de BlazBlue CT) {#2026-11-23-released-textures-free-their-levels-blazblue-ct-crash}

- **Signalement (#6, Windows) :** BlazBlue CT plantait au bout d'environ 11 000 frames :
  `vm_alloc(00000000, 100020, heap-large) failed`, puis une faute hôte sur le NULL que le
  jeu recevait.
- **Reproduit sur macOS :** la mémoire invitée utilisée augmentait d'environ 300 Mio par
  combat du mode attract (1,25 Go à la frame 27 000 ; l'invité a 2 Go). Les grands blocs
  vivants venaient par paires d'un même loader (`0x415750`) : une texture et sa copie
  intermédiaire en mémoire système, remplie et copiée avec `UpdateTexture`.
- **Cause :** les surfaces de niveau d'une texture sont des objets COM qui détiennent une
  référence de la part de la texture et ont leurs pixels en mémoire invitée. Libérer la
  texture libérait la texture mais ne lâchait jamais cette référence : chaque niveau
  restait donc vivant. Tous les jeux fuyaient ainsi ; CT recharge les textures de chaque
  combat.
- **Correction :** détruire une texture (ou une texture cube) libère ses niveaux
  (`x2_com_release`), et un niveau libère ses pixels quand sa dernière référence
  disparaît. Un niveau que le jeu détient encore (`GetSurfaceLevel`) continue de vivre.
  Quand des sauvegardes d'état sont utilisées, la texture est conservée comme avant et
  libère ses niveaux quand elle quitte la liste de conservation. CT plafonne désormais à
  environ 400 Mio sur 30 000 frames.

## 2026-11-19 : entrées RetroArch sur Android, texte de SSF4 sous Vulkan {#2026-11-19-retroarch-input-on-android-ssf4s-text-on-vulkan}

- MP+MK (Focus Attack) échouait dans RetroArch avec un stick arcade : le stick signale les
  deux boutons dans un seul rapport evdev, mais Android transmet à RetroArch un événement
  de touche à la fois et, avec Input Block Timeout à 0, le second arrive 16-31 ms plus
  tard. 2 ms corrigent le problème (un réglage de RetroArch, documenté). `X2_PADLOG`
  comparé à `getevent -lt` l'a montré ; il journalise désormais aussi les directions, ce
  qui a montré que les super-manipulations ratées venaient du stick, pas du frontend.
- Traces parasites autour du petit texte de SSF4 sous Vulkan : le cache de glyphes est
  rempli une lettre à la fois, et une nouvelle image Vulkan contient ce qu'une texture
  libérée a laissé dans sa mémoire (GL et Metal fournissent un stockage mis à zéro). Une
  texture dont le premier envoi est partiel est désormais d'abord effacée.
  `X2_DXT_CHECK=1` (le décodage DXT du GPU relu et comparé au décodeur CPU) a écarté le
  décodeur en chemin.

## 2026-11-18 : Samurai Shodown: Edge of Destiny à 60 fps sur Android (mode SD) {#2026-11-18-samurai-shodown-edge-of-destiny-at-60-fps-on-android-sd-mode}

- Le switch HD n'était pas le bit 0 des switches système : `main` teste le bit 0 du
  premier code de fonction de la liste des fonctionnalités de la carte d'E/S (entrées de
  switches, 0x01, donc HD dès que la carte répond). Lister d'abord les entrées de pièces
  donne le mode SD, 640×480 : environ 11 ms de temps GPU par frame de combat sur la
  tablette contre 16,5 ms en HD, les combats tiennent donc 60 fps. Le SD est la valeur par
  défaut sur Android ; `X2_HD` permet de choisir.
- Le present Vulkan effaçait l'image de la swapchain et y copiait l'image du jeu par blit.
  Sur le Mali-G57, cela laissait un bloc de déchets dans la tuile de l'écran où se termine
  une image 4:3, et les enregistrements d'écran des vidéos montraient des frames isolées
  avec les overlays sur une image noire (effacement sans blit). Le present est désormais
  une seule render pass : effacement, l'image sous forme de quad, overlays.

## 2026-11-18 : Samurai Shodown: Edge of Destiny sur Android, dans le launcher {#2026-11-18-samurai-shodown-edge-of-destiny-on-android-in-the-launcher}

- **Launcher :** le jeu est listé (taille d'image 0x3344000, point d'entrée 0x4d9fa0 ;
  `launcher.exe` a la même identité, `game.exe` est trouvé en premier) avec un préréglage
  pour stick à 8 boutons.
- **Boutons :** l'INPUT TEST du menu de test montre A B C R sur les SHOT1-4 de la borne,
  le panneau de BlazBlue : la même disposition de manette par défaut, R à la place de D.
- **Shadow maps Vulkan :** les samplers 2D de pixel lus uniquement via `x2_t2d` /
  `x2_t2dp` (`Sm3Info.samplers_shadow`) sont des `sampler2DShadow` dans la variante
  `X2_SHADOW<n>` (bits 1-16 de la clé de variante du pixel shader), échantillonnés avec un
  sampler de comparaison (linéaire quand les formats de profondeur sont filtrables). Metal
  utilise le même masque : un sampler aussi lu avec un LOD explicite ne devient jamais un
  depth2d. Chaque shader extrait se compile avec glslang avec et sans les defines de
  shadow.
- **Bordure de la shadow map :** le jeu fixe la bordure aux bits de 1.0f (0x3f800000),
  « éclairé hors de la map » ; lue comme une couleur, elle était noire transparente,
  profondeur 0, le sol hors d'un carré autour des combattants était donc dans l'ombre. Les
  samplers de comparaison prennent le canal rouge de la bordure (la profondeur).
- **Android :** tourne sous le Vulkan de la tablette de test à 60 fps de jeu, mais le GPU a
  besoin d'environ 16,5 ms par frame de combat (la scène en 1152×648, ~9 ms), l'affichage
  perd donc des frames.

## 2026-11-17 : les combats de Samurai Shodown: Edge of Destiny s'affichent {#2026-11-17-samurai-shodown-edge-of-destinys-fights-render}

- **Stages :** ce sont des maillages `.X` dessinés avec `ID3DXMesh::DrawSubset`, dont
  l'appel à `SetStreamSource` passait un argument de moins : le stride était aberrant et
  chaque triangle s'effondrait. Les appels invités du code des maillages comptent désormais
  leurs arguments.
- **Combattants :** silhouettes noires. Leur shader ajoute une lumière ponctuelle dont la
  constante 1/portée est infinie quand il n'y en a pas ; le `cmp` de D3D9 sélectionne
  l'autre côté, mais la traduction mélangeait les deux et inf × 0 donnait NaN. `cmp` /
  `cnd` sont désormais des sélections (`mix` avec un vecteur booléen ; une surcharge MSL),
  et `pow(0, 0)` vaut 1 comme sur le matériel D3D9. 136 des 774 shaders extraits changent ;
  tous se compilent (Metal, glslang pour Vulkan).
- **État des effets :** `Begin` sans `D3DXFX_DONOTSAVESTATE` mémorise chaque état du device
  qu'une passe modifie, `End` le restaure, comme le fait D3DX.
- Le mode attract de chaque autre jeu vérifié à nouveau.

## 2026-11-17 : Samurai Shodown: Edge of Destiny démarre {#2026-11-17-samurai-shodown-edge-of-destiny-boots}

- **Nouveau jeu :** `games/sse`, depuis `game.exe`. Mode attract, vidéos, pièce, sélection
  des personnages, écrans d'histoire et combats tournent sur macOS à 60 fps.
- **Mode HD :** le bit 0 des switches système de la carte d'E/S choisit le moniteur HD
  (1280×720) au démarrage. Les copies de `game.exe` en circulation ont l'appel de
  démarrage JVS et son attente remplacés par des NOP, les switches étaient donc lus avant
  tout polling ; une entrée `kPatches` les restaure, et la carte émulée positionne le bit
  pour ce jeu. 1280×720 fait désormais partie des modes d'affichage.
- **Maillages D3DX :** un lecteur de `.X` binaire et `ID3DXMesh` (`hle/d3dx_mesh.c`) ; 38
  maillages se chargent au démarrage.
- **Corrections partagées avec d'autres jeux :** `PrimitiveMiscCaps` ne revendique plus
  `NULLREFERENCE` (les énumérations à la DXUT écartaient le device) ; les devices REF et SW
  ne sont pas disponibles ; `joyGetNumDevs` renvoie 16 comme sous Windows ;
  `IDirectSoundNotify` partage le compteur de références de son buffer (la nouvelle
  requête du jeu renvoyait un objet libéré, ce qui plantait dans une texture) ; swap chains
  des devices. Le mode attract de chaque autre jeu vérifié ; les sorties GLSL, ESSL et
  Vulkan du traducteur de shaders sont identiques à l'octet près sur les 774 shaders
  extraits, le MSL se compile.
- **Shadow maps (Metal) :** une texture de profondeur sur un sampler 2D est lue comme le
  fait le matériel NVIDIA, comme une comparaison filtrée de z (z/w) avec la profondeur
  stockée : une variante de shader `depth2d` et un sampler de comparaison.
- **Ouvert :** la passe 3D principale du combat est presque noire (les couleurs des
  vertices et les constantes semblent correctes ; la cause reste à trouver).

## 2026-11-17 : sauvegardes d'état testées dans RetroArch sur Android {#2026-11-17-save-states-tested-in-retroarch-on-android}

- **Testé** sur la tablette, le combat du mode attract de BlazBlue CT : sauvegarde
  343-370 Mo, pause d'environ 20 ms, copie 230-270 ms ; pause au chargement 17 ms,
  restauration 190 ms.
- **Chargement refusé en silence :** RetroArch sérialise une sauvegarde « Undo Load
  State » juste avant chaque chargement, et le core refusait toute deuxième opération dans
  les 0,5 s (prévu pour le rewind et le run-ahead). Désormais, seule une troisième dans la
  seconde est refusée, avec un message.
- **Pause d'une seconde après les vidéos :** le thread d'alimentation DirectShow survit à
  la vidéo et n'avait pas de point d'arrêt, chaque état attendait donc le délai de secours
  de 1 s. Il s'arrête désormais dans sa pause de 33 ms. Un arrêt lent journalise le thread
  qui l'a retenu.
- RetroArch compresse le fichier après une sauvegarde (environ 20 s pour 343 Mo sur la
  tablette) ; Load State ne fait rien jusque-là.

## 2026-11-16 : optimisation à l'édition des liens ; KOF XIII Climax tient 60 fps sur Android {#2026-11-16-link-time-optimisation-kof-xiii-climax-holds-60-fps-on-android}

- **Trouvé :** `X2_PROF` sur la tablette, combat de Climax sur le stage du temple
  japonais. 9 % du thread du jeu était `f_0046c970`, `return this->field0`. Le jeu a été
  compilé sans optimisation : ses chemins critiques sont donc des appels à des getters
  d'une ligne. Chaque appel déverse tous les registres dans `X2Cpu` et les recharge, et les
  fichiers générés sont des fichiers C séparés : rien n'était inliné.
- **ThinLTO** (`X2_GEN_LTO`, par défaut sur Android) inline d'un fichier à l'autre.
  L'édition des liens partielle par jeu du core libretro (`ld.lld -r`) fait la LTO.
  - Thread du jeu sur les mêmes stages : rue 15,3 → 12,7-13,9 ms, marché de nuit
    ~17,5 → 10,8-13,0 ms. Chaque stage testé est à 10,8-13,2 ms avec moins d'une frame en
    retard sur 120.
  - SSF4 gagne environ 1,5 ms ; les autres jeux sont inchangés ou plus rapides (vérifié en
    combat sur la tablette).
  - Huit éditions de liens LTO à la fois faisaient swapper un Mac de 18 Go pendant plus
    d'une heure : elles s'exécutent donc une par une dans un pool de jobs Ninja. Une
    compilation Android complète prend environ 13 minutes.
- **Appels indirects :** `x2_lookup` plus `run` représentaient les ~8 % suivants.
  - Les sites d'appel indirect mettent désormais en cache leur dernière cible recompilée
    (`X2_ICALL` : adresse et offset dans un seul mot de 64 bits).
  - La plupart des recherches se sont révélées être des imports, environ un million
    d'appels par seconde dans Climax (`InterlockedExchangeAdd`, `D3DXVec4Transform`,
    méthodes D3D9). Ils sont désormais dispatchés avant la recherche dans la table, et
    `x2_lookup` a quitté le profil.
- **Les dernières frames en retard de SSF4** (1-7 sur 120 sur la tablette), avec le
  nouveau `X2_PROF_SLOW=18` :
  - Dans ces frames de 18-42 ms, le thread du jeu attend plus qu'il ne travaille : dans son
    attente active `Sleep(0)` (`f_00743180`), dans Present pour le moteur de rendu, et sur
    une section critique.
  - Son mixeur audio (TIME_CRITICAL) partage les deux cœurs rapides avec les threads du
    jeu et du rendu. L'en écarter (`X2_PRIO=0`) a doublé les frames lentes (146 contre 63,
    93 contre 44 par exécution) : il reste donc.
  - Il ne reste rien de peu coûteux à gagner là.
- **Sauvegardes d'état :** un `EnterCriticalSection` contesté enregistrait sa chaîne
  d'appels à chaque fois. Il ne le fait désormais qu'une fois que des états sont utilisés
  dans une exécution.

## 2026-11-16 : sauvegardes d'état {#2026-11-16-save-states}

- **Méthode** (`savestate.c`, [Architecture](Architecture.md#save-states)) : chaque thread
  invité s'arrête à un point reproductible.
  - Le thread qui présente s'arrête dans Present ; les autres s'arrêtent là où ils
    attendent, une fois qu'il s'est arrêté.
  - Puis la mémoire invitée, les registres des threads et l'état du runtime sont
    sauvegardés ou restaurés.
  - La pile hôte d'un thread (une frame C par fonction invitée) ne peut pas être
    sauvegardée. Un chargement demande donc la même chaîne d'adresses de retour du code
    généré dans chaque thread : le même écran.
  - Les objets hôtes (textures, buffers sonores) appartiennent à la session. Ceux libérés
    après un état sont gardés comme zombies pour qu'un chargement puisse les ressusciter.
- **Trouvé en chemin :**
  - KOF XII crée et libère environ 6 textures par seconde en combat.
  - KOF XIII et Climax ouvrent des fichiers et démarrent des threads de chargement à la
    fin d'un round : fichiers et objets de synchronisation sont donc restaurés par chemin
    et position.
  - Le thread de minuteur multimédia de SSF4 tourne à vide dans une boucle hôte, ce qui
    demandait un point d'arrêt.
  - KOF '98 UM présente à l'intérieur d'une section critique et a besoin du tick de son
    thread de minuteur pour la frame. Le thread qui présente s'arrête donc en premier, et
    peut détenir des sections ; les threads bloqués sur une section comptent comme
    arrêtés.
- **Résultat :** dans des combats scriptés, sauvegardes et chargements fonctionnent dans
  les huit jeux :
  - les états font de 55 Mo (KOF '98 UM) à 540 Mo (BlazBlue CT) ;
  - la sauvegarde prend 50-250 ms et le chargement 30-300 ms ;
  - le chemin `retro_serialize` de RetroArch a été vérifié avec `retro_host --state`.

## 2026-11-16 : KOF XIII démarre en anglais {#2026-11-16-kof-xiii-starts-in-english}

- **Trouvé :** la langue est un réglage de l'exploitant que les scripts Lua lisent via
  `OwnerSettingLanguage` (`0x49afa0`) : une variable statique à `0x77503c` fixée par la
  routine des valeurs par défaut `0x43faf0` (0 japonais, 1 English(US)) avant que les
  réglages sauvegardés ne soient lus par-dessus.
- **Correction :** un patch d'octets dans le lifter transforme l'écriture de zéro de la
  valeur par défaut en `mov [0x77503c], ecx` (1) ; l'écriture de zéro voisine qu'il
  remplace écrivait du BSS que rien ne touche plus tôt. Un démarrage neuf (sans `sv/`)
  affiche LANGUAGE: ENGLISH dans le menu de test et « INSERT COIN » en mode attract, là où
  la compilation non patchée affichait « 0 CREDIT(S) ». Le motif ne correspond qu'à XIII
  (ni Climax ni XII).

## 2026-11-16 : le launcher est l'application Android ; packs de jeux {#2026-11-16-the-launcher-is-the-android-app-game-packs}

- **Quoi :** l'application Android est le launcher compilé avec Tauri
  (`launcher/src-tauri/gen/android`, paquet `com.typex2.recomp`, compilations de debug
  `.dev`). L'activité de SDL lance les jeux dans un processus `:game` avec `libmain.so` et
  `libSDL3.so` issus de la nouvelle cible `x2app`, sans jeu. L'application ne contient
  aucun code de jeu : `libmain` charge `files/packs/x2-<size>-<entry>.so`, nommé d'après
  l'identité PE du jeu, compilé par la cible `packs` (l'export « Paquets de jeu pour l’app
  Android » du launcher) et poussé par Envoyer sur l'appareil dans `TypeX2/packs` sur le
  stockage partagé (pas `Android/data/<app>` : un dossier qu'adb y crée avant le premier
  démarrage de l'application est illisible pour elle, et les gestionnaires de fichiers ne
  peuvent pas l'ouvrir), que l'application déplace dans son stockage privé. L'ancien APK
  tout-en-un (empaquetage `tools/android`, un écran de réglages en Java essayé le même jour)
  a disparu.
- **Sur Android** (`android.rs`) : la bibliothèque est le `ROMs/arcade` d'ES-DE (les lignes
  `x2.env` existantes deviennent les réglages), Jouer écrit `x2.env` et démarre l'activité
  du jeu via JNI, Exporter et Outils sont masqués, et la fenêtre est immersive avec notre
  icône sur l'écran de démarrage.
- **La faisabilité d'abord :** une bibliothèque de jeu chargée par dlopen depuis le dossier
  des fichiers de l'application (inscriptible, pas l'APK) fait tourner KOF XII à 60 fps
  sur Android 16.
- **Testé sur la tablette :** les huit jeux trouvés ; KOF XII lancé depuis l'application et
  depuis un intent à la manière d'ES-DE ; son `x2.env` réécrit à l'identique.
- **Les jeux non pris en charge** sont listés par nom de dossier (identifiants
  `other-<size>-<entry>`), sur les deux plateformes.

## 2026-11-16 : réveils ciblés ; KOF XIII Climax est limité par le stage sur Android {#2026-11-16-targeted-wakeups-kof-xiii-climax-is-stage-bound-on-android}

- **Trouvé :** dans un combat de Climax sur la tablette, `X2_PROF` montrait ses 13 threads
  de jobs dans `wait_many` à ~60 % d'un cœur chacun : chaque attente partageait une même
  variable de condition, chaque SetEvent / ReleaseSemaphore réveillait donc tous les
  threads en attente pour qu'ils revérifient et se rendorment.
- **Correction :** un thread bloqué attend sur sa propre variable de condition, listée
  avec ses handles ; un changement ne réveille que les threads qui attendent cet objet
  (`X2_WAKE_ALL=1` restaure l'ancien comportement pour les comparaisons). Aucun jeu n'a
  régressé : BlazBlue CS 15,2, CT 14,9, KOF '98 UM 14,3, KOF XII 17,2, KOF XIII 14,4,
  KOF MI 14,6 frames en retard sur 120 en combat.
- **Climax n'est pas corrigé par cela.** Une première comparaison (46-74 frames en retard
  sur 120 avant, 13-17 après) opposait un stage lourd au stage vert, léger. Climax choisit
  ses stages au hasard ; identifiés par capture d'écran : le stage vert tient 60 fps
  (13,8-14,5 en retard sur 120) ; les stages du temple, de la rue, de la cage et du temple
  japonais tournent à environ 50 (39-62 en retard, thread du jeu 16,5-18,2 ms) avec l'un
  ou l'autre type de réveil (temple : 61,8 en broadcast, 59,1 en ciblé). Les notes de la
  0.1.1 affirmaient le contraire et ont été corrigées.
- **SSF4** varie aussi selon le stage (thread du jeu 14-15,5 ms) : 15-28 frames en retard
  sur 120, à peu près pareil avec l'un ou l'autre type de réveil.
- **Leçon :** les jeux qui choisissent leurs stages au hasard demandent d'identifier le
  stage (capture d'écran) avant de comparer deux exécutions.

## 2026-11-15 : l'horloge de l'invité avance d'une frame par Present {#2026-11-15-the-guests-clock-advances-a-frame-per-present}

- **Trouvé dans de vrais combats sur la tablette** (scriptés jusqu'au combat et vérifiés
  par captures d'écran) : BlazBlue CS avait 21-41 frames en retard sur 120, CT 31-40, bien
  que la sortie soit en moyenne à 60 fps. Les frames du thread du jeu restaient à
  16,7-17,9 ms même dans les menus : comme SSF4 et KOF MI, les BlazBlue attendent
  activement sur leur propre minuteur jusqu'à ce que 1/60 s se soit écoulé depuis leur
  dernière frame, et ce limiteur entrait en battement avec la cadence du runtime
  (l'horloge du frontend libretro, ou les 60 Hz du player lui-même) : chaque fois que
  l'attente se terminait juste après un tick, la frame le manquait.
- **Correction, pour chaque jeu :** les horloges de l'invité (QueryPerformanceCounter,
  timeGetTime, GetTickCount) avancent d'au moins 1/60 s d'un Present au suivant. Quand
  Present revient, l'équivalent d'une frame s'est déjà écoulé pour le jeu, son attente se
  termine aussitôt, et le runtime seul fixe la cadence. Sur la durée, l'horloge reste à
  vitesse réelle (le minuteur de round de SSF4 descend de 5 s toutes les 300 frames).
  `X2_FRAME_CLOCK=0` le désactive.
- **Mesuré en combat après cela :** BlazBlue CS 13-18 frames en retard sur 120, CT 15,
  KOF MI 14,6, KOF '98 UM 13-23, SSF4 14-16, le niveau de la gigue propre à RetroArch ;
  les frames du thread du jeu des BlazBlue sont passées de 16,7-17,9 ms (attente active) à
  10-14 ms (travail).
- **Scripts :** KOF MI demande trois personnages avec leurs couleurs et l'ordre (A, B, C)
  pour atteindre un combat ; les appuis de BlazBlue CS atterrissent sur son panneau de
  configuration des boutons, et le minuteur de sélection choisit à sa place.

## 2026-11-15 : problèmes connus : polices et début de combat de BlazBlue CT {#2026-11-15-known-issues-fonts-and-blazblue-cts-fight-start}

- **Le compteur de crédits de KOF XII (macOS) :** les compteurs sont disposés pour les
  chiffres de FOT-Matisse ; ceux de Hiragino Sans W8 (0,77 em) poussaient le deuxième
  chiffre du compteur de gauche dehors. Les polices ultra-grasses correspondent désormais
  à W7 (0,74 em).
- **Texte gras sur Android :** les polices grasses n'étaient épaissies que sous forme de
  bitmaps, et KOF XII demande des contours (`GGO_NATIVE`) : son texte épais sortait donc
  en graisse normale. Les contours s'épaississent désormais comme le fait
  `FT_Outline_Embolden` de FreeType. Vérifié sur macOS avec le backend stb et Hiragino W3,
  puis sur la tablette. (La note accusait KOF XIII, qui ne dessine aucun texte GDI.)
- **Le début de combat de BlazBlue CT, mesuré sur la tablette** avec la ventilation des
  rejeux lents de `X2_PACELOG` et `X2_PROF` :
  - `vkAllocateMemory` prenait ~25 ms par bloc de 64 Mo, cinq blocs en un rejeu (128 des
    140 ms de création de textures). L'enregistreur annonce désormais les textures à
    mesure que le jeu les crée (`gfx_tex_create_hook`), et un thread alloue leurs blocs
    pendant que le jeu charge encore.
  - Les envois en file (différés) copiaient leurs données, plus de 100 Mo, dans de
    nouvelles allocations ; ils pointent désormais dans leur frame, maintenue en vie par
    `Frame.refs` comme en GL.
  - Côté jeu, ~230 ms partaient dans l'agrandissement du command buffer de la frame : avec
    le tas de l'instance, un grand `realloc` copiait. Il utilise désormais `mremap`, et les
    grands command buffers sont gardés pour le chargement suivant (`MADV_FREE` au-delà de
    64 Mo). Les ouvertures de fichiers ne font plus d'abord un `access()` (un aller-retour
    FUSE sur le stockage partagé d'Android).
  - Résultat : la pire frame du moteur de rendu au début du combat est passée de
    226-252 ms à 31-92 ms. La frame de chargement du jeu prend 0,3-0,6 s selon le stage,
    désormais surtout du travail propre au jeu.
- **Reset de RetroArch (Vulkan) :** le jeu redémarre dans une nouvelle instance, comme lors
  d'un changement de jeu. RetroArch garde son device pendant un reset : l'instance en cours
  détruit donc ses objets et libère leur mémoire (`gfx_vk_release`), la nouvelle reprend
  le contexte (`retro_x2_takeover`) et l'ancienne lui transmet les callbacks de contexte de
  RetroArch. Testé sur la tablette : KOF XII réinitialisé deux fois, puis SSF4 une fois ;
  la mémoire reste stable et la fermeture la rend. OpenGL indique toujours que Reset n'est
  pas pris en charge.
- **KOF MI sur Android :** une exécution scriptée (`X2_INPUT`, jusqu'à la scène d'avant
  combat : elle ne choisit pas trois personnages et leur ordre) tournait à 57-60 fps avec
  un tiers des frames en retard : la boucle principale se cadençait sur `timeGetTime` face
  à l'horloge de l'affichage. Un patch d'octets exécute une frame par passage ; les frames
  en retard sont passées de 25-51 à 12-17 sur 120. `mmioOpenA` lit désormais depuis la
  mémoire (le jeu ouvre un WAV par son joué ; chaque ouverture est un aller-retour FUSE).
  L'application autonome de KOF '98 UM a fait tourner un combat scripté à 60 fps. Un
  script complet de KOF MI (trois personnages avec leurs couleurs, l'ordre avec A B C) a
  ensuite atteint de vrais combats : 59,5-60,5 fps, 13-17 frames en retard sur 120 ;
  chargements de ~1 s au début du combat et de 0,3-0,5 s par membre suivant de l'équipe,
  surtout du fait du jeu lui-même.
- **Reste (corrigé le 2026-11-16) :** un anneau d'envoi plein attendait le GPU (76-88 ms
  une fois, vers la sélection des personnages) ; déborder dans un second buffer
  intermédiaire l'éviterait.

## 2026-11-15 : RetroArch change de jeu sans redémarrer {#2026-11-15-retroarch-switches-games-without-a-restart}

Fermer un jeu dans RetroArch et en charger un autre était refusé auparavant
(« redémarrez RetroArch ») : les threads invités ne peuvent pas être arrêtés et l'état du
runtime est global, un deuxième jeu ne pouvait donc pas démarrer dans la même instance de
la bibliothèque.

- **Une instance par jeu :** le core chargé par RetroArch lance le premier jeu ; chaque
  jeu suivant tourne dans une nouvelle instance du même fichier (`android_dlopen_ext` avec
  `ANDROID_DLEXT_FORCE_LOAD` sur Android, une copie temporaire ailleurs), avec ses propres
  variables globales. Les points d'entrée `retro_*` lui transmettent les appels.
  L'environnement est restauré avant chaque jeu, pour que le `x2.env` d'un jeu ne se
  reporte pas sur le suivant.
- **Ce que rend un jeu fermé :** son espace invité de 4 Gio est remappé inaccessible
  (pages libérées), et sur les plateformes ELF ses grands blocs de tas aussi : le core est
  lié avec `--wrap=malloc,...` (`runtime/src/heap.c`), les blocs de 256 Kio ou plus sont
  mappés un par un et libérés au déchargement. Les threads garés qui se réveillent plus
  tard provoquent une faute sur la mémoire libérée et restent garés (les threads démarrés
  avec `x2_spawn` sont distingués de ceux du frontend).
- **Mesuré sur la tablette** (KOF XII, BlazBlue CT, SSF4, KOF XII, BlazBlue CT, SSF4 en une
  session) : 67-80 Mo libérés par jeu, 4-19 Mo de petits blocs restent ; RetroArch était à
  320 Mo après le sixième jeu, contre 750-1100 Mo pendant qu'un jeu tourne.
- **Lancé par ES-DE**, RetroArch termine son processus quand le jeu se ferme (et avec
  `quit_on_close_content`) : ce chemin repartait donc toujours de zéro.
- **Tests :** `retro_host --next <content>` ferme et rouvre le core entre les contenus
  comme le fait RetroArch.

## 2026-11-14 : blocages de shaders à la première partie : lots Metal, cache de l'application Android {#2026-11-14-first-play-shader-stalls-metal-batches-android-app-cache}

Les premières parties sur le Mac se bloquaient jusqu'à 2 s d'affilée : Metal compilait
chaque shader au premier draw qui l'utilisait, et le compilateur d'Apple prend
100-450 ms par shader (macOS met en cache les bibliothèques compilées d'après leur source
exacte, une première partie les compile donc toutes). Mesuré sur 75 s du mode attract de
SSF4 avec un cache vide (`X2_MTL_COLD=1`, `X2_PACELOG=1`) :

| | temps de blocage | blocages ≥ 200 ms |
|---|---|---|
| avant | 39,7 s | 60 |
| surcharges de texture inutilisées supprimées | 19,3 s | 72 (plus courts) |
| lots à la création | 9,2 s, dont 8,4 s dans les 10 premières s | 7, tous au démarrage |

- **Des shaders plus petits :** le prélude MSL embarquait des surcharges
  d'échantillonnage pour chaque type de texture ; les instancier représentait 300 ms d'une
  compilation de 450 ms. `sh_msl_prune` garde celles qu'un shader peut appeler (sortie
  GLSL / Vulkan inchangée ; les 709 shaders des huit jeux passent le compilateur Metal).
- **Lots :** les shaders sont compilés à mesure que le jeu les crée, sur ses écrans de
  chargement, 64 par bibliothèque (chacun dans son propre namespace, les pixel shaders
  aussi avec l'alpha test), sur deux files en arrière-plan. 100 shaders se compilent en
  0,8 s au lieu de 24. Les jeux créent leurs shaders par les mêmes salves à chaque
  exécution, les exécutions suivantes profitent donc du cache de macOS : les blocages au
  démarrage de SSF4 sont passés de 8,3 s à 0,1 s à la deuxième exécution. Un draw qui a
  besoin d'un shader d'un lot ouvert le compile aussitôt.
- **Reste :** les nouveaux pipelines coûtent toujours 5-45 ms chacun (environ 20 quand une
  scène de combat apparaît pour la première fois, 250 ms en tout, même avec le cache de
  macOS).

**Android (Vulkan) :** l'application autonome ne gardait aucun cache de shaders ni de
pipelines : son dossier de cache venait de `HOME`, qu'Android ne définit pas. Elle
utilise désormais le dossier des fichiers de l'application : la deuxième exécution de
SSF4 est passée de 2,1 s de blocages de pipelines en 80 s à 0,1 s (le core RetroArch
avait déjà son cache). Lors d'une première partie, un draw dont le pipeline manque fait
désormais parcourir le reste de sa frame et construire ensemble tous les pipelines
manquants (clés prédites d'après les draws enregistrés : les 65 des premières scènes ont
tous servi). Le pilote du Mali-G57 les compile un par un même sur quatre threads avec
leurs propres caches : une première partie coûte donc encore environ 1,2 s au démarrage
et 0,5 s quand une nouvelle scène apparaît pour la première fois.

## 2026-11-14 : CI, compilations Linux et Windows, releases versionnées {#2026-11-14-ci-linux-and-windows-builds-versioned-releases}

- **CI** (`.github/workflows/ci.yml`) : le recompilateur, les outils, le runtime et
  x2-player se compilent sur Ubuntu 24.04, macOS et Windows (MSYS2 CLANG64) à chaque push ;
  la version doit être la même dans chaque fichier.
- **Versions autonomes Linux et Windows :** Vulkan par défaut (glslang téléchargé comme sur
  Android), GL en solution de repli ; SDL3 compilé depuis la release épinglée là où le
  système n'en a pas.
- **Portage Windows :** l'espace invité avec VirtualAlloc, les fautes via un gestionnaire
  vectorisé, les bibliothèques de jeu avec LoadLibrary contre la bibliothèque d'import de
  x2-player, GL 2+ via des pointeurs (opengl32 n'a que la 1.1), des substituts POSIX
  (`compat_win` : pread/pwrite à une position, fonctions de temps, fnmatch, espace disque),
  mode binaire des fichiers par défaut. Le launcher y télécharge llvm-mingw comme
  compilateur. Compilé en CI ; pas encore lancé avec un jeu.
- **Releases :** `tools/version.sh` garde la version synchronisée ; `CHANGELOG.md` donne à
  chaque release ses notes ; un tag `v*` compile le launcher avec son kit pour les trois
  systèmes (`.github/workflows/release.yml`) et le publie.

## 2026-11-14 : DXT sur le GPU et envois différés (Vulkan) {#2026-11-14-dxt-on-the-gpu-and-lazy-uploads-vulkan}

- **Cause de la pause au début des combats de BlazBlue CT :** le combat charge ~900
  textures, plus de 100 Mo, en une frame. La tablette n'a pas de S3TC : le DXT était donc
  décodé sur le CPU, et la salve débordait l'anneau d'envoi, qui attendait alors le GPU.
- **DXT décodé sur le GPU :** les blocs sont envoyés tels quels et une passe par envoi les
  décode dans le niveau de mip avec les calculs entiers de gfx_dxt_decode : les frames de
  BlazBlue CT et de KOF XIII sont identiques au pixel près au décodage CPU.
- **Envois différés :** les envois vers des textures qu'aucun draw n'a encore lues
  attendent dans une file ; l'attente propre à une texture est levée quand un draw ou un
  blit la lit, et le reste s'écoule à 4 Mo par frame.
- **Résultat :** le pire blocage de rejeu au début du combat est passé de 0,5-0,6 s à
  environ 0,25 s. Toujours une pause, plus petite.
- **Sols qui clignotent (corrigé) :** sur certains stages de BlazBlue CT, une passerelle
  disparaissait une frame sur deux avec Vulkan sur la tablette. Le jeu émettait les mêmes
  draws à chaque frame ; une render pass reprenant une cible que la passe précédente avait
  stockée, sans changement de layout entre les deux, n'avait pas de barrière, et Mali
  chargeait les tuiles avant qu'elles ne soient écrites. Les passes attendent désormais les
  écritures précédentes dans ce cas : sur le stage d'Arakune, un enregistrement est passé
  de 97 clignotements à aucun, et le temps GPU de SSF4 est inchangé.

## 2026-11-14 : fini les saccades de shaders sous Vulkan {#2026-11-14-no-more-shader-hitches-on-vulkan}

- **Cause :** les pipelines sont créés au premier draw qui en a besoin. Avec des caches
  chauds, la part du pilote était rapide, mais lire le SPIR-V de chaque shader depuis son
  propre fichier sur le stockage partagé d'Android coûtait des millisecondes par fichier, et
  les shaders jamais vus sur l'appareil étaient compilés par glslang sur le moment (jusqu'à
  280 ms) : les à-coups sur les nouveaux effets d'impact. SSF4, 150 s de mode attract : 95
  pipelines au-delà de 2 ms, le plus lent à 291 ms.
- **Correction :** le SPIR-V vit dans un seul fichier pack lu au démarrage
  (`vk-spirv.pack`, les anciens fichiers par shader y sont déplacés une fois), et la
  variante commune de chaque shader est compilée quand le jeu le crée, pendant le
  chargement. Même exécution : aucun pipeline au-delà de 2 ms ; la variante de vertex pour
  les entrées entières et les variantes de pixel avec alpha test sont encore créées à la
  première utilisation.
- **SSF4 sous Vulkan :** 10 minutes de combats du mode attract font en moyenne environ
  12 ms de temps GPU par frame sur la Galaxy Tab A11 et tiennent 60 fps ; les stages à
  50-55 fps étaient ceux d'OpenGL.
- **Débogage :** la ligne de statistiques Vulkan compte les nouveaux pipelines et leur
  temps ; tout pipeline au-delà de 2 ms est journalisé avec la répartition de ses shaders.

## 2026-11-13 : Metal est la valeur par défaut sur macOS {#2026-11-13-metal-is-the-default-on-macos}

- **Moteur de rendu par défaut :** l'application autonome rend avec Metal sur macOS ;
  `X2_RENDERER=gl` choisit OpenGL, qui est aussi la solution de repli sans device Metal.
  Les frames de non-régression des huit jeux correspondent à GL (les frames de vidéos et de
  fondus varient d'une exécution à l'autre avec l'un ou l'autre moteur de rendu).
- **Overlays :** Metal dessine aussi le compteur FPS et les commandes tactiles.
- **Boutons tactiles par jeu :** SSF4 en reçoit six (LP MP HP au-dessus de LK MK HK) et les
  A-D de BlazBlue actionnent ses propres boutons (ils actionnaient ceux de KOF, B était donc
  D).
- **Outils sur chaque backend :** `X2_SHADER_DUMP` a rejoint l'enregistreur commun ;
  `X2_GPUTIME=1` indique le temps GPU de Metal par frame.

## 2026-11-13 : Vulkan est la valeur par défaut sur Android ; KOF MI sur la tablette {#2026-11-13-vulkan-is-the-default-on-android-kof-mi-on-the-tablet}

- **Moteur de rendu par défaut :** le core RetroArch et l'application autonome rendent avec
  Vulkan sur Android ; `X2_RENDERER=gl` dans `x2.env` choisit OpenGL ES. L'application se
  replie d'elle-même sur OpenGL sur les appareils sans Vulkan 1.3.
- **Tour complet (RetroArch sur la tablette, GL contre Vulkan) :** chaque jeu tourne à
  60 fps sur les deux sans erreur. Le temps GPU par frame est proche de celui de GL dans les
  jeux légers (BlazBlue CT, KOF XII, XIII Climax, '98 UM) et 18 % plus bas dans les combats
  de SSF4.
- **KOF Maximum Impact Regulation A sur Android :** la vidéo d'ouverture et le mode attract
  tournent à 60 fps dans RetroArch et l'application, sous Vulkan et sous GL. Combats pas
  encore joués.
- **Correction :** les envois CPU vers une render target BGRA (l'overlay vidéo de KOF MI)
  avaient le rouge et le bleu inversés sous Vulkan, où les render targets sont en RGBA8.
- **Overlays sous Vulkan :** les commandes tactiles et le compteur FPS de l'application sont
  aussi dessinés par le present Vulkan (ils étaient réservés à GL) : l'application les garde
  donc avec Vulkan par défaut.

## 2026-11-13 : backend Vulkan sur Android {#2026-11-13-vulkan-backend-on-android}

- **`gfx_vk.c`** (`X2_RENDERER=vulkan`, application autonome Android), développé sur la
  Galaxy Tab A11 (Mali-G57, pilote Vulkan 1.4) :
  - dynamic rendering, push descriptors, état dynamique de profondeur / stencil / culling ;
  - shaders : une sortie GLSL Vulkan des deux traducteurs, compilée en SPIR-V sur
    l'appareil par glslang ;
  - les effacements d'une cible entière deviennent des load ops ; les passes sans test de
    profondeur ne touchent pas au depth buffer ; les barrières nomment les étages exacts.
- **Exactitude :** les frames de KOF '98 UM sont identiques au pixel près à GL sur le Mac ;
  celles de KOF XIII à GL sur la tablette. SSF4, KOF XII et BlazBlue CT correspondent à GL
  au timing près (fondus, animation).
- **Dans RetroArch :** le core négocie son device Vulkan avec RetroArch (les
  fonctionnalités dont le backend a besoin) et lui remet chaque frame avec `set_image` ;
  `X2_RENDERER=vulkan` dans le `x2.env` du jeu le choisit. SSF4 tourne à 59-60 fps sauf
  dans quelques scènes de combat (GPU 16,6 ms contre 13 ms pour GL) ; KOF '98 UM 60 fps.
- **Vitesse (SSF4 sur la tablette, RetroArch) :** les passes se chevauchent désormais (une
  texture échantillonnée ne retient que les pixel shaders), les render targets sont en
  RGBA8 comme celles de GL. Combats : 10,5 ms de temps GPU par frame contre 13 ms pour GL
  (l'intro 10 contre 11,6), 60 fps tout du long. `X2_GPUTIME=2` donne aussi le temps GPU par
  render target sous Vulkan.
- **Caches :** le SPIR-V compilé et le cache de pipelines sont gardés dans le dossier du
  cache de shaders (avec les binaires de programmes de GL). Compiler pendant la vidéo
  d'ouverture de BlazBlue CS privait son décodeur de temps CPU (frames pixelisées à la
  première exécution).
- **Comparaison équitable :** les combats ont des stages aléatoires, GL et Vulkan sont donc
  comparés sur des exécutions dont les séquences de scènes correspondent : combats 10,4 ms
  contre 12,7 (18 % de temps GPU en moins), l'intro 10,2 contre 11,4 ; scènes d'interface
  légères 2,0 contre 1,66.

## 2026-11-13 : backend Metal {#2026-11-13-metal-backend}

- **Shaders en Metal Shading Language :** les deux traducteurs de shaders D3D écrivent aussi
  du MSL. Les 705 shaders que créent les huit jeux lors des exécutions de non-régression se
  compilent avec le compilateur Metal, avertissements compris ; la sortie GLSL est
  identique à l'octet près à celle d'avant.
- **Séparation du moteur de rendu :** l'enregistrement (`gfx_record.c`) est séparé du rejeu
  GL, pour que d'autres backends rejouent les mêmes frames.
- **`gfx_metal.m`** (`X2_RENDERER=metal`, version autonome macOS) : chaque frame de
  non-régression déterministe des huit jeux est identique au pixel près à GL. Les frames qui
  diffèrent sont des vidéos et des animations capturées à des moments différents.
- **Ensuite :** Metal par défaut sur macOS après plus de tests en jeu, puis le backend
  Vulkan pour Android, Windows et Linux.

## 2026-11-13 : le launcher {#2026-11-13-the-launcher}

- **Application pour ordinateur** (`launcher/`, Tauri) :
  - une bibliothèque de dossiers de jeux, reconnus à leurs exécutables ;
  - des réglages par jeu ;
  - Jouer / Arrêter avec la sortie du jeu dans un journal.
- **Compilations sur l'ordinateur de l'utilisateur :**
  - les jeux sont recompilés en une bibliothèque que charge `x2-player` ;
  - les cores RetroArch et l'application Android sont exportés via la compilation CMake.
- **Outils de compilation téléchargés à la demande** (clang, CMake, Ninja, le NDK Android)
  dans le dossier du launcher, vérifiés avec leurs sommes de contrôle publiées. Le clang
  téléchargé n'a besoin d'aucun SDK de l'OS (`runtime/include/sdkless/`).
- **Vérifié sur macOS :** une compilation de la bibliothèque de KOF '98 UM, identique au
  pixel près à la compilation CMake, et un export du core Android avec uniquement des outils
  téléchargés.

## 2026-11-13 : KOF Maximum Impact Regulation A jouable {#2026-11-13-kof-maximum-impact-regulation-a-playable}

- **Couche Direct3D 8** par-dessus l'implémentation D3D9 (vertex shaders à jetons de
  déclaration, états des samplers via les états des étages de texture, state blocks).
- **Overlay DirectDraw YUY2** pour la vidéo d'ouverture (`hle/ddraw.c`).
- **Recompilateur :** les sections de code supplémentaires sont découvertes ; instructions
  MMX / SSE2 de saturation, de moyenne, de multiplication-addition et de compactage ;
  `pushf` / `popf` 16 bits.
- **Runtime :** chemins relatifs à un lecteur ; les surfaces libérées sont désallouées.

## 2026-11-13 : KOF Maximum Impact Regulation A commencé {#2026-11-13-kof-maximum-impact-regulation-a-started}

- **Le runtime C en DLL :** les 93 imports de `MSVCR80.dll` implémentés
  (`hle/msvcrt.c`). Le loader lie les imports de données comme `_acmdln`.
- **Autres éléments Windows :** E/S de fichiers `mmio*` pour ses WAV (`hle/mmio.c`), stubs
  de fenêtre / GDI / `lstr*`, `D3DXCreateTextureFromFileA`.
- **État :** le jeu démarre ses threads, ouvre le JVS et crée sa fenêtre, puis a besoin de
  Direct3D 8, son moteur de rendu. Cette couche est la suivante.

## 2026-11-13 : KOF '98 Ultimate Match, le premier jeu Type X {#2026-11-13-kof-98-ultimate-match-the-first-type-x-game}

- **Tourne sur macOS :** mode attract, sélection des équipes et combats avec les stages
  complets et le son.
- **Pipeline fixe :** shaders vs_2_0 / ps_2_0 générés pour les draws `SetFVF` et les états
  des étages de texture (`gfx/ffp.c`). Les draws avec un vertex shader mais sans pixel
  shader, ignorés auparavant, s'affichent désormais aussi.
- **Les vertices pré-transformés (XYZRHW)** contournent le vertex shader lié, comme dans
  D3D9.
- **Threads et synchronisation :** les piles des threads sont libérées à la fin d'un
  thread, et `PulseEvent` libère les threads qui attendent à ce moment-là.
- **Exécutable :** trouvé sous le nom `game.exe` ou `launcher.exe`. Le recadrage 16:9 ne
  s'applique qu'à KOF XIII Climax, les vrais jeux 4:3 gardent donc leur image complète.
- **Sur la tablette :** KOF '98 UM à 60 fps dans RetroArch, cinq minutes sans blocage. Il a
  fallu des threads de minuteur réutilisables : les minuteurs à usage unique épuisaient la
  table des handles. La correction du plantage de BlazBlue CT est confirmée sur trois
  combats scriptés complets ; ses pauses de chargement sont désormais de 0,3-0,5 s.

## 2026-11-13 : BlazBlue CT sur Android {#2026-11-13-blazblue-ct-on-android}

- **Sur la tablette :** 60 fps en mode attract et en combat dans RetroArch. Des pauses de
  chargement de 0,3-0,7 s à la sélection des personnages et au début des combats
  subsistent.
- **Décodeur de sprites :** le décompresseur RLE de sprites propre à CT est devenu une
  native ; identique au pixel près.
- **Effets :** les paramètres de texture D3DX commencent à NULL. CT dessinait avant d'en
  définir un, ce qui plantait sur la tablette au début des combats. La correction doit
  encore être vérifiée sur la tablette.
- **Documentation :** cet ensemble de documentation, avec l'état de toutes les
  ludothèques Type X et Type X2.

## 2026-11-08 : BlazBlue Calamity Trigger {#2026-11-08-blazblue-calamity-trigger}

- **Tourne sur macOS :** mode attract, sélection des personnages et combats.
- **Recompilateur :** importateurs de flags pour les vérifications `/RTC` de MSVC ; la
  découverte ne boucle plus sur les trous rejetés.
- **Carte d'E/S :** le JVS répond à la poignée de main du contrôleur de carte d'E/S de CT.
- **Threads :** un thread qui se suspend lui-même se bloque désormais.

## 2026-11-08 : BlazBlue Continuum Shift {#2026-11-08-blazblue-continuum-shift}

- **Graphismes :**
  - effets D3DX compilés (analyseur fx_2_0, VM de preshaders, `ID3DXEffect`) ;
  - shaders ps_1_x ;
  - `StretchRect` sous forme de blit GPU.
- **Vidéo d'ouverture :** via le filtre de rendu DirectShow du jeu lui-même.
- **Commandes :** dispositions à 8 boutons par jeu et entrées scriptées pour le joueur 2.
- **Android :** native RLE des sprites, envois avec permutation BGRA et `UpdateTexture`
  depuis la source : la pire pause est passée de ~430 à ~230 ms. Quitter se fait
  proprement.
- **Mise en place du projet :** configuration du lint (`.clang-format`, `.clang-tidy`,
  `tools/lint.sh`), `CLAUDE.md` / `AGENTS.md`.

## 2026-11-07 : Super Street Fighter IV Arcade Edition {#2026-11-07-super-street-fighter-iv-arcade-edition}

- **Ce dont SSF4 avait besoin :** l'assembleur de shaders D3D9, les render targets
  multiples, des stubs Winsock et un patch du limiteur de frames.
- **Accélérations sur Android :**
  - une frame en vol ;
  - des variantes de shaders avec alpha test ;
  - des pixel shaders en fp16 ;
  - du RGB565 pour le DXT1 ;
  - les priorités des threads.
- **Switches de profilage :** `X2_PROF`, `X2_CSPROF`, `X2_GPUTIME`, `X2_AB`.

## 2026-11-06 : core RetroArch, Android, KOF XIII Climax {#2026-11-06-retroarch-core-android-kof-xiii-climax}

- **Core RetroArch :** un core libretro contenant tous les jeux, un chemin de démarrage
  commun, et le frontend de test `retro_host`.
- **Android :** le backend de polices stb_truetype, un overlay tactile et l'intégration à
  ES-DE.
- **Climax :**
  - flags transmis hors des helpers x87 du CRT MSVC (`sin` corrigé) ;
  - backbuffer 2× avec un recadrage 16:9.
- **Commandes :**
  - numérotation des boutons de KOF vérifiée dans le test d'E/S ;
  - disposition de manette compatible FBNeo ;
  - maintenir Select pour le menu de test.
- **Pauses de chargement :**
  - envois de textures différés ;
  - natives pour zlib et une boucle de remplissage d'octets.

## 2026-11-05 : première release {#2026-11-05-first-release}

- **Recompilateur :** la découverte et le lifter x86 → C.
- **Runtime :**
  - Win32, D3D9 et DirectSound ;
  - les vidéos DirectShow via FFmpeg ;
  - la carte JVS ;
  - le moteur de rendu GL.
- **Jeux :** KOF XII fait tourner le mode attract et le jeu à 60 fps sur macOS ; KOF XIII
  Climax en cours de démarrage.
