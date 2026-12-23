<!-- translated from docs/Game-KOF-98-UM.md at 733af81 -->

# The King of Fighters '98 Ultimate Match

> **Traducción a fecha de 2026-12-23.** Puede que esta página no esté al día: la [página en inglés](../Game-KOF-98-UM.md) es la referencia más precisa y actual. <!-- i18n-notice -->

![The King of Fighters '98 Ultimate Match, ejecutándose en typex2-recomp](../images/kof98um.jpg)

| | |
|---|---|
| Placa | Type X (2008, SNK Playmore): el primer juego de Type X del proyecto |
| id en `games/` | `kof98um` |
| Estado | **Jugable** en macOS y en RetroArch en Android: modo attract, moneda / start, selección de equipo y combates con escenarios completos y sonido; 60 fps en la tablet de pruebas (peor pausa de unos 120 ms en una sesión de 5 minutos). La app de Android ejecuta un combate automatizado a 60 fps. |
| Ejecutable | `launcher.exe`. El runtime busca `game.exe` y después `launcher.exe`. |
| SHA-256 probado | `34df7228c337bfc37bce881bef384a5bc15136b28c2fd7651c3f99fa03d507fa` (`launcher.exe`); ver [ejecutables probados](Game-Status.md#tested-executables) |
| Resoluciones | 640×480 |

## Controles {#controls}

El mismo panel y la misma disposición por defecto que [KOF XII](Game-KOF-XII.md).
El INPUT TEST del juego confirma A B C D en SHOT1, SHOT4, SHOT2 y SHOT5 de la
recreativa. El menú de test se abre con el botón de test (F2, o mantén pulsado
Select).

## Qué necesitó {#what-it-needed}

- **Gráficos de función fija.** El juego dibuja en parte con el pipeline de
  función fija de Direct3D (`SetFVF` y estados de etapas de textura, sin
  shaders). `gfx/ffp.c` genera los shaders vs_2_0 / ps_2_0 equivalentes, que
  luego siguen la ruta normal de shaders. Consulta
  [Arquitectura](Architecture.md).
- **Los vértices pretransformados se saltan el vertex shader.** Los escenarios
  se dibujan con `SetFVF(XYZRHW | DIFFUSE | TEX1)` mientras el vertex shader
  propio del juego sigue asignado. En D3D9, los vértices pretransformados
  (XYZRHW) se saltan el procesamiento de vértices, así que la matriz del shader,
  que transforma un espacio de 320 de ancho, no debe aplicarse a estas
  posiciones de píxel de 640×480.
- **Gráficos paletizados.** Los sprites y los tiles de los escenarios son
  texturas de índices L8, que los pixel shaders del juego buscan en una paleta
  A4R4G4B4 de 16×256.
- **Hilos de vida corta.** Cada temporizador de sonido es un `timeSetEvent` de
  un solo disparo que se rearma cada 16 ms. Cada ranura de temporizador
  conserva ahora un hilo reutilizable; un hilo por temporizador agotaba la tabla
  de handles de la tablet en minutos. Las pilas y los bloques de los hilos
  también se liberan cuando termina un hilo; antes, el espacio de direcciones se
  agotaba tras unos 30 segundos.
- **PulseEvent.** Los hilos de sonido esperan el `PulseEvent` del
  temporizador. La versión antigua de activar-ceder-restablecer los dejaba sin
  ejecutar, así que no había sonido. Ahora los que esperan comparan un contador
  de pulsos.
- **Piezas de Windows.** `PostMessageA`, `wsprintfA`, `GetMessageA`, stubs de
  pintado y de diálogos (un cuadro Acerca de tras un menú que nadie puede
  abrir), `SetCurrentDirectoryA`, el alias de depuración de D3DX
  `d3dx9d_36.dll`, `D3DXGetShaderVersion`.

## Problemas conocidos {#known-issues}

- El juego vuelve a subir su paleta, los nueve niveles de mip, en cada frame.
  De momento es inofensivo: la tablet mantiene 60 fps con unos 3 ms de trabajo
  del juego por frame.
