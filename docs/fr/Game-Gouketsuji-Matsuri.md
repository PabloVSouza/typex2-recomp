<!-- translated from docs/Game-Gouketsuji-Matsuri.md at 733af81 -->

# Gouketsuji Ichizoku Matsuri Senzo Kuyou

> **Traduction à la date du 2026-12-23.** Cette page n'est peut-être pas à jour : la [page en anglais](../Game-Gouketsuji-Matsuri.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

![Gouketsuji Ichizoku Matsuri Senzo Kuyou, en fonctionnement dans typex2-recomp](../images/goketsuji.jpg)

| | |
|---|---|
| Carte | Type X2, NESiCAxLive (Atlus / Noise Factory ; cette version : 1.0.1, 2011/12/1) |
| id `games/` | `goketsuji` |
| État | **Jouable** sur macOS et dans l'app Android : mode attract avec sa vidéo d'introduction, pièce / start, sélection des personnages, combats avec le son, et menu de test. Les combats tournent à 60 fps sur la tablette de test, dans l'app et dans le core RetroArch (un combat scripté là-bas). |
| Exécutable | `Game.exe` (le runtime et le launcher le trouvent quelle que soit sa casse). |
| SHA-256 testé | `49efbf1cc34ce912eec5385224fdd0ea5be9736cd25cf2fb83e59fc5e3bb509d` (`Game.exe`) ; voir [exécutables testés](Game-Status.md#tested-executables) |
| Résolutions | 640×480 |

## Commandes {#controls}

Les BUTTON SETTINGS du jeu placent poing faible / fort sur les boutons 1 et
2 de la borne et pied faible / fort sur 4 et 5, les mêmes boutons que le A C
au-dessus de B D de KOF, donc les manettes reçoivent la disposition KOF avec
les boutons appelés LP HP / LK HK. Chaque joueur est un nœud d'E/S séparé ;
le switch test (F2, ou maintenir Select) ouvre le menu de test, qui est en
japonais. Dispositions : [Commandes](Controls.md).

## Ce qu'il a fallu {#what-it-needed}

- **iDmacDrv32.dll.** Les bornes NESiCAxLive lisent leurs commandes à
  travers la carte « FAST I/O » de Taito, ouverte par ordinal depuis
  `iDmacDrv32.dll` et interrogée comme des registres : les mots d'état des
  nœuds à 0x4000 / 0x4004 (les deux nœuds doivent apparaître connectés,
  sinon le jeu s'arrête sur FAST IO INITIALIZE ERROR), un mot d'entrées par
  joueur à 0x4120 / 0x41a0, les compteurs de pièces à 0x4140 / 0x41c0.
  `hle/idmac.c` les sert à partir du même état des entrées que la carte JVS
  (`jvs_get_switches`). `GetProcAddress` résout maintenant les ordinaux.
- **setjmp / longjmp.** Le système de tâches du jeu termine une tâche par un
  `longjmp` vers son ordonnanceur. Le recompilateur reconnaît le `_setjmp3`
  de MSVC et associe chaque appel à un `setjmp` hôte dans la même frame de
  pile ; quand le `longjmp` invité revient à l'adresse de retour de cet
  appel, le dispatcher fait un `longjmp` de l'hôte jusque-là (`X2_SETJMP`,
  `dispatch.c`). KOF XII, XIII, XIII Climax et SSF4 appellent aussi
  `_setjmp3` (leurs décodeurs d'images), sans conséquence.
- **ID3DXSprite et ID3DXFont.** Tout est dessiné avec `ID3DXSprite`
  (`hle/d3dx_sprite.c` : des quads en espace écran mis en file par `Draw`,
  dessinés à `End` via les propres méthodes du device), et le menu de test
  avec `ID3DXFont` (`hle/d3dx_font.c` : des glyphes du backend de polices de
  l'hôte dans une texture atlas, dessinés comme des sprites).
- **La vidéo d'introduction.** Un sample grabber qui demande du RGB24 à la
  taille de la vidéo (il était fixé au YV12 en 1280×720 de KOF XII : le jeu
  copiait 720 lignes dans une texture de 480 lignes), une `IVideoWindow`, et
  `IMediaEvent::WaitForCompletion` qui ne signale la fin qu'à la fin (il
  disait « terminé » tout de suite, donc la vidéo s'arrêtait après une
  image).
- **Client NESiCAxLive.** Le jeu cherche le client à travers un pipe nommé,
  une mémoire partagée et `HKLM\SOFTWARE\TAITO\NESiCAxLive` ; sans aucun
  d'eux, il joue avec ses valeurs par défaut. Les projections de fichiers et
  les appels larges (wide) au registre sont implémentés pour lui.
- **Les buffers sonores comme anneaux d'octets.** La musique et les voix
  arrivent en flux par morceaux de 22050 octets dans des buffers DirectSound
  de 56447 octets (stéréo 16 bits) et 14111 octets (mono 16 bits), des
  tailles qui ne sont pas des multiples entiers d'échantillons, à des
  positions qui bouclent sur la taille du buffer. Après chaque bouclage, les
  échantillons commencent quelques octets plus loin ; `hle/dsound.c` suit ce
  décalage (`phase`) et lit des échantillons à cheval sur la fin du buffer.
  Les lire à des positions alignées sur les échantillons produisait un
  bruit large bande
  ([#13](https://github.com/PabloVSouza/typex2-recomp/issues/13)).
- **Réglages.** `Debug.ini` est lu (et écrit par le menu de test) avec
  `GetPrivateProfileIntW` / `WritePrivateProfileStringW`.
- **Casse.** Le jeu demande `data\effect\...` dans son dossier
  `Data/Effect` : sur un stockage sensible à la casse (Android, Linux), les
  chemins sont comparés sans tenir compte de la casse.
- **60 fps dans RetroArch** ont demandé trois changements (il tournait à
  environ 46 en combat) :
  - Le jeu construit chaque groupe de sprites dans une cible 2048x1024 à sa
    propre résolution et le copie sur le backbuffer, en changeant de cible
    environ 146 fois par frame. Un backbuffer plus grand n'ajoute aucun
    détail, donc il est rendu à 1x (`X2_BB_SCALE` a toujours la priorité) :
    environ 4 ms de temps GPU en moins par frame sur le Mali-G57 de la
    tablette.
  - Le core rejoue les frames sur un thread à lui (tous les jeux), pour que
    ce travail se superpose aux attentes vidéo et audio de RetroArch au lieu
    de s'y ajouter.
  - Le limiteur de frames du jeu lui-même (sa boucle principale à
    `0x4be530` attend 15,78 ms après la frame précédente) est désactivé dans
    le core : il battait contre l'horloge de RetroArch (`X2_LIMITER=1` le
    garde).

## Problèmes connus {#known-issues}

