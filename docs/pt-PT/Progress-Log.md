<!-- translated from docs/Progress-Log.md at 0066c46 -->

# Registo de progresso

> **Tradução de 2026-12-19.** Esta página pode estar desatualizada: a [página em inglês](../Progress-Log.md) é a referência mais exata e atual. <!-- i18n-notice -->

Marcos, do mais recente para o mais antigo. O `git log` tem os pormenores.

## 2026-12-19: Rich Presence do Discord {#2026-12-19-discord-rich-presence}

- O player de computador mostra o jogo e o tempo de jogo no perfil do Discord do jogador, pelo IPC local da app do Discord (um socket Unix, um named pipe no Windows), escrito em C na sua própria thread (`runtime/src/discord.c`) em vez do SDK proprietário do Discord. O descritor de cada jogo passa a ter o seu título (`X2GameTables.title`, da cadeia de etiquetas de `runtime/CMakeLists.txt`). Desligado com `X2_DISCORD=0` ou em Definições → Geral do launcher.

## 2026-12-19: máquinas e encoders arcade sem fork {#2026-12-19-cabinets-and-arcade-encoders-without-a-fork}

- Um fork tinha alterado o código de entrada para servir o seu próprio stick; agora o mapa de botões serve qualquer máquina sem mexer no código: o `X2_PAD` aceita moeda (`k`) e Start (`s`) como destinos, mapeia back, start, misc e as quatro patilhas traseiras, e chama `b0`-`b31` aos botões de um comando que o SDL não tem mapeado. Esse comando abre como um joystick simples (hat ou primeiros eixos como stick); os botões em bruto de um comando mapeado só contam onde o `X2_PAD` os nomeia, e só quando o SDL não indica um botão de comando para o mesmo toque.
- No core do RetroArch, Select e Start seguem `back` e `start` do mesmo mapa. O editor de esquema do launcher ganhou linhas de Moeda e Start e lê botões em bruto através do Atribuir.

## 2026-12-18: o nosso próprio compilador GLSL → SPIR-V; já não há C++ na build {#2026-12-18-our-own-glsl-spir-v-compiler-no-c-left-in-the-build}

- `gfx/glsl_spv.c` (cerca de 2700 linhas de C) substitui o glslang no backend Vulkan: um pré-processador, um parser e um gerador de SPIR-V 1.3 para o subconjunto de GLSL que os nossos tradutores e os shaders do próprio backend usam (blocos std140 / std430, push constants, samplers incluindo de sombra, fluxo de controlo estruturado, funções do utilizador integradas nas chamadas, dobragem de constantes). A build já não compila C++ nosso: o projeto raiz é só C, e o core de Android já não liga a libc++ (o SDL ainda compila os seus poucos ficheiros C++ em Android).
- Verificado offline face ao glslang: todos os shaders extraídos dos 14 jogos (mais os shaders de DXT e de overlay do backend), em todas as variantes de defines, 3143 módulos: todos passam no `spirv-val --target-env vulkan1.1`, e a contagem de operações coincide com a do glslang (depois de integrar a sua saída) exceto os selects usados para `?:` sem efeitos secundários. As decorações RelaxedPrecision coincidem com as do glslang em todas as operações aritméticas das variantes mediump.
- No tablet (Vulkan): KOF XII, XIII, XIII Climax, BlazBlue CS, KOF MI RA e KOF 2002 UM correm o modo attract sem nenhuma falha de compilação; o vídeo do KOF MI RA coincide com o renderer GL. A cache de SPIR-V passou para `vk-spv.pack` (as caches antigas do glslang são apagadas ao carregar).

## 2026-12-18: o recompilador em Rust {#2026-12-18-the-recompiler-in-rust}

- O `x2recomp` (2300 linhas de C++) e as ferramentas em C++ (`arc`, `kofarc`, `lifttest`) são agora Rust, num único workspace do Cargo na raiz do repositório (o launcher continua a ser um projeto Cargo à parte). As linguagens do projeto são C (runtime) e Rust (recompilador, ferramentas, back end do launcher), mais TypeScript no front end do launcher. O glslang, ligado ao runtime para o Vulkan, é o único C++ que resta, e é de terceiros.
- Uma tradução linha a linha: Capstone através da sua API C em bruto (`capstone-sys`, que compila o Capstone 5.0.6 incluído a partir do código-fonte), os mesmos mapas e conjuntos pela mesma ordem, as mesmas strings de formato. Verificado face à build em C++ ligada ao mesmo Capstone: os 13 executáveis de jogos e launchers dão uma saída `gen/` idêntica byte a byte (também com `--no-natives` e `--entry`), o gerador de testes do lifter escreve ficheiros `tests.c` idênticos, e o `lifttest` imprime resultados idênticos nos 2362 testes do SSF4 AE com as mesmas entradas aleatórias (`std::mt19937` portado). As pastas `gen/` feitas pela build anterior com o Capstone 5.0.9 do Homebrew também são idênticas.
- O `kofarc` decifra TXAC através do `txac.c` do runtime como antes, encontrando a chave sozinho (sem `dirent.h` no MSVC); o `arc` descomprime com `flate2`. O CMake corre o cargo para cada programa e copia-o para o caminho de sempre (`build/recompiler/x2recomp`, `build/tools/arc`, ...), por isso o kit, o CI e a documentação mantêm os caminhos; `X2_FETCH_CAPSTONE` e os pacotes do Capstone desapareceram.

## 2026-12-17: Esquemas de comando das consolas por predefinição {#2026-12-17-console-controller-layouts-by-default}

- O esquema de comando predefinido de cada jogo (`padmap.c`, o `controls.ts` do launcher) passa a ser o da sua versão PS3 / Xbox 360, tirado dos manuais e guias das consolas: todos os KOF como KOF XII / XIII (A C em Square Triangle, B D em Cross Circle, L1 A+C, L2 B+D, R1 A+B, R2 C+D); os botões frontais da PS3 do BlazBlue CS para BlazBlue CT / CS, Chaos Breaker e Samurai Shodown EoD (A B C D em Square Triangle Circle Cross); o próprio do Persona 4 Arena (A B C D em Square Cross Triangle Circle). A predefinição do SSF4 AE já era a da PS3.
- Não encontrados para nenhuma consola: os mapas completos de botões de Samurai Shodown Sen e de Dark Awake (a versão PS3 do Chaos Breaker), e os botões de ombro de KOF '98 UM e 2002 UM; esses jogos seguem a sua família.

## 2026-12-14: A música MIDI do Chaos Breaker (DirectMusic) {#2026-12-14-chaos-breakers-midi-music-directmusic}

- O Chaos Breaker toca as suas 38 faixas de BGM (`sound/midi/NN.mid`) através do DirectMusic 8; `CoCreateInstance(CLSID_DirectMusic)` falhava, por isso o jogo corria em silêncio, à parte os efeitos sonoros (reportado em [#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)).
- O uso que o jogo faz, lido no seu código: `IDirectMusic8` (`SetDirectSound`, `GetDefaultPort`, `Activate`, `EnumPort`), a performance (`InitAudio`, `PlaySegmentEx`, `StopEx`, `CloseDown`, `GUID_PerfMasterVolume` para o volume e as transições), o loader (`GetObject` a partir da memória) e os segmentos (`SetRepeats`, ciclos do segmento inteiro). Cada mudança de faixa desmonta tudo isto e volta a construí-lo.
- `hle/dmusic.c` implementa esses objetos com um sequenciador sobre o TinySoundFont (MIT, `tsf.h` / `tml.h`), misturado por `x2_dsound_mix` para que a música siga o relógio do áudio. A SoundFont é a GeneralUser GS 2.0.3, incorporada na biblioteca do jogo com `.incbin` (`x2/embed.h`) e referenciada por novos campos de `X2GameTables`; o CMake e o launcher transferem-na a partir do asset de release do projeto e verificam o seu SHA-256.
- Níveis medidos com o novo dump WAV `X2_AUDIO_DUMP`: a 0 dB, a música do modo attract tinha picos de +5 dBFS, cerca de 10 dB acima dos efeitos sonoros dos combates; o sintetizador renderiza agora a -12 dB (música por volta de -21 dB RMS, picos de -6 a -10 dBFS com o volume mestre predefinido do jogo, -3.7 dB).
## 2026-12-11: A pasta de dados pode mudar de sítio; Vulkan no core do RetroArch para desktop {#2026-12-11-the-data-folder-can-move-vulkan-in-the-desktop-retroarch-core}

- **Acerca de → Pasta de dados → Alterar…** ([#15](https://github.com/PabloVSouza/typex2-recomp/issues/15): definições e compilações no mesmo disco que os jogos, conservadas após uma reinstalação do sistema):
  - `datadir.rs` determina a pasta: `X2_DATA`, depois `portable.txt` junto da app (Windows: a pasta do launcher; Linux: a do AppImage) para usar `data/` aí, depois o caminho em `data-folder.txt` na pasta predefinida, depois a predefinida. O `data_dir()` do `x2-player` segue a mesma ordem.
  - Mudar move apenas os itens do launcher (no Linux, o armazenamento da web view partilha a pasta predefinida), copia entre discos mantendo os symlinks do LLVM, descarta `work/build` (as caches do CMake guardam o seu caminho) e depois reinicia a app. Um destino que já tenha um `config.json` é adotado sem mover nada.
  - Teste unitário: mover, recusas (ficheiros alheios, uma pasta dentro da atual), adotar, voltar a mover. O player encontrou uma biblioteca e as suas definições através de `data-folder.txt` com uma HOME temporária e recorreu à predefinida quando a pasta não existia.
- **Vulkan no core do RetroArch para desktop** (Linux, Windows; um passo para um core para Raspberry Pi):
  - O caminho Vulkan do core (a interface de negociação do RetroArch, `gfx_vk.c` sobre o seu dispositivo) era exclusivo do Android por opção de compilação. Passa a ser compilado também para Linux e Windows (`X2_CORE_VULKAN`, ligado).
  - `gfx/vk_api.h`: com `X2_VK_LOAD`, o core é compilado com `VK_NO_PROTOTYPES` e obtém os 89 pontos de entrada que chama do `vkGetInstanceProcAddr` do RetroArch (na criação do dispositivo, e de novo em `context_reset` para uma instância nova da biblioteca). Não é ligada nenhuma biblioteca Vulkan, por isso o core carrega onde não há driver Vulkan. Cabeçalhos: os do sistema, ou então os Vulkan-Headers transferidos.
  - O core para Linux liga a libstdc++ estaticamente (o glslang é C++) para carregar em distribuições mais antigas.
  - Compilado aqui em cruzado para Windows: a DLL não importa nenhuma DLL de Vulkan nem de runtime C++ e só exporta `retro_*`. Os cores para macOS e Android compilam sem alterações. Ainda não executado no RetroArch em Linux nem em Windows.

## 2026-12-11: Os jogos arrancam sem o launcher; duas participações respondidas a partir do código dos jogos {#2026-12-11-games-start-without-the-launcher-two-reports-answered-from-the-games-code}

- **`x2-player "<game folder>"`** ([#15](https://github.com/PabloVSouza/typex2-recomp/issues/15), uma máquina arcade):
  - Sem `--game-lib`, o player lê o `game.exe` da pasta (base, tamanho, ponto de entrada), abre as bibliotecas em `work/games/*/lib/` do launcher até uma coincidir e aplica o `x2.env` desse jogo que lá está. As linhas do ficheiro não se sobrepõem a variáveis já definidas.
  - O launcher escreve esse ficheiro a cada alteração das definições, e no arranque para definições mais antigas. É o `x2.env` do Android mais `X2_FULLSCREEN`.
  - Testado no KOF '98 UM com uma biblioteca compilada numa pasta de dados temporária.
- **Acerca de → Adicionar ao PATH** (`player_path.rs`):
  - macOS / Linux: um script marcado em `~/.local/bin`, mais uma linha marcada no `~/.zprofile` no macOS.
  - AppImage: o script executa o AppImage com `--x2-player`, e o launcher executa o seu próprio player.
  - Windows: a pasta `bin` do kit no Path do utilizador, através do PowerShell.
  - Um teste unitário com uma HOME temporária cobre o script, a linha do perfil e o respeito pelos ficheiros alheios.
- **A DIFFICULTY do KOF XII funciona** ([#17](https://github.com/PabloVSouza/typex2-recomp/issues/17)):
  - Vive num singleton de definições em 0x6e7458 (+8: 0 EASY, 1 NORMAL, 2 HARD). Esse endereço saiu da comparação de dumps de memória de arranques com e sem a definição gravada.
  - O código arcade define o nível da CPU como `0.1 × (stage − 1) + 0.5 × difficulty`, limitado a 0..1. Um combate rastreado em EASY leu 0.0.
  - A definição sobrevive ao SAVE & EXIT. No modo "versus", o jogo lê antes +0x24.
- **O sangue do Samurai Shodown EoD** ([#16](https://github.com/PabloVSouza/typex2-recomp/issues/16)): o GAME SETTING só escolhe o menu com BLOOD quando o `sv/CONFIG.BIN` foi carregado (a flag em 0x18aa9b0, definida pelo carregador em 0x41e0b8). Uma instalação nova mostra-o depois do primeiro SAVE & EXIT. Com BLOOD ON, um combate desenha sangue.

## 2026-12-08: Os sons de golpe do KOF MI RA {#2026-12-08-kof-mi-ras-hit-sounds}

- **Os buffers de disparo único rebobinam no fim.** Reportado como "alguns efeitos sonoros de golpes
  sem som" ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)). O jogo duplica cada
  som para um conjunto e volta a tocar as cópias só com `Play` (6 chamadas a `SetCurrentPosition`
  num combate). O `advance` (`dsound.c`) deixava um buffer sem ciclo que tinha tocado até ao fim
  com o cursor lá, por isso 70 de 133 reproduções num combate automatizado começavam no fim e
  paravam logo. O DirectSound (e o Wine) põem o cursor de volta a 0: feito aqui também; o
  áudio do combate fica, em média, 3.8 dB mais alto com os golpes de volta.

## 2026-12-07: dois jogadores num teclado {#2026-12-07-two-players-on-one-keyboard}

- **Teclas como comandos.** O teclado do player autónomo era fixo (setas e Z X C V para o jogador
  1, só start e moeda para o jogador 2). As teclas de cada jogador representam agora um comando:
  direções, start, moeda e os dez botões do comando, que premem o que o esquema de comando do jogo
  indica, por isso todos os jogos ficam com os seus botões e um `X2_PAD` personalizado aplica-se
  também às teclas. As teclas são identificadas pela posição, como os browsers as designam
  (KeyboardEvent.code), por isso a secção Teclado do launcher capta-as à medida que são premidas e
  guarda em `X2_KEYS` o que difere das predefinições (`keymap_init`, `platform_sdl.c`).

## 2026-12-07: resolução, proporção e modo de ecrã para todos os jogos {#2026-12-07-resolution-aspect-ratio-and-display-mode-for-every-game}

- **Modos SD.** Pedido 4:3 num CRT ([#15](https://github.com/PabloVSouza/typex2-recomp/issues/15)):
  o KOF XII escolhe 1280×720 ou 640×480 a partir de um byte da informação da placa de I/O (`0x6da3c4`), a
  mesma ordem da lista de funcionalidades que muda o Samurai Shodown EoD. `X2_HD=0` aplica-se agora a
  todos os jogos; executado nos 14, dá também 640×480 em SSF4 AE, nos dois BlazBlue, em KOF XII e em
  Persona 4 Arena. SSF4 AE e BlazBlue CT compõem uma imagem 4:3 (o BlazBlue corta os lados da
  arte); KOF XII desenha a sua imagem 16:9 entre barras, BlazBlue CS e Persona 4 Arena uma 5:3 (como
  nos seus 1280×768). `x2_picture_height` (`boot.c`) dá essa faixa a cada front end, generalizando o
  recorte do KOF XIII Climax.
- **Proporção e modo de ecrã.** `X2_ASPECT` (stretch, 4:3, 16:9) em `gfx_present_fit`, que os
  três renderers partilham; `X2_DISPLAY_MODE` muda o modo do monitor em ecrã inteiro. O launcher
  mostra as resoluções de cada jogo (`games.rs`), e o core do RetroArch tem uma opção Resolução.

## 2026-12-06: o launcher lê a saída dos jogos seja qual for a codificação {#2026-12-06-the-launcher-reads-game-output-whatever-its-encoding}

- **Os jogos congelavam quando iniciados a partir do launcher** assim que imprimiam uma linha que
  não fosse UTF-8: o launcher lia a sua saída com o `lines()` do Rust, que falha com UTF-8 inválido,
  e o `map_while(Ok)` terminava o leitor. A partir daí nada esvaziava o pipe, por isso o jogo
  bloqueava numa escrita posterior. O KOF '98 UM imprime Shift-JIS na seleção de membros e congelava
  no SAVE&EXIT do seu menu de teste ([#14](https://github.com/PabloVSouza/typex2-recomp/issues/14));
  iniciado a partir de uma shell, nunca acontecia. `output_lines` (`lib.rs`) substitui antes os
  bytes inválidos, para o jogo e para as ferramentas de compilação.

## 2026-12-06: O som em streaming do Gouketsuji {#2026-12-06-gouketsujis-streamed-sound}

- **Os buffers DirectSound cujo tamanho não é um número inteiro de frames** tocam como um anel de
  bytes: o Gouketsuji envia em streaming blocos de 22050 bytes para buffers estéreo de 16 bits com
  56447 bytes, em offsets tomados módulo o tamanho, por isso cada volta muda o ponto onde os frames
  começam (aí, em 3 bytes). O misturador acompanha essa fase e lê frames através do fim do buffer;
  as leituras alinhadas a frames tinham transformado a música em ruído depois da primeira volta
  ([#13](https://github.com/PabloVSouza/typex2-recomp/issues/13)). Os buffers com frames inteiros
  (todos os outros jogos) são lidos exatamente como antes.

## 2026-12-05: texturas de volume {#2026-12-05-volume-textures}

- **Texturas de volume (3D)** nos três renderers (GL `GL_TEXTURE_3D`, Metal `MTLTextureType3D`,
  imagens 3D em Vulkan), `CreateVolumeTexture` de D3D9 / D3D8 (LockBox, UnlockBox, GetLevelDesc) e
  `D3DXCreateVolumeTextureFromFileInMemoryEx` do D3DX. Os envios endereçam a fatia z do nível l como
  `z << 4 | l`, tal como as faces de cubo; o front end converte os volumes para BGRA8 (ou mantém
  RGBA16F / RGBA32F), por isso os renderers não lidam com formatos 3D comprimidos nem de 16 bits. O
  Persona 4 Arena carrega uma (128×128×8 DXT1) em alguns cenários e falhava aí sem ela
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)).

## 2026-12-02: todos os jogos testados à mão em macOS e Android {#2026-12-02-every-game-tested-by-hand-on-macos-and-android}

- O responsável pelo projeto jogou todos os jogos suportados em macOS e na app Android, exceto
  Samurai Shodown: Edge of Destiny (em curso); a documentação deixa de ter as notas "automatizado" e
  "ainda não jogado à mão". Os estados no RetroArch não mudam.

## 2026-12-01: Persona 4 The Ultimate in Mayonaka Arena; XACT 3 {#2026-12-01-persona-4-the-ultimate-in-mayonaka-arena-xact-3}

- **XACT 3** (`hle/xact.c`): o motor de som do Persona 4 Arena, criado através de COM. Lê as
  definições globais (categorias, variáveis), os sound banks (cues simples e complexas, sons,
  faixas, eventos play-wave, variações de wave e de som) e os wave banks em memória (MS ADPCM e
  PCM), e mistura as vozes das cues na saída DirectSound. As estruturas seguem o FACT do FAudio.
  Ainda não: curvas RPC, DSP, transições, eventos de volume / pitch, notificações, banks em streaming.
- **O Persona 4 Arena** passa o arranque do som e o arranque NESiCAxLive e corre o modo attract
  offline ("NESiCA can't be used"): a sua libnesys lê primeiro um estado em cada resposta
  (1 = ok: hello, IP global, definições de rede), aceita uma chave `card_id` como cartão (o que
  leva ao MSXML 4) e, depois do hello, espera pelo estado do cartão, pedido 0x2, respondido com
  a resposta 0x106 (sem cartão). A moeda e o start funcionam, e a seleção de personagem aparece
  (elenco, perfis, temporizador) assim que mais dois pedidos são respondidos: início do jogo (0x4,
  resposta 0x110) e o registo de receitas (0x1d, resposta 0x124 que repete os primeiros 8 bytes do
  pedido); a sua cena espera por uma fila de tarefas NESiCA vazia. `CreateFontA` cria um tipo de
  letra real (era um handle substituto, que deixava o `GetGlyphOutline` sem tipo de letra e o jogo
  com um `bad_alloc`).
- **Combates:** os scripts das personagens estão encriptados com TXAC e este dump não tem chave
  `TypeXmulti/txac` (a chave do KOF XIII Climax não os abre). O TeknoParrot / OpenParrot
  e o windowsarcadeloader trazem as chaves de serviço de cada jogo no seu código-fonte; o projeto
  não guarda nenhuma (decisão do responsável): o launcher transfere o código-fonte do OpenParrot num
  commit fixado, verifica o SHA-256 da chave e escreve-a na pasta do jogo (`keys.rs`).
  Com ela, os combates correm com o seu HUD, comentários e som (até 8 vozes XACT).
  O seu painel é o do BlazBlue (A B C D em SHOT1-4); o Metal e o GL desenham a seleção de
  personagem da mesma forma.

## 2026-11-30: Chaos Breaker {#2026-11-30-chaos-breaker}

- **Chaos Breaker** (Type X, 2004, `chaosbreaker`), o primeiro jogo com o motor próprio da Taito,
  corre em macOS: modo attract, moeda / start, How to Play, seleção de personagem e de ordem,
  combates com entradas a funcionar, o menu de teste; o Metal e o GL desenham os mesmos frames.
  Precisou de duas chamadas Win32 (a área de trabalho de `SystemParametersInfoA`, `SearchPathA`); o
  Direct3D 8 corre sobre D3D9 como no KOF MI Regulation A, e a placa de I/O é JVS em COM2.
- O seu painel é o do BlazBlue (A B C D em SHOT1-4), por isso junta-se a essa família em `padmap.c`,
  nas predefinições de stick do core e nos esquemas do launcher. O KOF '98 UM FE, adicionado hoje
  mais cedo, faltava na predefinição de stick KOF do core.

## 2026-11-30: The King of Fighters '98 Ultimate Match Final Edition; ficheiros BMP no D3DX {#2026-11-30-the-king-of-fighters-98-ultimate-match-final-edition-bmp-files-in-d3dx}

- **KOF '98 UM Final Edition** (NESiCAxLive, `kof98umfe`) corre: modo attract, o menu de teste, o
  aviso do NESiCA, seleção de modo / membros / ordem e combates em macOS (Metal e GL), e um combate
  automatizado a 60 fps na app Android (Vulkan, cerca de 3 ms de trabalho do jogo por frame). É
  compilado como o KOF 2002 UM e não precisou de I/O novo: a placa de I/O FAST (`iDmacDrv32.dll`)
  para os controlos, o leitor de cartões NESiCA em COM2, o cliente do pipe nesys. O seu texto japonês
  precisou da página de código 932, como os outros jogos NESiCAxLive.
- **Ficheiros BMP no D3DX** (`image.c`: 8, 24 e 32 bits sem compressão). O modo attract falhava ao
  fim de cerca de dois minutos e meio numa chamada através do endereço 0x410: o jogo carrega os seus
  ecrãs de logótipo a partir de BMPs de 24 bits com `D3DXCreateTextureFromFileExA` e acrescenta cada
  resultado a uma lista sem o verificar, a partir de uma variável não inicializada. Os carregamentos
  falhados deixavam lá um ponteiro obsoleto, uma textura de paleta que o jogo voltava a libertar mais
  tarde. O KOF 2002 UM carrega os mesmos ficheiros e tinha a mesma falha no modo attract (agora
  corrigida); o KOF MI Regulation A, o outro jogo com nomes BMP, carrega-os ele próprio (frames
  inalterados).
- Encontrado pelo caminho: o `X2_SHOT` mantém o jogo a correr depois do último frame, a menos que
  `X2_SHOT_EXIT=1` esteja definido, e uma execução parada com SIGTERM regista `ExitProcess(0)`;
  nenhum dos dois é o jogo a sair.

## 2026-11-26: As posições de textura vazias leem preto transparente (o cenário de Bang no BlazBlue CT) {#2026-11-26-empty-texture-slots-read-transparent-black-blazblue-cts-bang-stage}

- **Formas pretas no cenário de Bang** (issue #7): o templo, os postes e correntes em primeiro
  plano e as engrenagens saíam como silhuetas pretas em todos os renderers. O seu pixel shader
  amostra um overlay no sampler 0 (segundas coordenadas de textura) e a textura difusa no
  sampler 1, e só usa o overlay onde o seu alfa é superior a 0. O jogo deixa o sampler 0 vazio
  nestas malhas; o nosso substituto para uma posição vazia era preto opaco, por isso o overlay
  multiplicava a cor até ao preto. O substituto é agora (0, 0, 0, 0) em GL, Metal e Vulkan, que é
  evidentemente o que a máquina devolve. As capturas do modo attract de todos os jogos não mostram
  mudanças além do timing entre execuções (a compilação antiga, recompilada, difere de si própria
  na mesma medida).
- `X2_DRAWLOG_PX=x,y` escolhe o pixel que o registo de draws GL reporta depois de cada draw.

## 2026-11-26: Ids de thread antes de a thread correr; o core reproduz numa thread própria (Gouketsuji a 60 fps no RetroArch) {#2026-11-26-thread-ids-before-the-thread-runs-the-core-replays-on-its-own-thread-gouketsuji-60-fps-in-retroarch}

- **O bloqueio no arranque do KOF 2002 UM** na autenticação do servidor (cerca de 1 arranque em 8):
  a libnesys inicia as suas threads do pipe com `_beginthreadex(..., &entry->id)`, e cada thread
  procura-se a si própria nessa tabela com `GetCurrentThreadId`. O `CreateThread` escrevia
  `*lpThreadId` depois de iniciar a thread, por isso uma thread que corresse primeiro não se
  encontrava e terminava. O `CreateThread` e o `_beginthreadex` do HLE criam agora a thread
  suspensa, escrevem o id e depois retomam-na. 16 arranques em 16 passaram; o modo attract de
  todos os jogos foi verificado.
- **Gouketsuji no RetroArch: 60 fps** (eram cerca de 46 nos combates). Somavam-se três limites:
  - **Reprodução em `retro_run`.** O core reproduzia os frames do jogo na thread do RetroArch,
    em série com a sua espera de vsync em `video_cb` e a sua sincronização de áudio (4-6 ms de
    reprodução + 4-8 + 4-6 ms). O core Vulkan reproduz agora numa thread própria
    (`X2_REPLAY_THREAD=0` para o modo antigo); `retro_run` recebe um frame reproduzido por
    chamada e copia-o sob um lock partilhado com a reprodução. Duas armadilhas pelo caminho: o
    relógio do guest contava os frames reproduzidos, que a thread reproduz de uma vez, por isso o
    guest corria ao dobro da velocidade (conta agora os frames entregues ao frontend,
    `gfx_clock_count_shown`); e receber todos os frames reproduzidos de uma vez, ou contar um por
    chamada a `gfx_vk_run_frames` quando esta reproduz dois, perdia o avanço de um frame e voltava à
    sincronização estrita (30 fps).
  - **GPU.** Cerca de 146 mudanças de render target por frame (sprites construídos num target de
    2048x1024 à resolução do jogo e depois copiados para o backbuffer): 15 ms de GPU a 2x, demasiado
    ao lado do desenho do próprio RetroArch. Aqui o 2x não acrescenta detalhe, por isso o backbuffer
    passa a 1x por predefinição neste jogo (7-11 ms). Uma área de renderização mais pequena cortou as
    passagens do backbuffer de 6.2 para 3.8 ms na Mali, mas não as de 2048x1024 (não prosseguido).
  - **O limitador de frames do jogo** (15.78 ms depois do frame anterior) entrava em conflito com o
    relógio do RetroArch: desligado no core (`X2_LIMITER=1` mantém-no); com ele, os combates
    corriam a 18-24 ms por frame mesmo com a thread de reprodução.
  - SSF4 no RetroArch: a mesma proporção de frames atrasados com e sem a thread (duas execuções
    de cada); reinício, fecho e troca de jogo verificados no tablet.

## 2026-11-26: 0.7.0; Shift-JIS para os jogos NESiCAxLive {#2026-11-26-070-shift-jis-for-the-nesicaxlive-games}

- **Página de código 932** para KOF 2002 UM e Gouketsuji (`cp932.c`, uma tabela gerada uma vez a
  partir do iconv do anfitrião): `GetACP`, `GetCPInfo`, `IsDBCSLeadByte`, as duas conversões,
  `GetGlyphOutlineA` e o `DrawTextA` e os nomes de tipos de letra do D3DX. O ecrã de arranque do KOF
  2002 UM lê-se corretamente; mostra que o controlo exclusivo do NESiCA falhou, porque o cliente
  reporta que não há cartão (um id de cartão levaria ao MSXML 4).
- **Peso Black no Android**: o Gouketsuji pede o peso 900; o negrito sintético para ele engrossa os
  traços em em / 9 (era em / 14).
- **O RetroArch corre** no tablet: o KOF 2002 UM combate a 60 fps (1.9 ms de trabalho do jogo por
  frame). O Gouketsuji corre a 40-58 fps: espera pelo seu próprio temporizador depois de cada
  Present, em série com o relógio do RetroArch. Dois frames em curso, e não esperar de todo pelo
  frame, foram ambos piores (reproduzindo os frames em fila); deixado para depois do lançamento.
- 0.7.0 lançada: KOF 2002 UM, Gouketsuji, as definições e o comando tátil do core, a correção das
  barreiras Vulkan, texturas de 16 bits em OpenGL ES.

## 2026-11-25: Esquemas dos botões táteis; o core do RetroArch recebe todas as definições, por jogo; texturas de 16 bits em OpenGL ES {#2026-11-25-touch-button-layouts-the-retroarch-core-gets-every-setting-per-game-opengl-es-16-bit-textures}

- **Botões táteis** (versão autónoma e app): o esquema deste projeto, Neo Geo (A B C D
  em linha) ou um comando personalizado de duas linhas de quatro (`X2_TOUCH_BUTTONS`, as
  definições de jogo do launcher). Os botões aproximaram-se da margem do ecrã, e COIN
  / START passaram para o centro em baixo (para cima quando três ou quatro colunas não deixam
  espaço).
- **Os overlays são partilhados** (`overlay.c`): o contador de FPS e o comando tátil saíram do
  `platform_sdl.c` sem alterações (os frames GL da versão autónoma são idênticos byte a byte),
  por isso o core também os desenha: no framebuffer do RetroArch com GL, e com Vulkan
  desenhando a sua imagem de saída em vez de a copiar quando há overlays em fila
  (`gfx_vk_output`). O ponteiro do RetroArch numera os toques por ordem, por isso cada um é
  associado ao dedo mais próximo do frame anterior.
- **Até às margens do ecrã.** O RetroArch coloca barras à volta da imagem do core, por isso os
  overlays desenhados na imagem acabavam nas margens dela. Enquanto o comando tátil ou o contador
  de FPS estão visíveis, a imagem do core toma a forma do ecrã (pedida ao Android através de JNI:
  `getRealMetrics`, uma vez por segundo por causa da rotação), com a imagem do jogo centrada nela,
  ou em cima com o comando por baixo na vertical.
- **As opções do core** contêm todas as definições da página do jogo da app. Por jogo sem o
  "Save Game Options" do RetroArch: o core mantém `<saves>/typex2/<game>.opt`, coloca os seus
  valores no menu quando o jogo arranca (`RETRO_ENVIRONMENT_SET_VARIABLE`) e grava cada
  alteração. Só são listadas as posições táteis personalizadas do jogo atual (oito por família de
  botões, com os nomes do jogo). O `x2.env` mantém as variáveis de depuração; as definições do core
  prevalecem sobre ele (`x2_env_override`, depois de `x2_boot` voltar a ler o `x2.env`).
- **O OpenGL ES desenhava a preto os sprites do KOF '98 UM.** As suas paletas são texturas
  A1R5G5B5, enviadas como `GL_BGRA` + `GL_UNSIGNED_SHORT_1_5_5_5_REV`, o que o OpenGL ES 3
  rejeita; a paleta ficava vazia. Elas (e A4R4G4B4) são agora convertidas para `5_5_5_1` /
  `4_4_4_4` no envio. Descoberto extraindo a textura de paleta (`X2_DUMPTEX`) no tablet e no Mac.
- O `retro_host` ganhou opções do core (`--option`, `--option-at`) e toques (`--touch`) para o
  testar sem o RetroArch.

## 2026-11-25: The King of Fighters 2002 Unlimited Match {#2026-11-25-the-king-of-fighters-2002-unlimited-match}

- **Segundo jogo NESiCAxLive no mesmo dia**, um dump no formato TeknoParrot
  ([página](Game-KOF-2002-UM.md)). Depois de 24 importações em falta (OLE Automation, tipos de
  letra GDI ANSI, named pipes, o D3DX de debug), não arrancava sem o cliente NESiCAxLive: volta a
  tentar o pipe `\\.\pipe\nesys_games` a cada segundo.
- **O cliente** (`hle/nesys.c`): um pipe cujas leituras overlapped ficam pendentes até existir
  uma resposta. Os pedidos da sequência de arranque e as respostas por que esperam vieram do
  próprio código do jogo: o seu parser de respostas associa tipos de resposta a eventos, cada
  estado de arranque marca o evento por que espera e chama um emissor que envia o número do
  pedido. Bastam payloads vazios (o jogo marca esses eventos como concluídos seja o que for que
  digam); um `card_id` vazio mantém-no longe dos seus pedidos MSXML 4.
- **Pelo caminho:** as funções do iDmacDrv32 são cdecl (a limpeza stdcall do HLE corrompia um
  `this` guardado); as esperas sobre não-objetos falham de imediato, como no Windows; um glifo em
  branco tem 0 bytes, não `GDI_ERROR` (que se tornava num `new` de 4 GB e num `std::bad_alloc`; o
  `RaiseException` indica agora o tipo C++ e a cadeia de chamadas do guest); o leitor de cartões
  NESiCA no JVS (`0x26`, `0x61`, `0x62`); os seus A B C D em SHOT1-4 da máquina (`kof_button` em
  `padmap.c`).
- Frames Metal e GL idênticos; os outros dez jogos sem alterações. No tablet: um combate
  automatizado a 60 fps com cerca de 1.3 ms de trabalho do jogo por frame.

## 2026-11-25: Gouketsuji Ichizoku Matsuri Senzo Kuyou; barreiras Vulkan write-after-write {#2026-11-25-gouketsuji-ichizoku-matsuri-senzo-kuyou-vulkan-write-after-write-barriers}

- **Jogo novo** (pedido no Discord), a versão NESiCAxLive (versão 1.0.1, 2011/12/1). Da primeira
  execução aos combates num dia; pormenores [na sua página](Game-Gouketsuji-Matsuri.md):
  - 18 importações em falta (chamadas de ficheiros, registo e ini com caracteres largos,
    mapeamentos de ficheiros, `d3dx9_39.dll`), depois a placa de I/O `iDmacDrv32.dll` da Taito,
    lida como registos (`hle/idmac.c`): os dois nós têm de aparecer como ligados, ou o jogo mostra
    FAST IO INITIALIZE ERROR; um nó por jogador.
  - O seu sistema de tarefas sai das tarefas com `longjmp`. O lifter emparelha cada chamada ao
    `_setjmp3` do MSVC com um `setjmp` do anfitrião; o dispatcher retoma aí quando o guest salta de
    volta.
  - Tudo é desenhado com `ID3DXSprite`, e o menu de teste com `ID3DXFont`: ambos são reais agora
    (`hle/d3dx_sprite.c`, `hle/d3dx_font.c`).
  - O vídeo de abertura: o sample grabber reportava o YV12 de 1280×720 do KOF XII fosse o que fosse
    pedido (o jogo copiava 720 linhas para a sua textura de 480 linhas, descoberto com um
    watchpoint de escrita), e o `WaitForCompletion` dizia "concluído" de imediato.
  - Os frames Metal e GL são idênticos byte a byte; os modos attract dos outros nove jogos sem
    alterações. No tablet: combates automatizados a 60 fps na app.
- **Validação Vulkan (#7):** `X2_VK_VALIDATE=1` executa a camada da Khronos com verificações de
  sincronização. No tablet (a app de debug com a camada na sua pasta de dados), o BlazBlue CT
  mostrou WRITE_AFTER_WRITE: um `StretchRect` para um target ainda em `TRANSFER_DST`, e envios de
  texturas seguidos, não tinham barreira, já que o `transition()` não regista nada quando o layout
  não muda. O `to_transfer_dst()` acrescenta a barreira de escrita para escrita; a camada fica
  agora em silêncio durante um combate, e o CT continua a manter 60 fps sem frames atrasados. O
  driver desktop da NVIDIA pode ter estado a executar essas escritas fora de ordem.
- **Os pacotes Android trazem o runtime:** uma correção do runtime exige recompilar e enviar os
  pacotes; recompilar só a app (`x2app`) apenas altera o launcher.

## 2026-11-23: As texturas libertadas libertam os seus níveis (falha do BlazBlue CT) {#2026-11-23-released-textures-free-their-levels-blazblue-ct-crash}

- **Participação (#6, Windows):** o BlazBlue CT falhava ao fim de cerca de 11 000 frames:
  `vm_alloc(00000000, 100020, heap-large) failed`, depois uma falha do anfitrião no NULL que o jogo
  recebia.
- **Reproduzido em macOS:** a memória do guest em uso crescia cerca de 300 MiB por combate do modo
  attract (1.25 GB no frame 27 000; o guest tem 2 GB). Os blocos grandes vivos vinham aos pares de
  um carregador (`0x415750`): uma textura e a sua cópia intermédia em memória de sistema,
  preenchida e copiada com `UpdateTexture`.
- **Causa:** as superfícies de nível de uma textura são objetos COM que detêm uma referência da
  textura e os seus pixels em memória do guest. Libertar a textura libertava a textura, mas nunca
  largava essa referência, por isso todos os níveis continuavam vivos. Todos os jogos tinham esta
  fuga; o CT carrega as texturas de cada combate de novo.
- **Correção:** destruir uma textura (ou textura de cubo) liberta os seus níveis
  (`x2_com_release`), e um nível liberta os seus pixels quando desaparece a sua última referência.
  Um nível que o jogo ainda detém (`GetSurfaceLevel`) continua vivo. Com estados gravados em uso, a
  textura é mantida como antes e liberta os seus níveis quando sai da lista de conservação. O CT
  estabiliza agora em cerca de 400 MiB ao longo de 30 000 frames.

## 2026-11-19: Entradas do RetroArch no Android, o texto do SSF4 em Vulkan {#2026-11-19-retroarch-input-on-android-ssf4s-text-on-vulkan}

- MP+MK (Focus Attack) falhava no RetroArch com um arcade stick: o stick reporta os dois botões
  num único relatório evdev, mas o Android entrega ao RetroArch um evento de tecla de cada vez e,
  com Input Block Timeout a 0, o segundo chega 16-31 ms depois. 2 ms resolvem (uma definição do
  RetroArch, documentada). O `X2_PADLOG` comparado com `getevent -lt` mostrou-o; agora também
  regista as direções, o que mostrou que as falhas de super-movimentos vinham do stick, não do
  frontend.
- Marcas soltas à volta do texto pequeno do SSF4 em Vulkan: a cache de glifos é preenchida uma
  letra de cada vez, e uma imagem Vulkan nova contém o que uma textura libertada deixou na sua
  memória (o GL e o Metal entregam armazenamento a zeros). Uma textura cujo primeiro envio é
  parcial é agora limpa primeiro. O `X2_DXT_CHECK=1` (descodificação DXT na GPU lida de volta e
  comparada com o descodificador da CPU) excluiu o descodificador pelo caminho.

## 2026-11-18: Samurai Shodown: Edge of Destiny a 60 fps no Android (modo SD) {#2026-11-18-samurai-shodown-edge-of-destiny-at-60-fps-on-android-sd-mode}

- O interruptor HD não era o bit 0 dos interruptores de sistema: o `main` testa o bit 0 do
  primeiro código de função na lista de funcionalidades da placa de I/O (entradas de
  interruptores, 0x01, portanto HD sempre que a placa responde). Listar primeiro as entradas de
  moedas dá o modo SD, 640×480: cerca de 11 ms de tempo de GPU por frame de combate no tablet,
  contra 16.5 ms em HD, por isso os combates mantêm 60 fps. SD é a predefinição no Android; o
  `X2_HD` escolhe.
- A apresentação Vulkan limpava a imagem da swapchain e copiava para ela a imagem do jogo com um
  blit. Na Mali-G57, isso deixava um bloco de lixo no tile do ecrã onde acaba uma imagem 4:3, e as
  gravações de ecrã dos vídeos mostravam frames isolados com os overlays sobre uma imagem preta
  (limpeza sem blit). A apresentação é agora uma única render pass: limpeza, a imagem como um quad,
  overlays.

## 2026-11-18: Samurai Shodown: Edge of Destiny no Android, no launcher {#2026-11-18-samurai-shodown-edge-of-destiny-on-android-in-the-launcher}

- **Launcher:** o jogo aparece na lista (tamanho de imagem 0x3344000, ponto de entrada 0x4d9fa0;
  o `launcher.exe` tem a mesma identidade, o `game.exe` é encontrado primeiro) com uma
  predefinição para stick de 8 botões.
- **Botões:** o INPUT TEST do menu de teste mostra A B C R em SHOT1-4 da máquina, o painel do
  BlazBlue: o mesmo esquema de comando predefinido, com R no lugar de D.
- **Shadow maps em Vulkan:** os samplers 2D de pixel lidos apenas através de `x2_t2d` /
  `x2_t2dp` (`Sm3Info.samplers_shadow`) são `sampler2DShadow` na variante `X2_SHADOW<n>` (bits
  1-16 da chave de variante do pixel shader), amostrados com um sampler de comparação (linear
  quando os formatos de profundidade filtram). O Metal usa a mesma máscara: um sampler também lido
  com um LOD explícito nunca se torna um depth2d. Todos os shaders extraídos compilam com o
  glslang com e sem as definições de sombra.
- **Borda do shadow map:** o jogo define a borda com os bits de 1.0f (0x3f800000), "iluminado
  fora do mapa"; lida como cor, era preto transparente, profundidade 0, por isso o chão fora de um
  quadrado à volta dos lutadores ficava na sombra. Os samplers de comparação usam o canal vermelho
  da borda (a profundidade).
- **Android:** corre no Vulkan do tablet de teste a 60 fps de jogo, mas a GPU precisa de cerca
  de 16.5 ms por frame de combate (a cena a 1152×648, ~9 ms), por isso o ecrã perde frames.

## 2026-11-17: Os combates do Samurai Shodown: Edge of Destiny são renderizados {#2026-11-17-samurai-shodown-edge-of-destinys-fights-render}

- **Cenários:** são malhas `.X` desenhadas com `ID3DXMesh::DrawSubset`, cuja chamada a
  `SetStreamSource` passava um argumento a menos: o stride era lixo e todos os triângulos
  colapsavam. As chamadas ao guest do código das malhas contam agora os seus argumentos.
- **Lutadores:** silhuetas pretas. O seu shader acrescenta uma luz pontual cuja constante 1/range
  é infinita quando não existe nenhuma; o `cmp` do D3D9 seleciona o outro lado, mas a tradução
  misturava ambos e inf × 0 dava NaN. `cmp` / `cnd` são agora seleções (`mix` com um vetor
  booleano; uma sobrecarga em MSL), e `pow(0, 0)` dá 1, como no hardware D3D9. 136 dos 774 shaders
  extraídos mudam; todos compilam (Metal, glslang para Vulkan).
- **Estado dos efeitos:** o `Begin` sem `D3DXFX_DONOTSAVESTATE` memoriza cada estado do
  dispositivo que uma pass altera, e o `End` restaura-o, como faz o D3DX.
- O modo attract de todos os outros jogos foi verificado de novo.

## 2026-11-17: O Samurai Shodown: Edge of Destiny arranca {#2026-11-17-samurai-shodown-edge-of-destiny-boots}

- **Jogo novo:** `games/sse`, a partir do `game.exe`. Modo attract, vídeos, moeda, seleção de
  personagem, ecrãs da história e combates correm em macOS a 60 fps.
- **Modo HD:** o bit 0 dos interruptores de sistema da placa de I/O seleciona o monitor HD
  (1280×720) no arranque. As cópias do `game.exe` em circulação têm a chamada de arranque do JVS e
  a sua espera substituídas por NOPs, por isso os interruptores eram lidos antes de qualquer
  consulta; uma entrada `kPatches` repõe-nas, e a placa emulada define o bit para este jogo.
  1280×720 está agora entre os modos de ecrã.
- **Malhas D3DX:** um leitor de `.X` binário e `ID3DXMesh` (`hle/d3dx_mesh.c`); 38 malhas
  carregam no arranque.
- **Correções partilhadas com outros jogos:** o `PrimitiveMiscCaps` deixa de declarar
  `NULLREFERENCE` (as enumerações ao estilo DXUT rejeitavam o dispositivo); os dispositivos REF e
  SW não estão disponíveis; o `joyGetNumDevs` devolve 16, como no Windows; o `IDirectSoundNotify`
  partilha a contagem de referências do seu buffer (a nova consulta do jogo devolvia um objeto
  libertado, o que acabava numa falha dentro de uma textura); swap chains do dispositivo. O modo
  attract de todos os outros jogos foi verificado; a saída GLSL, ESSL e Vulkan do tradutor de
  shaders é idêntica byte a byte nos 774 shaders extraídos, e o MSL compila.
- **Shadow maps (Metal):** uma textura de profundidade num sampler 2D é lida como faz o hardware
  da NVIDIA, como uma comparação filtrada de z (z/w) com a profundidade guardada: uma variante de
  shader `depth2d` e um sampler de comparação.
- **Em aberto:** a pass 3D principal do combate é quase preta (as cores dos vértices e as
  constantes parecem razoáveis; a causa está ainda por encontrar).

## 2026-11-17: Estados gravados testados no RetroArch no Android {#2026-11-17-save-states-tested-in-retroarch-on-android}

- **Testado** no tablet, no combate do modo attract do BlazBlue CT: gravação de 343-370 MB, pausa
  de cerca de 20 ms, cópia de 230-270 ms; pausa no carregamento de 17 ms, restauro de 190 ms.
- **Carregamento recusado sem aviso:** o RetroArch serializa uma cópia de segurança "Undo Load
  State" mesmo antes de cada carregamento, e o core recusava qualquer segunda operação dentro de
  0.5 s (pensado para o rewind e o run-ahead). Agora só é recusada uma terceira dentro de 1 s, com
  uma mensagem.
- **Pausa de um segundo depois dos vídeos:** a thread de alimentação do DirectShow sobrevive ao
  vídeo e não tinha ponto de paragem, por isso todos os estados esperavam pelo recurso de 1 s.
  Agora para no seu sleep de 33 ms. Uma paragem lenta regista a thread que a atrasou.
- O RetroArch comprime o ficheiro depois de uma gravação (cerca de 20 s para 343 MB no tablet); o
  Load State não faz nada até lá.

## 2026-11-16: Otimização na ligação; o KOF XIII Climax mantém 60 fps no Android {#2026-11-16-link-time-optimisation-kof-xiii-climax-holds-60-fps-on-android}

- **Descoberto:** `X2_PROF` no tablet, combate do Climax no cenário do templo japonês. 9 % da
  thread do jogo era `f_0046c970`, `return this->field0`. O jogo foi compilado sem otimização,
  por isso os seus caminhos mais pesados são chamadas a getters de uma linha. Cada chamada guarda
  todos os registos no `X2Cpu` e volta a carregá-los, e os ficheiros gerados são ficheiros C
  separados, por isso nada era feito inline.
- **O ThinLTO** (`X2_GEN_LTO`, predefinição no Android) faz inline entre eles. A ligação parcial
  por jogo do core libretro (`ld.lld -r`) faz o LTO.
  - Thread do jogo nos mesmos cenários: rua 15.3 → 12.7-13.9 ms, mercado noturno
    ~17.5 → 10.8-13.0 ms. Todos os cenários testados estão a 10.8-13.2 ms, com menos de 1 frame
    atrasado em cada 120.
  - O SSF4 fica cerca de 1.5 ms mais baixo; os outros jogos ficam iguais ou mais rápidos
    (verificado em combates no tablet).
  - Oito ligações LTO em simultâneo puseram um Mac de 18 GB a fazer swap durante mais de uma
    hora, por isso correm uma de cada vez num job pool do Ninja. Uma compilação Android completa
    demora cerca de 13 minutos.
- **Chamadas indiretas:** `x2_lookup` mais `run` eram os ~8 % seguintes.
  - Os pontos de chamada indireta guardam agora em cache o seu último destino recompilado
    (`X2_ICALL`: endereço e offset numa única palavra de 64 bits).
  - A maioria das pesquisas revelou-se ser importações, cerca de um milhão de chamadas por
    segundo no Climax (`InterlockedExchangeAdd`, `D3DXVec4Transform`, métodos D3D9). São agora
    despachadas antes de procurar na tabela, e o `x2_lookup` saiu do perfil.
- **Os frames atrasados que restam no SSF4** (1-7 em cada 120 no tablet), com o novo
  `X2_PROF_SLOW=18`:
  - Nesses frames de 18-42 ms, a thread do jogo espera em vez de trabalhar: na sua espera ativa
    `Sleep(0)` (`f_00743180`), no Present pelo renderer e numa secção crítica.
  - O seu misturador de áudio (TIME_CRITICAL) partilha os dois núcleos rápidos com as threads do
    jogo e de renderização. Tirá-lo de lá (`X2_PRIO=0`) duplicou os frames lentos (146 contra 63,
    93 contra 44 por execução), por isso fica.
  - Já não há aí nada barato a fazer.
- **Estados gravados:** um `EnterCriticalSection` disputado registava a sua cadeia de chamadas
  todas as vezes. Agora só o faz depois de os estados serem usados numa execução.

## 2026-11-16: Estados gravados {#2026-11-16-save-states}

- **Método** (`savestate.c`, [Arquitetura](Architecture.md#save-states)): cada thread do guest
  para num ponto reproduzível.
  - A thread que apresenta para no Present; as outras param onde esperam, depois de ela ter
    parado.
  - Depois, a memória do guest, os registos das threads e o estado do runtime são gravados ou
    restaurados.
  - A pilha do anfitrião de uma thread (um frame C por função do guest) não pode ser gravada.
    Por isso, um carregamento exige a mesma cadeia de endereços de retorno do código gerado em
    todas as threads: o mesmo ecrã.
  - Os objetos do anfitrião (texturas, buffers de som) pertencem à execução. Os que são
    libertados depois de um estado são mantidos como zombies para que um carregamento os possa
    reavivar.
- **Descoberto pelo caminho:**
  - O KOF XII cria e liberta cerca de 6 texturas por segundo nos combates.
  - O KOF XIII e o Climax abrem ficheiros e iniciam threads de carregamento no fim de um round,
    por isso os ficheiros e os objetos de sincronização são restaurados pelo caminho e pela
    posição.
  - A thread do temporizador multimédia do SSF4 fica parada num ciclo do anfitrião, o que exigiu
    um ponto de paragem.
  - O KOF '98 UM apresenta dentro de uma secção crítica e precisa do tick da sua thread de
    temporizador para o frame. Por isso, a thread que apresenta para primeiro e pode deter
    secções; as threads bloqueadas numa secção contam como paradas.
- **Resultado:** em combates automatizados, gravar e carregar funciona nos oito jogos:
  - os estados ocupam de 55 MB (KOF '98 UM) a 540 MB (BlazBlue CT);
  - gravar demora 50-250 ms e carregar 30-300 ms;
  - o caminho `retro_serialize` do RetroArch foi verificado com `retro_host --state`.

## 2026-11-16: O KOF XIII arranca em inglês {#2026-11-16-kof-xiii-starts-in-english}

- **Descoberto:** o idioma é uma definição do operador que os scripts Lua leem através de
  `OwnerSettingLanguage` (`0x49afa0`): uma variável estática em `0x77503c` definida pela rotina de
  predefinições `0x43faf0` (0 japonês, 1 English(US)) antes de as definições gravadas serem lidas
  por cima.
- **Correção:** um patch de bytes no lifter transforma a escrita de zero da predefinição em
  `mov [0x77503c], ecx` (1); a escrita de zero vizinha que substitui escrevia BSS em que nada mexe
  antes. Um arranque novo (sem `sv/`) mostra LANGUAGE: ENGLISH no menu de teste e "INSERT COIN" no
  modo attract, onde a compilação sem patch mostrava "0 CREDIT(S)". O padrão só coincide com o XIII
  (não com o Climax nem com o XII).

## 2026-11-16: O launcher é a app Android; pacotes de jogo {#2026-11-16-the-launcher-is-the-android-app-game-packs}

- **O quê:** a app Android é o launcher compilado com Tauri (`launcher/src-tauri/gen/android`,
  pacote `com.typex2.recomp`, compilações de debug `.dev`). A atividade do SDL corre os jogos num
  processo `:game` com `libmain.so` e `libSDL3.so` do novo target sem jogos `x2app`. A app não
  contém código de jogos: `libmain` carrega `files/packs/x2-<size>-<entry>.so`, com o nome da
  identidade PE do jogo, compilado pelo target `packs` (a exportação "Pacotes de jogo para a app
  Android" do launcher) e enviado por Enviar para o dispositivo para `TypeX2/packs` no
  armazenamento partilhado (não `Android/data/<app>`: uma pasta que o adb lá crie antes do
  primeiro arranque da app fica ilegível para a app, e os gestores de ficheiros não a conseguem
  abrir), que a app move para o seu armazenamento privado. O antigo APK tudo-em-um (o
  empacotamento `tools/android`, um ecrã de definições em Java experimentado no mesmo dia)
  desapareceu.
- **No Android** (`android.rs`): a biblioteca é a `ROMs/arcade` do ES-DE (as linhas `x2.env`
  existentes tornam-se as definições), Jogar escreve o `x2.env` e inicia a atividade do jogo
  através de JNI, Exportar e Ferramentas ficam ocultos, e a janela é imersiva, com o nosso ícone
  no ecrã inicial.
- **Primeiro a viabilidade:** uma biblioteca de jogo carregada com dlopen a partir da pasta de
  ficheiros da app (gravável, não o APK) corre o KOF XII a 60 fps no Android 16.
- **Testado no tablet:** os oito jogos encontrados; o KOF XII jogado a partir da app e de um
  intent ao estilo do ES-DE; o seu `x2.env` escrito sem alterações.
- **Os jogos não suportados** são listados pelo nome da pasta (ids `other-<size>-<entry>`), nas
  duas plataformas.

## 2026-11-16: Despertares dirigidos; o KOF XIII Climax depende do cenário no Android {#2026-11-16-targeted-wakeups-kof-xiii-climax-is-stage-bound-on-android}

- **Descoberto:** num combate do Climax no tablet, o `X2_PROF` mostrou as suas 13 threads de
  tarefas em `wait_many` a ~60% de um núcleo cada: todas as esperas partilhavam uma única
  variável de condição, por isso cada SetEvent / ReleaseSemaphore acordava todas as threads em
  espera para voltarem a verificar e a adormecer.
- **Correção:** uma thread bloqueada espera na sua própria variável de condição, registada com os
  seus handles; uma alteração só acorda as threads que esperam por esse objeto (`X2_WAKE_ALL=1`
  repõe o comportamento antigo para comparações). Nenhum jogo regrediu: BlazBlue CS 15.2, CT 14.9,
  KOF '98 UM 14.3, KOF XII 17.2, KOF XIII 14.4, KOF MI 14.6 frames atrasados em cada 120 nos
  combates.
- **Isto não resolve o Climax.** Uma primeira comparação (46-74 frames atrasados em cada 120
  antes, 13-17 depois) punha um cenário pesado contra o cenário verde, leve. O Climax escolhe os
  cenários ao acaso e, identificados por captura de ecrã: o cenário verde mantém 60 fps (13.8-14.5
  atrasados em cada 120); os cenários do templo, da rua, da jaula e do templo japonês correm a
  cerca de 50 (39-62 atrasados, thread do jogo a 16.5-18.2 ms) com qualquer tipo de despertar
  (templo: 61.8 em broadcast, 59.1 dirigido). As notas da 0.1.1 afirmavam o contrário e foram
  corrigidas.
- **O SSF4** também varia com o cenário (thread do jogo a 14-15.5 ms): 15-28 frames atrasados em
  cada 120, praticamente iguais com qualquer tipo de despertar.
- **Lição:** nos jogos que escolhem os cenários ao acaso, é preciso identificar o cenário (captura
  de ecrã) antes de comparar duas execuções.

## 2026-11-15: O relógio do guest avança um frame por Present {#2026-11-15-the-guests-clock-advances-a-frame-per-present}

- **Descoberto em combates reais no tablet** (automatizados até ao combate e verificados com
  capturas de ecrã): o BlazBlue CS tinha 21-41 frames atrasados em cada 120, o CT 31-40, embora a
  saída tivesse uma média de 60 fps. Os frames da thread do jogo ficavam nos 16.7-17.9 ms mesmo nos
  menus: tal como o SSF4 e o KOF MI, os BlazBlue fazem espera ativa no seu próprio temporizador até
  passar 1/60 s desde o último frame, e esse limitador entrava em conflito com o ritmo do runtime
  (o relógio do frontend libretro, ou os 60 Hz do próprio player): sempre que a espera terminava
  logo depois de um tick, o frame perdia-o.
- **Correção, para todos os jogos:** os relógios do guest (QueryPerformanceCounter, timeGetTime,
  GetTickCount) avançam pelo menos 1/60 s de um Present para o seguinte. Quando o Present
  regressa, para o jogo já passou o equivalente a um frame, a sua espera termina de imediato e só
  o runtime dita o ritmo. Ao longo do tempo, o relógio mantém a velocidade real (o temporizador de
  round do SSF4 desce 5 s em cada 300 frames). `X2_FRAME_CLOCK=0` desliga-o.
- **Medido em combates depois disto:** BlazBlue CS 13-18 frames atrasados em cada 120, CT 15, KOF
  MI 14.6, KOF '98 UM 13-23, SSF4 14-16, o nível do jitter do próprio RetroArch; os frames da thread
  do jogo dos BlazBlue passaram de 16.7-17.9 ms (espera ativa) para 10-14 ms (trabalho).
- **Scripts:** o KOF MI precisa de três personagens com as suas cores e a ordem (A, B, C) para
  chegar a um combate; os toques do BlazBlue CS caem no seu painel de configuração de botões, e o
  temporizador da seleção escolhe por ele.

## 2026-11-15: Problemas conhecidos: tipos de letra e o início dos combates do BlazBlue CT {#2026-11-15-known-issues-fonts-and-blazblue-cts-fight-start}

- **O contador de créditos do KOF XII (macOS):** os contadores estão dispostos para os dígitos da
  FOT-Matisse; os da Hiragino Sans W8 (0.77 em) empurravam para fora o segundo dígito do contador
  da esquerda. As faces ultra-negrito correspondem agora à W7 (0.74 em).
- **Texto a negrito no Android:** as faces a negrito só eram engrossadas como bitmaps, e o KOF XII
  pede contornos (`GGO_NATIVE`), por isso o seu texto pesado saía com o peso normal. Os contornos
  crescem agora como faz o `FT_Outline_Embolden` do FreeType. Verificado em macOS com o backend stb
  e a Hiragino W3, depois no tablet. (A nota culpava o KOF XIII, que não desenha texto GDI.)
- **O início dos combates do BlazBlue CT, medido no tablet** com a decomposição das reproduções
  lentas do `X2_PACELOG` e com o `X2_PROF`:
  - O `vkAllocateMemory` demorava ~25 ms por bloco de 64 MB, cinco blocos numa reprodução (128 dos
    140 ms de criação de texturas). O gravador anuncia agora as texturas à medida que o jogo as cria
    (`gfx_tex_create_hook`), e uma thread aloca os seus blocos enquanto o jogo ainda está a
    carregar.
  - Os envios em fila (lazy) copiavam os seus dados, mais de 100 MB, para alocações novas; agora
    apontam para dentro do seu frame, mantido vivo por `Frame.refs` como em GL.
  - Do lado do jogo, ~230 ms iam para fazer crescer o command buffer do frame: com o heap da
    instância, um `realloc` grande copiava. Agora usa `mremap`, e os command buffers grandes são
    mantidos para o carregamento seguinte (`MADV_FREE` acima de 64 MB). As aberturas de ficheiros
    deixaram de fazer primeiro um `access()` (uma ida e volta ao FUSE no armazenamento partilhado
    do Android).
  - Resultado: o pior frame do renderer no início do combate passou de 226-252 ms para 31-92 ms.
    O frame de carregamento do jogo demora 0.3-0.6 s consoante o cenário, agora sobretudo
    trabalho do próprio jogo.
- **Reset do RetroArch (Vulkan):** o jogo reinicia numa instância nova, como numa troca. O
  RetroArch mantém o seu dispositivo durante um reinício, por isso a instância em execução destrói
  os seus objetos e liberta a memória deles (`gfx_vk_release`), a nova assume o contexto
  (`retro_x2_takeover`) e a antiga reencaminha para ela os callbacks de contexto do RetroArch.
  Testado no tablet: o KOF XII reiniciado duas vezes, depois o SSF4 uma vez; a memória mantém-se
  estável e fechar devolve-a. Em OpenGL, continua a indicar que o Reset não é suportado.
- **KOF MI no Android:** uma execução automatizada (`X2_INPUT`, até à cena antes do combate: não
  escolhe três personagens nem a sua ordem) correu a 57-60 fps com um terço dos frames atrasados:
  o ciclo principal regulava-se pelo `timeGetTime` face ao relógio do ecrã. Um patch de bytes
  executa um frame por passagem; os frames atrasados passaram de 25-51 para 12-17 em cada 120. O
  `mmioOpenA` lê agora a partir da memória (o jogo abre um WAV por cada som tocado; cada abertura é
  uma ida e volta ao FUSE). A app autónoma do KOF '98 UM correu um combate automatizado a 60 fps.
  Um script completo do KOF MI (três personagens com as suas cores, a ordem com A B C) chegou
  depois a combates reais: 59.5-60.5 fps, 13-17 frames atrasados em cada 120; carregamentos de ~1 s
  no início do combate e de 0.3-0.5 s por cada membro seguinte da equipa, sobretudo do próprio
  jogo.
- **Por fazer (corrigido em 2026-11-16):** um anel de envio cheio esperava pela GPU (76-88 ms uma
  vez, por volta da seleção de personagem); transbordar para um segundo buffer intermédio
  evitá-lo-ia.

## 2026-11-15: O RetroArch troca de jogo sem reiniciar {#2026-11-15-retroarch-switches-games-without-a-restart}

Fechar um jogo no RetroArch e carregar outro era recusado ("restart RetroArch"): as threads do
guest não podem ser paradas e o estado do runtime é global, por isso um segundo jogo não conseguia
arrancar na mesma instância da biblioteca.

- **Uma instância por jogo:** o core que o RetroArch carregou corre o primeiro jogo; cada jogo
  seguinte corre numa instância nova do mesmo ficheiro (`android_dlopen_ext` com
  `ANDROID_DLEXT_FORCE_LOAD` no Android, uma cópia temporária noutros sistemas), com as suas
  próprias variáveis globais. Os pontos de entrada `retro_*` reencaminham para ela. O ambiente é
  reposto antes de cada jogo, por isso o `x2.env` de um jogo não passa para o seguinte.
- **O que um jogo fechado devolve:** o seu espaço de guest de 4 GiB é remapeado como inacessível
  (páginas libertadas) e, nas plataformas ELF, também os seus blocos grandes do heap: o core é
  ligado com `--wrap=malloc,...` (`runtime/src/heap.c`), os blocos de 256 KiB ou mais são mapeados
  um a um e libertados ao descarregar. As threads paradas que acordem mais tarde provocam uma falha
  na memória libertada e continuam paradas (as threads iniciadas com `x2_spawn` distinguem-se das
  do frontend).
- **Medido no tablet** (KOF XII, BlazBlue CT, SSF4, KOF XII, BlazBlue CT, SSF4 numa sessão):
  67-80 MB libertados por jogo, ficam 4-19 MB de blocos pequenos; o RetroArch estava nos 320 MB
  depois do sexto jogo, contra 750-1100 MB enquanto se joga um.
- **Iniciado pelo ES-DE**, o RetroArch termina o seu processo quando o jogo fecha (e com
  `quit_on_close_content`), por isso esse caminho começava sempre do zero.
- **Testes:** `retro_host --next <content>` fecha e volta a abrir o core entre conteúdos, como faz
  o RetroArch.

## 2026-11-14: Paragens de shaders na primeira sessão: lotes no Metal, cache na app Android {#2026-11-14-first-play-shader-stalls-metal-batches-android-app-cache}

As primeiras sessões no Mac paravam até 2 s de cada vez: o Metal compilava cada shader no primeiro
draw que o usava, e o compilador da Apple demora 100-450 ms por shader (o macOS guarda em cache as
bibliotecas compiladas pelo seu código-fonte exato, por isso uma primeira sessão compila todos).
Medido ao longo de 75 s do modo attract do SSF4 com a cache vazia (`X2_MTL_COLD=1`,
`X2_PACELOG=1`):

| | tempo parado | paragens ≥ 200 ms |
|---|---|---|
| antes | 39.7 s | 60 |
| sobrecargas de textura não usadas removidas | 19.3 s | 72 (mais curtas) |
| lotes na criação | 9.2 s, 8.4 s dos quais nos primeiros 10 s | 7, todas no arranque |

- **Shaders mais pequenos:** o prelúdio MSL trazia sobrecargas de amostragem para todos os tipos
  de textura; instanciá-las ocupava 300 ms de uma compilação de 450 ms. O `sh_msl_prune` mantém as
  que um shader pode chamar (saída GLSL / Vulkan sem alterações; os 709 shaders dos oito jogos
  passam no compilador Metal).
- **Lotes:** os shaders são compilados à medida que o jogo os cria, nos seus ecrãs de
  carregamento, 64 por biblioteca (cada um no seu próprio namespace, os pixel shaders também com o
  alpha test), em duas filas em segundo plano. 100 shaders compilam em 0.8 s em vez de 24. Os
  jogos criam os shaders nas mesmas rajadas a cada execução, por isso as execuções seguintes
  aproveitam a cache do macOS: as paragens no arranque do SSF4 passaram de 8.3 s para 0.1 s na
  segunda execução. Um draw que precise de um shader de um lote em aberto compila-o de imediato.
- **Por fazer:** os pipelines novos ainda custam 5-45 ms cada (cerca de 20 quando uma cena de
  combate aparece pela primeira vez, 250 ms no total, mesmo com a cache do macOS).

**Android (Vulkan):** a app autónoma não mantinha cache de shaders nem de pipelines: a sua pasta
de cache vinha de `HOME`, que o Android não define. Agora usa a pasta de ficheiros da app: a
segunda execução do SSF4 passou de 2.1 s de paragens de pipelines em 80 s para 0.1 s (o core do
RetroArch já tinha a sua cache). Numa primeira sessão, um draw sem o seu pipeline faz agora
percorrer o resto do seu frame e construir em conjunto todos os pipelines em falta (chaves
previstas a partir dos draws gravados: as 65 das primeiras cenas foram todas usadas). O driver da
Mali-G57 compila-os um de cada vez, mesmo em quatro threads com caches próprias, por isso uma
primeira sessão ainda custa cerca de 1.2 s no arranque e 0.5 s quando uma cena nova aparece pela
primeira vez.

## 2026-11-14: CI, compilações Linux e Windows, versões numeradas {#2026-11-14-ci-linux-and-windows-builds-versioned-releases}

- **CI** (`.github/workflows/ci.yml`): o recompilador, as ferramentas, o runtime e o x2-player
  compilam em Ubuntu 24.04, macOS e Windows (MSYS2 CLANG64) a cada push; a versão tem de ser a
  mesma em todos os ficheiros.
- **Versão autónoma para Linux e Windows:** Vulkan por predefinição (glslang transferido como no
  Android), GL como alternativa; SDL3 compilado a partir da versão fixada quando o sistema não o
  tem.
- **Versão para Windows:** o espaço do guest com VirtualAlloc, falhas através de um handler
  vetorizado, bibliotecas de jogo com LoadLibrary face à biblioteca de importação do x2-player,
  GL 2+ através de ponteiros (o opengl32 só tem 1.1), substitutos POSIX (`compat_win`:
  pread/pwrite num offset, funções de tempo, fnmatch, espaço em disco), modo de ficheiro binário
  por predefinição. O launcher transfere aí o llvm-mingw como compilador. Compilado no CI; ainda
  não executado com um jogo.
- **Lançamentos:** `tools/version.sh` mantém a versão sincronizada; o `CHANGELOG.md` dá a cada
  versão as suas notas; uma tag `v*` compila o launcher com o seu kit para os três sistemas
  (`.github/workflows/release.yml`) e publica-o.

## 2026-11-14: DXT na GPU e envios diferidos (Vulkan) {#2026-11-14-dxt-on-the-gpu-and-lazy-uploads-vulkan}

- **Causa da pausa no início dos combates do BlazBlue CT:** o combate carrega ~900 texturas, mais
  de 100 MB, num único frame. O tablet não tem S3TC, por isso o DXT era descodificado na CPU, e a
  rajada fazia transbordar o anel de envio, que ficava então à espera da GPU.
- **DXT descodificado na GPU:** os blocos são enviados tal como estão e uma pass por envio
  descodifica-os para o nível de mip com a aritmética inteira do gfx_dxt_decode: os frames do
  BlazBlue CT e do KOF XIII são idênticos pixel a pixel aos da descodificação na CPU.
- **Envios diferidos:** os envios para texturas que nenhum draw leu ainda esperam numa fila; a
  espera de uma textura é resolvida quando um draw ou um blit a lê, e o resto vai sendo enviado a
  4 MB por frame.
- **Resultado:** a pior paragem de reprodução no início do combate passou de 0.5-0.6 s para cerca
  de 0.25 s. Continua a ser uma pausa, mais pequena.
- **Chãos a piscar (corrigido):** em alguns cenários do BlazBlue CT, uma passarela desaparecia
  frame sim, frame não com Vulkan no tablet. O jogo emitia os mesmos draws em todos os frames; uma
  render pass que retomava um target que a pass anterior tinha guardado, sem mudança de layout
  entre elas, não tinha barreira, e a Mali carregava os tiles antes de serem escritos. As passes
  esperam agora pelas escritas anteriores nesse caso: no cenário de Arakune, uma gravação passou de
  97 piscadelas para nenhuma, e o tempo de GPU do SSF4 não mudou.

## 2026-11-14: Acabaram os soluços de shaders em Vulkan {#2026-11-14-no-more-shader-hitches-on-vulkan}

- **Causa:** os pipelines são criados no primeiro draw que precisa deles. Com as caches quentes, a
  parte do driver era rápida, mas ler o SPIR-V de cada shader do seu próprio ficheiro no
  armazenamento partilhado do Android custava milissegundos por ficheiro, e os shaders nunca vistos
  no dispositivo eram compilados pelo glslang nesse momento (até 280 ms): os soluços nos efeitos de
  golpe novos. SSF4, 150 s de modo attract: 95 pipelines acima de 2 ms, o mais lento com 291 ms.
- **Correção:** o SPIR-V vive num único ficheiro de pacote lido no arranque (`vk-spirv.pack`; os
  antigos ficheiros por shader são integrados uma vez), e a variante comum de cada shader é
  compilada quando o jogo o cria, durante o carregamento. Mesma execução: nenhum pipeline acima de
  2 ms; a variante de vértices para entradas inteiras e as variantes de pixel com alpha test
  continuam a ser criadas na primeira utilização.
- **SSF4 em Vulkan:** 10 minutos de combates do modo attract dão uma média de cerca de 12 ms de
  tempo de GPU por frame no Galaxy Tab A11 e mantêm 60 fps; os cenários a 50-55 fps eram os do
  OpenGL.
- **Depuração:** a linha de estatísticas Vulkan conta os pipelines novos e o seu tempo; qualquer
  um acima de 2 ms é registado com a parte do shader em separado.

## 2026-11-13: O Metal é a predefinição no macOS {#2026-11-13-metal-is-the-default-on-macos}

- **Renderer predefinido:** a app autónoma renderiza com Metal no macOS; `X2_RENDERER=gl`
  seleciona o OpenGL, que é também a alternativa sem dispositivo Metal. Os frames de regressão dos
  oito jogos coincidem com os de GL (os frames de vídeos e de transições variam de execução para
  execução em qualquer dos renderers).
- **Overlays:** o Metal também desenha o contador de FPS e os controlos táteis.
- **Botões táteis por jogo:** o SSF4 recebe seis (LP MP HP sobre LK MK HK) e os A-D do BlazBlue
  premem os seus próprios botões (premiam os do KOF, por isso o B era o D).
- **Ferramentas em todos os backends:** o `X2_SHADER_DUMP` passou para o gravador partilhado; o
  `X2_GPUTIME=1` reporta o tempo de GPU do Metal por frame.

## 2026-11-13: O Vulkan é a predefinição no Android; o KOF MI no tablet {#2026-11-13-vulkan-is-the-default-on-android-kof-mi-on-the-tablet}

- **Renderer predefinido:** o core do RetroArch e a app autónoma renderizam com Vulkan no Android;
  `X2_RENDERER=gl` no `x2.env` seleciona o OpenGL ES. A app recorre sozinha ao OpenGL em
  dispositivos sem Vulkan 1.3.
- **Ronda de testes (RetroArch no tablet, GL contra Vulkan):** todos os jogos correm a 60 fps em
  ambos, sem erros. O tempo de GPU por frame é próximo do de GL nos jogos leves (BlazBlue CT, KOF
  XII, XIII Climax, '98 UM) e 18% mais baixo nos combates do SSF4.
- **KOF Maximum Impact Regulation A no Android:** o vídeo de abertura e o modo attract correm a
  60 fps no RetroArch e na app, em Vulkan e em GL. Combates ainda não jogados.
- **Correção:** os envios da CPU para um render target BGRA (o overlay de vídeo do KOF MI) tinham
  o vermelho e o azul trocados em Vulkan, onde os render targets são RGBA8.
- **Overlays em Vulkan:** os controlos táteis e o contador de FPS da app também são desenhados
  pela apresentação Vulkan (eram só de GL), por isso a app mantém-nos com o Vulkan como
  predefinição.

## 2026-11-13: Backend Vulkan no Android {#2026-11-13-vulkan-backend-on-android}

- **`gfx_vk.c`** (`X2_RENDERER=vulkan`, app autónoma para Android), desenvolvido no Galaxy Tab A11
  (Mali-G57, driver Vulkan 1.4):
  - dynamic rendering, push descriptors, estado dinâmico de depth / stencil / cull;
  - shaders: uma saída GLSL para Vulkan dos dois tradutores, compilada para SPIR-V no dispositivo
    pelo glslang;
  - as limpezas de um target inteiro tornam-se load ops; as passes sem testes de profundidade não
    tocam no depth buffer; as barreiras indicam os stages exatos.
- **Correção dos resultados:** os frames do KOF '98 UM são idênticos pixel a pixel aos de GL no
  Mac; os do KOF XIII aos de GL no tablet. SSF4, KOF XII e BlazBlue CT coincidem com GL, à parte o
  timing (transições, animação).
- **No RetroArch:** o core negoceia o seu dispositivo Vulkan com o RetroArch (as funcionalidades
  de que o backend precisa) e entrega cada frame com `set_image`; `X2_RENDERER=vulkan` no `x2.env`
  do jogo seleciona-o. O SSF4 corre a 59-60 fps, exceto em algumas cenas de combate (GPU a 16.6 ms
  contra os 13 ms de GL); o KOF '98 UM a 60 fps.
- **Velocidade (SSF4 no tablet, RetroArch):** as passes sobrepõem-se agora (uma textura amostrada
  só atrasa os pixel shaders), e os render targets são RGBA8 como os de GL. Combates: 10.5 ms de
  tempo de GPU por frame contra os 13 ms de GL (a introdução 10 contra 11.6), 60 fps do princípio
  ao fim. O `X2_GPUTIME=2` dá também o tempo de GPU por render target em Vulkan.
- **Caches:** o SPIR-V compilado e a cache de pipelines são guardados na pasta da cache de
  shaders (com os binários de programas de GL). Compilar durante o vídeo de abertura do BlazBlue CS
  tinha deixado o seu descodificador sem tempo de CPU (frames aos blocos na primeira execução).
- **Comparação justa:** os combates têm cenários aleatórios, por isso o GL e o Vulkan são
  comparados em execuções cujas sequências de cenas coincidem: combates 10.4 ms contra 12.7 (18%
  menos tempo de GPU), a introdução 10.2 contra 11.4; cenas leves de interface 2.0 contra 1.66.

## 2026-11-13: Backend Metal {#2026-11-13-metal-backend}

- **Shaders em Metal Shading Language:** os dois tradutores de shaders D3D também escrevem MSL.
  Os 705 shaders que os oito jogos criam nas execuções de regressão compilam com o compilador
  Metal, avisos incluídos; a saída GLSL é idêntica byte a byte à anterior.
- **Separação do renderer:** a gravação (`gfx_record.c`) está separada da reprodução GL, por isso
  outros backends reproduzem os mesmos frames.
- **`gfx_metal.m`** (`X2_RENDERER=metal`, versão autónoma para macOS): todos os frames de regressão
  determinísticos dos oito jogos são idênticos pixel a pixel aos de GL. Os frames que diferem são
  vídeos e animações captados em momentos diferentes.
- **A seguir:** o Metal por predefinição no macOS depois de mais testes de jogo, depois o backend
  Vulkan para Android, Windows e Linux.

## 2026-11-13: O launcher {#2026-11-13-the-launcher}

- **App para desktop** (`launcher/`, Tauri):
  - uma biblioteca de pastas de jogos, reconhecidos pelos seus executáveis;
  - definições por jogo;
  - Jogar / Parar com a saída do jogo num registo.
- **Compilações no computador do utilizador:**
  - os jogos são recompilados numa biblioteca que o `x2-player` carrega;
  - os cores do RetroArch e a app Android são exportados através da compilação CMake.
- **Ferramentas de compilação transferidas quando são precisas** (clang, CMake, Ninja, o Android
  NDK) para a pasta do launcher, verificadas com as checksums publicadas. O clang transferido não
  precisa de SDK do sistema (`runtime/include/sdkless/`).
- **Verificado em macOS:** uma compilação da biblioteca do KOF '98 UM, idêntica pixel a pixel à
  compilação CMake, e uma exportação do core Android usando apenas ferramentas transferidas.

## 2026-11-13: KOF Maximum Impact Regulation A jogável {#2026-11-13-kof-maximum-impact-regulation-a-playable}

- **Camada Direct3D 8** sobre a implementação D3D9 (vertex shaders com tokens de declaração,
  estados de sampler através dos estados das texture stages, state blocks).
- **Overlay YUY2 DirectDraw** para o vídeo de abertura (`hle/ddraw.c`).
- **Recompilador:** as secções de código adicionais são descobertas; instruções MMX / SSE2 de
  saturação, média, multiplicação-adição e empacotamento; `pushf` / `popf` de 16 bits.
- **Runtime:** caminhos relativos à unidade; as superfícies libertadas são libertadas.

## 2026-11-13: KOF Maximum Impact Regulation A iniciado {#2026-11-13-kof-maximum-impact-regulation-a-started}

- **Runtime C como DLL:** as 93 importações do `MSVCR80.dll` implementadas (`hle/msvcrt.c`). O
  loader liga importações de dados como `_acmdln`.
- **Outras peças do Windows:** I/O de ficheiros `mmio*` para os seus WAVs (`hle/mmio.c`), stubs de
  janela / GDI / `lstr*`, `D3DXCreateTextureFromFileA`.
- **Estado:** o jogo inicia as suas threads, abre o JVS e cria a sua janela, e depois precisa do
  Direct3D 8, o seu renderer. Essa camada é a próxima.

## 2026-11-13: KOF '98 Ultimate Match, o primeiro jogo Type X {#2026-11-13-kof-98-ultimate-match-the-first-type-x-game}

- **A correr em macOS:** modo attract, seleção de equipa e combates com cenários completos e som.
- **Pipeline de função fixa:** shaders vs_2_0 / ps_2_0 gerados para os draws com `SetFVF` e os
  estados das texture stages (`gfx/ffp.c`). Os draws com vertex shader mas sem pixel shader, que
  antes eram ignorados, também são agora renderizados.
- **Os vértices pré-transformados (XYZRHW)** ignoram o vertex shader associado, como no D3D9.
- **Threads e sincronização:** as pilhas das threads são libertadas quando uma thread termina, e
  o `PulseEvent` liberta as threads que estão à espera nesse momento.
- **Executável:** encontrado como `game.exe` ou `launcher.exe`. O recorte 16:9 só se aplica ao KOF
  XIII Climax, por isso os jogos verdadeiramente 4:3 mantêm o frame completo.
- **No tablet:** o KOF '98 UM a 60 fps no RetroArch, cinco minutos sem uma paragem. Isso exigiu
  threads de temporizador reutilizáveis: os temporizadores de disparo único esgotavam a tabela de
  handles. A correção da falha do BlazBlue CT está confirmada em três combates automatizados
  completos; as suas pausas de carregamento são agora de 0.3-0.5 s.

## 2026-11-13: BlazBlue CT no Android {#2026-11-13-blazblue-ct-on-android}

- **No tablet:** 60 fps no modo attract e nos combates no RetroArch. Continuam a existir pausas de
  carregamento de 0.3-0.7 s na seleção de personagem e no início do combate.
- **Descodificador de sprites:** o expansor RLE de sprites do próprio CT tornou-se uma nativa;
  idêntico pixel a pixel.
- **Efeitos:** os parâmetros de textura do D3DX começam a NULL. O CT desenhava antes de definir
  um, o que falhava no tablet no início do combate. A correção ainda precisa de ser verificada no
  tablet.
- **Documentação:** este conjunto de documentação, com o estado de todas as bibliotecas Type X e
  Type X2.

## 2026-11-08: BlazBlue Calamity Trigger {#2026-11-08-blazblue-calamity-trigger}

- **A correr em macOS:** modo attract, seleção de personagem e combates.
- **Recompilador:** importadores de flags para as verificações `/RTC` do MSVC; a descoberta deixa
  de ficar em ciclo nos intervalos rejeitados.
- **Placa de I/O:** o JVS responde ao handshake do controlador da placa de I/O do CT.
- **Threads:** uma thread que se suspende a si própria bloqueia agora.

## 2026-11-08: BlazBlue Continuum Shift {#2026-11-08-blazblue-continuum-shift}

- **Gráficos:**
  - efeitos D3DX compilados (parser de fx_2_0, VM de preshaders, `ID3DXEffect`);
  - shaders ps_1_x;
  - `StretchRect` como blit na GPU.
- **Vídeo de abertura:** através do filtro de renderização DirectShow do próprio jogo.
- **Controlos:** esquemas de 8 botões por jogo e entrada automatizada para o jogador 2.
- **Android:** RLE de sprites nativo, envios com troca de canais BGRA e `UpdateTexture` a partir
  da origem: a pior pausa passou de ~430 para ~230 ms. A saída é limpa.
- **Configuração do projeto:** configuração de lint (`.clang-format`, `.clang-tidy`,
  `tools/lint.sh`), `CLAUDE.md` / `AGENTS.md`.

## 2026-11-07: Super Street Fighter IV Arcade Edition {#2026-11-07-super-street-fighter-iv-arcade-edition}

- **Do que o SSF4 precisou:** assembly de shaders D3D9, múltiplos render targets, stubs de Winsock
  e um patch para o limitador de frames.
- **Acelerações no Android:**
  - um frame em curso;
  - variantes de shader com alpha test;
  - pixel shaders fp16;
  - RGB565 para DXT1;
  - prioridades das threads.
- **Variáveis de profiling:** `X2_PROF`, `X2_CSPROF`, `X2_GPUTIME`, `X2_AB`.

## 2026-11-06: Core do RetroArch, Android, KOF XIII Climax {#2026-11-06-retroarch-core-android-kof-xiii-climax}

- **Core do RetroArch:** um core libretro com todos os jogos, um caminho de arranque partilhado e o
  frontend de teste `retro_host`.
- **Android:** o backend de tipos de letra stb_truetype, um overlay tátil e a integração com o
  ES-DE.
- **Climax:**
  - flags transportadas para fora dos auxiliares x87 do CRT do MSVC (corrigiu o `sin`);
  - backbuffer a 2× com um recorte 16:9.
- **Controlos:**
  - numeração dos botões do KOF verificada no teste de I/O;
  - esquema de comando compatível com o FBNeo;
  - manter Select premido para o menu de teste.
- **Pausas de carregamento:**
  - envios de texturas diferidos;
  - nativas para a zlib e um ciclo de preenchimento de bytes.

## 2026-11-05: Primeira versão {#2026-11-05-first-release}

- **Recompilador:** a descoberta e o lifter x86 → C.
- **Runtime:**
  - Win32, D3D9 e DirectSound;
  - vídeos DirectShow através do FFmpeg;
  - a placa JVS;
  - o renderer GL.
- **Jogos:** o KOF XII corre o modo attract e o jogo a 60 fps em macOS; o KOF XIII Climax em fase
  de arranque.
