<!-- translated from docs/Porting-a-Game.md at 4f5b983 -->

# Portar un juego

> **Traducción a fecha de 2026-12-18.** Puede que esta página no esté al día: la [página en inglés](../Porting-a-Game.md) es la referencia más precisa y actual. <!-- i18n-notice -->

Esto es lo que hizo falta, paso a paso, para portar los seis juegos
compatibles. Ten presentes las [reglas del proyecto](../../CLAUDE.md): solo los lenguajes del proyecto (C, Rust, TypeScript, shell),
nada con copyright en git y nunca escribir en la carpeta del juego.

## 1. Recompilar {#1-recompile}

```sh
cmake --build build --target x2recomp
build/recompiler/x2recomp "<game dir>/game.exe" games/<id>/gen
```

- **Revisa `report.txt`.** Enumera las instrucciones no soportadas. `outsb` /
  `insd` / `aas` provienen de datos leídos por error como código y son inofensivas.
- **No encadenes `x2recomp` con `head`.** SIGPIPE lo detiene a medias, y
  `funcs.h` y `table.c` dejan de coincidir.

## 2. Compilar {#2-build}

1. Añade la etiqueta del juego en la cadena `if(game STREQUAL ...)` de
   `runtime/CMakeLists.txt`.
2. Configura y compila:

```sh
cmake -S . -B build && cmake --build build --target x2-<id>
```

## 3. Ejecutar sin pantalla y completar las importaciones {#3-run-headless-and-fill-in-imports}

```sh
cd "<game dir>"
SDL_AUDIO_DRIVER=dummy X2_NOPRESENT=1 X2_SHOT=300,600 X2_SHOT_PATH=$TMPDIR/s.png \
    /path/to/build/x2-<id> . -vv
```

- **Importaciones que faltan.** `-vv` las enumera ("unimplemented import DLL!Name").
  La primera llamada a una de ellas detiene el juego e indica quién la llama.
  Impleméntala en la tabla correspondiente de `runtime/src/hle/*.c`.
- **Nuevas versiones de DLL.** Una nueva versión de una DLL (`d3dx9_31.dll`, ...) es un
  alias en `hle_modules[]` (`loader.c`) y en `fake_modules[]`
  (`hle/k32_misc.c`).
- **Sigue el código del juego.** Antes de adivinar un protocolo, lee lo que
  hace el juego. El desensamblado de `game.exe` y el C generado, uno al lado del
  otro, responden a la mayoría de las preguntas.

## 4. Controles {#4-inputs}

- **Encuentra la distribución de botones.** Abre el INPUT TEST del menú de test
  del juego. `X2_INPUT=900:t,910:-,...` automatiza el interruptor de test y los botones.
- **Si la placa de E/S nunca arranca**, mira cómo la abre el juego. BlazBlue
  CT habla con un controlador de placa de E/S antes de JVS, y su hilo de E/S
  se suspende a sí mismo cada frame.
- **Añade una distribución de mando por defecto** en `padmap.c` si el panel no
  es como el de KOF. Documenta la línea `X2_PAD` para sticks de 8 botones.

## 5. Android {#5-android}

1. Añade el juego a `X2_GAMES` y compila el core:
   `cmake --build build-android --target typex2_libretro`. Un simple
   `cmake --build build-android` **no** recompila el core.
2. Copia el juego en `ROMs/arcade/<Game>.x2/`.
3. Mide con `X2_PACELOG` y `X2_PROF`. Consulta
   [Android y RetroArch](Android-and-RetroArch.md).

## 6. Comprobación de regresiones y documentación {#6-regression-check-and-docs}

- **Cambios en el recompilador.** Tras cualquier cambio en el recompilador, regenera
  el `gen/` de todos los juegos.
- **Comprueba los demás juegos.** Al menos su modo attract. Usa capturas
  idénticas píxel a píxel de una pantalla determinista (título, selección de
  personaje) cuando un cambio no deba alterar la salida.
- **Actualiza la documentación:**
  - la página del juego y el [Estado de los juegos](Game-Status.md);
  - la tabla de juegos del README, y [Depuración](Debugging.md#switches) para los nuevos switches;
  - `CLAUDE.md` (tabla de juegos).
- **Haz commit y push.**
