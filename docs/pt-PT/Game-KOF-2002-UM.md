<!-- translated from docs/Game-KOF-2002-UM.md at 733af81 -->

# The King of Fighters 2002 Unlimited Match

> **Tradução de 2026-12-23.** Esta página pode estar desatualizada: a [página em inglês](../Game-KOF-2002-UM.md) é a referência mais exata e atual. <!-- i18n-notice -->

![The King of Fighters 2002 Unlimited Match, a correr no typex2-recomp](../images/kof2002um.jpg)

| | |
|---|---|
| Placa | Type X2, NESiCAxLive (SNK Playmore, 2011; esta build: versão 1.20, 2011/11/24) |
| id em `games/` | `kof2002um` |
| Estado | **Jogável** no macOS e na app Android: modo attract com som, moeda / start, How to Play, seleção de equipa e de ordem, combates, o menu de teste. Os combates correm a 60 fps na app e no core do RetroArch (aí, um combate com script; cerca de 1.3-1.9 ms de trabalho do jogo por frame no tablet de testes). |
| Executável | `game.exe` (dumps no formato do TeknoParrot funcionam: as DLLs extra na pasta são ignoradas) |
| SHA-256 testado | `c13d0bc6cca568d5880ee9c6e9e14f5324c21e52e8798e84bcf1e9928a2ea28d` (`game.exe`); ver [executáveis testados](Game-Status.md#tested-executables) |
| Resoluções | 640×480 |

## Controlos {#controls}

A B C D estão em SHOT1 SHOT4 SHOT2 SHOT5 da máquina, como no KOF XII: o menu
de teste chama A-F a SHOT1-6, e a predefinição de fábrica de INPUT SETTING,
"A D B E", põe aí o soco fraco, o pontapé fraco, o soco forte e o pontapé
forte. Os comandos recebem o esquema do KOF, e as letras a-d do `X2_PAD`
seguem-no. (Antes da 0.10.3 o player enviava A B C D para SHOT1-4: quem mudou
INPUT SETTING para "A B C D" para compensar pode voltar a escolher DEFAULT.) O
menu de teste abre com o interruptor de teste (F2, ou mantenha Select premido).
[Controlos](Controls.md).

## O que foi preciso {#what-it-needed}

- **O cliente NESiCAxLive.** O jogo não arranca sem ele: liga-se ao pipe
  `\\.\pipe\nesys_games` e executa uma sequência de arranque de pedidos
  (autenticação no servidor, versão, definições de rede, modo de receitas, IP
  global), cada um à espera da sua resposta. O `hle/nesys.c` é esse cliente:
  responde a cada pedido com o tipo de resposta que o jogo transforma no
  evento por que espera (lido a partir do parser do jogo em `0x7b9e30` e dos
  seus estados de arranque), com payloads vazios (uma máquina offline), e
  indica que não há cartão NESiCA (`card_id` vazio), o que mantém o jogo
  longe dos seus pedidos MSXML 4. As leituras no pipe ficam pendentes até
  existir uma resposta, como o leitor overlapped do jogo espera. A sequência
  inteira demora menos de um segundo: nada por que esperar nem para saltar.
- **Ids de thread antes de a thread correr.** A libnesys encontra cada uma
  das suas threads de pipe numa tabela pelo id que o `_beginthreadex` lá
  guardou; o `CreateThread` escreve-o agora antes de a thread arrancar, como
  o Windows faz (uma thread que corria primeiro terminava, e o arranque
  bloqueava na autenticação no servidor cerca de uma vez em oito).
- **O leitor de cartões NESiCA**, um segundo dispositivo JVS em COM2:
  entradas de uso geral (`0x26`, sem cartão), leitura de cartão (`0x61`), e
  `0x62`.
- **O iDmacDrv32.dll é cdecl.** Quem chama retira os argumentos da pilha; o
  HLE também os retirava, o que desalinhava a pilha (o Gouketsuji
  sobreviveu-lhe por sorte).
- **As esperas em handles que não são objetos falham de imediato**
  (`WAIT_FAILED`), como no Windows: o jogo desmonta a ligação ao cliente,
  nunca aberta, esperando no seu mutex.
- **Um diretório atual.** As definições do menu de teste vão para
  `D:\Setting<data>.txt` (`drive_d/` na pasta do jogo); no arranque, o jogo
  guarda o diretório atual, muda para `d:\`, procura `Setting*.txt`,
  `Ranking*.txt` e `CoinFile*.txt` por nome relativo e volta. O player
  ignorava essa mudança, por isso a procura era feita na pasta do jogo, não
  encontrava nada e cada arranque usava os valores predefinidos
  ([#22](https://github.com/PabloVSouza/typex2-recomp/issues/22)).
  `SetCurrentDirectory` agora muda de pasta, para pastas que existem, como no
  Windows; o KOF '98 UM e o '98 UM FE fazem o mesmo.
- **Um glifo em branco tem 0 bytes, não é um erro.** O jogo dimensiona os seus
  buffers de texto com `GetGlyphOutlineA`; um `GDI_ERROR` para um espaço
  tornava-se uma alocação de 4 GB e um `std::bad_alloc`. O `RaiseException`
  indica agora o tipo C++ lançado e a cadeia de chamadas do guest antes de
  parar.
- **Peças do Windows:** `CreateFontIndirectA`, `GetTextMetricsA`,
  `GetGlyphOutlineA`, `D3DXCreateFontA`, o D3DX de depuração `d3dx9d_42.dll`,
  strings e variants de OLE Automation (`SysAllocString`, `VariantClear`,
  ...), chamadas de named pipes, `lstrlenW`, `IsDBCSLeadByte`.
- **Shift-JIS.** As linhas de estado do ecrã de arranque são strings
  Shift-JIS, divididas com `IsDBCSLeadByte` e desenhadas carácter a carácter
  com `GetGlyphOutlineA`. O jogo vê a página de código 932, como no Windows
  japonês da máquina (`cp932.c`).
- **Logótipos BMP.** O modo attract carrega os seus ecrãs de logótipos a
  partir de BMPs de 24 bits com `D3DXCreateTextureFromFileExA`. O D3DX só lia
  DDS e PNG até à 0.7.7: os carregamentos falhados deixavam ponteiros de
  textura antigos na lista do jogo, e o modo attract crashava ao fim de cerca
  de dois minutos e meio (descoberto com o KOF '98 UM Final Edition, feito da
  mesma forma: [a sua página](Game-KOF-98-UM-FE.md)).

## Problemas conhecidos {#known-issues}

- O ecrã de arranque indica que o controlo exclusivo do NESiCA não pôde ser
  processado (NESiCAの排他制御が処理できませんでした), e depois arranca
  normalmente. Esse passo lê o id do cartão a partir do cliente NESiCAxLive,
  que indica que não há cartão: com um, o jogo passaria a pedidos XML através
  do MSXML 4, que o runtime não tem.
- Os rankings e as outras funcionalidades de rede do NESiCAxLive estão
  offline.
