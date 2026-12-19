<!-- translated from docs/Controls.md at 924783b -->

# Controles

> **Traducción a fecha de 2026-12-19.** Puede que esta página no esté al día: la [página en inglés](../Controls.md) es la referencia más precisa y actual. <!-- i18n-notice -->

## Teclado (app independiente) {#keyboard-standalone-app}

Dos jugadores en un mismo teclado. Las teclas de cada jugador funcionan como un
mando: las ocho teclas de botones son los botones frontales y laterales de un
mando, así que pulsan lo que diga la distribución de mando del juego (abajo, o
tu propia distribución en el launcher), y todos los juegos reciben sus botones.

| Teclas | Jugador 1 | Jugador 2 |
|---|---|---|
| mover | W A S D | flechas |
| botones, fila superior (mando X Y R1 L1) | U I O P | teclado numérico 7 8 9 − |
| botones, fila inferior (mando A B R2 L2) | J K L ; | teclado numérico 4 5 6 + |
| start / moneda | 1 / 5 | 2 / 6 |

En KOF eso pone A C (A+B) (A+C) sobre B D (C+D) (B+D); en SSF4, LP MP HP sobre
LK MK HK. La página del juego en el launcher cambia las teclas (Controles,
pestaña Teclado: haz clic en una tecla y pulsa la nueva), que se guardan como
`X2_KEYS` (consulta [Depuración](Debugging.md#switches)).

| Teclas | |
|---|---|
| F2 / F1 | test / servicio |
| F5 / F7 | guardar estado / cargar estado (una ranura; consulta [Estados guardados](Save-States.md)) |
| F9 | captura: registra cada dibujo del siguiente frame |
| F10 | indicador de FPS |
| F11 / F12 / Esc | pantalla completa / captura de pantalla / salir |

## Mandos {#pads}

- **Jugadores.** Los mandos se asignan a los jugadores 1-2.
- **Select / Back** (salvo que `X2_PAD` lo asigne a otra cosa; consulta [Recreativas y encoders arcade](#cabinets-and-arcade-encoders)):
  - Pulsado: moneda.
  - Mantenido 2 s: menú de test (cada juego confirma sus opciones con su propio botón: KOF Maximum Impact Regulation A, C en las subpáginas; consulta las páginas de los juegos).
  - Con Start (app independiente): salir.
- **L3 / R3** quedan libres para los atajos del frontend.
- **Táctil.** En pantallas táctiles sin mando aparece un mando en pantalla con
  los botones del juego, puños sobre patadas: KOF A C sobre B D (puño débil y
  fuerte sobre patada débil y fuerte), SSF4 LP MP HP sobre LK MK HK, BlazBlue
  A B C sobre D, Samurai Shodown EoD A B C sobre R. En horizontal se superpone a
  la imagen; en vertical, la imagen sube arriba y el stick y los botones quedan
  debajo.
  La distribución Neo Geo pone A B C D en fila; una personalizada asigna a cada
  uno de los ocho botones (dos filas de cuatro) un botón o una combinación (en
  los ajustes del juego en el launcher, las opciones del core de RetroArch, o
  `X2_TOUCH_BUTTONS`). COIN y START están abajo, en el centro.

### Distribuciones por defecto {#default-layouts}

Cada juego empieza con el mando de su versión de consola (cuando la hay), así
que se juega como en PS3 o Xbox 360.

| Juego | Distribución |
|---|---|
| KOF XII / XIII / XIII Climax / '98 UM / '98 UM FE / 2002 UM / Maximum Impact RA | El mando de Xbox 360 y PS3 de KOF XII / XIII, igual en todos los KOF: A (puño débil) en Square / X, C (puño fuerte) en Triangle / Y, B (patada débil) en Cross / A, D (patada fuerte) en Circle / B. L1 = A+C, L2 = B+D, R1 = A+B (esquiva), R2 = C+D (blowback). |
| SSF4 AE | LP MP HP en Y X R1, LK MK HK en B A R2. L1 = tres puños, L2 = tres patadas. |
| BlazBlue CS / CT, Chaos Breaker | El mando de PS3 de BlazBlue CS: A en Square / X, B en Triangle / Y, C en Circle / B, D en Cross / A. R1 = B+C (agarre), R2 = A+B (barrier), L1 = A+B+C, L2 = A+B+C+D. |
| Persona 4 Arena | Su mando de PS3 / Xbox 360: A (ataque débil) en Square / X, B (ataque fuerte) en Cross / A, C (Persona débil) en Triangle / Y, D (Persona fuerte) en Circle / B. Gatillos y botones laterales como en BlazBlue. |
| Samurai Shodown EoD | Como BlazBlue, con R en lugar de D: A B C en Square Triangle Circle, R en Cross. R1 = B+C, R2 = A+B, L1 = A+B+C, L2 = A+B+C+R. |
| Gouketsuji Ichizoku Matsuri | Como KOF, con LP LK HP HK para A B C D: LP en Square / X, HP en Triangle / Y, LK en Cross / A, HK en Circle / B. L1 = LP+HP, L2 = LK+HK, R1 = LP+LK, R2 = HP+HK. |

### `X2_PAD` {#x2_pad}

`X2_PAD=<pad button>=<cabinet buttons>,...` cambia la distribución. Va en el
entorno o en el `x2.env` de la carpeta del juego. En Android, la pantalla de
ajustes de la app (ábrela desde la pantalla de inicio) escribe por ti los
preajustes de abajo.
- **Botones del mando:** `south east west north l1 r1 l2 r2 l3 r3`, y `back start misc p1-p4`; `b0`-`b31` en un mando sin distribución conocida (consulta [Recreativas y encoders arcade](#cabinets-and-arcade-encoders)).
- **Botones de la recreativa:**

| Valor | Significado |
|---|---|
| `a`-`f` | A-D de KOF, más E F en los dos botones libres del panel (SHOT3 y SHOT6; KOF 2002 UM: SHOT5, SHOT6) |
| `1`-`6` | SHOT1-6 de la recreativa |
| `t` / `v` | test / servicio |
| `k` / `s` | moneda (mantenido: menú de test) / Start |
| `-` | nada |

Varios valores juntos hacen que un botón pulse varios a la vez (`r2=123`). En
KOF, `e` y `f` envían los dos botones libres del panel, para quien quiera los
seis en el mando, p. ej. E en L1 y F en R1 en lugar de los A+C y A+B por
defecto:

```
X2_PAD=west=a,south=b,north=c,east=d,l1=e,l2=bd,r1=f,r2=cd
```

Sticks de 8 botones cuyas filas son L1 Y X R1 / L2 B A R2:

```
# SSF4 AE
X2_PAD=l1=123,west=1,north=2,r1=3,l2=456,south=4,east=5,r2=6
# BlazBlue CS / CT, Chaos Breaker, Persona 4 Arena, Samurai Shodown EoD (R in place of D)
X2_PAD=l1=1,west=2,north=3,r1=123,l2=4,south=23,east=12,r2=1234
# KOF (A C over B D)
X2_PAD=l1=a,west=c,north=cd,r1=bcd,l2=b,south=d,east=ab,r2=abc
# Gouketsuji Ichizoku Matsuri (punches over kicks; north HP+HK, east LP+LK, R1 LK+HP+HK, R2 LP+LK+HP)
X2_PAD=l1=1,west=2,north=25,r1=245,l2=4,south=5,east=14,r2=124
```

`X2_PAD2` da al jugador 2 (el segundo mando, y las teclas del jugador 2 en el
teclado) una distribución propia, con la misma sintaxis; sin él, el jugador 2
usa `X2_PAD`.

**Ajustes → Mandos del launcher** configura los controles una sola vez para
todos los juegos: el mando de cada jugador (uno de los conectados, por su
nombre, o el teclado: `X2_PLAYER1` / `X2_PLAYER2`), los nombres de sus
botones, la distribución (un mando con la del juego por defecto, o un stick
arcade: 4 en fila, 3 + 3, 4 + 4, 4 + 4 con LB / LT primero), los botones por
tipo de juego (KOF y otros, Street Fighter IV, BlazBlue y otros; el jugador 2
igual que el jugador 1 o con los suyos propios) y las teclas de ambos
jugadores, dibujadas en un teclado con el color de cada jugador. Todos los
juegos lo siguen salvo que *Personalizar para este juego* esté activado en la
página del juego, que parte de estos ajustes; Ajustes → Mandos lista esos
juegos y puede hacer que vuelvan a seguirlo. El launcher escribe el resultado
en el `x2.env` de cada juego (marcado como procedente de los ajustes de
mandos), así que ES-DE, RetroArch y `x2-player` iniciado por su cuenta también
lo reciben.

La página del juego en el launcher edita la distribución sin escribirla: elige
un preajuste, haz clic en un botón del mando dibujado y elige qué hace, o pulsa
Asignar junto a una acción y luego el botón del mando para ella. El dibujo usa
los nombres de los botones de tu mando (Xbox o PlayStation, detectados en cuanto
pulsas un botón, o elegidos a mano) e ilumina los botones que mantienes
pulsados. Para un stick arcade, elige su distribución en *Tu mando* (4 en
fila, 3 + 3, 4 + 4, o 4 + 4 con LB / LT al principio de cada fila): el dibujo
muestra entonces el stick, y *Usar la distribución de este juego* coloca los
botones del juego en sus filas (las líneas de 8 botones de arriba, y la misma
idea para las demás distribuciones). Un stick de 4 botones se dibuja como si
enviara A B X Y de izquierda a derecha. Guarda toda la distribución como una
sola línea `X2_PAD`.

En RetroArch, las reasignaciones se aplican encima, exactamente como con FBNeo.

### Recreativas y encoders arcade {#cabinets-and-arcade-encoders}

Una recreativa o un stick casero conectado a un encoder (Zero Delay, Xin-Mo, una
placa Brook o I-PAC en modo mando) no necesita un fork del proyecto:

- **Moneda y Start son botones como los demás.** `k` es moneda (mantenido 2 s:
  el menú de test) y `s` es Start, así que los botones COIN y START del panel
  pueden estar donde los ponga el cableado: `X2_PAD=b8=k,b9=s`. Back / Select y
  Start conservan moneda y Start salvo que la línea los asigne a otra cosa
  (`back=-` libera Back).
- **Test y Service** (`t`, `v`) también van en cualquier botón, para un panel de operador.
- **Los encoders que SDL no tiene mapeados** también funcionan: el reproductor los
  abre como un joystick simple, toma el hat (o los dos primeros ejes) como stick y
  llama a sus botones `b0`, `b1`, ... tal como el encoder los numera. El log lo
  indica al abrir uno ("no gamepad mapping: raw, 12 buttons as b0-b11"). El
  *Asignar* del launcher también los lee: pulsa Asignar y luego el botón del panel.
- **Encuentra el número de un botón** con `X2_PADLOG=1`: cada pulsación registra
  el nombre del botón y lo que envía al juego.
- **Dos encoders, dos jugadores:** `X2_PLAYER1` / `X2_PLAYER2` eligen cada uno
  por nombre (Ajustes → Mandos lo hace desde una lista); `X2_PAD2` da al jugador 2
  una distribución propia.

Un panel con ocho botones en `b0`-`b7`, COIN en `b8` y START en `b9`, jugando
a KOF XIII con A C sobre B D:

```
X2_PAD=b0=a,b1=c,b4=b,b5=d,b8=k,b9=s
```

En el core de RetroArch, Select y Start siguen a `back` y `start` del mismo modo.
Los botones extra de un mando también tienen nombre: `back`, `start`, `misc`
(Share / micro) y las palancas traseras `p1`-`p4`.

## Números de botón de la recreativa {#cabinet-button-numbers}

| Juego | SHOT1 | SHOT2 | SHOT3 | SHOT4 | SHOT5 | SHOT6 |
|---|---|---|---|---|---|---|
| KOF XII / XIII / Climax / '98 UM / '98 UM FE | A | C | — | B | D | — |
| KOF 2002 UM | A | B | C | D | — | — |
| SSF4 AE | LP | MP | HP | LK | MK | HK |
| BlazBlue CS / CT, Chaos Breaker, Persona 4 Arena | A | B | C | D | — | — |
| Samurai Shodown EoD | A | B | C | R | — | — |
| Gouketsuji Ichizoku Matsuri | LP | HP | — | LK | HK | — |

## Entradas automatizadas (`X2_INPUT`) {#scripted-input-x2_input}

`X2_INPUT="600:c,606:-,700:s"` pulsa teclas en los frames indicados:

| Tecla | Significado |
|---|---|
| `c` | moneda |
| `s` | start |
| `u d l r` | stick |
| `a b x y 5 6` | SHOT1-6 de la recreativa |
| `t` / `v` | test / servicio |
| `p` | captura de F9 |
| `-` | soltar todo |

Las mayúsculas (`C S U D L R A B X Y`) controlan al jugador 2. Funciona en los
dos front ends y es como las pruebas automatizadas llegan a la selección de
personaje y a los combates.
