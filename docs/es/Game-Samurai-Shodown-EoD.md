<!-- translated from docs/Game-Samurai-Shodown-EoD.md at 733af81 -->

# Samurai Shodown: Edge of Destiny

> **Traducción a fecha de 2026-12-23.** Puede que esta página no esté al día: la [página en inglés](../Game-Samurai-Shodown-EoD.md) es la referencia más precisa y actual. <!-- i18n-notice -->

![Samurai Shodown: Edge of Destiny, ejecutándose en typex2-recomp](../images/sse.jpg)

Samurai Shodown: Edge of Destiny (サムライスピリッツ閃, *Samurai Spirits
Sen*), SNK Playmore, 2008, Taito Type X2. `games/sse`. Probado con el `game.exe` de SHA-256 `8a004756dc9ee6807738275e0fe247d14339265cb72b98008dc4bfc71555e3ab` (ver [ejecutables probados](Game-Status.md#tested-executables)).

**Estado: los combates funcionan** (macOS y Android, entradas automatizadas).
El modo attract con sus vídeos, la moneda y el start, la selección de
personaje, las pantallas de la historia y los combates funcionan, con los
escenarios, los luchadores con toon shading y sus sombras renderizados: a 60 fps
en el modo HD del juego (1280×720) en macOS, y a 60 fps en su modo SD (640×480)
en la tablet Android de pruebas, en la app y en RetroArch. Está en el launcher y
en la app de Android. Una partida arcade automatizada (EASY, un asalto) en macOS
ganó dos combates, perdió el tercero, continuó, volvió a elegir el personaje y
siguió luchando; las fases posteriores, el jefe y los finales no se alcanzan
con un script y esperan una partida real.

## Controles {#controls}

La recreativa tiene cuatro botones, A B C R (SHOT1-4): el mismo panel que
BlazBlue, y las mismas disposiciones de mando con R en lugar de D
([Controles](Controls.md)).

## Sangre {#blood}

La sangre está desactivada por defecto, y GAME SETTING del menú de test solo
muestra BLOOD cuando el juego ya ha guardado sus ajustes (`sv/CONFIG.BIN`). Así
funciona el propio juego; no es algo que oculte el recomp. Para activarla:

1. Abre el menú de test, luego GAME SETTING y luego SAVE & EXIT. Este primer
   guardado crea el archivo de ajustes.
2. Reinicia el juego y vuelve a abrir GAME SETTING: BLOOD aparece ahora bajo
   CONTINUE. Ponlo en ON con derecha, y luego SAVE & EXIT.

## Archivos {#files}

La carpeta del juego necesita `game.exe`: el runtime recompila ese, no
`launcher.exe`. Las mallas y texturas están en `Bin/` (archivos `.K2MP`), los
efectos compilados en `Shader/` y los vídeos en `Bin/MOVIE` (WMV; `J_SD`
contiene las versiones SD).

## Qué necesitó {#what-it-needed}

- **Modo HD.** Al arrancar, el juego mira la primera función de la lista de
  características de la placa de E/S: un código impar, como el de las entradas
  de interruptores (0x01), selecciona HD, 1280×720 con los vídeos HD; si no,
  funciona en SD, 640×480 (4:3). La placa emulada lista primero las entradas de
  interruptores, así que el juego funciona en HD; para SD lista primero las
  entradas de monedas: el valor por defecto en Android, donde un frame de
  combate en HD necesita unos 16.5 ms de tiempo de GPU en la tablet de pruebas
  (la escena 3D a 1152×648) y la pantalla mostraba 35-40 fps; SD necesita unos
  11 ms. `X2_HD=1` / `X2_HD=0` en `x2.env` lo eligen. Los modos de pantalla
  ofrecidos incluyen 1280×720.
- **El arranque de la placa de E/S.** Las copias habituales de `game.exe` tienen
  la llamada que prepara el sondeo de la placa (0x40117a en `main`) y la espera
  de su primera respuesta sustituidas por NOPs, así que `main` leía los
  interruptores antes de cualquier sondeo y el juego siempre funcionaba en SD.
  El recompilador vuelve a poner las instrucciones originales cuando reconoce
  esos bytes (`PATCHES` en `lift.rs`).
- **Mallas `.X`.** Los escenarios son mallas `.X`: `D3DXLoadMeshFromXInMemory`
  lee archivos `.X` binarios (plantillas, normales, coordenadas de textura,
  colores de vértice, materiales, `DeclData`) en un `ID3DXMesh` cuyo
  `DrawSubset` llama el juego (`hle/d3dx_mesh.c`).
- **Estado de los efectos.** `ID3DXEffect::Begin` sin `D3DXFX_DONOTSAVESTATE`
  guarda los estados del dispositivo que cambian las pasadas, y `End` los
  restaura, como hace D3DX.
- **Matemáticas de shaders de D3D9.** El shader de los luchadores añade una luz
  puntual cuyo 1/alcance es infinito cuando no hay ninguna; el `cmp` del
  hardware elige el otro lado sin aritmética, pero la traducción mezclaba ambos
  lados, e inf × 0 volvía negros a los luchadores. `cmp` / `cnd` ahora
  seleccionan (`mix` con un vector booleano), y `pow(0, 0)` es 1 como en el
  hardware D3D9.
- **Shadow maps.** Las sombras de los luchadores muestrean una textura de
  profundidad, que en la GPU NVIDIA de la Type X2 devuelve una comparación de
  profundidad filtrada. Metal hace lo mismo (`sample_compare` en una variante de
  shader por cada sampler asignado a una textura de profundidad), y también
  Vulkan y OpenGL (`sampler2DShadow`). El juego fija el borde del sampler a los
  bits de 1.0f, profundidad 1 fuera del mapa (iluminado): los samplers de
  comparación toman el canal rojo del borde como profundidad. Los escenarios
  también leen una copia en color del mapa, con la profundidad en el rojo, con
  el mismo borde: como color eso es rojo 0.5, pero eso sombrea el fondo allí
  donde queda más allá de la mitad del alcance de la luz (una forma oscura que
  se mueve con los luchadores), así que todos los renderizadores devuelven
  blanco, que es lo que el juego quiere. El negro transparente había dejado el
  suelo oscuro en todas partes fuera del mapa, con un cuadrado iluminado que
  seguía a los luchadores. Los demás colores de borde son exactos en Vulkan
  cuando el driver tiene `VK_EXT_custom_border_color`.
- **Limitador de frames.** Antes de cada `Present` el juego duerme hasta que ha
  pasado 1/60 s desde que volvió el anterior. El runtime marca él mismo el ritmo
  de `Present`; en RetroArch, donde `Present` vuelve cuando empieza el frame del
  frontend, cada frame del core esperaba al juego el 1/60 s entero. El
  recompilador pone a 0 la frecuencia del limitador, lo que el juego interpreta
  como sin límite.
- **Enumeración de Direct3D.** La enumeración de estilo DXUT del juego descarta
  un dispositivo cuyas caps tienen `D3DPMISCCAPS_NULLREFERENCE`; las caps ya no
  lo activan, y solo existe el dispositivo HAL.
- **DirectInput.** `joyGetNumDevs` devuelve 16 (los joysticks que admite el
  driver), como hace Windows; 0 hacía fallar la inicialización de DirectInput
  del juego.
- **Notificaciones de DirectSound.** El juego pide a un buffer
  `IDirectSoundNotify`, lo libera y lo vuelve a pedir: la interfaz de
  notificación ahora comparte el contador de referencias del buffer, como en
  DirectSound, en lugar de liberarse y entregarse de nuevo.
- **Swap chains.** `GetSwapChain` / `GetNumberOfSwapChains`: la única cadena
  del dispositivo.
- HLE menor: un registro vacío (claves no encontradas), `GetAdaptersInfo`,
  posición de ventanas y teclas rápidas, DCs de memoria, matemáticas de D3DX
  (`D3DXMatrixLookAtRH`, `D3DXMatrixPerspectiveFovRH`,
  `D3DXMatrixAffineTransformation`, cuaterniones, `D3DXVec3Hermite`...),
  `D3DXFillTexture`, `D3DXFrameFind`, `D3DXCreateEffectFromFileA`, los
  cargadores de texturas sin Ex.

El juego abre `Dic32.dll`, un cliente de lector de tarjetas inteligentes, solo
desde código que este `game.exe` no ejecuta.

## Problemas conocidos {#known-issues}

- **Los vídeos parpadeaban** en Android: frames negros sueltos, unos pocos por
  minuto en algunas ejecuciones y ninguno en otras. Mostraban los overlays sobre
  una imagen negra, como haría el borrado del present de Vulkan sin su blit; el
  present ahora dibuja la imagen en una sola pasada (lo que también eliminó un
  bloque de basura junto a la imagen 4:3 en la GPU Mali). No se ha vuelto a ver,
  pero el parpadeo nunca se reprodujo a voluntad.
- **Android en HD** (`X2_HD=1`): un frame de combate necesita unos 16.5 ms de
  tiempo de GPU en la tablet de pruebas, así que los combates mantienen casi
  siempre 60 fps y bajan durante las animaciones grandes (el inicio del asalto).
  `X2_SCENE_SCALE=0.75` renderiza la escena 3D al 75% (el HUD a tamaño
  completo): 12.7 ms, 60 fps todo el tiempo.
- **Sonido de las escenas** (informado en Linux,
  [#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)): en el modo
  arcade el diálogo de la escena tras la segunda fase se corta y vuelve cuando
  empieza el combate. Aún no se ha reproducido.
