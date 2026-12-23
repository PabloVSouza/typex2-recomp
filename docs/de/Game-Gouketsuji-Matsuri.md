<!-- translated from docs/Game-Gouketsuji-Matsuri.md at 733af81 -->

# Gouketsuji Ichizoku Matsuri Senzo Kuyou

> **Übersetzung vom Stand 2026-12-23.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Game-Gouketsuji-Matsuri.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

![Gouketsuji Ichizoku Matsuri Senzo Kuyou, in typex2-recomp](../images/goketsuji.jpg)

| | |
|---|---|
| Board | Type X2, NESiCAxLive (Atlus / Noise Factory; dieser Build: Version 1.0.1, 2011/12/1) |
| `games/`-ID | `goketsuji` |
| Status | **Spielbar** auf macOS und in der Android-App: Attract-Modus mit Introfilm, Münze / Start, Charakterauswahl, Kämpfe mit Ton und das Testmenü. Kämpfe laufen auf dem Test-Tablet mit 60 fps, in der App und im RetroArch-Core (dort ein geskripteter Kampf). |
| Programmdatei | `Game.exe` (Runtime und Launcher finden sie unabhängig von Groß- und Kleinschreibung). |
| Getestetes SHA-256 | `49efbf1cc34ce912eec5385224fdd0ea5be9736cd25cf2fb83e59fc5e3bb509d` (`Game.exe`); siehe [getestete Programmdateien](Game-Status.md#tested-executables) |
| Auflösungen | 640×480 |

## Steuerung {#controls}

Die eigenen BUTTON SETTINGS des Spiels legen schwachen / starken Schlag auf die
Automatentasten 1 und 2 und schwachen / starken Tritt auf 4 und 5, dieselben
Tasten wie A C über B D bei KOF, daher bekommen Pads die KOF-Belegung mit den
Tasten LP HP / LK HK. Jeder Spieler ist ein eigener I/O-Knoten; der Testschalter
(F2, oder Select gedrückt halten) öffnet das Testmenü, das auf Japanisch ist.
Belegungen: [Steuerung](Controls.md).

## Was nötig war {#what-it-needed}

- **iDmacDrv32.dll.** NESiCAxLive-Automaten lesen ihre Steuerung über Taitos
  "FAST I/O"-Board, das über Ordinalzahlen aus `iDmacDrv32.dll` geöffnet und
  als Register abgefragt wird: Knoten-Statuswörter bei 0x4000 / 0x4004 (beide
  Knoten müssen als verbunden gelten, sonst bleibt das Spiel bei FAST IO
  INITIALIZE ERROR stehen), ein Eingabewort pro Spieler bei 0x4120 / 0x41a0,
  Münzzähler bei 0x4140 / 0x41c0. `hle/idmac.c` liefert sie aus demselben
  Eingabezustand wie das JVS-Board (`jvs_get_switches`). `GetProcAddress` löst
  jetzt Ordinalzahlen auf.
- **setjmp / longjmp.** Das Task-System des Spiels beendet einen Task mit
  `longjmp` zurück zu seinem Scheduler. Der Recompiler erkennt MSVCs `_setjmp3`
  und paart jeden Aufruf davon mit einem Host-`setjmp` im selben Frame; wenn der
  Gast-`longjmp` zur Rücksprungadresse dieses Aufrufs springt, springt der
  Dispatcher den Host per `longjmp` dorthin (`X2_SETJMP`, `dispatch.c`). KOF XII,
  XIII, XIII Climax und SSF4 rufen `_setjmp3` ebenfalls auf (ihre Bilddecoder),
  ohne Folgen.
- **ID3DXSprite und ID3DXFont.** Alles wird mit `ID3DXSprite` gezeichnet
  (`hle/d3dx_sprite.c`: Bildschirm-Quads, die `Draw` einreiht und `End` über die
  Methoden des Devices zeichnet), das Testmenü mit `ID3DXFont`
  (`hle/d3dx_font.c`: Glyphen aus dem Schrift-Backend des Hosts in einer
  Atlas-Textur, als Sprites gezeichnet).
- **Der Introfilm.** Ein Sample Grabber, der RGB24 in der Größe des Films
  anfordert (er war fest auf KOF XIIs YV12 mit 1280×720 eingestellt: Das Spiel
  kopierte 720 Zeilen in eine Textur mit 480 Zeilen), ein `IVideoWindow` und
  `IMediaEvent::WaitForCompletion`, das das Ende erst am Ende meldet (es meldete
  sofort "fertig", also stoppte der Film nach einem Frame).
- **NESiCAxLive-Client.** Das Spiel sucht den Client über eine Named Pipe,
  Shared Memory und `HKLM\SOFTWARE\TAITO\NESiCAxLive`; ohne all das spielt es
  mit seinen Standardwerten. File Mappings und die breiten Registry-Aufrufe sind
  dafür implementiert.
- **Sound-Puffer als Byte-Ringe.** Musik und Stimmen strömen in Stücken von
  22050 Bytes in DirectSound-Puffer von 56447 Bytes (16 Bit Stereo) und 14111
  Bytes (16 Bit Mono), Größen, die keine ganzen Frames sind, an Offsets, die um
  die Puffergröße umbrechen. Nach jedem Umbruch beginnen die Frames ein paar
  Bytes weiter; `hle/dsound.c` folgt dem (`phase`) und liest Frames über das Ende
  des Puffers hinweg. Sie von frame-ausgerichteten Offsets zu lesen klang wie
  Breitbandrauschen ([#13](https://github.com/PabloVSouza/typex2-recomp/issues/13)).
- **Einstellungen.** `Debug.ini` wird mit `GetPrivateProfileIntW` /
  `WritePrivateProfileStringW` gelesen (und vom Testmenü geschrieben).
- **Groß-/Kleinschreibung.** Das Spiel fragt in seinem Ordner `Data/Effect`
  nach `data\effect\...`: Auf Speicher, der Groß- und Kleinschreibung
  unterscheidet (Android, Linux), werden Pfade ohne Beachtung der Schreibung
  zugeordnet.
- **60 fps in RetroArch** brauchten drei Änderungen (in Kämpfen lief es mit etwa 46):
  - Das Spiel baut jede Sprite-Gruppe in einem 2048x1024-Target in seiner eigenen
    Auflösung und kopiert es auf den Backbuffer, wobei es etwa 146 Mal pro Frame
    das Target wechselt. Ein größerer Backbuffer bringt keine Details, daher wird
    er mit 1x gerendert (`X2_BB_SCALE` hat weiterhin Vorrang): etwa 4 ms weniger
    GPU-Zeit pro Frame auf der Mali-G57 des Tablets.
  - Der Core spielt Frames auf einem eigenen Thread ab (alle Spiele), sodass diese
    Arbeit sich mit den Video- und Audio-Wartezeiten von RetroArch überlappt,
    statt sich zu addieren.
  - Der eigene Frame-Limiter des Spiels (seine Hauptschleife bei `0x4be530`
    wartet bis 15,78 ms nach dem vorigen Frame) ist im Core abgeschaltet: Er
    schwebte gegen RetroArchs Uhr (`X2_LIMITER=1` behält ihn).

## Bekannte Probleme {#known-issues}
