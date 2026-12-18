<!-- translated from docs/On-Device-Builds.md at 94cebc6 -->

# Propuesta: compilar los juegos en el dispositivo Android

> **Traducción a fecha de 2026-12-17.** Puede que esta página no esté al día: la [página en inglés](../On-Device-Builds.md) es la referencia más precisa y actual. <!-- i18n-notice -->

**Estado: abierta, por decidir.** Es una dirección posible, no un trabajo
planificado: tenemos que decidir si es un camino que queremos seguir. Las opiniones
son bienvenidas en [Discord](https://discord.gg/bEQYMsEe9A) o en las
[issues de GitHub](https://github.com/PabloVSouza/typex2-recomp/issues).

## La idea {#the-idea}

Hoy un juego llega a Android a través de un ordenador: el [launcher](Launcher.md)
lo recompila allí y exporta el core de RetroArch o la app, que después se
copia al dispositivo. Una app de Android autónoma lo haría todo en el
dispositivo: encontrar las carpetas de los juegos, recompilar cada juego, compilar
el resultado y jugarlo, sin ningún ordenador de por medio.

## Qué hace falta {#what-it-takes}

- **El recompilador en Android.** `x2recomp` (C++20 y Capstone) y las
  bibliotecas del runtime (runtime, glslang, FFmpeg) se compilan de forma cruzada
  para Android sin problemas. El runtime vendría precompilado en la app, así que
  el dispositivo solo compila el C generado de cada juego y lo enlaza.
- **Un compilador de C en el dispositivo.** La app lleva clang y lld compilados
  para Android, unos 150-250 MB (como parte de la app o descargados en el primer
  uso). Android no permite que una app ejecute programas desde su almacenamiento
  con escritura, así que se distribuyen como bibliotecas nativas de la app (`lib*.so` en el APK,
  ejecutadas desde la carpeta de bibliotecas nativas), como hace Termux.
- **Cargar lo compilado.** La app carga la biblioteca del juego que compiló
  desde su propio almacenamiento, algo que Android permite.
- **La interfaz.** El front end del launcher probablemente podría aprovecharse:
  Tauri 2 funciona en Android. Leer las carpetas de los juegos requiere un acceso
  amplio al almacenamiento, como el que ya tiene la app actual.
- **RetroArch.** Un core compilado en el dispositivo todavía tiene que instalarse a mano
  (Load Core → Install or Restore a Core): las carpetas de RetroArch son privadas
  para él. La app independiente, que carga directamente lo que compila, es el
  objetivo natural.

## El riesgo: el tiempo de compilación en el dispositivo {#the-risk-build-time-on-the-device}

El C generado de cada juego ocupa 24-75 MB (KOF '98 UM y BlazBlue CT los más
pequeños, KOF MI y SSF4 los más grandes). Un Apple M3 Pro compila un juego en
un minuto o dos. La tablet de prueba (Helio G99: 2 núcleos rápidos, 6 lentos, 8 GB)
debería ser entre 15 y 30 veces más lenta: unos **30-60 minutos o más por
juego** estimados. La tablet se calentaría y se ralentizaría, y la memoria limita
cuántos compiladores pueden ejecutarse a la vez. Un nivel de optimización más ligero
compila más rápido, pero el juego va más lento; eso importa en un dispositivo
que apenas mantiene los 60 fps.

## Coste {#cost}

Unas pocas semanas de trabajo, la mayor parte en empaquetar el compilador y en
el flujo de compilación en el dispositivo, con el tiempo de compilación como riesgo abierto.

## Antes de decidir {#before-deciding}

Una medición de un día: compilar clang para la tablet, compilar allí el C
generado de un juego y cronometrarlo (junto con su pico de memoria) con los
niveles de optimización que usamos. Por debajo de unos 20-30 minutos por juego,
merece la pena hacer el resto; si son horas, la idea se descarta.
