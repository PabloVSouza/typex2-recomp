<!-- translated from docs/Game-BlazBlue-CT.md at 733af81 -->

# BlazBlue: Calamity Trigger

> **Übersetzung vom Stand 2026-12-23.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Game-BlazBlue-CT.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

![BlazBlue: Calamity Trigger, in typex2-recomp](../images/bbct.jpg)

| | |
|---|---|
| Board | Type X2 (2008, Arc System Works) |
| `games/`-ID | `bbct` |
| Status | **Spielbar** auf macOS und unter Windows (Bericht eines Spielers mit 0.6.5: Windows 10, NVIDIA RTX 4060 Ti, [#6](https://github.com/PabloVSouza/typex2-recomp/issues/6)). **Spielbar, mit Problemen** in RetroArch auf Android: 60 fps im Attract-Modus und in Kämpfen, 0,3-0,7 s Pausen bei der Charakterauswahl und zu Kampfbeginn. Die Android-App ist nicht getestet. |
| Programmdatei | `game.exe`: die Arcade-`launcher.exe` mit geänderten Speicherpfaden (`d:\` → `sv\`); der Code ist identisch |
| Getestetes SHA-256 | `c4d35beddbdc2d86a2ff2b791c911bca9f31100fb7fa70dc05c9118c1c015c47` (`game.exe`); siehe [getestete Programmdateien](Game-Status.md#tested-executables) |
| Auflösungen | 1280×768 (HD); 640×480 (SD, ein 4:3-Bild) |

## Steuerung {#controls}

Gleiches Panel und gleiche Standardbelegung wie [Continuum Shift](Game-BlazBlue-CS.md).
Der Eingabetest bestätigt SHOT1-4 = A B C D.

## Was nötig war {#what-it-needed}

- **Handshake mit dem I/O-Board.** Vor JVS spricht das Spiel mit einem Controller
  auf dem I/O-Board: Pakete an Adresse 0 mit den Befehlen 0-8. Es erwartet ein
  Statusbyte und ein oder zwei Antwortbytes pro Befehl. Ohne Antwort zeigt es für
  immer "I/O ERROR". `jvs.c` antwortet, bis das Board eine JVS-Adresse hat.
- **Ein I/O-Thread, der sich selbst anhält.** Der I/O-Thread des Spiels hält sich
  jeden Frame selbst an und der Haupt-Thread setzt ihn fort, also muss
  `SuspendThread` auf dem aufrufenden Thread blockieren.
- **MSVC-Laufzeitprüfungen.** Dieser Build wurde mit `/RTC` kompiliert.
  `_RTC_CheckEsp` liest ZF aus dem Code, der es aufgerufen hat. Die
  "Flag-Importer" des Recompilers lassen die Aufrufstelle ihre Flags sichern und
  die aufgerufene Funktion sie neu laden. Eine fehlgeschlagene Prüfung endet in
  DebugBreak, gemeldet als "the game called DebugBreak".
- **Discovery.** Sie läuft bei verworfenen Lücken-Kandidaten nicht mehr endlos,
  was nur diese Programmdatei auslöste.
- **Native Sprite-RLE.** CTs eigene Version des Sprite-Decoders von Continuum
  Shift, die nur 4- und 1-Byte-Pixel kennt; pixelgleich.
- **Effekte.** Texturparameter beginnen mit NULL, wie in D3DX. CT beginnt
  manchmal einen Pass, bevor sein Loader eine Textur gesetzt hat. Früher wurde
  dabei der Objektindex des Effekts als Texturzeiger übergeben, was auf dem
  Tablet zu Kampfbeginn abstürzte.
- **Leere Textur-Slots.** Bangs Stage zeichnet Tempel, Pfosten und Ketten mit
  einem Shader, der eine Overlay-Textur nur dort anwendet, wo deren Alpha über 0
  liegt, und lässt den Slot des Overlays leer. Ein leerer Slot liest sich als
  transparentes Schwarz (er las sich als deckendes Schwarz, was sie als schwarze
  Silhouetten zeichnete).

## Bekannte Probleme {#known-issues}

- Auf dem Tablet pausiert der Kampfbeginn je nach Stage noch 0,3-0,6 s: Das Spiel
  lädt den Kampf (~900 Texturen, über 100 MB) in einem Frame. Das meiste davon ist
  inzwischen die eigene Arbeit des Spiels; der Renderer fügt unter 0,1 s hinzu
  (es waren 0,25 s, zusätzlich zu einem längeren Lade-Frame): Texturspeicher wird
  angelegt, während das Spiel lädt, Uploads in der Warteschlange kopieren ihre
  Daten nicht mehr, und der Befehlspuffer wächst ohne Kopien.
