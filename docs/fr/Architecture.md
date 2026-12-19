<!-- translated from docs/Architecture.md at dbe9f70 -->

# Architecture

> **Traduction à la date du 2026-12-18.** Cette page n'est peut-être pas à jour : la [page en anglais](../Architecture.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

```
game.exe ──x2recomp──► games/<id>/gen/*.c ──clang──► x2gen_<id> (objects) ─┬─► x2-<id> (desktop executable)
                                                                           ├─► x2-<size>-<entry>.so (game pack for the Android app)
runtime/ (C): memory, threads, Win32/D3D9/DSound/DirectShow,               └─► typex2_libretro (all games)
              JVS I/O, GL renderer; SDL3 or libretro platform layer
```

## Recompilateur (`recompiler/`, Rust, Capstone) {#recompiler-recompiler-rust-capstone}

1. **Découverte** (`discover.rs`). Une descente récursive depuis le point
   d'entrée, les exports, les pointeurs de code relogés et des motifs de
   tables connus trouve chaque fonction.
   - Les descripteurs `_trandisp` du CRT MSVC deviennent des points d'entrée.
   - Les trous entre les fonctions connues sont essayés comme candidats, une
     fois chacun.
   - Le code que la découverte manque encore apparaît à l'exécution sous la
     forme « jump to unknown guest address ». Passez `--entry 0xADDR`, ou
     apprenez le motif à la découverte.
2. **Lifting** (`lift.rs`, SSE et MMX dans `lift_vec.rs`). Chaque fonction x86 devient une fonction C.
   - **Registres et flags.** Les registres généraux et EFLAGS sont des
     variables locales C ; le compilateur supprime les calculs de flags
     inutilisés.
   - **FPU et vecteurs.** Le x87 est modélisé avec des doubles ; SSE et MMX
     utilisent des unions.
   - **Appels.** Les appels directs sont des appels C ; les appels indirects
     passent par le dispatcher du runtime.
3. **Analyse des flags** (`Lifter::analyze_flag_exports`) :
   - Les *exportateurs de flags* sont des fonctions appelées dont l'appelant
     lit les flags, comme les helpers x87 du CRT MSVC.
   - Les *importateurs de flags* sont des fonctions qui lisent des flags
     positionnés par leur appelant, comme `_RTC_CheckEsp` de `/RTC` de MSVC.
     Leurs appelants sauvegardent les flags avant l'appel, et la fonction
     appelée les recharge à l'entrée.
4. **Natives et patches.**
   - Les routines de bibliothèque très sollicitées, reconnues à leurs octets,
     sont remplacées par des versions C dans `runtime/src/natives.c` :
     `inflate_fast` de zlib, un remplissage d'octets, et les deux
     décompresseurs RLE de sprites de BlazBlue.
   - Des patches d'octets corrigent un comportement incorrect sous le
     runtime, comme l'attente active du limiteur de frames de SSF4.
   - `--no-natives` lifte le code d'origine à la place.
5. **La sortie** va dans `games/<id>/gen/` : `funcs_*.c`, `funcs.h`,
   `table.c`, et `report.txt` qui liste les instructions non prises en charge.
   Les données lues à tort comme du code y apparaissent comme `outsb` /
   `insd` / `aas`, ce qui est sans danger.

`tools/lifttest` exécute le lifter contre Unicorn en test différentiel.

## Runtime (`runtime/`, C11) {#runtime-runtime-c11}

| Partie | Fichiers |
|---|---|
| Mémoire invitée : 4 Gio réservés, chargement PE, liaison des imports | `mem.c`, `loader.c` (`hle_modules[]` associe les noms de DLL aux tables) |
| Threads, synchronisation, le dispatcher des appels indirects | `thread.c`, `dispatch.c`, `hle/k32_sync.c` |
| Win32 | `hle/k32_*.c`, `hle/user32.c`, `hle/gdi32.c`, ... |
| Direct3D 9, D3DX, effets | `hle/d3d9.c`, `hle/d3dx9.c`, `hle/d3dx_effect.c`, `gfx/fx.c` |
| Traduction des shaders | `gfx/sm3_glsl.c` (bytecode → GLSL / MSL / Vulkan GLSL), `gfx/d3dasm.c` (assembleur, ps_1_x → ps_2_0), `gfx/hlsl_glsl.c` (source HLSL), `gfx/glsl_spv.c` (Vulkan GLSL → SPIR-V, sans compilateur externe) |
| Pipeline fixe | `gfx/ffp.c` : FVF → déclaration de vertex, format de vertex et états des étages de texture → bytecode vs_2_0 / ps_2_0 généré (mis en cache par état dans `hle/d3d9.c`) ; ses constantes vivent dans des registres réservés (c248-c252, ps c222) auxquels les valeurs propres du jeu sont restaurées avant son prochain draw avec shader |
| Moteur de rendu | `gfx/gfx_gl*.c` : commandes enregistrées à chaque frame par l'invité, rejouées sur le thread de la plateforme |
| Son, vidéos | `hle/dsound.c`, `hle/dmusic.c` (musique MIDI), `hle/xact.c`, `hle/dshow.c`, `video_ffmpeg.c` |
| Entrées | `jvs.c` (la carte), `padmap.c` (manettes, `X2_PAD`, `X2_INPUT`) |
| Front-ends | `platform_sdl.c` (autonome), `platform_libretro.c` (core), `boot.c` (démarrage commun) |
| Profilage | `prof.c` (`X2_PROF`), minuteurs de cadence / GPU dans les couches de plateforme |

Les fonctions HLE suivent un seul modèle :
- signature `static void Name(X2Cpu *c)` ;
- arguments lus avec `ARG(n)`, résultat renvoyé avec `RET(v)` ;
- listées avec leur nombre d'arguments stdcall dans la table `X2Hle` du
  module.

## Threads et frames {#threads-and-frames}

- **Threads invités.** Chaque thread invité est un thread hôte, et ils
  s'exécutent en parallèle.
- **Frames.** Le thread principal du jeu enregistre chaque frame. Dans
  l'application autonome, le thread de la plateforme la rejoue avec le moteur
  de rendu (Metal, Vulkan ou GL). Dans le core, `retro_run` rejoue la frame
  et cadence l'invité, avec une frame en vol : l'invité calcule la frame N+1
  pendant que RetroArch affiche la frame N.
- **Fin d'une session.** Les threads invités ne peuvent pas être détruits. Au
  déchargement libretro, ils se garent à leur prochain appel d'import ;
  l'espace invité est remappé inaccessible (pages libérées), tout comme les
  blocs du tas de 4 Ko et plus sur les plateformes ELF (`heap.c`, le core lié
  avec `--wrap=malloc,...`). Un thread garé qui les touche provoque une faute
  et reste garé.
- **Changement de jeu.** L'état du runtime est global : chaque jeu après le
  premier tourne donc dans une nouvelle instance de la bibliothèque du core
  (Android : `ANDROID_DLEXT_FORCE_LOAD` ; ailleurs une copie temporaire), et
  les points d'entrée `retro_*` de l'instance chargée par RetroArch lui
  transmettent les appels.
- **Réinitialisation.** Pareil : le jeu redémarre dans une nouvelle instance.
  RetroArch garde son contexte vidéo pendant une réinitialisation : l'instance
  en cours détruit donc d'abord ses objets Vulkan et libère leur mémoire
  (`gfx_vk_release`), la nouvelle reprend le contexte au lieu d'en demander un,
  et l'instance remplacée lui transmet les callbacks de contexte de RetroArch.

## Sauvegardes d'état {#save-states}

`savestate.c` ; le point de vue des joueurs dans
[Sauvegardes d'état](Save-States.md).

- **Ce que contient un état.** Le code généré déverse les registres invités
  dans le `X2Cpu` du thread autour de chaque appel : lors d'un appel d'import,
  l'état invité d'un thread est donc son `X2Cpu` plus la mémoire invitée. Un
  état contient :
  - chaque page invitée allouée, ainsi que la carte des régions et les listes
    du tas ;
  - les registres de chaque thread ;
  - la table des handles : événements, mutex et sémaphores avec leur état, et
    fichiers avec leur chemin et leur position ;
  - les compteurs de références des objets COM ;
  - l'état du device D3D9, la lecture des buffers DirectSound, et l'horloge
    invitée.
- **Ce qu'il ne peut pas contenir.** Chaque fonction invitée dans laquelle se
  trouve un thread est une frame C sur sa pile hôte. Un état n'est donc
  restauré que dans des threads dont les piles hôtes contiennent la même
  chaîne de frames de code généré (adresses de retour, comparées relativement
  au module). Les objets hôtes derrière les handles et les objets COM
  (textures, buffers) ne sont pas sauvegardés non plus : un état a besoin de
  la session qui l'a créé. Les objets libérés après la création d'un état sont
  conservés un moment (jusqu'à 4096 objets `keep` ; leur mémoire invitée est
  libérée comme d'habitude), pour que son chargement puisse les faire revenir.
- **Arrêt des threads.** Chaque thread doit s'arrêter à un point
  reproductible, sinon aucun chargement ne les trouverait là où l'état les a.
  - Le thread qui présente les frames ne s'arrête que dans Present
    (`gfx_present`, y compris pendant ses attentes du moteur de rendu et du
    front-end). Il peut y détenir des sections critiques.
  - Les autres continuent jusqu'à ce qu'il se soit arrêté, puisqu'il peut en
    avoir besoin pour sa frame. Ils s'arrêtent ensuite là où ils attendent,
    sans détenir de section.
  - Un thread bloqué en entrant dans une section compte comme arrêté. Sa
    chaîne est enregistrée avant qu'il ne se bloque.
  - Un chargement attend que chaque thread atteigne la chaîne et les sections
    qu'il a dans l'état. Un worker ailleurs est réessayé aux frames
    suivantes.
- **Front-ends.** Le player sauvegarde dans un fichier depuis un thread
  worker (F5 / F7, `X2_STATE_AT`). Le core sérialise en mémoire sur le thread
  de RetroArch. Il signale `SINGLE_SESSION`, et refuse un état par frame
  (rewind, run-ahead).

## Le core libretro {#the-libretro-core}

- **Édition des liens.** Le code généré de chaque jeu est lié partiellement
  en un seul objet aux symboles localisés. Un descripteur `X2GameTables` par
  jeu nomme le jeu.
- **Choix du jeu.** Le core choisit le jeu d'après l'en-tête PE du
  `game.exe` qu'on lui donne.

## Limites {#limits}

- **Les sauvegardes d'état** ne se chargent que dans la session qui les a
  créées, sur le même écran, et pas pendant les vidéos (voir plus haut).
- **Les exceptions structurées** (`RaiseException`, `throw` C++) ne sont pas
  transmises à l'invité.
- **Ordre mémoire.** Les threads invités s'exécutent vraiment en parallèle.
  Sur ARM, les écritures invitées partagées (hors pile) sont des écritures
  release (et les lectures acquire, avec `X2_TSO=1`), pour que le code qui
  compte sur l'ordre du x86 (les spinlocks des jeux) reste correct.
- **Le texte GDI** sur Android utilise stb_truetype : les graisses épaisses ne
  sont épaissies que d'un pixel, elles paraissent donc plus légères que sur
  macOS (CoreText).
- **Effets D3DX :** `Get*Array`, les blocs de paramètres et `CloneEffect` ne
  sont pas implémentés, et s'arrêtent avec une erreur nommée si un jeu les
  appelle.

Les problèmes propres à chaque jeu sont sur la page du jeu
([État des jeux](Game-Status.md)).
