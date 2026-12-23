<!-- translated from docs/Debugging.md at bcb3efa -->

# Depuração

> **Tradução de 2026-12-20.** Esta página pode estar desatualizada: a [página em inglês](../Debugging.md) é a referência mais precisa e atual. <!-- i18n-notice -->

Os switches `X2_*` estão no [fim desta página](#switches); antes deles,
os métodos que encontraram bugs reais.

## Crashes e comportamento errado {#crashes-and-wrong-behaviour}

| Sintoma | Onde procurar |
|---|---|
| "unimplemented import DLL!Name" | Implemente-o na tabela `hle/*.c` correspondente (`-vv` lista todos no carregamento). |
| "jump to unknown guest address" | Código alcançado só por uma tabela que a descoberta não encontrou. Descubra quem grava o endereço, ensine o padrão ao `discover.rs` ou passe `--entry 0xADDR`. |
| Pilha desbalanceada / convenção de chamada errada | Instrumente o C gerado com verificações do esp em torno de cada chamada. |
| Texturas procedurais viram grades de 0/255 | Uma função chamada cujas flags o chamador lê passou despercebida pelo `analyze_flag_exports` (helpers x87 da CRT do MSVC). |
| "the game called DebugBreak" | Muitas vezes uma verificação `/RTC` do MSVC falhando (`_RTC_CheckEsp`, `failwithmessage`). Veja o que a verificação compara antes de culpar o HLE. |
| "guest memory fault at guest address 0000000x" | Um ponteiro do guest que na verdade é um índice ou handle. O handler de falhas imprime o backtrace do host; simbolize-o. No Android, use o arquivo `.sym` sem strip e o endereço base implícito no frame do `on_fault`. |
| I/O ERROR / sem entradas | Siga a própria thread de E/S do jogo: o que ela escreve, o que ela espera, o que o parser de respostas dela aceita. |
| Spinlock trava só no ARM | Suposições sobre a ordenação de memória do x86; veja `X2_TSO`. |
| Uma thread worker nunca acorda (sem som, um carregador travado) | Pegue backtraces do guest (`X2_BT=<secs>`) e resolva o import em que ela espera (`table.c`). Handshakes de auto-suspensão / resume e timers de `PulseEvent` precisam da semântica exata do Windows. |
| "cannot allocate guest stack" depois de um tempo | Threads são criadas e nunca recuperadas (timers `timeSetEvent` de disparo único são threads). As pilhas são liberadas quando uma thread termina; procure outras alocações por thread. |
| Falhas "at 0x0" numa thread Java no Android | As verificações implícitas de null do ART, não nossas. O handler só reporta falhas no nosso módulo ou em threads do guest. |

## Gráficos {#graphics}

- **Tela preta enquanto há draws.** Use `X2_DRAWLOG=<frame>` e procure
  um corpo de vertex shader vazio. Confira o pixel do alvo depois de cada draw, e
  se o jogo copia sua cena com `StretchRect`.
- **Inspecionando shaders e texturas.** `X2_SHADERLOG=<id>` imprime um
  shader traduzido, `X2_DUMPTEX=<id>` despeja uma textura, e F9 registra todos os
  draws do próximo frame.
- **Effects compilados.** `build/tools/fxdump [-v] game.exe` lista todos os
  effects D3DX embutidos: parâmetros, passes, estados, tabelas de constantes e
  preshaders.
- **Varrendo bytecode de shader.** O bytecode pode conter comentários com o seu próprio
  token END (preshaders), então sempre pule os comentários.
- **Geometria no lugar errado ou faltando.** Registre alguns vértices do draw
  (posição, cor, coordenadas de textura) e as constantes que o
  vertex shader lê. Posições como -0.5, 15.5, 31.5 são coordenadas de tela
  pré-transformadas do D3D9, que não passam pelo vertex shader.
- **O que uma textura realmente contém.** `X2_DUMPTEX=<id>@<frame>` a despeja, e
  `X2_UPLOADLOG=1` lista cada upload com o seu retângulo.

## Recompilador {#recompiler}

- **Testes do lifter.** Verifique mudanças no lifter com o `tools/lifttest`, que
  compara com o Unicorn.
- **Regenere tudo.** Depois de qualquer mudança no recompilador, regenere todos os
  jogos e compare telas determinísticas pixel a pixel.
- **Natives.** Uma substituição nativa precisa gerar screenshots idênticas pixel a pixel
  às do original com lifting.

## Desempenho {#performance}

Veja [Android e RetroArch](Android-and-RetroArch.md#measuring). Rotinas do guest
muito usadas aparecem como `f_xxxxxxxx` na saída do `X2_PROF`. A espera ativa do próprio
limitador de frames do jogo pode parecer trabalho: ela aparece como tempo em `x2_time_ns`
chamado de um loop de QueryPerformanceCounter.

## Armadilhas das ferramentas {#tooling-pitfalls}

- **`perl -0pi`.** Com `|` ou `.` no padrão, ele já inseriu texto no
  topo de arquivos. Use um editor, ou `sed` em linhas únicas, e confira o
  `git diff`.
- **Nunca passe a saída do `x2recomp` por pipe para o `head`.** O SIGPIPE o interrompe no meio e deixa
  um `gen/` quebrado.
- **Buscando em logs grandes.** O `grep` do shell interativo pode silenciosamente não imprimir
  nada em logs grandes com bytes binários; use `/usr/bin/grep -a`.
- **Comparando screenshots entre builds.** Frames do modo attract com vídeos ou
  fades temporizados variam de uma execução para outra. Faça primeiro duas execuções da mesma build e
  compare só os frames que batem entre elas.

## Switches {#switches}

Variáveis de ambiente, lidas uma vez no início. No Android, coloque-as no
`x2.env` da pasta do jogo (um `KEY=VALUE` por linha); os logs vão para o logcat com a tag `x2`. O
core do RetroArch pega `X2_RENDERER`, `X2_BB_SCALE`, `X2_HD`, `X2_FPS`, `X2_PAD`, `X2_TOUCH`,
`X2_TOUCH_BUTTONS` e `X2_LOG` das suas Core Options em vez do `x2.env`.

| Variável | Efeito |
|---|---|
| `X2_LOG=0..3` | nível de log (o mesmo que -v/-vv/-vvv) |
| `X2_ACP=932` / `1252` | a code page ANSI que os jogos veem: 932 (Shift-JIS, como no Windows japonês dos gabinetes) para KOF 2002 UM e Gouketsuji, 1252 (Latin-1) para os outros (`cp932.c`) |
| `X2_SHOT=f1,f2,...` `X2_SHOT_PATH=x.png` `X2_SHOT_EXIT=1` | salva frames como PNG |
| `X2_SHOT_WINDOW=1` | as screenshots capturam a janela (com os overlays; só GL) |
| `X2_STATE_AT=s600,l900,...` | salva (`s`) ou carrega (`l`) um state quando a contagem de frames atinge cada número (player) |
| `X2_STATE_PATH=file` | o arquivo de state do player (padrão: `states/<game>.state` na pasta de dados dele) |
| `X2_FPS=1` | começa com o overlay de FPS ligado |
| `X2_FRAME_CLOCK=0` | os relógios do guest (QueryPerformanceCounter, timeGetTime, GetTickCount) em tempo real puro; por padrão eles avançam pelo menos 1/60 s de um Present para o próximo, para que os limitadores de frames dos próprios jogos não briguem com o ritmo do runtime |
| `X2_WAKE_ALL=1` | toda mudança num objeto de espera (SetEvent, ReleaseSemaphore, ...) acorda todas as threads esperando, como antes dos despertares direcionados (comparações A/B) |
| `X2_RING_SPILL=0` | Vulkan: um ring de upload cheio espera pela GPU (como antes) em vez de continuar num novo ring |
| `X2_HEAP_MID=0` | core libretro (ELF): blocos de 4-256 KB vindos do alocador do sistema em vez dos chunks por classe de tamanho liberáveis da instância (A/B) |
| `X2_TOUCH=0/1` | controle de toque na tela desligado / ligado |
| `X2_TOUCH_BUTTONS=neogeo` / `1=a,2=c,5=b,6=d` | botões do controle de toque: sem definir, o layout do jogo; `neogeo` A B C D em uma fileira (não no SSF4); ou os slots 1-4 (fileira de cima) e 5-8 (de baixo), cada um apertando teclas como em `X2_PAD` |
| `X2_PAD=south=b,east=ab,...` | botões do gamepad (south east west north l1 r1 l2 r2 l3 r3 back start misc p1-p4, e b0-b31 num controle que o SDL não tem mapeado) → botões do gabinete (qualquer de a-f = A-F do KOF, 1-6 = SHOT1-6 do gabinete, t teste, v serviço, k ficha (segurado: teste), s Start, `-` para nenhum; cada jogo tem um padrão, e em todos back = k e start = s); veja `runtime/src/padmap.h` e [Controles](Controls.md#cabinets-and-arcade-encoders) |
| `X2_PLAYER1=<name>` / `X2_PLAYER2=<name>` | o controle que cada jogador usa, pelo nome (sem diferenciar maiúsculas, um nome contendo o outro; `x2-player --list-pads` os lista), ou `keyboard` para nenhum; sem definir, ou desconectado: o 1º / 2º conectado. Só no player SDL (o RetroArch atribui os controles às portas por conta própria) |
| `X2_PAD2=...` | o layout do jogador 2 (segundo controle, teclas do jogador 2 no teclado), mesma sintaxe do `X2_PAD`, por cima do padrão do jogo; sem definir: o jogador 2 usa o `X2_PAD` |
| `X2_KEYS=1west=KeyQ,2start=Enter,...` | teclas do teclado (player standalone): `<player 1 or 2><action>=<key>`, ações up down left right start coin e os botões do controle south east west north l1 r1 l2 r2 l3 r3 (que então apertam o que o `X2_PAD` diz); teclas com os nomes que os navegadores usam (KeyboardEvent.code: KeyA, Digit1, ArrowUp, Numpad4, Semicolon), `-` para nenhuma; muda entradas isoladas dos padrões em [Controles](Controls.md) |
| `X2_PADLOG=1` | registra cada mudança nos botões do controle e o que eles apertam no gabinete: o core do RetroArch registra as direções e os botões do RetroPad que o frontend informa, o player standalone e o app Android os botões de gamepad do SDL (south, west, l1, l2 ...) e o nome do controle (encontra remapeamentos que movem botões; comparado com `adb shell getevent -lt`, toques ou movimentos que o frontend dividiu ou descartou) |
| `X2_INPUT="600:c,606:-,700:s"` | entrada automatizada (c ficha, s start, udlr, a b x y 5 6 = SHOT1-6 do gabinete (KOF: A C - B D -), t teste, v serviço, p captura do F9; maiúsculas C S U D L R A B X Y = jogador 2) |
| `X2_DRAWLOG=<frame>[-<last>]` | registra todos os draws desses frames (GL: também `X2_DRAWLOG_VERTS=<n>`, os primeiros n vértices de cada draw como floats e hex; `X2_DRAWLOG_PX=x,y[,x,y...]`, até 4 pixels do alvo informados depois de cada draw, padrão 640,360, como o glReadPixels os lê) |
| `X2_SHADERLOG=<id>` / `X2_DUMPTEX=<id>[@frame]` `X2_DUMPDIR=dir` | imprime um shader traduzido / despeja uma textura (`tex<id>-f<frame>.png`) |
| `X2_SHADER_DUMP=<dir>` | salva todos os shaders que o jogo cria (`<hash>.vs.tok` / `.ps.tok`) para o `build/tools/shadertest <glsl\|essl\|msl> <dir> <out>`, que traduz todos offline (msl: cada um verificado pelo compilador Metal). São dados do jogo: nunca faça commit deles |
| `X2_GLPROF=1` / `X2_UPLOADLOG=1` | tempo de replay por tipo de comando / log de uploads de texturas e buffers |
| `X2_PACELOG=1` | ritmo dos frames (intervalos de despertar, trabalho do guest por frame) a cada 120 frames; o Vulkan também registra um frame reproduzido acima de 100 ms (`X2_PACELOG=<ms>`: acima desse valor; no máximo um por segundo) com a espera pelo frame anterior da GPU, o tempo por tipo de comando, os MB de upload e os flushes do ring; o Metal registra cada pipeline que levou mais de 2 ms, com a compilação de shader ou a espera dentro dele (o Vulkan registra esses sempre) |
| `X2_MTL_EARLY=0` | Metal: compila cada shader no primeiro draw que precisa dele, um de cada vez, em vez de em lotes em segundo plano conforme o jogo os cria (o padrão desde que foram medidas travadas de compilação de shader de até 2 s nas primeiras partidas) |
| `X2_MTL_COLD=1` | Metal: dá aos pontos de entrada dos shaders de cada execução um nome próprio, para que o cache de shaders do macOS falhe como numa primeira partida; com `X2_PACELOG=1` (cada pipeline acima de 2 ms com seu tempo de shader, e um total a cada 120 frames) mede o que um jogador novo vê |
| `X2_PREBUILD=0` | Vulkan: cria cada pipeline faltando no seu draw, um de cada vez. Por padrão, um draw sem pipeline varre o resto do seu frame, prevê os pipelines dos outros draws a partir do estado gravado e cria os que faltam juntos em threads worker (as travadas de uma cena viram uma só; a Mali os compila um de cada vez de qualquer forma) |
| `X2_DXT_GPU=0` / `X2_LAZY_UPLOAD=0` | Vulkan: decodifica de novo as texturas DXT na CPU (padrão: na GPU, para GPUs sem S3TC) / envia todas as texturas de uma vez (padrão: uploads para texturas que nenhum draw leu ainda esperam, alguns MB por frame, até que algo as leia) |
| `X2_DXT_CHECK=1` | Vulkan: lê de volta cada textura DXT que a GPU decodifica e compara com o decodificador da CPU, registrando os texels diferentes ("dxt check: ..."); lento |
| `X2_GPUTIME=1` / `=2` | tempo de GPU por frame / por passe de render target (timer queries; Metal: só `=1`, a partir dos tempos dos command buffers) |
| `X2_AB=<frames>` `X2_AB_TEST=pipeline\|mediump` | alterna um experimento a cada `<frames>`; `X2_GPUTIME=1` e `X2_PACELOG=1` então informam as duas metades das mesmas cenas |
| `X2_PROF=<secs>` `X2_PROF_OUT=file` | profiler por amostragem das threads do runtime (1 ms); os offsets são resolvidos com o `typex2_libretro_android.so.sym` sem strip |
| `X2_PROF_SLOW=<ms>` | com `X2_PROF`: registra os endereços mais ocupados da thread do guest em cada frame cujo trabalho do guest levou pelo menos `<ms>` (frames longos ocasionais) |
| `X2_CSPROF=1` | as critical sections em que as threads esperam mais, com o que o dono estava fazendo |
| `X2_PIPELINE=0` | libretro: lockstep estrito em vez de um frame em andamento (um frame a menos de latência, quedas quando guest + replay + GPU passam de um frame) |
| `X2_REPLAY_THREAD=0` | libretro, Vulkan: reproduz os frames do jogo dentro do `retro_run` em vez de numa thread própria (o padrão: o replay então se sobrepõe às esperas de vídeo e áudio do RetroArch) |
| `X2_LIMITER=1` | libretro, Gouketsuji: mantém o limitador de frames do próprio jogo (por padrão o core o desliga: ele briga com o relógio do RetroArch) |
| `X2_PS_MEDIUMP=0` | GLES: pixel shaders com precisão total (padrão fp16) |
| `X2_DXT565=0` | sem S3TC, decodifica DXT1 opaco para RGBA8 em vez de RGB565 |
| `X2_PRIO=0` | ignora o SetThreadPriority do jogo (padrão: threads HIGHEST / TIME_CRITICAL ficam com os núcleos rápidos) |
| `X2_WORKERS=little` | mantém as outras threads do guest nos núcleos pequenos |
| CMake `-DX2_ASAN=ON` | AddressSanitizer no runtime |
| `X2_BT=<secs>` `X2_PEEK=addr,...` | backtraces periódicos do guest (com as critical sections que cada thread segura ou espera, e o dono da que está sendo esperada) / leituras de memória |
| `X2_TRACE_READS=1` | registra as leituras de arquivos (passe os offsets para o `arc locate`) |
| `X2_CALL="addr:args"` (+ `X2_POKE`, `X2_CALL_DELAY`) | chama uma função do guest |
| `X2_GIL=1` | serializa as threads do guest |
| `X2_RENDERER=gl` / `metal` / `vulkan` | o renderizador. Linux e Windows: Vulkan por padrão no player standalone e no core do RetroArch (o core pega as funções Vulkan do RetroArch, `X2_VK_LOAD`, então também carrega num computador sem driver Vulkan, onde a opção do core Renderer definida como OpenGL o mantém em GL); `gl` seleciona OpenGL 3.3. Android: Vulkan por padrão (`gfx/gfx_vk.c`, Vulkan 1.3, shaders compilados para SPIR-V pelo `gfx/glsl_spv.c`; o app, e o core do RetroArch pelo driver Vulkan do RetroArch, para o qual ele muda sozinho quando a troca de driver está ligada); `gl` seleciona OpenGL ES (o app também volta para ele sem Vulkan 1.3). macOS: Metal por padrão (`gfx/gfx_metal.m`, app standalone; GL se não houver dispositivo Metal), `gl` para OpenGL 3.3. Vulkan: `X2_GPUTIME=1` (ms de GPU por frame), `X2_PS_MEDIUMP=0`, `X2_DXT565=0` como no GL. Vulkan e Metal também desenham os overlays de FPS e de toque. Metal: os frames determinísticos de regressão batem com o GL pixel a pixel. `X2_DRAWLOG`, `X2_DUMPTEX` (BGRA8 / R8), `X2_SHADERLOG` (imprime MSL) e `X2_UPLOADLOG` funcionam com ele |
| `X2_VK_VALIDATE=1` | Vulkan, player standalone (Windows, Linux, o app Android): a camada de validação da Khronos com validação de sincronização, com as mensagens no nosso log ("vulkan validation ..."; cada id de mensagem no máximo 3 vezes, 500 no total). Precisa da camada: no Windows / Linux, o [Vulkan SDK](https://vulkan.lunarg.com/sdk/home); no Android, o app de debug com `libVkLayer_khronos_validation.so` (release `android-binaries` da Khronos) copiado para a pasta de dados dele via `run-as` e `settings put global enable_gpu_debug_layers 1`, `gpu_debug_app com.typex2.recomp.dev`, `gpu_debug_layers VK_LAYER_KHRONOS_validation` (apague os três depois). Várias vezes mais lento |
| `X2_VSYNC=1` / `X2_NOPRESENT=1` | apresentação com vsync / nunca apresenta (execuções headless, janela oculta; adicione `SDL_AUDIO_DRIVER=dummy` para silêncio) |
| `X2_BB_SCALE=n` | renderiza o backbuffer em n× (padrão: o maior múltiplo que cabe em 1280×1024, então jogos 640×480 ficam em 2×; Gouketsuji 1×, já que monta seus sprites na própria resolução) |
| `X2_HD=0` / `=1` | jogos Type X2 no modo SD (640×480) ou HD (1280×720 / 1280×768); padrão HD, exceto Samurai Shodown: Edge of Destiny no Android (SD). Os jogos tiram o HD da primeira função na lista de recursos da placa de E/S, então para o SD a placa emulada lista primeiro as entradas de ficha. SSF4 AE, BlazBlue CT e Samurai Shodown EoD montam uma imagem 4:3 em SD; KOF XII (16:9), BlazBlue CS e Persona 4 Arena (5:3) desenham sua imagem widescreen entre faixas, e os front ends mostram só essa faixa (`x2_picture_height`). O KOF XIII só tem 1280×768, os outros jogos só 640×480 |
| `X2_ASPECT=stretch` / `4:3` / `16:9` | o formato da imagem na janela: esticada para preenchê-la, ou um formato fixo; padrão o formato da própria imagem (os três renderizadores, `gfx_present_fit`; não no core do RetroArch, onde vale a configuração de proporção do próprio RetroArch) |
| `X2_DISPLAY_MODE=640x480[@60]` | a tela cheia muda a tela para o modo mais próximo que ela tiver (um CRT na resolução do jogo); padrão o modo da área de trabalho |
| `X2_EXCLUSIVE=0` | Windows, OpenGL: tela cheia sem um modo de tela escolhido como janela sem bordas cobrindo a tela (padrão: tela cheia exclusiva no modo da área de trabalho; drivers AMD antigos piscam com a janela sem bordas, [#19](https://github.com/PabloVSouza/typex2-recomp/issues/19)) |
| `X2_DISCORD=0` | sem Rich Presence do Discord (player de desktop: por padrão o jogo e o tempo de jogo aparecem no perfil de quem estiver com o app de desktop do Discord aberto, pelo socket / pipe local dele; `discord.c`); o launcher grava isso em Configurações → Geral. Também desligado com `X2_NOPRESENT` |
| `X2_FULLSCREEN=1` | x2-player iniciado sem `--game-lib` (veja [Launcher](Launcher.md#playing-without-the-launcher)): começa em tela cheia, como o `-f` faz; o launcher o grava nas configurações que mantém para esse caso |
| `X2_DATA=<folder>` | A pasta de dados do launcher, para o launcher e para o x2-player iniciado sem `--game-lib` (o player também aceita `--data <folder>`); padrão: portátil, escolhida ou a pasta de dados de apps do sistema ([A pasta de dados](Launcher.md#the-data-folder)) |
| `X2_SCENE_SCALE=<0.5-1>` | opcional: renderiza os próprios render targets e depth buffers do jogo (a cena 3D e seus efeitos) nessa fração do tamanho, para menos trabalho de GPU; os do tamanho do backbuffer (HUD, passes de tela cheia) e os pequenos mantêm o seu. Samurai Shodown EoD em HD no tablet de teste: `0.75` mantém 60 fps (GPU 12.7 ms contra 16.5) |
| `X2_NO_S3TC=1` | decodifica texturas DXT na CPU (padrão em GPUs sem S3TC) |
| `X2_FONT=file.ttc` | fonte para texto GDI onde o CoreText não está disponível (padrão: Noto Sans CJK) |
| `X2_AUDIOLOG=1` | nível de pico do áudio a cada 2 s |
| `X2_AUDIO_DUMP=<file.wav>` | grava tudo o que o jogo mixa (som, vídeos, música) num WAV estéreo float de 32 bits; legível mesmo quando a execução é morta. Meça com o `astats` do ffmpeg |
| `X2_SOUNDFONT=<file.sf2>` | a SoundFont General MIDI para música MIDI (DirectMusic: Chaos Breaker) em vez da embutida na build do jogo |
| CMake `-DX2_FN_TRACE=ON` / `-DX2_WATCH=ON` + `X2_WATCH=lo-hi` | rings de entrada de funções / watchpoints de escrita |
| CMake `-DX2_TSO=0/1/2` | ordenação de memória do guest no ARM: nenhuma / TSO completo / só release stores (padrão no Android) |
| CMake `-DX2_GEN_OPT=n` | nível de otimização do código gerado (padrão 2 no Android, 1 no desktop) |
