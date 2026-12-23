<!-- translated from docs/Game-KOF-2002-UM.md at 733af81 -->

# The King of Fighters 2002 Unlimited Match

> **Traducción a fecha de 2026-12-23.** Puede que esta página no esté al día: la [página en inglés](../Game-KOF-2002-UM.md) es la referencia más precisa y actual. <!-- i18n-notice -->

![The King of Fighters 2002 Unlimited Match, ejecutándose en typex2-recomp](../images/kof2002um.jpg)

| | |
|---|---|
| Placa | Type X2, NESiCAxLive (SNK Playmore, 2011; esta versión: 1.20, 2011/11/24) |
| id en `games/` | `kof2002um` |
| Estado | **Jugable** en macOS y en la app de Android: modo attract con sonido, moneda / start, How to Play, selección de equipo y de orden, combates, el menú de test. Los combates van a 60 fps en la app y en el core de RetroArch (allí, un combate automatizado; unos 1.3-1.9 ms de trabajo del juego por frame en la tablet de pruebas). |
| Ejecutable | `game.exe` (funcionan los volcados en formato TeknoParrot: las DLL adicionales de la carpeta se ignoran) |
| SHA-256 probado | `c13d0bc6cca568d5880ee9c6e9e14f5324c21e52e8798e84bcf1e9928a2ea28d` (`game.exe`); ver [ejecutables probados](Game-Status.md#tested-executables) |
| Resoluciones | 640×480 |

## Controles {#controls}

A B C D están en SHOT1 SHOT4 SHOT2 SHOT5 de la recreativa, como en KOF XII: el
menú de test llama A-F a SHOT1-6, y el ajuste de fábrica de INPUT SETTING,
"A D B E", pone ahí el puñetazo débil, la patada débil, el puñetazo fuerte y la
patada fuerte. Los mandos reciben la disposición de KOF, y las letras a-d de
`X2_PAD` la siguen. (Antes de la 0.10.3 el player enviaba A B C D a SHOT1-4:
quien cambió INPUT SETTING a "A B C D" para compensarlo puede volver a elegir
DEFAULT.) El menú de test se abre con el interruptor de test (F2, o mantén
pulsado Select). [Controles](Controls.md).

## Qué necesitó {#what-it-needed}

- **El cliente NESiCAxLive.** El juego no arranca sin él: se conecta a la pipe
  `\\.\pipe\nesys_games` y ejecuta una secuencia de arranque de peticiones
  (autenticación con el servidor, versión, ajustes de red, modo de ingresos, IP
  global), cada una esperando su respuesta. `hle/nesys.c` es ese cliente:
  responde a cada petición con el tipo de respuesta que el juego convierte en el
  evento que espera (leído del parser del juego en `0x7b9e30` y de sus estados de
  arranque), con contenidos vacíos (una recreativa sin conexión), e informa de
  que no hay tarjeta NESiCA (`card_id` vacío), lo que mantiene al juego alejado
  de sus peticiones MSXML 4. Las lecturas en la pipe quedan pendientes hasta que
  existe una respuesta, como espera el lector overlapped del juego. Toda la
  secuencia tarda menos de un segundo: no hay nada que esperar ni que saltar.
- **Ids de hilo antes de que el hilo se ejecute.** libnesys encuentra cada uno
  de sus hilos de pipe en una tabla por el id que `_beginthreadex` guardó allí;
  `CreateThread` ahora lo escribe antes de que el hilo arranque, como hace
  Windows (un hilo que se ejecutaba antes terminaba, y el arranque se colgaba en
  la autenticación con el servidor aproximadamente una vez de cada ocho).
- **El lector de tarjetas NESiCA**, un segundo dispositivo JVS en COM2:
  entradas de propósito general (`0x26`, sin tarjeta), lectura de tarjeta
  (`0x61`) y `0x62`.
- **iDmacDrv32.dll es cdecl.** Los llamadores sacan los argumentos de la pila;
  el HLE también los sacaba, lo que desplazaba la pila (Gouketsuji sobrevivía a
  ello por suerte).
- **Las esperas sobre handles que no son ningún objeto fallan al instante**
  (`WAIT_FAILED`), como en Windows: el juego desmonta su conexión con el
  cliente, nunca abierta, esperando en su mutex.
- **Un directorio actual.** Los ajustes del menú de test se guardan en
  `D:\Setting<fecha>.txt` (`drive_d/` en la carpeta del juego); al arrancar, el
  juego guarda el directorio actual, se mueve a `d:\`, busca `Setting*.txt`,
  `Ranking*.txt` y `CoinFile*.txt` por nombre relativo y vuelve. El player
  ignoraba ese cambio, así que la búsqueda se hacía en la carpeta del juego, no
  encontraba nada y cada arranque usaba los valores por defecto
  ([#22](https://github.com/PabloVSouza/typex2-recomp/issues/22)).
  `SetCurrentDirectory` ahora cambia de carpeta, a carpetas que existen, como en
  Windows; KOF '98 UM y '98 UM FE hacen lo mismo.
- **Un glifo en blanco son 0 bytes, no un error.** El juego dimensiona sus
  buffers de texto con `GetGlyphOutlineA`; un `GDI_ERROR` para un espacio se
  convertía en una reserva de 4 GB y `std::bad_alloc`. `RaiseException` ahora
  indica el tipo C++ lanzado y la cadena de llamadas del juego antes de
  detenerse.
- **Piezas de Windows:** `CreateFontIndirectA`, `GetTextMetricsA`,
  `GetGlyphOutlineA`, `D3DXCreateFontA`, el D3DX de depuración
  `d3dx9d_42.dll`, cadenas y variantes de OLE Automation (`SysAllocString`,
  `VariantClear`, ...), llamadas de named pipes, `lstrlenW`, `IsDBCSLeadByte`.
- **Shift-JIS.** Las líneas de estado de la pantalla de arranque son cadenas
  Shift-JIS, divididas con `IsDBCSLeadByte` y dibujadas carácter a carácter con
  `GetGlyphOutlineA`. El juego ve la página de códigos 932, como en el Windows
  japonés de la recreativa (`cp932.c`).
- **Logos BMP.** El modo attract carga sus pantallas de logos desde BMP de 24
  bits con `D3DXCreateTextureFromFileExA`. D3DX solo leía DDS y PNG hasta la
  0.7.7: las cargas fallidas dejaban punteros de textura obsoletos en la lista
  del juego, y el modo attract se colgaba tras unos dos minutos y medio
  (encontrado con KOF '98 UM Final Edition, construido del mismo modo:
  [su página](Game-KOF-98-UM-FE.md)).

## Problemas conocidos {#known-issues}

- La pantalla de arranque indica que no se pudo procesar el control exclusivo
  de NESiCA (NESiCAの排他制御が処理できませんでした) y luego arranca con
  normalidad. Ese paso lee el id de la tarjeta del cliente NESiCAxLive, que
  informa de que no hay tarjeta: con una, el juego pasaría a hacer peticiones
  XML mediante MSXML 4, que el runtime no tiene.
- Los rankings y demás funciones de red de NESiCAxLive no están disponibles
  (sin conexión).
