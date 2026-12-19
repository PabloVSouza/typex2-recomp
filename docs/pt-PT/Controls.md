<!-- translated from docs/Controls.md at 924783b -->

# Controlos

> **Tradução de 2026-12-19.** Esta página pode estar desatualizada: a [página em inglês](../Controls.md) é a referência mais exata e atual. <!-- i18n-notice -->

## Teclado (aplicação autónoma) {#keyboard-standalone-app}

Dois jogadores num só teclado. As teclas de cada jogador funcionam como um
comando: as oito teclas de botões são os botões frontais e de ombro de um
comando, por isso premem o que o esquema de comando do jogo indica (abaixo,
ou o seu próprio esquema no launcher), e todos os jogos recebem os seus
botões.

| Teclas | Jogador 1 | Jogador 2 |
|---|---|---|
| mover | W A S D | setas |
| botões, fila de cima (comando X Y R1 L1) | U I O P | teclado numérico 7 8 9 − |
| botões, fila de baixo (comando A B R2 L2) | J K L ; | teclado numérico 4 5 6 + |
| start / moeda | 1 / 5 | 2 / 6 |

No KOF isso coloca A C (A+B) (A+C) sobre B D (C+D) (B+D); no SSF4 LP MP HP
sobre LK MK HK. A página do jogo no launcher muda as teclas (Comandos,
separador Teclado: clique numa tecla e prima a nova), guardadas como
`X2_KEYS` (consulte [Depuração](Debugging.md#switches)).

| Teclas | |
|---|---|
| F2 / F1 | test / service |
| F5 / F7 | guardar estado / carregar estado (um slot; consulte [Estados guardados](Save-States.md)) |
| F9 | captura: regista cada desenho do frame seguinte |
| F10 | sobreposição de FPS |
| F11 / F12 / Esc | ecrã inteiro / captura de ecrã / sair |

## Comandos {#pads}

- **Jogadores.** Os comandos correspondem aos jogadores 1-2.
- **Select / Back** (a menos que o `X2_PAD` o atribua a outra coisa; veja [Máquinas e encoders arcade](#cabinets-and-arcade-encoders)):
  - Premido: moeda.
  - Mantido premido 2 s: menu de teste (cada jogo confirma os seus itens com o seu próprio botão: KOF Maximum Impact Regulation A, C nas subpáginas; consulte as páginas dos jogos).
  - Com Start (aplicação autónoma): sair.
- **L3 / R3** ficam livres para atalhos do front end.
- **Toque.** Em ecrãs táteis sem comando, aparece um comando no ecrã com os
  botões do jogo, socos sobre pontapés: KOF A C sobre B D (soco fraco e forte
  sobre pontapé fraco e forte), SSF4 LP MP HP sobre LK MK HK,
  BlazBlue A B C sobre D, Samurai Shodown EoD A B C sobre R. Na horizontal
  fica sobre a imagem; com o dispositivo na vertical, a imagem passa para
  cima e o stick e os botões ficam por baixo dela.
  A disposição Neo Geo coloca A B C D em linha; uma personalizada define cada
  um de oito botões (duas filas de quatro) como um botão ou uma combinação
  (as definições do jogo no launcher, as opções do core do RetroArch, ou
  `X2_TOUCH_BUTTONS`). COIN e START ficam em baixo, ao centro.

### Esquemas predefinidos {#default-layouts}

Cada jogo começa com o comando da sua versão de consola (quando existe), para
se jogar como na PS3 ou na Xbox 360.

| Jogo | Esquema |
|---|---|
| KOF XII / XIII / XIII Climax / '98 UM / '98 UM FE / 2002 UM / Maximum Impact RA | O comando de Xbox 360 e PS3 do KOF XII / XIII, igual em todos os KOF: A (soco fraco) em Square / X, C (soco forte) em Triangle / Y, B (pontapé fraco) em Cross / A, D (pontapé forte) em Circle / B. L1 = A+C, L2 = B+D, R1 = A+B (evade), R2 = C+D (blowback). |
| SSF4 AE | LP MP HP em Y X R1, LK MK HK em B A R2. L1 = três socos, L2 = três pontapés. |
| BlazBlue CS / CT, Chaos Breaker | O comando de PS3 do BlazBlue CS: A em Square / X, B em Triangle / Y, C em Circle / B, D em Cross / A. R1 = B+C (agarrão), R2 = A+B (barrier), L1 = A+B+C, L2 = A+B+C+D. |
| Persona 4 Arena | O seu comando de PS3 / Xbox 360: A (ataque fraco) em Square / X, B (ataque forte) em Cross / A, C (Persona fraca) em Triangle / Y, D (Persona forte) em Circle / B. Ombros como no BlazBlue. |
| Samurai Shodown EoD | Como no BlazBlue, com R em vez de D: A B C em Square Triangle Circle, R em Cross. R1 = B+C, R2 = A+B, L1 = A+B+C, L2 = A+B+C+R. |
| Gouketsuji Ichizoku Matsuri | Como no KOF, com LP LK HP HK para A B C D: LP em Square / X, HP em Triangle / Y, LK em Cross / A, HK em Circle / B. L1 = LP+HP, L2 = LK+HK, R1 = LP+LK, R2 = HP+HK. |

### `X2_PAD` {#x2_pad}

`X2_PAD=<pad button>=<cabinet buttons>,...` muda o esquema. Vai no ambiente
ou no `x2.env` da pasta do jogo. No Android, o ecrã de definições da app
(abra-o a partir do ecrã inicial) escreve por si as predefinições abaixo.
- **Botões do comando:** `south east west north l1 r1 l2 r2 l3 r3`, e `back start misc p1-p4`; `b0`-`b31` num comando sem esquema conhecido (veja [Máquinas e encoders arcade](#cabinets-and-arcade-encoders)).
- **Botões da máquina:**

| Valor | Significado |
|---|---|
| `a`-`f` | A-D do KOF, mais E F nos dois botões de reserva do painel (SHOT3 e SHOT6; KOF 2002 UM: SHOT5, SHOT6) |
| `1`-`6` | SHOT1-6 da máquina |
| `t` / `v` | test / service |
| `k` / `s` | moeda (premido: menu de teste) / Start |
| `-` | nada |

Vários valores juntos fazem um botão premir vários ao mesmo tempo
(`r2=123`). No KOF, `e` e `f` enviam os dois botões de reserva do painel,
para quem quiser os seis no comando, por exemplo E em L1 e F em R1 em vez dos
predefinidos A+C e A+B:

```
X2_PAD=west=a,south=b,north=c,east=d,l1=e,l2=bd,r1=f,r2=cd
```

Arcade sticks de 8 botões cujas filas são L1 Y X R1 / L2 B A R2:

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

`X2_PAD2` dá ao jogador 2 (o segundo comando, e as teclas do jogador 2 no
teclado) um esquema próprio, com a mesma sintaxe; sem ele, o jogador 2 usa o
`X2_PAD`.

**Definições → Comandos do launcher** configura os controlos uma vez para
todos os jogos: o comando de cada jogador (um dos que estão ligados, pelo
nome, ou o teclado: `X2_PLAYER1` / `X2_PLAYER2`), os nomes dos seus botões, o
esquema (um comando com a predefinição do jogo, ou um arcade stick: 4 em
fila, 3 + 3, 4 + 4, 4 + 4 com LB / LT primeiro), os botões por tipo de jogo
(KOF e outros, Street Fighter IV, BlazBlue e outros; o jogador 2 igual ao
jogador 1 ou com os seus próprios) e as teclas de teclado dos dois jogadores,
desenhadas num teclado na cor de cada jogador. Todos os jogos seguem estas
definições, a menos que *Personalizar para este jogo* esteja ligado na página
do jogo, o que parte destas definições; Definições → Comandos lista esses
jogos e pode pô-los a segui-las de novo. O launcher escreve o resultado no
`x2.env` de cada jogo (marcado como vindo das definições de comandos), por
isso o ES-DE, o RetroArch e o `x2-player` iniciado sozinho também o recebem.

A página do jogo no launcher edita o esquema sem ser preciso escrevê-lo:
escolha uma predefinição, clique num botão do comando desenhado e escolha o
que faz, ou prima Atribuir ao lado de uma ação e depois o botão do comando
para ela. O desenho usa os nomes dos botões do seu comando (Xbox ou
PlayStation, detetados assim que prime um botão nele, ou escolhidos à mão) e
acende os botões que mantém premidos. Para um arcade stick, escolha a sua
disposição em *O seu comando* (4 em fila, 3 + 3, 4 + 4, ou 4 + 4 com LB / LT
no início de cada fila): o desenho passa a mostrar o stick, e *Usar o esquema
deste jogo* configura os botões do jogo nas suas filas (as linhas de 8 botões
acima, e a mesma ideia para as outras disposições). Um stick de 4 botões é
desenhado como enviando A B X Y da esquerda para a direita. Guarda o esquema
inteiro numa única linha `X2_PAD`.

No RetroArch, os remaps aplicam-se por cima, exatamente como no FBNeo.

### Máquinas e encoders arcade {#cabinets-and-arcade-encoders}

Uma máquina ou um stick feito em casa ligado a um encoder (Zero Delay, Xin-Mo, uma
placa Brook ou I-PAC em modo comando) não precisa de um fork do projeto:

- **Moeda e Start são botões como os outros.** `k` é moeda (premido 2 s: o menu
  de teste) e `s` é Start, por isso os botões COIN e START do painel podem ficar
  onde a cablagem os puser: `X2_PAD=b8=k,b9=s`. Back / Select e Start mantêm
  moeda e Start a menos que a linha os atribua a outra coisa (`back=-` liberta o Back).
- **Test e Service** (`t`, `v`) também vão em qualquer botão, para um painel de operador.
- **Encoders que o SDL não tem mapeados** também funcionam: o player abre-os como
  um joystick simples, usa o hat (ou os dois primeiros eixos) como stick e chama aos
  botões `b0`, `b1`, ... pela numeração do encoder. O registo indica-o quando abre
  um ("no gamepad mapping: raw, 12 buttons as b0-b11"). O *Atribuir* do launcher
  também os lê: prima Atribuir e depois o botão do painel.
- **Descubra o número de um botão** com `X2_PADLOG=1`: cada toque regista o nome
  do botão e o que envia ao jogo.
- **Dois encoders, dois jogadores:** `X2_PLAYER1` / `X2_PLAYER2` escolhem cada
  um pelo nome (Definições → Comandos fá-lo a partir de uma lista); `X2_PAD2` dá
  ao jogador 2 um esquema próprio.

Um painel com oito botões em `b0`-`b7`, COIN em `b8` e START em `b9`, a jogar
KOF XIII com A C sobre B D:

```
X2_PAD=b0=a,b1=c,b4=b,b5=d,b8=k,b9=s
```

No core do RetroArch, Select e Start seguem `back` e `start` da mesma forma. Os
botões extra de um comando também têm nome: `back`, `start`, `misc`
(Share / microfone) e as patilhas traseiras `p1`-`p4`.

## Números dos botões da máquina {#cabinet-button-numbers}

| Jogo | SHOT1 | SHOT2 | SHOT3 | SHOT4 | SHOT5 | SHOT6 |
|---|---|---|---|---|---|---|
| KOF XII / XIII / Climax / '98 UM / '98 UM FE | A | C | — | B | D | — |
| KOF 2002 UM | A | B | C | D | — | — |
| SSF4 AE | LP | MP | HP | LK | MK | HK |
| BlazBlue CS / CT, Chaos Breaker, Persona 4 Arena | A | B | C | D | — | — |
| Samurai Shodown EoD | A | B | C | R | — | — |
| Gouketsuji Ichizoku Matsuri | LP | HP | — | LK | HK | — |

## Entrada com script (`X2_INPUT`) {#scripted-input-x2_input}

`X2_INPUT="600:c,606:-,700:s"` prime teclas em frames definidos:

| Tecla | Significado |
|---|---|
| `c` | moeda |
| `s` | start |
| `u d l r` | stick |
| `a b x y 5 6` | SHOT1-6 da máquina |
| `t` / `v` | test / service |
| `p` | captura F9 |
| `-` | soltar tudo |

As maiúsculas (`C S U D L R A B X Y`) controlam o jogador 2. Funciona nos dois
front ends e é assim que os testes automáticos chegam à seleção de
personagens e aos combates.
