<!-- translated from docs/Debugging.md at bcb3efa -->

# Depuración

> **Traducción a fecha de 2026-12-20.** Puede que esta página no esté al día: la [página en inglés](../Debugging.md) es la referencia más precisa y actual. <!-- i18n-notice -->

Los switches `X2_*` están al [final de esta página](#switches); antes, los
métodos que han encontrado errores reales.

## Cuelgues y comportamiento incorrecto {#crashes-and-wrong-behaviour}

| Síntoma | Dónde mirar |
|---|---|
| "unimplemented import DLL!Name" | Impleméntala en la tabla correspondiente de `hle/*.c` (`-vv` las enumera todas al cargar). |
| "jump to unknown guest address" | Código al que solo se llega a través de una tabla que el descubrimiento no encontró. Averigua quién guarda la dirección, enseña el patrón a `discover.rs` o pasa `--entry 0xADDR`. |
| Pila desequilibrada / convención de llamada incorrecta | Instrumenta el C generado con comprobaciones de esp alrededor de cada llamada. |
| Las texturas procedurales se convierten en cuadrículas de 0/255 | `analyze_flag_exports` pasó por alto una función llamada cuyos flags lee quien la llama (helpers x87 del CRT de MSVC). |
| "the game called DebugBreak" | A menudo, una comprobación `/RTC` de MSVC que falla (`_RTC_CheckEsp`, `failwithmessage`). Mira qué compara la comprobación antes de culpar a la HLE. |
| "guest memory fault at guest address 0000000x" | Un puntero del juego que en realidad es un índice o un handle. El manejador de fallos imprime el backtrace del anfitrión; simbolízalo. En Android, usa el archivo `.sym` sin recortar y la dirección base que se deduce del frame de `on_fault`. |
| I/O ERROR / no responden los controles | Sigue el propio hilo de E/S del juego: qué escribe, qué espera y qué acepta su analizador de respuestas. |
| Spinlocks que se cuelgan solo en ARM | Suposiciones sobre el orden de memoria de x86; consulta `X2_TSO`. |
| Un hilo de trabajo nunca se despierta (sin sonido, un cargador atascado) | Toma backtraces del juego (`X2_BT=<secs>`) y resuelve la importación en la que espera (`table.c`). Los saludos de autosuspensión / reanudación y los temporizadores con `PulseEvent` necesitan la semántica exacta de Windows. |
| "cannot allocate guest stack" al cabo de un rato | Se crean hilos que nunca se recuperan (los temporizadores `timeSetEvent` de un solo disparo son hilos). Las pilas se liberan cuando un hilo termina; busca otras asignaciones por hilo. |
| Fallos "at 0x0" en un hilo de Java en Android | Las comprobaciones implícitas de null de ART, no nuestras. El manejador solo informa de fallos en nuestro módulo o en hilos del juego. |

## Gráficos {#graphics}

- **Pantalla negra aunque hay dibujados.** Usa `X2_DRAWLOG=<frame>` y busca
  un cuerpo de vertex shader vacío. Comprueba el píxel de destino tras cada dibujado, y
  si el juego copia su escena con `StretchRect`.
- **Inspeccionar shaders y texturas.** `X2_SHADERLOG=<id>` imprime un
  shader traducido, `X2_DUMPTEX=<id>` vuelca una textura y F9 registra cada
  dibujado del siguiente frame.
- **Efectos compilados.** `build/tools/fxdump [-v] game.exe` lista todos los
  efectos D3DX incrustados: parámetros, pasadas, estados, tablas de constantes y
  preshaders.
- **Recorrer el bytecode de los shaders.** El bytecode puede contener comentarios con su propio
  token END (preshaders), así que sáltate siempre los comentarios.
- **Geometría fuera de sitio o ausente.** Registra unos cuantos vértices del dibujado
  (posición, color, coordenadas de textura) y las constantes que lee el
  vertex shader. Posiciones como -0.5, 15.5, 31.5 son coordenadas de pantalla
  pretransformadas de D3D9, que se saltan el vertex shader.
- **Qué contiene realmente una textura.** `X2_DUMPTEX=<id>@<frame>` la vuelca, y
  `X2_UPLOADLOG=1` lista cada subida con su rectángulo.

## Recompilador {#recompiler}

- **Pruebas del lifter.** Comprueba los cambios del lifter con `tools/lifttest`, que
  compara con Unicorn.
- **Regenéralo todo.** Tras cualquier cambio en el recompilador, regenera todos los
  juegos y luego compara pantallas deterministas píxel a píxel.
- **Nativas.** Una sustitución nativa debe dar capturas idénticas píxel a píxel
  frente al original pasado por el lifter.

## Rendimiento {#performance}

Consulta [Android y RetroArch](Android-and-RetroArch.md#measuring). Las rutinas
del juego más usadas aparecen como `f_xxxxxxxx` en la salida de `X2_PROF`. La espera activa
del propio limitador de frames del juego puede parecer trabajo: aparece como tiempo en `x2_time_ns`
llamado desde un bucle de QueryPerformanceCounter.

## Trampas de las herramientas {#tooling-pitfalls}

- **`perl -0pi`.** Con `|` o `.` en el patrón ha insertado texto al
  principio de los archivos. Usa un editor, o `sed` en líneas sueltas, y revisa
  `git diff`.
- **No encadenes nunca `x2recomp` con `head`.** SIGPIPE lo detiene a medias y deja
  un `gen/` roto.
- **Buscar en registros grandes.** El `grep` de la shell interactiva puede no imprimir
  nada, sin avisar, en registros grandes con bytes binarios; usa `/usr/bin/grep -a`.
- **Comparar capturas entre compilaciones.** Los frames del modo attract con vídeos o
  fundidos temporizados varían de una ejecución a otra. Haz primero dos ejecuciones de la misma compilación y
  compara solo los frames que coincidan entre ellas.

## Switches {#switches}

Variables de entorno, leídas una vez al arrancar. En Android ponlas en el `x2.env`
de la carpeta del juego (un `KEY=VALUE` por línea); los registros van a logcat con la etiqueta `x2`. El
core de RetroArch toma `X2_RENDERER`, `X2_BB_SCALE`, `X2_HD`, `X2_FPS`, `X2_PAD`, `X2_TOUCH`,
`X2_TOUCH_BUTTONS` y `X2_LOG` de sus Core Options en lugar de `x2.env`.

| Variable | Efecto |
|---|---|
| `X2_LOG=0..3` | nivel de registro (igual que -v/-vv/-vvv) |
| `X2_ACP=932` / `1252` | la página de códigos ANSI que ven los juegos: 932 (Shift-JIS, como en el Windows japonés de las máquinas) para KOF 2002 UM y Gouketsuji, 1252 (Latin-1) para los demás (`cp932.c`) |
| `X2_SHOT=f1,f2,...` `X2_SHOT_PATH=x.png` `X2_SHOT_EXIT=1` | guarda frames como PNG |
| `X2_SHOT_WINDOW=1` | las capturas toman la ventana (con superposiciones; solo GL) |
| `X2_STATE_AT=s600,l900,...` | guarda (`s`) o carga (`l`) un estado cuando el contador de frames llega a cada número (reproductor) |
| `X2_STATE_PATH=file` | el archivo de estado del reproductor (por defecto: `states/<game>.state` en su carpeta de datos) |
| `X2_FPS=1` | arranca con el contador de FPS activado |
| `X2_FRAME_CLOCK=0` | los relojes del juego (QueryPerformanceCounter, timeGetTime, GetTickCount) en tiempo real sin más; por defecto avanzan al menos 1/60 s de un Present al siguiente, para que los propios limitadores de frames de los juegos no choquen con el ritmo del runtime |
| `X2_WAKE_ALL=1` | cada cambio de un objeto esperable (SetEvent, ReleaseSemaphore, ...) despierta a todos los hilos que esperan, como antes de los despertares dirigidos (comparaciones A/B) |
| `X2_RING_SPILL=0` | Vulkan: un anillo de subida lleno espera a la GPU (como antes) en lugar de continuar en un anillo nuevo |
| `X2_HEAP_MID=0` | core libretro (ELF): bloques de 4-256 KB del asignador del sistema en lugar de los bloques por clase de tamaño liberables de la instancia (A/B) |
| `X2_TOUCH=0/1` | mando táctil en pantalla desactivado / activado |
| `X2_TOUCH_BUTTONS=neogeo` / `1=a,2=c,5=b,6=d` | botones del mando táctil: sin definir, la distribución del juego; `neogeo` A B C D en fila (no en SSF4); o las posiciones 1-4 (fila superior) y 5-8 (inferior), cada una pulsando teclas como en `X2_PAD` |
| `X2_PAD=south=b,east=ab,...` | botones del mando (south east west north l1 r1 l2 r2 l3 r3 back start misc p1-p4, y b0-b31 en un mando que SDL no tiene mapeado) → botones de la máquina (cualquiera de a-f = A-F de KOF, 1-6 = SHOT1-6 de la máquina, t test, v servicio, k moneda (mantenido: test), s Start, `-` para ninguno; cada juego tiene uno por defecto, y en todos back = k y start = s); consulta `runtime/src/padmap.h` y [Controles](Controls.md#cabinets-and-arcade-encoders) |
| `X2_PLAYER1=<name>` / `X2_PLAYER2=<name>` | el mando que usa cada jugador, por nombre (sin distinguir mayúsculas, si un nombre contiene al otro; `x2-player --list-pads` los lista), o `keyboard` para ninguno; sin definir o no conectado: el 1.º / 2.º conectado. Solo el reproductor SDL (RetroArch asigna los mandos a los puertos por su cuenta) |
| `X2_PAD2=...` | la distribución del jugador 2 (segundo mando, teclas del jugador 2 en el teclado), misma sintaxis que `X2_PAD`, sobre la del juego por defecto; sin definir: el jugador 2 usa `X2_PAD` |
| `X2_KEYS=1west=KeyQ,2start=Enter,...` | teclas del teclado (reproductor independiente): `<player 1 or 2><action>=<key>`, acciones up down left right start coin y los botones del mando south east west north l1 r1 l2 r2 l3 r3 (que entonces pulsan lo que diga `X2_PAD`); teclas como las nombran los navegadores (KeyboardEvent.code: KeyA, Digit1, ArrowUp, Numpad4, Semicolon), `-` para ninguna; cambia entradas sueltas de los valores por defecto de [Controles](Controls.md) |
| `X2_PADLOG=1` | registra cada cambio de los botones del mando y lo que pulsan en la máquina: el core de RetroArch registra las direcciones y los botones RetroPad que informa el frontend; el reproductor independiente y la app de Android, los botones del mando SDL (south, west, l1, l2 ...) y el nombre del mando (encuentra reasignaciones que mueven botones; frente a `adb shell getevent -lt`, pulsaciones o movimientos que el frontend dividió o descartó) |
| `X2_INPUT="600:c,606:-,700:s"` | controles automatizados (c moneda, s start, udlr, a b x y 5 6 = SHOT1-6 de la máquina (KOF: A C - B D -), t test, v servicio, p captura F9; en mayúsculas C S U D L R A B X Y = jugador 2) |
| `X2_DRAWLOG=<frame>[-<last>]` | registra cada dibujado de esos frames (GL: también `X2_DRAWLOG_VERTS=<n>`, los primeros n vértices de cada dibujado como floats y en hex; `X2_DRAWLOG_PX=x,y[,x,y...]`, hasta 4 píxeles de destino informados tras cada dibujado, por defecto 640,360, tal como los lee glReadPixels) |
| `X2_SHADERLOG=<id>` / `X2_DUMPTEX=<id>[@frame]` `X2_DUMPDIR=dir` | imprime un shader traducido / vuelca una textura (`tex<id>-f<frame>.png`) |
| `X2_SHADER_DUMP=<dir>` | guarda cada shader que crea el juego (`<hash>.vs.tok` / `.ps.tok`) para `build/tools/shadertest <glsl\|essl\|msl> <dir> <out>`, que los traduce todos sin conexión (msl: cada uno comprobado por el compilador de Metal). Son datos del juego: no los subas nunca a git |
| `X2_GLPROF=1` / `X2_UPLOADLOG=1` | tiempo de reproducción por tipo de comando / registro de subidas de texturas y buffers |
| `X2_PACELOG=1` | ritmo de frames (intervalos de despertar, trabajo del juego por frame) cada 120 frames; Vulkan registra además un frame reproducido de más de 100 ms (`X2_PACELOG=<ms>`: de más de esos ms; como mucho uno por segundo) con su espera al frame anterior de la GPU, su tiempo por tipo de comando, los MB subidos y los vaciados del anillo; Metal registra cada pipeline que tardó más de 2 ms, con la compilación o espera del shader que contiene (Vulkan los registra siempre) |
| `X2_MTL_EARLY=0` | Metal: compila cada shader en el primer dibujado que lo necesita, de uno en uno, en lugar de en lotes en segundo plano a medida que el juego los crea (lo predeterminado desde que se midieron parones de compilación de shaders de hasta 2 s en las primeras partidas) |
| `X2_MTL_COLD=1` | Metal: da a los puntos de entrada de los shaders un nombre propio en cada ejecución, para que la caché de shaders de macOS falle como en una primera partida; con `X2_PACELOG=1` (cada pipeline de más de 2 ms con su tiempo de shader, y un total cada 120 frames) mide lo que ve un jugador nuevo |
| `X2_PREBUILD=0` | Vulkan: crea cada pipeline que falta en su dibujado, de uno en uno. Por defecto, un dibujado al que le falta su pipeline recorre el resto de su frame, predice las pipelines de los demás dibujados a partir de su estado grabado y crea juntas las que faltan en hilos de trabajo (los parones de una escena se convierten en uno; Mali las compila de una en una de todos modos) |
| `X2_DXT_GPU=0` / `X2_LAZY_UPLOAD=0` | Vulkan: vuelve a decodificar las texturas DXT en la CPU (por defecto: en la GPU, para GPU sin S3TC) / sube todas las texturas de inmediato (por defecto: las subidas a texturas que ningún dibujado ha leído todavía esperan, unos pocos MB por frame, hasta que algo las lee) |
| `X2_DXT_CHECK=1` | Vulkan: lee de vuelta cada textura DXT que decodifica la GPU y la compara con el decodificador de la CPU, registrando los téxeles que difieren ("dxt check: ..."); lento |
| `X2_GPUTIME=1` / `=2` | tiempo de GPU por frame / por pasada de render target (consultas de temporizador; Metal: solo `=1`, a partir de los tiempos de los command buffers) |
| `X2_AB=<frames>` `X2_AB_TEST=pipeline\|mediump` | alterna un experimento cada `<frames>`; `X2_GPUTIME=1` y `X2_PACELOG=1` informan entonces de ambas mitades de las mismas escenas |
| `X2_PROF=<secs>` `X2_PROF_OUT=file` | profiler por muestreo de los hilos del runtime (1 ms); los desplazamientos se resuelven con el `typex2_libretro_android.so.sym` sin recortar |
| `X2_PROF_SLOW=<ms>` | con `X2_PROF`: registra las direcciones más activas del hilo del juego en cada frame cuyo trabajo del juego tardó al menos `<ms>` (frames largos ocasionales) |
| `X2_CSPROF=1` | las secciones críticas en las que los hilos esperan más tiempo, con lo que hacía su propietario |
| `X2_PIPELINE=0` | libretro: sincronía estricta en lugar de un frame en vuelo (un frame menos de latencia; pierde frames cuando juego + reproducción + GPU superan un frame) |
| `X2_REPLAY_THREAD=0` | libretro, Vulkan: reproduce los frames del juego dentro de `retro_run` en lugar de en un hilo propio (lo predeterminado: así la reproducción se solapa con las esperas de vídeo y audio de RetroArch) |
| `X2_LIMITER=1` | libretro, Gouketsuji: conserva el propio limitador de frames del juego (por defecto el core lo desactiva: choca con el reloj de RetroArch) |
| `X2_PS_MEDIUMP=0` | GLES: pixel shaders de precisión completa (por defecto fp16) |
| `X2_DXT565=0` | sin S3TC, decodifica DXT1 opaco a RGBA8 en lugar de RGB565 |
| `X2_PRIO=0` | ignora el SetThreadPriority del juego (por defecto: los hilos HIGHEST / TIME_CRITICAL obtienen los núcleos rápidos) |
| `X2_WORKERS=little` | mantiene los demás hilos del juego en los núcleos pequeños |
| CMake `-DX2_ASAN=ON` | AddressSanitizer en el runtime |
| `X2_BT=<secs>` `X2_PEEK=addr,...` | backtraces periódicos del juego (con las secciones críticas que cada hilo tiene o espera, y el propietario de la que espera) / lecturas de memoria |
| `X2_TRACE_READS=1` | registra las lecturas de archivos (pasa los desplazamientos a `arc locate`) |
| `X2_CALL="addr:args"` (+ `X2_POKE`, `X2_CALL_DELAY`) | llama a una función del juego |
| `X2_GIL=1` | serializa los hilos del juego |
| `X2_RENDERER=gl` / `metal` / `vulkan` | el renderizador. Linux y Windows: Vulkan por defecto en el reproductor independiente y en el core de RetroArch (el core toma las funciones de Vulkan de RetroArch, `X2_VK_LOAD`, así que también carga en un ordenador sin driver de Vulkan, donde la opción del core Renderer en OpenGL lo mantiene en GL); `gl` elige OpenGL 3.3. Android: Vulkan por defecto (`gfx/gfx_vk.c`, Vulkan 1.3, shaders compilados a SPIR-V por `gfx/glsl_spv.c`; la app, y el core de RetroArch a través del driver Vulkan de RetroArch, al que cambia por sí mismo cuando el cambio de driver está activado); `gl` elige OpenGL ES (la app también recurre a él sin Vulkan 1.3). macOS: Metal por defecto (`gfx/gfx_metal.m`, app independiente; GL si no hay dispositivo Metal), `gl` para OpenGL 3.3. Vulkan: `X2_GPUTIME=1` (ms de GPU por frame), `X2_PS_MEDIUMP=0`, `X2_DXT565=0` como en GL. Vulkan y Metal también dibujan el contador de FPS y los controles táctiles. Metal: los frames deterministas de regresión coinciden con GL píxel a píxel. `X2_DRAWLOG`, `X2_DUMPTEX` (BGRA8 / R8), `X2_SHADERLOG` (imprime MSL) y `X2_UPLOADLOG` funcionan con él |
| `X2_VK_VALIDATE=1` | Vulkan, reproductor independiente (Windows, Linux, la app de Android): la capa de validación de Khronos con validación de sincronización, con sus mensajes en nuestro registro ("vulkan validation ..."; cada id de mensaje como mucho 3 veces, 500 en total). Necesita la capa: en Windows / Linux el [Vulkan SDK](https://vulkan.lunarg.com/sdk/home); en Android la app de depuración con `libVkLayer_khronos_validation.so` (de la versión `android-binaries` de Khronos) copiado en su carpeta de datos mediante `run-as` y `settings put global enable_gpu_debug_layers 1`, `gpu_debug_app com.typex2.recomp.dev`, `gpu_debug_layers VK_LAYER_KHRONOS_validation` (borra los tres después). Varias veces más lento |
| `X2_VSYNC=1` / `X2_NOPRESENT=1` | presentación con vsync / no presentar nunca (ejecuciones sin pantalla, ventana oculta; añade `SDL_AUDIO_DRIVER=dummy` para silencio) |
| `X2_BB_SCALE=n` | renderiza el backbuffer a n× (por defecto: el mayor múltiplo que cabe en 1280×1024, así que los juegos de 640×480 van a 2×; Gouketsuji a 1×, porque construye sus sprites a su propia resolución) |
| `X2_HD=0` / `=1` | juegos de Type X2 en su modo SD (640×480) o HD (1280×720 / 1280×768); por defecto HD, salvo Samurai Shodown: Edge of Destiny en Android (SD). Los juegos toman el HD de la primera función de la lista de características de la placa de E/S, así que para SD la placa emulada enumera primero sus entradas de monedas. SSF4 AE, BlazBlue CT y Samurai Shodown EoD componen una imagen 4:3 en SD; KOF XII (16:9), BlazBlue CS y Persona 4 Arena (5:3) dibujan su imagen panorámica entre barras, y los front ends muestran solo esa franja (`x2_picture_height`). KOF XIII solo tiene 1280×768; los demás juegos, solo 640×480 |
| `X2_ASPECT=stretch` / `4:3` / `16:9` | la forma de la imagen en la ventana: estirada para llenarla, o una forma fija; por defecto la de la propia imagen (los tres renderizadores, `gfx_present_fit`; no el core de RetroArch, donde se aplica el ajuste de aspecto del propio RetroArch) |
| `X2_DISPLAY_MODE=640x480[@60]` | la pantalla completa cambia la pantalla al modo más cercano que tenga (un CRT a la resolución del juego); por defecto, el modo del escritorio |
| `X2_EXCLUSIVE=0` | Windows, OpenGL: la pantalla completa sin un modo de pantalla elegido, como ventana sin bordes que cubre la pantalla (por defecto: pantalla completa exclusiva en el modo del escritorio; los drivers AMD antiguos parpadean con la ventana sin bordes, [#19](https://github.com/PabloVSouza/typex2-recomp/issues/19)) |
| `X2_DISCORD=0` | sin Rich Presence de Discord (player de escritorio: por defecto el juego y el tiempo de juego aparecen en el perfil de quien tenga abierta la app de escritorio de Discord, por su socket / pipe local; `discord.c`); el launcher lo escribe desde Ajustes → General. También desactivado con `X2_NOPRESENT` |
| `X2_FULLSCREEN=1` | x2-player arrancado sin `--game-lib` (consulta [Launcher](Launcher.md#playing-without-the-launcher)): arranca en pantalla completa, como hace `-f`; el launcher lo escribe en los ajustes que guarda para ese caso |
| `X2_DATA=<folder>` | La carpeta de datos del launcher, para el launcher y para x2-player arrancado sin `--game-lib` (el reproductor también acepta `--data <folder>`); por defecto: la portátil, la elegida o la carpeta de datos de aplicaciones del sistema ([La carpeta de datos](Launcher.md#the-data-folder)) |
| `X2_SCENE_SCALE=<0.5-1>` | opcional: renderiza los propios render targets y depth buffers del juego (la escena 3D y sus efectos) a esa fracción de su tamaño, para reducir el trabajo de la GPU; los del tamaño del backbuffer (HUD, pasadas a pantalla completa) y los pequeños mantienen el suyo. Samurai Shodown EoD en HD en la tablet de prueba: `0.75` mantiene 60 fps (GPU 12.7 ms frente a 16.5) |
| `X2_NO_S3TC=1` | decodifica las texturas DXT en la CPU (por defecto en GPU sin S3TC) |
| `X2_FONT=file.ttc` | fuente para el texto GDI donde no hay CoreText (por defecto: Noto Sans CJK) |
| `X2_AUDIOLOG=1` | nivel de pico del audio cada 2 s |
| `X2_AUDIO_DUMP=<file.wav>` | escribe todo lo que mezcla el juego (sonido, vídeos, música) en un WAV estéreo de 32 bits en coma flotante; legible incluso si se mata la ejecución. Mídelo con el `astats` de ffmpeg |
| `X2_SOUNDFONT=<file.sf2>` | el SoundFont General MIDI para la música MIDI (DirectMusic: Chaos Breaker) en lugar del incrustado en la compilación del juego |
| CMake `-DX2_FN_TRACE=ON` / `-DX2_WATCH=ON` + `X2_WATCH=lo-hi` | anillos de entrada a funciones / watchpoints de escritura |
| CMake `-DX2_TSO=0/1/2` | orden de memoria del juego en ARM: ninguno / TSO completo / solo escrituras release (por defecto en Android) |
| CMake `-DX2_GEN_OPT=n` | nivel de optimización del código generado (por defecto 2 en Android, 1 en escritorio) |
