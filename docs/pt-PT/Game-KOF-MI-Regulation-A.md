<!-- translated from docs/Game-KOF-MI-Regulation-A.md at 733af81 -->

# The King of Fighters: Maximum Impact Regulation A

> **Tradução de 2026-12-23.** Esta página pode estar desatualizada: a [página em inglês](../Game-KOF-MI-Regulation-A.md) é a referência mais exata e atual. <!-- i18n-notice -->

![The King of Fighters: Maximum Impact Regulation A, a correr no typex2-recomp](../images/kofmira.jpg)

| | |
|---|---|
| Placa | Type X2 (2007, SNK Playmore) |
| id em `games/` | `kofmira` |
| Estado | **Jogável** no macOS e na app Android: vídeo de abertura, demo attract, menu de teste, seleção de personagens e combates. No RetroArch, combates (com script: três personagens, cores e ordem) a 60 fps. |
| Executável | `game.exe` (PE32, imagem de 28 MB; motor RenderWare; dados em `data/`, `diskimg/`) |
| SHA-256 testado | `cc40c926e19f17dd373c87a3d83120cb6c22c2f3ca9b492e28a6178813f6256f` (`game.exe`); ver [executáveis testados](Game-Status.md#tested-executables) |
| Resoluções | 640×480 |

## Controlos {#controls}

O mesmo painel e esquema predefinido do [KOF XII](Game-KOF-XII.md). O INPUT
TEST do jogo confirma A B C D em SHOT1, SHOT4, SHOT2 e SHOT5 da máquina.

**Menu de teste.** Cima e baixo escolhem, esquerda e direita mudam um valor.
Nas subpáginas (verificado em GAME SETTING), SAVE&EXIT e EXIT só reagem a
**C** (SHOT2 da máquina), não a A, Start nem ao interruptor de teste: com A
não acontece nada. SAVE&EXIT escreve as definições em `OptionData` na pasta
do jogo, lido de novo no arranque.

## O que foi preciso {#what-it-needed}

- **Ritmo dos frames.** O ciclo principal (0x40a8b0) fica em espera ativa em
  `timeGetTime` e corre um frame cada vez que os ms decorridos × 60
  ultrapassam 1000. Contra o relógio do ecrã, isso corria de vez em quando
  dois frames seguidos: no Android, um terço dos frames nos ecrãs de seleção
  e na cena antes do combate chegavam atrasados (12-17 em 120 depois da
  correção). Um patch de bytes em `lift.rs` fá-lo correr um frame por
  passagem.

- **C runtime como DLL.** Liga-se ao `MSVCR80.dll` em vez de trazer a CRT no
  executável. O `hle/msvcrt.c` implementa as suas 93 importações. Duas delas
  (`_acmdln`, `_adjust_fdiv`) são variáveis, que o loader agora associa como
  importações de dados.
- **Direct3D 8.** O jogo renderiza com D3D8. O `hle/d3d9.c` tem uma camada
  D3D8 sobre a implementação D3D9:
  - IDirect3D8 / IDirect3DDevice8 e as vtables D3D8 de texturas e superfícies;
  - vertex shaders a partir de tokens de declaração D3D8 (registos de entrada
    associados por instruções `dcl` inseridas);
  - sampler states definidos através dos texture stage states;
  - `SetIndices` com um vértice base, `CopyRects`;
  - state blocks baseados em tokens.
- **Vídeos em overlay DirectDraw.** O vídeo de abertura é reproduzido numa
  superfície overlay YUY2: o `hle/ddraw.c` fornece as superfícies e o
  flipping. O overlay é desenhado sobre o frame no `Present` e desaparece
  quando o jogo o liberta.
- **Recompilador:**
  - o código numa segunda secção (`PSFD00`, o middleware de vídeo) passa a
    ser descoberto;
  - instruções MMX / SSE2 de saturação, média, multiplicação-soma, pack e
    word-shuffle, usadas pelo descodificador de vídeo;
  - `pushf` / `popf` de 16 bits (uma sondagem de CPUID).
- **Ficheiros:** leitura de WAV com `mmio*`, e caminhos relativos à unidade
  (`C:data\x.bmp`, o sistema de ficheiros do RenderWare).
- **Memória:** as superfícies são libertadas quando são largadas. O jogo cria
  uma superfície de imagem em cada frame.
- **Sons de impacto:** o jogo reproduz cada som a partir de um conjunto de
  buffers duplicados, repetidamente, só com `Play`. Um buffer de disparo
  único que chegou ao fim tem o cursor de volta ao início no DirectSound;
  deixado no fim, mais de metade dos impactos de um combate não tocavam nada
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)). As falhas
  de `mmioOpen` no registo são o jogo a sondar um ficheiro para lá do último
  de cada pasta de sons: não falta nada.

## Problemas conhecidos {#known-issues}

- Android: o vídeo de abertura e o modo attract correm a 60 fps no tablet de testes (RetroArch e a app, Vulkan e GL). Os combates com script no RetroArch (`X2_INPUT`: moeda, start, três personagens com as suas cores, a ordem com A B C) correm a 59.5-60.5 fps com 13-17 frames atrasados em cada 120; os frames da thread do jogo chegam a 15-23 ms, perto do orçamento. O início do combate carrega num frame de cerca de 1 s, e cada membro seguinte da equipa em 0.3-0.5 s: sobretudo o carregamento do próprio jogo.
- Raramente, o efeito branco de defesa (block) é desenhado como uma forma preta durante um instante. Um jogador viu-o
  no Windows tanto com Vulkan como com OpenGL ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12));
  não reproduzido em combates longos com script no macOS, e ainda sem captura de ecrã.
- No C runtime, o `longjmp` e o despacho de exceções C++ / SEH não são
  suportados; param com um erro identificado.
