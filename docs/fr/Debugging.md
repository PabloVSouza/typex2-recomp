<!-- translated from docs/Debugging.md at bcb3efa -->

# Débogage

> **Traduction à la date du 2026-12-20.** Cette page n'est peut-être pas à jour : la [page en anglais](../Debugging.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

Les switches `X2_*` sont à la [fin de cette page](#switches) ; avant eux, les
méthodes qui ont permis de trouver de vrais bugs.

## Plantages et comportements incorrects {#crashes-and-wrong-behaviour}

| Symptôme | Où regarder |
|---|---|
| « unimplemented import DLL!Name » | Implémentez-la dans la table `hle/*.c` correspondante (`-vv` les liste toutes au chargement). |
| « jump to unknown guest address » | Du code atteint uniquement via une table que la découverte a manquée. Trouvez qui stocke l'adresse, apprenez le motif à `discover.rs`, ou passez `--entry 0xADDR`. |
| Pile déséquilibrée / mauvaise convention d'appel | Instrumentez le C généré avec des vérifications d'esp autour de chaque appel. |
| Les textures procédurales deviennent des grilles 0/255 | Une fonction appelée dont l'appelant lit les flags a été manquée par `analyze_flag_exports` (helpers x87 du CRT MSVC). |
| « the game called DebugBreak » | Souvent une vérification `/RTC` de MSVC qui échoue (`_RTC_CheckEsp`, `failwithmessage`). Regardez ce que compare la vérification avant d'accuser le HLE. |
| « guest memory fault at guest address 0000000x » | Un pointeur invité qui est en fait un index ou un handle. Le gestionnaire de fautes affiche la backtrace hôte ; symbolisez-la. Sur Android, utilisez le fichier `.sym` non strippé et l'adresse de base déduite de la frame de `on_fault`. |
| I/O ERROR / aucune entrée | Suivez le thread d'E/S du jeu lui-même : ce qu'il écrit, ce qu'il attend, ce qu'accepte son analyseur de réponses. |
| Spinlocks bloqués sur ARM uniquement | Hypothèses sur l'ordre mémoire x86 ; voir `X2_TSO`. |
| Un thread worker ne se réveille jamais (pas de son, un chargement bloqué) | Prenez des backtraces invitées (`X2_BT=<secs>`) et retrouvez l'import dans lequel il attend (`table.c`). Les poignées de main suspension de soi / reprise et les minuteurs `PulseEvent` demandent la sémantique exacte de Windows. |
| « cannot allocate guest stack » au bout d'un moment | Des threads sont créés et jamais récupérés (les minuteurs `timeSetEvent` à usage unique sont des threads). Les piles sont libérées à la fin d'un thread ; cherchez d'autres allocations par thread. |
| Fautes « at 0x0 » dans un thread Java sur Android | Les vérifications implicites de null d'ART, pas les nôtres. Le gestionnaire ne signale que les fautes dans notre module ou sur des threads invités. |

## Graphismes {#graphics}

- **Écran noir alors que des draws ont lieu.** Utilisez `X2_DRAWLOG=<frame>`
  et cherchez un corps de vertex shader vide. Vérifiez le pixel de la cible
  après chaque draw, et si le jeu copie sa scène avec `StretchRect`.
- **Inspecter les shaders et les textures.** `X2_SHADERLOG=<id>` affiche un
  shader traduit, `X2_DUMPTEX=<id>` extrait une texture, et F9 journalise
  chaque draw de la frame suivante.
- **Effets compilés.** `build/tools/fxdump [-v] game.exe` liste chaque effet
  D3DX embarqué : paramètres, passes, états, tables de constantes et
  preshaders.
- **Parcourir le bytecode des shaders.** Le bytecode peut contenir des
  commentaires avec leur propre jeton END (preshaders) : sautez donc
  toujours les commentaires.
- **Géométrie mal placée ou absente.** Journalisez quelques vertices du draw
  (position, couleur, coordonnées de texture) et les constantes que lit le
  vertex shader. Des positions comme -0.5, 15.5, 31.5 sont des coordonnées
  écran pré-transformées de D3D9, qui contournent le vertex shader.
- **Ce que contient vraiment une texture.** `X2_DUMPTEX=<id>@<frame>`
  l'extrait, et `X2_UPLOADLOG=1` liste chaque envoi avec son rectangle.

## Recompilateur {#recompiler}

- **Tests du lifter.** Vérifiez les modifications du lifter avec
  `tools/lifttest`, qui compare avec Unicorn.
- **Tout régénérer.** Après toute modification du recompilateur, régénérez
  chaque jeu, puis comparez des écrans déterministes pixel par pixel.
- **Natives.** Un remplacement natif doit donner des captures d'écran
  identiques au pixel près à l'original lifté.

## Performances {#performance}

Voir [Android et RetroArch](Android-and-RetroArch.md#measuring). Les routines
invitées très sollicitées apparaissent comme `f_xxxxxxxx` dans la sortie de
`X2_PROF`. L'attente active du limiteur de frames du jeu peut ressembler à du
travail : elle apparaît comme du temps dans `x2_time_ns` appelé depuis une
boucle QueryPerformanceCounter.

## Pièges des outils {#tooling-pitfalls}

- **`perl -0pi`.** Avec `|` ou `.` dans le motif, il a inséré du texte en haut
  de fichiers. Utilisez un éditeur, ou `sed` sur des lignes isolées, et
  vérifiez `git diff`.
- **Ne redirigez jamais `x2recomp` vers `head`.** SIGPIPE l'arrête à
  mi-chemin et laisse un `gen/` cassé.
- **Chercher dans de gros journaux.** Le `grep` du shell interactif peut
  n'afficher silencieusement rien sur de gros journaux contenant des octets
  binaires ; utilisez `/usr/bin/grep -a`.
- **Comparer des captures d'écran entre compilations.** Les frames du mode
  attract avec des vidéos ou des fondus minutés varient d'une exécution à
  l'autre. Faites d'abord deux exécutions de la même compilation, et ne
  comparez que les frames identiques entre elles.

## Switches {#switches}

Variables d'environnement, lues une fois au démarrage. Sur Android, mettez-les
dans le `x2.env` du dossier du jeu (un `KEY=VALUE` par ligne) ; les journaux
vont dans logcat avec le tag `x2`. Le core RetroArch prend `X2_RENDERER`,
`X2_BB_SCALE`, `X2_HD`, `X2_FPS`, `X2_PAD`, `X2_TOUCH`, `X2_TOUCH_BUTTONS` et
`X2_LOG` dans ses Core Options au lieu de `x2.env`.

| Variable | Effet |
|---|---|
| `X2_LOG=0..3` | niveau de journalisation (comme -v/-vv/-vvv) |
| `X2_ACP=932` / `1252` | la page de code ANSI que voient les jeux : 932 (Shift-JIS, comme sur le Windows japonais des bornes) pour KOF 2002 UM et Gouketsuji, 1252 (Latin-1) pour les autres (`cp932.c`) |
| `X2_SHOT=f1,f2,...` `X2_SHOT_PATH=x.png` `X2_SHOT_EXIT=1` | enregistre des frames en PNG |
| `X2_SHOT_WINDOW=1` | les captures d'écran capturent la fenêtre (avec les overlays ; GL uniquement) |
| `X2_STATE_AT=s600,l900,...` | sauvegarde (`s`) ou charge (`l`) un état quand le compteur de frames atteint chaque nombre (player) |
| `X2_STATE_PATH=file` | le fichier d'état du player (par défaut : `states/<game>.state` dans son dossier de données) |
| `X2_FPS=1` | démarre avec l'overlay FPS activé |
| `X2_FRAME_CLOCK=0` | les horloges de l'invité (QueryPerformanceCounter, timeGetTime, GetTickCount) en temps réel pur ; par défaut, elles avancent d'au moins 1/60 s d'un Present au suivant, pour que les limiteurs de frames des jeux n'entrent pas en battement avec la cadence du runtime |
| `X2_WAKE_ALL=1` | chaque changement d'un objet attendable (SetEvent, ReleaseSemaphore, ...) réveille tous les threads en attente, comme avant les réveils ciblés (comparaisons A/B) |
| `X2_RING_SPILL=0` | Vulkan : un anneau d'envoi plein attend le GPU (comme avant) au lieu de continuer dans un nouvel anneau |
| `X2_HEAP_MID=0` | core libretro (ELF) : blocs de 4-256 Ko pris à l'allocateur du système au lieu des chunks par classe de taille libérables de l'instance (A/B) |
| `X2_TOUCH=0/1` | pavé tactile à l'écran désactivé / activé |
| `X2_TOUCH_BUTTONS=neogeo` / `1=a,2=c,5=b,6=d` | boutons du pavé tactile : non défini, la disposition du jeu ; `neogeo` A B C D sur une ligne (pas SSF4) ; ou les emplacements 1-4 (rangée du haut) et 5-8 (du bas), chacun appuyant sur des touches comme dans `X2_PAD` |
| `X2_PAD=south=b,east=ab,...` | boutons de la manette (south east west north l1 r1 l2 r2 l3 r3 back start misc p1-p4, et b0-b31 sur une manette que SDL ne connaît pas) → boutons de la borne (n'importe lesquels de a-f = A-F de KOF, 1-6 = SHOT1-6 de la borne, t test, v service, k pièce (maintenu : test), s Start, `-` pour aucun ; chaque jeu a une valeur par défaut, et partout back = k et start = s) ; voir `runtime/src/padmap.h` et [Commandes](Controls.md#cabinets-and-arcade-encoders) |
| `X2_PLAYER1=<name>` / `X2_PLAYER2=<name>` | la manette qu'utilise chaque joueur, par nom (casse ignorée, l'un des noms contenant l'autre ; `x2-player --list-pads` les liste), ou `keyboard` pour aucune ; non défini, ou non connectée : la 1re / 2e connectée. Player SDL uniquement (RetroArch attribue lui-même les manettes aux ports) |
| `X2_PAD2=...` | la disposition du joueur 2 (deuxième manette, touches clavier du joueur 2), même syntaxe que `X2_PAD`, par-dessus la valeur par défaut du jeu ; non défini : le joueur 2 utilise `X2_PAD` |
| `X2_KEYS=1west=KeyQ,2start=Enter,...` | touches du clavier (player autonome) : `<player 1 or 2><action>=<key>`, actions up down left right start coin et les boutons de manette south east west north l1 r1 l2 r2 l3 r3 (qui appuient alors sur ce que dit `X2_PAD`) ; touches nommées comme dans les navigateurs (KeyboardEvent.code : KeyA, Digit1, ArrowUp, Numpad4, Semicolon), `-` pour aucune ; modifie des entrées isolées des valeurs par défaut de [Contrôles](Controls.md) |
| `X2_PADLOG=1` | journalise chaque changement des boutons de la manette et ce qu'ils actionnent sur la borne : le core RetroArch journalise les directions et les boutons RetroPad que signale le frontend, le player autonome et l'application Android les boutons de manette SDL (south, west, l1, l2 ...) et le nom de la manette (permet de trouver les remappages qui déplacent des boutons ; comparé à `adb shell getevent -lt`, les appuis ou mouvements que le frontend a scindés ou perdus) |
| `X2_INPUT="600:c,606:-,700:s"` | entrées scriptées (c pièce, s start, udlr, a b x y 5 6 = SHOT1-6 de la borne (KOF : A C - B D -), t test, v service, p capture F9 ; majuscules C S U D L R A B X Y = joueur 2) |
| `X2_DRAWLOG=<frame>[-<last>]` | journalise chaque draw de ces frames (GL : aussi `X2_DRAWLOG_VERTS=<n>`, les n premiers vertices de chaque draw en flottants et en hexadécimal ; `X2_DRAWLOG_PX=x,y[,x,y...]`, jusqu'à 4 pixels de la cible signalés après chaque draw, par défaut 640,360, tels que glReadPixels les lit) |
| `X2_SHADERLOG=<id>` / `X2_DUMPTEX=<id>[@frame]` `X2_DUMPDIR=dir` | affiche un shader traduit / extrait une texture (`tex<id>-f<frame>.png`) |
| `X2_SHADER_DUMP=<dir>` | enregistre chaque shader que crée le jeu (`<hash>.vs.tok` / `.ps.tok`) pour `build/tools/shadertest <glsl\|essl\|msl> <dir> <out>`, qui les traduit tous hors ligne (msl : chacun vérifié par le compilateur Metal). Données du jeu : ne les commitez jamais |
| `X2_GLPROF=1` / `X2_UPLOADLOG=1` | temps de rejeu par type de commande / journal des envois de textures et de buffers |
| `X2_PACELOG=1` | cadence des frames (intervalles de réveil, travail invité par frame) toutes les 120 frames ; Vulkan journalise aussi une frame rejouée de plus de 100 ms (`X2_PACELOG=<ms>` : au-delà de ce nombre ; au plus une par seconde) avec son attente de la frame précédente du GPU, son temps par type de commande, les Mo envoyés et les vidages d'anneau ; Metal journalise chaque pipeline qui a pris plus de 2 ms, avec la compilation ou l'attente de shader qu'il contient (Vulkan les journalise toujours) |
| `X2_MTL_EARLY=0` | Metal : compile chaque shader au premier draw qui en a besoin, un par un, au lieu de lots en arrière-plan à mesure que le jeu les crée (la valeur par défaut depuis que des blocages de compilation de shaders allant jusqu'à 2 s ont été mesurés lors des premières parties) |
| `X2_MTL_COLD=1` | Metal : donne aux points d'entrée des shaders de chaque exécution leur propre nom, pour que le cache de shaders de macOS échoue comme lors d'une première partie ; avec `X2_PACELOG=1` (chaque pipeline de plus de 2 ms avec son temps de shader, et un total toutes les 120 frames), cela mesure ce que voit un nouveau joueur |
| `X2_PREBUILD=0` | Vulkan : construit chaque pipeline manquant à son draw, un par un. Par défaut, un draw dont le pipeline manque parcourt le reste de sa frame, prédit les pipelines des autres draws d'après leur état enregistré, et construit les manquants ensemble sur des threads workers (les blocages d'une scène n'en font plus qu'un ; Mali les compile de toute façon un par un) |
| `X2_DXT_GPU=0` / `X2_LAZY_UPLOAD=0` | Vulkan : décode à nouveau les textures DXT sur le CPU (par défaut : sur le GPU, pour les GPU sans S3TC) / envoie chaque texture immédiatement (par défaut : les envois vers des textures qu'aucun draw n'a encore lues attendent, quelques Mo par frame, jusqu'à ce que quelque chose les lise) |
| `X2_DXT_CHECK=1` | Vulkan : relit chaque texture DXT que décode le GPU et la compare avec le décodeur CPU, en journalisant les texels qui diffèrent (« dxt check: ... ») ; lent |
| `X2_GPUTIME=1` / `=2` | temps GPU par frame / par passe de render target (timer queries ; Metal : `=1` uniquement, d'après les temps des command buffers) |
| `X2_AB=<frames>` `X2_AB_TEST=pipeline\|mediump` | alterne une expérience toutes les `<frames>` ; `X2_GPUTIME=1` et `X2_PACELOG=1` rendent alors compte des deux moitiés des mêmes scènes |
| `X2_PROF=<secs>` `X2_PROF_OUT=file` | profileur par échantillonnage des threads du runtime (1 ms) ; les offsets se résolvent avec le `typex2_libretro_android.so.sym` non strippé |
| `X2_PROF_SLOW=<ms>` | avec `X2_PROF` : journalise les adresses les plus sollicitées du thread invité dans chaque frame dont le travail invité a pris au moins `<ms>` (frames longues occasionnelles) |
| `X2_CSPROF=1` | les sections critiques sur lesquelles les threads attendent le plus longtemps, avec ce que faisait leur propriétaire |
| `X2_PIPELINE=0` | libretro : lockstep strict au lieu d'une frame en vol (une frame de latence en moins, des pertes quand invité + rejeu + GPU dépassent une frame) |
| `X2_REPLAY_THREAD=0` | libretro, Vulkan : rejoue les frames du jeu dans `retro_run` au lieu de sur leur propre thread (la valeur par défaut : le rejeu recouvre alors les attentes vidéo et audio de RetroArch) |
| `X2_LIMITER=1` | libretro, Gouketsuji : garde le limiteur de frames du jeu (par défaut le core le désactive : il entre en battement avec l'horloge de RetroArch) |
| `X2_PS_MEDIUMP=0` | GLES : pixel shaders en pleine précision (par défaut fp16) |
| `X2_DXT565=0` | sans S3TC, décode le DXT1 opaque en RGBA8 au lieu de RGB565 |
| `X2_PRIO=0` | ignore le SetThreadPriority du jeu (par défaut : les threads HIGHEST / TIME_CRITICAL obtiennent les cœurs rapides) |
| `X2_WORKERS=little` | garde les autres threads invités sur les petits cœurs |
| CMake `-DX2_ASAN=ON` | AddressSanitizer sur le runtime |
| `X2_BT=<secs>` `X2_PEEK=addr,...` | backtraces invitées périodiques (avec les sections critiques que chaque thread détient ou attend, et le propriétaire de celle attendue) / lectures de mémoire |
| `X2_TRACE_READS=1` | journalise les lectures de fichiers (redirigez les offsets vers `arc locate`) |
| `X2_CALL="addr:args"` (+ `X2_POKE`, `X2_CALL_DELAY`) | appelle une fonction invitée |
| `X2_GIL=1` | sérialise les threads invités |
| `X2_RENDERER=gl` / `metal` / `vulkan` | le moteur de rendu. Linux et Windows : Vulkan par défaut dans le player autonome et dans le core RetroArch (le core prend les fonctions Vulkan de RetroArch, `X2_VK_LOAD`, il se charge donc aussi sur un ordinateur sans pilote Vulkan, où l'option du core Renderer réglée sur OpenGL le garde en GL) ; `gl` choisit OpenGL 3.3. Android : Vulkan par défaut (`gfx/gfx_vk.c`, Vulkan 1.3, shaders compilés en SPIR-V par `gfx/glsl_spv.c` ; l'application, et le core RetroArch via le pilote Vulkan de RetroArch, vers lequel il bascule de lui-même quand le changement de pilote est activé) ; `gl` choisit OpenGL ES (l'application s'y replie aussi sans Vulkan 1.3). macOS : Metal par défaut (`gfx/gfx_metal.m`, application autonome ; GL s'il n'y a pas de device Metal), `gl` pour OpenGL 3.3. Vulkan : `X2_GPUTIME=1` (ms GPU par frame), `X2_PS_MEDIUMP=0`, `X2_DXT565=0` comme en GL. Vulkan et Metal dessinent aussi les overlays FPS et tactile. Metal : les frames de non-régression déterministes correspondent à GL pixel pour pixel. `X2_DRAWLOG`, `X2_DUMPTEX` (BGRA8 / R8), `X2_SHADERLOG` (affiche le MSL) et `X2_UPLOADLOG` fonctionnent avec lui |
| `X2_VK_VALIDATE=1` | Vulkan, player autonome (Windows, Linux, l'application Android) : la couche de validation de Khronos avec la validation de synchronisation, ses messages dans notre journal (« vulkan validation ... » ; chaque identifiant de message au plus 3 fois, 500 en tout). Demande la couche : sur Windows / Linux le [Vulkan SDK](https://vulkan.lunarg.com/sdk/home) ; sur Android l'application de debug avec `libVkLayer_khronos_validation.so` (la release `android-binaries` de Khronos) copiée dans son dossier de données par `run-as` et `settings put global enable_gpu_debug_layers 1`, `gpu_debug_app com.typex2.recomp.dev`, `gpu_debug_layers VK_LAYER_KHRONOS_validation` (supprimez les trois ensuite). Plusieurs fois plus lent |
| `X2_VSYNC=1` / `X2_NOPRESENT=1` | présentation synchronisée sur la vsync / jamais de présentation (exécutions sans affichage, fenêtre cachée ; ajoutez `SDL_AUDIO_DRIVER=dummy` pour le silence) |
| `X2_BB_SCALE=n` | rend le backbuffer à n× (par défaut : le plus grand multiple qui tient dans 1280×1024, donc 2× pour les jeux en 640×480 ; Gouketsuji 1×, car il construit ses sprites à sa propre résolution) |
| `X2_HD=0` / `=1` | les jeux Type X2 dans leur mode SD (640×480) ou HD (1280×720 / 1280×768) ; HD par défaut, sauf Samurai Shodown: Edge of Destiny sur Android (SD). Les jeux déduisent le HD de la première fonction de la liste des fonctionnalités de la carte d'E/S : pour le SD, la carte émulée liste donc d'abord ses entrées de pièces. SSF4 AE, BlazBlue CT et Samurai Shodown EoD composent une image 4:3 en SD ; KOF XII (16:9), BlazBlue CS et Persona 4 Arena (5:3) dessinent leur image panoramique entre des bandes, et les front-ends n'affichent que cette bande (`x2_picture_height`). KOF XIII n'a que du 1280×768, les autres jeux que du 640×480 |
| `X2_ASPECT=stretch` / `4:3` / `16:9` | la forme de l'image dans la fenêtre : étirée pour la remplir, ou une forme fixe ; par défaut, celle de l'image elle-même (les trois moteurs de rendu, `gfx_present_fit` ; pas le core RetroArch, où s'applique le réglage de rapport d'aspect de RetroArch) |
| `X2_DISPLAY_MODE=640x480[@60]` | le plein écran passe l'affichage au mode le plus proche dont il dispose (un CRT à la résolution du jeu) ; par défaut, le mode du bureau |
| `X2_EXCLUSIVE=0` | Windows, OpenGL : le plein écran sans mode d'affichage choisi, en fenêtre sans bordure couvrant l'écran (par défaut : plein écran exclusif au mode du bureau ; les anciens pilotes AMD scintillent avec la fenêtre sans bordure, [#19](https://github.com/PabloVSouza/typex2-recomp/issues/19)) |
| `X2_DISCORD=0` | pas de Rich Presence Discord (player de bureau : par défaut, le jeu et le temps de jeu s'affichent sur le profil d'un joueur qui a l'app Discord de bureau ouverte, par son socket / pipe local ; `discord.c`) ; le launcher l'écrit depuis Réglages → Général. Désactivé aussi avec `X2_NOPRESENT` |
| `X2_FULLSCREEN=1` | x2-player lancé sans `--game-lib` (voir [Launcher](Launcher.md#playing-without-the-launcher)) : démarre en plein écran, comme le fait `-f` ; le launcher l'écrit dans les réglages qu'il garde pour ce cas |
| `X2_DATA=<folder>` | Le dossier de données du launcher, pour le launcher et pour x2-player lancé sans `--game-lib` (le player accepte aussi `--data <folder>`) ; par défaut : portable, choisi ou le dossier de données d'application de l'OS ([Le dossier de données](Launcher.md#the-data-folder)) |
| `X2_SCENE_SCALE=<0.5-1>` | facultatif : rend les render targets et depth buffers propres au jeu (la scène 3D et ses effets) à cette fraction de leur taille, pour moins de travail GPU ; ceux de la taille du backbuffer (HUD, passes plein écran) et les petits gardent la leur. Samurai Shodown EoD en HD sur la tablette de test : `0.75` tient 60 fps (GPU 12,7 ms contre 16,5) |
| `X2_NO_S3TC=1` | décode les textures DXT sur le CPU (par défaut sur les GPU sans S3TC) |
| `X2_FONT=file.ttc` | police pour le texte GDI là où CoreText n'est pas disponible (par défaut : Noto Sans CJK) |
| `X2_AUDIOLOG=1` | niveau de crête audio toutes les 2 s |
| `X2_AUDIO_DUMP=<file.wav>` | écrit tout ce que mixe le jeu (son, vidéos, musique) dans un WAV stéréo en flottants 32 bits ; lisible même quand l'exécution est tuée. Mesurez-le avec `astats` de ffmpeg |
| `X2_SOUNDFONT=<file.sf2>` | la SoundFont General MIDI pour la musique MIDI (DirectMusic : Chaos Breaker) au lieu de celle embarquée dans la compilation du jeu |
| CMake `-DX2_FN_TRACE=ON` / `-DX2_WATCH=ON` + `X2_WATCH=lo-hi` | anneaux d'entrées de fonctions / watchpoints sur les écritures |
| CMake `-DX2_TSO=0/1/2` | ordre mémoire invité sur ARM : aucun / TSO complet / écritures release uniquement (par défaut sur Android) |
| CMake `-DX2_GEN_OPT=n` | niveau d'optimisation du code généré (par défaut 2 sur Android, 1 sur ordinateur) |
