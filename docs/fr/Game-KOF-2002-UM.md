<!-- translated from docs/Game-KOF-2002-UM.md at 733af81 -->

# The King of Fighters 2002 Unlimited Match

> **Traduction à la date du 2026-12-23.** Cette page n'est peut-être pas à jour : la [page en anglais](../Game-KOF-2002-UM.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

![The King of Fighters 2002 Unlimited Match, en fonctionnement dans typex2-recomp](../images/kof2002um.jpg)

| | |
|---|---|
| Carte | Type X2, NESiCAxLive (SNK Playmore, 2011 ; cette version : 1.20, 2011/11/24) |
| id `games/` | `kof2002um` |
| État | **Jouable** sur macOS et dans l'app Android : mode attract avec le son, pièce / start, How to Play, sélection de l'équipe et de l'ordre, combats, menu de test. Les combats tournent à 60 fps dans l'app et dans le core RetroArch (un combat scripté là-bas ; environ 1,3-1,9 ms de travail du jeu par frame sur la tablette de test). |
| Exécutable | `game.exe` (les dumps au format TeknoParrot fonctionnent : les DLL supplémentaires du dossier sont ignorées) |
| SHA-256 testé | `c13d0bc6cca568d5880ee9c6e9e14f5324c21e52e8798e84bcf1e9928a2ea28d` (`game.exe`) ; voir [exécutables testés](Game-Status.md#tested-executables) |
| Résolutions | 640×480 |

## Commandes {#controls}

A B C D sont sur SHOT1 SHOT4 SHOT2 SHOT5 de la borne, comme dans KOF XII : le
menu de test nomme SHOT1-6 A-F, et le réglage d'usine d'INPUT SETTING,
« A D B E », y place le poing faible, le pied faible, le poing fort et le pied
fort. Les manettes reçoivent la disposition KOF, et les lettres a-d de
`X2_PAD` la suivent. (Avant la 0.10.3, le player envoyait A B C D sur SHOT1-4 :
ceux qui avaient réglé INPUT SETTING sur « A B C D » pour compenser peuvent y
choisir de nouveau DEFAULT.) Le menu de test s'ouvre avec le switch test (F2,
ou maintenir Select). [Commandes](Controls.md).

## Ce qu'il a fallu {#what-it-needed}

- **Le client NESiCAxLive.** Le jeu ne démarre pas sans lui : il se connecte
  au pipe `\\.\pipe\nesys_games` et exécute une séquence de démarrage de
  requêtes (authentification serveur, version, réglages réseau, mode de
  recettes, IP globale), chacune attendant sa réponse. `hle/nesys.c` est ce
  client : il répond à chaque requête avec le type de réponse que le jeu
  transforme en l'événement qu'il attend (lu dans le parseur du jeu à
  `0x7b9e30` et ses états de démarrage), avec des contenus vides (une borne
  hors ligne), et ne signale aucune carte NESiCA (`card_id` vide), ce qui
  tient le jeu à l'écart de ses requêtes MSXML 4. Les lectures sur le pipe
  restent en attente tant qu'aucune réponse n'existe, comme l'attend le
  lecteur asynchrone (overlapped) du jeu. Toute la séquence prend moins
  d'une seconde : rien à attendre ni à sauter.
- **Les ids des threads avant que le thread tourne.** libnesys retrouve
  chacun de ses threads de pipe dans une table grâce à l'id que
  `_beginthreadex` y a stocké ; `CreateThread` l'écrit maintenant avant que
  le thread démarre, comme le fait Windows (un thread qui tournait en
  premier sortait, et le démarrage se bloquait à l'authentification serveur
  environ une fois sur huit).
- **Le lecteur de cartes NESiCA**, un second périphérique JVS sur COM2 :
  entrées génériques (`0x26`, pas de carte), lecture de carte (`0x61`), et
  `0x62`.
- **iDmacDrv32.dll est en cdecl.** Les appelants dépilent les arguments ;
  le HLE les dépilait aussi, ce qui décalait la pile (Gouketsuji y a survécu
  par chance).
- **Les attentes sur des handles qui ne sont pas des objets échouent tout
  de suite** (`WAIT_FAILED`), comme sous Windows : le jeu démonte sa liaison
  client, jamais ouverte, en attendant sur son mutex.
- **Un répertoire courant.** Les réglages du menu de test vont dans
  `D:\Setting<date>.txt` (`drive_d/` dans le dossier du jeu) ; au démarrage, le
  jeu note le répertoire courant, passe à `d:\`, cherche `Setting*.txt`,
  `Ranking*.txt` et `CoinFile*.txt` par nom relatif, puis revient. Le player
  ignorait ce changement : la recherche se faisait dans le dossier du jeu, ne
  trouvait rien, et chaque démarrage reprenait les valeurs par défaut
  ([#22](https://github.com/PabloVSouza/typex2-recomp/issues/22)).
  `SetCurrentDirectory` change désormais de dossier, vers des dossiers qui
  existent, comme sous Windows ; KOF '98 UM et '98 UM FE font de même.
- **Un glyphe vide fait 0 octet, ce n'est pas une erreur.** Le jeu
  dimensionne ses buffers de texte avec `GetGlyphOutlineA` ; un
  `GDI_ERROR` pour une espace devenait une allocation de 4 GB et un
  `std::bad_alloc`. `RaiseException` nomme maintenant le type C++ lancé et
  la chaîne d'appels de l'invité avant de s'arrêter.
- **Morceaux de Windows :** `CreateFontIndirectA`, `GetTextMetricsA`,
  `GetGlyphOutlineA`, `D3DXCreateFontA`, le D3DX de débogage
  `d3dx9d_42.dll`, les chaînes et variants OLE Automation
  (`SysAllocString`, `VariantClear`, ...), les appels de pipes nommés,
  `lstrlenW`, `IsDBCSLeadByte`.
- **Shift-JIS.** Les lignes d'état de l'écran de démarrage sont des chaînes
  Shift-JIS, découpées avec `IsDBCSLeadByte` et dessinées caractère par
  caractère avec `GetGlyphOutlineA`. Le jeu voit la page de code 932, comme
  sur le Windows japonais de la borne (`cp932.c`).
- **Logos BMP.** Le mode attract charge ses écrans de logo depuis des BMP
  24 bits avec `D3DXCreateTextureFromFileExA`. D3DX ne lisait que le DDS et
  le PNG jusqu'à la 0.7.7 : les chargements ratés laissaient des pointeurs
  de texture périmés dans la liste du jeu, et le mode attract plantait au
  bout d'environ deux minutes et demie (trouvé avec KOF '98 UM Final
  Edition, construit de la même façon : [sa page](Game-KOF-98-UM-FE.md)).

## Problèmes connus {#known-issues}

- L'écran de démarrage signale que le contrôle exclusif de NESiCA n'a pas
  pu être traité (NESiCAの排他制御が処理できませんでした), puis démarre
  normalement. Cette étape lit l'id de la carte depuis le client
  NESiCAxLive, qui ne signale aucune carte : avec une carte, le jeu
  passerait à des requêtes XML via MSXML 4, que le runtime n'a pas.
- Les classements et les autres fonctions réseau NESiCAxLive sont hors
  ligne.
