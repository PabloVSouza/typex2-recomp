<!-- translated from docs/Game-KOF-98-UM-FE.md at 733af81 -->

# The King of Fighters '98 Ultimate Match Final Edition

> **Übersetzung vom Stand 2026-12-23.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Game-KOF-98-UM-FE.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

![The King of Fighters '98 Ultimate Match Final Edition, in typex2-recomp](../images/kof98umfe.jpg)

| | |
|---|---|
| Board | Type X2, NESiCAxLive (SNK Playmore, 2011; dieser Build: Version 1.10, 2011/11/25) |
| `games/`-ID | `kof98umfe` |
| Status | **Spielbar** auf macOS und in der Android-App: Attract-Modus, Münze / Start, die NESiCA-Abfrage, How to Play, Modus-, Mitglieder- und Reihenfolgeauswahl, Kämpfe, das Testmenü. Kämpfe laufen auf dem Test-Tablet mit 60 fps (etwa 3 ms Spielarbeit pro Frame); RetroArch noch nicht getestet. |
| Programmdatei | `game.exe` (Dumps im TeknoParrot-Format funktionieren: die zusätzlichen Dateien im Ordner werden ignoriert) |
| Getestetes SHA-256 | `61948abaaabb1b4dba9fa443936978e053fef15b741d917f287fea0cb38190ca` (`game.exe`); siehe [getestete Programmdateien](Game-Status.md#tested-executables) |
| Auflösungen | 640×480 |

## Steuerung {#controls}

Das INPUT SETTING des Testmenüs legt leichten / starken Schlag auf die
Automatentasten A und B und leichten / starken Tritt auf D und E (der INPUT TEST
zeigt A-F auf SHOT1-6): die Belegung von KOF XII (SHOT1 SHOT2 über SHOT4 SHOT5),
daher bekommen Pads die KOF-Belegung und die Buchstaben a-d von `X2_PAD`
funktionieren wie in den anderen KOF-Spielen. Das Testmenü öffnet sich mit dem
Testschalter (F2, oder Select gedrückt halten). [Steuerung](Controls.md).

## Was nötig war {#what-it-needed}

Fast nichts Neues: Das Spiel ist wie KOF 2002 UM gebaut und nutzt dieselben
Teile.

- **I/O.** Die Steuerung kommt von Taitos FAST-I/O-Board (`iDmacDrv32.dll`, wie
  bei Goketsuji und KOF 2002 UM); das JVS-Gerät auf COM2 ist der
  NESiCA-Kartenleser (keine Karte). Die Client-Pipe von NESiCAxLive ist die von
  KOF 2002 UM (`hle/nesys.c`).
- **Shift-JIS.** Die NESiCA-Abfrage und das Testmenü sind japanischer Text,
  gezeichnet mit `GetGlyphOutlineA`: Das Spiel läuft mit Codepage 932, wie die
  anderen NESiCAxLive-Spiele.
- **BMP-Dateien in D3DX.** Die Logobildschirme sind 24-Bit-BMPs, geladen mit
  `D3DXCreateTextureFromFileExA`, das nur DDS und PNG las. Das Spiel fügt jede
  geladene Textur einer Liste hinzu, ohne das Ergebnis zu prüfen, also legte ein
  fehlgeschlagener Ladevorgang dort einen veralteten Zeiger ab (eine
  Palettentextur), der beim Wiederholen des Attract-Modus zweimal freigegeben
  wurde: ein Absturz nach etwa zwei Minuten. D3DX liest jetzt unkomprimierte BMPs
  (8, 24 und 32 Bit). KOF 2002 UM lädt dieselben Dateien und hatte denselben
  Absturz.

## Bekannte Probleme {#known-issues}

- Bei der Mitgliederauswahl wurden geskriptete Tastendrücke kürzer als etwa
  10 Frames verpasst (längere funktionieren).
