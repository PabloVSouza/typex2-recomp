<!-- translated from docs/Game-SSF4-AE.md at 733af81 -->

# Super Street Fighter IV Arcade Edition

> **Traducción a fecha de 2026-12-23.** Puede que esta página no esté al día: la [página en inglés](../Game-SSF4-AE.md) es la referencia más precisa y actual. <!-- i18n-notice -->

![Super Street Fighter IV Arcade Edition, ejecutándose en typex2-recomp](../images/ssf4ae.jpg)

| | |
|---|---|
| Placa | Type X2 (2010, Capcom) |
| id en `games/` | `ssf4ae` |
| Estado | **Jugable** en macOS. **Jugable** en RetroArch en Android: 60 fps con Vulkan (GPU de unos 12 ms por frame en combate en la Galaxy Tab A11). La app de Android no se ha probado. |
| Ejecutable | `game.exe` |
| SHA-256 probado | `23b91933652b62d35ce86c268bea4d57f7497d786dd267e266416d8df4203f3e` (`game.exe`); ver [ejecutables probados](Game-Status.md#tested-executables) |
| Resoluciones | 1280×720 (HD); 640×480 (SD, una imagen 4:3) |

## Controles {#controls}

Seis botones:

| Botón de la recreativa | Golpe |
|---|---|
| SHOT1 | LP |
| SHOT2 | MP |
| SHOT3 | HP |
| SHOT4 | LK |
| SHOT5 | MK |
| SHOT6 | HK |

Disposición del mando por defecto:

| Botones del mando | Golpes |
|---|---|
| Y X R1 | LP MP HP |
| B A R2 | LK MK HK |
| L1 | los tres puñetazos |
| L2 | las tres patadas |

En un stick de 8 botones cuyas filas son L1 Y X R1 / L2 B A R2, la disposición
por defecto ya encaja (L1 / L2 todos los puñetazos / patadas), como en
RetroArch:

```
X2_PAD=l1=123,west=1,north=2,r1=3,l2=456,south=4,east=5,r2=6
```

## Qué necesitó {#what-it-needed}

- **Shaders.** Ensamblador de shaders de D3D9 (`gfx/d3dasm.c`), traducido como
  el bytecode.
- **Múltiples render targets.** Sin ellos faltaba el bloom.
- **Red.** Los stubs de Winsock indican que la red no está disponible. Esta
  versión es la "stand-alone", así que el juego en red (link play) está
  desactivado.
- **Limitador de frames.** El juego da vueltas sobre
  `QueryPerformanceCounter` hasta que pasa 1/60 s. Frente al reloj propio de
  RetroArch eso perdía frames, así que un parche de bytes en `lift.rs` se salta
  la espera.
- **Hilo de audio.** El mezclador de audio corre con prioridad TIME_CRITICAL.
  Respetar `SetThreadPriority` lo pone en los núcleos grandes, así que el hilo
  principal espera menos en sus bloqueos.
- **Trabajo de GPU en Android.**
  - El alpha test solo se compila en las variantes de shader que lo necesitan,
    lo que mantiene activo el early-Z: los combates pasaron de 15.0 a 11.6 ms de
    tiempo de GPU por frame.
  - Pixel shaders en fp16.
  - RGB565 para las texturas DXT1 opacas.

## Problemas conocidos {#known-issues}

- Con OpenGL (`X2_RENDERER=gl`) unos pocos escenarios están limitados por la GPU a 50-55 fps en la Galaxy Tab A11 (Mali-G57 MC2).
- Solo se admite la versión final (2012, 1.1). Las versiones tempranas como v1.0 Export cifran
  sus archivos de datos (TXAC) con una clave que el launcher no descarga, y se detienen en
  "Initializing..." ([#11](https://github.com/PabloVSouza/typex2-recomp/issues/11)).
- El juego en red está desactivado: es la versión stand-alone.
- La pista de audio en inglés separada del vídeo de apertura no está en los archivos de esta versión.
- RetroArch en Android: MP+MK (Focus Attack) y los agarres necesitan el *Input Block Timeout*
  de RetroArch a 2 ms. Con su valor por defecto de 0, un stick que informa de ambos botones en el
  mismo instante llega al core con ellos separados 16-31 ms (`X2_PADLOG=1` frente a `getevent`),
  y el juego lo toma como dos pulsaciones ([detalles](Android-and-RetroArch.md#the-retroarch-core)).
