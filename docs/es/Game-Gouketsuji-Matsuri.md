<!-- translated from docs/Game-Gouketsuji-Matsuri.md at 733af81 -->

# Gouketsuji Ichizoku Matsuri Senzo Kuyou

> **Traducción a fecha de 2026-12-23.** Puede que esta página no esté al día: la [página en inglés](../Game-Gouketsuji-Matsuri.md) es la referencia más precisa y actual. <!-- i18n-notice -->

![Gouketsuji Ichizoku Matsuri Senzo Kuyou, ejecutándose en typex2-recomp](../images/goketsuji.jpg)

| | |
|---|---|
| Placa | Type X2, NESiCAxLive (Atlus / Noise Factory; esta versión: 1.0.1, 2011/12/1) |
| id en `games/` | `goketsuji` |
| Estado | **Jugable** en macOS y en la app de Android: modo attract con su vídeo de apertura, moneda / start, selección de personaje, combates con sonido y el menú de test. Los combates van a 60 fps en la tablet de pruebas, en la app y en el core de RetroArch (allí, un combate automatizado). |
| Ejecutable | `Game.exe` (el runtime y el launcher lo encuentran sin importar mayúsculas y minúsculas). |
| SHA-256 probado | `49efbf1cc34ce912eec5385224fdd0ea5be9736cd25cf2fb83e59fc5e3bb509d` (`Game.exe`); ver [ejecutables probados](Game-Status.md#tested-executables) |
| Resoluciones | 640×480 |

## Controles {#controls}

El propio BUTTON SETTINGS del juego pone el puñetazo débil / fuerte en los
botones 1 y 2 de la recreativa y la patada débil / fuerte en el 4 y el 5, los
mismos botones que el A C sobre B D de KOF, así que los mandos reciben la
disposición de KOF con los botones llamados LP HP / LK HK. Cada jugador es un
nodo de E/S distinto; el interruptor de test (F2, o mantén pulsado Select) abre
el menú de test, que está en japonés. Disposiciones: [Controles](Controls.md).

## Qué necesitó {#what-it-needed}

- **iDmacDrv32.dll.** Las recreativas NESiCAxLive leen sus controles a través
  de la placa "FAST I/O" de Taito, abierta por ordinal desde `iDmacDrv32.dll` y
  consultada como registros: palabras de estado de nodo en 0x4000 / 0x4004
  (ambos nodos deben aparecer como conectados, o el juego se detiene en FAST IO
  INITIALIZE ERROR), una palabra de entradas por jugador en 0x4120 / 0x41a0, y
  contadores de monedas en 0x4140 / 0x41c0. `hle/idmac.c` las sirve desde el
  mismo estado de entradas que la placa JVS (`jvs_get_switches`).
  `GetProcAddress` ahora resuelve ordinales.
- **setjmp / longjmp.** El sistema de tareas del juego termina una tarea con un
  `longjmp` de vuelta a su planificador. El recompilador reconoce el `_setjmp3`
  de MSVC y empareja cada llamada con un `setjmp` del host en el mismo frame;
  cuando el `longjmp` del juego salta de vuelta a la dirección de retorno de esa
  llamada, el despachador hace `longjmp` del host hasta allí (`X2_SETJMP`,
  `dispatch.c`). KOF XII, XIII, XIII Climax y SSF4 también llaman a `_setjmp3`
  (sus decodificadores de imágenes), sin consecuencias.
- **ID3DXSprite e ID3DXFont.** Todo se dibuja con `ID3DXSprite`
  (`hle/d3dx_sprite.c`: quads en espacio de pantalla encolados por `Draw` y
  dibujados en `End` mediante los métodos del propio dispositivo), y el menú de
  test con `ID3DXFont` (`hle/d3dx_font.c`: glifos del backend de fuentes del
  host en una textura atlas, dibujados como sprites).
- **El vídeo de apertura.** Un sample grabber que pide RGB24 al tamaño del vídeo
  (estaba fijado al YV12 a 1280×720 de KOF XII: el juego copiaba 720 filas en
  una textura de 480 filas), un `IVideoWindow`, e
  `IMediaEvent::WaitForCompletion` informando de que ha terminado solo al final
  (decía "completado" enseguida, así que el vídeo se paraba tras un frame).
- **Cliente NESiCAxLive.** El juego busca el cliente mediante una named pipe,
  memoria compartida y `HKLM\SOFTWARE\TAITO\NESiCAxLive`; sin ninguno de ellos
  juega con sus valores por defecto. Para él se implementan los file mappings y
  las llamadas de registro en versión ancha (wide).
- **Buffers de sonido como anillos de bytes.** La música y las voces llegan en
  bloques de 22050 bytes a buffers de DirectSound de 56447 bytes (estéreo de 16
  bits) y 14111 bytes (mono de 16 bits), tamaños que no son frames enteros, en
  desplazamientos que dan la vuelta según el tamaño del buffer. Tras cada vuelta
  los frames empiezan unos bytes más adelante; `hle/dsound.c` lo sigue
  (`phase`) y lee frames a través del final del buffer. Leerlos desde
  desplazamientos alineados a frames sonaba como ruido de banda ancha
  ([#13](https://github.com/PabloVSouza/typex2-recomp/issues/13)).
- **Ajustes.** `Debug.ini` se lee (y el menú de test lo escribe) con
  `GetPrivateProfileIntW` / `WritePrivateProfileStringW`.
- **Mayúsculas y minúsculas.** El juego pide `data\effect\...` en su carpeta
  `Data/Effect`: en almacenamiento que distingue mayúsculas (Android, Linux) las
  rutas se comparan sin distinguirlas.
- **60 fps en RetroArch** requirieron tres cambios (iba a unos 46 en los
  combates):
  - El juego construye cada grupo de sprites en un target de 2048x1024 a su
    propia resolución y lo copia en el backbuffer, cambiando de target unas 146
    veces por frame. Un backbuffer más grande no añade detalle, así que se
    renderiza a 1x (`X2_BB_SCALE` sigue teniendo prioridad): unos 4 ms menos de
    tiempo de GPU por frame en la Mali-G57 de la tablet.
  - El core reproduce los frames en un hilo propio (todos los juegos), así que
    ese trabajo se solapa con las esperas de vídeo y audio de RetroArch en lugar
    de sumarse a ellas.
  - El limitador de frames propio del juego (su bucle principal en `0x4be530`
    espera hasta 15.78 ms después del frame anterior) está desactivado en el
    core: chocaba con el reloj de RetroArch (`X2_LIMITER=1` lo mantiene).

## Problemas conocidos {#known-issues}
