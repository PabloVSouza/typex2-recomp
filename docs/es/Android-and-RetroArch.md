<!-- translated from docs/Android-and-RetroArch.md at 94cebc6 -->

# Android y RetroArch

> **Traducción a fecha de 2026-12-17.** Puede que esta página no esté al día: la [página en inglés](../Android-and-RetroArch.md) es la referencia más precisa y actual. <!-- i18n-notice -->

## Compilación {#building}

El runtime necesita el NDK; la app (el launcher, construido con Tauri) también
necesita el SDK, un JDK y el target `aarch64-linux-android` de Rust.

```sh
git clone -b release-3.4.20 --depth 1 https://github.com/libsdl-org/SDL.git third_party/SDL
git clone -b n7.1.1 --depth 1 https://git.ffmpeg.org/ffmpeg.git third_party/ffmpeg   # movies (optional)
tools/android/build_ffmpeg.sh third_party/ffmpeg third_party/ffmpeg-android
cmake -S . -B build-android -G Ninja -DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK/build/cmake/android.toolchain.cmake \
      -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-33
cmake --build build-android --target x2app packs typex2_libretro
# the app: its game side comes from build-android/app (X2_APP_NATIVE to use another folder)
cd launcher && ANDROID_HOME=... NDK_HOME=$ANDROID_NDK npx tauri android build --apk --target aarch64 [--debug]
```

- **Targets de CMake.**
  - `x2app`: la parte de juego de la app, sin juegos: `libmain.so`,
    `libSDL3.so` y la activity Java de SDL, en `build-android/app`.
  - `packs`: un paquete por juego, `build-android/packs/x2-<size>-<entry>.so`.
  - `typex2_libretro`: el core. Hay que nombrarlo: el target por defecto no lo
    recompila. La compilación también conserva un
    `typex2_libretro_android.so.sym` sin stripear para el profiler.
- **El proyecto de Android** es `launcher/src-tauri/gen/android`. Tauri
  reescribe su `app/build.gradle.kts` en cada compilación, así que los ajustes
  de Gradle propios de la app están en el `build.gradle.kts` raíz.
- **Las compilaciones de depuración** son `com.typex2.recomp.dev`, instaladas
  junto a la app de la versión publicada. Las compilaciones de versión se
  firman cuando `X2_KEYSTORE` y `X2_KEYSTORE_PASSWORD` están definidos (CI).

## Juegos en el dispositivo {#games-on-the-device}

- **Carpetas.** Cada juego vive en su propia carpeta llamada `<Game>.x2`, por
  ejemplo `ROMs/arcade/The King of Fighters XIII.x2/game.exe`.
- **`x2.env`.** Un archivo en la carpeta del juego con líneas `KEY=VALUE`.
  Estas fijan interruptores `X2_*`, como una distribución de mando o
  `X2_FPS=1`. La app lo escribe a partir de los ajustes de cada juego.
- **Los registros** van a logcat con la etiqueta `x2`.

## La app {#the-app}

**Type X2** (`com.typex2.recomp`) es el launcher, compilado para Android. No
lleva código de ningún juego: el código de cada juego viene como un **paquete
de juego**, compilado en un ordenador.

<table>
  <tr>
    <td><img src="../images/android-library.jpg" width="400" alt="La biblioteca de la app de Android"></td>
    <td><img src="../images/android-game.jpg" width="400" alt="La página de un juego en la app de Android"></td>
  </tr>
  <tr>
    <td><img src="../images/android-settings.jpg" width="400" alt="Ajustes de pantalla: contador de FPS, escala de renderizado, mando táctil y botones táctiles"></td>
    <td><img src="../images/android-controls.jpg" width="400" alt="Ajustes de controles: un preajuste de distribución y la asignación de cada botón"></td>
  </tr>
</table>

1. **Instala la app** desde la página de versiones (`typex2-android.apk`). Al
   abrirla por primera vez, permite «Acceso a todos los archivos»: la app lee
   la carpeta ROMs y escribe el `x2.env` de cada juego. Si vienes de una app
   Type X2 anterior a la 0.2.0, desinstálala primero: la nueva app está firmada
   con la clave de las versiones publicadas, y Android no la instala encima de
   la antigua (las partidas guardadas y los ajustes están en las carpetas de
   los juegos).
2. **Crea los paquetes** en un ordenador: en el launcher, Exportar →
   **Paquetes de juego para la app de Android**, con los juegos que tienes.
3. **Envíalos:** Exportar → Últimas exportaciones → **Enviar al
   dispositivo**, con el dispositivo conectado (depuración USB activada). O
   copia tú mismo los archivos `x2-*.so` en `TypeX2/packs` del almacenamiento
   interno del dispositivo.
4. **Abre la app.** Instala los paquetes, encuentra los juegos en la carpeta
   ROMs de ES-DE (`ROMs/arcade`, o el ajuste de directorio de ROMs del propio
   ES-DE) y los lista. Los juegos que aún no puede ejecutar también aparecen,
   como *Aún no compatible*.

- **La página de un juego:** Jugar, el contador de FPS, la escala de
  renderizado, el mando táctil en pantalla (automático, siempre, nunca), la
  distribución del mando e interruptores `X2_*` adicionales. Los ajustes van
  al `x2.env` del juego.
- **Desde ES-DE** un juego arranca directamente, con los mismos ajustes: ES-DE
  abre la activity de juego de la app (`es_find_rules.xml`).
- **Cómo se ejecuta un juego:** en su propio proceso, en la activity de SDL.
  `libmain` identifica el juego por su ejecutable y carga su paquete desde el
  almacenamiento privado de la app, el único lugar, además del APK, desde el
  que Android carga código.
- **Actualizar un juego** tras una corrección del runtime significa enviar un
  paquete nuevo, no reinstalar la app.

## El core de RetroArch {#the-retroarch-core}

1. Copia `typex2_libretro_android.so` en `RetroArch/downloads/` del
   almacenamiento compartido, o deja que lo haga el launcher: Exportar →
   Últimas exportaciones → **Enviar al dispositivo**, con el dispositivo
   conectado (depuración USB activada).
2. En RetroArch: *Load Core → Install or Restore a Core*, y luego elige el
   archivo. Android solo carga cores desde la propia carpeta de datos de
   RetroArch.

Ajustes y límites:
- **Los ajustes** están en *Quick Menu → Core Options*, con lo que la app
  ofrece en la página de un juego: renderizador, escala de renderizado,
  contador de FPS, distribución de botones (la del juego por defecto o la del
  stick de 8 botones), mando táctil en pantalla, botones táctiles (la
  disposición del proyecto, Neo Geo o personalizada, botón a botón) y detalle
  del registro. Cada juego conserva los suyos: el core guarda cada cambio en
  `<saves>/typex2/<game>.opt` y lo carga cuando arranca el juego (los valores
  por defecto si nunca se cambiaron para ese juego), así que no hace falta el
  "Save Game Options" de RetroArch. El core no lee los ajustes de la app: en
  `x2.env` solo siguen aplicándose los interruptores de depuración. El
  renderizador, la escala de renderizado y el detalle del registro se aplican
  en el siguiente arranque; el resto, al momento. Requiere RetroArch 1.15 o
  posterior (las versiones anteriores guardan un solo ajuste para todos los
  juegos).
- **Mando táctil.** El core dibuja el mismo mando táctil que la app, hasta los
  bordes de la pantalla. Desactiva el overlay propio de RetroArch
  (*Settings → On-Screen Display → On-Screen Overlay*) para usarlo. En
  *Automático* aparece en cuanto se toca la pantalla y se oculta cuando se
  pulsa un botón de un mando.
- **Vídeo.** El core y la app renderizan con Vulkan 1.3 (la mayoría de los
  dispositivos desde 2022, con Android 13 o posterior). RetroArch cambia por sí
  solo a su driver `vulkan` mientras "Allow driver switching" (Settings →
  Drivers) esté activado, que es lo predeterminado. Los dispositivos más
  antiguos usan OpenGL ES en su lugar: la app cambia por sí sola cuando falta
  Vulkan 1.3; en RetroArch, pon el driver de vídeo en `gl` y la opción del core
  Renderer en OpenGL. Ambos renderizadores dibujan lo mismo; OpenGL ES suele
  ser más lento en la misma GPU.
- **Reloj.** El bucle de frames de RetroArch marca el ritmo del juego, así que
  la pausa, el avance rápido y la cámara lenta funcionan.
- **Los estados guardados** funcionan dentro de una misma ejecución del juego,
  en la pantalla en la que se guardaron ([Estados guardados](Save-States.md)).
  No hay rebobinado ni run-ahead. Reset (Quick Menu → Restart) reinicia el
  juego, con Vulkan y con OpenGL.
- **Cambiar de juego.** Cierra un juego (Quick Menu → Close Content) y carga
  otro, sin necesidad de reiniciar. Un juego cerrado devuelve casi toda su
  memoria; quedan 1-3 MB hasta que se cierra RetroArch. Si se abrió desde ES-DE,
  RetroArch se cierra al cerrar el juego (como hace con Settings → User
  Interface → "Quit on Close Content").
- **Latencia.** Un frame en curso: el juego calcula el frame N+1 mientras
  RetroArch muestra el frame N, como en el driver de la recreativa.
  `X2_PIPELINE=0` funciona en lockstep (un frame menos de latencia, con caídas
  cuando el trabajo de un frame supera 16.7 ms).
- **Reasignaciones.** Las reasignaciones de RetroArch funcionan como con
  FinalBurn Neo: copia `remaps/FinalBurn Neo/FinalBurn Neo.rmp` en
  `remaps/Type X2/Type X2.rmp` (con `input_libretro_device_p1/p2 = "1"`) para
  compartir una distribución. Distribuciones de botones por juego:
  [Controles](Controls.md).
- **Dos botones a la vez** (Focus Attack, agarres, AB / CD de KOF). Android
  entrega a una app un evento de mando cada vez, y con el valor por defecto de 0
  en *Settings → Input → Input Block Timeout* de RetroArch, un segundo botón
  pulsado en el mismo instante llega al core uno o dos frames después: SSF4 ve
  entonces MP y MK como dos pulsaciones separadas. Ponlo a 2 ms
  (`input_block_timeout = "2"` en `retroarch.cfg`). La app independiente lee
  ambos a la vez sin necesidad de esto.

## ES-DE {#es-de}

1. Copia el bloque `<system>` de `tools/es-de/android/es_systems.xml` en
   `ES-DE/custom_systems/es_systems.xml`.
2. Copia `es_find_rules.xml` en `ES-DE/custom_systems/`.
3. En cada juego de Type X2, configura "Alternative emulator".

El bloque sustituye al sistema Arcade integrado. Conserva los comandos de MAME
/ FBNeo y añade "Type X2 recomp (Standalone)" y "Type X2 (RetroArch)". MAME
sigue siendo el predeterminado, por eso hace falta el paso 3.

## Trabajo de rendimiento en GPU basadas en tiles (Mali) {#performance-work-on-tile-based-gpus-mali}

Cada cambio se midió en la tablet de pruebas, una Samsung Galaxy Tab A11
(8 GB / 128 GB, Mali-G57 MC2; consulta los
[dispositivos de prueba](Hardware.md#test-devices)), con `X2_AB`, que ejecuta
las dos variantes en la misma sesión porque los juegos eligen escenarios al
azar.

| Cambio | Efecto |
|---|---|
| Un frame en curso (core) | La mayor mejora: los frames tardíos en escenas pesadas pasaron de 37-59 de cada 60 a 7-9. |
| Alpha test solo en las variantes de shader que lo necesitan | Mantiene el early-Z: combates de SSF4 de 15.0 → 11.6 ms de GPU por frame. |
| Pixel shaders en fp16 | 2.5-4 % en combates, ~10 % en escenas ligeras. |
| RGB565 para DXT1 opaco sin S3TC | La mitad de tamaño de subida y de memoria. |
| Respetar `SetThreadPriority` | Los hilos del juego HIGHEST / TIME_CRITICAL se ejecutan en los núcleos grandes. |
| Subidas de texturas diferidas más allá de un presupuesto por frame | Menos pausas de carga. |
| BGRA8 subido sin intercambiar, con swizzle al muestrear; `UpdateTexture` desde el origen | La peor pausa de BlazBlue ~430 → ~230 ms. |
| Nativas para rutinas críticas (zlib, RLE de sprites, rellenos) | Cargas más cortas. |
| ThinLTO para el código generado (`X2_GEN_LTO`, activado en Android) | Las funciones del juego se inlinean entre los archivos generados. El hilo del juego de Climax en escenarios pesados: 15.3-17.5 → 10.8-13.2 ms por frame; SSF4, unos 1.5 ms menos. |
| Caché por punto de llamada para llamadas indirectas (`X2_ICALL`); importaciones despachadas antes de la tabla de código | Elimina la búsqueda en la tabla de 27 MB de las llamadas virtuales y de alrededor de un millón de llamadas a importaciones por segundo (Climax): `x2_lookup`, 4.2 % del hilo del juego → desaparece. |

### Medición {#measuring}

| Interruptor | Muestra |
|---|---|
| `X2_PACELOG=1` | Cada 2 s: intervalos de retro_run, el frame más lento del juego ("guest work max"), la reproducción más lenta. |
| `X2_PROF=1` `X2_PROF_OUT=<file>` | Un perfil por muestreo por segundo y por hilo. Simboliza los desplazamientos con el archivo `.sym`. |
| `X2_PROF_SLOW=<ms>` | Con `X2_PROF`: qué hizo el hilo del juego en cada frame más lento que `<ms>`. |
| `X2_GPUTIME=1` / `=2` | Tiempo de GPU por frame / por pasada. |
| `X2_CSPROF=1` | Contención de bloqueos. |

Mide solo con la tablet despierta y desbloqueada: reduce su rendimiento cuando
está bloqueada o en reposo. Compruébalo con
`dumpsys window | grep isKeyguardShowing`.
