<!-- translated from docs/On-Device-Builds.md at 94cebc6 -->

# Proposition : compiler les jeux sur l'appareil Android

> **Traduction à la date du 2026-12-17.** Cette page n'est peut-être pas à jour : la [page en anglais](../On-Device-Builds.md) est la référence la plus exacte et la plus récente. <!-- i18n-notice -->

**État : ouvert, à décider.** C'est une direction possible, pas un travail
prévu : il faut décider si c'est une voie que nous voulons suivre. Les avis
sont les bienvenus sur [Discord](https://discord.gg/bEQYMsEe9A) ou dans les
[issues GitHub](https://github.com/PabloVSouza/typex2-recomp/issues).

## L'idée {#the-idea}

Aujourd'hui, un jeu arrive sur Android en passant par un ordinateur : le
[launcher](Launcher.md) l'y recompile et exporte le core RetroArch ou
l'application, qui est ensuite copié sur l'appareil. Une application Android
autonome ferait tout sur l'appareil : trouver les dossiers des jeux,
recompiler chaque jeu, compiler le résultat et le lancer, sans aucun
ordinateur.

## Ce qu'il faut {#what-it-takes}

- **Le recompilateur sur Android.** `x2recomp` (C++20 et Capstone) et les
  bibliothèques du runtime (runtime, glslang, FFmpeg) se compilent en croisé
  pour Android sans difficulté. Le runtime serait livré précompilé dans
  l'application : l'appareil ne compilerait que le C généré de chaque jeu et
  en ferait l'édition des liens.
- **Un compilateur C sur l'appareil.** L'application embarque clang et lld
  compilés pour Android, environ 150-250 Mo (dans l'application, ou
  téléchargés à la première utilisation). Android ne permet pas à une
  application d'exécuter des programmes depuis son stockage inscriptible :
  ils sont donc livrés comme bibliothèques natives de l'application (`lib*.so`
  dans l'APK, exécutées depuis le dossier des bibliothèques natives), comme le
  fait Termux.
- **Charger ce qui a été compilé.** L'application charge la bibliothèque du
  jeu qu'elle a compilée depuis son propre stockage, ce qu'Android autorise.
- **L'interface.** Le front-end du launcher pourrait probablement être
  repris : Tauri 2 tourne sur Android. Lire les dossiers des jeux demande un
  accès étendu au stockage, que l'application actuelle a déjà.
- **RetroArch.** Un core compilé sur l'appareil doit toujours être installé à
  la main (Load Core → Install or Restore a Core) : les dossiers de RetroArch
  lui sont privés. L'application autonome, qui charge directement ce qu'elle
  compile, est la cible naturelle.

## Le risque : le temps de compilation sur l'appareil {#the-risk-build-time-on-the-device}

Le C généré de chaque jeu fait 24-75 Mo (KOF '98 UM et BlazBlue CT les plus
petits, KOF MI et SSF4 les plus gros). Un Apple M3 Pro compile un jeu en une
ou deux minutes. La tablette de test (Helio G99 : 2 cœurs rapides, 6 lents,
8 Go) devrait être 15 à 30 fois plus lente : environ **30-60 minutes ou plus
par jeu** selon l'estimation. La tablette chaufferait et ralentirait, et la
mémoire limite le nombre de compilateurs lancés en même temps. Un niveau
d'optimisation plus léger compile plus vite, mais le jeu tourne plus
lentement ; cela compte sur un appareil qui tient tout juste les 60 fps.

## Coût {#cost}

Quelques semaines de travail, surtout pour empaqueter le compilateur et pour
le processus de compilation sur l'appareil, avec le temps de compilation
comme risque ouvert.

## Avant de décider {#before-deciding}

Une mesure d'une journée : compiler clang pour la tablette, y compiler le C
généré d'un jeu, et le chronométrer (ainsi que son pic de mémoire) aux
niveaux d'optimisation que nous utilisons. Sous environ 20-30 minutes par
jeu, le reste vaut la peine ; s'il faut des heures, l'idée est abandonnée.
