<!-- translated from docs/Game-BlazBlue-CT.md at 733af81 -->

# BlazBlue: Calamity Trigger

> **Traducción a fecha de 2026-12-23.** Puede que esta página no esté al día: la [página en inglés](../Game-BlazBlue-CT.md) es la referencia más precisa y actual. <!-- i18n-notice -->

![BlazBlue: Calamity Trigger, ejecutándose en typex2-recomp](../images/bbct.jpg)

| | |
|---|---|
| Placa | Type X2 (2008, Arc System Works) |
| id en `games/` | `bbct` |
| Estado | **Jugable** en macOS, y en Windows (informe de un jugador con 0.6.5: Windows 10, NVIDIA RTX 4060 Ti, [#6](https://github.com/PabloVSouza/typex2-recomp/issues/6)). **Jugable, con problemas** en RetroArch en Android: 60 fps en el modo attract y en los combates, pausas de 0.3-0.7 s en la selección de personaje y al empezar el combate. La app de Android no se ha probado. |
| Ejecutable | `game.exe`: el `launcher.exe` del arcade con las rutas de guardado cambiadas (`d:\` → `sv\`); el código es idéntico |
| SHA-256 probado | `c4d35beddbdc2d86a2ff2b791c911bca9f31100fb7fa70dc05c9118c1c015c47` (`game.exe`); ver [ejecutables probados](Game-Status.md#tested-executables) |
| Resoluciones | 1280×768 (HD); 640×480 (SD, una imagen 4:3) |

## Controles {#controls}

El mismo panel y la misma disposición por defecto que
[Continuum Shift](Game-BlazBlue-CS.md). La prueba de entradas confirma
SHOT1-4 = A B C D.

## Qué necesitó {#what-it-needed}

- **Saludo con la placa de E/S.** Antes de JVS, el juego habla con un
  controlador de la placa de E/S: paquetes a la dirección 0 con los comandos
  0-8. Espera un byte de estado y uno o dos bytes de informe por comando. Sin
  respuesta muestra "I/O ERROR" para siempre. `jvs.c` responde hasta que la
  placa tiene una dirección JVS.
- **Un hilo de E/S que se suspende a sí mismo.** El hilo de E/S del juego se
  suspende a sí mismo en cada frame y el hilo principal lo reanuda, así que
  `SuspendThread` sobre el propio hilo llamador debe bloquear.
- **Comprobaciones en tiempo de ejecución de MSVC.** Esta versión se compiló
  con `/RTC`. `_RTC_CheckEsp` lee ZF del código que lo llamó. Los "importadores
  de flags" del recompilador hacen que el punto de llamada guarde sus flags y
  que la función llamada los recargue. Una comprobación fallida termina en
  DebugBreak, que se informa como "the game called DebugBreak".
- **Descubrimiento.** Ya no entra en un bucle infinito con candidatos de hueco
  rechazados, algo que solo provocaba este ejecutable.
- **RLE de sprites nativo.** La versión propia de CT del decodificador de
  sprites de Continuum Shift, que solo conoce píxeles de 4 y 1 bytes; idéntico
  píxel a píxel.
- **Efectos.** Los parámetros de textura empiezan en NULL, como en D3DX. CT a
  veces empieza una pasada antes de que su cargador haya asignado una textura.
  Antes eso pasaba el índice de objeto del efecto como puntero de textura, y se
  colgaba en la tablet al empezar el combate.
- **Ranuras de textura vacías.** El escenario de Bang dibuja su templo, postes
  y cadenas con un shader que aplica una textura superpuesta solo donde su alfa
  es mayor que 0, y deja vacía la ranura de esa textura. Una ranura vacía se lee
  como negro transparente (se leía como negro opaco, lo que los dibujaba como
  siluetas negras).

## Problemas conocidos {#known-issues}

- En la tablet el inicio del combate todavía se detiene 0.3-0.6 s, según el
  escenario: el juego carga el combate (~900 texturas, más de 100 MB) en un
  solo frame. Casi todo es ahora trabajo propio del juego; el renderizador añade
  menos de 0.1 s (añadía 0.25 s, sobre un frame de carga más largo): la memoria
  de texturas se reserva mientras el juego carga, las subidas en cola ya no
  copian sus datos, y el buffer de comandos crece sin copias.
