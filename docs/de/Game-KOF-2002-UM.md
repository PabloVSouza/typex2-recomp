<!-- translated from docs/Game-KOF-2002-UM.md at 733af81 -->

# The King of Fighters 2002 Unlimited Match

> **Übersetzung vom Stand 2026-12-23.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Game-KOF-2002-UM.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

![The King of Fighters 2002 Unlimited Match, in typex2-recomp](../images/kof2002um.jpg)

| | |
|---|---|
| Board | Type X2, NESiCAxLive (SNK Playmore, 2011; dieser Build: Version 1.20, 2011/11/24) |
| `games/`-ID | `kof2002um` |
| Status | **Spielbar** auf macOS und in der Android-App: Attract-Modus mit Ton, Münze / Start, How to Play, Team- und Reihenfolgeauswahl, Kämpfe, das Testmenü. Kämpfe laufen mit 60 fps in der App und im RetroArch-Core (dort ein geskripteter Kampf; etwa 1,3-1,9 ms Spielarbeit pro Frame auf dem Test-Tablet). |
| Programmdatei | `game.exe` (Dumps im TeknoParrot-Format funktionieren: die zusätzlichen DLLs im Ordner werden ignoriert) |
| Getestetes SHA-256 | `c13d0bc6cca568d5880ee9c6e9e14f5324c21e52e8798e84bcf1e9928a2ea28d` (`game.exe`); siehe [getestete Programmdateien](Game-Status.md#tested-executables) |
| Auflösungen | 640×480 |

## Steuerung {#controls}

A B C D liegen auf den Automatentasten SHOT1 SHOT4 SHOT2 SHOT5, wie bei KOF
XII: Das Testmenü nennt SHOT1-6 A-F, und die Werkseinstellung von INPUT SETTING,
„A D B E“, legt dorthin leichten Schlag, leichten Tritt, starken Schlag und
starken Tritt. Pads bekommen die KOF-Belegung, und die Buchstaben a-d von
`X2_PAD` folgen ihr. (Vor 0.10.3 schickte der Player A B C D auf SHOT1-4: Wer
INPUT SETTING zum Ausgleich auf „A B C D“ gestellt hat, kann dort wieder
DEFAULT wählen.) Das Testmenü öffnet sich mit dem Testschalter (F2, oder
Select gedrückt halten). [Steuerung](Controls.md).

## Was nötig war {#what-it-needed}

- **Der NESiCAxLive-Client.** Ohne ihn startet das Spiel nicht: Es verbindet
  sich mit der Pipe `\\.\pipe\nesys_games` und durchläuft eine Startsequenz von
  Anfragen (Server-Authentifizierung, Version, Netzwerkeinstellungen,
  Einnahmemodus, globale IP), von denen jede auf ihre Antwort wartet.
  `hle/nesys.c` ist dieser Client: Er beantwortet jede Anfrage mit dem
  Antworttyp, den das Spiel in das erwartete Ereignis umsetzt (gelesen aus dem
  Parser des Spiels bei `0x7b9e30` und seinen Startzuständen), mit leeren
  Nutzdaten (ein Automat ohne Netz), und meldet keine NESiCA-Karte (`card_id`
  leer), was das Spiel von seinen MSXML-4-Anfragen fernhält. Lesevorgänge auf der
  Pipe bleiben offen, bis eine Antwort existiert, wie der überlappende Leser des
  Spiels es erwartet. Die ganze Sequenz dauert unter einer Sekunde: Es gibt
  nichts zu warten oder zu überspringen.
- **Thread-IDs, bevor der Thread läuft.** libnesys findet jeden seiner
  Pipe-Threads in einer Tabelle anhand der ID, die `_beginthreadex` dort
  ablegte; `CreateThread` schreibt sie jetzt vor dem Start des Threads, wie
  Windows (ein Thread, der zuerst lief, beendete sich, und der Start hing etwa
  jedes achte Mal bei der Server-Authentifizierung).
- **Der NESiCA-Kartenleser**, ein zweites JVS-Gerät auf COM2: allgemeine
  Eingänge (`0x26`, keine Karte), Karte lesen (`0x61`) und `0x62`.
- **iDmacDrv32.dll ist cdecl.** Die Aufrufer räumen die Argumente vom Stack; die
  HLE tat das auch, was den Stack verschob (Gouketsuji überstand es zufällig).
- **Warten auf Handles, die kein Objekt sind, schlägt sofort fehl**
  (`WAIT_FAILED`), wie unter Windows: Das Spiel baut seine nie geöffnete
  Client-Verbindung ab, indem es auf deren Mutex wartet.
- **Ein aktuelles Verzeichnis.** Die Einstellungen des Testmenüs landen in
  `D:\Setting<Datum>.txt` (`drive_d/` im Spielordner); beim Start merkt sich das
  Spiel das aktuelle Verzeichnis, wechselt nach `d:\`, sucht `Setting*.txt`,
  `Ranking*.txt` und `CoinFile*.txt` über relative Namen und wechselt zurück.
  Der Player ignorierte den Wechsel, also lief die Suche im Spielordner, fand
  nichts, und jeder Start nahm die Standardwerte
  ([#22](https://github.com/PabloVSouza/typex2-recomp/issues/22)).
  `SetCurrentDirectory` wechselt jetzt, in vorhandene Ordner, wie unter
  Windows; KOF '98 UM und '98 UM FE machen es genauso.
- **Eine leere Glyphe hat 0 Bytes und ist kein Fehler.** Das Spiel bemisst seine
  Textpuffer mit `GetGlyphOutlineA`; `GDI_ERROR` für ein Leerzeichen wurde zu
  einer 4-GB-Allokation und `std::bad_alloc`. `RaiseException` nennt jetzt einen
  geworfenen C++-Typ und die Aufrufkette des Gasts, bevor es anhält.
- **Windows-Teile:** `CreateFontIndirectA`, `GetTextMetricsA`,
  `GetGlyphOutlineA`, `D3DXCreateFontA`, das Debug-D3DX `d3dx9d_42.dll`,
  OLE-Automation-Strings und -Varianten (`SysAllocString`, `VariantClear`, ...),
  Named-Pipe-Aufrufe, `lstrlenW`, `IsDBCSLeadByte`.
- **Shift-JIS.** Die Statuszeilen des Startbildschirms sind Shift-JIS-Strings,
  mit `IsDBCSLeadByte` zerlegt und Zeichen für Zeichen mit `GetGlyphOutlineA`
  gezeichnet. Das Spiel sieht Codepage 932, wie auf dem japanischen Windows des
  Automaten (`cp932.c`).
- **BMP-Logos.** Der Attract-Modus lädt seine Logobildschirme aus 24-Bit-BMPs mit
  `D3DXCreateTextureFromFileExA`. D3DX las bis 0.7.7 nur DDS und PNG: Die
  fehlgeschlagenen Ladevorgänge ließen veraltete Texturzeiger in der Liste des
  Spiels, und der Attract-Modus stürzte nach etwa zweieinhalb Minuten ab
  (gefunden mit KOF '98 UM Final Edition, das genauso gebaut ist:
  [seine Seite](Game-KOF-98-UM-FE.md)).

## Bekannte Probleme {#known-issues}

- Der Startbildschirm meldet, dass die exklusive Steuerung von NESiCA nicht
  verarbeitet werden konnte (NESiCAの排他制御が処理できませんでした), und startet
  dann normal. Dieser Schritt liest die Karten-ID vom NESiCAxLive-Client, der keine
  Karte meldet: Mit einer Karte ginge das Spiel weiter zu XML-Anfragen über
  MSXML 4, das die Runtime nicht hat.
- Ranglisten und andere Netzwerkfunktionen von NESiCAxLive sind offline.
