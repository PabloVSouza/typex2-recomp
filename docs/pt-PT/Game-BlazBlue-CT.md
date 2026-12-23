<!-- translated from docs/Game-BlazBlue-CT.md at 733af81 -->

# BlazBlue: Calamity Trigger

> **Tradução de 2026-12-23.** Esta página pode estar desatualizada: a [página em inglês](../Game-BlazBlue-CT.md) é a referência mais exata e atual. <!-- i18n-notice -->

![BlazBlue: Calamity Trigger, a correr no typex2-recomp](../images/bbct.jpg)

| | |
|---|---|
| Placa | Type X2 (2008, Arc System Works) |
| id em `games/` | `bbct` |
| Estado | **Jogável** no macOS e no Windows (relato de um jogador com a 0.6.5: Windows 10, NVIDIA RTX 4060 Ti, [#6](https://github.com/PabloVSouza/typex2-recomp/issues/6)). **Jogável, com problemas** no RetroArch em Android: 60 fps no modo attract e nos combates, pausas de 0.3-0.7 s na seleção de personagens e no início do combate. A app Android não está testada. |
| Executável | `game.exe`: o `launcher.exe` da arcada com os caminhos de gravação alterados (`d:\` → `sv\`); o código é idêntico |
| SHA-256 testado | `c4d35beddbdc2d86a2ff2b791c911bca9f31100fb7fa70dc05c9118c1c015c47` (`game.exe`); ver [executáveis testados](Game-Status.md#tested-executables) |
| Resoluções | 1280×768 (HD); 640×480 (SD, uma imagem 4:3) |

## Controlos {#controls}

O mesmo painel e esquema predefinido do [Continuum Shift](Game-BlazBlue-CS.md).
O teste de entradas confirma SHOT1-4 = A B C D.

## O que foi preciso {#what-it-needed}

- **Handshake da placa de I/O.** Antes do JVS, o jogo fala com um controlador
  na placa de I/O: pacotes para o endereço 0 com os comandos 0-8. Espera um
  byte de estado e um ou dois bytes de resposta por comando. Sem resposta,
  mostra "I/O ERROR" para sempre. O `jvs.c` responde até a placa ter um
  endereço JVS.
- **Uma thread de I/O que se suspende a si própria.** A thread de I/O do jogo
  suspende-se em cada frame e a thread principal retoma-a, por isso o
  `SuspendThread` sobre a própria thread que chama tem de bloquear.
- **Verificações em tempo de execução do MSVC.** Esta build foi compilada com
  `/RTC`. O `_RTC_CheckEsp` lê a ZF do código que o chamou. Os "flag
  importers" do recompilador fazem o ponto de chamada guardar as suas flags e
  a função chamada recarregá-las. Uma verificação falhada termina em
  DebugBreak, reportado como "the game called DebugBreak".
- **Descoberta.** Já não fica em ciclo infinito com candidatos de lacunas
  rejeitados, algo que só este executável provocava.
- **RLE de sprites nativo.** A versão do próprio CT do descodificador de
  sprites do Continuum Shift, que só conhece píxeis de 4 e 1 byte; idêntico
  ao píxel.
- **Efeitos.** Os parâmetros de textura começam a NULL, como no D3DX. O CT às
  vezes começa um pass antes de o seu loader ter definido uma textura. Isso
  passava o índice de objeto do efeito como ponteiro de textura, e crashava
  no tablet no início do combate.
- **Slots de textura vazios.** O cenário do Bang desenha o templo, os postes
  e as correntes com um shader que aplica uma textura de sobreposição apenas
  onde o alfa da sobreposição é superior a 0, e deixa o slot da sobreposição
  vazio. Um slot vazio é lido como preto transparente (era lido como preto
  opaco, o que os desenhava como silhuetas pretas).

## Problemas conhecidos {#known-issues}

- No tablet, o início do combate ainda faz uma pausa de 0.3-0.6 s, conforme o
  cenário: o jogo carrega o combate (~900 texturas, mais de 100 MB) num único
  frame. A maior parte é agora trabalho do próprio jogo; o renderer acrescenta
  menos de 0.1 s (acrescentava 0.25 s, para além de um frame de carregamento
  mais longo): a memória das texturas é alocada enquanto o jogo carrega, os
  envios em fila já não copiam os seus dados, e o command buffer cresce sem
  cópias.
