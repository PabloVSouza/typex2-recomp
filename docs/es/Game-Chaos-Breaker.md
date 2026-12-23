<!-- translated from docs/Game-Chaos-Breaker.md at 733af81 -->

# Chaos Breaker

> **Traducción a fecha de 2026-12-23.** Puede que esta página no esté al día: la [página en inglés](../Game-Chaos-Breaker.md) es la referencia más precisa y actual. <!-- i18n-notice -->

![Chaos Breaker, ejecutándose en typex2-recomp](../images/chaosbreaker.jpg)

| | |
|---|---|
| Placa | Type X (Taito, 2004; esta versión: 2.02A, 2004/12/07) |
| id en `games/` | `chaosbreaker` |
| Estado | **Jugable** en macOS y en la app de Android: modo attract, moneda / start, How to Play, selección de personaje y de orden, combates, el menú de test. Los combates van a 60 fps en la tablet de pruebas (unos 2.5 ms de trabajo del juego por frame); RetroArch aún no se ha probado. |
| Ejecutable | `game.exe` (se ignoran los `dinput8.dll` y `Detoured.dll` que traen algunos volcados) |
| SHA-256 probado | `2bd0d01ebb77d3145e42df401dc10952ac5ffc389f9a97574d3a7301471f3b8f` (`game.exe`); ver [ejecutables probados](Game-Status.md#tested-executables) |
| Resoluciones | 640×480 |

## Controles {#controls}

Cuatro botones, A B C D (ataque débil, medio y fuerte, y golpe), en SHOT1-4 de
la recreativa en fila: el mismo panel que BlazBlue, así que los mandos reciben
la disposición de BlazBlue y `X2_PAD` usa los números de botón 1-4. Los ataques
de ayudante son A+B y B+C, y los objetos C+D. El menú de test se abre con el
interruptor de test (F2, o mantén pulsado Select). [Controles](Controls.md).

## Qué necesitó {#what-it-needed}

Muy poco: el primer juego del motor propio de Taito, y el más antiguo de los
que hay aquí.

- **Direct3D 8**, como KOF Maximum Impact Regulation A: las interfaces D3D8
  funcionan sobre las de D3D9.
- **JVS en COM2**: una placa de E/S de tipo SEGA, como los demás juegos de
  Type X.
- **Dos llamadas Win32:** `SystemParametersInfoA` (el área de trabajo del
  escritorio) y `SearchPathA` (para encontrar sus propios archivos).
- **DirectMusic para la música.** La música de fondo son 38 archivos MIDI
  (`sound/midi`), reproducidos a través de la performance, el cargador y los
  segmentos de DirectMusic; Windows los sintetiza con su conjunto de sonidos GS
  (`gm.dls`), que no se puede redistribuir. `hle/dmusic.c` los reproduce con
  TinySoundFont y GeneralUser GS, una SoundFont General MIDI libre incrustada en
  la compilación del juego (32 MB), así que los instrumentos suenan parecidos a
  los de la recreativa, pero no iguales. El juego reconstruye DirectMusic en
  cada cambio de pista, fija un volumen general y lo atenúa. Hasta que se añadió
  esto, el juego no tenía música.
