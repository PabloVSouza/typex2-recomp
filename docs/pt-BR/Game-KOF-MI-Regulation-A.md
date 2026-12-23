<!-- translated from docs/Game-KOF-MI-Regulation-A.md at 733af81 -->

# The King of Fighters: Maximum Impact Regulation A

> **Tradução de 2026-12-23.** Esta página pode estar desatualizada: a [página em inglês](../Game-KOF-MI-Regulation-A.md) é a referência mais precisa e atual. <!-- i18n-notice -->

![The King of Fighters: Maximum Impact Regulation A, rodando no typex2-recomp](../images/kofmira.jpg)

| | |
|---|---|
| Placa | Type X2 (2007, SNK Playmore) |
| id em `games/` | `kofmira` |
| Status | **Jogável** no macOS e no app Android: vídeo de abertura, demo do modo attract, menu de teste, seleção de personagens e lutas. No RetroArch, lutas (automatizadas: três personagens, cores e ordem) a 60 fps. |
| Executável | `game.exe` (PE32, imagem de 28 MB; engine RenderWare; dados em `data/`, `diskimg/`) |
| SHA-256 testado | `cc40c926e19f17dd373c87a3d83120cb6c22c2f3ca9b492e28a6178813f6256f` (`game.exe`); veja [executáveis testados](Game-Status.md#tested-executables) |
| Resoluções | 640×480 |

## Controles {#controls}

Mesmo painel e mesmo layout padrão do [KOF XII](Game-KOF-XII.md). O INPUT TEST
do jogo confirma A B C D nos botões SHOT1, SHOT4, SHOT2 e SHOT5 do gabinete.

**Menu de teste.** Cima e baixo escolhem, esquerda e direita mudam um valor. Nas
subpáginas (conferido em GAME SETTING), SAVE&EXIT e EXIT respondem apenas ao
**C** (SHOT2 do gabinete), não ao A, ao Start ou ao botão de teste: com o A nada
acontece. O SAVE&EXIT grava as configurações em
`OptionData` na pasta do jogo, lido de novo ao iniciar.

## O que foi preciso {#what-it-needed}

- **Ritmo dos frames.** O laço principal (0x40a8b0) fica girando em `timeGetTime`
  e roda um frame cada vez que os ms decorridos × 60 passam de 1000. Contra o
  relógio da tela, isso de vez em quando rodava dois frames seguidos: no Android,
  um terço dos frames nas telas de seleção e na cena antes da luta chegava
  atrasado (12-17 de 120 depois da correção). Um patch de bytes em `lift.rs` faz
  ele rodar um frame por passagem.

- **Runtime do C como DLL.** Ele vincula o `MSVCR80.dll` em vez de trazer o CRT
  dentro do executável. O `hle/msvcrt.c` implementa os seus 93 imports. Dois
  deles (`_acmdln`, `_adjust_fdiv`) são variáveis, que o loader agora vincula como
  imports de dados.
- **Direct3D 8.** O jogo renderiza com D3D8. O `hle/d3d9.c` tem uma camada D3D8
  sobre a implementação do D3D9:
  - IDirect3D8 / IDirect3DDevice8 e as vtables de textura e superfície do D3D8;
  - vertex shaders a partir dos tokens de declaração do D3D8 (registradores de
    entrada vinculados por instruções `dcl` inseridas);
  - sampler states definidos pelos texture stage states;
  - `SetIndices` com um vértice base, `CopyRects`;
  - state blocks baseados em tokens.
- **Vídeos em overlay do DirectDraw.** O vídeo de abertura é reproduzido em uma
  superfície de overlay YUY2: o `hle/ddraw.c` fornece as superfícies e o flipping.
  O overlay é desenhado sobre o frame no `Present` e some quando o jogo o libera.
- **Recompilador:**
  - código em uma segunda seção (`PSFD00`, o middleware de vídeo) agora é
    descoberto;
  - instruções MMX / SSE2 de saturação, média, multiplicação e soma, empacotamento
    e embaralhamento de words, usadas pelo decodificador de vídeo;
  - `pushf` / `popf` de 16 bits (uma sondagem de CPUID).
- **Arquivos:** leitura de WAV com `mmio*`, e caminhos relativos à unidade
  (`C:data\x.bmp`, o sistema de arquivos do RenderWare).
- **Memória:** as superfícies são liberadas quando soltas. O jogo cria uma
  superfície de imagem a cada frame.
- **Sons de golpe:** o jogo toca cada som a partir de um conjunto de buffers
  duplicados, de novo e de novo só com `Play`. No DirectSound, um buffer de
  disparo único que tocou até o fim volta o cursor para o início; deixado no fim,
  mais da metade dos golpes de uma luta não tocava nada
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)). As falhas de
  `mmioOpen` no log são o jogo testando um arquivo além do último de cada pasta de
  sons: nada está faltando.

## Problemas conhecidos {#known-issues}

- Android: o vídeo de abertura e o modo attract rodam a 60 fps no tablet de teste (RetroArch e o app, Vulkan e GL). Lutas automatizadas no RetroArch (`X2_INPUT`: ficha, start, três personagens com as suas cores, a ordem com A B C) rodam a 59,5-60,5 fps com 13-17 frames atrasados a cada 120; os frames da thread do jogo chegam a 15-23 ms, perto do limite. O início da luta carrega em um frame de cerca de 1 s, e cada próximo membro da equipe em 0,3-0,5 s: principalmente o carregamento do próprio jogo.
- Raramente, o efeito branco de defesa (block) é desenhado como uma forma preta por um instante. Um jogador o viu
  no Windows tanto com Vulkan quanto com OpenGL ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12));
  não foi reproduzido em lutas automatizadas longas no macOS, e ainda não há captura de tela.
- No runtime do C, o `longjmp` e o despacho de exceções C++ / SEH não são
  suportados; eles param com um erro identificado.
