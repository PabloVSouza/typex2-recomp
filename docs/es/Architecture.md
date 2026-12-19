<!-- translated from docs/Architecture.md at dbe9f70 -->

# Arquitectura

> **Traducción a fecha de 2026-12-18.** Puede que esta página no esté al día: la [página en inglés](../Architecture.md) es la referencia más precisa y actual. <!-- i18n-notice -->

```
game.exe ──x2recomp──► games/<id>/gen/*.c ──clang──► x2gen_<id> (objects) ─┬─► x2-<id> (desktop executable)
                                                                           ├─► x2-<size>-<entry>.so (game pack for the Android app)
runtime/ (C): memory, threads, Win32/D3D9/DSound/DirectShow,               └─► typex2_libretro (all games)
              JVS I/O, GL renderer; SDL3 or libretro platform layer
```

## Recompilador (`recompiler/`, Rust, Capstone) {#recompiler-recompiler-rust-capstone}

1. **Descubrimiento** (`discover.rs`). Un descenso recursivo desde el punto de entrada,
   las exportaciones, los punteros a código reubicados y patrones de tablas conocidos
   encuentra todas las funciones.
   - Los descriptores `_trandisp` del CRT de MSVC se convierten en puntos de entrada.
   - Los huecos entre funciones conocidas se prueban como candidatos, una vez cada uno.
   - El código que el descubrimiento sigue sin encontrar aparece en tiempo de ejecución como "jump to unknown
     guest address". Pasa `--entry 0xADDR` o enseña el patrón al descubrimiento.
2. **Lifting** (`lift.rs`, SSE y MMX en `lift_vec.rs`). Cada función x86 se convierte en una función C.
   - **Registros y flags.** Los registros generales y EFLAGS son variables locales de C; el
     compilador elimina los cálculos de flags que no se usan.
   - **FPU y vectores.** x87 se modela con doubles; SSE y MMX usan uniones.
   - **Llamadas.** Las llamadas directas son llamadas de C; las indirectas pasan por el
     dispatcher del runtime.
3. **Análisis de flags** (`Lifter::analyze_flag_exports`):
   - Los *exportadores de flags* son funciones llamadas cuyos flags lee quien las llama, como los
     helpers x87 del CRT de MSVC.
   - Los *importadores de flags* son funciones que leen flags fijados por quien las llama, como
     `_RTC_CheckEsp` de `/RTC` de MSVC. Quienes las llaman guardan los flags antes de la llamada,
     y la función llamada los recarga al entrar.
4. **Nativas y parches.**
   - Las rutinas de biblioteca más usadas, reconocidas por sus bytes, se sustituyen por versiones
     en C en `runtime/src/natives.c`: `inflate_fast` de zlib, un relleno de bytes
     y los dos expansores RLE de sprites de BlazBlue.
   - Los parches de bytes corrigen comportamientos incorrectos bajo el runtime, como
     la espera activa del limitador de frames de SSF4.
   - `--no-natives` hace lifting del código original en su lugar.
5. **La salida** va a `games/<id>/gen/`: `funcs_*.c`, `funcs.h`, `table.c`
   y `report.txt`, que enumera las instrucciones no soportadas. Los datos leídos por error como código
   aparecen ahí como `outsb` / `insd` / `aas`, lo cual es inofensivo.

`tools/lifttest` ejecuta el lifter contra Unicorn como prueba diferencial.

## Runtime (`runtime/`, C11) {#runtime-runtime-c11}

| Parte | Archivos |
|---|---|
| Memoria del juego: 4 GiB reservados, carga del PE, enlace de importaciones | `mem.c`, `loader.c` (`hle_modules[]` asocia nombres de DLL a tablas) |
| Hilos, sincronización, el dispatcher de llamadas indirectas | `thread.c`, `dispatch.c`, `hle/k32_sync.c` |
| Win32 | `hle/k32_*.c`, `hle/user32.c`, `hle/gdi32.c`, ... |
| Direct3D 9, D3DX, efectos | `hle/d3d9.c`, `hle/d3dx9.c`, `hle/d3dx_effect.c`, `gfx/fx.c` |
| Traducción de shaders | `gfx/sm3_glsl.c` (bytecode → GLSL / MSL / Vulkan GLSL), `gfx/d3dasm.c` (ensamblador, ps_1_x → ps_2_0), `gfx/hlsl_glsl.c` (código fuente HLSL), `gfx/glsl_spv.c` (Vulkan GLSL → SPIR-V, sin compilador externo) |
| Pipeline de función fija | `gfx/ffp.c`: FVF → declaración de vértices, formato de vértices y estados de las etapas de textura → bytecode vs_2_0 / ps_2_0 generado (en caché por estado en `hle/d3d9.c`); sus constantes viven en registros reservados (c248-c252, ps c222), que recuperan los valores propios del juego antes de su siguiente dibujado con shader |
| Renderizador | `gfx/gfx_gl*.c`: comandos grabados por el juego en cada frame, reproducidos en el hilo de la plataforma |
| Sonido, vídeos | `hle/dsound.c`, `hle/dmusic.c` (música MIDI), `hle/xact.c`, `hle/dshow.c`, `video_ffmpeg.c` |
| Controles | `jvs.c` (la placa), `padmap.c` (mandos, `X2_PAD`, `X2_INPUT`) |
| Front ends | `platform_sdl.c` (independiente), `platform_libretro.c` (core), `boot.c` (arranque compartido) |
| Perfilado | `prof.c` (`X2_PROF`), temporizadores de ritmo / GPU en las capas de plataforma |

Las funciones HLE siguen un mismo patrón:
- firma `static void Name(X2Cpu *c)`;
- argumentos leídos con `ARG(n)` y resultado devuelto con `RET(v)`;
- listadas con su número de argumentos stdcall en la tabla `X2Hle` del módulo.

## Hilos y frames {#threads-and-frames}

- **Hilos del juego.** Cada hilo del juego es un hilo del anfitrión, y se ejecutan en
  paralelo.
- **Frames.** El hilo principal del juego graba cada frame. En la app
  independiente, el hilo de la plataforma lo reproduce con el renderizador (Metal, Vulkan o GL). En el core, `retro_run`
  reproduce y además marca el ritmo del juego, con un frame en vuelo: el juego calcula
  el frame N+1 mientras RetroArch muestra el frame N.
- **Terminar una sesión.** Los hilos del juego no se pueden destruir. Al descargar libretro
  se quedan aparcados en su siguiente llamada a una importación; el espacio del juego se vuelve a mapear
  como inaccesible (páginas liberadas), y lo mismo ocurre con los bloques del heap de 4 KB o más en
  plataformas ELF (`heap.c`, el core enlazado con `--wrap=malloc,...`). Un hilo aparcado
  que los toque provoca un fallo y sigue aparcado.
- **Cambiar de juego.** El estado del runtime es global, así que cada juego después del
  primero se ejecuta en una instancia nueva de la biblioteca del core (Android:
  `ANDROID_DLEXT_FORCE_LOAD`; en otras plataformas una copia temporal), y los puntos de entrada `retro_*`
  de la instancia que cargó RetroArch le reenvían las llamadas.
- **Reinicio.** Lo mismo: el juego se reinicia en una instancia nueva. RetroArch conserva
  su contexto de vídeo durante un reinicio, así que la instancia en ejecución primero destruye
  sus objetos de Vulkan y libera su memoria (`gfx_vk_release`), la nueva
  toma el contexto en lugar de pedir uno y la instancia reemplazada
  le reenvía los callbacks de contexto de RetroArch.

## Estados guardados {#save-states}

`savestate.c`; la visión del jugador en [Estados guardados](Save-States.md).

- **Qué contiene un estado.** El código generado vuelca los registros del juego en el
  `X2Cpu` del hilo alrededor de cada llamada, así que en una llamada a una importación el estado del juego
  de un hilo es su `X2Cpu` más la memoria del juego. Un estado contiene:
  - todas las páginas asignadas del juego, el mapa de regiones y las listas del heap;
  - los registros de cada hilo;
  - la tabla de handles: eventos, mutex y semáforos con su estado, y
    archivos con su ruta y posición;
  - los contadores de referencias de los objetos COM;
  - el estado del dispositivo D3D9, la reproducción de los buffers de DirectSound y el reloj
    del juego.
- **Qué no puede contener.** Cada función del juego dentro de la que está un hilo es un
  frame de C en su pila del anfitrión. Por eso un estado solo se restaura en hilos
  cuyas pilas del anfitrión contienen la misma cadena de frames de código generado (direcciones
  de retorno, comparadas de forma relativa al módulo). Los objetos del anfitrión detrás de los handles y de los
  objetos COM (texturas, buffers) tampoco se guardan: un estado necesita la
  ejecución en la que se creó. Los objetos liberados después de crear un estado se conservan
  un tiempo (hasta 4096 objetos `keep`; su memoria del juego se libera como de costumbre),
  de modo que al cargarlo pueden recuperarse.
- **Detener los hilos.** Todos los hilos tienen que detenerse en un punto reproducible,
  o ninguna carga los encontraría donde el estado los tiene.
  - El hilo que presenta los frames solo se detiene en Present (`gfx_present`,
    también dentro de sus esperas al renderizador y al front end). Ahí puede tener
    secciones críticas tomadas.
  - Los demás siguen ejecutándose hasta que se ha detenido, ya que puede necesitarlos
    para su frame. Después se detienen donde esperan, sin tener ninguna sección.
  - Un hilo bloqueado al entrar en una sección cuenta como detenido. Su cadena se
    registra antes de que se bloquee.
  - Una carga espera a que cada hilo llegue a la cadena y a las secciones que tiene en
    el estado. Un hilo de trabajo que esté en otro sitio se reintenta en frames posteriores.
- **Front ends.** El reproductor guarda en un archivo desde un hilo de trabajo (F5 / F7,
  `X2_STATE_AT`). El core serializa en memoria en el hilo de RetroArch.
  Declara `SINGLE_SESSION` y rechaza un estado por frame (rewind,
  run-ahead).

## El core libretro {#the-libretro-core}

- **Enlazado.** El código generado de todos los juegos se enlaza parcialmente en un
  objeto con símbolos localizados. Un descriptor `X2GameTables` por juego identifica
  el juego.
- **Elegir el juego.** El core elige el juego a partir de la cabecera PE del
  `game.exe` que recibe.

## Limitaciones {#limits}

- **Los estados guardados** solo se cargan en la ejecución en la que se crearon, en la misma pantalla,
  y no durante los vídeos (ver arriba).
- **Las excepciones estructuradas** (`RaiseException`, `throw` de C++) no se
  despachan al juego.
- **Orden de memoria.** Los hilos del juego se ejecutan realmente en paralelo. En ARM, las escrituras
  compartidas (fuera de la pila) del juego son escrituras release (y las lecturas acquire, con
  `X2_TSO=1`), así que el código que depende del orden de x86 (los spinlocks de los juegos) sigue
  siendo correcto.
- **El texto GDI** en Android usa stb_truetype: los pesos gruesos se engrosan solo
  un píxel, así que se ven más finos que en macOS (CoreText).
- **Efectos D3DX:** `Get*Array`, los bloques de parámetros y `CloneEffect` no están
  implementados, y se detienen con un error con nombre si un juego los llama.

Los problemas de cada juego están en su página ([Estado de los juegos](Game-Status.md)).
