<!-- translated from docs/Game-Persona-4-Arena.md at 733af81 -->

# Persona 4 The Ultimate in Mayonaka Arena

> **Übersetzung vom Stand 2026-12-23.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Game-Persona-4-Arena.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

![Persona 4 The Ultimate in Mayonaka Arena, in typex2-recomp](../images/p4u.jpg)

| | |
|---|---|
| Board | Type X2, NESiCAxLive (Atlus / Arc System Works; dieser Build: Version 1.03, 2012/9/20) |
| `games/`-ID | `p4u` |
| Status | **Spielbar** auf macOS und in der Android-App: Attract-Modus mit seinen Filmen, Titel, Münze / Start, Charakterauswahl, Farbauswahl, Kämpfe mit Ton, das Testmenü. Kämpfe laufen auf dem Test-Tablet mit 60 fps (etwa 8,5 ms Spielarbeit pro Frame); RetroArch noch nicht getestet. |
| Programmdatei | `game.exe` (Dumps im TeknoParrot-Format funktionieren) |
| Getestetes SHA-256 | `c05040a80dc4573dc5b6aee436175f7afffdfacf688cb10659f33c7f803d0326` (`game.exe`); siehe [getestete Programmdateien](Game-Status.md#tested-executables) |
| Auflösungen | 1280×768 (HD); 640×480 (SD: das 5:3-Bild zwischen Balken) |
| Benötigt | seinen Entschlüsselungsschlüssel: Der Launcher lädt ihn nach `TypeXmulti/txac/` herunter ([Launcher](Launcher.md#decryption-keys)) |

## Steuerung {#controls}

A B C D (schwacher und starker Angriff, schwache und starke Persona) auf den
Automatentasten SHOT1-4 in einer Reihe, wie bei BlazBlue (der INPUT DEVICE TEST
des Testmenüs zeigt die Tasten 1-5): Pads bekommen die Belegung von BlazBlue und
`X2_PAD` verwendet die Nummern 1-4. Die How-to-Play-Karte des Spiels zeichnet sie
als A C über B D. Das Testmenü öffnet sich mit dem Testschalter (F2, oder Select
gedrückt halten). [Steuerung](Controls.md).

## Was nötig war {#what-it-needed}

- **XACT 3**, Microsofts Sound-Engine, die das Spiel über COM erzeugt:
  `hle/xact.c` liest die globalen Einstellungen, die Sound Banks (Cues, Sounds,
  Tracks, Wave-Events, Variationen) und die Wave Banks im Speicher (MS ADPCM) und
  mischt die Cues in die DirectSound-Ausgabe. Die Banks kommen in `.pac`-Dateien
  (`FPAC`: je eine Wave Bank und eine Sound Bank).
- **Sein NESiCAxLive-Client** beantwortet mehr als der von KOF 2002 UM: Jede
  Antwort beginnt mit einem Status, den das Spiel prüft (1 = ok), das Hallo trägt
  keine `card_id` (der Schlüssel allein bedeutet eine Karte, was zu MSXML 4 führt),
  der Kartenstatus (Anfrage 0x2) bekommt "keine Karte" (0x106), der Spielstart (0x4)
  bekommt 0x110 und das Einnahmenprotokoll (0x1d) bekommt 0x124 mit den ersten
  8 Bytes der Anfrage als Echo. Das Spiel läuft dann offline ("NESiCA can't be
  used"). Seine Szenen warten, bis die NESiCA-Task-Warteschlange leer ist, also
  lässt eine Anfrage ohne Antwort den Bildschirm schwarz.
- **Sein Entschlüsselungsschlüssel.** Die Charakter-Skripte und andere Daten sind
  TXAC-verschlüsselt; der Schlüssel gehört zum Automaten, nicht zum Dump. Das
  Projekt enthält keinen Schlüssel: Der Launcher lädt ihn herunter (siehe oben).
- **Windows-Teile:** `d3dx9_40.dll`, `CreateFontA` (eine echte Schrift: ein
  Platzhalter-Handle ließ `GetGlyphOutline` ohne Schrift, und das Spiel warf
  `bad_alloc`), base64 in `crypt32.dll`, private Schriftdateien
  (`AddFontResourceExA`: die Schriften Rodin und Skip des Spiels liegen nicht im
  Ordner, Systemschriften springen ein).
- **Volumentexturen** (`D3DXCreateVolumeTextureFromFileInMemoryEx`, eine
  128×128×8-DXT1-Datei): Einige Stages laden eine, darunter das TV-Studio. Bevor
  Volumen unterstützt wurden, schlug das Laden fehl und das Spiel stürzte ab, als es
  die Textur benutzte, zu Beginn der Stage
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)).

## Bekannte Probleme {#known-issues}

- Seine eigenen Schriften (FOT-NewRodinPro, FOT-Skip) sind nicht im Dump: Menütext
  verwendet eine Systemschrift.
- XACT: RPC-Kurven, DSP-Effekte und Musikübergänge sind noch nicht umgesetzt.
