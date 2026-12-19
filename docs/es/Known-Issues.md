<!-- translated from docs/Known-Issues.md at 6de485e -->

# Problemas conocidos

> **Traducción a fecha de 2026-12-19.** Puede que esta página no esté al día: la [página en inglés](../Known-Issues.md) es la referencia más precisa y actual. <!-- i18n-notice -->

Lo que aún no funciona, o funciona con alguna pega, en la versión actual. La
página de cada juego tiene los detalles; los problemas resueltos salen de esta
lista. ¿Has encontrado algo que no está aquí? Infórmalo en
[GitHub issues](https://github.com/PabloVSouza/typex2-recomp/issues) o en
[Discord](https://discord.gg/bEQYMsEe9A).

## En todas partes {#everywhere}

- **Linux y Windows:** jugar en ellos apenas se ha probado: el desarrollo
  se hace en un Mac. En Windows, BlazBlue: Calamity Trigger tiene el informe de
  un jugador de que funciona
  ([#6](https://github.com/PabloVSouza/typex2-recomp/issues/6)); los demás
  juegos, y Linux, no se han probado. Los informes son bienvenidos, funcione o
  no.
- **Los estados guardados** solo se cargan en la pantalla en la que se
  guardaron, y solo hasta que se cierra el juego; nunca durante los vídeos. No
  hay rebobinado ni run-ahead ([detalles](Save-States.md)).
- **RetroArch, al cambiar de juego:** un juego cerrado deja 1-3 MB ocupados
  hasta que se cierra RetroArch.

## Juegos {#games}

- **BlazBlue: Calamity Trigger:** en dispositivos Android más lentos el
  inicio del combate se detiene 0.3-0.6 s mientras el juego lo carga, sobre todo
  por el propio trabajo del juego
  ([detalles](Game-BlazBlue-CT.md#known-issues)).
- **BlazBlue: Continuum Shift:** pausas de carga de hasta unos 230 ms en
  dispositivos Android más lentos, fuera de los combates
  ([detalles](Game-BlazBlue-CS.md#known-issues)).
- **The King of Fighters: Maximum Impact Regulation A:** en Android, un
  combate empieza tras una carga de ~1 s, y cada siguiente miembro del equipo
  tras 0.3-0.5 s (la carga propia del juego). En raras ocasiones, el efecto
  blanco de guardia se dibuja como una forma negra durante un instante; lo vio
  un jugador en Windows con Vulkan y OpenGL, aún no se ha reproducido
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12),
  [detalles](Game-KOF-MI-Regulation-A.md#known-issues)).
- **Samurai Shodown: Edge of Destiny** (en curso): Android lo ejecuta en su
  modo SD (640×480) para mantener 60 fps; en HD (`X2_HD=1`) los combates bajan
  durante las animaciones grandes, salvo que `X2_SCENE_SCALE=0.75` reduzca la
  resolución 3D. Los vídeos parpadeaban en Android antes de una corrección del
  renderizador; no se ha vuelto a ver. En el modo arcade, el sonido de los
  diálogos de la escena tras la segunda fase se corta hasta que empieza el
  combate ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12), aún
  no reproducido)
  ([detalles](Game-Samurai-Shodown-EoD.md#known-issues)).
- **Super Street Fighter IV Arcade Edition:** en dispositivos Android más
  lentos algunos escenarios aún pierden frames en los combates: 1-7 tardíos de
  cada 120 en la tablet de pruebas. Vienen de frames ocasionales de 20-30 ms;
  el hilo del juego promedia 12-13.5 ms, y la GPU 10-12.5 ms. Con OpenGL
  (dispositivos sin Vulkan 1.3) unos pocos escenarios van a 50-55 fps. Probando el nuevo compilador de shaders de Vulkan, una ejecución automática del modo attract en la tablet de pruebas se congeló durante una carga y otra se ralentizó; otras ejecuciones de la misma build fueron bien. La causa se está investigando (puede que no sea el compilador): si te pasa, un reporte ayuda. No hay
  juego en red (link play); la pista de audio en inglés del vídeo de apertura no
  está en los archivos del juego ([detalles](Game-SSF4-AE.md#known-issues)).
- **RetroArch en Android, dos botones a la vez** (el Focus Attack y los
  agarres de SSF4): pon *Settings → Input → Input Block Timeout* a 2 ms, o el
  segundo botón llega uno o dos frames tarde
  ([detalles](Android-and-RetroArch.md#the-retroarch-core)).
