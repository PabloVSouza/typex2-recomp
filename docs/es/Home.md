<!-- translated from docs/Home.md at 94cebc6 -->

# Documentación de typex2-recomp

> **Traducción a fecha de 2026-12-17.** Puede que esta página no esté al día: la [página en inglés](../Home.md) es la referencia más precisa y actual. <!-- i18n-notice -->

typex2-recomp convierte los juegos arcade Taito Type X2, que son programas
x86 de 32 bits para Windows XP, en programas nativos para macOS y Android. Es
recompilación estática, no emulación:
- `x2recomp` traduce el `game.exe` del juego a C, una sola vez y por adelantado.
- Un runtime en C proporciona lo que el juego espera de Windows: memoria,
  hilos, Win32, Direct3D 9, D3DX, DirectSound, DirectShow y la placa de E/S
  del arcade.

Después, cada juego se ejecuta de una de estas dos formas:
- una app independiente (SDL3; en Android la abre ES-DE);
- un core de RetroArch que contiene todos los juegos compatibles.

### Comparado con TeknoParrot {#compared-with-teknoparrot}

| | TeknoParrot / OpenParrot | typex2-recomp |
|---|---|---|
| Cómo | Ejecuta el `game.exe` original en Windows y emula a su alrededor el hardware de la recreativa (placa de E/S, dongle, servicio NESiCAxLive) | Traduce `game.exe` a código nativo una vez; reimplementa Windows, Direct3D 9, el sonido y el hardware de la recreativa |
| Funciona en | PC con Windows (x86) | Android (ARM), macOS (Apple Silicon); también hay versiones para Windows y Linux |
| Gráficos | El Direct3D del propio PC | Vulkan, Metal u OpenGL, a través de nuestro Direct3D 9 |
| Front ends | Su propio launcher | Su propio launcher y app, RetroArch, ES-DE |
| Juegos | Cientos, de muchos PC arcade | Los portados aquí ([Estado de los juegos](Game-Status.md)); cada uno requiere su propio trabajo |
| Archivos del juego | Tus propios volcados | Tus propios volcados; funcionan los volcados en formato TeknoParrot |

Donde TeknoParrot necesita sustituir una pieza de la recreativa, este
proyecto también, escrita a partir del propio código del juego: las placas JVS
y "FAST I/O", el lector de tarjetas NESiCA y el cliente NESiCAxLive
([Arquitectura](Architecture.md)).

## Páginas {#pages}

| Página | Qué trata |
|---|---|
| [Estado de los juegos](Game-Status.md) | El estado de cada juego de Type X / X+ y Type X2, y los próximos candidatos |
| [Problemas conocidos](Known-Issues.md) | Lo que aún no funciona en la versión actual |
| [Launcher](Launcher.md) | La app de escritorio: jugar, exportar para Android / RetroArch, herramientas de compilación descargadas |
| [Hardware](Hardware.md) | Las placas Type X y Type X2, y cómo las sustituye el runtime |
| [Compilar desde el código fuente](Building.md) | Compilaciones de escritorio, herramientas, cómo contribuir, versiones |
| [Arquitectura](Architecture.md) | Funcionamiento interno del recompilador y del runtime |
| [Portar un juego](Porting-a-Game.md) | Pasos para poner en marcha un juego nuevo |
| [Controles](Controls.md) | Teclado, mandos, `X2_PAD` / `X2_INPUT`, la disposición de cada juego |
| [Estados guardados](Save-States.md) | Guardar y cargar un momento de un combate, y sus límites |
| [Android y RetroArch](Android-and-RetroArch.md) | Compilación, instalación, ES-DE, trabajo de rendimiento |
| [Depuración](Debugging.md) | Métodos que encontraron fallos anteriores, y los interruptores de depuración |
| [Registro de avances](Progress-Log.md) | Qué cambió, hito a hito |
| [Propuesta: compilar en el dispositivo](On-Device-Builds.md) | Una cuestión abierta: una app de Android autónoma que recompile los juegos ella misma |

Páginas de los juegos:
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

## Inicio rápido {#quick-start}

Jugadores: el [README](../../README.md) del repositorio (descarga, primeros
pasos), luego [Android y RetroArch](Android-and-RetroArch.md) y
[Controles](Controls.md). Desarrolladores: [Compilar desde el código
fuente](Building.md), y la lista completa de interruptores `X2_*` en
[Depuración](Debugging.md#switches). Las reglas para colaboradores y agentes
de programación están en [CLAUDE.md](../../CLAUDE.md).

## Aviso legal {#legal}

El repositorio solo contiene el código y la documentación propios del
proyecto. Necesitas tu propia copia de cada juego. Los ejecutables de los
juegos, sus recursos y el código C generado (`games/*/gen/`) nunca se suben al
repositorio; las capturas de pantalla muestran los juegos en funcionamiento.
