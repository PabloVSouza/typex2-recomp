<!-- translated from docs/Game-BlazBlue-CS.md at 733af81 -->

# BlazBlue: Continuum Shift

> **Traducción a fecha de 2026-12-23.** Puede que esta página no esté al día: la [página en inglés](../Game-BlazBlue-CS.md) es la referencia más precisa y actual. <!-- i18n-notice -->

![BlazBlue: Continuum Shift, ejecutándose en typex2-recomp](../images/bbcs.jpg)

| | |
|---|---|
| Placa | Type X2 (2009, Arc System Works) |
| id en `games/` | `bbcs` |
| Estado | **Jugable** en macOS y en RetroArch en Android: vídeo de apertura, arcade y versus a 60 fps. La app de Android no se ha probado. |
| Ejecutable | `game.exe` (`d3dx9_31.dll`) |
| SHA-256 probado | `52f22a979460431213ba26c1fa6e59f877cb8b21a5cf466a109a2f1ac5a6c74a` (`game.exe`); ver [ejecutables probados](Game-Status.md#tested-executables) |
| Resoluciones | 1280×768 (HD); 640×480 (SD: la imagen 5:3 entre bandas) |

## Controles {#controls}

Cuatro botones, A B C D, en SHOT1-4 de la recreativa. El INPUT DEVICE TEST los
llama BUTTON 1-4.

La disposición por defecto es la de la versión de PS3 (nombres de Xbox entre
paréntesis):

| Botones del mando | Botones del juego |
|---|---|
| Square (X), Triangle (Y), Circle (B) | A B C |
| Cross (A) | D |
| R1 | B+C (agarre) |
| R2 | A+B (barrera) |
| L1 | A+B+C (rapid cancel) |
| L2 | A+B+C+D |

En un stick de 8 botones cuyas filas son L1 Y X R1 / L2 B A R2:

```
X2_PAD=l1=1,west=2,north=3,r1=123,l2=4,south=23,east=12,r2=1234
```

## Qué necesitó {#what-it-needed}

- **Efectos D3DX compilados.**
  - Un parser de fx_2_0 y una VM de preshaders (`gfx/fx.c`).
  - `ID3DXEffect` controlando el dispositivo a través de su propia vtable
    (`hle/d3dx_effect.c`).
  - `tools/fxdump` lista todos los efectos incrustados en el ejecutable.
- **Shaders.** El bytecode ps_1_x se reescribe a ps_2_0 antes de traducirlo,
  con los modificadores de desplazamiento del resultado. Los shaders vs_1/2
  declaran todas las salidas heredadas, porque los pixel shaders leen algunas
  que no se escriben.
- **`StretchRect`** como blit en la GPU.
- **Vídeo de apertura.** El juego lo reproduce a través de su propio filtro
  renderizador de DirectShow. El runtime conecta su pin de salida RGB24 a ese
  filtro, y un hilo del juego empuja los frames al pin de entrada del filtro.
- **Recompilador.** Las tablas de manejadores `_trandisp` de la CRT de MSVC se
  convierten en puntos de entrada.
- **Pausas de carga.**
  - Un descompresor RLE de sprites nativo, reconocido por sus bytes y
    verificado idéntico píxel a píxel.
  - Las texturas BGRA8 se suben en el orden de bytes del juego e intercambian
    los canales al muestrearse.
  - `UpdateTexture` sube directamente desde el origen.
  - La peor pausa de transición pasó de unos 430 ms a unos 230 ms.

## Problemas conocidos {#known-issues}

- Faltan `Get*Array`, los bloques de parámetros y `CloneEffect` de los efectos
  D3DX. Se detienen con un error con nombre si un juego los llama; BlazBlue no
  lo hace.
- Los efectos no guardan ni restauran el estado del dispositivo alrededor de
  Begin / End. El juego no depende de ello.
- Siguen quedando pausas de carga de hasta unos 230 ms en la tablet, fuera de
  los combates.
