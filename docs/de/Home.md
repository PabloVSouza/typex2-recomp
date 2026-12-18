<!-- translated from docs/Home.md at 94cebc6 -->

# typex2-recomp-Dokumentation

> **Übersetzung vom Stand 2026-12-17.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Home.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

typex2-recomp macht aus Arcade-Spielen für Taitos Type X2, also 32-Bit-x86-Programmen
für Windows XP, native Programme für macOS und Android. Das ist statische
Rekompilierung, keine Emulation:
- `x2recomp` übersetzt die `game.exe` des Spiels nach C, einmal und im Voraus.
- Eine C-Runtime stellt bereit, was das Spiel von Windows erwartet: Speicher, Threads,
  Win32, Direct3D 9, D3DX, DirectSound, DirectShow und das I/O-Board des Automaten.

Jedes Spiel läuft danach auf eine von zwei Arten:
- als eigenständige App (SDL3; unter Android von ES-DE gestartet);
- als RetroArch-Core, der alle unterstützten Spiele enthält.

### Im Vergleich mit TeknoParrot {#compared-with-teknoparrot}

| | TeknoParrot / OpenParrot | typex2-recomp |
|---|---|---|
| Wie | Führt die originale `game.exe` unter Windows aus und emuliert die Hardware des Automaten drumherum (I/O-Board, Dongle, NESiCAxLive-Dienst) | Übersetzt `game.exe` einmal in nativen Code; implementiert Windows, Direct3D 9, Sound und die Hardware des Automaten neu |
| Läuft auf | Windows-PCs (x86) | Android (ARM), macOS (Apple Silicon); auch Builds für Windows und Linux |
| Grafik | Das Direct3D des PCs | Vulkan, Metal oder OpenGL, über unser Direct3D 9 |
| Frontends | Ein eigener Launcher | Ein eigener Launcher und eine eigene App, RetroArch, ES-DE |
| Spiele | Hunderte, auf vielen Arcade-PCs | Die hier portierten ([Spielstatus](Game-Status.md)); jedes braucht eigene Arbeit |
| Spieldateien | Ihre eigenen Dumps | Ihre eigenen Dumps; Dumps im TeknoParrot-Format funktionieren |

Wo TeknoParrot einen Ersatz für ein Teil des Automaten braucht, braucht ihn auch
dieses Projekt, geschrieben anhand des Codes des Spiels selbst: die JVS- und „FAST I/O“-Boards, den
NESiCA-Kartenleser, den NESiCAxLive-Client ([Architektur](Architecture.md)).

## Seiten {#pages}

| Seite | Inhalt |
|---|---|
| [Spielstatus](Game-Status.md) | Status jedes Spiels für Type X / X+ und Type X2 und die nächsten Kandidaten |
| [Bekannte Probleme](Known-Issues.md) | Was in der aktuellen Version noch nicht funktioniert |
| [Launcher](Launcher.md) | Die Desktop-App: spielen, für Android / RetroArch exportieren, heruntergeladene Build-Tools |
| [Hardware](Hardware.md) | Die Boards Type X und Type X2 und wie die Runtime sie ersetzt |
| [Aus dem Quellcode bauen](Building.md) | Desktop-Builds, Werkzeuge, Mitwirken, Releases |
| [Architektur](Architecture.md) | Interna von Recompiler und Runtime |
| [Ein Spiel portieren](Porting-a-Game.md) | Schritte, um ein neues Spiel zum Laufen zu bringen |
| [Steuerung](Controls.md) | Tastatur, Pads, `X2_PAD` / `X2_INPUT`, die Belegung jedes Spiels |
| [Save States](Save-States.md) | Einen Moment eines Kampfes speichern und laden, und die Grenzen |
| [Android und RetroArch](Android-and-RetroArch.md) | Bauen, Installieren, ES-DE, Performance-Arbeit |
| [Debugging](Debugging.md) | Methoden, die frühere Bugs gefunden haben, und die Debugging-Schalter |
| [Fortschrittsprotokoll](Progress-Log.md) | Was sich geändert hat, Meilenstein für Meilenstein |
| [Vorschlag: auf dem Gerät bauen](On-Device-Builds.md) | Eine offene Frage: eine eigenständige Android-App, die Spiele selbst rekompiliert |

Spielseiten:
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

## Schnellstart {#quick-start}

Spieler: das [README](../../README.md) des Repositorys (Download, erste
Schritte), dann [Android und RetroArch](Android-and-RetroArch.md) und
[Steuerung](Controls.md). Entwickler: [Aus dem Quellcode bauen](Building.md) und
die vollständige Liste der `X2_*`-Schalter unter [Debugging](Debugging.md#switches). Regeln
für Mitwirkende und Coding-Agents stehen in [CLAUDE.md](../../CLAUDE.md).

## Rechtliches {#legal}

Das Repository enthält nur den eigenen Code und die Dokumentation des Projekts. Sie brauchen
Ihre eigene Kopie jedes Spiels. Ausführbare Dateien der Spiele, Assets und generierter C-Code
(`games/*/gen/`) werden nie committet; die Screenshots zeigen die Spiele in Aktion.
