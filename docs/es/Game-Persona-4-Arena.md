<!-- translated from docs/Game-Persona-4-Arena.md at 733af81 -->

# Persona 4 The Ultimate in Mayonaka Arena

> **Traducción a fecha de 2026-12-23.** Puede que esta página no esté al día: la [página en inglés](../Game-Persona-4-Arena.md) es la referencia más precisa y actual. <!-- i18n-notice -->

![Persona 4 The Ultimate in Mayonaka Arena, ejecutándose en typex2-recomp](../images/p4u.jpg)

| | |
|---|---|
| Placa | Type X2, NESiCAxLive (Atlus / Arc System Works; esta versión: 1.03, 2012/9/20) |
| id en `games/` | `p4u` |
| Estado | **Jugable** en macOS y en la app de Android: modo attract con sus vídeos, título, moneda / start, selección de personaje, selección de color, combates con sonido, el menú de test. Los combates van a 60 fps en la tablet de pruebas (unos 8.5 ms de trabajo del juego por frame); RetroArch aún no se ha probado. |
| Ejecutable | `game.exe` (funcionan los volcados en formato TeknoParrot) |
| SHA-256 probado | `c05040a80dc4573dc5b6aee436175f7afffdfacf688cb10659f33c7f803d0326` (`game.exe`); ver [ejecutables probados](Game-Status.md#tested-executables) |
| Resoluciones | 1280×768 (HD); 640×480 (SD: la imagen 5:3 entre bandas) |
| Necesita | su clave de descifrado: el launcher la descarga en `TypeXmulti/txac/` ([Launcher](Launcher.md#decryption-keys)) |

## Controles {#controls}

A B C D (ataque débil y fuerte, persona débil y fuerte) en SHOT1-4 de la
recreativa en fila, como BlazBlue (el INPUT DEVICE TEST del menú de test muestra
los botones 1-5): los mandos reciben la disposición de BlazBlue y `X2_PAD` usa
los números 1-4. La tarjeta How to Play del juego los dibuja como A C sobre B D.
El menú de test se abre con el interruptor de test (F2, o mantén pulsado
Select). [Controles](Controls.md).

## Qué necesitó {#what-it-needed}

- **XACT 3**, el motor de sonido de Microsoft, que el juego crea mediante COM:
  `hle/xact.c` lee los ajustes globales, los sound banks (cues, sonidos,
  pistas, eventos de onda, variaciones) y los wave banks en memoria (MS ADPCM),
  y mezcla los cues en la salida de DirectSound. Los bancos vienen en archivos
  `.pac` (`FPAC`: un wave bank y un sound bank cada uno).
- **Su cliente NESiCAxLive** responde a más cosas que el de KOF 2002 UM: cada
  respuesta empieza con un estado que el juego comprueba (1 = ok), el saludo no
  lleva `card_id` (la clave sola ya significa una tarjeta, lo que lleva a
  MSXML 4), el estado de la tarjeta (petición 0x2) recibe "sin tarjeta" (0x106),
  el inicio de partida (0x4) recibe 0x110 y el registro de ingresos (0x1d)
  recibe 0x124 con los primeros 8 bytes de la petición repetidos. Después el
  juego funciona sin conexión ("NESiCA can't be used"). Sus escenas esperan
  hasta que la cola de tareas de NESiCA está vacía, así que una petición sin su
  respuesta deja la pantalla en negro.
- **Su clave de descifrado.** Los scripts de los personajes y otros datos están
  cifrados con TXAC; la clave pertenece a la recreativa, no al volcado. El
  proyecto no contiene ninguna clave: el launcher la descarga (ver arriba).
- **Piezas de Windows:** `d3dx9_40.dll`, `CreateFontA` (una fuente real: un
  handle sustituto dejaba a `GetGlyphOutline` sin fuente y el juego lanzaba
  `bad_alloc`), base64 en `crypt32.dll`, archivos de fuentes privados
  (`AddFontResourceExA`: las fuentes Rodin y Skip del juego no están en la
  carpeta, las sustituyen fuentes del sistema).
- **Texturas de volumen** (`D3DXCreateVolumeTextureFromFileInMemoryEx`, un
  archivo DXT1 de 128×128×8): algunos escenarios cargan una, entre ellos el
  estudio de televisión. Antes de que se admitieran los volúmenes, la carga
  fallaba y el juego se colgaba al usar la textura, al principio del escenario
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)).

## Problemas conocidos {#known-issues}

- Sus propias fuentes (FOT-NewRodinPro, FOT-Skip) no están en el volcado: el
  texto de los menús usa una fuente del sistema.
- XACT: las curvas RPC, los efectos DSP y las transiciones de música aún no
  están hechos.
