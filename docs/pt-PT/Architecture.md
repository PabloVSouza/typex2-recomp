<!-- translated from docs/Architecture.md at dbe9f70 -->

# Arquitetura

> **Tradução de 2026-12-18.** Esta página pode estar desatualizada: a [página em inglês](../Architecture.md) é a referência mais exata e atual. <!-- i18n-notice -->

```
game.exe ──x2recomp──► games/<id>/gen/*.c ──clang──► x2gen_<id> (objects) ─┬─► x2-<id> (desktop executable)
                                                                           ├─► x2-<size>-<entry>.so (game pack for the Android app)
runtime/ (C): memory, threads, Win32/D3D9/DSound/DirectShow,               └─► typex2_libretro (all games)
              JVS I/O, GL renderer; SDL3 or libretro platform layer
```

## Recompilador (`recompiler/`, Rust, Capstone) {#recompiler-recompiler-rust-capstone}

1. **Descoberta** (`discover.rs`). Uma descida recursiva a partir do ponto de
   entrada, das exportações, dos ponteiros de código relocalizados e de
   padrões de tabela conhecidos encontra todas as funções.
   - Os descritores `_trandisp` do CRT do MSVC tornam-se pontos de entrada.
   - Os intervalos entre funções conhecidas são experimentados como
     candidatos, uma vez cada.
   - O código que a descoberta ainda não encontra aparece durante a execução
     como "jump to unknown guest address". Passe `--entry 0xADDR`, ou ensine o
     padrão à descoberta.
2. **Tradução** (`lift.rs`, SSE e MMX em `lift_vec.rs`). Cada função x86 torna-se uma função C.
   - **Registos e flags.** Os registos gerais e o EFLAGS são variáveis locais
     de C; o compilador elimina os cálculos de flags que não são usados.
   - **FPU e vetores.** O x87 é modelado com doubles; SSE e MMX usam unions.
   - **Chamadas.** As chamadas diretas são chamadas C; as indiretas passam
     pelo dispatcher do runtime.
3. **Análise de flags** (`Lifter::analyze_flag_exports`):
   - *Exportadores de flags* são funções chamadas cujas flags o chamador lê,
     como os auxiliares x87 do CRT do MSVC.
   - *Importadores de flags* são funções que leem flags definidas pelo seu
     chamador, como o `_RTC_CheckEsp` do `/RTC` do MSVC. Os seus chamadores
     guardam as flags antes da chamada, e a função chamada recarrega-as à
     entrada.
4. **Nativas e patches.**
   - Rotinas de biblioteca muito usadas, reconhecidas pelos seus bytes, são
     substituídas por versões em C em `runtime/src/natives.c`: o
     `inflate_fast` da zlib, um preenchimento de bytes e os dois expansores
     RLE de sprites do BlazBlue.
   - Patches de bytes corrigem comportamentos que ficam errados sob o runtime,
     como a espera ativa do limitador de frames do SSF4.
   - `--no-natives` traduz antes o código original.
5. **A saída** vai para `games/<id>/gen/`: `funcs_*.c`, `funcs.h`, `table.c`
   e `report.txt`, que lista as instruções não suportadas. Dados lidos por
   engano como código aparecem aí como `outsb` / `insd` / `aas`, o que é
   inofensivo.

`tools/lifttest` executa o lifter face ao Unicorn como teste diferencial.

## Runtime (`runtime/`, C11) {#runtime-runtime-c11}

| Parte | Ficheiros |
|---|---|
| Memória do guest: 4 GiB reservados, carregamento do PE, ligação das importações | `mem.c`, `loader.c` (`hle_modules[]` associa nomes de DLL a tabelas) |
| Threads, sincronização, o dispatcher das chamadas indiretas | `thread.c`, `dispatch.c`, `hle/k32_sync.c` |
| Win32 | `hle/k32_*.c`, `hle/user32.c`, `hle/gdi32.c`, ... |
| Direct3D 9, D3DX, efeitos | `hle/d3d9.c`, `hle/d3dx9.c`, `hle/d3dx_effect.c`, `gfx/fx.c` |
| Tradução de shaders | `gfx/sm3_glsl.c` (bytecode → GLSL / MSL / Vulkan GLSL), `gfx/d3dasm.c` (assembly, ps_1_x → ps_2_0), `gfx/hlsl_glsl.c` (código HLSL), `gfx/glsl_spv.c` (Vulkan GLSL → SPIR-V, sem compilador externo) |
| Pipeline de função fixa | `gfx/ffp.c`: FVF → declaração de vértices, formato de vértices e estados das texture stages → bytecode vs_2_0 / ps_2_0 gerado (em cache por estado em `hle/d3d9.c`); as suas constantes vivem em registos reservados (c248-c252, ps c222), que voltam a receber os valores do próprio jogo antes do seu draw seguinte com shader |
| Renderer | `gfx/gfx_gl*.c`: comandos gravados em cada frame pelo guest e reproduzidos na thread da plataforma |
| Som, vídeos | `hle/dsound.c`, `hle/dmusic.c` (música MIDI), `hle/xact.c`, `hle/dshow.c`, `video_ffmpeg.c` |
| Entradas | `jvs.c` (a placa), `padmap.c` (comandos, `X2_PAD`, `X2_INPUT`) |
| Front ends | `platform_sdl.c` (autónomo), `platform_libretro.c` (core), `boot.c` (arranque partilhado) |
| Profiling | `prof.c` (`X2_PROF`), temporizadores de ritmo / GPU nas camadas de plataforma |

As funções HLE seguem um padrão:
- assinatura `static void Name(X2Cpu *c)`;
- argumentos lidos com `ARG(n)`, resultado devolvido com `RET(v)`;
- listadas, com o seu número de argumentos stdcall, na tabela `X2Hle` do
  módulo.

## Threads e frames {#threads-and-frames}

- **Threads do guest.** Cada thread do guest é uma thread do anfitrião, e
  correm em paralelo.
- **Frames.** A thread principal do jogo grava cada frame. Na app autónoma, a
  thread da plataforma reprodu-lo com o renderer (Metal, Vulkan ou GL). No
  core, `retro_run` reproduz e marca o ritmo do guest, com um frame em curso:
  o guest calcula o frame N+1 enquanto o RetroArch mostra o frame N.
- **Terminar uma sessão.** As threads do guest não podem ser destruídas. Ao
  descarregar o libretro, ficam paradas na sua chamada de importação
  seguinte; o espaço do guest é remapeado como inacessível (páginas
  libertadas), tal como os blocos do heap de 4 KB ou mais nas plataformas ELF
  (`heap.c`, o core ligado com `--wrap=malloc,...`). Uma thread parada que lhes
  toque provoca uma falha e continua parada.
- **Trocar de jogo.** O estado do runtime é global, por isso cada jogo depois
  do primeiro corre numa instância nova da biblioteca do core (Android:
  `ANDROID_DLEXT_FORCE_LOAD`; noutros sistemas, uma cópia temporária), e os
  pontos de entrada `retro_*` da instância que o RetroArch carregou
  reencaminham para ela.
- **Reinício.** O mesmo: o jogo reinicia numa instância nova. O RetroArch
  mantém o seu contexto de vídeo durante um reinício, por isso a instância em
  execução começa por destruir os seus objetos Vulkan e libertar a memória
  deles (`gfx_vk_release`), a nova assume o contexto em vez de pedir um, e a
  instância substituída reencaminha para ela os callbacks de contexto do
  RetroArch.

## Estados gravados {#save-states}

`savestate.c`; o ponto de vista dos jogadores está em
[Estados gravados](Save-States.md).

- **O que um estado contém.** O código gerado guarda os registos do guest no
  `X2Cpu` da thread em torno de cada chamada, por isso, numa chamada de
  importação, o estado do guest de uma thread é o seu `X2Cpu` mais a memória
  do guest. Um estado contém:
  - todas as páginas do guest alocadas, e o mapa de regiões e as listas do
    heap;
  - os registos de cada thread;
  - a tabela de handles: eventos, mutexes e semáforos com o seu estado, e
    ficheiros com o seu caminho e posição;
  - as contagens de referências dos objetos COM;
  - o estado do dispositivo D3D9, a reprodução dos buffers DirectSound e o
    relógio do guest.
- **O que não pode conter.** Cada função do guest em que uma thread se
  encontra é um frame C na sua pilha do anfitrião. Por isso, um estado só é
  restaurado em threads cujas pilhas do anfitrião contenham a mesma cadeia de
  frames de código gerado (endereços de retorno, comparados relativamente ao
  módulo). Os objetos do anfitrião por trás dos handles e dos objetos COM
  (texturas, buffers) também não são guardados: um estado precisa da
  execução que o criou. Os objetos libertados depois de um estado ser criado
  são mantidos durante algum tempo (até 4096 objetos `keep`; a sua memória do
  guest é libertada como habitualmente), para que o carregamento os possa
  trazer de volta.
- **Parar as threads.** Cada thread tem de parar num ponto reproduzível, ou
  nenhum carregamento as encontraria onde o estado as tem.
  - A thread que apresenta os frames só para no Present (`gfx_present`,
    também dentro das suas esperas pelo renderer e pelo front end). Pode aí
    deter secções críticas.
  - As outras continuam a correr até ela ter parado, já que pode precisar
    delas para o seu frame. Depois param onde esperam, sem deter nenhuma
    secção.
  - Uma thread bloqueada à entrada de uma secção conta como parada. A sua
    cadeia é registada antes de bloquear.
  - Um carregamento espera que cada thread chegue à cadeia e às secções que
    tem no estado. Um worker noutro ponto volta a ser tentado em frames
    posteriores.
- **Front ends.** O player grava para um ficheiro a partir de uma thread
  worker (F5 / F7, `X2_STATE_AT`). O core serializa em memória na thread do
  RetroArch. Declara `SINGLE_SESSION` e recusa um estado por frame (rewind,
  run-ahead).

## O core libretro {#the-libretro-core}

- **Ligação.** O código gerado de todos os jogos é parcialmente ligado num
  único objeto com símbolos localizados. Um descritor `X2GameTables` por jogo
  identifica o jogo.
- **Escolher o jogo.** O core escolhe o jogo a partir do cabeçalho PE do
  `game.exe` que recebe.

## Limites {#limits}

- **Os estados gravados** só carregam na execução que os criou, no mesmo
  ecrã, e não durante vídeos (ver acima).
- **As exceções estruturadas** (`RaiseException`, `throw` de C++) não são
  entregues ao guest.
- **Ordenação de memória.** As threads do guest correm verdadeiramente em
  paralelo. Em ARM, as escritas partilhadas do guest (fora da pilha) são
  escritas com semântica release (e as leituras acquire, com `X2_TSO=1`),
  para que o código que depende da ordenação do x86 (os spinlocks dos jogos)
  continue correto.
- **O texto GDI** no Android usa o stb_truetype: os pesos carregados só são
  engrossados em um pixel, por isso parecem mais leves do que no macOS
  (CoreText).
- **Efeitos D3DX:** `Get*Array`, os blocos de parâmetros e `CloneEffect` não
  estão implementados e param com um erro identificado se um jogo os chamar.

Os problemas de cada jogo estão na página do jogo
([Estado dos jogos](Game-Status.md)).
