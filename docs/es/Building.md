<!-- translated from docs/Building.md at 4f5b983 -->

# Compilar desde el código fuente

> **Traducción a fecha de 2026-12-18.** Puede que esta página no esté al día: la [página en inglés](../Building.md) es la referencia más precisa y actual. <!-- i18n-notice -->

La mayoría de los jugadores no lo necesitan: el [launcher](Launcher.md) lo compila todo
a partir de una versión publicada. Esta página es para desarrollo: el recompilador,
el runtime y los juegos compilados desde una copia del repositorio.

## Escritorio (macOS, Linux, Windows) {#desktop-macos-linux-windows}

El recompilador y sus herramientas son Rust: instálalo antes con [rustup](https://rustup.rs)
(stable), en cualquier sistema. CMake ejecuta cargo para ellos, así que `cmake --build`
lo compila todo como antes; `cargo build --release` en la raíz del checkout
compila solo los programas en Rust (en `target/`).

macOS:

```sh
brew install sdl3 ffmpeg ninja pkg-config     # unicorn too, for tools/lifttest
cmake -S . -B build -G Ninja
cmake --build build --target x2recomp
build/recompiler/x2recomp "<game dir>/game.exe" games/kof12/gen
cmake -S . -B build && cmake --build build
```

Linux (Ubuntu 24.04; otras distribuciones necesitan los mismos paquetes): consulta el
job `linux` de [`.github/workflows/ci.yml`](../../.github/workflows/ci.yml) para
la lista de paquetes. SDL3 se compila a partir de la versión fijada cuando el
sistema no lo tiene.

Windows: el entorno CLANG64 de MSYS2 con los paquetes enumerados en el job
`windows` del mismo archivo, y la toolchain MSVC de rustup (CMake encuentra
`cargo` en `%USERPROFILE%\.cargo\bin`). La versión para Windows compila en la CI, pero todavía
no ha ejecutado ningún juego.

Los juegos se recompilan en `games/<id>/gen`: `kof12`, `kof13`, `kof13cl` (XIII
Climax), `kof98um`, `kofmira`, `ssf4ae`, `bbcs`, `bbct` (BlazBlue Continuum
Shift / Calamity Trigger). KOF '98 UM arranca desde `launcher.exe`: pásale
ese archivo a x2recomp; el runtime encuentra cualquiera de los dos nombres. El código
generado nunca se sube a git (es el código del juego).

La compilación genera `build/x2-<game>` por cada `games/<game>/gen`, el core de
RetroArch `build/typex2_libretro.dylib` / `.so` (`-DX2_LIBRETRO=OFF` /
`-DX2_STANDALONE=OFF` para omitir uno u otro) y `build/x2-player`, el anfitrión
del launcher (`x2-player <game dir> --game-lib <library>`). `-DX2_GAMES_DIR=<folder>`
toma el código generado de una carpeta distinta de `games/`.
`-DX2_GEN_LTO=ON` compila el código generado con ThinLTO (la opción por defecto en
Android, donde ahorra un 10-30 % del tiempo del hilo del juego). El enlazado LTO de cada juego
ocupa todos los núcleos y varios GB, así que los enlazados se hacen de uno en uno.

La música de Chaos Breaker es MIDI: su compilación incorpora un SoundFont General MIDI
(GeneralUser GS, 32 MB), que CMake descarga una vez en `build/soundfont`
y comprueba con su SHA-256. `-DX2_SOUNDFONT_FILE=<GeneralUser-GS.sf2>`
usa en su lugar una copia local (compilaciones sin conexión).

Renderizadores: Metal en macOS, Vulkan en Linux y Windows (con OpenGL como
alternativa); `X2_RENDERER=gl` elige OpenGL en cualquier plataforma. El core de RetroArch
dibuja con Vulkan cuando el driver de vídeo de RetroArch es `vulkan` (Android, Linux, Windows;
toma las funciones de Vulkan de RetroArch y no enlaza ninguna biblioteca de Vulkan,
`-DX2_CORE_VULKAN=OFF` lo deja fuera) y, si no, con OpenGL; en macOS solo con OpenGL.

## Ejecución {#running}

```sh
build/x2-kof12 "<KOF XII folder>"     # -f fullscreen, -v / -vv / -vvv logs
build/tools/retro_host build/typex2_libretro.dylib "<game folder>"   # the core, without RetroArch
```

Teclas, mandos y distribuciones de botones: [Controles](Controls.md). Switches de entorno
para registros, capturas y experimentos: [Depuración](Debugging.md#switches).

El core de RetroArch para escritorio: cópialo junto con
[`tools/libretro/typex2_libretro.info`](../../tools/libretro/typex2_libretro.info)
en la carpeta de cores de RetroArch.

## Android {#android}

[Android y RetroArch](Android-and-RetroArch.md#building): el NDK y las build-tools
del SDK, sin Gradle; un APK para todos los juegos, más el core de RetroArch.

## Herramientas (`tools/`) {#tools-tools}

- `arc`: desempaqueta `gamediskimg.arc`.
- `kofarc`: lista y extrae el `media.kof` de KOF XIII, descifrando las entradas TXAC
  con la clave `TypeXmulti/txac` del juego.
- `lifttest`: prueba diferencial del lifter contra Unicorn (instalado con
  pkg-config). Genera sus pruebas a partir de un juego y luego compílalo y ejecútalo:
  `build/recompiler/x2recomp <game.exe> build/lifttest/tests.c`,
  `cmake -S . -B build && cmake --build build --target lifttest`,
  `build/tools/lifttest <game.exe> [trials] [filter]`.
- `fxdump`: lista los efectos D3DX compilados de un archivo (p. ej. un `game.exe`).
- `shadertest`: traduce sin conexión una carpeta de shaders volcados
  ([Depuración](Debugging.md#switches), `X2_SHADER_DUMP`).
- `retro_host`: un frontend libretro mínimo para probar el core;
  `--next <game folder>` (repetible) cierra y vuelve a abrir el core entre juegos como
  hace RetroArch, para probar el cambio de juego; `--reset N,M` llama a Restart en
  esos frames; `--state s600,l900` guarda y carga un estado; `--option K=V` /
  `--option-at N:K=V` cambian una opción del core como hace el menú; `--touch
  F1-F2:x,y` mantiene un toque (en fracciones de la imagen) entre esos frames.
- `android/` (empaquetado del APK, compilación cruzada de FFmpeg), `es-de/` (archivos de sistema
  de ES-DE), `libretro/` (el archivo info del core), `version.sh`, `lint.sh`.

El launcher: [Launcher → Desarrollo](Launcher.md#developing). Una app como la de
las versiones publicadas, con su kit: `launcher/scripts/stage-kit.sh && cd launcher && npx tauri
build --config src-tauri/tauri.release.conf.json`.

## Contribuir {#contributing}

Los cambios son bienvenidos: [Contribuir](Contributing.md) explica cómo enviarlos, qué necesita un pull request antes de abrirse y por qué es mejor que mantener un fork.

Agentes y personas: leed [`CLAUDE.md`](../../CLAUDE.md) (también `AGENTS.md`) para
conocer las reglas del proyecto. El estilo es `.clang-format` solo en las líneas nuevas y modificadas
(`tools/lint.sh format`, `tools/lint.sh fix`); las comprobaciones que buscan errores son
`.clang-tidy` (`tools/lint.sh tidy` tras configurar `build/`); los editores siguen
`.editorconfig`. La CI compila Linux, macOS y Windows para cada tag de versión (o a mano: Actions → CI → Run workflow).

## Versiones y publicaciones {#versions-and-releases}

`tools/version.sh` mantiene una única versión en todos los archivos que la contienen (la CI
comprueba que coinciden). Una publicación: `tools/version.sh set X.Y.Z`, una sección con fecha en
[`CHANGELOG.md`](../../CHANGELOG.md), un commit y luego `git tag vX.Y.Z` y push del
tag. [`.github/workflows/release.yml`](../../.github/workflows/release.yml) comprueba
el tag frente a la versión, compila el launcher para macOS, Linux y Windows
y publica la versión con la sección del changelog como notas.
Los tags `vX.Y.Z-rc.N` crean versiones preliminares. Después `tools/discord_release.sh` la publica en
el canal #releases del servidor de Discord (el secreto `DISCORD_RELEASES_WEBHOOK`):
el resumen, What's new (una viñeta por cada párrafo o lista `**Label:**`) y Known
issues de la misma sección. `DRY_RUN=1 tools/discord_release.sh vX.Y.Z` muestra
la publicación; `gh workflow run discord-release.yml -f tag=vX.Y.Z` la vuelve a publicar.
