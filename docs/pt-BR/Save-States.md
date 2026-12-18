<!-- translated from docs/Save-States.md at 94cebc6 -->

# Save states

> **Tradução de 2026-12-17.** Esta página pode estar desatualizada: a [página em inglês](../Save-States.md) é a referência mais precisa e atual. <!-- i18n-notice -->

Salve o jogo em qualquer momento de uma luta e volte para esse momento, para
treinar ou tentar um round de novo. Isso funciona no app independente (F5 salva,
F7 carrega) e no RetroArch (o Save State e o Load State dele).

## O que esperar {#what-to-expect}

- **Carregue onde salvou.** Um state carrega na tela em que foi salvo: a
  mesma luta, o mesmo menu. Carregado em outro lugar, ele é recusado, com uma
  mensagem que diz isso. Dentro de uma luta, o round, as barras de vida e o
  cronômetro voltam todos.
- **Até o jogo ser fechado.** Os states carregam apenas na mesma execução do
  jogo que os salvou. Um state de uma execução anterior é recusado.
- **Não durante os vídeos.** Um state não pode ser salvo nem carregado enquanto
  um vídeo está passando.
- **Grandes.** Um state contém toda a memória do jogo: cerca de 55 MB para
  KOF '98 UM, 200 MB para KOF XII e 400-550 MB para KOF XIII, SSF4 e
  BlazBlue. Salvar ou carregar leva uma fração de segundo.
- **O RetroArch grava o arquivo depois de salvar.** Com "Savestate Compression"
  ligado (Settings → Saving, o padrão), um state de 350 MB leva cerca de 20 s
  para ser gravado em um tablet Android intermediário, e o Load State não faz
  nada até ele estar gravado. Desligar a compressão deixa o arquivo maior, mas
  mais rápido de gravar.
- **Sem rewind nem run-ahead.** Eles precisam de um state a cada frame, o que
  esse tamanho não permite, então o core os recusa.

## Por que esses limites {#why-these-limits}

Um jogo recompilado roda como código nativo. Quando um state é salvo, cada uma
das threads do jogo está no meio de uma cadeia de chamadas de função. Essa cadeia
vive na pilha do próprio computador, onde não pode ser salva. Por isso um state
só pode ser carregado quando cada thread está na mesma cadeia de chamadas de
quando ele foi salvo: a mesma tela. Os gráficos, sons e outros objetos do jogo
são mantidos pelo runtime fora da memória do jogo, e um state depende dos da
execução que o salvou.

## Como funciona {#how-it-works}

Para desenvolvedores: `runtime/src/savestate.c` explica o método no comentário
do seu cabeçalho, e [Depuração](Debugging.md#switches) lista `X2_STATE_AT` e
`X2_STATE_PATH` para testes automatizados.
