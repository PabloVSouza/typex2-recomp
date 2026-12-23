<!-- translated from docs/Game-KOF-XIII.md at 733af81 -->

# The King of Fighters XIII

> **Übersetzung vom Stand 2026-12-23.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Game-KOF-XIII.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

![The King of Fighters XIII, in typex2-recomp](../images/kof13.jpg)

| | |
|---|---|
| Board | Type X2 (2010, SNK Playmore) |
| `games/`-ID | `kof13` |
| Status | **Spielbar** auf macOS, in der Android-App und in RetroArch auf Android |
| Programmdatei | `game.exe` (entpackte Datenordner: `bg/`, `fighter/`, `ui/`, ...) |
| Getestetes SHA-256 | `48bd1c15976c65cdf059d0fe409af616ac5b443c855e8bf8c84382638ffe6007` (`game.exe`); siehe [getestete Programmdateien](Game-Status.md#tested-executables) |
| Auflösungen | 1280×768 |

## Steuerung {#controls}

Gleiches Panel wie bei [KOF XII](Game-KOF-XII.md): A B C D auf den Automatentasten
SHOT1, SHOT4, SHOT2 und SHOT5 (in der Reihenfolgeauswahl von XIII geprüft).

## Was nötig war {#what-it-needed}

- Natives zlib-`inflate_fast`, gemeinsam mit XII und Climax.
- GDI-Text, gerendert mit CoreText auf macOS und stb_truetype auf Android.
  Das stb_truetype-Backend findet eine CJK-Schrift für japanischen Text.
- Standardmäßig Englisch: Der Recompiler ändert den Werkseinstellungswert der
  Betreibereinstellungen (`0x43faf0`) von Japanisch auf Englisch. Eine im Testmenü
  gewählte Sprache (SYSTEM SETTINGS → LANGUAGE) wird gespeichert und hat Vorrang;
  eine Kopie, die bereits Japanisch gespeichert hat, behält es, bis es dort
  geändert wird.

## Bekannte Probleme {#known-issues}

- Keine bekannt.
