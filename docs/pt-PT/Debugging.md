<!-- translated from docs/Debugging.md at bcb3efa -->

# Depuração

> **Tradução de 2026-12-20.** Esta página pode estar desatualizada: a [página em inglês](../Debugging.md) é a referência mais exata e atual. <!-- i18n-notice -->

As variáveis `X2_*` estão no [fim desta página](#switches); antes delas, os
métodos que encontraram bugs reais.

## Falhas e comportamento errado {#crashes-and-wrong-behaviour}

| Sintoma | Onde procurar |
|---|---|
| "unimplemented import DLL!Name" | Implemente-a na tabela `hle/*.c` correspondente (`-vv` lista-as todas no carregamento). |
| "jump to unknown guest address" | Código alcançado apenas através de uma tabela que a descoberta não encontrou. Descubra quem guarda o endereço, ensine o padrão ao `discover.rs`, ou passe `--entry 0xADDR`. |
| Pilha desequilibrada / convenção de chamada errada | Instrumente o C gerado com verificações do esp em torno de cada chamada. |
| Texturas procedimentais transformam-se em grelhas de 0/255 | O `analyze_flag_exports` não detetou uma função chamada cujas flags o chamador lê (auxiliares x87 do CRT do MSVC). |
| "the game called DebugBreak" | Muitas vezes, uma verificação `/RTC` do MSVC a falhar (`_RTC_CheckEsp`, `failwithmessage`). Veja o que a verificação compara antes de culpar o HLE. |
| "guest memory fault at guest address 0000000x" | Um ponteiro do guest que na verdade é um índice ou um handle. O handler de falhas imprime o backtrace do anfitrião; simbolize-o. No Android, use o ficheiro `.sym` não despojado e o endereço base que se deduz do frame de `on_fault`. |
| I/O ERROR / sem entradas | Siga a própria thread de I/O do jogo: o que escreve, do que está à espera, o que o seu parser de respostas aceita. |
| Bloqueios em spinlocks só em ARM | Pressupostos de ordenação de memória do x86; veja `X2_TSO`. |
| Uma thread worker nunca acorda (sem som, um carregador parado) | Obtenha backtraces do guest (`X2_BT=<secs>`) e identifique a importação em que espera (`table.c`). Os handshakes de auto-suspensão / retoma e os temporizadores `PulseEvent` precisam da semântica exata do Windows. |
| "cannot allocate guest stack" ao fim de algum tempo | São criadas threads que nunca são recuperadas (os temporizadores `timeSetEvent` de disparo único são threads). As pilhas são libertadas quando uma thread termina; procure outras alocações por thread. |
| Falhas "at 0x0" numa thread Java no Android | Verificações implícitas de null do ART, não nossas. O handler só reporta falhas no nosso módulo ou em threads do guest. |

## Gráficos {#graphics}

- **Ecrã preto enquanto há draws.** Use `X2_DRAWLOG=<frame>` e procure um
  vertex shader com corpo vazio. Verifique o pixel de destino depois de cada
  draw, e se o jogo copia a sua cena com `StretchRect`.
- **Inspecionar shaders e texturas.** `X2_SHADERLOG=<id>` imprime um shader
  traduzido, `X2_DUMPTEX=<id>` extrai uma textura, e F9 regista todos os draws
  do frame seguinte.
- **Efeitos compilados.** `build/tools/fxdump [-v] game.exe` lista todos os
  efeitos D3DX incorporados: parâmetros, passes, estados, tabelas de
  constantes e preshaders.
- **Percorrer bytecode de shaders.** O bytecode pode conter comentários com o
  seu próprio token END (preshaders), por isso salte sempre os comentários.
- **Geometria fora do sítio ou em falta.** Registe alguns vértices do draw
  (posição, cor, coordenadas de textura) e as constantes que o vertex shader
  lê. Posições como -0.5, 15.5, 31.5 são coordenadas de ecrã pré-transformadas
  do D3D9, que contornam o vertex shader.
- **O que uma textura contém realmente.** `X2_DUMPTEX=<id>@<frame>`
  extrai-a, e `X2_UPLOADLOG=1` lista cada envio com o seu retângulo.

## Recompilador {#recompiler}

- **Testes do lifter.** Verifique as alterações ao lifter com
  `tools/lifttest`, que compara com o Unicorn.
- **Regenere tudo.** Depois de qualquer alteração ao recompilador, regenere
  todos os jogos e compare ecrãs determinísticos pixel a pixel.
- **Nativas.** Uma substituição nativa tem de dar capturas de ecrã idênticas
  pixel a pixel às do original traduzido.

## Desempenho {#performance}

Consulte [Android e RetroArch](Android-and-RetroArch.md#measuring). As rotinas
do guest mais pesadas aparecem como `f_xxxxxxxx` na saída do `X2_PROF`. A
espera ativa do próprio limitador de frames do jogo pode parecer trabalho:
aparece como tempo em `x2_time_ns` chamado a partir de um ciclo de
QueryPerformanceCounter.

## Armadilhas das ferramentas {#tooling-pitfalls}

- **`perl -0pi`.** Com `|` ou `.` no padrão, já inseriu texto no topo de
  ficheiros. Use um editor, ou `sed` em linhas individuais, e verifique o
  `git diff`.
- **Nunca encaminhe o `x2recomp` para o `head`.** O SIGPIPE interrompe-o a
  meio e deixa um `gen/` estragado.
- **Pesquisar registos grandes.** O `grep` da shell interativa pode não
  imprimir nada, sem aviso, em registos grandes com bytes binários; use
  `/usr/bin/grep -a`.
- **Comparar capturas de ecrã entre compilações.** Os frames do modo attract
  com vídeos ou transições temporizadas variam de uma execução para outra.
  Faça primeiro duas execuções da mesma compilação e compare só os frames que
  coincidem entre elas.

## Variáveis {#switches}

Variáveis de ambiente, lidas uma vez no arranque. No Android, coloque-as no
`x2.env` da pasta do jogo (um `KEY=VALUE` por linha); os registos vão para o
logcat com a tag `x2`. O core do RetroArch obtém `X2_RENDERER`, `X2_BB_SCALE`,
`X2_HD`, `X2_FPS`, `X2_PAD`, `X2_TOUCH`, `X2_TOUCH_BUTTONS` e `X2_LOG` das suas
Core Options em vez do `x2.env`.

| Variável | Efeito |
|---|---|
| `X2_LOG=0..3` | nível de registo (o mesmo que -v/-vv/-vvv) |
| `X2_ACP=932` / `1252` | a página de código ANSI que os jogos veem: 932 (Shift-JIS, como no Windows japonês das máquinas) para KOF 2002 UM e Gouketsuji, 1252 (Latin-1) para os outros (`cp932.c`) |
| `X2_SHOT=f1,f2,...` `X2_SHOT_PATH=x.png` `X2_SHOT_EXIT=1` | guarda frames como PNG |
| `X2_SHOT_WINDOW=1` | as capturas de ecrã captam a janela (com overlays; só GL) |
| `X2_STATE_AT=s600,l900,...` | grava (`s`) ou carrega (`l`) um estado quando a contagem de frames chega a cada número (player) |
| `X2_STATE_PATH=file` | o ficheiro de estado do player (predefinição: `states/<game>.state` na sua pasta de dados) |
| `X2_FPS=1` | arranca com o overlay de FPS ligado |
| `X2_FRAME_CLOCK=0` | os relógios do guest (QueryPerformanceCounter, timeGetTime, GetTickCount) em tempo real simples; por predefinição avançam pelo menos 1/60 s de um Present para o seguinte, para que os limitadores de frames dos próprios jogos não entrem em conflito com o ritmo do runtime |
| `X2_WAKE_ALL=1` | cada alteração de um objeto de espera (SetEvent, ReleaseSemaphore, ...) acorda todas as threads em espera, como antes dos despertares dirigidos (comparações A/B) |
| `X2_RING_SPILL=0` | Vulkan: um anel de envio cheio espera pela GPU (como antes) em vez de continuar num anel novo |
| `X2_HEAP_MID=0` | core libretro (ELF): blocos de 4-256 KB do alocador do sistema em vez dos blocos por classe de tamanho, libertáveis, da instância (A/B) |
| `X2_TOUCH=0/1` | comando tátil no ecrã desligado / ligado |
| `X2_TOUCH_BUTTONS=neogeo` / `1=a,2=c,5=b,6=d` | botões do comando tátil: sem definir, o esquema do jogo; `neogeo` A B C D em linha (não no SSF4); ou as posições 1-4 (linha de cima) e 5-8 (de baixo), cada uma a premir teclas como em `X2_PAD` |
| `X2_PAD=south=b,east=ab,...` | botões do comando (south east west north l1 r1 l2 r2 l3 r3 back start misc p1-p4, e b0-b31 num comando que o SDL não tem mapeado) → botões da máquina (qualquer de a-f = A-F do KOF, 1-6 = SHOT1-6 da máquina, t teste, v serviço, k moeda (premido: teste), s Start, `-` para nenhum; cada jogo tem uma predefinição, e em todos back = k e start = s); veja `runtime/src/padmap.h` e [Controlos](Controls.md#cabinets-and-arcade-encoders) |
| `X2_PLAYER1=<name>` / `X2_PLAYER2=<name>` | o comando que cada jogador usa, pelo nome (sem distinguir maiúsculas, bastando que um nome contenha o outro; `x2-player --list-pads` lista-os), ou `keyboard` para nenhum; sem definir, ou não ligado: o 1.º / 2.º ligado. Só no player SDL (o RetroArch atribui ele próprio os comandos às portas) |
| `X2_PAD2=...` | o esquema do jogador 2 (segundo comando, teclas do jogador 2 no teclado), com a mesma sintaxe de `X2_PAD`, sobre a predefinição do jogo; sem definir: o jogador 2 usa `X2_PAD` |
| `X2_KEYS=1west=KeyQ,2start=Enter,...` | teclas do teclado (player autónomo): `<player 1 or 2><action>=<key>`, ações up down left right start coin e os botões do comando south east west north l1 r1 l2 r2 l3 r3 (que premem então o que `X2_PAD` indica); teclas com os nomes que os browsers lhes dão (KeyboardEvent.code: KeyA, Digit1, ArrowUp, Numpad4, Semicolon), `-` para nenhuma; altera entradas individuais das predefinições em [Controlos](Controls.md) |
| `X2_PADLOG=1` | regista cada alteração dos botões do comando e o que premem na máquina: o core do RetroArch regista as direções e os botões RetroPad que o frontend reporta, o player autónomo e a app Android os botões de comando SDL (south, west, l1, l2 ...) e o nome do comando (encontra remapeamentos que mudam botões de sítio; comparando com `adb shell getevent -lt`, toques ou movimentos que o frontend dividiu ou perdeu) |
| `X2_INPUT="600:c,606:-,700:s"` | entrada automatizada (c moeda, s start, udlr, a b x y 5 6 = SHOT1-6 da máquina (KOF: A C - B D -), t teste, v serviço, p captura F9; maiúsculas C S U D L R A B X Y = jogador 2) |
| `X2_DRAWLOG=<frame>[-<last>]` | regista todos os draws desses frames (GL: também `X2_DRAWLOG_VERTS=<n>`, os primeiros n vértices de cada draw como floats e em hexadecimal; `X2_DRAWLOG_PX=x,y[,x,y...]`, até 4 pixels de destino reportados depois de cada draw, por predefinição 640,360, tal como o glReadPixels os lê) |
| `X2_SHADERLOG=<id>` / `X2_DUMPTEX=<id>[@frame]` `X2_DUMPDIR=dir` | imprime um shader traduzido / extrai uma textura (`tex<id>-f<frame>.png`) |
| `X2_SHADER_DUMP=<dir>` | guarda todos os shaders que o jogo cria (`<hash>.vs.tok` / `.ps.tok`) para `build/tools/shadertest <glsl\|essl\|msl> <dir> <out>`, que os traduz todos offline (msl: cada um verificado pelo compilador Metal). São dados do jogo: nunca os inclua no repositório |
| `X2_GLPROF=1` / `X2_UPLOADLOG=1` | tempo de reprodução por tipo de comando / registo de envios de texturas e buffers |
| `X2_PACELOG=1` | ritmo dos frames (intervalos de despertar, trabalho do guest por frame) a cada 120 frames; o Vulkan regista também um frame reproduzido com mais de 100 ms (`X2_PACELOG=<ms>`: com mais do que esse valor; no máximo um por segundo) com a sua espera pelo frame anterior da GPU, o seu tempo por tipo de comando, os MB enviados e os esvaziamentos do anel; o Metal regista cada pipeline que demorou mais de 2 ms, com a compilação de shader ou a espera dentro dele (o Vulkan regista-os sempre) |
| `X2_MTL_EARLY=0` | Metal: compila cada shader no primeiro draw que precisa dele, um de cada vez, em vez de em lotes em segundo plano à medida que o jogo os cria (a predefinição desde que foram medidas paragens de compilação de shaders de até 2 s nas primeiras sessões) |
| `X2_MTL_COLD=1` | Metal: dá um nome próprio aos pontos de entrada dos shaders de cada execução, para que a cache de shaders do macOS falhe como numa primeira sessão; com `X2_PACELOG=1` (cada pipeline acima de 2 ms com o seu tempo de shader, e um total a cada 120 frames) mede o que um jogador novo vê |
| `X2_PREBUILD=0` | Vulkan: constrói cada pipeline em falta no seu draw, um de cada vez. Por predefinição, um draw sem o seu pipeline percorre o resto do frame, prevê os pipelines dos outros draws a partir do estado gravado e constrói os que faltam em conjunto em threads worker (as paragens de uma cena tornam-se numa só; a Mali compila-os um de cada vez de qualquer forma) |
| `X2_DXT_GPU=0` / `X2_LAZY_UPLOAD=0` | Vulkan: volta a descodificar as texturas DXT na CPU (predefinição: na GPU, para GPUs sem S3TC) / envia todas as texturas de uma vez (predefinição: os envios para texturas que nenhum draw leu ainda esperam, alguns MB por frame, até que algo as leia) |
| `X2_DXT_CHECK=1` | Vulkan: lê de volta cada textura DXT que a GPU descodifica e compara-a com o descodificador da CPU, registando os texels que diferem ("dxt check: ..."); lento |
| `X2_GPUTIME=1` / `=2` | tempo de GPU por frame / por passagem de render target (timer queries; Metal: só `=1`, a partir dos tempos dos command buffers) |
| `X2_AB=<frames>` `X2_AB_TEST=pipeline\|mediump` | alterna uma experiência a cada `<frames>`; `X2_GPUTIME=1` e `X2_PACELOG=1` reportam então as duas metades das mesmas cenas |
| `X2_PROF=<secs>` `X2_PROF_OUT=file` | profiler por amostragem das threads do runtime (1 ms); os offsets resolvem-se com o `typex2_libretro_android.so.sym` não despojado |
| `X2_PROF_SLOW=<ms>` | com `X2_PROF`: regista os endereços mais ocupados da thread do guest em cada frame cujo trabalho do guest demorou pelo menos `<ms>` (frames longos ocasionais) |
| `X2_CSPROF=1` | as secções críticas por que as threads mais esperam, com o que o dono estava a fazer |
| `X2_PIPELINE=0` | libretro: sincronização estrita em vez de um frame em curso (um frame a menos de latência, perde frames quando guest + reprodução + GPU excedem um frame) |
| `X2_REPLAY_THREAD=0` | libretro, Vulkan: reproduz os frames do jogo dentro de `retro_run` em vez de numa thread própria (a predefinição: a reprodução sobrepõe-se então às esperas de vídeo e áudio do RetroArch) |
| `X2_LIMITER=1` | libretro, Gouketsuji: mantém o limitador de frames do próprio jogo (por predefinição o core desliga-o: entra em conflito com o relógio do RetroArch) |
| `X2_PS_MEDIUMP=0` | GLES: pixel shaders com precisão total (predefinição fp16) |
| `X2_DXT565=0` | sem S3TC, descodifica DXT1 opaco para RGBA8 em vez de RGB565 |
| `X2_PRIO=0` | ignora o SetThreadPriority do jogo (predefinição: as threads HIGHEST / TIME_CRITICAL ficam com os núcleos rápidos) |
| `X2_WORKERS=little` | mantém as outras threads do guest nos núcleos pequenos |
| CMake `-DX2_ASAN=ON` | AddressSanitizer no runtime |
| `X2_BT=<secs>` `X2_PEEK=addr,...` | backtraces periódicos do guest (com as secções críticas que cada thread detém ou por que espera, e o dono da que é esperada) / leituras de memória |
| `X2_TRACE_READS=1` | regista as leituras de ficheiros (encaminhe os offsets para `arc locate`) |
| `X2_CALL="addr:args"` (+ `X2_POKE`, `X2_CALL_DELAY`) | chama uma função do guest |
| `X2_GIL=1` | serializa as threads do guest |
| `X2_RENDERER=gl` / `metal` / `vulkan` | o renderer. Linux e Windows: Vulkan por predefinição no player autónomo e no core do RetroArch (o core obtém as funções Vulkan do RetroArch, `X2_VK_LOAD`, por isso também carrega num computador sem driver Vulkan, onde a opção do core Renderer definida como OpenGL o mantém em GL); `gl` seleciona OpenGL 3.3. Android: Vulkan por predefinição (`gfx/gfx_vk.c`, Vulkan 1.3, shaders compilados para SPIR-V pelo `gfx/glsl_spv.c`; a app, e o core do RetroArch através do driver Vulkan do RetroArch, para o qual muda sozinho quando a troca de driver está ativa); `gl` seleciona OpenGL ES (a app também recorre a ele sem Vulkan 1.3). macOS: Metal por predefinição (`gfx/gfx_metal.m`, app autónoma; GL se não houver dispositivo Metal), `gl` para OpenGL 3.3. Vulkan: `X2_GPUTIME=1` (ms de GPU por frame), `X2_PS_MEDIUMP=0`, `X2_DXT565=0` como em GL. O Vulkan e o Metal também desenham os overlays de FPS e tátil. Metal: os frames de regressão determinísticos coincidem com os de GL pixel a pixel. `X2_DRAWLOG`, `X2_DUMPTEX` (BGRA8 / R8), `X2_SHADERLOG` (imprime MSL) e `X2_UPLOADLOG` funcionam com ele |
| `X2_VK_VALIDATE=1` | Vulkan, player autónomo (Windows, Linux, a app Android): a camada de validação da Khronos com validação de sincronização, com as mensagens no nosso registo ("vulkan validation ..."; cada id de mensagem no máximo 3 vezes, 500 no total). Precisa da camada: em Windows / Linux, o [Vulkan SDK](https://vulkan.lunarg.com/sdk/home); no Android, a app de debug com `libVkLayer_khronos_validation.so` (da versão `android-binaries` da Khronos) copiado para a sua pasta de dados com `run-as`, e `settings put global enable_gpu_debug_layers 1`, `gpu_debug_app com.typex2.recomp.dev`, `gpu_debug_layers VK_LAYER_KHRONOS_validation` (apague as três depois). Várias vezes mais lento |
| `X2_VSYNC=1` / `X2_NOPRESENT=1` | apresentação com vsync / nunca apresenta (execuções sem ecrã, janela oculta; acrescente `SDL_AUDIO_DRIVER=dummy` para silêncio) |
| `X2_BB_SCALE=n` | renderiza o backbuffer a n× (predefinição: o maior múltiplo que cabe em 1280×1024, por isso os jogos de 640×480 ficam a 2×; Gouketsuji 1×, já que constrói os seus sprites à sua própria resolução) |
| `X2_HD=0` / `=1` | jogos Type X2 no seu modo SD (640×480) ou HD (1280×720 / 1280×768); predefinição HD, exceto Samurai Shodown: Edge of Destiny no Android (SD). Os jogos escolhem HD a partir da primeira função da lista de funcionalidades da placa de I/O, por isso, para SD, a placa emulada lista primeiro as suas entradas de moedas. SSF4 AE, BlazBlue CT e Samurai Shodown EoD compõem uma imagem 4:3 em SD; KOF XII (16:9), BlazBlue CS e Persona 4 Arena (5:3) desenham a sua imagem panorâmica entre barras, e os front ends mostram só essa faixa (`x2_picture_height`). O KOF XIII só tem 1280×768, os outros jogos só 640×480 |
| `X2_ASPECT=stretch` / `4:3` / `16:9` | a forma da imagem na janela: esticada para a preencher, ou uma forma fixa; predefinição: a da própria imagem (os três renderers, `gfx_present_fit`; não no core do RetroArch, onde se aplica a definição de proporção do próprio RetroArch) |
| `X2_DISPLAY_MODE=640x480[@60]` | o ecrã inteiro muda o monitor para o modo mais próximo que este tenha (um CRT à resolução do jogo); predefinição: o modo do ambiente de trabalho |
| `X2_EXCLUSIVE=0` | Windows, OpenGL: o ecrã inteiro sem um modo de ecrã escolhido, como janela sem margens a cobrir o ecrã (predefinição: ecrã inteiro exclusivo no modo do ambiente de trabalho; os controladores AMD antigos cintilam com a janela sem margens, [#19](https://github.com/PabloVSouza/typex2-recomp/issues/19)) |
| `X2_DISCORD=0` | sem Rich Presence do Discord (player de computador: por predefinição, o jogo e o tempo de jogo aparecem no perfil de quem tiver a app de computador do Discord aberta, pelo seu socket / pipe local; `discord.c`); o launcher escreve-o a partir de Definições → Geral. Também desligado com `X2_NOPRESENT` |
| `X2_FULLSCREEN=1` | x2-player iniciado sem `--game-lib` (veja [Launcher](Launcher.md#playing-without-the-launcher)): arranca em ecrã inteiro, como faz `-f`; o launcher escreve-o nas definições que guarda para esse caso |
| `X2_DATA=<folder>` | A pasta de dados do launcher, para o launcher e para o x2-player iniciado sem `--game-lib` (o player também aceita `--data <folder>`); predefinição: portátil, escolhida ou a pasta de dados de aplicações do sistema ([A pasta de dados](Launcher.md#the-data-folder)) |
| `X2_SCENE_SCALE=<0.5-1>` | opcional: renderiza os render targets e depth buffers do próprio jogo (a cena 3D e os seus efeitos) a essa fração do seu tamanho, para menos trabalho de GPU; os que têm o tamanho do backbuffer (HUD, passagens de ecrã inteiro) e os pequenos mantêm o seu. Samurai Shodown EoD em HD no tablet de teste: `0.75` mantém 60 fps (GPU 12.7 ms contra 16.5) |
| `X2_NO_S3TC=1` | descodifica as texturas DXT na CPU (predefinição em GPUs sem S3TC) |
| `X2_FONT=file.ttc` | tipo de letra para o texto GDI onde o CoreText não está disponível (predefinição: Noto Sans CJK) |
| `X2_AUDIOLOG=1` | nível de pico do áudio a cada 2 s |
| `X2_AUDIO_DUMP=<file.wav>` | escreve tudo o que o jogo mistura (som, vídeos, música) num WAV estéreo de float de 32 bits; legível mesmo quando a execução é terminada à força. Meça-o com o `astats` do ffmpeg |
| `X2_SOUNDFONT=<file.sf2>` | a SoundFont General MIDI para a música MIDI (DirectMusic: Chaos Breaker) em vez da incorporada na compilação do jogo |
| CMake `-DX2_FN_TRACE=ON` / `-DX2_WATCH=ON` + `X2_WATCH=lo-hi` | anéis de entrada em funções / watchpoints de escrita |
| CMake `-DX2_TSO=0/1/2` | ordenação de memória do guest em ARM: nenhuma / TSO completo / só escritas release (predefinição no Android) |
| CMake `-DX2_GEN_OPT=n` | nível de otimização do código gerado (predefinição 2 no Android, 1 no desktop) |
