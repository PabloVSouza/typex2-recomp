<!-- translated from docs/Game-KOF-2002-UM.md at 94cebc6 -->

# The King of Fighters 2002 Unlimited Match

> **Tradução de 2026-12-17.** Esta página pode estar desatualizada: a [página em inglês](../Game-KOF-2002-UM.md) é a referência mais precisa e atual. <!-- i18n-notice -->

![The King of Fighters 2002 Unlimited Match, rodando no typex2-recomp](../images/kof2002um.jpg)

| | |
|---|---|
| Placa | Type X2, NESiCAxLive (SNK Playmore, 2011; este build: versão 1.20, 2011/11/24) |
| id em `games/` | `kof2002um` |
| Status | **Jogável** no macOS e no app Android: modo attract com som, ficha / start, How to Play, seleção de equipe e de ordem, lutas, o menu de teste. As lutas rodam a 60 fps no app e no core do RetroArch (lá, uma luta automatizada; cerca de 1,3-1,9 ms de trabalho do jogo por frame no tablet de teste). |
| Executável | `game.exe` (dumps no formato do TeknoParrot funcionam: as DLLs extras na pasta são ignoradas) |
| Resoluções | 640×480 |

## Controles {#controls}

A B C D ficam nos botões SHOT1-4 do gabinete em linha (o INPUT TEST mostra A-F
em SHOT1-6), não em SHOT1 SHOT4 SHOT2 SHOT5 como no KOF XII: os controles
recebem o layout do KOF com esse mapeamento, e as letras a-d do `X2_PAD` o
seguem. O menu de teste abre com o botão de teste (F2, ou segure Select).
[Controles](Controls.md).

## O que foi preciso {#what-it-needed}

- **O cliente NESiCAxLive.** O jogo não inicia sem ele: ele se conecta ao pipe
  `\\.\pipe\nesys_games` e executa uma sequência de inicialização de requisições
  (autenticação no servidor, versão, configurações de rede, modo de receita, IP
  global), cada uma esperando a sua resposta. O `hle/nesys.c` é esse cliente: ele
  responde cada requisição com o tipo de resposta que o jogo transforma no evento
  que está esperando (lido do parser do jogo em `0x7b9e30` e dos seus estados de
  inicialização), com payloads vazios (um gabinete offline), e informa que não há
  cartão NESiCA (`card_id` vazio), o que mantém o jogo longe das suas requisições
  MSXML 4. As leituras no pipe ficam pendentes até existir uma resposta, como o
  leitor overlapped do jogo espera. A sequência inteira leva menos de um segundo:
  não há nada para esperar nem pular.
- **Ids de thread antes de a thread rodar.** A libnesys encontra cada uma das
  suas threads de pipe em uma tabela pelo id que o `_beginthreadex` guardou lá; o
  `CreateThread` agora o grava antes de a thread começar, como o Windows faz (uma
  thread que rodava antes saía, e a inicialização travava na autenticação no
  servidor cerca de uma vez a cada oito).
- **O leitor de cartões NESiCA**, um segundo dispositivo JVS na COM2: entradas de
  uso geral (`0x26`, sem cartão), leitura de cartão (`0x61`) e `0x62`.
- **O iDmacDrv32.dll é cdecl.** Quem chama retira os argumentos da pilha; o HLE
  também os retirava, o que deslocava a pilha (o Gouketsuji sobreviveu a isso por
  sorte).
- **Esperas em handles que não são objetos falham de imediato** (`WAIT_FAILED`),
  como no Windows: o jogo desfaz a conexão com o cliente, que nunca foi aberta,
  esperando pelo seu mutex.
- **Um glifo em branco tem 0 bytes, não é um erro.** O jogo dimensiona os seus
  buffers de texto com `GetGlyphOutlineA`; `GDI_ERROR` para um espaço virava uma
  alocação de 4 GB e um `std::bad_alloc`. O `RaiseException` agora informa o tipo
  C++ lançado e a cadeia de chamadas do guest antes de parar.
- **Detalhes do Windows:** `CreateFontIndirectA`, `GetTextMetricsA`,
  `GetGlyphOutlineA`, `D3DXCreateFontA`, o D3DX de depuração `d3dx9d_42.dll`,
  strings e variants de OLE Automation (`SysAllocString`, `VariantClear`, ...),
  chamadas de named pipe, `lstrlenW`, `IsDBCSLeadByte`.
- **Shift-JIS.** As linhas de status da tela de inicialização são strings
  Shift-JIS, divididas com `IsDBCSLeadByte` e desenhadas caractere por caractere
  com `GetGlyphOutlineA`. O jogo vê a code page 932, como no Windows japonês do
  gabinete (`cp932.c`).
- **Logos em BMP.** O modo attract carrega as telas de logo a partir de BMPs de
  24 bits com `D3DXCreateTextureFromFileExA`. O D3DX só lia DDS e PNG até a 0.7.7:
  os carregamentos que falhavam deixavam ponteiros de textura inválidos na lista
  do jogo, e o modo attract travava depois de cerca de dois minutos e meio
  (descoberto com o KOF '98 UM Final Edition, feito da mesma forma:
  [a página dele](Game-KOF-98-UM-FE.md)).

## Problemas conhecidos {#known-issues}

- A tela de inicialização informa que o controle exclusivo do NESiCA não pôde ser
  processado (NESiCAの排他制御が処理できませんでした), e depois inicia
  normalmente. Essa etapa lê o id do cartão do cliente NESiCAxLive, que informa
  que não há cartão: com um, o jogo seguiria para requisições XML pelo MSXML 4,
  que o runtime não tem.
- Os rankings e os outros recursos de rede do NESiCAxLive ficam offline.
