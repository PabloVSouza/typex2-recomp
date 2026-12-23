<!-- translated from docs/Game-KOF-XIII.md at 733af81 -->

# The King of Fighters XIII

> **Traducción a fecha de 2026-12-23.** Puede que esta página no esté al día: la [página en inglés](../Game-KOF-XIII.md) es la referencia más precisa y actual. <!-- i18n-notice -->

![The King of Fighters XIII, ejecutándose en typex2-recomp](../images/kof13.jpg)

| | |
|---|---|
| Placa | Type X2 (2010, SNK Playmore) |
| id en `games/` | `kof13` |
| Estado | **Jugable** en macOS, en la app de Android y en RetroArch en Android |
| Ejecutable | `game.exe` (carpetas de datos desempaquetadas: `bg/`, `fighter/`, `ui/`, ...) |
| SHA-256 probado | `48bd1c15976c65cdf059d0fe409af616ac5b443c855e8bf8c84382638ffe6007` (`game.exe`); ver [ejecutables probados](Game-Status.md#tested-executables) |
| Resoluciones | 1280×768 |

## Controles {#controls}

El mismo panel que [KOF XII](Game-KOF-XII.md): A B C D en SHOT1, SHOT4, SHOT2 y
SHOT5 de la recreativa (comprobado en la selección de orden de XIII).

## Qué necesitó {#what-it-needed}

- `inflate_fast` de zlib nativo, compartido con XII y Climax.
- Texto GDI, dibujado con CoreText en macOS y stb_truetype en Android. El
  backend de stb_truetype busca una fuente CJK para el texto en japonés.
- Inglés por defecto: el recompilador cambia el valor de fábrica de los ajustes
  del propietario (`0x43faf0`) de japonés a inglés. Un idioma elegido en el menú
  de test (SYSTEM SETTINGS → LANGUAGE) se guarda y sigue teniendo prioridad; una
  copia que ya guardó japonés lo mantiene hasta que se cambie allí.

## Problemas conocidos {#known-issues}

- Ninguno conocido.
