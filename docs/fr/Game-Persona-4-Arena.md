<!-- translated from docs/Game-Persona-4-Arena.md at 733af81 -->

# Persona 4 The Ultimate in Mayonaka Arena

> **Traduction à la date du 2026-12-23.** Cette page n'est peut-être pas à jour : la [page en anglais](../Game-Persona-4-Arena.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

![Persona 4 The Ultimate in Mayonaka Arena, en fonctionnement dans typex2-recomp](../images/p4u.jpg)

| | |
|---|---|
| Carte | Type X2, NESiCAxLive (Atlus / Arc System Works ; cette version : 1.03, 2012/9/20) |
| id `games/` | `p4u` |
| État | **Jouable** sur macOS et dans l'app Android : mode attract avec ses vidéos, écran titre, pièce / start, sélection des personnages, choix des couleurs, combats avec le son, menu de test. Les combats tournent à 60 fps sur la tablette de test (environ 8,5 ms de travail du jeu par frame) ; RetroArch pas encore testé. |
| Exécutable | `game.exe` (les dumps au format TeknoParrot fonctionnent) |
| SHA-256 testé | `c05040a80dc4573dc5b6aee436175f7afffdfacf688cb10659f33c7f803d0326` (`game.exe`) ; voir [exécutables testés](Game-Status.md#tested-executables) |
| Résolutions | 1280×768 (HD) ; 640×480 (SD : l'image 5:3 entre des bandes) |
| Nécessite | sa clé de déchiffrement : le launcher la récupère dans `TypeXmulti/txac/` ([Launcher](Launcher.md#decryption-keys)) |

## Commandes {#controls}

A B C D (attaque faible et forte, persona faible et fort) sur SHOT1-4 de la
borne, en ligne, comme BlazBlue (l'INPUT DEVICE TEST du menu de test montre
les boutons 1-5) : les manettes reçoivent la disposition de BlazBlue et
`X2_PAD` utilise les numéros 1-4. La carte How to Play du jeu les dessine
A C au-dessus de B D. Le menu de test s'ouvre avec le switch test (F2, ou
maintenir Select). [Commandes](Controls.md).

## Ce qu'il a fallu {#what-it-needed}

- **XACT 3**, le moteur sonore de Microsoft, que le jeu crée via COM :
  `hle/xact.c` lit les réglages globaux, les sound banks (cues, sons,
  pistes, wave events, variations) et les wave banks en mémoire (MS ADPCM)
  et mixe les cues dans la sortie DirectSound. Les banks arrivent dans des
  fichiers `.pac` (`FPAC` : une wave bank et une sound bank chacun).
- **Son client NESiCAxLive** répond à plus de choses que celui de KOF 2002
  UM : chaque réponse commence par un statut que le jeu vérifie (1 = ok), le
  hello ne porte pas de `card_id` (la clé seule signifie une carte, ce qui
  mène à MSXML 4), l'état de la carte (requête 0x2) reçoit « pas de carte »
  (0x106), le début de partie (0x4) reçoit 0x110 et le journal des recettes
  (0x1d) reçoit 0x124 avec les 8 premiers octets de la requête renvoyés en
  écho. Le jeu tourne alors hors ligne (« NESiCA can't be used »). Ses
  scènes attendent que la file des tâches NESiCA soit vide, donc une requête
  sans sa réponse laisse l'écran noir.
- **Sa clé de déchiffrement.** Les scripts des personnages et d'autres
  données sont chiffrés en TXAC ; la clé appartient à la borne, pas au dump.
  Le projet ne contient aucune clé : le launcher la télécharge (voir
  ci-dessus).
- **Morceaux de Windows :** `d3dx9_40.dll`, `CreateFontA` (une vraie
  police : un handle de remplacement laissait `GetGlyphOutline` sans police
  et le jeu lançait `bad_alloc`), le base64 de `crypt32.dll`, les fichiers
  de polices privées (`AddFontResourceExA` : les polices Rodin et Skip du
  jeu ne sont pas dans le dossier, des polices système les remplacent).
- **Textures de volume** (`D3DXCreateVolumeTextureFromFileInMemoryEx`, un
  fichier DXT1 de 128×128×8) : certains niveaux en chargent une, dont le
  studio TV. Avant la prise en charge des volumes, le chargement échouait et
  le jeu plantait quand il utilisait la texture, au début du niveau
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)).

## Problèmes connus {#known-issues}

- Ses propres polices (FOT-NewRodinPro, FOT-Skip) ne sont pas dans le dump :
  le texte des menus utilise une police système.
- XACT : les courbes RPC, les effets DSP et les transitions musicales ne
  sont pas encore faits.
