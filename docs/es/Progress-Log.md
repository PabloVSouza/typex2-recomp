<!-- translated from docs/Progress-Log.md at 0066c46 -->

# Registro de progreso

> **Traducción a fecha de 2026-12-19.** Puede que esta página no esté al día: la [página en inglés](../Progress-Log.md) es la referencia más precisa y actual. <!-- i18n-notice -->

Hitos, del más reciente al más antiguo. `git log` tiene los detalles.

## 2026-12-19: Rich Presence de Discord {#2026-12-19-discord-rich-presence}

- El player de escritorio muestra el juego y el tiempo de juego en el perfil de Discord del jugador, por el IPC local de la app de Discord (un socket Unix, una named pipe en Windows), escrito en C en su propio hilo (`runtime/src/discord.c`) en lugar de con el SDK propietario de Discord. El descriptor de cada juego lleva ahora su título (`X2GameTables.title`, de la cadena de etiquetas de `runtime/CMakeLists.txt`). Se desactiva con `X2_DISCORD=0` o en Ajustes → General del launcher.

## 2026-12-19: recreativas y encoders arcade sin fork {#2026-12-19-cabinets-and-arcade-encoders-without-a-fork}

- Un fork había cambiado el código de entrada para adaptarlo a su propio stick; ahora el mapa de botones sirve para cualquier recreativa sin tocar código: `X2_PAD` acepta moneda (`k`) y Start (`s`) como destinos, asigna back, start, misc y las cuatro palancas traseras, y llama `b0`-`b31` a los botones de un mando que SDL no tiene mapeado. Ese mando se abre como un joystick simple (hat o primeros ejes como stick); los botones en bruto de un mando con mapeo solo cuentan donde `X2_PAD` los nombra, y solo cuando SDL no informa de un botón de mando para la misma pulsación.
- En el core de RetroArch, Select y Start siguen a `back` y `start` del mismo mapa. El editor de distribución del launcher tiene filas de Moneda y Start y lee botones en bruto con Asignar.

## 2026-12-18: nuestro propio compilador GLSL → SPIR-V; ya no queda C++ en la build {#2026-12-18-our-own-glsl-spir-v-compiler-no-c-left-in-the-build}

- `gfx/glsl_spv.c` (unas 2.700 líneas de C) sustituye a glslang en el backend Vulkan: un preprocesador, un parser y un generador de SPIR-V 1.3 para el subconjunto de GLSL que usan nuestros traductores y los shaders propios del backend (bloques std140 / std430, push constants, samplers incluidos los de sombra, flujo de control estructurado, funciones de usuario integradas en sus llamadas, plegado de constantes). La build ya no compila C++ nuestro: el proyecto raíz es solo C, y el core de Android ya no enlaza libc++ (SDL todavía compila sus pocos archivos C++ en Android).
- Verificado offline contra glslang: todos los shaders volcados de los 14 juegos (más los shaders DXT y de overlay del backend), en todas sus variantes de defines, 3.143 módulos: todos pasan `spirv-val --target-env vulkan1.1`, y el número de operaciones coincide con el de glslang (tras integrar su salida) salvo los selects usados para `?:` sin efectos secundarios. Las decoraciones RelaxedPrecision coinciden con las de glslang en todas las operaciones aritméticas de las variantes mediump.
- En la tablet (Vulkan): KOF XII, XIII, XIII Climax, BlazBlue CS, KOF MI RA y KOF 2002 UM ejecutan su modo attract sin ningún fallo de compilación; el vídeo de KOF MI RA coincide con el renderizador GL. La caché de SPIR-V pasó a `vk-spv.pack` (las cachés antiguas de glslang se borran al cargar).

## 2026-12-18: el recompilador en Rust {#2026-12-18-the-recompiler-in-rust}

- `x2recomp` (2.300 líneas de C++) y las herramientas en C++ (`arc`, `kofarc`, `lifttest`) ahora son Rust, en un único workspace de Cargo en la raíz del repositorio (el launcher sigue siendo un proyecto de Cargo aparte). Los lenguajes del proyecto son C (runtime) y Rust (recompilador, herramientas, back end del launcher), más TypeScript para el front end del launcher. glslang, enlazado en el runtime para Vulkan, es el único C++ que queda, y es de terceros.
- Una traducción línea a línea: Capstone a través de su API C en bruto (`capstone-sys`, que compila el Capstone 5.0.6 incluido desde el código fuente), los mismos mapas y conjuntos en el mismo orden, las mismas cadenas de formato. Verificado contra la build en C++ enlazada al mismo Capstone: los 13 ejecutables de juegos y launchers dan una salida `gen/` idéntica byte a byte (también con `--no-natives` y `--entry`), el generador de pruebas del lifter escribe archivos `tests.c` idénticos, y `lifttest` imprime resultados idénticos para las 2.362 pruebas de SSF4 AE con las mismas entradas aleatorias (`std::mt19937` portado). Las carpetas `gen/` hechas por la build anterior con Capstone 5.0.9 de Homebrew también son idénticas.
- `kofarc` descifra TXAC mediante el `txac.c` del runtime como antes, buscando la clave por sí mismo (sin `dirent.h` en MSVC); `arc` descomprime con `flate2`. CMake ejecuta cargo para cada programa y lo copia a su ruta de siempre (`build/recompiler/x2recomp`, `build/tools/arc`, ...), así que el kit, la CI y la documentación conservan sus rutas; `X2_FETCH_CAPSTONE` y los paquetes de Capstone desaparecen.

## 2026-12-17: distribuciones de mando de consola por defecto {#2026-12-17-console-controller-layouts-by-default}

- La distribución de mando por defecto de cada juego (`padmap.c`, el `controls.ts` del launcher) es ahora la de su versión de PS3 / Xbox 360, según los manuales y guías de consola: todos los KOF como KOF XII / XIII (A C en Square Triangle, B D en Cross Circle, L1 A+C, L2 B+D, R1 A+B, R2 C+D); los botones frontales de BlazBlue CS en PS3 para BlazBlue CT / CS, Chaos Breaker y Samurai Shodown EoD (A B C D en Square Triangle Circle Cross); la propia de Persona 4 Arena (A B C D en Square Cross Triangle Circle). La de SSF4 AE ya era la de PS3.
- No encontrados para ninguna consola: los mapas completos de botones de Samurai Shodown Sen y de Dark Awake (la versión de PS3 de Chaos Breaker), los gatillos de KOF '98 UM y de 2002 UM; esos juegos siguen a su familia.

## 2026-12-14: la música MIDI de Chaos Breaker (DirectMusic) {#2026-12-14-chaos-breakers-midi-music-directmusic}

- Chaos Breaker reproduce sus 38 pistas de BGM (`sound/midi/NN.mid`) mediante DirectMusic 8; `CoCreateInstance(CLSID_DirectMusic)` fallaba, así que el juego funcionaba en silencio salvo por sus efectos de sonido (informado en [#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)).
- El uso que hace el juego, leído en su código: `IDirectMusic8` (`SetDirectSound`, `GetDefaultPort`, `Activate`, `EnumPort`), la performance (`InitAudio`, `PlaySegmentEx`, `StopEx`, `CloseDown`, `GUID_PerfMasterVolume` para el volumen y los fundidos), el loader (`GetObject` desde memoria) y los segmentos (`SetRepeats`, bucles de segmento completo). Cada cambio de pista lo desmonta todo y lo vuelve a construir.
- `hle/dmusic.c` implementa esos objetos con un secuenciador sobre TinySoundFont (MIT, `tsf.h` / `tml.h`), mezclado por `x2_dsound_mix` para que la música siga el reloj de audio. El SoundFont es GeneralUser GS 2.0.3, incrustado en la biblioteca del juego con `.incbin` (`x2/embed.h`) y referenciado por nuevos campos de `X2GameTables`; CMake y el launcher lo descargan del asset de la versión del proyecto y comprueban su SHA-256.
- Niveles medidos con el nuevo volcado WAV `X2_AUDIO_DUMP`: a 0 dB la música del modo attract llegaba a picos de +5 dBFS, unos 10 dB por encima de los efectos de sonido de los combates; el sintetizador ahora renderiza a -12 dB (música en torno a -21 dB RMS, picos de -6 a -10 dBFS con el volumen maestro por defecto del juego de -3.7 dB).
## 2026-12-11: la carpeta de datos se puede mover; Vulkan en el core de RetroArch de escritorio {#2026-12-11-the-data-folder-can-move-vulkan-in-the-desktop-retroarch-core}

- **Acerca de → Carpeta de datos → Cambiar…** ([#15](https://github.com/PabloVSouza/typex2-recomp/issues/15): ajustes y compilaciones en la misma unidad que los juegos, conservados tras reinstalar el sistema):
  - `datadir.rs` resuelve la carpeta: `X2_DATA`, luego `portable.txt` junto a la app (Windows: la carpeta del launcher; Linux: la de la AppImage) para usar `data/` allí, luego la ruta de `data-folder.txt` en la carpeta por defecto y, por último, la carpeta por defecto. El `data_dir()` de `x2-player` sigue el mismo orden.
  - Cambiarla mueve solo los elementos del launcher (el almacenamiento de la vista web comparte la carpeta por defecto en Linux), copia entre unidades conservando los enlaces simbólicos de LLVM, descarta `work/build` (las cachés de CMake guardan su ruta) y después reinicia la app. Un destino que ya tiene un `config.json` se adopta sin mover nada.
  - Prueba unitaria: mover, rechazos (archivos ajenos, una carpeta dentro de la actual), adoptar, volver a mover. El reproductor encontró una biblioteca y sus ajustes a través de `data-folder.txt` con un HOME temporal y recurrió a la carpeta por defecto cuando faltaba la carpeta.
- **Vulkan en el core de RetroArch de escritorio** (Linux, Windows; un paso hacia un core para Raspberry Pi):
  - La ruta Vulkan del core (la interfaz de negociación de RetroArch, `gfx_vk.c` sobre su dispositivo) era solo para Android por decisión de compilación. Ahora también se compila para Linux y Windows (`X2_CORE_VULKAN`, activado).
  - `gfx/vk_api.h`: con `X2_VK_LOAD` el core se compila con `VK_NO_PROTOTYPES` y toma los 89 puntos de entrada que llama del `vkGetInstanceProcAddr` de RetroArch (al crear el dispositivo, y otra vez en `context_reset` para una instancia nueva de la biblioteca). No se enlaza ninguna biblioteca de Vulkan, así que el core carga donde no hay driver de Vulkan. Cabeceras: las del sistema o, si no, Vulkan-Headers descargadas.
  - El core de Linux enlaza libstdc++ de forma estática (glslang es C++) para cargar en distribuciones más antiguas.
  - Compilado de forma cruzada para Windows aquí: la DLL no importa ninguna DLL de Vulkan ni del runtime de C++ y exporta solo `retro_*`. Los cores de macOS y Android compilan sin cambios. Todavía no se ha ejecutado en RetroArch en Linux ni en Windows.

## 2026-12-11: los juegos arrancan sin el launcher; dos reportes respondidos desde el código de los juegos {#2026-12-11-games-start-without-the-launcher-two-reports-answered-from-the-games-code}

- **`x2-player "<game folder>"`** ([#15](https://github.com/PabloVSouza/typex2-recomp/issues/15), una máquina arcade):
  - Sin `--game-lib`, el reproductor lee el `game.exe` de la carpeta (base, tamaño, entrada), abre las bibliotecas de `work/games/*/lib/` del launcher hasta que una coincide y aplica allí el `x2.env` de ese juego. Las líneas del archivo no sustituyen variables ya definidas.
  - El launcher escribe ese archivo en cada cambio de ajustes, y al arrancar para ajustes más antiguos. Es el `x2.env` de Android más `X2_FULLSCREEN`.
  - Probado en KOF '98 UM con una biblioteca compilada en una carpeta de datos temporal.
- **Acerca de → Añadir al PATH** (`player_path.rs`):
  - macOS / Linux: un script marcado en `~/.local/bin`, más una línea marcada en `~/.zprofile` en macOS.
  - AppImage: el script ejecuta la AppImage con `--x2-player`, y el launcher ejecuta su propio reproductor.
  - Windows: el `bin` del kit en el Path del usuario, mediante PowerShell.
  - Una prueba unitaria con un HOME temporal cubre el script, la línea del perfil y que no se toquen los archivos ajenos.
- **La DIFFICULTY de KOF XII funciona** ([#17](https://github.com/PabloVSouza/typex2-recomp/issues/17)):
  - Está en un singleton de ajustes en 0x6e7458 (+8: 0 EASY, 1 NORMAL, 2 HARD). Esa dirección salió de comparar volcados de memoria de arranques con y sin el ajuste guardado.
  - El código del modo arcade fija el nivel de la CPU en `0.1 × (stage − 1) + 0.5 × difficulty`, limitado a 0..1. Un combate trazado en EASY leyó 0.0.
  - El ajuste sobrevive a SAVE & EXIT. En el modo "versus" el juego lee +0x24 en su lugar.
- **La sangre de Samurai Shodown EoD** ([#16](https://github.com/PabloVSouza/typex2-recomp/issues/16)): GAME SETTING elige el menú con BLOOD solo cuando se cargó `sv/CONFIG.BIN` (el flag en 0x18aa9b0, fijado por el cargador en 0x41e0b8). Una instalación nueva lo muestra tras el primer SAVE & EXIT. Con BLOOD ON los combates muestran sangre.

## 2026-12-08: los sonidos de golpe de KOF MI RA {#2026-12-08-kof-mi-ras-hit-sounds}

- **Los buffers de un solo disparo se rebobinan al llegar al final.** Se informó como "algunos efectos de sonido de golpes silenciados"
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)). El juego duplica cada
  sonido en un pool y vuelve a reproducir las copias solo con `Play` (6 llamadas a `SetCurrentPosition`
  en un combate). `advance` (`dsound.c`) dejaba un buffer sin bucle que se había reproducido hasta el final
  con el cursor allí, así que 70 de 133 reproducciones en un combate automatizado empezaban al final y
  se detenían enseguida. DirectSound (y Wine) devuelven el cursor a 0: ahora aquí también; el
  audio del combate suena de media 3.8 dB más alto con los golpes de vuelta.

## 2026-12-07: dos jugadores en un teclado {#2026-12-07-two-players-on-one-keyboard}

- **Teclas como mandos.** El teclado del reproductor independiente era fijo (flechas y Z X C V para el jugador
  1, solo start y moneda para el jugador 2). Ahora las teclas de cada jugador hacen de mando: direcciones,
  start, moneda y los diez botones del mando, que pulsan lo que indique la distribución de mando del juego, así que cada
  juego tiene sus botones y un `X2_PAD` personalizado también se aplica a las teclas. Las teclas se nombran por
  posición como las nombran los navegadores (KeyboardEvent.code), de modo que la sección Teclado del launcher
  las captura al pulsarlas y guarda `X2_KEYS` con lo que difiere de los valores por defecto
  (`keymap_init`, `platform_sdl.c`).

## 2026-12-07: resolución, relación de aspecto y modo de pantalla para todos los juegos {#2026-12-07-resolution-aspect-ratio-and-display-mode-for-every-game}

- **Modos SD.** Se pidió 4:3 en un CRT ([#15](https://github.com/PabloVSouza/typex2-recomp/issues/15)):
  KOF XII elige 1280×720 o 640×480 a partir de un byte de la información de la placa de E/S (`0x6da3c4`), el mismo
  orden de la lista de características que cambia el modo de Samurai Shodown EoD. `X2_HD=0` se aplica ahora a todos los juegos;
  probado en los 14, da 640×480 también en SSF4 AE, ambos BlazBlue, KOF XII y Persona 4 Arena.
  SSF4 AE y BlazBlue CT componen una imagen 4:3 (BlazBlue recorta los laterales de su arte); KOF XII
  dibuja su imagen 16:9 entre barras, BlazBlue CS y Persona 4 Arena una de 5:3 (como su
  1280×768). `x2_picture_height` (`boot.c`) da a cada front end esa franja, generalizando el recorte de KOF
  XIII Climax.
- **Aspecto y modo de pantalla.** `X2_ASPECT` (stretch, 4:3, 16:9) en `gfx_present_fit`, que comparten
  los tres renderizadores; `X2_DISPLAY_MODE` cambia el modo de la pantalla en pantalla completa. El launcher
  muestra las resoluciones de cada juego (`games.rs`), y el core de RetroArch tiene una opción Resolution.

## 2026-12-06: el launcher lee la salida de los juegos sea cual sea su codificación {#2026-12-06-the-launcher-reads-game-output-whatever-its-encoding}

- **Los juegos se congelaban al arrancarlos desde el launcher** en cuanto imprimían una línea que no era UTF-8:
  el launcher leía su salida con `lines()` de Rust, que falla con UTF-8 no válido, y
  `map_while(Ok)` terminaba el lector. Después nada vaciaba el pipe, así que el juego se bloqueaba
  en una escritura posterior. KOF '98 UM imprime Shift-JIS en la selección de miembros y se congelaba en SAVE&EXIT de su
  menú de test ([#14](https://github.com/PabloVSouza/typex2-recomp/issues/14)); arrancado desde una
  shell, nunca pasaba. `output_lines` (`lib.rs`) sustituye ahora los bytes no válidos, para el juego
  y para las herramientas de compilación.

## 2026-12-06: el sonido en streaming de Gouketsuji {#2026-12-06-gouketsujis-streamed-sound}

- **Los buffers de DirectSound cuyo tamaño no es un número entero de frames** se reproducen como un anillo de bytes: Gouketsuji
  envía bloques de 22050 bytes a buffers estéreo de 16 bits de 56447 bytes en desplazamientos tomados módulo el
  tamaño, así que cada vuelta mueve el punto donde empiezan los frames (3 bytes en ese caso). El mezclador sigue esa fase
  y lee frames a través del final del buffer; las lecturas alineadas a frames habían convertido la música en
  ruido tras la primera vuelta ([#13](https://github.com/PabloVSouza/typex2-recomp/issues/13)).
  Los buffers de frames enteros (todos los demás juegos) se leen exactamente igual que antes.

## 2026-12-05: texturas de volumen {#2026-12-05-volume-textures}

- **Texturas de volumen (3D)** en los tres renderizadores (GL `GL_TEXTURE_3D`, Metal `MTLTextureType3D`,
  imágenes 3D de Vulkan), `CreateVolumeTexture` de D3D9 / D3D8 (LockBox, UnlockBox, GetLevelDesc) y
  `D3DXCreateVolumeTextureFromFileInMemoryEx` de D3DX. Las subidas direccionan la capa z del nivel l como
  `z << 4 | l`, igual que las caras de los cubemaps; el front end convierte los volúmenes a BGRA8 (o mantiene RGBA16F /
  RGBA32F), así que los renderizadores no manejan formatos 3D comprimidos ni de 16 bits. Persona 4 Arena carga
  una (128×128×8 DXT1) en algunos escenarios y fallaba ahí sin ellas
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)).

## 2026-12-02: todos los juegos probados a mano en macOS y Android {#2026-12-02-every-game-tested-by-hand-on-macos-and-android}

- El mantenedor ha jugado a todos los juegos compatibles en macOS y en la app de Android, salvo
  Samurai Shodown: Edge of Destiny (en curso); la documentación elimina las notas de "automatizado" y "aún no
  jugado a mano". Los estados en RetroArch no cambian.

## 2026-12-01: Persona 4 The Ultimate in Mayonaka Arena; XACT 3 {#2026-12-01-persona-4-the-ultimate-in-mayonaka-arena-xact-3}

- **XACT 3** (`hle/xact.c`): el motor de sonido de Persona 4 Arena, creado mediante COM. Lee
  los ajustes globales (categorías, variables), los sound banks (cues simples y complejos, sonidos,
  pistas, eventos play-wave, variaciones de wave y de sonido) y los wave banks en memoria (MS ADPCM y
  PCM), y mezcla las voces de los cues en la salida de DirectSound. Las estructuras siguen el FACT de FAudio.
  Todavía no: curvas RPC, DSP, transiciones, eventos de volumen / tono, notificaciones, bancos en streaming.
- **Persona 4 Arena** supera su arranque de sonido y su arranque de NESiCAxLive y reproduce su
  modo attract sin conexión ("NESiCA can't be used"): su libnesys lee primero un estado en cada
  respuesta (1 = ok: hello, IP global, ajustes de red), toma una clave `card_id` como tarjeta (lo que
  lleva a MSXML 4) y, tras el hello, espera el estado de la tarjeta, la petición 0x2, respondida con
  la respuesta 0x106 (sin tarjeta). La moneda y el start funcionan, y la selección de personaje aparece (plantel, perfiles,
  temporizador) en cuanto se responden dos peticiones más: el inicio de partida (0x4, respuesta 0x110) y el registro
  de ingresos (0x1d, respuesta 0x124 que repite los primeros 8 bytes de la petición); su escena espera a que la cola de tareas de NESiCA
  esté vacía. `CreateFontA` crea una fuente real (era un handle de relleno, que dejaba
  a `GetGlyphOutline` sin fuente y al juego con un `bad_alloc`).
- **Combates:** los scripts de los personajes están cifrados con TXAC y este volcado no tiene
  clave `TypeXmulti/txac` (la clave de KOF XIII Climax no los abre). TeknoParrot / OpenParrot
  y windowsarcadeloader llevan las claves de servicio de cada juego en su código fuente; el proyecto
  no guarda ninguna (decisión del mantenedor): el launcher descarga el código fuente de OpenParrot en un
  commit fijado, comprueba el SHA-256 de la clave y la escribe en la carpeta del juego (`keys.rs`).
  Con ella los combates funcionan con su HUD, sus comentarios y su sonido (hasta 8 voces de XACT).
  Su panel es el de BlazBlue (A B C D en SHOT1-4); Metal y GL dibujan igual la selección de personaje.

## 2026-11-30: Chaos Breaker {#2026-11-30-chaos-breaker}

- **Chaos Breaker** (Type X, 2004, `chaosbreaker`), el primer juego con el motor propio de Taito,
  funciona en macOS: modo attract, moneda / start, How to Play, selección de personaje y de orden,
  combates con controles que funcionan, el menú de test; Metal y GL dibujan los mismos frames. Necesitó
  dos llamadas Win32 (el área de trabajo de `SystemParametersInfoA`, `SearchPathA`); Direct3D 8 funciona
  sobre D3D9 como en KOF MI Regulation A, y la placa de E/S es JVS en COM2.
- Su panel es el de BlazBlue (A B C D en SHOT1-4), así que se une a esa familia en `padmap.c`, en los
  presets de stick del core y en las distribuciones del launcher. KOF '98 UM FE, añadido hoy mismo,
  faltaba en el preset de stick KOF del core.

## 2026-11-30: The King of Fighters '98 Ultimate Match Final Edition; archivos BMP en D3DX {#2026-11-30-the-king-of-fighters-98-ultimate-match-final-edition-bmp-files-in-d3dx}

- **KOF '98 UM Final Edition** (NESiCAxLive, `kof98umfe`) funciona: modo attract, el menú
  de test, el aviso de NESiCA, la selección de modo / miembros / orden y los combates en macOS (Metal y
  GL), y un combate automatizado a 60 fps en la app de Android (Vulkan, unos 3 ms de trabajo del juego
  por frame). Está construido como KOF 2002 UM y no necesitó E/S nueva: la placa de E/S FAST
  (`iDmacDrv32.dll`) para los controles, el lector de tarjetas NESiCA en COM2, el cliente del pipe
  nesys. Su texto en japonés necesitó la página de códigos 932, como los demás juegos de NESiCAxLive.
- **Archivos BMP en D3DX** (`image.c`: sin comprimir de 8, 24 y 32 bits). El modo attract
  fallaba al cabo de unos dos minutos y medio en una llamada a través de la dirección 0x410: el juego
  carga sus pantallas de logotipos desde BMP de 24 bits con `D3DXCreateTextureFromFileExA` y añade
  cada resultado a una lista sin comprobarlo, desde una variable sin inicializar. Las cargas
  fallidas dejaban ahí un puntero obsoleto, una textura de paleta que el juego liberaba después. KOF
  2002 UM carga los mismos archivos y tenía el mismo fallo en el modo attract (ya corregido); KOF MI
  Regulation A, el otro juego con nombres de BMP, los carga por su cuenta (frames sin cambios).
- Descubierto por el camino: `X2_SHOT` mantiene el juego en marcha después del último frame salvo que
  se defina `X2_SHOT_EXIT=1`, y una ejecución detenida con SIGTERM registra `ExitProcess(0)`; ninguna de las dos cosas
  significa que el juego se cierre.

## 2026-11-26: las ranuras de textura vacías se leen como negro transparente (el escenario de Bang en BlazBlue CT) {#2026-11-26-empty-texture-slots-read-transparent-black-blazblue-cts-bang-stage}

- **Formas negras en el escenario de Bang** (issue #7): el templo, los postes y
  cadenas del primer plano y los engranajes aparecían como siluetas negras en todos los renderizadores. Su pixel
  shader muestrea una superposición en el sampler 0 (segundas coordenadas de textura) y la
  textura difusa en el sampler 1, y usa la superposición solo donde su alfa es mayor que 0.
  El juego deja vacío el sampler 0 en estas mallas; nuestro relleno para una ranura vacía
  era negro opaco, así que la superposición multiplicaba el color hasta el negro. El relleno
  es ahora (0, 0, 0, 0) en GL, Metal y Vulkan, que es lo que evidentemente devuelve la
  máquina. Las capturas del modo attract de todos los juegos no muestran cambios más allá de la temporización entre ejecuciones
  (la compilación antigua, recompilada, difiere de sí misma en la misma medida).
- `X2_DRAWLOG_PX=x,y` elige el píxel que el registro de dibujado de GL informa tras cada dibujado.

## 2026-11-26: ids de hilo antes de que el hilo se ejecute; el core reproduce en su propio hilo (Gouketsuji a 60 fps en RetroArch) {#2026-11-26-thread-ids-before-the-thread-runs-the-core-replays-on-its-own-thread-gouketsuji-60-fps-in-retroarch}

- **El cuelgue de arranque de KOF 2002 UM** en la autenticación con el servidor (alrededor de 1 de cada 8 arranques): libnesys
  arranca sus hilos del pipe con `_beginthreadex(..., &entry->id)`, y cada hilo
  se busca a sí mismo en esa tabla con `GetCurrentThreadId`. `CreateThread` escribía
  `*lpThreadId` después de arrancar el hilo, así que un hilo que se ejecutaba primero no se
  encontraba y terminaba. `CreateThread` y el `_beginthreadex` de la HLE crean ahora el
  hilo suspendido, escriben el id y luego lo reanudan. 16 de 16 arranques pasaron;
  revisado el modo attract de todos los juegos.
- **Gouketsuji en RetroArch: 60 fps** (eran unos 46 en combate). Se acumulaban tres límites:
  - **Reproducción en `retro_run`.** El core reproducía los frames del juego en el hilo de
    RetroArch, en serie con su espera de vsync en `video_cb` y su sincronización de audio (4-6 ms
    de reproducción + 4-8 + 4-6 ms). El core Vulkan reproduce ahora en su propio hilo
    (`X2_REPLAY_THREAD=0` para el método antiguo); `retro_run` toma un frame reproducido
    por llamada y lo copia bajo un cerrojo compartido con la reproducción. Dos trampas
    por el camino: el reloj del juego contaba frames reproducidos, que el hilo
    reproduce de golpe, así que el juego iba al doble de velocidad (ahora cuenta los frames
    entregados al frontend, `gfx_clock_count_shown`); y tomar todos los frames reproducidos
    de golpe, o contar uno por cada llamada a `gfx_vk_run_frames` cuando reproduce
    dos, perdía el frame de ventaja y volvía a la sincronía estricta (30 fps).
  - **GPU.** Unos 146 cambios de render target por frame (sprites construidos en un
    target de 2048x1024 a la resolución del juego y luego copiados al backbuffer): 15
    ms de GPU a 2x, demasiado junto al propio dibujado de RetroArch. Aquí 2x no añade detalle,
    así que el backbuffer va por defecto a 1x en este juego (7-11 ms). Un área de
    renderizado más pequeña redujo las pasadas del backbuffer de 6.2 a 3.8 ms en la Mali, pero no
    las de 2048x1024 (no se siguió).
  - **El limitador de frames del juego** (15.78 ms tras el frame anterior) chocaba con
    el reloj de RetroArch: desactivado en el core (`X2_LIMITER=1` lo conserva); con él, los combates
    iban a 18-24 ms por frame incluso con el hilo de reproducción.
  - SSF4 en RetroArch: la misma proporción de frames tardíos con y sin el hilo
    (dos ejecuciones de cada); reinicio, cierre y cambio de juego revisados en la tablet.

## 2026-11-26: 0.7.0; Shift-JIS para los juegos de NESiCAxLive {#2026-11-26-070-shift-jis-for-the-nesicaxlive-games}

- **Página de códigos 932** para KOF 2002 UM y Gouketsuji (`cp932.c`, una tabla generada
  una vez desde el iconv del anfitrión): `GetACP`, `GetCPInfo`, `IsDBCSLeadByte`, ambas
  conversiones, `GetGlyphOutlineA` y `DrawTextA` de D3DX y los nombres de fuente. La pantalla de
  arranque de KOF 2002 UM se lee correctamente; muestra que el control exclusivo de NESiCA
  falló, porque el cliente informa de que no hay tarjeta (un id de tarjeta llevaría a
  MSXML 4).
- **El peso Black en Android**: Gouketsuji pide el peso 900; la negrita sintética
  engrosa los trazos em / 9 (antes em / 14).
- **Pruebas en RetroArch** en la tablet: KOF 2002 UM combate a 60 fps (1.9 ms de trabajo
  del juego por frame). Gouketsuji va a 40-58 fps: espera a su propio temporizador tras
  cada Present, en serie con el reloj de RetroArch. Dos frames en vuelo, y
  no esperar al frame en absoluto, fueron ambos peores (reproducían los frames
  en cola); queda para después de la versión.
- Publicada la 0.7.0: KOF 2002 UM, Gouketsuji, los ajustes del core y el mando táctil,
  la corrección de barreras de Vulkan, las texturas de 16 bits en OpenGL ES.

## 2026-11-25: distribuciones de botones táctiles; el core de RetroArch recibe todos los ajustes, por juego; texturas de 16 bits en OpenGL ES {#2026-11-25-touch-button-layouts-the-retroarch-core-gets-every-setting-per-game-opengl-es-16-bit-textures}

- **Botones táctiles** (independiente y app): la distribución de este proyecto, Neo Geo (A B C D
  en fila) o un mando personalizado de dos filas de cuatro (`X2_TOUCH_BUTTONS`, los
  ajustes del juego en el launcher). Los botones se acercaron al borde de la pantalla, COIN
  / START abajo en el centro (arriba cuando tres o cuatro columnas no dejan
  sitio).
- **Las superposiciones son compartidas** (`overlay.c`): el contador de FPS y el mando táctil
  salieron de `platform_sdl.c` sin cambios (los frames GL del independiente son idénticos byte a byte),
  así que el core también los dibuja: en el framebuffer de RetroArch con GL, y con
  Vulkan dibujando su imagen de salida en lugar de copiarla cuando hay superposiciones
  en cola (`gfx_vk_output`). El puntero de RetroArch numera los toques por orden, así que
  cada uno se empareja con el dedo más cercano del frame anterior.
- **Hasta los bordes de la pantalla.** RetroArch pone bandas a la imagen del core, así que
  las superposiciones dibujadas dentro de la imagen terminaban en sus bordes. Mientras se ve el mando táctil o
  el contador de FPS, la imagen del core toma la forma de la pantalla (preguntada a
  Android mediante JNI: `getRealMetrics`, una vez por segundo por la rotación), con la
  imagen centrada en ella, o arriba con el mando debajo en vertical.
- **Las Core Options** contienen todos los ajustes de la página del juego en la app. Por juego, sin
  el "Save Game Options" de RetroArch: el core guarda `<saves>/typex2/<game>.opt`,
  envía sus valores al menú cuando arranca el juego
  (`RETRO_ENVIRONMENT_SET_VARIABLE`) y guarda cada cambio. Solo se listan las posiciones táctiles
  personalizadas del juego actual (ocho por familia de botones, con los nombres
  del juego). `x2.env` conserva los switches de depuración; los ajustes del core
  tienen prioridad sobre él (`x2_env_override`, después de que `x2_boot` vuelva a leer `x2.env`).
- **OpenGL ES dibujaba en negro los sprites de KOF '98 UM.** Sus paletas son texturas A1R5G5B5,
  subidas como `GL_BGRA` + `GL_UNSIGNED_SHORT_1_5_5_5_REV`, que
  OpenGL ES 3 rechaza; la paleta se quedaba vacía. Ahora (igual que A4R4G4B4) se
  convierten a `5_5_5_1` / `4_4_4_4` al subirlas. Se encontró volcando la
  textura de la paleta (`X2_DUMPTEX`) en la tablet y en el Mac.
- `retro_host` incorpora opciones del core (`--option`, `--option-at`) y toques
  (`--touch`) para probarlo sin RetroArch.

## 2026-11-25: The King of Fighters 2002 Unlimited Match {#2026-11-25-the-king-of-fighters-2002-unlimited-match}

- **Segundo juego de NESiCAxLive en el mismo día**, un volcado en formato TeknoParrot
  ([página](Game-KOF-2002-UM.md)). Tras 24 importaciones que faltaban (OLE Automation,
  fuentes GDI ANSI, pipes con nombre, el D3DX de depuración), no arrancaba sin el
  cliente de NESiCAxLive: reintenta el pipe `\\.\pipe\nesys_games` cada segundo.
- **El cliente** (`hle/nesys.c`): un pipe cuyas lecturas overlapped quedan pendientes
  hasta que existe una respuesta. Las peticiones de la secuencia de arranque y las respuestas que esperan
  salieron del propio código del juego: su analizador de respuestas asocia tipos de respuesta a
  eventos, cada estado de arranque marca el evento que espera y llama a un emisor que
  envía el número de petición. Basta con cargas vacías (el juego marca esos
  eventos como hechos digan lo que digan); un `card_id` vacío lo aleja de sus
  peticiones a MSXML 4.
- **Por el camino:** las funciones de iDmacDrv32 son cdecl (la limpieza stdcall de la HLE
  corrompía un `this` guardado); las esperas sobre cosas que no son objetos fallan de inmediato como en
  Windows; un glifo en blanco ocupa 0 bytes, no `GDI_ERROR` (que se convertía en un `new` de 4 GB
  y `std::bad_alloc`; `RaiseException` ahora nombra el tipo de C++ y la cadena de llamadas
  del juego); el lector de tarjetas NESiCA en JVS (`0x26`, `0x61`, `0x62`); sus A B C
  D en SHOT1-4 de la máquina (`kof_button` en `padmap.c`).
- Frames de Metal y GL idénticos; los otros diez juegos sin cambios. En la tablet:
  un combate automatizado a 60 fps con unos 1.3 ms de trabajo del juego por frame.

## 2026-11-25: Gouketsuji Ichizoku Matsuri Senzo Kuyou; barreras write-after-write en Vulkan {#2026-11-25-gouketsuji-ichizoku-matsuri-senzo-kuyou-vulkan-write-after-write-barriers}

- **Juego nuevo** (pedido en Discord), la versión NESiCAxLive (versión 1.0.1,
  2011/12/1). De la primera ejecución a los combates en un día; detalles en
  [su página](Game-Gouketsuji-Matsuri.md):
  - 18 importaciones que faltaban (llamadas de archivos, registro e ini con caracteres anchos, mapeos
    de archivos, `d3dx9_39.dll`), luego la placa de E/S `iDmacDrv32.dll` de Taito, leída
    como registros (`hle/idmac.c`): ambos nodos deben aparecer como enlazados o el juego
    muestra FAST IO INITIALIZE ERROR; un nodo por jugador.
  - Su sistema de tareas sale de las tareas con `longjmp`. El lifter empareja cada llamada al
    `_setjmp3` de MSVC con un `setjmp` del anfitrión; el dispatcher continúa ahí cuando
    el juego salta de vuelta.
  - Todo se dibuja con `ID3DXSprite`, y el menú de test con `ID3DXFont`:
    ambos son reales ahora (`hle/d3dx_sprite.c`, `hle/d3dx_font.c`).
  - El vídeo de apertura: el sample grabber informaba del YV12 de 1280×720 de KOF XII
    se pidiera lo que se pidiera (el juego copiaba 720 filas en su textura de 480 filas,
    lo que se encontró con un watchpoint de escritura), y `WaitForCompletion` decía "hecho" al instante.
  - Los frames de Metal y GL son idénticos byte a byte; los modos attract de los otros nueve juegos
    sin cambios. En la tablet: combates automatizados a 60 fps en la app.
- **Validación de Vulkan (#7):** `X2_VK_VALIDATE=1` ejecuta la capa de Khronos con
  comprobaciones de sincronización. En la tablet (la app de depuración con la capa en su
  carpeta de datos) BlazBlue CT mostró WRITE_AFTER_WRITE: un `StretchRect` a un
  target que seguía en `TRANSFER_DST`, y subidas de texturas seguidas, no recibían
  barrera, ya que `transition()` no graba nada cuando el layout no
  cambia. `to_transfer_dst()` añade la barrera de escritura a escritura; la capa queda
  en silencio durante todo un combate, y CT sigue manteniendo 60 fps sin frames tardíos.
  El driver de escritorio de NVIDIA podría haber estado ejecutando esas escrituras fuera de orden.
- **Los paquetes de Android llevan el runtime:** una corrección del runtime requiere recompilar los paquetes
  y enviarlos; recompilar solo la app (`x2app`) cambia únicamente el launcher.

## 2026-11-23: las texturas liberadas liberan sus niveles (cuelgue de BlazBlue CT) {#2026-11-23-released-textures-free-their-levels-blazblue-ct-crash}

- **Reporte (#6, Windows):** BlazBlue CT se colgaba tras unos 11 000 frames:
  `vm_alloc(00000000, 100020, heap-large) failed`, y luego un fallo del anfitrión con el
  NULL que recibía el juego.
- **Reproducido en macOS:** la memoria usada del juego crecía unos 300 MiB por cada
  combate del modo attract (1.25 GB en el frame 27 000; el juego tiene 2 GB). Los bloques grandes
  vivos venían en parejas desde un cargador (`0x415750`): una textura y su copia intermedia
  en memoria del sistema, rellenada y copiada con `UpdateTexture`.
- **Causa:** las superficies de nivel de una textura son objetos COM que tienen una referencia
  de la textura y sus píxeles en memoria del juego. Liberar la textura
  liberaba la textura pero nunca soltaba esa referencia, así que todos los niveles seguían
  vivos. Todos los juegos tenían esta fuga; CT carga de nuevo las texturas de cada combate.
- **Corrección:** destruir una textura (o una textura cúbica) libera sus niveles
  (`x2_com_release`), y un nivel libera sus píxeles cuando desaparece su última referencia.
  Un nivel que el juego todavía tiene (`GetSurfaceLevel`) sigue vivo. Con estados
  guardados en uso, la textura se conserva como antes y libera sus niveles cuando
  sale de la lista de conservación. CT se estabiliza ahora en unos 400 MiB a lo largo de 30 000 frames.

## 2026-11-19: controles de RetroArch en Android, el texto de SSF4 en Vulkan {#2026-11-19-retroarch-input-on-android-ssf4s-text-on-vulkan}

- MP+MK (Focus Attack) fallaba en RetroArch con un stick arcade: el stick
  informa de ambos botones en un mismo reporte evdev, pero Android pasa a RetroArch un
  evento de tecla cada vez y, con Input Block Timeout a 0, el segundo llega 16-31
  ms después. 2 ms lo arreglan (un ajuste de RetroArch, documentado). `X2_PADLOG`
  frente a `getevent -lt` lo mostró; ahora también registra direcciones, lo que mostró
  que los fallos de supermovimientos venían del stick, no del frontend.
- Marcas sueltas alrededor del texto pequeño de SSF4 en Vulkan: la caché de glifos se rellena
  letra a letra, y una imagen nueva de Vulkan contiene lo que una textura liberada dejó
  en su memoria (GL y Metal entregan almacenamiento a cero). Una textura cuya primera
  subida es parcial ahora se borra primero. `X2_DXT_CHECK=1` (la decodificación DXT en la GPU
  leída de vuelta frente al decodificador de la CPU) descartó el decodificador por el camino.

## 2026-11-18: Samurai Shodown: Edge of Destiny a 60 fps en Android (modo SD) {#2026-11-18-samurai-shodown-edge-of-destiny-at-60-fps-on-android-sd-mode}

- El interruptor HD no era el bit 0 de los interruptores del sistema: `main` comprueba el bit 0 del primer
  código de función de la lista de características de la placa de E/S (entradas de interruptores, 0x01, así que HD
  siempre que la placa responde). Enumerar primero las entradas de monedas da el modo
  SD, 640×480: unos 11 ms de tiempo de GPU por frame de combate en la tablet
  frente a 16.5 ms en HD, así que los combates mantienen 60 fps. SD es lo predeterminado en Android;
  `X2_HD` lo elige.
- La presentación de Vulkan borraba la imagen de la swapchain y copiaba con blit la imagen del juego
  en ella. En la Mali-G57 eso dejaba un bloque de basura en el tile de pantalla
  donde termina una imagen 4:3, y las grabaciones de pantalla de los vídeos mostraban frames
  sueltos con las superposiciones sobre una imagen negra (borrado sin blit). La
  presentación es ahora una sola render pass: borrado, la imagen como un quad, superposiciones.

## 2026-11-18: Samurai Shodown: Edge of Destiny en Android, en el launcher {#2026-11-18-samurai-shodown-edge-of-destiny-on-android-in-the-launcher}

- **Launcher:** el juego aparece en la lista (tamaño de imagen 0x3344000, entrada 0x4d9fa0;
  `launcher.exe` tiene la misma identidad, `game.exe` se encuentra primero) con un
  preset de stick de 8 botones.
- **Botones:** el INPUT TEST del menú de test muestra A B C R en SHOT1-4 de la máquina,
  el panel de BlazBlue: la misma distribución de mando por defecto, con R en lugar de D.
- **Shadow maps en Vulkan:** los samplers 2D de píxel que solo se leen mediante `x2_t2d` /
  `x2_t2dp` (`Sm3Info.samplers_shadow`) son `sampler2DShadow` en la
  variante `X2_SHADOW<n>` (bits 1-16 de la clave de variante del pixel shader), muestreados con un
  sampler de comparación (lineal cuando los formatos de profundidad admiten filtrado). Metal usa la misma
  máscara: un sampler que también se lee con un LOD explícito nunca se convierte en depth2d.
  Todos los shaders volcados compilan con glslang con y sin las definiciones
  de sombras.
- **Borde del shadow map:** el juego fija el borde a los bits de 1.0f
  (0x3f800000), "iluminado fuera del mapa"; leído como color era negro
  transparente, profundidad 0, así que el suelo fuera de un cuadrado alrededor de los luchadores quedaba en
  sombra. Los samplers de comparación toman el canal rojo del borde (la profundidad).
- **Android:** funciona con el Vulkan de la tablet de prueba a 60 fps de juego, pero la GPU
  necesita unos 16.5 ms por frame de combate (la escena a 1152×648, ~9 ms), así que la
  pantalla pierde frames.

## 2026-11-17: los combates de Samurai Shodown: Edge of Destiny se renderizan {#2026-11-17-samurai-shodown-edge-of-destinys-fights-render}

- **Escenarios:** son mallas `.X` dibujadas con `ID3DXMesh::DrawSubset`, cuya
  llamada a `SetStreamSource` pasaba un argumento de menos: el stride era basura
  y todos los triángulos colapsaban. Las llamadas al juego del código de mallas ahora cuentan sus
  argumentos.
- **Luchadores:** siluetas negras. Su shader añade una luz puntual cuya
  constante 1/rango es infinita cuando no hay ninguna; el `cmp` de D3D9 elige el
  otro lado, pero la traducción mezclaba ambos e inf × 0 daba NaN. `cmp` /
  `cnd` son ahora selecciones (`mix` con un vector booleano; una sobrecarga en MSL), y
  `pow(0, 0)` es 1 como en el hardware D3D9. Cambian 136 de los 774 shaders
  volcados; todos compilan (Metal, glslang para Vulkan).
- **Estado de los efectos:** `Begin` sin `D3DXFX_DONOTSAVESTATE` recuerda cada
  estado del dispositivo que cambia una pasada, y `End` lo restaura, como hace D3DX.
- Revisado de nuevo el modo attract de todos los demás juegos.

## 2026-11-17: Samurai Shodown: Edge of Destiny arranca {#2026-11-17-samurai-shodown-edge-of-destiny-boots}

- **Juego nuevo:** `games/sse`, desde `game.exe`. El modo attract, los vídeos, la moneda,
  la selección de personaje, las pantallas de historia y los combates funcionan en macOS a 60 fps.
- **Modo HD:** el bit 0 de los interruptores del sistema de la placa de E/S elige el monitor HD
  (1280×720) al arrancar. Las copias de `game.exe` que circulan tienen anuladas con NOP la llamada de
  arranque de JVS y su espera, así que los interruptores se leían antes de cualquier sondeo; una
  entrada de `kPatches` las restaura, y la placa emulada fija el bit para
  este juego. 1280×720 está ahora entre los modos de pantalla.
- **Mallas D3DX:** un lector de `.X` binario e `ID3DXMesh`
  (`hle/d3dx_mesh.c`); 38 mallas se cargan al arrancar.
- **Correcciones compartidas con otros juegos:** `PrimitiveMiscCaps` ya no declara
  `NULLREFERENCE` (las enumeraciones al estilo DXUT descartaban el dispositivo); los dispositivos REF y SW
  no están disponibles; `joyGetNumDevs` devuelve 16 como en Windows;
  `IDirectSoundNotify` comparte el contador de referencias de su buffer (la nueva consulta del juego
  devolvía un objeto liberado, que acababa escribiendo en una textura); swap chains del
  dispositivo. Revisado el modo attract de todos los demás juegos; la salida GLSL, ESSL y Vulkan del
  traductor de shaders es idéntica byte a byte en los 774
  shaders volcados, y el MSL compila.
- **Shadow maps (Metal):** una textura de profundidad en un sampler 2D se lee como lo hace
  el hardware de NVIDIA, como una comparación filtrada de z (z/w) con la profundidad
  almacenada: una variante de shader `depth2d` y un sampler de comparación.
- **Pendiente:** la pasada 3D principal del combate es casi negra (los colores de los vértices y las
  constantes parecen correctos; falta encontrar la causa).

## 2026-11-17: estados guardados probados en RetroArch en Android {#2026-11-17-save-states-tested-in-retroarch-on-android}

- **Probados** en la tablet, en el combate del modo attract de BlazBlue CT: guardado de 343-370 MB,
  pausa de unos 20 ms, copia de 230-270 ms; pausa de carga de 17 ms, restauración de 190 ms.
- **Carga rechazada sin aviso:** RetroArch serializa una copia de seguridad "Undo Load State"
  justo antes de cada carga, y el core rechazaba cualquier segunda operación
  en menos de 0.5 s (pensado para rewind y run-ahead). Ahora solo se rechaza una tercera en menos de 1 s,
  con un mensaje.
- **Pausa de un segundo tras los vídeos:** el hilo alimentador de DirectShow sobrevive
  al vídeo y no tenía punto de parada, así que cada estado esperaba al plazo de reserva de
  1 s. Ahora se detiene en su espera de 33 ms. Una parada lenta registra el hilo
  que la retrasó.
- RetroArch comprime el archivo tras guardar (unos 20 s para 343 MB en la
  tablet); Load State no hace nada hasta entonces.

## 2026-11-16: optimización en tiempo de enlazado; KOF XIII Climax mantiene 60 fps en Android {#2026-11-16-link-time-optimisation-kof-xiii-climax-holds-60-fps-on-android}

- **Hallazgo:** `X2_PROF` en la tablet, combate de Climax en el escenario del templo
  japonés. El 9 % del hilo del juego era `f_0046c970`, `return this->field0`.
  El juego se compiló sin optimizar, así que sus rutas más usadas son llamadas a getters
  de una línea. Cada llamada vuelca todos los registros en `X2Cpu` y los recarga, y
  los archivos generados son archivos C separados, así que no se hacía inlining de nada.
- **ThinLTO** (`X2_GEN_LTO`, activado por defecto en Android) hace inlining entre ellos. El
  enlazado parcial por juego del core libretro (`ld.lld -r`) se encarga del LTO.
  - Hilo del juego en los mismos escenarios: calle 15.3 → 12.7-13.9 ms, mercado
    nocturno ~17.5 → 10.8-13.0 ms. Todos los escenarios probados están en 10.8-13.2 ms con
    menos de 1 frame tardío por cada 120.
  - SSF4 baja unos 1.5 ms; los demás juegos no cambian o van más rápido
    (revisado en combates en la tablet).
  - Ocho enlazados LTO a la vez hicieron que un Mac de 18 GB usara swap durante más de una hora, así que
    se ejecutan de uno en uno en un pool de jobs de Ninja. Una compilación completa para Android tarda unos
    13 minutos.
- **Llamadas indirectas:** `x2_lookup` más `run` eran el siguiente ~8 %.
  - Los puntos de llamada indirecta guardan ahora en caché su último destino recompilado (`X2_ICALL`:
    dirección y desplazamiento en una palabra de 64 bits).
  - La mayoría de las búsquedas resultaron ser importaciones, alrededor de un millón de llamadas por segundo en
    Climax (`InterlockedExchangeAdd`, `D3DXVec4Transform`, métodos de D3D9).
    Ahora se despachan antes de buscar en la tabla, y `x2_lookup`
    desapareció del perfil.
- **Los frames tardíos que le quedan a SSF4** (1-7 por cada 120 en la tablet), con el nuevo
  `X2_PROF_SLOW=18`:
  - En esos frames de 18-42 ms el hilo del juego espera en lugar de trabajar: en
    su espera activa con `Sleep(0)` (`f_00743180`), en Present por el renderizador y
    en una sección crítica.
  - Su mezclador de audio (TIME_CRITICAL) comparte los dos núcleos rápidos con los
    hilos del juego y de renderizado. Sacarlo de ellos (`X2_PRIO=0`) duplicó los
    frames lentos (146 frente a 63, 93 frente a 44 por ejecución), así que se queda.
  - Ahí no queda nada barato que hacer.
- **Estados guardados:** `EnterCriticalSection` con contención grababa su cadena de llamadas
  cada vez. Ahora solo lo hace cuando se usan estados en una ejecución.

## 2026-11-16: estados guardados {#2026-11-16-save-states}

- **Método** (`savestate.c`, [Arquitectura](Architecture.md#save-states)):
  cada hilo del juego se detiene en un punto reproducible.
  - El hilo que presenta se detiene en Present; los demás se detienen donde esperan,
    una vez que él se ha detenido.
  - Después se guardan o restauran la memoria del juego, los registros de los hilos y el estado
    del runtime.
  - La pila del anfitrión de un hilo (un frame de C por función del juego) no se puede guardar.
    Por eso una carga requiere la misma cadena de direcciones de retorno del código generado
    en cada hilo: la misma pantalla.
  - Los objetos del anfitrión (texturas, buffers de sonido) pertenecen a la ejecución. Los liberados
    después de un estado se conservan como zombis para que una carga pueda revivirlos.
- **Descubierto por el camino:**
  - KOF XII crea y libera unas 6 texturas por segundo en los combates.
  - KOF XIII y Climax abren archivos y arrancan hilos de carga al final de
    un asalto, así que los archivos y los objetos de sincronización se restauran por ruta y posición.
  - El hilo del temporizador multimedia de SSF4 espera en un bucle del anfitrión, que necesitaba un
    punto de parada.
  - KOF '98 UM presenta dentro de una sección crítica y necesita el tic de su hilo
    temporizador para el frame. Así que el hilo que presenta se detiene primero, y
    puede tener secciones tomadas; los hilos bloqueados en una sección cuentan como detenidos.
- **Resultado:** en combates automatizados, guardar y cargar funciona en los ocho juegos:
  - los estados ocupan de 55 MB (KOF '98 UM) a 540 MB (BlazBlue CT);
  - guardar tarda 50-250 ms y cargar 30-300 ms;
  - la ruta `retro_serialize` de RetroArch se comprobó con `retro_host --state`.

## 2026-11-16: KOF XIII arranca en inglés {#2026-11-16-kof-xiii-starts-in-english}

- **Hallazgo:** el idioma es un ajuste del propietario que los scripts Lua leen mediante
  `OwnerSettingLanguage` (`0x49afa0`): una variable estática en `0x77503c` fijada por la
  rutina de valores por defecto `0x43faf0` (0 japonés, 1 English(US)) antes de leer encima los ajustes
  guardados.
- **Corrección:** un parche de bytes en el lifter convierte la escritura de cero del valor por defecto en
  `mov [0x77503c], ecx` (1); la escritura de cero vecina que sustituye escribía en
  BSS que nada toca antes. Un arranque limpio (sin `sv/`) muestra LANGUAGE:
  ENGLISH en el menú de test e "INSERT COIN" en el modo attract, donde la
  compilación sin parche mostraba "0 CREDIT(S)". El patrón solo coincide con XIII (no con
  Climax ni con XII).

## 2026-11-16: el launcher es la app de Android; paquetes de juegos {#2026-11-16-the-launcher-is-the-android-app-game-packs}

- **Qué:** la app de Android es el launcher hecho con Tauri
  (`launcher/src-tauri/gen/android`, paquete `com.typex2.recomp`, compilaciones de
  depuración `.dev`). La activity de SDL ejecuta los juegos en un proceso `:game` con
  `libmain.so` y `libSDL3.so` del nuevo target `x2app`, sin juegos. La
  app no contiene código de juegos: `libmain` carga `files/packs/x2-<size>-<entry>.so`,
  con el nombre de la identidad PE del juego, compilado por el target `packs` (la exportación
  "Paquetes de juegos para la app de Android" del launcher) y enviado con Enviar al
  dispositivo a `TypeX2/packs` en el almacenamiento compartido (no a `Android/data/<app>`: una
  carpeta que adb crea ahí antes del primer arranque de la app es ilegible para
  la app, y los gestores de archivos no pueden abrirla), y la app lo mueve a su
  almacenamiento privado. El antiguo APK todo en uno (empaquetado `tools/android`, una pantalla
  de ajustes en Java probada el mismo día) ha desaparecido.
- **En Android** (`android.rs`): la biblioteca es el `ROMs/arcade` de ES-DE
  (las líneas existentes de `x2.env` se convierten en los ajustes), Jugar escribe `x2.env` y
  arranca la activity del juego mediante JNI, Exportar y las herramientas de compilación están ocultos,
  y la ventana es inmersiva con nuestro icono en la pantalla de bienvenida.
- **Primero la viabilidad:** una biblioteca de juego cargada con dlopen desde la carpeta files
  de la app (con escritura, no el APK) ejecuta KOF XII a 60 fps en Android 16.
- **Probado en la tablet:** encontrados los ocho juegos; KOF XII jugado desde la
  app y desde un intent al estilo de ES-DE; su `x2.env` escrito sin cambios.
- **Los juegos no compatibles** se listan por el nombre de su carpeta (ids `other-<size>-<entry>`),
  en ambas plataformas.

## 2026-11-16: despertares dirigidos; KOF XIII Climax depende del escenario en Android {#2026-11-16-targeted-wakeups-kof-xiii-climax-is-stage-bound-on-android}

- **Hallazgo:** en un combate de Climax en la tablet, `X2_PROF` mostró sus 13 hilos de
  trabajo en `wait_many` a ~60 % de un núcleo cada uno: todas las esperas compartían una
  variable de condición, así que cada SetEvent / ReleaseSemaphore despertaba a todos los hilos en espera
  para volver a comprobar y dormirse otra vez.
- **Corrección:** un hilo bloqueado espera en su propia variable de condición, registrada con
  sus handles; un cambio despierta solo a los hilos que esperan en ese objeto
  (`X2_WAKE_ALL=1` restaura el comportamiento antiguo para comparar). Ningún juego
  empeoró: BlazBlue CS 15.2, CT 14.9, KOF '98 UM 14.3, KOF XII 17.2, KOF
  XIII 14.4, KOF MI 14.6 frames tardíos por cada 120 en combate.
- **Esto no arregla Climax.** Una primera comparación (46-74 frames tardíos por
  cada 120 antes, 13-17 después) enfrentaba un escenario pesado al verde, que es ligero.
  Climax elige los escenarios al azar e, identificados por captura: el escenario verde
  mantiene 60 fps (13.8-14.5 tardíos por cada 120); los escenarios del templo, la calle, la jaula y
  el templo japonés van a unos 50 (39-62 tardíos, hilo del juego a
  16.5-18.2 ms) con cualquiera de los dos tipos de despertar (templo: 61.8 con difusión, 59.1
  dirigido). Las notas de la 0.1.1 decían lo contrario y se corrigieron.
- **SSF4** también varía con el escenario (hilo del juego a 14-15.5 ms): 15-28 frames
  tardíos por cada 120, más o menos igual con cualquier tipo de despertar.
- **Lección:** en los juegos que eligen escenario al azar hay que identificar el escenario
  (captura) antes de comparar dos ejecuciones.

## 2026-11-15: el reloj del juego avanza un frame por Present {#2026-11-15-the-guests-clock-advances-a-frame-per-present}

- **Encontrado en combates reales en la tablet** (automatizados hasta el combate y comprobados
  con capturas): BlazBlue CS tenía 21-41 frames tardíos por cada 120, CT 31-40,
  aunque la salida promediaba 60 fps. Los frames del hilo del juego estaban en 16.7-17.9 ms
  incluso en los menús: como SSF4 y KOF MI, los BlazBlue esperan activamente con su propio temporizador
  hasta que ha pasado 1/60 s desde su último frame, y ese limitador chocaba
  con el ritmo del runtime (el reloj del frontend libretro, o los 60 Hz propios del
  reproductor): siempre que la espera terminaba justo después de un tic, el frame
  lo perdía.
- **Corrección, para todos los juegos:** los relojes del juego (QueryPerformanceCounter,
  timeGetTime, GetTickCount) avanzan al menos 1/60 s de un Present al
  siguiente. Cuando Present vuelve, para el juego ya ha pasado el tiempo de un frame,
  su espera termina al instante y solo el runtime marca el ritmo. Con el tiempo
  el reloj se mantiene a velocidad real (el temporizador de asalto de SSF4 baja 5 s cada 300 frames).
  `X2_FRAME_CLOCK=0` lo desactiva.
- **Medido en combates después:** BlazBlue CS 13-18 frames tardíos por cada 120, CT
  15, KOF MI 14.6, KOF '98 UM 13-23, SSF4 14-16, el nivel de la propia
  irregularidad de RetroArch; los frames del hilo del juego de los BlazBlue pasaron de 16.7-17.9 ms (en espera activa)
  a 10-14 ms (trabajo).
- **Scripts:** KOF MI necesita tres personajes con sus colores y el orden
  (A, B, C) para llegar a un combate; las pulsaciones de BlazBlue CS caen en su panel
  de configuración de botones, y el temporizador de selección elige por él.

## 2026-11-15: problemas conocidos: fuentes y el inicio de los combates de BlazBlue CT {#2026-11-15-known-issues-fonts-and-blazblue-cts-fight-start}

- **El contador de créditos de KOF XII (macOS):** los contadores están diseñados para los
  dígitos de FOT-Matisse; los de Hiragino Sans W8 (0.77 em) empujaban fuera el segundo dígito
  del contador izquierdo. Las fuentes ultra negritas se asignan ahora a W7 (0.74 em).
- **Texto en negrita en Android:** las fuentes en negrita solo se engrosaban como mapas de bits, y
  KOF XII pide contornos (`GGO_NATIVE`), así que su texto grueso salía con el
  peso normal. Los contornos ahora crecen como lo hace `FT_Outline_Embolden` de FreeType.
  Comprobado en macOS con el backend stb y Hiragino W3, y luego en la
  tablet. (La nota culpaba a KOF XIII, que no dibuja texto GDI.)
- **El inicio de los combates de BlazBlue CT, medido en la tablet** con el desglose de
  reproducciones lentas de `X2_PACELOG` y `X2_PROF`:
  - `vkAllocateMemory` tardaba ~25 ms por bloque de 64 MB, cinco bloques en una reproducción
    (128 de los 140 ms de creación de texturas). El grabador anuncia ahora las texturas
    a medida que el juego las crea (`gfx_tex_create_hook`), y un hilo asigna
    sus bloques mientras el juego todavía está cargando.
  - Las subidas en cola (diferidas) copiaban sus datos, más de 100 MB, en asignaciones nuevas;
    ahora apuntan dentro de su frame, mantenido vivo por `Frame.refs` como en GL.
  - Por parte del juego, ~230 ms se iban en hacer crecer el command buffer del frame:
    con el heap de la instancia, un `realloc` grande copiaba. Ahora usa `mremap`, y
    los command buffers grandes se conservan para la siguiente carga (`MADV_FREE` a partir de
    64 MB). La apertura de archivos ya no hace `access()` antes (un viaje de ida y vuelta por FUSE en
    el almacenamiento compartido de Android).
  - Resultado: el peor frame del renderizador al inicio del combate pasó de 226-252 ms
    a 31-92 ms. El frame de carga del juego tarda 0.3-0.6 s según el
    escenario, ahora sobre todo por el trabajo propio del juego.
- **Reset de RetroArch (Vulkan):** el juego se reinicia en una instancia nueva, como hace un
  cambio de juego. RetroArch conserva su dispositivo durante un reinicio, así que la
  instancia en ejecución destruye sus objetos y libera su memoria (`gfx_vk_release`),
  la nueva toma el contexto (`retro_x2_takeover`) y la antigua le
  reenvía los callbacks de contexto de RetroArch. Probado en la tablet: KOF XII
  reiniciado dos veces y luego SSF4 una vez; la memoria se mantiene estable y al cerrar se
  devuelve. OpenGL sigue diciendo que Reset no está soportado.
- **KOF MI en Android:** una ejecución automatizada (`X2_INPUT`, hasta la escena
  previa al combate: no elige tres personajes ni su orden) iba a 57-60 fps con
  un tercio de los frames tardíos: el bucle principal se marcaba el ritmo con `timeGetTime`
  frente al reloj de la pantalla. Un parche de bytes ejecuta un frame por pasada; los frames
  tardíos pasaron de 25-51 a 12-17 por cada 120. `mmioOpenA` ahora lee desde
  memoria (el juego abre un WAV por cada sonido reproducido; cada apertura es un viaje de ida y vuelta
  por FUSE). La app independiente de KOF '98 UM ejecutó un combate automatizado a 60 fps.
  Un script completo de KOF MI (tres personajes con sus colores, el orden con
  A B C) llegó después a combates reales: 59.5-60.5 fps, 13-17 frames tardíos por cada 120;
  cargas de ~1 s al inicio del combate y de 0.3-0.5 s por cada siguiente miembro del equipo, sobre todo
  propias del juego.
- **Pendiente (corregido el 2026-11-16):** un anillo de subida lleno esperaba a la GPU (76-88 ms una vez, en torno a
  la selección de personaje); desbordar a un segundo buffer intermedio lo evitaría.

## 2026-11-15: RetroArch cambia de juego sin reiniciar {#2026-11-15-retroarch-switches-games-without-a-restart}

Cerrar un juego en RetroArch y cargar otro se rechazaba antes ("restart
RetroArch"): los hilos del juego no se pueden detener y el estado del runtime es
global, así que un segundo juego no podía arrancar en la misma instancia de la biblioteca.

- **Una instancia por juego:** el core que cargó RetroArch ejecuta el primer juego;
  cada juego posterior se ejecuta en una instancia nueva del mismo archivo
  (`android_dlopen_ext` con `ANDROID_DLEXT_FORCE_LOAD` en Android, una
  copia temporal en otras plataformas), con sus propias variables globales. Los puntos de entrada `retro_*`
  le reenvían las llamadas. El entorno se restaura antes de cada juego, así que el `x2.env`
  de un juego no se arrastra al siguiente.
- **Qué devuelve un juego cerrado:** su espacio de juego de 4 GiB se vuelve a mapear
  como inaccesible (páginas liberadas) y, en plataformas ELF, también sus bloques grandes
  del heap: el core enlaza con `--wrap=malloc,...` (`runtime/src/heap.c`), y los bloques
  de 256 KiB o más se mapean uno a uno y se liberan al descargar. Los hilos
  aparcados que se despiertan después fallan en la memoria liberada y siguen aparcados
  (los hilos arrancados con `x2_spawn` se distinguen de los del frontend).
- **Medido en la tablet** (KOF XII, BlazBlue CT, SSF4, KOF XII,
  BlazBlue CT, SSF4 en una sesión): 67-80 MB liberados por juego, quedan 4-19 MB de
  bloques pequeños; RetroArch estaba en 320 MB tras el sexto juego, frente a
  750-1100 MB mientras se juega a uno.
- **Lanzado desde ES-DE**, RetroArch termina su proceso cuando se cierra el juego
  (y con `quit_on_close_content`), así que esa ruta siempre empezaba de cero.
- **Pruebas:** `retro_host --next <content>` cierra y vuelve a abrir el core
  entre contenidos como hace RetroArch.

## 2026-11-14: parones de shaders en la primera partida: lotes en Metal, caché de la app de Android {#2026-11-14-first-play-shader-stalls-metal-batches-android-app-cache}

Las primeras partidas en el Mac se paraban hasta 2 s cada vez: Metal compilaba cada
shader en el primer dibujado que lo usaba, y el compilador de Apple tarda 100-450 ms
por shader (macOS guarda en caché las bibliotecas compiladas según su código fuente exacto, así que una primera
partida los compila todos). Medido durante 75 s del modo attract de SSF4 con la caché vacía
(`X2_MTL_COLD=1`, `X2_PACELOG=1`):

| | tiempo parado | parones ≥ 200 ms |
|---|---|---|
| antes | 39.7 s | 60 |
| eliminadas las sobrecargas de textura sin usar | 19.3 s | 72 (más cortos) |
| lotes al crearlos | 9.2 s, 8.4 s de ellos en los primeros 10 s | 7, todos en el arranque |

- **Shaders más pequeños:** el preludio MSL llevaba sobrecargas de muestreo para todos los
  tipos de textura; instanciarlas suponía 300 ms de una compilación de 450 ms.
  `sh_msl_prune` conserva las que un shader puede llamar (salida GLSL / Vulkan
  sin cambios; los 709 shaders de los ocho juegos pasan el compilador de Metal).
- **Lotes:** los shaders se compilan a medida que el juego los crea, en sus pantallas
  de carga, 64 por biblioteca (cada uno en su propio namespace, los pixel shaders también
  con el alpha test), en dos colas en segundo plano. 100 shaders compilan en
  0.8 s en lugar de 24. Los juegos crean los shaders en las mismas ráfagas en cada ejecución, así que
  las ejecuciones posteriores aciertan en la caché de macOS: los parones de arranque de SSF4 pasaron de 8.3 s a 0.1 s
  en la segunda ejecución. Un dibujado que necesita un shader de un lote abierto lo compila
  de inmediato.
- **Pendiente:** las pipelines nuevas siguen costando 5-45 ms cada una (unas 20 cuando aparece por primera vez
  una escena de combate, 250 ms en total, incluso con la caché de macOS).

**Android (Vulkan):** la app independiente no conservaba ninguna caché de shaders ni de pipelines:
su carpeta de caché salía de `HOME`, que Android no define. Ahora usa
la carpeta files de la app: la segunda ejecución de SSF4 pasó de 2.1 s de parones
de pipelines en 80 s a 0.1 s (el core de RetroArch ya tenía su caché). En una
primera partida, cuando a un dibujado le falta su pipeline ahora se recorre el resto de su frame
y se crean juntas todas las pipelines que faltan (claves predichas a partir de los
dibujados grabados: se usaron las 65 de las primeras escenas). El driver de la Mali-G57
las compila de una en una incluso con cuatro hilos con cachés
propias, así que una primera partida sigue costando alrededor de 1.2 s en el arranque y 0.5 s cuando
aparece por primera vez una escena nueva.

## 2026-11-14: CI, compilaciones para Linux y Windows, versiones numeradas {#2026-11-14-ci-linux-and-windows-builds-versioned-releases}

- **CI** (`.github/workflows/ci.yml`): el recompilador, las herramientas, el runtime y
  x2-player compilan en Ubuntu 24.04, macOS y Windows (MSYS2 CLANG64) en cada
  push; la versión debe ser la misma en todos los archivos.
- **Versión independiente para Linux y Windows:** Vulkan por defecto (glslang descargado como en
  Android), GL como alternativa; SDL3 compilado a partir de la versión fijada cuando el
  sistema no lo tiene.
- **Versión para Windows:** el espacio del juego con VirtualAlloc, los fallos mediante un
  manejador vectorizado, las bibliotecas de juegos con LoadLibrary contra la biblioteca de importación
  de x2-player, GL 2+ mediante punteros (opengl32 solo tiene la 1.1), sustitutos POSIX
  (`compat_win`: pread/pwrite en un desplazamiento, funciones de tiempo, fnmatch, espacio
  en disco), modo binario de archivos por defecto. El launcher descarga allí llvm-mingw como
  compilador. Compilada en la CI; todavía no se ha ejecutado con un juego.
- **Versiones:** `tools/version.sh` mantiene la versión sincronizada; `CHANGELOG.md`
  da sus notas a cada versión; un tag `v*` compila el launcher con su kit para
  los tres sistemas (`.github/workflows/release.yml`) y lo publica.

## 2026-11-14: DXT en la GPU y subidas diferidas (Vulkan) {#2026-11-14-dxt-on-the-gpu-and-lazy-uploads-vulkan}

- **Causa de la pausa al inicio de los combates de BlazBlue CT:** el combate carga ~900 texturas,
  más de 100 MB, en un frame. La tablet no tiene S3TC, así que DXT se decodificaba en la
  CPU, y la ráfaga desbordaba el anillo de subida, que entonces esperaba a la GPU.
- **DXT decodificado en la GPU:** los bloques se suben tal cual y una pasada por
  subida los decodifica en el nivel de mip con la aritmética entera de gfx_dxt_decode:
  los frames de BlazBlue CT y KOF XIII son idénticos píxel a píxel a la decodificación en la CPU.
- **Subidas diferidas:** las subidas a texturas que ningún dibujado ha leído todavía esperan en una cola;
  la espera propia de una textura se resuelve cuando un dibujado o un blit la lee, y el resto
  va subiendo poco a poco, 4 MB por frame.
- **Resultado:** el peor parón de reproducción al inicio del combate pasó de 0.5-0.6 s a
  unos 0.25 s. Sigue siendo una pausa, más pequeña.
- **Suelos parpadeantes (corregido):** en algunos escenarios de BlazBlue CT una pasarela desaparecía
  un frame sí y otro no con Vulkan en la tablet. El juego emitía los mismos dibujados
  en cada frame; una render pass que retomaba un target que la pasada anterior había
  almacenado, sin cambio de layout entre ambas, no tenía barrera, y Mali cargaba los
  tiles antes de que se escribieran. En ese caso las pasadas esperan ahora a los almacenamientos anteriores:
  en el escenario de Arakune una grabación pasó de 97 parpadeos a ninguno, y
  el tiempo de GPU de SSF4 no cambia.

## 2026-11-14: se acabaron los tirones de shaders en Vulkan {#2026-11-14-no-more-shader-hitches-on-vulkan}

- **Causa:** las pipelines se crean en el primer dibujado que las necesita. Con las cachés
  calientes la parte del driver era rápida, pero leer el SPIR-V de cada shader desde su
  propio archivo en el almacenamiento compartido de Android costaba milisegundos por archivo, y los shaders
  nunca vistos en el dispositivo los compilaba glslang en ese momento (hasta 280 ms):
  los tirones con efectos de golpe nuevos. SSF4, 150 s de modo attract: 95 pipelines
  de más de 2 ms, la más lenta de 291 ms.
- **Corrección:** el SPIR-V vive en un único archivo pack que se lee al arrancar (`vk-spirv.pack`; los
  antiguos archivos por shader se incorporan una vez), y la variante común de cada shader se
  compila cuando el juego la crea, durante la carga. Misma ejecución: ninguna pipeline de más de
  2 ms; la variante de vértices para entradas enteras y las variantes de píxel con alpha test
  se siguen creando en el primer uso.
- **SSF4 en Vulkan:** 10 minutos de combates del modo attract promedian unos 12 ms de tiempo
  de GPU por frame en la Galaxy Tab A11 y mantienen 60 fps; los escenarios a 50-55 fps eran
  cosa de OpenGL.
- **Depuración:** la línea de estadísticas de Vulkan cuenta las pipelines nuevas y su tiempo;
  cualquiera de más de 2 ms se registra con el desglose de sus shaders.

## 2026-11-13: Metal es lo predeterminado en macOS {#2026-11-13-metal-is-the-default-on-macos}

- **Renderizador por defecto:** la app independiente renderiza con Metal en macOS;
  `X2_RENDERER=gl` elige OpenGL, que también es la alternativa cuando no hay dispositivo
  Metal. Los frames de regresión de los ocho juegos coinciden con GL (los frames de vídeos y fundidos
  varían de una ejecución a otra con cualquiera de los dos renderizadores).
- **Superposiciones:** Metal también dibuja el contador de FPS y los controles táctiles.
- **Botones táctiles por juego:** SSF4 tiene seis (LP MP HP sobre LK MK HK) y
  los A-D de BlazBlue pulsan sus propios botones (pulsaban los de KOF, así que B era D).
- **Herramientas en todos los backends:** `X2_SHADER_DUMP` pasó al grabador compartido;
  `X2_GPUTIME=1` informa del tiempo de GPU por frame de Metal.

## 2026-11-13: Vulkan es lo predeterminado en Android; KOF MI en la tablet {#2026-11-13-vulkan-is-the-default-on-android-kof-mi-on-the-tablet}

- **Renderizador por defecto:** el core de RetroArch y la app independiente renderizan con
  Vulkan en Android; `X2_RENDERER=gl` en `x2.env` elige OpenGL ES. La app
  recurre a OpenGL por sí misma en dispositivos sin Vulkan 1.3.
- **Repaso (RetroArch en la tablet, GL frente a Vulkan):** todos los juegos van a
  60 fps en ambos sin errores. El tiempo de GPU por frame se acerca al de GL en los
  juegos ligeros (BlazBlue CT, KOF XII, XIII Climax, '98 UM) y es un 18 % menor en
  los combates de SSF4.
- **KOF Maximum Impact Regulation A en Android:** el vídeo de apertura y el
  modo attract van a 60 fps en RetroArch y en la app, con Vulkan y con GL.
  Combates aún no jugados.
- **Corrección:** las subidas desde la CPU a un render target BGRA (la superposición del vídeo de KOF MI) tenían
  el rojo y el azul intercambiados en Vulkan, donde los render targets son RGBA8.
- **Superposiciones en Vulkan:** los controles táctiles y el contador de FPS de la app también los dibuja
  la presentación de Vulkan (eran solo de GL), así que la app los conserva con
  Vulkan como opción por defecto.

## 2026-11-13: backend Vulkan en Android {#2026-11-13-vulkan-backend-on-android}

- **`gfx_vk.c`** (`X2_RENDERER=vulkan`, app independiente de Android), desarrollado en la
  Galaxy Tab A11 (Mali-G57, driver Vulkan 1.4):
  - dynamic rendering, push descriptors, estado dinámico de profundidad / stencil / culling;
  - shaders: una salida en GLSL para Vulkan de ambos traductores, compilada a SPIR-V en
    el dispositivo por glslang;
  - los borrados de un target completo se convierten en load ops; las pasadas sin test de profundidad
    no tocan el depth buffer; las barreras indican las etapas exactas.
- **Corrección:** los frames de KOF '98 UM son idénticos píxel a píxel a GL en el Mac;
  los de KOF XIII, a GL en la tablet. SSF4, KOF XII y BlazBlue CT coinciden con GL salvo
  por la temporización (fundidos, animación).
- **En RetroArch:** el core negocia su dispositivo Vulkan con RetroArch (las
  características que necesita el backend) y le entrega cada frame con `set_image`;
  `X2_RENDERER=vulkan` en el `x2.env` del juego lo elige. SSF4 va a 59-60 fps
  salvo en algunas escenas de combate (GPU 16.6 ms frente a los 13 ms de GL); KOF '98 UM a 60 fps.
- **Velocidad (SSF4 en la tablet, RetroArch):** las pasadas se solapan ahora (una textura muestreada
  solo retiene los pixel shaders), y los render targets son RGBA8 como los de GL. Combates:
  10.5 ms de tiempo de GPU por frame frente a los 13 ms de GL (la intro 10 frente a 11.6),
  60 fps todo el rato. `X2_GPUTIME=2` da el tiempo de GPU por render target también en
  Vulkan.
- **Cachés:** el SPIR-V compilado y la caché de pipelines se guardan en la carpeta de caché de
  shaders (con los binarios de programas de GL). Compilar durante el vídeo de apertura de BlazBlue CS
  había dejado a su decodificador sin tiempo de CPU (frames pixelados en la primera ejecución).
- **Comparación justa:** los combates son en escenarios aleatorios, así que GL y Vulkan se comparan en
  ejecuciones cuyas secuencias de escenas coinciden: combates 10.4 ms frente a 12.7 (un 18 % menos de tiempo
  de GPU), la intro 10.2 frente a 11.4; escenas de interfaz ligeras 2.0 frente a 1.66.

## 2026-11-13: backend Metal {#2026-11-13-metal-backend}

- **Shaders en Metal Shading Language:** los dos traductores de shaders de D3D también
  escriben MSL. Los 705 shaders que crean los ocho juegos en las ejecuciones de regresión
  compilan con el compilador de Metal, avisos incluidos; la salida GLSL es
  idéntica byte a byte a la anterior.
- **Separación del renderizador:** la grabación (`gfx_record.c`) está separada de la
  reproducción GL, así que otros backends reproducen los mismos frames.
- **`gfx_metal.m`** (`X2_RENDERER=metal`, independiente en macOS): todos los
  frames deterministas de regresión de los ocho juegos son idénticos píxel a píxel a GL.
  Los frames que difieren son vídeos y animaciones capturados en momentos
  distintos.
- **Siguiente:** Metal por defecto en macOS tras más pruebas jugando, y después el
  backend Vulkan para Android, Windows y Linux.

## 2026-11-13: el launcher {#2026-11-13-the-launcher}

- **App de escritorio** (`launcher/`, Tauri):
  - una biblioteca de carpetas de juegos, reconocidos por sus ejecutables;
  - ajustes por juego;
  - Jugar / Detener con la salida del juego en un registro.
- **Compila en el ordenador del usuario:**
  - los juegos se recompilan en una biblioteca que carga `x2-player`;
  - los cores de RetroArch y la app de Android se exportan mediante la compilación con CMake.
- **Herramientas de compilación descargadas bajo demanda** (clang, CMake, Ninja, el NDK de Android)
  en la carpeta del launcher, comprobadas con sus checksums publicados.
  El clang descargado no necesita ningún SDK del sistema (`runtime/include/sdkless/`).
- **Verificado en macOS:** una compilación de la biblioteca de KOF '98 UM, idéntica píxel a píxel a la
  compilación con CMake, y una exportación del core de Android usando solo herramientas descargadas.

## 2026-11-13: KOF Maximum Impact Regulation A jugable {#2026-11-13-kof-maximum-impact-regulation-a-playable}

- **Capa Direct3D 8** sobre la implementación de D3D9 (vertex shaders con tokens de
  declaración, estados de sampler mediante los estados de las etapas de textura, state blocks).
- **Overlay YUY2 de DirectDraw** para el vídeo de apertura (`hle/ddraw.c`).
- **Recompilador:** se descubren secciones de código adicionales; instrucciones MMX / SSE2 de saturación,
  promedio, multiplicación-suma y empaquetado; `pushf` / `popf` de 16 bits.
- **Runtime:** rutas relativas a la unidad; las superficies liberadas se liberan de verdad.

## 2026-11-13: KOF Maximum Impact Regulation A, primeros pasos {#2026-11-13-kof-maximum-impact-regulation-a-started}

- **Runtime de C como DLL:** implementadas las 93 importaciones de `MSVCR80.dll`
  (`hle/msvcrt.c`). El cargador enlaza importaciones de datos como `_acmdln`.
- **Otras piezas de Windows:** E/S de archivos `mmio*` para sus WAV (`hle/mmio.c`),
  stubs de ventanas / GDI / `lstr*`, `D3DXCreateTextureFromFileA`.
- **Estado:** el juego arranca sus hilos, abre JVS y crea su ventana,
  y luego necesita Direct3D 8, su renderizador. Esa capa es lo siguiente.

## 2026-11-13: KOF '98 Ultimate Match, el primer juego de Type X {#2026-11-13-kof-98-ultimate-match-the-first-type-x-game}

- **Funcionando en macOS:** modo attract, selección de equipo y combates con los escenarios
  completos y sonido.
- **Pipeline de función fija:** shaders vs_2_0 / ps_2_0 generados para los dibujados con
  `SetFVF` y los estados de las etapas de textura (`gfx/ffp.c`). Los dibujados con vertex
  shader pero sin pixel shader, que antes se omitían, ahora también se renderizan.
- **Los vértices pretransformados (XYZRHW)** se saltan el vertex shader enlazado, como en
  D3D9.
- **Hilos y sincronización:** las pilas de los hilos se liberan cuando un hilo termina, y
  `PulseEvent` libera a los hilos que esperan en ese momento.
- **Ejecutable:** se encuentra como `game.exe` o `launcher.exe`. El recorte a 16:9 solo
  se aplica a KOF XIII Climax, así que los juegos realmente 4:3 conservan su frame completo.
- **En la tablet:** KOF '98 UM a 60 fps en RetroArch, cinco minutos sin
  un parón. Eso necesitó hilos de temporizador reutilizables: los temporizadores de un solo disparo agotaban la
  tabla de handles. La corrección del cuelgue de BlazBlue CT se confirma en tres combates automatizados
  completos; sus pausas de carga son ahora de 0.3-0.5 s.

## 2026-11-13: BlazBlue CT en Android {#2026-11-13-blazblue-ct-on-android}

- **En la tablet:** 60 fps en el modo attract y en los combates en RetroArch. Quedan pausas de carga
  de 0.3-0.7 s en la selección de personaje y al inicio del combate.
- **Decodificador de sprites:** el propio expansor RLE de sprites de CT se convirtió en nativa;
  idéntico píxel a píxel.
- **Efectos:** los parámetros de textura de D3DX empiezan en NULL. CT dibujaba antes de fijar
  uno, lo que provocaba un cuelgue en la tablet al inicio del combate. La corrección aún necesita
  comprobarse en la tablet.
- **Documentación:** este conjunto de documentación, con el estado de todas las bibliotecas de Type X y
  Type X2.

## 2026-11-08: BlazBlue Calamity Trigger {#2026-11-08-blazblue-calamity-trigger}

- **Funcionando en macOS:** modo attract, selección de personaje y combates.
- **Recompilador:** importadores de flags para las comprobaciones `/RTC` de MSVC; el descubrimiento ya no
  entra en bucle con los huecos rechazados.
- **Placa de E/S:** JVS responde al saludo del controlador de placa de E/S de CT.
- **Hilos:** un hilo que se suspende a sí mismo ahora se bloquea.

## 2026-11-08: BlazBlue Continuum Shift {#2026-11-08-blazblue-continuum-shift}

- **Gráficos:**
  - efectos D3DX compilados (analizador fx_2_0, máquina virtual de preshaders, `ID3DXEffect`);
  - shaders ps_1_x;
  - `StretchRect` como blit en la GPU.
- **Vídeo de apertura:** mediante el propio filtro renderizador de DirectShow del juego.
- **Controles:** distribuciones de 8 botones por juego y controles automatizados para el jugador 2.
- **Android:** RLE de sprites nativo, subidas con reordenación BGRA y `UpdateTexture`
  desde el origen: la peor pausa pasó de ~430 a ~230 ms. Salir es limpio.
- **Configuración del proyecto:** configuración de lint (`.clang-format`, `.clang-tidy`,
  `tools/lint.sh`), `CLAUDE.md` / `AGENTS.md`.

## 2026-11-07: Super Street Fighter IV Arcade Edition {#2026-11-07-super-street-fighter-iv-arcade-edition}

- **Lo que necesitó SSF4:** ensamblador de shaders de D3D9, múltiples render targets,
  stubs de Winsock y un parche del limitador de frames.
- **Aceleraciones en Android:**
  - un frame en vuelo;
  - variantes de shaders con alpha test;
  - pixel shaders fp16;
  - RGB565 para DXT1;
  - prioridades de hilos.
- **Switches de perfilado:** `X2_PROF`, `X2_CSPROF`, `X2_GPUTIME`, `X2_AB`.

## 2026-11-06: core de RetroArch, Android, KOF XIII Climax {#2026-11-06-retroarch-core-android-kof-xiii-climax}

- **Core de RetroArch:** un core libretro con todos los juegos, una ruta de arranque compartida
  y el frontend de pruebas `retro_host`.
- **Android:** el backend de fuentes stb_truetype, controles táctiles en pantalla e integración
  con ES-DE.
- **Climax:**
  - flags que salen de los helpers x87 del CRT de MSVC (corregido `sin`);
  - backbuffer a 2× con recorte a 16:9.
- **Controles:**
  - numeración de botones de KOF comprobada en el test de E/S;
  - distribución de mando compatible con FBNeo;
  - mantener Select para el menú de test.
- **Pausas de carga:**
  - subidas de texturas diferidas;
  - nativas para zlib y un bucle de relleno de bytes.

## 2026-11-05: primera versión {#2026-11-05-first-release}

- **Recompilador:** el descubrimiento y el lifter de x86 → C.
- **Runtime:**
  - Win32, D3D9 y DirectSound;
  - vídeos de DirectShow mediante FFmpeg;
  - la placa JVS;
  - el renderizador GL.
- **Juegos:** KOF XII ejecuta el modo attract y las partidas a 60 fps en macOS; KOF
  XIII Climax en fase de puesta en marcha.
