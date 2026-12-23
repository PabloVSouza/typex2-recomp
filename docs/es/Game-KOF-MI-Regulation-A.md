<!-- translated from docs/Game-KOF-MI-Regulation-A.md at 733af81 -->

# The King of Fighters: Maximum Impact Regulation A

> **Traducción a fecha de 2026-12-23.** Puede que esta página no esté al día: la [página en inglés](../Game-KOF-MI-Regulation-A.md) es la referencia más precisa y actual. <!-- i18n-notice -->

![The King of Fighters: Maximum Impact Regulation A, ejecutándose en typex2-recomp](../images/kofmira.jpg)

| | |
|---|---|
| Placa | Type X2 (2007, SNK Playmore) |
| id en `games/` | `kofmira` |
| Estado | **Jugable** en macOS y en la app de Android: vídeo de apertura, demo attract, menú de test, selección de personaje y combates. En RetroArch, combates (automatizados: tres personajes, colores y orden) a 60 fps. |
| Ejecutable | `game.exe` (PE32, imagen de 28 MB; motor RenderWare; datos en `data/`, `diskimg/`) |
| SHA-256 probado | `cc40c926e19f17dd373c87a3d83120cb6c22c2f3ca9b492e28a6178813f6256f` (`game.exe`); ver [ejecutables probados](Game-Status.md#tested-executables) |
| Resoluciones | 640×480 |

## Controles {#controls}

El mismo panel y la misma disposición por defecto que [KOF XII](Game-KOF-XII.md).
El INPUT TEST del juego confirma A B C D en SHOT1, SHOT4, SHOT2 y SHOT5 de la
recreativa.

**Menú de test.** Arriba y abajo eligen, izquierda y derecha cambian un valor.
En las subpáginas (comprobado en GAME SETTING), SAVE&EXIT y EXIT solo
responden a **C** (SHOT2 de la recreativa), no a A, Start ni al interruptor de
test: con A no pasa nada. SAVE&EXIT escribe los ajustes en `OptionData` en la
carpeta del juego, que se vuelve a leer al arrancar.

## Qué necesitó {#what-it-needed}

- **Ritmo de frames.** El bucle principal (0x40a8b0) da vueltas sobre
  `timeGetTime` y ejecuta un frame cada vez que los ms transcurridos × 60
  superan 1000. Frente al reloj de la pantalla, eso ejecutaba de vez en cuando
  dos frames seguidos: en Android un tercio de los frames de las pantallas de
  selección y de la escena previa al combate llegaban tarde (12-17 de 120 tras
  la corrección). Un parche de bytes en `lift.rs` hace que ejecute un frame por
  pasada.

- **El runtime de C como DLL.** Enlaza `MSVCR80.dll` en lugar de llevar la CRT
  dentro del ejecutable. `hle/msvcrt.c` implementa sus 93 importaciones. Dos de
  ellas (`_acmdln`, `_adjust_fdiv`) son variables, que el cargador ahora enlaza
  como importaciones de datos.
- **Direct3D 8.** El juego renderiza con D3D8. `hle/d3d9.c` tiene una capa D3D8
  sobre la implementación de D3D9:
  - IDirect3D8 / IDirect3DDevice8 y las vtables de texturas y superficies de
    D3D8;
  - vertex shaders a partir de los tokens de declaración de D3D8 (registros de
    entrada asignados mediante instrucciones `dcl` insertadas);
  - estados de sampler fijados a través de los estados de etapas de textura;
  - `SetIndices` con un vértice base, `CopyRects`;
  - state blocks basados en tokens.
- **Vídeos en overlay de DirectDraw.** El vídeo de apertura se reproduce en una
  superficie overlay YUY2: `hle/ddraw.c` proporciona las superficies y el
  intercambio. El overlay se dibuja sobre el frame en `Present` y desaparece
  cuando el juego lo libera.
- **Recompilador:**
  - ahora se descubre el código de una segunda sección (`PSFD00`, el middleware
    de vídeo);
  - instrucciones MMX / SSE2 de saturación, promedio, multiplicación-suma,
    empaquetado y reordenación de palabras, usadas por el decodificador de
    vídeo;
  - `pushf` / `popf` de 16 bits (una comprobación de CPUID).
- **Archivos:** lectura de WAV con `mmio*`, y rutas relativas a la unidad
  (`C:data\x.bmp`, el sistema de archivos de RenderWare).
- **Memoria:** las superficies se liberan al soltarlas. El juego crea una
  superficie de imagen en cada frame.
- **Sonidos de golpe:** el juego reproduce cada sonido desde un conjunto de
  buffers duplicados, una y otra vez solo con `Play`. En DirectSound, un buffer
  de un solo disparo que se reprodujo hasta el final tiene el cursor de vuelta
  al principio; si se quedaba al final, más de la mitad de los golpes de un
  combate no sonaban
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)). Los fallos
  de `mmioOpen` del registro son el juego probando un archivo más allá del
  último de cada carpeta de sonidos: no falta nada.

## Problemas conocidos {#known-issues}

- Android: el vídeo de apertura y el modo attract van a 60 fps en la tablet de pruebas (RetroArch y la app, Vulkan y GL). Los combates automatizados en RetroArch (`X2_INPUT`: moneda, start, tres personajes con sus colores, el orden con A B C) van a 59.5-60.5 fps con 13-17 frames tardíos de cada 120; los frames del hilo del juego llegan a 15-23 ms, cerca del límite. El inicio del combate carga en un frame de alrededor de 1 s, y cada siguiente miembro del equipo en 0.3-0.5 s: sobre todo la carga propia del juego.
- En raras ocasiones, el efecto blanco de guardia (bloqueo) se dibuja como una forma negra durante un instante. Un jugador lo vio
  en Windows tanto con Vulkan como con OpenGL ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12));
  no se ha reproducido en combates automatizados largos en macOS, y aún no hay captura.
- En el runtime de C, `longjmp` y el despacho de excepciones C++ / SEH no están
  soportados; se detienen con un error con nombre.
