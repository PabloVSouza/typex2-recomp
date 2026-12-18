<!-- translated from docs/Home.md at 94cebc6 -->

# Documentation de typex2-recomp

> **Traduction à la date du 2026-12-17.** Cette page n'est peut-être pas à jour : la [page en anglais](../Home.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

typex2-recomp transforme les jeux d'arcade Taito Type X2, qui sont des
programmes Windows XP x86 32 bits, en programmes natifs pour macOS et Android.
Il s'agit de recompilation statique, pas d'émulation :
- `x2recomp` traduit le `game.exe` du jeu en C, une seule fois, à l'avance.
- Un runtime en C fournit ce que le jeu attend de Windows : mémoire, threads,
  Win32, Direct3D 9, D3DX, DirectSound, DirectShow et la carte d'E/S de la
  borne d'arcade.

Chaque jeu tourne ensuite de l'une de deux façons :
- une application autonome (SDL3 ; lancée par ES-DE sur Android) ;
- un core RetroArch qui contient tous les jeux pris en charge.

### Comparaison avec TeknoParrot {#compared-with-teknoparrot}

| | TeknoParrot / OpenParrot | typex2-recomp |
|---|---|---|
| Comment | Exécute le `game.exe` d'origine sous Windows, en émulant autour de lui le matériel de la borne (carte d'E/S, dongle, service NESiCAxLive) | Traduit `game.exe` en code natif une fois pour toutes ; réimplémente Windows, Direct3D 9, le son et le matériel de la borne |
| Tourne sur | PC Windows (x86) | Android (ARM), macOS (Apple Silicon) ; des versions Windows et Linux aussi |
| Graphismes | Le Direct3D du PC lui-même | Vulkan, Metal ou OpenGL, à travers notre Direct3D 9 |
| Front ends | Son propre launcher | Son propre launcher et son app, RetroArch, ES-DE |
| Jeux | Des centaines, sur de nombreux PC d'arcade | Ceux portés ici ([État des jeux](Game-Status.md)) ; chacun demande son propre travail |
| Fichiers des jeux | Vos propres dumps | Vos propres dumps ; les dumps au format TeknoParrot fonctionnent |

Là où TeknoParrot a besoin d'un substitut pour une pièce de la borne, ce
projet aussi, écrit à partir du code du jeu lui-même : les cartes JVS et
« FAST I/O », le lecteur de cartes NESiCA, le client NESiCAxLive
([Architecture](Architecture.md)).

## Pages {#pages}

| Page | Contenu |
|---|---|
| [État des jeux](Game-Status.md) | L'état de chaque jeu Type X / X+ et Type X2, et les prochains candidats |
| [Problèmes connus](Known-Issues.md) | Ce qui ne fonctionne pas encore dans la version actuelle |
| [Launcher](Launcher.md) | L'application de bureau : jouer, exporter pour Android / RetroArch, outils de compilation téléchargés |
| [Matériel](Hardware.md) | Les cartes Type X et Type X2, et comment le runtime les remplace |
| [Compiler depuis les sources](Building.md) | Compilations sur ordinateur, outils, contribuer, versions |
| [Architecture](Architecture.md) | Fonctionnement interne du recompilateur et du runtime |
| [Porter un jeu](Porting-a-Game.md) | Les étapes pour faire tourner un nouveau jeu |
| [Commandes](Controls.md) | Clavier, manettes, `X2_PAD` / `X2_INPUT`, la disposition de chaque jeu |
| [Sauvegardes d'état](Save-States.md) | Sauvegarder et recharger un moment d'un combat, et les limites |
| [Android et RetroArch](Android-and-RetroArch.md) | Compilation, installation, ES-DE, travail sur les performances |
| [Débogage](Debugging.md) | Les méthodes qui ont permis de trouver les bugs passés, et les options de débogage |
| [Journal de progression](Progress-Log.md) | Ce qui a changé, étape par étape |
| [Proposition : compiler sur l'appareil](On-Device-Builds.md) | Une question ouverte : une app Android autonome qui recompile elle-même les jeux |

Pages des jeux :
- [KOF XII](Game-KOF-XII.md)
- [KOF XIII](Game-KOF-XIII.md)
- [KOF XIII Climax](Game-KOF-XIII-Climax.md)
- [SSF4 AE](Game-SSF4-AE.md)
- [BlazBlue CS](Game-BlazBlue-CS.md)
- [BlazBlue CT](Game-BlazBlue-CT.md)
- [KOF '98 UM](Game-KOF-98-UM.md)
- [KOF MI Regulation A](Game-KOF-MI-Regulation-A.md)
- [Samurai Shodown EoD](Game-Samurai-Shodown-EoD.md)
- [Gouketsuji Ichizoku Matsuri](Game-Gouketsuji-Matsuri.md)
- [KOF 2002 UM](Game-KOF-2002-UM.md)

## Démarrage rapide {#quick-start}

Joueurs : le [README](../../README.md) du dépôt (téléchargement, premiers
pas), puis [Android et RetroArch](Android-and-RetroArch.md) et
[Commandes](Controls.md). Développeurs : [Compiler depuis les sources](Building.md),
et la liste complète des options `X2_*` dans [Débogage](Debugging.md#switches).
Les règles pour les contributeurs et les agents de code se trouvent dans
[CLAUDE.md](../../CLAUDE.md).

## Mentions légales {#legal}

Le dépôt ne contient que le code et la documentation propres au projet. Il
vous faut votre propre copie de chaque jeu. Les exécutables et les ressources
des jeux, le code C généré (`games/*/gen/`) ne sont jamais commités ; les
captures d'écran montrent les jeux en fonctionnement.
