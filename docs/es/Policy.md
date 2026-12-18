<!-- translated from docs/Policy.md at 94cebc6 -->

# Política del proyecto: nada de piratería

> **Traducción a fecha de 2026-12-17.** Puede que esta página no esté al día: la [página en inglés](../Policy.md) es la referencia más precisa y actual. <!-- i18n-notice -->

typex2-recomp existe para que la gente pueda jugar a los juegos arcade que
posee en los dispositivos que tiene. Esta página expone las reglas que sigue el
proyecto y lo que pide a quien construya a partir de él. El código tiene la
licencia [GPL-3.0-or-later](../../LICENSE); esta política no cambia esa
licencia. Dice cómo actúa el propio proyecto, y cómo trata su nombre y su logo,
que la licencia no cubre.

## Lo que el proyecto hace y lo que no {#what-the-project-does-and-doesnt-do}

- **Trae tus propios juegos.** El proyecto no contiene código de juegos,
  recursos, ROMs, archivos de BIOS ni código de juegos recompilado, y nunca lo
  contendrá. Cada juego se recompila en el ordenador del propio jugador a
  partir de su propia copia.
- **Ninguna ayuda para conseguir juegos.** En los issues, las discusiones y el
  servidor de Discord no se comparten, piden ni enlazan archivos de juegos,
  volcados ni sitios de descarga. Esas publicaciones se eliminan, y los
  informes de fallos de copias que no son del propio jugador no se atienden.
- **Claves de descifrado.** Los datos de Persona 4 Arena están cifrados con una
  clave que los volcados del juego no suelen traer. El launcher la descarga de
  la fuente pública de OpenParrot y la escribe en la propia carpeta del juego
  del jugador, para su propia copia. El proyecto nunca guarda claves;
  [Claves de descifrado](Launcher.md#decryption-keys) tiene los detalles.

## Usar el código {#using-the-code}

La GPL permite a cualquiera usar, estudiar, modificar y compartir el código.
Cuando lo distribuyes, modificado o no, la GPL exige:

- el código fuente completo de todo el programa que distribuyes, bajo
  GPL-3.0-or-later. Un launcher, cliente o app cerrado que incluya, enlace o
  empaquete este código también debe publicar su propio código fuente;
- conservar los avisos de licencia y de copyright, e indicar los cambios que
  hayas hecho.

## El nombre y el logo {#the-name-and-logo}

La licencia no concede ningún derecho sobre los nombres del proyecto
(**typex2-recomp**, **Type X Recomp**, **Type X2**, como nombre de este
proyecto) ni sobre su logo, tal como permite la sección 7(e) de la GPL-3.0. El
proyecto pide:

- **Las referencias factuales son bienvenidas:** "basado en typex2-recomp",
  "usa el runtime de typex2-recomp", un enlace al proyecto.
- **Las versiones modificadas que distribuyas** usan un nombre y un logo
  propios, y no se presentan como oficiales ni respaldadas por el proyecto.
- **Nunca junto a archivos de juegos.** Los nombres y el logo no pueden ser
  usados por, ni para promocionar, ningún producto, servicio o plataforma que
  distribuya, descargue o enlace archivos de juegos, ROMs, archivos de BIOS o
  claves de descifrado de juegos que sus usuarios no poseen.

## Plataformas que distribuyen juegos {#platforms-that-distribute-games}

El proyecto no coopera con plataformas que reparten juegos, ni las respalda ni
les da soporte, sean cuales sean sus planes de futuro, y no las ayuda a
integrar su código. Los problemas con una compilación obtenida de una de esas
plataformas no se atienden.

## Denunciar una infracción {#reporting-a-violation}

Abre un [issue](https://github.com/PabloVSouza/typex2-recomp/issues) o escribe
en el [servidor de Discord](https://discord.gg/bEQYMsEe9A) cuando el código del
proyecto se distribuya sin su código fuente, o su nombre o su logo se usen en
contra de esta política. El mantenedor pide primero a los responsables que la
cumplan; si no lo hacen, el proyecto envía avisos de retirada de las copias de
su código distribuidas en contra de la licencia.
