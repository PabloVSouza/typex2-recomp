<!-- translated from docs/Save-States.md at 94cebc6 -->

# Estados guardados

> **Traducción a fecha de 2026-12-17.** Puede que esta página no esté al día: la [página en inglés](../Save-States.md) es la referencia más precisa y actual. <!-- i18n-notice -->

Guarda la partida en cualquier momento de un combate y vuelve a ese momento,
para practicar o para repetir un asalto. Funciona en la app independiente (F5
guarda, F7 carga) y en RetroArch (su Save State y Load State).

## Qué esperar {#what-to-expect}

- **Se carga donde se guardó.** Un estado se carga en la pantalla en la que se
  guardó: el mismo combate, el mismo menú. Si se carga en otro sitio, se
  rechaza con un mensaje que lo indica. Dentro de un combate, el asalto, las
  barras de vida y el tiempo vuelven todos atrás.
- **Hasta que se cierra el juego.** Los estados solo se cargan en la misma
  ejecución del juego que los guardó. Un estado de una ejecución anterior se
  rechaza.
- **No durante los vídeos.** No se puede guardar ni cargar un estado mientras
  se reproduce un vídeo.
- **Grandes.** Un estado contiene toda la memoria del juego: unos 55 MB para
  KOF '98 UM, 200 MB para KOF XII y 400-550 MB para KOF XIII, SSF4 y
  BlazBlue. Guardar o cargar tarda una fracción de segundo.
- **RetroArch escribe el archivo después de guardar.** Con "Savestate
  Compression" activado (Settings → Saving, el valor por defecto), un estado de
  350 MB tarda unos 20 s en escribirse en una tablet Android de gama media, y
  Load State no hace nada hasta que está escrito. Desactivar la compresión hace
  el archivo más grande pero más rápido de escribir.
- **Sin rebobinado ni run-ahead.** Necesitan un estado en cada frame, lo que
  este tamaño no permite, así que el core los rechaza.

## Por qué estos límites {#why-these-limits}

Un juego recompilado se ejecuta como código nativo. Cuando se guarda un
estado, cada uno de los hilos del juego está en medio de una cadena de
llamadas a funciones. Esa cadena vive en la propia pila del ordenador, donde no
se puede guardar. Así que un estado solo puede cargarse cuando cada hilo está
en la misma cadena de llamadas que cuando se guardó: la misma pantalla. Los
gráficos, sonidos y demás objetos del juego los guarda el runtime fuera de la
memoria del juego, y un estado depende de los de la ejecución que lo guardó.

## Cómo funciona {#how-it-works}

Para desarrolladores: `runtime/src/savestate.c` explica el método en su
comentario de cabecera, y [Depuración](Debugging.md#switches) lista
`X2_STATE_AT` y `X2_STATE_PATH` para pruebas automatizadas.
