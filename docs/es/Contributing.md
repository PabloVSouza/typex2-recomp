<!-- translated from docs/Contributing.md at 4f5b983 -->

# Contribuir

> **Traducción a fecha de 2026-12-18.** Puede que esta página no esté al día: la [página en inglés](../Contributing.md) es la referencia más precisa y actual. <!-- i18n-notice -->

Gracias por querer mejorar typex2-recomp. Si cambiaste algo para ti (una
disposición de botones, una corrección para tu dispositivo, una traducción, un
juego nuevo), envíalo aquí como pull request.

## Por qué enviarlo aquí en lugar de mantener un fork {#why-send-it-upstream-instead-of-keeping-a-fork}

- **Los jugadores lo reciben.** La mayoría juega con el launcher oficial, la
  app de Android y el core de RetroArch, todos compilados desde este
  repositorio. Un cambio que solo vive en un fork llega solo a quienes compilan
  ese fork.
- **Dejas de mantenerlo tú solo.** `main` avanza rápido (a menudo varios
  commits al día). Un fork se queda atrás en días y hay que rehacer el rebase a
  mano. Una vez integrado, tu cambio se mantiene funcionando en cada
  refactorización posterior.
- **Se prueba en hardware real.** Los cambios se comprueban en el Mac y la
  tableta Android del mantenedor, con el reproductor independiente y RetroArch,
  en los juegos a los que puedan afectar.
- **Recibes el crédito.** Tus commits conservan tu nombre en el historial, y las
  notas de la versión te agradecen lo que añadiste.

## Qué es bienvenido {#whats-welcome}

Todo lo que ayude a los jugadores, por ejemplo:

- correcciones de errores, y correcciones para un dispositivo o sistema que el
  mantenedor no tiene;
- controles: una disposición para stick o mando, el mapa de botones de un
  juego, las teclas por defecto;
- un juego que todavía no funciona ([Portar un juego](Porting-a-Game.md));
- trabajo de rendimiento, con mediciones;
- traducciones del launcher (`launcher/src/i18n/locales/`) o de la
  documentación (`docs/<lang>/`), y correcciones de ambas;
- documentación: cualquier cosa que tuviste que averiguar y que la
  documentación no decía.

**Para cambios grandes, pregunta antes** en un
[issue](https://github.com/PabloVSouza/typex2-recomp/issues) o en
[Discord](https://discord.gg/bEQYMsEe9A). Lo que necesitas puede existir ya como
ajuste (las disposiciones de botones, por ejemplo, se configuran por juego con
`X2_PAD`, `X2_KEYS` y la página Mandos del launcher: [Controles](Controls.md)),
o puede haber una forma de hacerlo que sirva para todos los juegos y
plataformas. Una conversación corta antes te ahorra reescribirlo después.

## Cómo {#how}

1. Haz un fork y crea una rama desde un `main` actualizado.
2. Compílalo y ejecútalo: [Compilar desde el código fuente](Building.md). Los
   juegos son tuyos; nada de ellos entra en el repositorio.
3. Prueba lo que cambiaste, y di en el pull request qué probaste y dónde
   (juego, plataforma, reproductor independiente o RetroArch).
4. Abre el pull request cuando esté terminado: funcionando, probado y
   cumpliendo las reglas de abajo. El trabajo sin terminar va en un issue o en
   Discord hasta que esté listo.

El trabajo hecho con ayuda de IA está bien. [`CLAUDE.md`](../../CLAUDE.md)
(también `AGENTS.md`) contiene las reglas de trabajo del proyecto y está escrito
para que los agentes de programación también puedan seguirlas.

## Las pocas reglas estrictas {#the-few-hard-rules}

Vienen de [`CLAUDE.md`](../../CLAUDE.md); un pull request que incumpla una no se
integra.

- **Nada con copyright de los juegos**, nunca: ni ejecutables, recursos,
  volcados, código generado (`games/*/gen/`) ni claves de descifrado. Las
  capturas de un juego en marcha sí se permiten en la documentación.
- **Quédate en los lenguajes del proyecto**: C para el runtime, Rust para el
  recompilador, sus herramientas y el back end del launcher, TypeScript para el
  front end del launcher, shell para scripts. Pregunta antes de traer otro
  lenguaje, scripts incluidos.
- **Los tres renderizadores siguen iguales.** Una función o corrección de
  renderizado va a Metal, Vulkan y OpenGL / GLES a la vez, en el mismo pull
  request.
- **Las dependencias nuevas deben ser compatibles con la GPL** y llevan una fila
  en [`THIRD-PARTY.md`](../../THIRD-PARTY.md).
- **Estilo:** `.clang-format` solo en las líneas que añades o cambias
  (`tools/lint.sh fix`); no reformatees código que no tocaste. En el launcher,
  `npm run check` debe pasar.
- **Documentación y changelog:** un cambio que los jugadores notarán lleva una
  línea en la sección superior de [`CHANGELOG.md`](../../CHANGELOG.md) y una
  actualización de las páginas de `docs/` a las que afecta. Basta con la página
  en inglés: las traducciones pueden venir después.

## Licencia {#license}

El proyecto es GPL-3.0-or-later ([`LICENSE`](../../LICENSE)). Al enviar un pull
request aceptas que tu contribución se publique bajo la misma licencia. No hay
ningún acuerdo de contribución que firmar.
