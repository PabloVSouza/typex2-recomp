<!-- translated from docs/Game-BlazBlue-CT.md at 733af81 -->

# BlazBlue: Calamity Trigger

> **Tradução de 2026-12-23.** Esta página pode estar desatualizada: a [página em inglês](../Game-BlazBlue-CT.md) é a referência mais precisa e atual. <!-- i18n-notice -->

![BlazBlue: Calamity Trigger, rodando no typex2-recomp](../images/bbct.jpg)

| | |
|---|---|
| Placa | Type X2 (2008, Arc System Works) |
| id em `games/` | `bbct` |
| Status | **Jogável** no macOS, e no Windows (relato de um jogador com a 0.6.5: Windows 10, NVIDIA RTX 4060 Ti, [#6](https://github.com/PabloVSouza/typex2-recomp/issues/6)). **Jogável, com problemas** no RetroArch no Android: 60 fps no modo attract e nas lutas, pausas de 0,3-0,7 s na seleção de personagens e no início da luta. O app Android não foi testado. |
| Executável | `game.exe`: o `launcher.exe` do fliperama com os caminhos de save alterados (`d:\` → `sv\`); o código é idêntico |
| SHA-256 testado | `c4d35beddbdc2d86a2ff2b791c911bca9f31100fb7fa70dc05c9118c1c015c47` (`game.exe`); veja [executáveis testados](Game-Status.md#tested-executables) |
| Resoluções | 1280×768 (HD); 640×480 (SD, uma imagem 4:3) |

## Controles {#controls}

Mesmo painel e mesmo layout padrão do [Continuum Shift](Game-BlazBlue-CS.md). O
teste de input confirma SHOT1-4 = A B C D.

## O que foi preciso {#what-it-needed}

- **Handshake com a placa de I/O.** Antes do JVS, o jogo conversa com um
  controlador na placa de I/O: pacotes para o endereço 0 com os comandos 0-8. Ele
  espera um byte de status e um ou dois bytes de resposta por comando. Sem
  resposta, ele mostra "I/O ERROR" para sempre. O `jvs.c` responde até a placa
  ter um endereço JVS.
- **Uma thread de I/O que se suspende.** A thread de I/O do jogo se suspende a
  cada frame e a thread principal a retoma, então `SuspendThread` na própria
  thread que chama precisa bloquear.
- **Verificações em tempo de execução do MSVC.** Este build foi compilado com
  `/RTC`. O `_RTC_CheckEsp` lê o ZF do código que o chamou. Os "importadores de
  flags" do recompilador fazem o ponto de chamada salvar as suas flags e a função
  chamada recarregá-las. Uma verificação que falha termina em DebugBreak,
  informado como "the game called DebugBreak".
- **Descoberta.** Ela não fica mais em loop infinito com candidatos de lacuna
  rejeitados, algo que só este executável provocava.
- **RLE de sprites nativo.** A versão própria do CT do decodificador de sprites
  do Continuum Shift, que só conhece pixels de 4 e 1 byte; idêntica pixel a pixel.
- **Efeitos.** Os parâmetros de textura começam como NULL, como no D3DX. O CT às
  vezes começa um pass antes de o seu loader ter definido uma textura. Isso
  passava o índice de objeto do efeito como ponteiro de textura, e travava no
  tablet no início da luta.
- **Slots de textura vazios.** A fase do Bang desenha o templo, os postes e as
  correntes com um shader que aplica uma textura de overlay só onde o alpha do
  overlay é maior que 0, e deixa o slot do overlay vazio. Um slot vazio é lido
  como preto transparente (era lido como preto opaco, o que os desenhava como
  silhuetas pretas).

## Problemas conhecidos {#known-issues}

- No tablet, o início da luta ainda pausa por 0,3-0,6 s, dependendo da fase: o
  jogo carrega a luta (~900 texturas, mais de 100 MB) em um único frame. A maior
  parte disso agora é trabalho do próprio jogo; o renderizador adiciona menos de
  0,1 s (antes adicionava 0,25 s, em cima de um frame de carregamento mais
  longo): a memória de texturas é alocada enquanto o jogo carrega, os envios na
  fila não copiam mais os seus dados, e o command buffer cresce sem cópias.
