<!-- translated from docs/On-Device-Builds.md at 94cebc6 -->

# Vorschlag: Spiele auf dem Android-Gerät bauen

> **Übersetzung vom Stand 2026-12-17.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../On-Device-Builds.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

**Status: offen, noch zu entscheiden.** Dies ist eine mögliche Richtung, keine
geplante Arbeit: Wir müssen entscheiden, ob wir diesen Weg gehen wollen.
Meinungen sind willkommen auf [Discord](https://discord.gg/bEQYMsEe9A) oder in den
[GitHub-Issues](https://github.com/PabloVSouza/typex2-recomp/issues).

## Die Idee {#the-idea}

Heute gelangt ein Spiel über einen Computer auf Android: Der [Launcher](Launcher.md)
rekompiliert es dort und exportiert den RetroArch-Core oder die App, die dann
auf das Gerät kopiert wird. Eine eigenständige Android-App würde alles auf dem
Gerät erledigen: die Spielordner finden, jedes Spiel rekompilieren, das
Ergebnis kompilieren und es spielen, ganz ohne Computer.

## Was es braucht {#what-it-takes}

- **Der Recompiler auf Android.** `x2recomp` (C++20 und Capstone) und die
  Runtime-Bibliotheken (Runtime, glslang, FFmpeg) lassen sich problemlos für
  Android cross-kompilieren. Die Runtime würde vorgebaut in der App
  mitgeliefert, sodass das Gerät nur den generierten C-Code jedes Spiels
  kompiliert und linkt.
- **Ein C-Compiler auf dem Gerät.** Die App bringt für Android gebautes clang
  und lld mit, etwa 150-250 MB (Teil der App oder bei der ersten Nutzung
  heruntergeladen). Android erlaubt einer App nicht, Programme aus ihrem
  beschreibbaren Speicher auszuführen, deshalb werden sie als native
  Bibliotheken der App ausgeliefert (`lib*.so` im APK, ausgeführt aus dem
  Ordner für native Bibliotheken), wie es Termux macht.
- **Laden des Gebauten.** Die App lädt die Spielbibliothek, die sie kompiliert
  hat, aus ihrem eigenen Speicher, was Android erlaubt.
- **Die Oberfläche.** Das Frontend des Launchers ließe sich wahrscheinlich
  übernehmen: Tauri 2 läuft auf Android. Das Lesen der Spielordner braucht
  weitreichenden Speicherzugriff, den die aktuelle App bereits hat.
- **RetroArch.** Ein auf dem Gerät gebauter Core muss trotzdem von Hand
  installiert werden (Load Core → Install or Restore a Core): Die Ordner von
  RetroArch sind für andere Apps privat. Die eigenständige App, die direkt
  lädt, was sie baut, ist das naheliegende Ziel.

## Das Risiko: Build-Zeit auf dem Gerät {#the-risk-build-time-on-the-device}

Der generierte C-Code jedes Spiels umfasst 24-75 MB (KOF '98 UM und BlazBlue CT
am kleinsten, KOF MI und SSF4 am größten). Ein Apple M3 Pro kompiliert ein
Spiel in ein bis zwei Minuten. Das Testtablet (Helio G99: 2 schnelle Kerne,
6 langsame, 8 GB) dürfte 15-30-mal langsamer sein: geschätzt **30-60 Minuten
oder mehr pro Spiel**. Das Tablet würde heiß werden und drosseln, und der
Arbeitsspeicher begrenzt, wie viele Compiler gleichzeitig laufen können. Eine
niedrigere Optimierungsstufe baut schneller, aber das Spiel läuft langsamer;
das zählt auf einem Gerät, das die 60 fps gerade so hält.

## Aufwand {#cost}

Einige Wochen Arbeit, größtenteils für das Paketieren des Compilers und den
Build-Ablauf auf dem Gerät, mit der Build-Zeit als offenem Risiko.

## Vor der Entscheidung {#before-deciding}

Eine Messung von einem Tag: clang für das Tablet bauen, den generierten C-Code
eines Spiels dort kompilieren und die Zeit (und den Spitzenspeicher) bei den
Optimierungsstufen messen, die wir verwenden. Unter etwa 20-30 Minuten pro
Spiel lohnt sich der Rest; bei Stunden wird die Idee verworfen.
