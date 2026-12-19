<!-- translated from docs/Architecture.md at dbe9f70 -->

# Arquitetura

> **Tradução de 2026-12-18.** Esta página pode estar desatualizada: a [página em inglês](../Architecture.md) é a referência mais precisa e atual. <!-- i18n-notice -->

```
game.exe ──x2recomp──► games/<id>/gen/*.c ──clang──► x2gen_<id> (objects) ─┬─► x2-<id> (desktop executable)
                                                                           ├─► x2-<size>-<entry>.so (game pack for the Android app)
runtime/ (C): memory, threads, Win32/D3D9/DSound/DirectShow,               └─► typex2_libretro (all games)
              JVS I/O, GL renderer; SDL3 or libretro platform layer
```

## Recompilador (`recompiler/`, Rust, Capstone) {#recompiler-recompiler-rust-capstone}

1. **Descoberta** (`discover.rs`). Uma descida recursiva a partir do ponto de entrada,
   dos exports, dos ponteiros de código realocados e de padrões de tabela conhecidos encontra todas as
   funções.
   - Os descritores `_trandisp` da CRT do MSVC viram pontos de entrada.
   - As lacunas entre funções conhecidas são testadas como candidatas, uma vez cada.
   - O código que a descoberta ainda deixa passar aparece em tempo de execução como "jump to unknown
     guest address". Passe `--entry 0xADDR`, ou ensine o padrão à descoberta.
2. **Lifting** (`lift.rs`, SSE e MMX em `lift_vec.rs`). Cada função x86 vira uma função C.
   - **Registradores e flags.** Os registradores gerais e o EFLAGS são variáveis locais do C; o
     compilador remove os cálculos de flags que não são usados.
   - **FPU e vetores.** O x87 é modelado com doubles; SSE e MMX usam unions.
   - **Chamadas.** Chamadas diretas são chamadas C; chamadas indiretas passam pelo
     dispatcher do runtime.
3. **Análise de flags** (`Lifter::analyze_flag_exports`):
   - *Exportadores de flags* são funções chamadas cujas flags o chamador lê, como os
     helpers x87 da CRT do MSVC.
   - *Importadores de flags* são funções que leem flags definidas pelo chamador, como o
     `_RTC_CheckEsp` do `/RTC` do MSVC. Seus chamadores salvam as flags antes da chamada,
     e a função chamada as recarrega na entrada.
4. **Natives e patches.**
   - Rotinas de biblioteca muito usadas, reconhecidas pelos seus bytes, são substituídas por versões
     em C em `runtime/src/natives.c`: o `inflate_fast` da zlib, um preenchimento de bytes
     e os dois expansores RLE de sprites do BlazBlue.
   - Patches de bytes corrigem comportamentos que ficam errados sob o runtime, como a
     espera ativa do limitador de frames do SSF4.
   - `--no-natives` faz o lifting do código original no lugar.
5. **A saída** vai para `games/<id>/gen/`: `funcs_*.c`, `funcs.h`, `table.c`
   e `report.txt`, que lista as instruções não suportadas. Dados lidos por engano como código
   aparecem ali como `outsb` / `insd` / `aas`, o que é inofensivo.

O `tools/lifttest` roda o lifter contra o Unicorn como teste diferencial.

## Runtime (`runtime/`, C11) {#runtime-runtime-c11}

| Parte | Arquivos |
|---|---|
| Memória do guest: 4 GiB reservados, carregamento do PE, vinculação dos imports | `mem.c`, `loader.c` (`hle_modules[]` mapeia nomes de DLL para tabelas) |
| Threads, sincronização, o dispatcher das chamadas indiretas | `thread.c`, `dispatch.c`, `hle/k32_sync.c` |
| Win32 | `hle/k32_*.c`, `hle/user32.c`, `hle/gdi32.c`, ... |
| Direct3D 9, D3DX, effects | `hle/d3d9.c`, `hle/d3dx9.c`, `hle/d3dx_effect.c`, `gfx/fx.c` |
| Tradução de shaders | `gfx/sm3_glsl.c` (bytecode → GLSL / MSL / Vulkan GLSL), `gfx/d3dasm.c` (assembly, ps_1_x → ps_2_0), `gfx/hlsl_glsl.c` (código-fonte HLSL), `gfx/glsl_spv.c` (Vulkan GLSL → SPIR-V, sem compilador externo) |
| Pipeline de função fixa | `gfx/ffp.c`: FVF → declaração de vértices, formato de vértice e estados dos texture stages → bytecode vs_2_0 / ps_2_0 gerado (em cache por estado em `hle/d3d9.c`); suas constantes ficam em registradores reservados (c248-c252, ps c222), que voltam aos valores do próprio jogo antes do próximo draw dele com shader |
| Renderizador | `gfx/gfx_gl*.c`: comandos gravados por frame pelo guest, reproduzidos na thread da plataforma |
| Som, vídeos | `hle/dsound.c`, `hle/dmusic.c` (música MIDI), `hle/xact.c`, `hle/dshow.c`, `video_ffmpeg.c` |
| Entradas | `jvs.c` (a placa), `padmap.c` (controles, `X2_PAD`, `X2_INPUT`) |
| Front ends | `platform_sdl.c` (standalone), `platform_libretro.c` (core), `boot.c` (inicialização compartilhada) |
| Profiling | `prof.c` (`X2_PROF`), timers de ritmo / GPU nas camadas de plataforma |

As funções HLE seguem um padrão:
- assinatura `static void Name(X2Cpu *c)`;
- argumentos lidos com `ARG(n)`, o resultado devolvido com `RET(v)`;
- listadas com a quantidade de argumentos stdcall na tabela `X2Hle` do módulo.

## Threads e frames {#threads-and-frames}

- **Threads do guest.** Cada thread do guest é uma thread do host, e elas rodam em
  paralelo.
- **Frames.** A thread principal do jogo grava cada frame. No app standalone,
  a thread da plataforma o reproduz com o renderizador (Metal, Vulkan ou GL). No core, o `retro_run`
  tanto reproduz quanto dá o ritmo do guest, com um frame em andamento: o guest calcula
  o frame N+1 enquanto o RetroArch mostra o frame N.
- **Encerrando uma sessão.** As threads do guest não podem ser destruídas. Ao descarregar o libretro,
  elas ficam estacionadas na próxima chamada de import; o espaço do guest é remapeado como
  inacessível (páginas liberadas), assim como os blocos de heap de 4 KB ou mais nas plataformas
  ELF (`heap.c`, o core linkado com `--wrap=malloc,...`). Uma thread estacionada
  que toca neles gera uma falha e continua estacionada.
- **Trocando de jogo.** O estado do runtime é global, então cada jogo depois do
  primeiro roda em uma nova instância da biblioteca do core (Android:
  `ANDROID_DLEXT_FORCE_LOAD`; nas outras plataformas uma cópia temporária), e os pontos de entrada `retro_*`
  da instância que o RetroArch carregou repassam as chamadas para ela.
- **Reset.** O mesmo: o jogo reinicia em uma nova instância. O RetroArch mantém
  o contexto de vídeo durante um reset, então a instância em execução primeiro destrói
  seus objetos Vulkan e libera a memória deles (`gfx_vk_release`), a nova
  assume o contexto em vez de pedir um, e a instância
  substituída repassa para ela os callbacks de contexto do RetroArch.

## Save states {#save-states}

`savestate.c`; a visão dos jogadores está em [Save states](Save-States.md).

- **O que um state guarda.** O código gerado salva os registradores do guest no
  `X2Cpu` da thread em torno de cada chamada, então numa chamada de import o estado do guest
  de uma thread é o seu `X2Cpu` mais a memória do guest. Um state guarda:
  - cada página alocada do guest, e o mapa de regiões e as listas do heap;
  - os registradores de cada thread;
  - a tabela de handles: events, mutexes e semáforos com seu estado, e
    arquivos com caminho e posição;
  - as contagens de referência dos objetos COM;
  - o estado do dispositivo D3D9, a reprodução dos buffers do DirectSound e o relógio
    do guest.
- **O que ele não consegue guardar.** Cada função do guest dentro da qual uma thread está é um frame C
  na pilha do host. Por isso um state só é restaurado em threads
  cujas pilhas do host contêm a mesma cadeia de frames de código gerado (endereços de
  retorno, comparados relativos ao módulo). Os objetos do host por trás dos handles e dos
  objetos COM (texturas, buffers) também não são salvos: um state precisa da
  execução que o criou. Objetos liberados depois que um state foi criado são mantidos por
  um tempo (até 4096 objetos `keep`; a memória do guest deles é liberada normalmente),
  para que carregar o state possa trazê-los de volta.
- **Parando as threads.** Toda thread precisa parar num ponto reproduzível,
  senão nenhum carregamento as encontraria onde o state as tem.
  - A thread que apresenta os frames só para no Present (`gfx_present`,
    também dentro das suas esperas pelo renderizador e pelo front end). Ela pode estar com
    critical sections nesse momento.
  - As outras continuam rodando até ela parar, já que ela pode precisar delas
    para o seu frame. Depois elas param onde esperam, sem segurar nenhuma section.
  - Uma thread bloqueada ao entrar numa section conta como parada. Sua cadeia é
    registrada antes de ela bloquear.
  - Um carregamento espera cada thread chegar à cadeia e às sections que ela tem no
    state. Um worker que esteja em outro lugar é tentado de novo em frames seguintes.
- **Front ends.** O player salva num arquivo a partir de uma thread worker (F5 / F7,
  `X2_STATE_AT`). O core serializa em memória na thread do RetroArch. Ele
  informa `SINGLE_SESSION` e recusa um state por frame (rewind,
  run-ahead).

## O core libretro {#the-libretro-core}

- **Linkagem.** O código gerado de cada jogo é linkado parcialmente em um
  objeto com símbolos localizados. Um descritor `X2GameTables` por jogo identifica
  o jogo.
- **Escolhendo o jogo.** O core escolhe o jogo pelo cabeçalho PE do
  `game.exe` que recebe.

## Limites {#limits}

- **Save states** só carregam na execução que os criou, na mesma tela,
  e não durante vídeos (veja acima).
- **Exceções estruturadas** (`RaiseException`, `throw` do C++) não são
  despachadas para o guest.
- **Ordenação de memória.** As threads do guest rodam de fato em paralelo. No ARM, as escritas
  compartilhadas (fora da pilha) do guest são release stores (e as leituras acquire, com
  `X2_TSO=1`), então o código que depende da ordenação do x86 (os spinlocks dos jogos) continua
  correto.
- **Texto GDI** no Android usa stb_truetype: pesos fortes ficam em negrito por
  apenas um pixel, então parecem mais leves do que no macOS (CoreText).
- **Effects D3DX:** `Get*Array`, parameter blocks e `CloneEffect` não estão
  implementados, e param com um erro nomeado se um jogo os chamar.

Os problemas de cada jogo estão na página dele ([Status dos jogos](Game-Status.md)).
