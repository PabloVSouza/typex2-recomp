<!-- translated from docs/Hardware.md at 94cebc6 -->

# Hardware

> **Traducción a fecha de 2026-12-17.** Puede que esta página no esté al día: la [página en inglés](../Hardware.md) es la referencia más precisa y actual. <!-- i18n-notice -->

## Dispositivos de prueba {#test-devices}

Todas las cifras de estado y rendimiento de esta documentación se midieron en
estas dos máquinas:

| Dispositivo | Detalles | Uso |
|---|---|---|
| Mac con Apple M3 Pro | macOS, OpenGL 3.3 a través de la compilación independiente con SDL3 | Desarrollo, capturas de regresión, pruebas sin pantalla |
| Samsung Galaxy Tab A11, 8 GB de RAM / 128 GB (SM-X130) | MediaTek Helio G99: 2 núcleos grandes + 6 pequeños, Mali-G57 MC2 (GLES 3.2, sin S3TC), Android 16 | Rendimiento en Android: RetroArch (driver `gl`) y la app independiente, lanzados desde ES-DE |

La tablet es un dispositivo modesto de gama media, así que "60 fps en la tablet"
deja margen en la mayoría de los móviles actuales. Las GPU más rápidas también
deberían superar los escenarios que aquí dependen de la GPU, como algunos
escenarios de SSF4 AE a 50-55 fps.

## Placas originales {#original-boards}

Las especificaciones proceden del artículo de Wikipedia
[Taito Type X](https://en.wikipedia.org/wiki/Taito_Type_X).

### Type X / Type X+ (2004–) {#type-x--type-x-2004}

| | |
|---|---|
| SO | Windows XP Embedded |
| CPU | Intel Celeron 2.5 GHz (hasta un Pentium 4 3.0 GHz) |
| Chipset | Intel 865G |
| RAM | 256 MB DDR (hasta 2 GB) |
| GPU | AGP 8x: ATI Radeon 9600 SE / 9600 XT / X700 PRO |
| Almacenamiento | Disco duro PATA / SATA |

Type X+ es la misma placa con una tarjeta gráfica más potente.

### Type X2 (2007–2015) {#type-x2-20072015}

| | |
|---|---|
| SO | Windows XP Embedded |
| CPU | LGA 775: Celeron D 352, Pentium 4 651, Core 2 Duo E6400 |
| Chipset | Intel Q965 + ICH8 |
| RAM | DDR2 667/800, 512 MB – 4 GB |
| GPU | PCIe x16: Radeon X1600 Pro / X1300 LE, GeForce 7900 GS / 7600 GS / 7300 GS |
| Salida de vídeo | 640×480, 1280×720, 1920×1080 |
| E/S | 1 JVS, 4 USB 2.0, serie, paralelo, PS/2, SATA |

Según Wikipedia, el software no se puede pasar entre Type X y Type X2 por las
diferencias de drivers de Windows XP Embedded. Aquí eso es irrelevante, ya que
los juegos ya no se ejecutan en Windows.

## Qué emula el runtime {#what-the-runtime-emulates}

| Parte de la máquina | En typex2-recomp |
|---|---|
| CPU x86 | Código recompilado a C; un hilo del anfitrión por cada hilo del juego, en paralelo. En ARM, las escrituras compartidas se ordenan para conservar la semántica de memoria de x86 (`X2_TSO`). |
| Windows XP | Implementaciones en el anfitrión de las funciones importadas: kernel32, user32, gdi32, criptografía de advapi32, ole32, winmm, stubs de Winsock (`runtime/src/hle/`). |
| GPU, Direct3D 9 | Objetos D3D9 / D3DX como objetos COM del anfitrión. Los frames se graban en el hilo del juego y se reproducen con OpenGL 3.3 / GLES 3.2. Los shaders se traducen a GLSL desde bytecode, ensamblador, código fuente HLSL o efectos compilados; el pipeline de función fija se convierte en shaders generados. |
| Sonido | DirectSound mezclado por el runtime, con salida a través de SDL3 o libretro. |
| Vídeos | Grafos de DirectShow decodificados con FFmpeg (WMV / WMA). |
| Placa de E/S JVS | Emulada en COM2 (`runtime/src/jvs.c`): direccionamiento, interruptores, monedas, analógicos, luces. También responde al saludo de controlador que BlazBlue CT envía antes de JVS. |
| Botones de test / servicio, monedero | Teclado, mando (Select = moneda, mantenlo pulsado para test) o controles táctiles en pantalla. |
| Disco duro | La carpeta del juego. Las partidas guardadas van donde el juego las escribe (`sv/`, `Ranking/`, ...). |
