<!-- translated from docs/Game-BlazBlue-CT.md at 733af81 -->

# BlazBlue: Calamity Trigger

> **Traduction à la date du 2026-12-23.** Cette page n'est peut-être pas à jour : la [page en anglais](../Game-BlazBlue-CT.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

![BlazBlue: Calamity Trigger, en fonctionnement dans typex2-recomp](../images/bbct.jpg)

| | |
|---|---|
| Carte | Type X2 (2008, Arc System Works) |
| id `games/` | `bbct` |
| État | **Jouable** sur macOS, et sous Windows (le retour d'un joueur avec la 0.6.5 : Windows 10, NVIDIA RTX 4060 Ti, [#6](https://github.com/PabloVSouza/typex2-recomp/issues/6)). **Jouable, problèmes** dans RetroArch sur Android : 60 fps en mode attract et en combat, des pauses de 0,3-0,7 s à la sélection des personnages et au début du combat. L'app Android n'est pas testée. |
| Exécutable | `game.exe` : le `launcher.exe` d'arcade avec les chemins de sauvegarde changés (`d:\` → `sv\`) ; le code est identique |
| SHA-256 testé | `c4d35beddbdc2d86a2ff2b791c911bca9f31100fb7fa70dc05c9118c1c015c47` (`game.exe`) ; voir [exécutables testés](Game-Status.md#tested-executables) |
| Résolutions | 1280×768 (HD) ; 640×480 (SD, une image 4:3) |

## Commandes {#controls}

Même panneau et même disposition par défaut que
[Continuum Shift](Game-BlazBlue-CS.md). Le test des entrées confirme
SHOT1-4 = A B C D.

## Ce qu'il a fallu {#what-it-needed}

- **Poignée de main avec la carte d'E/S.** Avant le JVS, le jeu parle à un
  contrôleur de la carte d'E/S : des paquets vers l'adresse 0 avec les
  commandes 0-8. Il attend un octet d'état et un ou deux octets de rapport
  par commande. Sans réponse, il affiche « I/O ERROR » indéfiniment. `jvs.c`
  répond jusqu'à ce que la carte ait une adresse JVS.
- **Un thread d'E/S qui se suspend lui-même.** Le thread d'E/S du jeu se
  suspend à chaque frame et le thread principal le relance, donc
  `SuspendThread` sur le thread appelant doit bloquer.
- **Vérifications à l'exécution de MSVC.** Cette version a été compilée avec
  `/RTC`. `_RTC_CheckEsp` lit ZF depuis le code qui l'a appelé. Les
  « importateurs de flags » du recompilateur font que le site d'appel
  sauvegarde ses flags et que l'appelé les recharge. Une vérification ratée
  se termine dans DebugBreak, signalé comme « the game called DebugBreak ».
- **Découverte.** Elle ne boucle plus indéfiniment sur les candidats de
  trous rejetés, ce que seul cet exécutable déclenchait.
- **RLE de sprites en natif.** La version propre à CT du décodeur de sprites
  de Continuum Shift, qui ne connaît que les pixels de 4 et 1 octets ;
  identique au pixel près.
- **Effets.** Les paramètres de texture partent à NULL, comme dans D3DX. CT
  commence parfois une passe avant que son loader ait défini une texture.
  Cela passait l'index d'objet de l'effet comme pointeur de texture, et
  plantait sur la tablette au début du combat.
- **Emplacements de texture vides.** Le niveau de Bang dessine son temple,
  ses poteaux et ses chaînes avec un shader qui n'applique une texture de
  superposition que là où son alpha est supérieur à 0, et laisse
  l'emplacement de cette texture vide. Un emplacement vide se lit comme du
  noir transparent (il se lisait comme du noir opaque, ce qui les dessinait
  en silhouettes noires).

## Problèmes connus {#known-issues}

- Sur la tablette, le début du combat marque encore une pause de 0,3-0,6 s,
  selon le niveau : le jeu charge le combat (~900 textures, plus de 100 MB)
  en une frame. L'essentiel est maintenant le travail du jeu lui-même ; le
  moteur de rendu ajoute moins de 0,1 s (il ajoutait 0,25 s, en plus d'une
  frame de chargement plus longue) : la mémoire des textures est allouée
  pendant que le jeu charge, les envois en file d'attente ne copient plus
  leurs données, et le command buffer grandit sans copies.
