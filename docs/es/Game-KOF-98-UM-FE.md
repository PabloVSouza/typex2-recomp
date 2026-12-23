<!-- translated from docs/Game-KOF-98-UM-FE.md at 733af81 -->

# The King of Fighters '98 Ultimate Match Final Edition

> **Traducción a fecha de 2026-12-23.** Puede que esta página no esté al día: la [página en inglés](../Game-KOF-98-UM-FE.md) es la referencia más precisa y actual. <!-- i18n-notice -->

![The King of Fighters '98 Ultimate Match Final Edition, ejecutándose en typex2-recomp](../images/kof98umfe.jpg)

| | |
|---|---|
| Placa | Type X2, NESiCAxLive (SNK Playmore, 2011; esta versión: 1.10, 2011/11/25) |
| id en `games/` | `kof98umfe` |
| Estado | **Jugable** en macOS y en la app de Android: modo attract, moneda / start, el aviso de NESiCA, How to Play, selección de modo, de miembros y de orden, combates, el menú de test. Los combates van a 60 fps en la tablet de pruebas (unos 3 ms de trabajo del juego por frame); RetroArch aún no se ha probado. |
| Ejecutable | `game.exe` (funcionan los volcados en formato TeknoParrot: los archivos adicionales de la carpeta se ignoran) |
| SHA-256 probado | `61948abaaabb1b4dba9fa443936978e053fef15b741d917f287fea0cb38190ca` (`game.exe`); ver [ejecutables probados](Game-Status.md#tested-executables) |
| Resoluciones | 640×480 |

## Controles {#controls}

El INPUT SETTING del menú de test pone el puñetazo débil / fuerte en los
botones A y B de la recreativa y la patada débil / fuerte en D y E (el INPUT
TEST muestra A-F en SHOT1-6): la disposición de KOF XII (SHOT1 SHOT2 sobre SHOT4
SHOT5), así que los mandos reciben la disposición de KOF y las letras a-d de
`X2_PAD` funcionan como en los demás juegos de KOF. El menú de test se abre con
el interruptor de test (F2, o mantén pulsado Select). [Controles](Controls.md).

## Qué necesitó {#what-it-needed}

Casi nada nuevo: el juego está construido como KOF 2002 UM y usa las mismas
piezas.

- **E/S.** Los controles vienen de la placa FAST I/O de Taito
  (`iDmacDrv32.dll`, como Goketsuji y KOF 2002 UM); el dispositivo JVS en COM2
  es el lector de tarjetas NESiCA (sin tarjeta). La pipe del cliente NESiCAxLive
  es la de KOF 2002 UM (`hle/nesys.c`).
- **Shift-JIS.** El aviso de NESiCA y el menú de test son texto japonés dibujado
  con `GetGlyphOutlineA`: el juego funciona con la página de códigos 932, como
  los demás juegos NESiCAxLive.
- **Archivos BMP en D3DX.** Las pantallas de logos son BMP de 24 bits cargados
  con `D3DXCreateTextureFromFileExA`, que solo leía DDS y PNG. El juego añade
  cada textura cargada a una lista sin comprobar el resultado, así que una carga
  fallida dejaba allí un puntero obsoleto (una textura de paleta), liberado dos
  veces cuando el modo attract vuelve a empezar: un cuelgue tras unos dos
  minutos. D3DX ahora lee BMP sin comprimir (8, 24 y 32 bits). KOF 2002 UM carga
  los mismos archivos y tenía el mismo cuelgue.

## Problemas conocidos {#known-issues}

- En la selección de miembros, las pulsaciones automatizadas de menos de unos
  10 frames no se detectaban (las más largas funcionan).
