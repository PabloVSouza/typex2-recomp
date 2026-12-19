<!-- translated from docs/Controls.md at 924783b -->

# Controles

> **Tradução de 2026-12-19.** Esta página pode estar desatualizada: a [página em inglês](../Controls.md) é a referência mais precisa e atual. <!-- i18n-notice -->

## Teclado (app independente) {#keyboard-standalone-app}

Dois jogadores em um teclado. As teclas de cada jogador funcionam como um
controle: as oito teclas de botão são os botões frontais e de ombro de um
controle, então elas apertam o que o layout de controle do jogo diz (abaixo, ou o
seu próprio layout no launcher), e todo jogo recebe os seus botões.

| Teclas | Jogador 1 | Jogador 2 |
|---|---|---|
| movimento | W A S D | setas |
| botões, fileira de cima (controle X Y R1 L1) | U I O P | teclado numérico 7 8 9 − |
| botões, fileira de baixo (controle A B R2 L2) | J K L ; | teclado numérico 4 5 6 + |
| start / ficha | 1 / 5 | 2 / 6 |

No KOF isso coloca A C (A+B) (A+C) sobre B D (C+D) (B+D); no SSF4, LP MP HP
sobre LK MK HK. A página do jogo no launcher muda as teclas (Controles, aba
Teclado: clique numa tecla e aperte a nova), salvas como `X2_KEYS` (veja
[Depuração](Debugging.md#switches)).

| Teclas | |
|---|---|
| F2 / F1 | test / service |
| F5 / F7 | salvar state / carregar state (um slot; veja [Save states](Save-States.md)) |
| F9 | captura: registra cada desenho do próximo frame |
| F10 | overlay de FPS |
| F11 / F12 / Esc | tela cheia / captura de tela / sair |

## Controles {#pads}

- **Jogadores.** Os controles são atribuídos aos jogadores 1-2.
- **Select / Back** (a não ser que o `X2_PAD` o atribua a outra coisa; veja [Gabinetes e encoders de fliperama](#cabinets-and-arcade-encoders)):
  - Apertado: ficha.
  - Segurado por 2 s: menu de teste (cada jogo confirma os seus itens com o seu próprio botão: no KOF Maximum Impact Regulation A, o C nas subpáginas; veja as páginas dos jogos).
  - Com Start (app independente): sair.
- **L3 / R3** ficam livres para atalhos do frontend.
- **Toque.** Em telas de toque sem controle, aparece um controle na tela com os
  botões do jogo, socos sobre chutes: KOF A C sobre B D (soco fraco e forte sobre
  chute fraco e forte), SSF4 LP MP HP sobre LK MK HK, BlazBlue A B C sobre D,
  Samurai Shodown EoD A B C sobre R. Na horizontal ele fica sobre a imagem; com o
  aparelho na vertical, a imagem vai para cima e o direcional e os botões ficam
  abaixo dela.
  O layout Neo Geo coloca A B C D em linha; um personalizado define cada um dos
  oito botões (duas fileiras de quatro) como um botão ou uma combinação (as
  configurações do jogo no launcher, as opções do core do RetroArch, ou
  `X2_TOUCH_BUTTONS`). COIN e START ficam embaixo, no meio.

### Layouts padrão {#default-layouts}

Cada jogo começa com o controle da sua versão de console (quando existe uma),
então ele se joga como no PS3 ou no Xbox 360.

| Jogo | Layout |
|---|---|
| KOF XII / XIII / XIII Climax / '98 UM / '98 UM FE / 2002 UM / Maximum Impact RA | O controle de Xbox 360 e PS3 do KOF XII / XIII, o mesmo em todos os KOF: A (soco fraco) em Square / X, C (soco forte) em Triangle / Y, B (chute fraco) em Cross / A, D (chute forte) em Circle / B. L1 = A+C, L2 = B+D, R1 = A+B (evade), R2 = C+D (blowback). |
| SSF4 AE | LP MP HP em Y X R1, LK MK HK em B A R2. L1 = três socos, L2 = três chutes. |
| BlazBlue CS / CT, Chaos Breaker | O controle de PS3 do BlazBlue CS: A em Square / X, B em Triangle / Y, C em Circle / B, D em Cross / A. R1 = B+C (agarrão), R2 = A+B (barrier), L1 = A+B+C, L2 = A+B+C+D. |
| Persona 4 Arena | O seu controle de PS3 / Xbox 360: A (ataque fraco) em Square / X, B (ataque forte) em Cross / A, C (Persona fraca) em Triangle / Y, D (Persona forte) em Circle / B. Ombros como no BlazBlue. |
| Samurai Shodown EoD | Como no BlazBlue, com R no lugar do D: A B C em Square Triangle Circle, R em Cross. R1 = B+C, R2 = A+B, L1 = A+B+C, L2 = A+B+C+R. |
| Gouketsuji Ichizoku Matsuri | Como no KOF, com LP LK HP HK para A B C D: LP em Square / X, HP em Triangle / Y, LK em Cross / A, HK em Circle / B. L1 = LP+HP, L2 = LK+HK, R1 = LP+LK, R2 = HP+HK. |

### `X2_PAD` {#x2_pad}

`X2_PAD=<pad button>=<cabinet buttons>,...` muda o layout. Ele vai no ambiente
ou no `x2.env` da pasta do jogo. No Android, a tela de configurações do app
(aberta pela tela inicial) grava os presets abaixo para você.
- **Botões do controle:** `south east west north l1 r1 l2 r2 l3 r3`, e `back start misc p1-p4`; `b0`-`b31` num controle sem layout conhecido (veja [Gabinetes e encoders de fliperama](#cabinets-and-arcade-encoders)).
- **Botões do gabinete:**

| Valor | Significado |
|---|---|
| `a`-`f` | A-D do KOF, mais E F nos dois botões sobrando do painel (SHOT3 e SHOT6; KOF 2002 UM: SHOT5, SHOT6) |
| `1`-`6` | SHOT1-6 do gabinete |
| `t` / `v` | test / service |
| `k` / `s` | ficha (segurado: menu de teste) / Start |
| `-` | nada |

Vários valores juntos fazem um botão apertar vários de uma vez
(`r2=123`). No KOF, `e` e `f` enviam os dois botões sobrando do painel, para
quem quer os seis no controle, por exemplo E no L1 e F no R1 no lugar dos
padrões A+C e A+B:

```
X2_PAD=west=a,south=b,north=c,east=d,l1=e,l2=bd,r1=f,r2=cd
```

Arcade sticks de 8 botões cujas fileiras são L1 Y X R1 / L2 B A R2:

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

O `X2_PAD2` dá ao jogador 2 (o segundo controle, e as teclas do jogador 2 no
teclado) um layout próprio, com a mesma sintaxe; sem ele, o jogador 2 usa o
`X2_PAD`.

**Configurações → Controles, no launcher,** configura os controles uma vez para
todos os jogos: o controle de cada jogador (um dos conectados, pelo nome, ou o
teclado: `X2_PLAYER1` / `X2_PLAYER2`), os nomes dos seus botões, o layout (um
controle com o padrão do jogo, ou um arcade stick: 4 em fila, 3 + 3, 4 + 4,
4 + 4 com LB / LT primeiro), os botões por tipo de jogo (KOF e outros, Street
Fighter IV, BlazBlue e outros; o jogador 2 igual ao jogador 1 ou com os seus
próprios) e as teclas dos dois jogadores no teclado, desenhadas em um teclado com
a cor de cada jogador. Todo jogo segue essas configurações, a menos que
*Personalizar para este jogo* esteja ligado na página do jogo, que parte dessas
configurações; Configurações → Controles lista esses jogos e pode fazê-los voltar
a segui-las. O launcher grava o resultado no `x2.env` de cada jogo (marcado como
vindo das configurações de controle), então o ES-DE, o RetroArch e o `x2-player`
aberto sozinho também o recebem.

A página do jogo no launcher edita o layout sem precisar digitá-lo: escolha um
preset, clique em um botão no desenho do controle e escolha o que ele faz, ou
aperte Atribuir ao lado de uma ação e depois o botão do controle para ela. O
desenho usa os nomes dos botões do seu controle (Xbox ou PlayStation, detectados
assim que você aperta um botão nele, ou escolhidos à mão) e acende os botões que
você está segurando. Para um arcade stick, escolha o layout dele em *Seu
controle* (4 em fila, 3 + 3, 4 + 4, ou 4 + 4 com LB / LT no início de cada
fileira): o desenho então mostra o stick, e *Usar o layout deste jogo* coloca os
botões do jogo nas fileiras dele (as linhas de 8 botões acima, e a mesma ideia
para os outros layouts). Um stick de 4 botões é desenhado enviando A B X Y da
esquerda para a direita. Ele salva o layout inteiro como uma linha `X2_PAD`.

No RetroArch, os remapeamentos são aplicados por cima, exatamente como no FBNeo.

### Gabinetes e encoders de fliperama {#cabinets-and-arcade-encoders}

Um gabinete ou um controle caseiro ligado a um encoder (Zero Delay, Xin-Mo, uma
placa Brook ou I-PAC em modo gamepad) não precisa de um fork do projeto:

- **Ficha e Start são botões como os outros.** `k` é ficha (segurado por 2 s: o
  menu de teste) e `s` é Start, então os botões COIN e START do painel podem ficar
  onde a fiação os colocar: `X2_PAD=b8=k,b9=s`. Back / Select e Start continuam
  ficha e Start a não ser que a linha os atribua a outra coisa (`back=-` libera o Back).
- **Test e Service** (`t`, `v`) também vão em qualquer botão, para um painel de operador.
- **Encoders que o SDL não tem mapeados** também funcionam: o player os abre como
  um joystick simples, usa o hat (ou os dois primeiros eixos) como direcional e
  chama os botões de `b0`, `b1`, ... na numeração do encoder. O log avisa quando
  abre um ("no gamepad mapping: raw, 12 buttons as b0-b11"). O *Atribuir* do
  launcher também lê esses botões: aperte Atribuir e depois o botão do painel.
- **Descubra o número de um botão** com `X2_PADLOG=1`: cada aperto registra o
  nome do botão e o que ele envia ao jogo.
- **Dois encoders, dois jogadores:** `X2_PLAYER1` / `X2_PLAYER2` escolhem cada
  um pelo nome (Configurações → Controles faz isso a partir de uma lista);
  `X2_PAD2` dá ao jogador 2 um layout próprio.

Um painel com oito botões em `b0`-`b7`, COIN em `b8` e START em `b9`, jogando
KOF XIII com A C sobre B D:

```
X2_PAD=b0=a,b1=c,b4=b,b5=d,b8=k,b9=s
```

No core do RetroArch, Select e Start seguem `back` e `start` do mesmo jeito. Os
botões extras de um controle também têm nome: `back`, `start`, `misc`
(Share / microfone) e as paletas traseiras `p1`-`p4`.

## Números dos botões do gabinete {#cabinet-button-numbers}

| Jogo | SHOT1 | SHOT2 | SHOT3 | SHOT4 | SHOT5 | SHOT6 |
|---|---|---|---|---|---|---|
| KOF XII / XIII / Climax / '98 UM / '98 UM FE | A | C | — | B | D | — |
| KOF 2002 UM | A | B | C | D | — | — |
| SSF4 AE | LP | MP | HP | LK | MK | HK |
| BlazBlue CS / CT, Chaos Breaker, Persona 4 Arena | A | B | C | D | — | — |
| Samurai Shodown EoD | A | B | C | R | — | — |
| Gouketsuji Ichizoku Matsuri | LP | HP | — | LK | HK | — |

## Input automatizado (`X2_INPUT`) {#scripted-input-x2_input}

`X2_INPUT="600:c,606:-,700:s"` aperta teclas em frames definidos:

| Tecla | Significado |
|---|---|
| `c` | ficha |
| `s` | start |
| `u d l r` | direcional |
| `a b x y 5 6` | SHOT1-6 do gabinete |
| `t` / `v` | test / service |
| `p` | captura do F9 |
| `-` | solta tudo |

Maiúsculas (`C S U D L R A B X Y`) controlam o jogador 2. Funciona nos dois front
ends e é assim que os testes automatizados chegam à seleção de personagens e às
lutas.
