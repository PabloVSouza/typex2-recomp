<!-- translated from docs/Hardware.md at 94cebc6 -->

# Hardware

> **Übersetzung vom Stand 2026-12-17.** Diese Seite ist möglicherweise nicht aktuell: Die [englische Seite](../Hardware.md) ist die genaueste und aktuellste Quelle. <!-- i18n-notice -->

## Testgeräte {#test-devices}

Alle Status- und Leistungsangaben in dieser Dokumentation wurden auf diesen
beiden Geräten gemessen:

| Gerät | Details | Verwendet für |
|---|---|---|
| Mac mit Apple M3 Pro | macOS, OpenGL 3.3 über den eigenständigen SDL3-Build | Entwicklung, Regressions-Screenshots, Headless-Testläufe |
| Samsung Galaxy Tab A11, 8 GB RAM / 128 GB (SM-X130) | MediaTek Helio G99: 2 große + 6 kleine Kerne, Mali-G57 MC2 (GLES 3.2, kein S3TC), Android 16 | Android-Leistung: RetroArch (`gl`-Treiber) und die eigenständige App, gestartet aus ES-DE |

Das Tablet ist ein bescheidenes Mittelklassegerät, „60 fps auf dem Tablet“
lässt auf den meisten aktuellen Smartphones also Reserven. Schnellere GPUs
sollten auch die Stages schaffen, die hier GPU-begrenzt sind, etwa einige
SSF4-AE-Stages mit 50-55 fps.

## Original-Boards {#original-boards}

Die Spezifikationen stammen aus dem Wikipedia-Artikel
[Taito Type X](https://en.wikipedia.org/wiki/Taito_Type_X).

### Type X / Type X+ (2004–) {#type-x--type-x-2004}

| | |
|---|---|
| Betriebssystem | Windows XP Embedded |
| CPU | Intel Celeron 2.5 GHz (bis zu einem Pentium 4 3.0 GHz) |
| Chipsatz | Intel 865G |
| RAM | 256 MB DDR (bis zu 2 GB) |
| GPU | AGP 8x: ATI Radeon 9600 SE / 9600 XT / X700 PRO |
| Speicher | PATA- / SATA-Festplatte |

Type X+ ist dasselbe Board mit einer stärkeren Grafikkarte.

### Type X2 (2007–2015) {#type-x2-20072015}

| | |
|---|---|
| Betriebssystem | Windows XP Embedded |
| CPU | LGA 775: Celeron D 352, Pentium 4 651, Core 2 Duo E6400 |
| Chipsatz | Intel Q965 + ICH8 |
| RAM | DDR2 667/800, 512 MB – 4 GB |
| GPU | PCIe x16: Radeon X1600 Pro / X1300 LE, GeForce 7900 GS / 7600 GS / 7300 GS |
| Videoausgang | 640×480, 1280×720, 1920×1080 |
| I/O | 1 JVS, 4 USB 2.0, seriell, parallel, PS/2, SATA |

Laut Wikipedia lässt sich Software nicht zwischen Type X und Type X2
übertragen, wegen Unterschieden bei den Treibern von Windows XP Embedded.
Das spielt hier keine Rolle, da die Spiele nicht mehr unter Windows laufen.

## Was die Runtime emuliert {#what-the-runtime-emulates}

| Teil des Automaten | In typex2-recomp |
|---|---|
| x86-CPU | Nach C rekompilierter Code; ein Host-Thread pro Guest-Thread, parallel ausgeführt. Auf ARM werden gemeinsam genutzte Schreibzugriffe geordnet, um die x86-Speichersemantik zu erhalten (`X2_TSO`). |
| Windows XP | Host-Implementierungen der importierten Funktionen: kernel32, user32, gdi32, advapi32-Krypto, ole32, winmm, Winsock-Stubs (`runtime/src/hle/`). |
| GPU, Direct3D 9 | D3D9- / D3DX-Objekte als Host-COM-Objekte. Frames werden im Spiel-Thread aufgezeichnet und mit OpenGL 3.3 / GLES 3.2 wiedergegeben. Shader werden aus Bytecode, Assembly, HLSL-Quelltext oder kompilierten Effekten nach GLSL übersetzt; die Fixed-Function-Pipeline wird zu generierten Shadern. |
| Sound | DirectSound, von der Runtime gemischt, Ausgabe über SDL3 oder libretro. |
| Filme | DirectShow-Graphen, mit FFmpeg dekodiert (WMV / WMA). |
| JVS-I/O-Board | Auf COM2 emuliert (`runtime/src/jvs.c`): Adressierung, Schalter, Münzen, Analogeingänge, Lampen. Es beantwortet auch den Controller-Handshake, den BlazBlue CT vor JVS sendet. |
| Test- / Service-Tasten, Münzeinwurf | Tastatur, Gamepad (Select = Münze, gedrückt halten für Test) oder Touch-Overlay. |
| Festplatte | Der Spielordner. Spielstände landen dort, wo das Spiel sie schreibt (`sv/`, `Ranking/`, ...). |
