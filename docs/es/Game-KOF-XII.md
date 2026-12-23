<!-- translated from docs/Game-KOF-XII.md at 733af81 -->

# The King of Fighters XII

> **Traducción a fecha de 2026-12-23.** Puede que esta página no esté al día: la [página en inglés](../Game-KOF-XII.md) es la referencia más precisa y actual. <!-- i18n-notice -->

![The King of Fighters XII, ejecutándose en typex2-recomp](../images/kof12.jpg)

| | |
|---|---|
| Placa | Type X2 (2009, SNK Playmore) |
| id en `games/` | `kof12` |
| Estado | **Jugable** en macOS, en la app de Android y en RetroArch en Android |
| Ejecutable | `game.exe` (datos en `gamediskimg.arc`, `media/`) |
| SHA-256 probado | `507e057466fd517da90dd19e0fd741d6b630656a352e62570603127f1c8ef395` (`game.exe`); ver [ejecutables probados](Game-Status.md#tested-executables) |
| Resoluciones | 1280×720 (HD); 640×480 (SD: la imagen 16:9 entre bandas) |

## Controles {#controls}

Cuatro botones, A B C D. En la recreativa están en SHOT1 (A), SHOT4 (B),
SHOT2 (C) y SHOT5 (D), no en SHOT1-4, como muestra la prueba de E/S de KOF XII.
El mando por defecto usa la disposición Neo Geo "Modern" de FinalBurn Neo, así
que las reasignaciones de FBNeo en RetroArch funcionan sin cambios. Consulta
[Controles](Controls.md).

## Qué necesitó {#what-it-needed}

El primer juego del proyecto, así que la mayor parte del runtime nació aquí:
- Win32, D3D9, DirectSound, la placa JVS en COM2 y el renderizador GL.
- La "JVS Libraly 1.06" de este juego envía `01 02` al nodo 0 al principio de
  cada sondeo y espera una respuesta (`jvs.c`).
- `inflate_fast` de zlib 1.2.3 se sustituye por una rutina nativa (velocidad
  de carga en Android).
- `tools/arc` desempaqueta `gamediskimg.arc` para inspeccionarlo; el juego lee
  el archivo él mismo.

## Problemas conocidos {#known-issues}

Ninguno abierto.
