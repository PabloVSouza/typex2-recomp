<!-- translated from docs/Save-States.md at 94cebc6 -->

# Estados guardados

> **Tradução de 2026-12-17.** Esta página pode estar desatualizada: a [página em inglês](../Save-States.md) é a referência mais exata e atual. <!-- i18n-notice -->

Guarde o jogo em qualquer momento de um combate e volte a esse momento, para
treinar ou para repetir um round. Funciona na aplicação autónoma (F5 guarda,
F7 carrega) e no RetroArch (o seu Save State e Load State).

## O que esperar {#what-to-expect}

- **Carrega onde guardou.** Um estado carrega no ecrã em que foi guardado: o
  mesmo combate, o mesmo menu. Carregado noutro sítio, é recusado, com uma
  mensagem que o indica. Dentro de um combate, o round, as barras de vida e o
  temporizador voltam todos atrás.
- **Até o jogo ser fechado.** Os estados só carregam na mesma execução do
  jogo que os guardou. Um estado de uma execução anterior é recusado.
- **Não durante vídeos.** Não é possível guardar nem carregar um estado
  enquanto um vídeo está a ser reproduzido.
- **Grandes.** Um estado contém toda a memória do jogo: cerca de 55 MB no
  KOF '98 UM, 200 MB no KOF XII e 400-550 MB no KOF XIII, SSF4 e BlazBlue.
  Guardar ou carregar demora uma fração de segundo.
- **O RetroArch escreve o ficheiro depois de guardar.** Com "Savestate
  Compression" ligado (Settings → Saving, a predefinição), um estado de
  350 MB demora cerca de 20 s a ser escrito num tablet Android de gama média,
  e o Load State não faz nada até estar escrito. Desligar a compressão torna
  o ficheiro maior, mas mais rápido de escrever.
- **Sem rewind nem run-ahead.** Precisam de um estado em cada frame, o que
  este tamanho não permite, por isso o core recusa-os.

## Porquê estes limites {#why-these-limits}

Um jogo recompilado corre como código nativo. Quando um estado é guardado,
cada uma das threads do jogo está a meio de uma cadeia de chamadas de
funções. Essa cadeia vive na própria pilha do computador, onde não pode ser
guardada. Por isso, um estado só pode ser carregado quando todas as threads
estão na mesma cadeia de chamadas em que estavam quando foi guardado: o mesmo
ecrã. Os gráficos, os sons e os outros objetos do jogo são mantidos pelo
runtime fora da memória do jogo, e um estado depende dos da execução que o
guardou.

## Como funciona {#how-it-works}

Para programadores: `runtime/src/savestate.c` explica o método no seu
comentário de cabeçalho, e [Depuração](Debugging.md#switches) lista
`X2_STATE_AT` e `X2_STATE_PATH` para testes com scripts.
