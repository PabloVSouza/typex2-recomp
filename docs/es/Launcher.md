<!-- translated from docs/Launcher.md at 79c41eb -->

# Launcher

> **Traducción a fecha de 2026-12-21.** Puede que esta página no esté al día: la [página en inglés](../Launcher.md) es la referencia más precisa y actual. <!-- i18n-notice -->

![La biblioteca del launcher en un Mac](../images/launcher-library.jpg)

El launcher es una app de escritorio para macOS, Linux y Windows, y la app
Type X2 en Android. En un ordenador convierte los juegos que tienes en
compilaciones nativas, sin terminal:

- **para este equipo**, para jugarlos desde el launcher;
- **para otras plataformas**: el core de RetroArch para Android, paquetes de
  juego para la app de Android, o el core de RetroArch para este equipo.

En Android los ejecuta: la biblioteca viene de la carpeta ROMs de ES-DE y el
código de cada juego de su paquete
([Android y RetroArch](Android-and-RetroArch.md#the-app)).

Es una app de Tauri (back end en Rust, front end en React) en `launcher/`.

## Qué hace {#what-it-does}

| Página | |
|---|---|
| Biblioteca | Añade carpetas de juegos, o busca en una carpeta que contenga varias (hasta 4 niveles de profundidad; se saltan las carpetas ocultas; cuenta la primera copia de cada juego). Un juego se reconoce por su `game.exe` / `launcher.exe` (tamaño de la imagen PE y punto de entrada), así que el nombre de la carpeta no importa. Los juegos aún no compatibles también aparecen, con el nombre de su carpeta, como *Aún no compatible*. |
| Ajustes | Pestañas. **General:** el idioma, las actualizaciones (abajo), la carpeta de datos con **Cambiar…** ([La carpeta de datos](#the-data-folder)) y **Añadir al PATH**, que pone `x2-player` en el PATH del usuario ([Jugar sin el launcher](#playing-without-the-launcher)). **Compilación** (escritorio): tareas de compilación y el NDK de Android. **Mandos:** controles para todos los juegos (`pages/settings/ControlsSettings.tsx`, guardados como `Controls` en `config.json`): el mando de cada jugador (`device`, `device2`: un mando por su nombre tal como lo da `x2-player --list-pads`, o el teclado; escrito como `X2_PLAYER1` / `X2_PLAYER2` para todos los juegos), los nombres de los botones, la distribución (un mando con la del juego por defecto, o un stick arcade: 4 en fila, 3 + 3, 4 + 4, 4 + 4 con L1 / L2 primero, `STICK_PRESETS`; se fija para todos los tipos de juego a la vez, y el dibujo la sigue: `art`, `art2`), una distribución por tipo de juego (`games::family`: kof, sf4, bb; `pads`, y `pads2` cuando el jugador 2 tiene la suya, `own2`) y el teclado (`keys`, dibujado en un teclado por jugador, `KeyboardMap`). Un juego lo sigue salvo que tenga controles propios (`GameSettings::own_controls`; sin definir en ajustes antiguos: propios si se había fijado una distribución o unas teclas); `GameSettings::resolved` da aquello con lo que se ejecuta, escrito en su `x2.env` con una primera línea (`FROM_CONTROLS`) que hace que el juego siga los ajustes cuando Android vuelve a leer el archivo. Guardar la página reescribe todos los juegos que lo siguen. Los juegos personalizados aparecen en una lista, y cada uno puede volver a seguirlo. |
| Juego | Compilar o recompilar para este equipo, Jugar / Detener, opciones de pantalla (pantalla completa, vsync, contador de FPS, escala de renderizado, la resolución en los juegos con modo SD, la relación de aspecto, el modo de pantalla completa para un CRT; en Android, el mando táctil y sus botones: la disposición del proyecto, Neo Geo o personalizada, dos filas de cuatro, guardado como `X2_TOUCH_BUTTONS`), la distribución del mando (preajustes por juego; un dibujo del mando o del stick arcade del jugador (4 en fila, 3 + 3, 4 + 4, 4 + 4 con L1 / L2 primero: `STICK_ROWS` en `padArt.ts`, que también contiene la distribución de cada familia de juegos por stick, aplicada con *Usar la distribución de este juego*), un mando dibujado con lo que hace cada botón en el juego, los botones pulsados iluminados, donde hacer clic en un botón elige su acción; en una página estrecha, móviles y tablets en vertical, solo el mando con una lista de sus botones debajo; o acción por acción: Asignar, y luego pulsar el botón del mando; guardado como una línea `X2_PAD`. Los nombres de los botones siguen al mando conectado: Xbox o PlayStation, distinguidos por el nombre que da la Gamepad API (`padKind` en `gamepad.ts`), o elegidos a mano y recordados; sin ningún mando detectado, se muestran ambos. En Android la app pasa a la propia página cada botón y gatillo del mando, así que también se pueden asignar sticks que Android no conoce, cuyos L2 / R2 son gatillos), en el escritorio, en una pestaña Teclado junto al mando, las teclas de ambos jugadores (haz clic en una tecla y pulsa la nueva; guardado como `X2_KEYS` con las entradas que difieren de las predeterminadas; las flechas llegan a la captura, no a la navegación de la página), el detalle del registro e interruptores `X2_*` adicionales. |
| Exportar | Elige un destino y unos juegos; el resultado queda en la carpeta `exports/<target>/` del launcher. Una exportación para Android puede ir directamente a un dispositivo conectado (depuración USB, o depuración inalámbrica emparejada con `adb`): **Enviar al dispositivo** pone los paquetes de juego en la carpeta de la app Type X2 (los instala al abrirse), o copia el core en `RetroArch/downloads/` para el *Install or Restore a Core* de RetroArch. |
| Herramientas | Lo que necesita la compilación, de dónde viene cada herramienta, las descargas y su eliminación. Las platform tools de Android (`adb`, para Enviar al dispositivo) también se descargan aquí, o vienen del SDK de Android. |
| Registro | La salida del juego y la de las herramientas de compilación. **Informar de un problema** copia un informe (versión del launcher, sistema, el estado de compilación de cada juego, las últimas 200 líneas de ambos registros; las carpetas personales aparecen como `~`) y abre un issue nuevo en GitHub para pegarlo. |
| Acerca de | Qué es el launcher: la política contra la piratería ([Política](Policy.md)), enlaces opcionales para apoyar el proyecto (los mismos que `.github/FUNDING.yml`) y la instalación (versión, kit). Sus ajustes están en la página Ajustes. |

**Arte de los juegos.** Las tarjetas de la biblioteca y la página del juego
muestran arte de cada juego: primero el contenido que el propio usuario haya
descargado con el scraper de ES-DE (fanart, capturas, pantallas de título,
miximages y luego carátulas, con el nombre de la carpeta del juego, en la
carpeta de contenido de ES-DE: `~/ES-DE/downloaded_media`,
`/storage/emulated/0/ES-DE/downloaded_media` en Android, o el MediaDirectory
configurado en ES-DE); si no, la imagen del port de consola del juego en el
servidor de miniaturas de libretro (`thumbnails.libretro.com`, el de
RetroArch; la petición solo nombra el juego), descargada una vez en `art/` de
la carpeta de datos. Sin ninguna de las dos, la tarjeta muestra un fondo liso;
Actualizar vuelve a cargar el arte. Las ventanas estrechas (una tablet en
vertical) muestran la barra lateral como una columna de iconos; el botón junto
al logo la oculta (modo de pantalla completa, recordado), dejando el logo y ese
botón, que la vuelve a mostrar, y la biblioteca ocupa todo el ancho. `art.rs`.

**Mandos.** El launcher se puede usar con un mando (o con las flechas): la
cruceta o el stick izquierdo se mueven al control más cercano en esa dirección,
A lo pulsa, B cierra un menú o vuelve a la biblioteca (el Atrás de Android hace
lo mismo, y solo sale de la app desde la biblioteca). Una tarjeta de juego es
una sola parada: A juega al juego (o abre su página cuando no puede arrancar
aquí), X abre su página. En cuanto se pulsa un botón del mando (o una flecha),
todos los controles se resaltan de la misma forma, sin contorno de foco: el
enfocado se mantiene con toda su intensidad y crece un poco, y los demás de la
página o de la barra lateral se atenúan, hasta el siguiente toque o clic. El
control enfocado se mantiene en el centro de la página al desplazarse; arriba o
abajo sin más controles en esa dirección desplaza la página; un mando pone el
launcher en pantalla completa (una vez por sesión); el menú aparece entonces
sobre la página un momento: izquierda desde el control más a la izquierda de la
página, o Y, lo abre y entra en él, y volver a la página (derecha, B, Y o elegir
una página) lo oculta de nuevo. El botón de menú junto al logo, accesible con la
cruceta, lo mantiene abierto. Mientras se ejecuta un juego, o mientras el
launcher no es la ventana enfocada, ignora los mandos: la Gamepad API también
informa de pulsaciones a una ventana en segundo plano
([#18](https://github.com/PabloVSouza/typex2-recomp/issues/18)).
`useControllerNav.ts`, `spatialNav.ts`. En Android el launcher pide la
frecuencia de refresco más alta de la pantalla (90 Hz en la tablet de pruebas);
los juegos mantienen 60.

**Actualizaciones.** El launcher pregunta a GitHub por la última versión al
arrancar y cada seis horas (Ajustes → General → Actualizaciones lo desactiva;
Buscar ahora funciona en ambos casos). Una versión más reciente muestra un
aviso con sus notas (Markdown sin HTML ni imágenes) y un botón a su página de
versión; el launcher no descarga ni instala nada. Una compilación release
candidate (con su etiqueta incorporada como `X2_RELEASE_TAG` por
`release.yml`) también se entera de candidatas más recientes. `updates.rs`.

**Discord.** Mientras un juego corre en el escritorio, el perfil de Discord del jugador muestra "Jugando a Type X2 Recomp" con el título del juego y el tiempo de juego, si la app de escritorio de Discord está abierta (Rich Presence por su IPC local, `runtime/src/discord.c`; nada va a ningún otro sitio). Ajustes → General → Mostrar el juego en Discord lo desactiva (`X2_DISCORD=0` en los ajustes de cada juego).

## Cómo se compila un juego {#how-a-game-is-built}

1. **Generar:** `x2recomp` convierte el ejecutable en C en la carpeta de datos
   del launcher (`work/games/<id>/gen`). Este paso solo se repite cuando cambia
   el ejecutable o el kit. La identidad del kit es el binario del recompilador
   más `recomp.h`.
2. **Para este equipo:** el C generado se compila con los flags que CMake usa
   para el código generado, y luego se enlaza en una sola biblioteca
   (`game.dylib` / `.so`). `x2-player`, el runtime compilado como ejecutable, la
   carga con `--game-lib`:
   - La biblioteca exporta un único símbolo, `x2_game_tables`: las tablas
     generadas con nombres nuevos, como hacen las compilaciones multijuego.
   - En macOS se enlaza como bundle contra `x2-player`, así que los símbolos del
     runtime (thread-locals incluidos) se resuelven en el player al enlazar.
   - KOF '98 UM tarda unos 7 segundos en compilar en un M3 Pro, y sus frames
     son idénticos píxel a píxel a los del ejecutable de CMake.
3. **Exportaciones:** la propia compilación CMake del proyecto sobre el código
   generado (`-DX2_GAMES_DIR`, `-DX2_GAMES`). Para Android usa la toolchain del
   NDK.

### Jugar sin el launcher {#playing-without-the-launcher}

Una vez compilado un juego, un front end o una recreativa puede arrancarlo sin la ventana del launcher:

```
x2-player "<game folder>"
```

**Ajustes → General → Añadir al PATH** convierte `x2-player` en un comando en cualquier terminal nueva (`player_path.rs`); el mismo botón lo quita:

- **macOS y Linux:** un script `~/.local/bin/x2-player` ejecuta el player de la app. En macOS, donde esa carpeta no está en el PATH por defecto, una línea marcada en `~/.zprofile` la añade.
- **AppImage:** el script ejecuta el archivo AppImage con `--x2-player`. La AppImage se monta en una ruta nueva en cada arranque, así que el launcher pasa el control a su propio player desde allí.
- **Windows:** la carpeta `bin` del kit va al Path del usuario.

Quitarlo solo elimina lo que lleva la marca del launcher. En cada arranque el script se vuelve a apuntar a la app, por si se ha movido. Sin el botón, el player está en la carpeta `kit/bin` de la app (macOS: `/Applications/Type X Recomp.app/Contents/Resources/kit/bin/x2-player`).

Iniciado solo con la carpeta, el player busca en la carpeta de datos del launcher:

- **Biblioteca:** identifica el juego por el `game.exe` de la carpeta, igual que el launcher, y carga la biblioteca compilada para él (`work/games/<id>/lib/`).
- **Ajustes:** aplica los ajustes del juego desde `work/games/<id>/x2.env`. El launcher escribe ese archivo cada vez que cambian los ajustes (`recomp::write_player_env`), y al arrancar para los ajustes guardados antes de la 0.9.1.
- **Orden:** las variables ya definidas en el entorno tienen prioridad sobre ese archivo. El `x2.env` propio de la carpeta del juego se aplica después.

El player encuentra la carpeta de datos igual que el launcher (abajo); `--data <folder>` indica otra. El propio launcher sigue arrancando el player con `--game-lib` y le pasa los ajustes directamente.

### La carpeta de datos {#the-data-folder}

El launcher guarda sus ajustes (`config.json`), las compilaciones de los juegos (`work/`), las exportaciones, las herramientas descargadas y las carátulas en una sola carpeta. El launcher y `x2-player` la buscan en este orden (`datadir.rs`, `data_dir()` en `runtime/src/main.c`):

1. **`X2_DATA`**, si está definida.
2. **Portable:** un archivo `portable.txt` junto a la app guarda todo en `data/` a su lado. En Windows es la carpeta del launcher (junto a `Type X Recomp.exe`, instalado en algún lugar con permiso de escritura; el `x64-portable.zip` de cada versión viene así, sin instalador y sin nada en el registro ni en Agregar o quitar programas); en Linux, la carpeta del archivo AppImage. El player, en el `kit\bin` de la app, mira dos carpetas más arriba.
3. **Una carpeta elegida en el launcher:** Ajustes → General → Carpeta de datos → **Cambiar…** mueve allí los elementos propios del launcher (en otra unidad: se copian y luego se eliminan), borra `work/build` (las carpetas de compilación de CMake registran su ruta; las exportaciones la reconstruyen), escribe la ruta de la carpeta en `data-folder.txt` en la carpeta predeterminada y reinicia el launcher. El destino debe estar vacío, o contener ya los datos de un launcher (`config.json`): entonces no se mueve nada y el launcher pasa a usarla, que es como un sistema operativo reinstalado lo recupera todo. **Usar predeterminada** lo devuelve todo a su sitio. Si falta la carpeta elegida (una unidad no conectada), se usa la predeterminada hasta que vuelva.
4. **La predeterminada:** `~/Library/Application Support/io.github.typex2-recomp.launcher` en macOS, `%APPDATA%\io.github.typex2-recomp.launcher` en Windows y `~/.local/share/io.github.typex2-recomp.launcher` en Linux (`$XDG_DATA_HOME` si está definida).

Con el modo portable o `X2_DATA`, Acerca de muestra qué fijó la carpeta y no ofrece el botón Cambiar. Android guarda sus datos dentro de la app.

### Claves de descifrado {#decryption-keys}

Algunos juegos de NESiCAxLive cifran sus archivos de datos (TXAC). En una
recreativa, el servicio criptográfico de Taito los descifra con una clave RSA
que guarda la recreativa, así que los volcados de la carpeta del juego no
suelen tenerla; el runtime hace el trabajo de ese servicio con la clave de
`<game>/TypeXmulti/txac/*.key`. Cuando se compila o exporta un juego que
necesita una (Persona 4 Arena) y su carpeta no tiene clave, el launcher descarga
el código fuente público de OpenParrot en un commit fijado, toma de él la clave
del juego, la comprueba con el SHA-256 guardado en `keys.rs` y la escribe en esa
carpeta. El proyecto en sí no contiene claves. Copia toda la carpeta del juego,
`TypeXmulti` incluida, a un dispositivo Android.

## RetroArch en un ordenador {#retroarch-on-a-computer}

El core no contiene juegos hasta que lo compilas: no es un emulador que lea
cualquier `game.exe`, sino el código recompilado de los juegos elegidos al
exportar.

1. En el launcher, añade las carpetas de tus juegos (solo se pueden elegir los
   juegos compatibles; los demás aparecen como *Aún no compatible*).
2. Exportar → **Core de RetroArch para este equipo**, elige los juegos.
3. Copia `typex2_libretro.dll` (Windows), `.so` (Linux) o `.dylib` (macOS) en
   la carpeta `cores` de RetroArch, y `typex2_libretro.info` en su carpeta
   `info`.
4. En RetroArch, Load Core → *Taito - Type X2 (Type X2 recomp)*, y luego Load
   Content → el `game.exe` del juego (`launcher.exe` en KOF '98 UM). El core
   reconoce el juego por él y ejecuta el código de ese juego.

En Linux y Windows el core dibuja con Vulkan cuando el driver de vídeo de RetroArch es `vulkan`
(RetroArch cambia a él por sí solo cuando el cambio de driver está activado) y con OpenGL en
otro caso; la opción del core Renderer elige OpenGL. En macOS usa OpenGL (`glcore`).

Para añadir un juego más adelante, vuelve a exportar el core con él. En
ordenadores el core aún no se ha probado (el desarrollo y las pruebas se hacen
con el core de Android).

## Herramientas de compilación, guardadas dentro del launcher {#build-tools-kept-inside-the-launcher}

El launcher descarga versiones fijadas en su propia carpeta `tools/`, las
comprueba con sus checksums publicados y las elimina con un clic. Después, las
compilaciones se ejecutan solo con esas herramientas y las carpetas base del
sistema operativo en el `PATH`.

| Herramienta | Versión | Para | Origen del checksum |
|---|---|---|---|
| LLVM clang + ld64.lld (macOS arm64) | 23.1.4, recortado | Jugar en este equipo | SHA-256, fijado |
| CMake | 4.5.0 | Exportaciones | SHA-256 de la versión en GitHub |
| Ninja | 1.13.2 | Exportaciones | SHA-256 de la versión en GitHub |
| Android NDK | r30 | Exportaciones para Android | SHA-1 del manifiesto del repositorio del SDK de Google |
| Android platform tools (adb) | 37.0.3 | Enviar exportaciones a un dispositivo | SHA-1 del manifiesto del repositorio del SDK de Google |

Google a veces vuelve a generar un archivo con el mismo nombre (platform-tools
37.0.3 el 2026-11-16). Cuando una descarga de Google no coincide con su valor
fijado, el launcher lee el manifiesto (`repository2-3.xml` en dl.google.com) y
acepta el archivo si coincide con el SHA-1 que figura allí.
`cargo test -- --ignored` en `launcher/src-tauri` comprueba los valores fijados
con el manifiesto en vivo.

El clang descargado no tiene SDK del sistema operativo:
- El código generado se compila con las cabeceras propias de clang más unos
  pequeños sustitutos de `math.h` y `string.h` (`runtime/include/sdkless/`).
- Las funciones de la biblioteca de C se buscan cuando el player carga el
  juego.

Sin descargas, se usan las herramientas ya instaladas (Xcode Command Line
Tools, CMake, Ninja, un NDK encontrado dentro del SDK de Android). En Windows,
un clang del `PATH` solo se usa si compila para MinGW, como se compila
`x2-player`; el clang de Windows del propio LLVM compila para MSVC, así que el
launcher pide la descarga en su lugar.

## Qué contiene una versión {#what-a-release-contains}

La app, `x2recomp`, `x2-player`, las bibliotecas que enlazan esos dos, y el
código fuente del runtime a partir del cual se compilan las exportaciones.
`launcher/scripts/stage-kit.sh` reúne todo esto en `src-tauri/kit`.

Una versión no contiene código ni datos de ningún juego. Todo lo generado a
partir de un juego se queda en la carpeta de datos del launcher, salvo las
exportaciones que haga el usuario.

## Estado {#status}

- **macOS (Apple Silicon):** verificado.
  - Compilación con el clang descargado: KOF '98 UM.
  - Exportación del core de RetroArch para Android con CMake, Ninja y el NDK
    descargados.
- **Linux:** compila en CI; sin probar.
- **Windows:** compila en CI y ejecuta juegos con `x2-player.exe`; de momento,
  el informe de un jugador (BlazBlue: Calamity Trigger,
  [#6](https://github.com/PabloVSouza/typex2-recomp/issues/6)). El core de
  RetroArch para este equipo (`typex2_libretro.dll`) compila (hasta la 0.8.1 su
  exportación fallaba en Windows); aún no lo hemos ejecutado en RetroArch, ni
  con OpenGL ni (desde la versión posterior a la 0.9.1) con Vulkan.
- **Android:** la app se compila en CI con Tauri (`launcher/src-tauri/gen/android`); en el dispositivo oculta Exportar y Herramientas, y la página del juego muestra el paquete en lugar de la compilación.

## Desarrollo {#developing}

```sh
cd launcher && npm install
npm run tauri dev       # uses the checkout's build/recompiler/x2recomp and build/x2-player
npm run dev             # the pages in a browser with mock data (#tools, #export, #game:kof13)
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> tools llvm
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> library "<game dir>"
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> scan "<folder>"
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> export android-retroarch "<game dir>"...
```

Antes de hacer commit: `npm run check` (tipos, ESLint, locales) y
`npm run build`; `cargo clippy` en `src-tauri`. La CI ejecuta las
comprobaciones del front end.

### Convenciones del front end {#front-end-conventions}

ESLint (`eslint.config.js`) impone lo que puede:

- **Un componente por archivo** (`react/no-multi-comp`); el
  `src/components/ui` generado por shadcn está exento.
- **Las importaciones pasan por el alias `@/`** (`src/`), nunca por rutas
  relativas.
- **Cada carpeta tiene un `index.ts`** que exporta su contenido. El código de
  fuera de una carpeta importa la carpeta (`@/components/common`, `@/hooks`,
  `@/lib`); los archivos de dentro importan a sus hermanos por la ruta completa
  (`@/pages/game/ActionRow`).
- **Una carpeta contiene una funcionalidad y sus partes:** `pages/<page>/`
  tiene la página y sus filas y secciones, `components/sidebar` la barra
  lateral y sus elementos, `components/games` el botón Compilar / Jugar y la
  insignia de estado.
- **Estado:** los datos del backend con TanStack Query (`src/hooks`:
  `useAppState`, `useAction` para los comandos, `useEvents` para los eventos
  del backend); el estado del cliente en stores de Zustand (`src/stores`: la
  página mostrada, el progreso de la tarea y los registros); el estado de los
  componentes en `useState`.
- **Todo el texto viene de i18n** (`src/i18n/locales/*.json`, react-i18next).
  `en.json` es la referencia y sus claves están tipadas (`i18next.d.ts`), así
  que una clave que falta es un error de tipos; una traducción que falta
  recurre al inglés. `scripts/check-locales.mjs` comprueba cada locale contra
  ella (claves, `{{values}}` y etiquetas). Los nombres que envía el backend
  (distribuciones, destinos de exportación, herramientas) se traducen por id en
  `src/lib/data/names.ts`; los mensajes de error del backend están en inglés.
- **Los componentes de UI vienen de shadcn** (`npx shadcn@latest add <name>`, y
  luego se exportan desde `src/components/ui/index.ts`).

Idiomas: inglés, español, francés, portugués (Brasil y Portugal), alemán,
japonés, coreano y chino simplificado. Se usa el idioma del sistema salvo que se
elija uno en Acerca de; un idioma nuevo es un archivo en `locales/` más una
línea en `LAUNCHER_LANGUAGES` (`src/i18n/i18n.ts`).
