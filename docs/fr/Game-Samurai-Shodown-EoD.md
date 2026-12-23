<!-- translated from docs/Game-Samurai-Shodown-EoD.md at 733af81 -->

# Samurai Shodown: Edge of Destiny

> **Traduction à la date du 2026-12-23.** Cette page n'est peut-être pas à jour : la [page en anglais](../Game-Samurai-Shodown-EoD.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

![Samurai Shodown: Edge of Destiny, en fonctionnement dans typex2-recomp](../images/sse.jpg)

Samurai Shodown: Edge of Destiny (サムライスピリッツ閃, *Samurai Spirits
Sen*), SNK Playmore, 2008, Taito Type X2. `games/sse`. Testé avec le `game.exe` de SHA-256 `8a004756dc9ee6807738275e0fe247d14339265cb72b98008dc4bfc71555e3ab` (voir [exécutables testés](Game-Status.md#tested-executables)).

**État : les combats tournent** (macOS et Android, entrées scriptées). Le
mode attract avec ses vidéos, la pièce et le start, la sélection des
personnages, les écrans d'histoire et les combats tournent tous, avec les
niveaux, les combattants en toon shading et leurs ombres rendus : à 60 fps
dans le mode HD du jeu (1280×720) sur macOS, et à 60 fps dans son mode SD
(640×480) sur la tablette Android de test, dans l'app et dans RetroArch.
Dans le launcher et l'app Android. Une partie arcade scriptée (EASY, une
manche) sur macOS a gagné deux combats, perdu le troisième, continué,
re-choisi le personnage et poursuivi ; les niveaux suivants, le boss et les
fins ne sont pas atteints par un script et attendent une vraie partie.

## Commandes {#controls}

La borne a quatre boutons, A B C R (SHOT1-4) : le même panneau que celui de
BlazBlue, et les mêmes dispositions de manette avec R à la place de D
([Commandes](Controls.md)).

## Le sang {#blood}

Le sang est désactivé par défaut, et le GAME SETTING du menu de test ne
liste BLOOD qu'une fois que le jeu a enregistré ses réglages
(`sv/CONFIG.BIN`). C'est le fonctionnement du jeu lui-même, pas quelque
chose que la recompilation cache. Pour l'activer :

1. Ouvrez le menu de test, puis GAME SETTING, puis SAVE & EXIT. Ce premier
   enregistrement crée le fichier des réglages.
2. Redémarrez le jeu et rouvrez GAME SETTING : BLOOD est maintenant listé
   sous CONTINUE. Passez-le à ON avec droite, puis SAVE & EXIT.

## Fichiers {#files}

Le dossier du jeu a besoin de `game.exe` : c'est lui que le runtime
recompile, pas `launcher.exe`. Les maillages et les textures sont dans
`Bin/` (archives `.K2MP`), les effets compilés dans `Shader/`, les vidéos
dans `Bin/MOVIE` (WMV ; `J_SD` contient les versions SD).

## Ce qu'il a fallu {#what-it-needed}

- **Mode HD.** Au démarrage, le jeu regarde la première fonction de la
  liste des fonctions de la carte d'E/S : un code impair, comme celui des
  entrées switch (0x01), choisit la HD, 1280×720 avec les vidéos HD ; sinon
  il tourne en SD, 640×480 (4:3). La carte émulée liste d'abord les entrées
  switch, donc le jeu tourne en HD ; pour la SD, elle liste d'abord les
  entrées de pièces : le réglage par défaut sur Android, où une frame de
  combat HD demande environ 16,5 ms de temps GPU sur la tablette de test (la
  scène 3D en 1152×648) et l'écran affichait 35-40 fps ; la SD demande
  environ 11 ms. `X2_HD=1` / `X2_HD=0` dans `x2.env` choisissent. Les modes
  d'affichage proposés incluent 1280×720.
- **Le démarrage de la carte d'E/S.** Les copies courantes de `game.exe` ont
  l'appel qui met en place l'interrogation de la carte (0x40117a dans
  `main`) et l'attente de sa première réponse remplacés par des NOP, donc
  `main` lisait les switches avant toute interrogation et le jeu tournait
  toujours en SD. Le recompilateur remet les instructions d'origine quand il
  reconnaît ces octets (`PATCHES` dans `lift.rs`).
- **Maillages `.X`.** Les niveaux sont des maillages `.X` :
  `D3DXLoadMeshFromXInMemory` lit les fichiers `.X` binaires (templates,
  normales, coordonnées de texture, couleurs des sommets, matériaux,
  `DeclData`) dans un `ID3DXMesh` dont le jeu appelle `DrawSubset`
  (`hle/d3dx_mesh.c`).
- **État des effets.** `ID3DXEffect::Begin` sans `D3DXFX_DONOTSAVESTATE`
  sauvegarde les états du device que les passes modifient, et `End` les
  restaure, comme le fait D3DX.
- **Les maths des shaders D3D9.** Le shader des combattants ajoute une
  lumière ponctuelle dont 1/portée est infini quand il n'y en a pas ; le
  `cmp` du matériel choisit l'autre côté sans arithmétique, mais la
  traduction mélangeait les deux côtés, et inf × 0 rendait les combattants
  noirs. `cmp` / `cnd` sélectionnent maintenant (`mix` avec un vecteur
  booléen), et `pow(0, 0)` vaut 1 comme sur le matériel D3D9.
- **Shadow maps.** Les ombres des combattants échantillonnent une texture de
  profondeur, qui sur le GPU NVIDIA du Type X2 renvoie une comparaison de
  profondeur filtrée. Metal fait de même (`sample_compare` dans une variante
  de shader par sampler lié à une texture de profondeur), ainsi que Vulkan
  et OpenGL (`sampler2DShadow`). Le jeu règle la bordure du sampler sur les
  bits de 1.0f, profondeur 1 en dehors de la map (éclairé) : les samplers de
  comparaison prennent le canal rouge de la bordure comme profondeur. Les
  niveaux lisent aussi une copie en couleur de la map, la profondeur dans le
  rouge, avec la même bordure : en couleur cela donne un rouge de 0,5, mais
  cela ombre le décor partout où il se trouve au-delà de la moitié de la
  portée de la lumière (une forme sombre qui bouge avec les combattants),
  donc chaque moteur de rendu renvoie du blanc, comme le jeu l'entend. Le
  noir transparent laissait le sol sombre partout en dehors de la map, un
  carré éclairé qui suivait les combattants. Les autres couleurs de bordure
  sont exactes sur Vulkan là où le pilote a `VK_EXT_custom_border_color`.
- **Limiteur de frames.** Avant chaque `Present`, le jeu dort jusqu'à ce que
  1/60 s se soit écoulé depuis le retour du précédent. Le runtime cadence
  `Present` lui-même ; dans RetroArch, où `Present` revient quand la frame
  du frontend commence, chaque frame du core attendait le jeu pendant tout
  le 1/60 s. Le recompilateur règle la cadence du limiteur à 0, ce que le
  jeu prend pour l'absence de limite.
- **Énumération Direct3D.** L'énumération de style DXUT du jeu écarte un
  device dont les caps ont `D3DPMISCCAPS_NULLREFERENCE` ; les caps ne le
  définissent plus, et seul le device HAL existe.
- **DirectInput.** `joyGetNumDevs` renvoie 16 (les joysticks que le pilote
  prend en charge), comme le fait Windows ; 0 faisait échouer la mise en
  place de DirectInput par le jeu.
- **Notifications DirectSound.** Le jeu demande `IDirectSoundNotify` à un
  buffer, le libère, et le redemande : l'interface de notification partage
  maintenant le compteur de références du buffer, comme dans DirectSound, au
  lieu d'être libérée puis redonnée.
- **Swap chains.** `GetSwapChain` / `GetNumberOfSwapChains` : l'unique
  chaîne du device.
- HLE plus petit : un registre vide (clés introuvables), `GetAdaptersInfo`,
  le placement des fenêtres et les raccourcis clavier, les DC mémoire, les
  maths D3DX (`D3DXMatrixLookAtRH`, `D3DXMatrixPerspectiveFovRH`,
  `D3DXMatrixAffineTransformation`, quaternions, `D3DXVec3Hermite`...),
  `D3DXFillTexture`, `D3DXFrameFind`, `D3DXCreateEffectFromFileA`, les
  loaders de textures non-Ex.

Le jeu ouvre `Dic32.dll`, un client de lecteur de cartes à puce, seulement
depuis du code que ce `game.exe` n'exécute pas.

## Problèmes connus {#known-issues}

- **Les vidéos clignotaient** sur Android : des frames noires isolées,
  quelques-unes par minute dans certaines sessions et aucune dans d'autres.
  Elles montraient les overlays sur une image noire, comme le ferait
  l'effacement du present Vulkan sans son blit ; le present dessine
  maintenant l'image en une passe (ce qui a aussi supprimé un bloc de
  pixels parasites à côté de l'image 4:3 sur le GPU Mali). Plus observé
  depuis, mais le clignotement ne s'est jamais reproduit à la demande.
- **Android en HD** (`X2_HD=1`) : une frame de combat demande environ
  16,5 ms de temps GPU sur la tablette de test, donc les combats tiennent
  la plupart du temps 60 fps et ralentissent pendant les grandes animations
  (le début de la manche). `X2_SCENE_SCALE=0.75` rend la scène 3D à 75 %
  (HUD en pleine taille) : 12,7 ms, 60 fps du début à la fin.
- **Le son des cinématiques** (signalé sous Linux,
  [#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)) : en mode
  arcade, les dialogues de la cinématique après le deuxième niveau se
  coupent et reviennent quand le combat commence. Pas encore reproduit.
