<!-- translated from docs/Game-KOF-XIII-Climax.md at 733af81 -->

# The King of Fighters XIII Climax

> **Traducción a fecha de 2026-12-23.** Puede que esta página no esté al día: la [página en inglés](../Game-KOF-XIII-Climax.md) es la referencia más precisa y actual. <!-- i18n-notice -->

![The King of Fighters XIII Climax, ejecutándose en typex2-recomp](../images/kof13cl.jpg)

| | |
|---|---|
| Placa | Type X2 (2012, SNK Playmore) |
| id en `games/` | `kof13cl` |
| Estado | **Jugable** en macOS, en la app de Android y en RetroArch en Android |
| Ejecutable | `game.exe` (datos en `media.kof`, claves en `TypeXmulti/`) |
| SHA-256 probado | `410566560f6cd9ceb1c8cb6e6e5d57a0e26c785694c6884e69ca9be51e98fbb5` (`game.exe`); ver [ejecutables probados](Game-Status.md#tested-executables) |
| Resoluciones | 640×480 (la imagen 16:9 entre bandas) |

## Controles {#controls}

El mismo panel que [KOF XII](Game-KOF-XII.md).

## Qué necesitó {#what-it-needed}

- **Flags entre llamadas.** Las funciones auxiliares de matemáticas x87 de la
  CRT de MSVC, como `sin`, devuelven resultados en EFLAGS que el llamador
  comprueba. El recompilador guarda los flags en variables locales de C, así
  que `sin()` devolvía basura. Eso rompía la textura de quemado y hacía
  parpadear elementos de los escenarios. `Lifter::analyze_flag_exports` ahora
  saca los flags de esas funciones.
- **16:9 dentro de 4:3.** Climax compone una escena de 1280×720 en un
  backbuffer de 640×480. El backbuffer se renderiza a 2× (`X2_BB_SCALE`) y los
  dos front ends recortan la franja 16:9, así que la pantalla recibe una imagen
  real de 1280×720.
- **Nativas.** `inflate_fast` de zlib, más un bucle de relleno de bytes sin
  optimizar que dominaba la carga en Android.
- **Optimización en tiempo de enlazado.** El juego se compiló sin optimizar:
  sus rutas críticas llaman a getters de una línea, y cada llamada suponía
  guardar y recargar todos los registros. ThinLTO los inlinea entre los
  archivos generados. En la Galaxy Tab A11, los escenarios pesados pasaron de
  16.5-18 ms por frame (unos 50 fps) a 11-13 ms, así que todos los escenarios
  probados mantienen 60.
- **Herramienta de archivos.** `tools/kofarc` lista y extrae `media.kof`,
  descifrando las entradas TXAC con la clave de `TypeXmulti/txac`.

## Problemas conocidos {#known-issues}

Ninguno abierto.
