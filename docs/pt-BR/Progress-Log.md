<!-- translated from docs/Progress-Log.md at 0066c46 -->

# Registro de progresso

> **Tradução de 2026-12-19.** Esta página pode estar desatualizada: a [página em inglês](../Progress-Log.md) é a referência mais precisa e atual. <!-- i18n-notice -->

Marcos, do mais recente para o mais antigo. O `git log` tem os detalhes.

## 2026-12-19: Rich Presence do Discord {#2026-12-19-discord-rich-presence}

- O player de desktop mostra o jogo e o tempo jogado no perfil do Discord do jogador, pelo IPC local do app do Discord (um socket Unix, um named pipe no Windows), escrito em C na sua própria thread (`runtime/src/discord.c`) em vez de usar o SDK proprietário do Discord. O descritor de cada jogo agora traz o seu título (`X2GameTables.title`, da cadeia de rótulos do `runtime/CMakeLists.txt`). Desligado com `X2_DISCORD=0` ou em Configurações → Geral do launcher.

## 2026-12-19: gabinetes e encoders de fliperama sem fork {#2026-12-19-cabinets-and-arcade-encoders-without-a-fork}

- Um fork tinha mudado o código de entrada para servir ao próprio controle; agora o mapa de botões serve para qualquer gabinete sem mexer no código: o `X2_PAD` aceita ficha (`k`) e Start (`s`) como destinos, mapeia back, start, misc e as quatro paletas traseiras, e chama de `b0`-`b31` os botões de um controle que o SDL não tem mapeado. Esse controle abre como um joystick simples (hat ou primeiros eixos como direcional); os botões brutos de um controle mapeado só contam onde o `X2_PAD` os nomeia, e só quando o SDL não informa um botão de gamepad para o mesmo aperto.
- No core do RetroArch, Select e Start seguem `back` e `start` do mesmo mapa. O editor de layout do launcher ganhou linhas de Ficha e Start e lê botões brutos pelo Atribuir.

## 2026-12-18: nosso próprio compilador GLSL → SPIR-V; nada de C++ na build {#2026-12-18-our-own-glsl-spir-v-compiler-no-c-left-in-the-build}

- `gfx/glsl_spv.c` (cerca de 2.700 linhas de C) substitui o glslang no backend Vulkan: um pré-processador, um parser e um gerador de SPIR-V 1.3 para o subconjunto de GLSL que nossos tradutores e os shaders do próprio backend usam (blocos std140 / std430, push constants, samplers inclusive de sombra, fluxo de controle estruturado, funções do usuário embutidas nas chamadas, dobra de constantes). A build não compila mais C++ nosso: o projeto raiz é só C, e o core do Android não linka mais a libc++ (o SDL ainda compila seus poucos arquivos C++ no Android).
- Verificado offline contra o glslang: todos os shaders extraídos dos 14 jogos (mais os shaders de DXT e de overlay do backend), em todas as variantes de defines, 3.143 módulos: todos passam no `spirv-val --target-env vulkan1.1`, e a contagem de operações bate com a do glslang (depois de embutir a saída dele) exceto os selects usados para `?:` sem efeitos colaterais. As decorações RelaxedPrecision batem com as do glslang em todas as operações aritméticas das variantes mediump.
- No tablet (Vulkan): KOF XII, XIII, XIII Climax, BlazBlue CS, KOF MI RA e KOF 2002 UM rodam o modo attract sem nenhuma falha de compilação; o vídeo do KOF MI RA bate com o renderizador GL. O cache de SPIR-V passou para `vk-spv.pack` (os caches antigos do glslang são apagados ao carregar).

## 2026-12-18: o recompilador em Rust {#2026-12-18-the-recompiler-in-rust}

- O `x2recomp` (2.300 linhas de C++) e as ferramentas em C++ (`arc`, `kofarc`, `lifttest`) agora são Rust, num único workspace do Cargo na raiz do repositório (o launcher continua um projeto Cargo separado). As linguagens do projeto são C (runtime) e Rust (recompilador, ferramentas, back end do launcher), mais TypeScript no front end do launcher. O glslang, linkado no runtime para o Vulkan, é o único C++ que sobra, e é de terceiros.
- Uma tradução linha a linha: Capstone pela API C bruta (`capstone-sys`, que compila o Capstone 5.0.6 incluído a partir do código-fonte), os mesmos mapas e conjuntos na mesma ordem, as mesmas strings de formato. Verificado contra a build em C++ linkada ao mesmo Capstone: os 13 executáveis de jogos e launchers dão saída `gen/` idêntica byte a byte (também com `--no-natives` e `--entry`), o gerador de testes do lifter escreve arquivos `tests.c` idênticos, e o `lifttest` imprime resultados idênticos nos 2.362 testes do SSF4 AE com as mesmas entradas aleatórias (`std::mt19937` portado). As pastas `gen/` feitas pela build anterior com o Capstone 5.0.9 do Homebrew também são idênticas.
- O `kofarc` decifra TXAC pelo `txac.c` do runtime como antes, achando a chave sozinho (sem `dirent.h` no MSVC); o `arc` descomprime com `flate2`. O CMake roda o cargo para cada programa e o copia para o caminho de sempre (`build/recompiler/x2recomp`, `build/tools/arc`, ...), então o kit, o CI e a documentação mantêm os caminhos; `X2_FETCH_CAPSTONE` e os pacotes do Capstone saíram.

## 2026-12-17: Layouts de controle dos consoles por padrão {#2026-12-17-console-controller-layouts-by-default}

- O layout de controle padrão de cada jogo (`padmap.c`, o `controls.ts` do launcher) agora é o da sua versão de PS3 / Xbox 360, tirado dos manuais e guias dos consoles: todo KOF como KOF XII / XIII (A C em Square Triangle, B D em Cross Circle, L1 A+C, L2 B+D, R1 A+B, R2 C+D); os botões frontais do BlazBlue CS de PS3 para BlazBlue CT / CS, Chaos Breaker e Samurai Shodown EoD (A B C D em Square Triangle Circle Cross); o próprio do Persona 4 Arena (A B C D em Square Cross Triangle Circle). O padrão do SSF4 AE já era o do PS3.
- Não encontrados para nenhum console: os mapas completos de botões do Samurai Shodown Sen e do Dark Awake (o port de PS3 do Chaos Breaker), os botões de ombro do KOF '98 UM e do 2002 UM; esses jogos seguem a sua família.

## 2026-12-14: A música MIDI do Chaos Breaker (DirectMusic) {#2026-12-14-chaos-breakers-midi-music-directmusic}

- O Chaos Breaker toca suas 38 faixas de BGM (`sound/midi/NN.mid`) pelo DirectMusic 8; o `CoCreateInstance(CLSID_DirectMusic)` falhava, então o jogo rodava em silêncio, fora os efeitos sonoros (relatado em [#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)).
- O uso que o jogo faz, lido do seu código: `IDirectMusic8` (`SetDirectSound`, `GetDefaultPort`, `Activate`, `EnumPort`), a performance (`InitAudio`, `PlaySegmentEx`, `StopEx`, `CloseDown`, `GUID_PerfMasterVolume` para volume e fades), o loader (`GetObject` a partir da memória) e os segmentos (`SetRepeats`, loops do segmento inteiro). Cada troca de faixa desmonta tudo isso e monta de novo.
- O `hle/dmusic.c` implementa esses objetos com um sequenciador sobre o TinySoundFont (MIT, `tsf.h` / `tml.h`), mixado pelo `x2_dsound_mix` para que a música siga o relógio de áudio. A SoundFont é a GeneralUser GS 2.0.3, embutida na biblioteca do jogo com `.incbin` (`x2/embed.h`) e referenciada por novos campos de `X2GameTables`; o CMake e o launcher a baixam do asset da release do projeto e conferem seu SHA-256.
- Níveis medidos com o novo dump WAV `X2_AUDIO_DUMP`: a 0 dB a música do attract chegava a picos de +5 dBFS, cerca de 10 dB acima dos efeitos sonoros das lutas; o sintetizador agora renderiza a -12 dB (música em torno de -21 dB RMS, picos de -6 a -10 dBFS no volume master padrão do jogo, de -3.7 dB).
## 2026-12-11: A pasta de dados pode mudar de lugar; Vulkan no core do RetroArch para desktop {#2026-12-11-the-data-folder-can-move-vulkan-in-the-desktop-retroarch-core}

- **Sobre → Pasta de dados → Alterar…** ([#15](https://github.com/PabloVSouza/typex2-recomp/issues/15): configurações e builds no mesmo disco que os jogos, mantidas após reinstalar o sistema):
  - O `datadir.rs` resolve a pasta: `X2_DATA`, depois `portable.txt` ao lado do app (Windows: a pasta do launcher; Linux: a do AppImage) para usar `data/` ali, depois o caminho em `data-folder.txt` na pasta padrão, depois o padrão. O `data_dir()` do `x2-player` segue a mesma ordem.
  - A troca move só os itens do launcher (o armazenamento da web view compartilha a pasta padrão no Linux), copia entre discos mantendo os symlinks do LLVM, descarta `work/build` (os caches do CMake guardam o caminho) e depois reinicia o app. Um destino que já tem um `config.json` é adotado sem mover nada.
  - Teste unitário: mover, recusas (arquivos alheios, uma pasta dentro da atual), adotar, mover de volta. O player encontrou uma biblioteca e suas configurações pelo `data-folder.txt` com um HOME temporário e voltou ao padrão quando a pasta não existia.
- **Vulkan no core do RetroArch para desktop** (Linux, Windows; um passo rumo a um core para Raspberry Pi):
  - O caminho Vulkan do core (a interface de negociação do RetroArch, `gfx_vk.c` no dispositivo dele) era só para Android por escolha de build. Agora é compilado também para Linux e Windows (`X2_CORE_VULKAN`, ligado).
  - `gfx/vk_api.h`: com `X2_VK_LOAD` o core é compilado com `VK_NO_PROTOTYPES` e pega todos os 89 pontos de entrada que chama do `vkGetInstanceProcAddr` do RetroArch (na criação do dispositivo, e de novo no `context_reset` para uma nova instância da biblioteca). Nenhuma biblioteca Vulkan é linkada, então o core carrega onde não há driver Vulkan. Headers: os do sistema, senão os Vulkan-Headers baixados.
  - O core do Linux linka a libstdc++ estaticamente (o glslang é C++) para carregar em distribuições mais antigas.
  - Feito cross-build para Windows aqui: a DLL não importa nenhuma DLL de Vulkan ou de runtime C++ e exporta só `retro_*`. Os cores de macOS e Android compilam sem mudanças. Ainda não rodado no RetroArch em Linux ou Windows.

## 2026-12-11: Os jogos iniciam sem o launcher; dois relatos respondidos pelo código dos jogos {#2026-12-11-games-start-without-the-launcher-two-reports-answered-from-the-games-code}

- **`x2-player "<game folder>"`** ([#15](https://github.com/PabloVSouza/typex2-recomp/issues/15), um gabinete de arcade):
  - Sem `--game-lib`, o player lê o `game.exe` da pasta (base, tamanho, entrada), abre as bibliotecas em `work/games/*/lib/` do launcher até uma bater, e aplica o `x2.env` desse jogo que está ali. As linhas do arquivo não sobrescrevem variáveis já definidas.
  - O launcher grava esse arquivo a cada mudança de configuração, e na inicialização para configurações mais antigas. É o `x2.env` do Android mais o `X2_FULLSCREEN`.
  - Testado no KOF '98 UM com uma biblioteca compilada numa pasta de dados temporária.
- **Sobre → Adicionar ao PATH** (`player_path.rs`):
  - macOS / Linux: um script marcado em `~/.local/bin`, mais uma linha marcada no `~/.zprofile` no macOS.
  - AppImage: o script roda o AppImage com `--x2-player`, e o launcher executa o seu próprio player.
  - Windows: o `bin` do kit no Path do usuário, via PowerShell.
  - Um teste unitário com um HOME temporário cobre o script, a linha do profile e deixar arquivos alheios em paz.
- **O DIFFICULTY do KOF XII funciona** ([#17](https://github.com/PabloVSouza/typex2-recomp/issues/17)):
  - Ele fica num singleton de configurações em 0x6e7458 (+8: 0 EASY, 1 NORMAL, 2 HARD). Esse endereço veio de comparar dumps de memória de boots com e sem a configuração salva.
  - O código do arcade define o nível da CPU como `0.1 × (stage − 1) + 0.5 × difficulty`, limitado a 0..1. Uma luta rastreada em EASY leu 0.0.
  - A configuração sobrevive ao SAVE & EXIT. No modo "versus" o jogo lê +0x24 no lugar.
- **O sangue do Samurai Shodown EoD** ([#16](https://github.com/PabloVSouza/typex2-recomp/issues/16)): o GAME SETTING escolhe o menu com BLOOD só quando o `sv/CONFIG.BIN` foi carregado (a flag em 0x18aa9b0, definida pelo loader em 0x41e0b8). Uma instalação nova o mostra depois do primeiro SAVE & EXIT. Com BLOOD ON uma luta desenha sangue.

## 2026-12-08: Os sons de golpe do KOF MI RA {#2026-12-08-kof-mi-ras-hit-sounds}

- **Buffers de disparo único voltam ao início no fim.** Relatado como "alguns efeitos sonoros de golpe mudos"
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)). O jogo duplica cada
  som num pool e toca as cópias de novo só com `Play` (6 chamadas a `SetCurrentPosition`
  numa luta). O `advance` (`dsound.c`) deixava um buffer sem loop que tocou até o fim
  com o cursor lá, então 70 de 133 reproduções numa luta automatizada começavam no fim e
  paravam na hora. O DirectSound (e o Wine) põem o cursor de volta em 0: feito aqui também; o
  áudio da luta fica 3.8 dB mais alto em média com os golpes de volta.

## 2026-12-07: dois jogadores num só teclado {#2026-12-07-two-players-on-one-keyboard}

- **Teclas como controles.** O teclado do player standalone era fixo (setas e Z X C V para o jogador
  1, só start e ficha para o jogador 2). As teclas de cada jogador agora representam um gamepad: direções,
  start, ficha e os dez botões do controle, que apertam o que o layout de controle do jogo diz, então todo
  jogo ganha seus botões e um `X2_PAD` personalizado vale também para as teclas. As teclas são nomeadas pela
  posição, como os navegadores as nomeiam (KeyboardEvent.code), então a seção Teclado do launcher
  as captura conforme são apertadas e salva `X2_KEYS` com o que difere dos padrões
  (`keymap_init`, `platform_sdl.c`).

## 2026-12-07: resolução, proporção e modo de tela para todos os jogos {#2026-12-07-resolution-aspect-ratio-and-display-mode-for-every-game}

- **Modos SD.** Pedido de 4:3 num CRT ([#15](https://github.com/PabloVSouza/typex2-recomp/issues/15)):
  o KOF XII escolhe 1280×720 ou 640×480 a partir de um byte das informações da placa de E/S (`0x6da3c4`), a mesma
  ordem da lista de recursos que muda o Samurai Shodown EoD. O `X2_HD=0` agora vale para todos os jogos;
  rodado nos 14, ele dá 640×480 também no SSF4 AE, nos dois BlazBlue, no KOF XII e no Persona 4 Arena.
  SSF4 AE e BlazBlue CT montam uma imagem 4:3 (o BlazBlue corta as laterais da arte); o KOF XII
  desenha sua imagem 16:9 entre faixas, BlazBlue CS e Persona 4 Arena uma 5:3 (como no seu
  1280×768). O `x2_picture_height` (`boot.c`) dá essa faixa a cada front end, generalizando o corte do KOF
  XIII Climax.
- **Proporção e modo de tela.** `X2_ASPECT` (stretch, 4:3, 16:9) no `gfx_present_fit`, que os
  três renderizadores compartilham; `X2_DISPLAY_MODE` muda o modo da tela em tela cheia. O launcher
  mostra as resoluções de cada jogo (`games.rs`), o core do RetroArch tem uma opção Resolution.

## 2026-12-06: o launcher lê a saída dos jogos qualquer que seja a codificação {#2026-12-06-the-launcher-reads-game-output-whatever-its-encoding}

- **Os jogos congelavam quando iniciados pelo launcher** assim que imprimiam uma linha que não era UTF-8:
  o launcher lia a saída deles com o `lines()` do Rust, que falha em UTF-8 inválido, e o
  `map_while(Ok)` encerrava o leitor. Nada esvaziava o pipe depois disso, então o jogo bloqueava
  numa escrita posterior. O KOF '98 UM imprime Shift-JIS na seleção de membros e congelava no SAVE&EXIT do seu
  menu de teste ([#14](https://github.com/PabloVSouza/typex2-recomp/issues/14)); iniciado de um
  shell, nunca congelava. O `output_lines` (`lib.rs`) substitui os bytes inválidos, para o jogo
  e para as ferramentas de build.

## 2026-12-06: O som em streaming do Gouketsuji {#2026-12-06-gouketsujis-streamed-sound}

- **Buffers do DirectSound cujo tamanho não é um número inteiro de frames** tocam como um anel de bytes: o Gouketsuji
  envia em streaming blocos de 22050 bytes para buffers estéreo de 16 bits de 56447 bytes, em offsets tomados em módulo do
  tamanho, então cada volta muda onde os frames começam (em 3 bytes ali). O mixer acompanha essa fase
  e lê frames atravessando o fim do buffer; leituras alinhadas a frames tinham transformado a música em
  ruído depois da primeira volta ([#13](https://github.com/PabloVSouza/typex2-recomp/issues/13)).
  Buffers de frames inteiros (todos os outros jogos) leem exatamente como antes.

## 2026-12-05: texturas de volume {#2026-12-05-volume-textures}

- **Texturas de volume (3D)** nos três renderizadores (GL `GL_TEXTURE_3D`, Metal `MTLTextureType3D`,
  imagens 3D no Vulkan), `CreateVolumeTexture` do D3D9 / D3D8 (LockBox, UnlockBox, GetLevelDesc) e o
  `D3DXCreateVolumeTextureFromFileInMemoryEx` do D3DX. Os uploads endereçam a fatia z do nível l como
  `z << 4 | l`, como fazem as faces de cubo; o front end converte os volumes para BGRA8 (ou mantém RGBA16F /
  RGBA32F), então os renderizadores não lidam com formatos 3D comprimidos ou de 16 bits. O Persona 4 Arena carrega
  uma (128×128×8 DXT1) em alguns estágios e travava ali sem isso
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)).

## 2026-12-02: todos os jogos testados à mão no macOS e no Android {#2026-12-02-every-game-tested-by-hand-on-macos-and-android}

- O mantenedor jogou todos os jogos suportados no macOS e no app Android, exceto
  Samurai Shodown: Edge of Destiny (em andamento); a documentação remove as notas "automatizado" e "ainda não
  jogado à mão". Os status no RetroArch não mudaram.

## 2026-12-01: Persona 4 The Ultimate in Mayonaka Arena; XACT 3 {#2026-12-01-persona-4-the-ultimate-in-mayonaka-arena-xact-3}

- **XACT 3** (`hle/xact.c`): o motor de som do Persona 4 Arena, criado via COM. Ele lê
  as configurações globais (categorias, variáveis), os sound banks (cues simples e complexos, sons,
  trilhas, eventos play-wave, variações de wave e de som) e os wave banks em memória (MS ADPCM e
  PCM), e mixa as vozes dos cues na saída do DirectSound. Os layouts seguem o FACT do FAudio.
  Ainda não: curvas RPC, DSP, transições, eventos de volume / pitch, notificações, banks em streaming.
- **O Persona 4 Arena** passa da inicialização do som e do boot do NESiCAxLive e roda o seu
  modo attract offline ("NESiCA can't be used"): a libnesys dele lê primeiro um status em cada
  resposta (1 = ok: hello, IP global, configurações de rede), aceita uma chave `card_id` como cartão (o que
  leva ao MSXML 4), e depois do hello espera o estado do cartão, a requisição 0x2, respondida com
  a resposta 0x106 (sem cartão). Ficha e start funcionam, e a seleção de personagens aparece (elenco, perfis,
  timer) depois que mais duas requisições são respondidas: início de jogo (0x4, resposta 0x110) e o log de
  receita (0x1d, resposta 0x124 ecoando os primeiros 8 bytes da requisição); a cena dele espera uma fila de
  tarefas NESiCA vazia. O `CreateFontA` cria uma fonte de verdade (era um handle substituto, que deixava o
  `GetGlyphOutline` sem fonte e o jogo com um `bad_alloc`).
- **Lutas:** os scripts dos personagens são criptografados com TXAC e este dump não tem
  chave `TypeXmulti/txac` (a chave do KOF XIII Climax não os abre). TeknoParrot / OpenParrot
  e windowsarcadeloader trazem as chaves de serviço de cada jogo no seu código-fonte; o projeto
  não guarda nenhuma (decisão do mantenedor): o launcher baixa o código-fonte do OpenParrot num
  commit fixado, confere o SHA-256 da chave e a grava na pasta do jogo (`keys.rs`).
  Com ela as lutas rodam com HUD, narração e som (até 8 vozes XACT).
  O painel dele é o do BlazBlue (A B C D em SHOT1-4); Metal e GL desenham a seleção de personagens igual.

## 2026-11-30: Chaos Breaker {#2026-11-30-chaos-breaker}

- **Chaos Breaker** (Type X, 2004, `chaosbreaker`), o primeiro jogo no motor próprio da Taito,
  roda no macOS: modo attract, ficha / start, How to Play, seleção de personagem e de ordem,
  lutas com controles funcionando, o menu de teste; Metal e GL desenham os mesmos frames. Ele precisou
  de duas chamadas Win32 (a área de trabalho do `SystemParametersInfoA`, `SearchPathA`); o Direct3D 8 roda
  sobre o D3D9 como no KOF MI Regulation A, e a placa de E/S é JVS na COM2.
- O painel dele é o do BlazBlue (A B C D em SHOT1-4), então ele entra nessa família no `padmap.c`, nos
  presets de stick do core e nos layouts do launcher. O KOF '98 UM FE, adicionado mais cedo hoje,
  estava faltando no preset de stick KOF do core.

## 2026-11-30: The King of Fighters '98 Ultimate Match Final Edition; arquivos BMP no D3DX {#2026-11-30-the-king-of-fighters-98-ultimate-match-final-edition-bmp-files-in-d3dx}

- **KOF '98 UM Final Edition** (NESiCAxLive, `kof98umfe`) roda: modo attract, o menu
  de teste, o aviso do NESiCA, seleção de modo / membros / ordem e lutas no macOS (Metal e
  GL), e uma luta automatizada a 60 fps no app Android (Vulkan, cerca de 3 ms de trabalho do jogo
  por frame). Ele é feito como o KOF 2002 UM e não precisou de nenhuma E/S nova: a placa de E/S FAST
  (`iDmacDrv32.dll`) para os controles, o leitor de cartões NESiCA na COM2, o cliente do pipe
  nesys. O texto em japonês precisou da code page 932, como os outros jogos NESiCAxLive.
- **Arquivos BMP no D3DX** (`image.c`: 8, 24 e 32 bits sem compressão). O modo attract
  travava depois de uns dois minutos e meio numa chamada pelo endereço 0x410: o jogo
  carrega suas telas de logo de BMPs de 24 bits com `D3DXCreateTextureFromFileExA` e adiciona
  cada resultado a uma lista sem conferir, a partir de uma variável não inicializada. Os carregamentos
  que falhavam deixavam ali um ponteiro velho, uma textura de paleta que o jogo liberava de novo depois. O KOF
  2002 UM carrega os mesmos arquivos e tinha o mesmo crash no modo attract (agora corrigido); o KOF MI
  Regulation A, o outro jogo com nomes de BMP, os carrega por conta própria (frames sem mudança).
- Encontrado no caminho: o `X2_SHOT` mantém o jogo rodando depois do último frame a menos que
  `X2_SHOT_EXIT=1` esteja definido, e uma execução parada com SIGTERM registra `ExitProcess(0)`; nenhum dos dois
  é o jogo saindo.

## 2026-11-26: Slots de textura vazios leem preto transparente (o estágio do Bang no BlazBlue CT) {#2026-11-26-empty-texture-slots-read-transparent-black-blazblue-cts-bang-stage}

- **Formas pretas no estágio do Bang** (issue #7): o templo, os postes e
  correntes do primeiro plano e as engrenagens saíam como silhuetas pretas em todos os renderizadores. O pixel
  shader deles amostra um overlay no sampler 0 (segundas coordenadas de textura) e a
  textura difusa no sampler 1, e usa o overlay só onde o alfa dele é maior que 0.
  O jogo deixa o sampler 0 vazio nessas malhas; o nosso substituto para um slot vazio
  era preto opaco, então o overlay multiplicava a cor até o preto. O substituto
  agora é (0, 0, 0, 0) no GL, no Metal e no Vulkan, que é o que o gabinete evidentemente
  retorna. As capturas do modo attract de todos os jogos não mostram mudança além do timing de cada execução
  (a build antiga, recompilada, difere de si mesma na mesma medida).
- `X2_DRAWLOG_PX=x,y` escolhe o pixel que o log de draws do GL informa depois de cada draw.

## 2026-11-26: Ids de thread antes de a thread rodar; o core faz o replay na sua própria thread (Gouketsuji a 60 fps no RetroArch) {#2026-11-26-thread-ids-before-the-thread-runs-the-core-replays-on-its-own-thread-gouketsuji-60-fps-in-retroarch}

- **O travamento no boot do KOF 2002 UM** na autenticação do servidor (cerca de 1 boot em 8): a libnesys
  inicia suas threads de pipe com `_beginthreadex(..., &entry->id)`, e cada thread
  procura a si mesma nessa tabela por `GetCurrentThreadId`. O `CreateThread` gravava
  `*lpThreadId` depois de iniciar a thread, então uma thread que rodasse primeiro não se
  encontrava e saía. O `CreateThread` e o `_beginthreadex` do HLE agora criam a
  thread suspensa, gravam o id e então a retomam. 16 boots de 16 passaram;
  o modo attract de todos os jogos foi conferido.
- **Gouketsuji no RetroArch: 60 fps** (eram cerca de 46 nas lutas). Três limites se somavam:
  - **Replay no `retro_run`.** O core reproduzia os frames do jogo na thread do RetroArch,
    em série com a espera de vsync no `video_cb` e a sincronização de áudio (4-6 ms de
    replay + 4-8 + 4-6 ms). O core Vulkan agora faz o replay na sua própria thread
    (`X2_REPLAY_THREAD=0` para o jeito antigo); o `retro_run` pega um frame reproduzido
    por chamada e o copia sob um lock compartilhado com o replay. Duas armadilhas
    no caminho: o relógio do guest contava os frames reproduzidos, que a thread
    reproduz de uma vez, então o guest rodava com o dobro da velocidade (agora conta os frames
    entregues ao frontend, `gfx_clock_count_shown`); e pegar todos os frames reproduzidos
    de uma vez, ou contar um por chamada de `gfx_vk_run_frames` quando ela reproduz
    dois, perdia a vantagem de um frame e voltava ao lockstep (30 fps).
  - **GPU.** Cerca de 146 trocas de render target por frame (sprites montados num
    target de 2048x1024 na resolução do jogo, depois copiados para o backbuffer): 15
    ms de GPU em 2x, demais ao lado do desenho do próprio RetroArch. O 2x não acrescenta detalhe
    aqui, então o backbuffer fica em 1x por padrão neste jogo (7-11 ms). Uma área de
    renderização menor reduziu os passes do backbuffer de 6.2 para 3.8 ms na Mali, mas não
    os de 2048x1024 (não levado adiante).
  - **O limitador de frames do jogo** (15.78 ms depois do frame anterior) brigava com o
    relógio do RetroArch: desligado no core (`X2_LIMITER=1` o mantém); com ele, as lutas
    rodavam a 18-24 ms por frame mesmo com a thread de replay.
  - SSF4 no RetroArch: a mesma proporção de frames atrasados com e sem a thread
    (duas execuções cada); reset, fechar e trocar de jogo conferidos no tablet.

## 2026-11-26: 0.7.0; Shift-JIS para os jogos NESiCAxLive {#2026-11-26-070-shift-jis-for-the-nesicaxlive-games}

- **Code page 932** para KOF 2002 UM e Gouketsuji (`cp932.c`, uma tabela gerada
  uma vez a partir do iconv do host): `GetACP`, `GetCPInfo`, `IsDBCSLeadByte`, as duas
  conversões, `GetGlyphOutlineA` e o `DrawTextA` e os nomes de fontes do D3DX. A tela de boot do KOF
  2002 UM aparece corretamente; ela mostra que o controle exclusivo do NESiCA
  falhou, porque o cliente informa que não há cartão (um id de cartão levaria ao
  MSXML 4).
- **Peso black no Android**: o Gouketsuji pede peso 900; o negrito sintético
  para ele engrossa os traços em em / 9 (era em / 14).
- **Execuções no RetroArch** no tablet: o KOF 2002 UM luta a 60 fps (1.9 ms de trabalho do jogo
  por frame). O Gouketsuji roda a 40-58 fps: ele espera o seu próprio timer depois
  de cada Present, em série com o relógio do RetroArch. Dois frames em andamento, e
  não esperar o frame de jeito nenhum, foram ambos piores (reproduzindo os frames
  enfileirados); deixado para depois da release.
- 0.7.0 lançada: KOF 2002 UM, Gouketsuji, as configurações e o controle de toque do core,
  a correção da barreira no Vulkan, texturas de 16 bits no OpenGL ES.

## 2026-11-25: Layouts de botões de toque; o core do RetroArch ganha todas as configurações, por jogo; texturas de 16 bits no OpenGL ES {#2026-11-25-touch-button-layouts-the-retroarch-core-gets-every-setting-per-game-opengl-es-16-bit-textures}

- **Botões de toque** (standalone e app): o layout deste projeto, Neo Geo (A B C D
  em uma fileira) ou um controle personalizado de duas fileiras de quatro (`X2_TOUCH_BUTTONS`, as
  configurações de jogo do launcher). Os botões foram para mais perto da borda da tela, COIN
  / START para o meio de baixo (para cima quando três ou quatro colunas não deixam
  espaço).
- **Os overlays são compartilhados** (`overlay.c`): o contador de FPS e o controle de toque
  saíram do `platform_sdl.c` sem mudanças (os frames GL do standalone são idênticos byte a byte),
  então o core também os desenha: no framebuffer do RetroArch com GL, e com
  Vulkan desenhando a sua imagem de saída em vez de copiá-la quando há overlays
  na fila (`gfx_vk_output`). O ponteiro do RetroArch numera os toques por ordem, então
  cada um é associado ao dedo mais próximo do frame anterior.
- **Até as bordas da tela.** O RetroArch coloca faixas na imagem do core, então
  os overlays desenhados na imagem terminavam nas bordas dela. Enquanto o controle de toque ou
  o contador de FPS aparece, a imagem do core assume o formato da tela (perguntado ao
  Android via JNI: `getRealMetrics`, uma vez por segundo por causa da rotação), com a
  imagem centralizada nela, ou em cima com o controle embaixo na vertical.
- **As opções do core** trazem todas as configurações da página do jogo no app. Por jogo, sem
  o "Save Game Options" do RetroArch: o core mantém `<saves>/typex2/<game>.opt`,
  empurra os valores para o menu quando o jogo começa
  (`RETRO_ENVIRONMENT_SET_VARIABLE`) e salva cada mudança. Só os slots de toque personalizados do jogo
  atual são listados (oito por família de botões, rotulados com os
  nomes do jogo). O `x2.env` guarda os switches de depuração; as configurações do core
  têm prioridade sobre ele (`x2_env_override`, depois que o `x2_boot` lê o `x2.env` de novo).
- **O OpenGL ES desenhava os sprites do KOF '98 UM em preto.** As paletas dele são texturas A1R5G5B5,
  enviadas como `GL_BGRA` + `GL_UNSIGNED_SHORT_1_5_5_5_REV`, que o
  OpenGL ES 3 rejeita; a paleta ficava vazia. Elas (e as A4R4G4B4) agora são
  convertidas para `5_5_5_1` / `4_4_4_4` no upload. Encontrado despejando a
  textura de paleta (`X2_DUMPTEX`) no tablet e no Mac.
- O `retro_host` ganhou opções do core (`--option`, `--option-at`) e toques
  (`--touch`) para testá-lo sem o RetroArch.

## 2026-11-25: The King of Fighters 2002 Unlimited Match {#2026-11-25-the-king-of-fighters-2002-unlimited-match}

- **Segundo jogo NESiCAxLive no mesmo dia**, um dump no formato do TeknoParrot
  ([página](Game-KOF-2002-UM.md)). Depois de 24 imports faltando (OLE Automation,
  fontes GDI ANSI, named pipes, o D3DX de debug), ele não iniciava sem o
  cliente NESiCAxLive: tenta o pipe `\\.\pipe\nesys_games` a cada segundo.
- **O cliente** (`hle/nesys.c`): um pipe cujas leituras overlapped ficam pendentes
  até existir uma resposta. As requisições da sequência de boot e as respostas que elas esperam
  vieram do próprio código do jogo: o parser de respostas dele mapeia tipos de resposta para
  eventos, cada estado do boot marca o evento que espera e chama um sender que
  envia o número da requisição. Payloads vazios bastam (o jogo marca esses
  eventos como concluídos, digam o que disserem); um `card_id` vazio o mantém longe das suas
  requisições ao MSXML 4.
- **No caminho:** as funções do iDmacDrv32 são cdecl (a limpeza stdcall do HLE
  corrompia um `this` salvo); esperas em não-objetos falham na hora como no
  Windows; um glifo em branco tem 0 bytes, não `GDI_ERROR` (que virava um `new` de 4 GB
  e um `std::bad_alloc`; o `RaiseException` agora nomeia o tipo C++ e a cadeia de chamadas
  do guest); o leitor de cartões NESiCA no JVS (`0x26`, `0x61`, `0x62`); os A B C
  D dele em SHOT1-4 do gabinete (`kof_button` em `padmap.c`).
- Frames do Metal e do GL idênticos; os outros dez jogos sem mudanças. No tablet:
  uma luta automatizada a 60 fps com cerca de 1.3 ms de trabalho do jogo por frame.

## 2026-11-25: Gouketsuji Ichizoku Matsuri Senzo Kuyou; barreiras write-after-write no Vulkan {#2026-11-25-gouketsuji-ichizoku-matsuri-senzo-kuyou-vulkan-write-after-write-barriers}

- **Jogo novo** (pedido no Discord), a build NESiCAxLive (versão 1.0.1,
  2011/12/1). Da primeira execução às lutas em um dia; detalhes na
  [página dele](Game-Gouketsuji-Matsuri.md):
  - 18 imports faltando (chamadas de arquivo, registro e ini com caracteres largos, file
    mappings, `d3dx9_39.dll`), depois a placa de E/S `iDmacDrv32.dll` da Taito, lida
    como registradores (`hle/idmac.c`): os dois nós precisam aparecer como conectados ou o jogo
    mostra FAST IO INITIALIZE ERROR; um nó por jogador.
  - O sistema de tarefas dele sai das tarefas com `longjmp`. O lifter pareia cada chamada ao
    `_setjmp3` do MSVC com um `setjmp` do host; o dispatcher retoma ali quando
    o guest salta de volta.
  - Tudo é desenhado com `ID3DXSprite`, o menu de teste com `ID3DXFont`:
    os dois agora são reais (`hle/d3dx_sprite.c`, `hle/d3dx_font.c`).
  - O vídeo de abertura: o sample grabber informava o YV12 1280×720 do KOF XII
    fosse o que fosse pedido (o jogo copiava 720 linhas para a sua textura de 480 linhas,
    encontrado com um watchpoint de escrita), e o `WaitForCompletion` dizia "pronto" na hora.
  - Os frames do Metal e do GL são idênticos byte a byte; os modos attract dos outros nove jogos
    sem mudanças. No tablet: lutas automatizadas a 60 fps no app.
- **Validação do Vulkan (#7):** `X2_VK_VALIDATE=1` roda a camada da Khronos com
  verificações de sincronização. No tablet (o app de debug com a camada na sua
  pasta de dados) o BlazBlue CT mostrou WRITE_AFTER_WRITE: um `StretchRect` para um
  target ainda em `TRANSFER_DST`, e uploads de textura em sequência, não recebiam
  barreira, já que o `transition()` não grava nada quando o layout não
  muda. O `to_transfer_dst()` adiciona a barreira de escrita para escrita; a camada
  agora fica em silêncio durante uma luta, e o CT continua a 60 fps sem frames atrasados.
  O driver de desktop da NVIDIA pode ter executado essas escritas fora de ordem.
- **Os packs do Android carregam o runtime:** uma correção no runtime exige recompilar e enviar
  os packs; recompilar só o app (`x2app`) muda apenas o launcher.

## 2026-11-23: Texturas liberadas liberam seus níveis (crash do BlazBlue CT) {#2026-11-23-released-textures-free-their-levels-blazblue-ct-crash}

- **Relato (#6, Windows):** o BlazBlue CT travava depois de cerca de 11.000 frames:
  `vm_alloc(00000000, 100020, heap-large) failed`, depois uma falha no host no
  NULL que o jogo recebeu de volta.
- **Reproduzido no macOS:** a memória usada do guest crescia cerca de 300 MiB por
  luta do modo attract (1.25 GB no frame 27.000; o guest tem 2 GB). Os blocos grandes
  vivos vinham em pares de um loader (`0x415750`): uma textura e sua cópia de staging
  na memória do sistema, preenchida e copiada com `UpdateTexture`.
- **Causa:** as superfícies de nível de uma textura são objetos COM que guardam uma referência
  da textura e seus pixels na memória do guest. Liberar a textura
  liberava a textura mas nunca soltava essa referência, então todos os níveis continuavam
  vivos. Todos os jogos vazavam assim; o CT carrega as texturas de cada luta de novo.
- **Correção:** destruir uma textura (ou cube texture) libera seus níveis
  (`x2_com_release`), e um nível libera seus pixels quando a última referência
  some. Um nível que o jogo ainda segura (`GetSurfaceLevel`) continua vivo. Com save
  states em uso a textura é mantida como antes e libera seus níveis quando
  sai da lista de mantidos. O CT agora se estabiliza em cerca de 400 MiB ao longo de 30.000 frames.

## 2026-11-19: Entrada do RetroArch no Android, o texto do SSF4 no Vulkan {#2026-11-19-retroarch-input-on-android-ssf4s-text-on-vulkan}

- MP+MK (Focus Attack) falhava no RetroArch com um arcade stick: o stick
  informa os dois botões num só relatório evdev, mas o Android entrega ao RetroArch um
  evento de tecla de cada vez e, com Input Block Timeout 0, o segundo chega 16-31
  ms depois. 2 ms resolve (uma configuração do RetroArch, documentada). O `X2_PADLOG`
  comparado com `getevent -lt` mostrou isso; agora ele também registra as direções, o que mostrou que
  as falhas de super-movimentos vinham do stick, não do frontend.
- Marcas soltas em volta do texto pequeno do SSF4 no Vulkan: o cache de glifos é preenchido
  uma letra de cada vez, e uma imagem Vulkan nova contém o que uma textura liberada deixou
  na sua memória (GL e Metal entregam armazenamento zerado). Uma textura cujo primeiro
  upload é parcial agora é limpa antes. O `X2_DXT_CHECK=1` (a decodificação DXT na GPU
  lida de volta e comparada com o decodificador da CPU) descartou o decodificador no caminho.

## 2026-11-18: Samurai Shodown: Edge of Destiny a 60 fps no Android (modo SD) {#2026-11-18-samurai-shodown-edge-of-destiny-at-60-fps-on-android-sd-mode}

- A chave de HD não era o bit 0 da chave de sistema: o `main` testa o bit 0 do primeiro
  código de função na lista de recursos da placa de E/S (entradas de chave, 0x01, então HD
  sempre que a placa responde). Listar primeiro as entradas de ficha dá o modo
  SD, 640×480: cerca de 11 ms de tempo de GPU por frame de luta no tablet
  contra 16.5 ms em HD, então as lutas mantêm 60 fps. SD é o padrão no Android;
  o `X2_HD` escolhe.
- O present do Vulkan limpava a imagem da swapchain e fazia blit da imagem do jogo
  nela. Na Mali-G57 isso deixava um bloco de lixo no tile da tela
  onde termina uma imagem 4:3, e gravações de tela dos vídeos mostravam frames isolados
  com os overlays sobre uma imagem preta (clear sem blit). O
  present agora é um único render pass: clear, a imagem como um quad, os overlays.

## 2026-11-18: Samurai Shodown: Edge of Destiny no Android, no launcher {#2026-11-18-samurai-shodown-edge-of-destiny-on-android-in-the-launcher}

- **Launcher:** o jogo está listado (tamanho da imagem 0x3344000, entrada 0x4d9fa0;
  o `launcher.exe` tem a mesma identidade, o `game.exe` é encontrado primeiro) com um
  preset de stick de 8 botões.
- **Botões:** o INPUT TEST do menu de teste mostra A B C R em SHOT1-4 do gabinete,
  o painel do BlazBlue: o mesmo layout de controle padrão, R no lugar de D.
- **Shadow maps no Vulkan:** os samplers 2D de pixel lidos só por `x2_t2d` /
  `x2_t2dp` (`Sm3Info.samplers_shadow`) são `sampler2DShadow` na
  variante `X2_SHADOW<n>` (bits 1-16 da chave de variante do pixel shader), amostrados com um
  sampler de comparação (linear quando os formatos de depth filtram). O Metal usa a mesma
  máscara: um sampler também lido com LOD explícito nunca vira um depth2d.
  Todos os shaders despejados compilam com o glslang com e sem os defines
  de sombra.
- **Borda do shadow map:** o jogo define a borda com os bits de 1.0f
  (0x3f800000), "iluminado fora do mapa"; lida como cor, ela era preto
  transparente, depth 0, então o chão fora de um quadrado em volta dos lutadores ficava na
  sombra. Os samplers de comparação pegam o canal vermelho da borda (o depth).
- **Android:** roda no Vulkan do tablet de teste a 60 fps de jogo, mas a GPU
  precisa de cerca de 16.5 ms por frame de luta (a cena em 1152×648, ~9 ms), então a
  tela perde frames.

## 2026-11-17: As lutas do Samurai Shodown: Edge of Destiny são renderizadas {#2026-11-17-samurai-shodown-edge-of-destinys-fights-render}

- **Estágios:** são malhas `.X` desenhadas com `ID3DXMesh::DrawSubset`, cuja
  chamada a `SetStreamSource` passava um argumento a menos: o stride era lixo
  e todos os triângulos colapsavam. As chamadas ao guest do código de malhas agora contam os seus
  argumentos.
- **Lutadores:** silhuetas pretas. O shader deles adiciona uma luz pontual cuja
  constante 1/range é infinita quando não há nenhuma; o `cmp` do D3D9 seleciona o
  outro lado, mas a tradução misturava os dois e inf × 0 dava NaN. `cmp` /
  `cnd` agora são seleções (`mix` com um vetor booleano; uma sobrecarga no MSL), e
  `pow(0, 0)` é 1 como no hardware D3D9. 136 dos 774 shaders despejados
  mudam; todos compilam (Metal, glslang para Vulkan).
- **Estado dos effects:** `Begin` sem `D3DXFX_DONOTSAVESTATE` lembra cada
  estado do dispositivo que um passe muda, e `End` o restaura, como faz o D3DX.
- O modo attract de todos os outros jogos conferido de novo.

## 2026-11-17: Samurai Shodown: Edge of Destiny dá boot {#2026-11-17-samurai-shodown-edge-of-destiny-boots}

- **Jogo novo:** `games/sse`, a partir do `game.exe`. Modo attract, vídeos, ficha,
  seleção de personagens, telas de história e lutas rodam no macOS a 60 fps.
- **Modo HD:** o bit 0 da chave de sistema da placa de E/S seleciona o monitor HD
  (1280×720) na inicialização. As cópias do `game.exe` que circulam têm a chamada de inicialização do JVS
  e a sua espera trocadas por NOPs, então as chaves eram lidas antes de qualquer poll; uma
  entrada em `kPatches` as restaura, e a placa emulada define o bit para
  este jogo. 1280×720 agora está entre os modos de tela.
- **Malhas D3DX:** um leitor de `.X` binário e o `ID3DXMesh`
  (`hle/d3dx_mesh.c`); 38 malhas carregam na inicialização.
- **Correções compartilhadas com outros jogos:** o `PrimitiveMiscCaps` não anuncia mais
  `NULLREFERENCE` (enumerações no estilo DXUT descartavam o dispositivo); os dispositivos REF e SW
  não estão disponíveis; o `joyGetNumDevs` retorna 16 como no Windows;
  o `IDirectSoundNotify` compartilha a contagem de referências do seu buffer (a nova
  consulta do jogo retornava um objeto liberado, que caía em cima de uma textura); swap chains
  do dispositivo. O modo attract de todos os outros jogos conferido; as saídas GLSL, ESSL e Vulkan do
  tradutor de shaders são idênticas byte a byte em todos os 774
  shaders despejados, o MSL compila.
- **Shadow maps (Metal):** uma textura de depth num sampler 2D é lida como
  o hardware da NVIDIA faz, como uma comparação filtrada de z (z/w) com o depth
  armazenado: uma variante de shader `depth2d` e um sampler de comparação.
- **Em aberto:** o passe 3D principal da luta fica quase preto (as cores dos vértices e as
  constantes parecem corretas; a causa ainda está por descobrir).

## 2026-11-17: Save states testados no RetroArch no Android {#2026-11-17-save-states-tested-in-retroarch-on-android}

- **Testado** no tablet, na luta do attract do BlazBlue CT: save de 343-370 MB,
  pausa de cerca de 20 ms, cópia de 230-270 ms; pausa de load de 17 ms, restauração de 190 ms.
- **Load recusado em silêncio:** o RetroArch serializa um backup "Undo Load State"
  logo antes de cada load, e o core recusava qualquer segunda operação
  em 0.5 s (pensado para rewind e run-ahead). Agora só uma terceira em 1 s
  é recusada, com uma mensagem.
- **Pausa de um segundo depois dos vídeos:** a thread alimentadora do DirectShow sobrevive
  ao vídeo e não tinha ponto de parada, então todo state esperava o fallback de
  1 s. Agora ela para no seu sleep de 33 ms. Uma parada lenta registra a thread
  que a atrasou.
- O RetroArch comprime o arquivo depois de um save (cerca de 20 s para 343 MB no
  tablet); o Load State não faz nada até lá.

## 2026-11-16: Otimização em tempo de link; o KOF XIII Climax mantém 60 fps no Android {#2026-11-16-link-time-optimisation-kof-xiii-climax-holds-60-fps-on-android}

- **Encontrado:** `X2_PROF` no tablet, luta do Climax no estágio do templo
  japonês. 9 % da thread do jogo era `f_0046c970`, `return this->field0`.
  O jogo foi compilado sem otimização, então seus caminhos quentes são chamadas a getters
  de uma linha. Cada chamada salva todos os registradores no `X2Cpu` e os recarrega, e
  os arquivos gerados são arquivos C separados, então nada era inlined.
- **ThinLTO** (`X2_GEN_LTO`, padrão no Android) faz inline entre eles. O link
  parcial por jogo do core libretro (`ld.lld -r`) faz o LTO.
  - Thread do jogo nos mesmos estágios: rua 15.3 → 12.7-13.9 ms, mercado
    noturno ~17.5 → 10.8-13.0 ms. Todos os estágios testados estão em 10.8-13.2 ms com
    menos de 1 frame atrasado a cada 120.
  - O SSF4 fica cerca de 1.5 ms mais baixo; os outros jogos estão iguais ou mais rápidos
    (conferido em lutas no tablet).
  - Oito links LTO ao mesmo tempo fizeram um Mac de 18 GB usar swap por mais de uma hora, então eles
    rodam um de cada vez num job pool do Ninja. Uma build completa para Android leva cerca de
    13 minutos.
- **Chamadas indiretas:** `x2_lookup` mais `run` eram os ~8 % seguintes.
  - Os pontos de chamada indireta agora guardam em cache o último alvo recompilado (`X2_ICALL`:
    endereço e offset numa palavra de 64 bits).
  - A maioria das buscas acabou sendo de imports, cerca de um milhão de chamadas por segundo no
    Climax (`InterlockedExchangeAdd`, `D3DXVec4Transform`, métodos do D3D9).
    Agora elas são despachadas antes de a tabela ser pesquisada, e o `x2_lookup`
    saiu do profile.
- **Os frames atrasados que restam no SSF4** (1-7 a cada 120 no tablet), com o novo
  `X2_PROF_SLOW=18`:
  - Nesses frames de 18-42 ms a thread do jogo espera em vez de trabalhar: na
    sua espera ativa com `Sleep(0)` (`f_00743180`), no Present pelo renderizador, e
    numa critical section.
  - O mixer de áudio dele (TIME_CRITICAL) divide os dois núcleos rápidos com as
    threads do jogo e de renderização. Tirá-lo deles (`X2_PRIO=0`) dobrou os
    frames lentos (146 contra 63, 93 contra 44 por execução), então ele fica.
  - Não sobra nada barato ali.
- **Save states:** o `EnterCriticalSection` disputado registrava sua cadeia de chamadas
  toda vez. Agora só faz isso depois que states são usados numa execução.

## 2026-11-16: Save states {#2026-11-16-save-states}

- **Método** (`savestate.c`, [Arquitetura](Architecture.md#save-states)):
  toda thread do guest para num ponto reproduzível.
  - A thread que apresenta para no Present; as outras param onde esperam,
    depois que ela parou.
  - Então a memória do guest, os registradores das threads e o estado do runtime são
    salvos ou restaurados.
  - A pilha do host de uma thread (um frame C por função do guest) não pode ser salva.
    Por isso um load exige a mesma cadeia de endereços de retorno do código gerado
    em todas as threads: a mesma tela.
  - Os objetos do host (texturas, buffers de som) pertencem à execução. Os liberados
    depois de um state são mantidos como zumbis para que um load possa revivê-los.
- **Encontrado no caminho:**
  - O KOF XII cria e libera cerca de 6 texturas por segundo nas lutas.
  - O KOF XIII e o Climax abrem arquivos e iniciam threads de carregamento no fim de um
    round, então arquivos e objetos de sincronização são restaurados por caminho e offset.
  - A thread de timer multimídia do SSF4 fica ociosa num loop do host, que precisou de um
    ponto de parada.
  - O KOF '98 UM apresenta dentro de uma critical section e precisa do tick da sua thread de
    timer para o frame. Então a thread que apresenta para primeiro, e
    pode segurar sections; threads bloqueadas numa section contam como paradas.
- **Resultado:** em lutas automatizadas, saves e loads funcionam nos oito jogos:
  - os states ocupam de 55 MB (KOF '98 UM) a 540 MB (BlazBlue CT);
  - salvar leva 50-250 ms e carregar 30-300 ms;
  - o caminho `retro_serialize` do RetroArch foi conferido com `retro_host --state`.

## 2026-11-16: O KOF XIII começa em inglês {#2026-11-16-kof-xiii-starts-in-english}

- **Encontrado:** o idioma é uma configuração do dono que os scripts Lua leem por
  `OwnerSettingLanguage` (`0x49afa0`): uma estática em `0x77503c` definida pela
  rotina de padrões `0x43faf0` (0 japonês, 1 English(US)) antes de as configurações
  salvas serem lidas por cima.
- **Correção:** um patch de bytes no lifter transforma a escrita de zero do padrão em
  `mov [0x77503c], ecx` (1); a escrita de zero vizinha que ele substitui gravava
  BSS que nada toca antes. Um início do zero (sem `sv/`) mostra LANGUAGE:
  ENGLISH no menu de teste e "INSERT COIN" no modo attract, onde a
  build sem patch mostrava "0 CREDIT(S)". O padrão só bate no XIII (não no
  Climax nem no XII).

## 2026-11-16: O launcher é o app Android; packs de jogos {#2026-11-16-the-launcher-is-the-android-app-game-packs}

- **O quê:** o app Android é o launcher compilado com Tauri
  (`launcher/src-tauri/gen/android`, pacote `com.typex2.recomp`, builds de debug
  `.dev`). A activity do SDL roda os jogos num processo `:game` com
  `libmain.so` e `libSDL3.so` do novo target `x2app`, sem jogos. O
  app não contém código de jogo: o `libmain` carrega `files/packs/x2-<size>-<entry>.so`,
  nomeado pela identidade PE do jogo, compilado pelo target `packs` (o export
  "Game packs for the Android app" do launcher) e enviado pelo Send to
  device para `TypeX2/packs` no armazenamento compartilhado (não `Android/data/<app>`: uma
  pasta que o adb cria ali antes de o app iniciar pela primeira vez fica ilegível para
  o app, e os gerenciadores de arquivos não conseguem abri-la), que o app move para o
  armazenamento privado. O antigo APK tudo-em-um (empacotamento `tools/android`, uma tela de
  configurações em Java testada no mesmo dia) foi removido.
- **No Android** (`android.rs`): a biblioteca é o `ROMs/arcade` do ES-DE
  (as linhas de `x2.env` existentes viram as configurações), o Play grava o `x2.env` e
  inicia a activity do jogo via JNI, Export e Build tools ficam ocultos,
  e a janela é imersiva com o nosso ícone na splash.
- **Viabilidade primeiro:** uma biblioteca de jogo aberta com dlopen da pasta de arquivos do app
  (gravável, não o APK) roda o KOF XII a 60 fps no Android 16.
- **Testado no tablet:** os oito jogos encontrados; KOF XII jogado pelo
  app e por um intent no estilo do ES-DE; o `x2.env` dele gravado sem mudanças.
- **Jogos não suportados** são listados pelo nome da pasta (ids `other-<size>-<entry>`),
  nas duas plataformas.

## 2026-11-16: Despertares direcionados; o KOF XIII Climax é limitado pelo estágio no Android {#2026-11-16-targeted-wakeups-kof-xiii-climax-is-stage-bound-on-android}

- **Encontrado:** numa luta do Climax no tablet, o `X2_PROF` mostrou suas 13 threads de
  jobs em `wait_many` a ~60% de um núcleo cada: toda espera compartilhava uma
  variável de condição, então cada SetEvent / ReleaseSemaphore acordava todas as threads
  esperando para conferir de novo e voltar a dormir.
- **Correção:** uma thread bloqueada espera na sua própria variável de condição, listada com
  os seus handles; uma mudança acorda só as threads esperando naquele objeto
  (`X2_WAKE_ALL=1` restaura o comportamento antigo para comparações). Nenhum jogo
  regrediu: BlazBlue CS 15.2, CT 14.9, KOF '98 UM 14.3, KOF XII 17.2, KOF
  XIII 14.4, KOF MI 14.6 frames atrasados a cada 120 nas lutas.
- **O Climax não é resolvido por isso.** Uma primeira comparação (46-74 frames atrasados a cada
  120 antes, 13-17 depois) pôs um estágio pesado contra o verde, que é leve.
  O Climax escolhe os estágios ao acaso e, identificados por screenshot: o estágio
  verde mantém 60 fps (13.8-14.5 atrasados a cada 120); os estágios do templo, da rua, da jaula e do
  templo japonês rodam a cerca de 50 (39-62 atrasados, thread do jogo
  16.5-18.2 ms) com qualquer tipo de despertar (templo: 61.8 broadcast, 59.1
  direcionado). As notas da 0.1.1 diziam o contrário e foram corrigidas.
- **O SSF4** também varia com o estágio (thread do jogo 14-15.5 ms): 15-28 frames
  atrasados a cada 120, mais ou menos o mesmo com qualquer tipo de despertar.
- **Lição:** jogos que escolhem estágios ao acaso exigem identificar o estágio
  (screenshot) antes de comparar duas execuções.

## 2026-11-15: O relógio do guest avança um frame por Present {#2026-11-15-the-guests-clock-advances-a-frame-per-present}

- **Encontrado em lutas reais no tablet** (automatizadas até a luta e conferidas
  com screenshots): o BlazBlue CS tinha 21-41 frames atrasados a cada 120, o CT 31-40,
  embora a saída tivesse média de 60 fps. Os frames da thread do jogo ficavam em 16.7-17.9 ms
  mesmo nos menus: como o SSF4 e o KOF MI, os BlazBlue fazem espera ativa no próprio timer
  até 1/60 s ter passado desde o último frame, e esse limitador brigava
  com o ritmo do runtime (o relógio do frontend libretro, ou os 60 Hz do próprio
  player): sempre que a espera terminava logo depois de um tick, o frame
  o perdia.
- **Correção, para todos os jogos:** os relógios do guest (QueryPerformanceCounter,
  timeGetTime, GetTickCount) avançam pelo menos 1/60 s de um Present para o
  próximo. Quando o Present retorna, o equivalente a um frame já passou para o
  jogo, a espera dele termina na hora, e só o runtime define o ritmo. Com o tempo
  o relógio fica na velocidade real (o timer de round do SSF4 cai 5 s a cada 300 frames).
  `X2_FRAME_CLOCK=0` desliga isso.
- **Medido em lutas depois disso:** BlazBlue CS 13-18 frames atrasados a cada 120, CT
  15, KOF MI 14.6, KOF '98 UM 13-23, SSF4 14-16, o nível da própria variação do
  RetroArch; os frames da thread do jogo dos BlazBlue foram de 16.7-17.9 ms (em espera ativa)
  para 10-14 ms (trabalho).
- **Scripts:** o KOF MI precisa de três personagens com suas cores e a ordem
  (A, B, C) para chegar a uma luta; os toques do BlazBlue CS caem no painel de configuração
  de botões, e o timer da seleção escolhe por ele.

## 2026-11-15: Problemas conhecidos: fontes e o início das lutas do BlazBlue CT {#2026-11-15-known-issues-fonts-and-blazblue-cts-fight-start}

- **O contador de créditos do KOF XII (macOS):** os contadores são diagramados para os
  dígitos da FOT-Matisse; os da Hiragino Sans W8 (0.77 em) empurravam para fora o segundo dígito do contador
  da esquerda. As fontes ultra-bold agora são mapeadas para W7 (0.74 em).
- **Texto em negrito no Android:** as fontes em negrito só eram engrossadas como bitmaps, e
  o KOF XII pede contornos (`GGO_NATIVE`), então o texto pesado dele saía no
  peso regular. Os contornos agora crescem como o `FT_Outline_Embolden` do FreeType
  faz. Conferido no macOS com o backend stb e a Hiragino W3, depois no
  tablet. (A nota culpava o KOF XIII, que não desenha texto GDI.)
- **O início das lutas do BlazBlue CT, medido no tablet** com o detalhamento de
  replays lentos do `X2_PACELOG` e o `X2_PROF`:
  - O `vkAllocateMemory` levava ~25 ms por bloco de 64 MB, cinco blocos num só replay
    (128 de 140 ms de criação de texturas). O gravador agora anuncia as texturas
    conforme o jogo as cria (`gfx_tex_create_hook`), e uma thread aloca os
    blocos delas enquanto o jogo ainda está carregando.
  - Os uploads enfileirados (lazy) copiavam seus dados, mais de 100 MB, para novas alocações;
    agora apontam para dentro do seu frame, mantido vivo por `Frame.refs` como no GL.
  - Do lado do jogo, ~230 ms iam para aumentar o command buffer do frame:
    com o heap da instância, um `realloc` grande copiava. Agora ele usa `mremap`, e
    os command buffers grandes são mantidos para o próximo carregamento (`MADV_FREE` acima de
    64 MB). As aberturas de arquivo não fazem mais `access()` antes (uma ida e volta ao FUSE no
    armazenamento compartilhado do Android).
  - Resultado: o pior frame do renderizador no início da luta foi de 226-252 ms
    para 31-92 ms. O frame de carregamento do jogo leva 0.3-0.6 s dependendo do
    estágio, agora quase todo trabalho do próprio jogo.
- **Reset do RetroArch (Vulkan):** o jogo reinicia numa nova instância, como faz uma
  troca. O RetroArch mantém o seu dispositivo durante um reset, então a instância
  em execução destrói seus objetos e libera a memória deles (`gfx_vk_release`),
  a nova assume o contexto (`retro_x2_takeover`) e a antiga
  repassa para ela os callbacks de contexto do RetroArch. Testado no tablet: KOF XII
  com reset duas vezes, depois SSF4 com reset uma vez; a memória fica estável e fechar a
  devolve. O OpenGL ainda diz que o Reset não é suportado.
- **KOF MI no Android:** uma execução automatizada (`X2_INPUT`, até a cena antes da
  luta: ela não escolhe três personagens e a ordem) rodou a 57-60 fps com
  um terço dos frames atrasados: o loop principal se ritmava pelo `timeGetTime`
  contra o relógio da tela. Um patch de bytes roda um frame por passada; os frames
  atrasados foram de 25-51 para 12-17 a cada 120. O `mmioOpenA` agora lê da
  memória (o jogo abre um WAV por som tocado; cada abertura é uma ida e volta
  ao FUSE). O app standalone do KOF '98 UM rodou uma luta automatizada a 60 fps.
  Um script completo do KOF MI (três personagens com suas cores, a ordem com
  A B C) chegou então a lutas reais: 59.5-60.5 fps, 13-17 frames atrasados a cada 120;
  carregamentos de ~1 s no início da luta e de 0.3-0.5 s por próximo membro da equipe, quase todos
  do próprio jogo.
- **Pendente (corrigido em 2026-11-16):** um ring de upload cheio esperava pela GPU (76-88 ms uma vez, perto da
  seleção de personagens); transbordar para um segundo buffer de staging evitaria isso.

## 2026-11-15: O RetroArch troca de jogo sem reiniciar {#2026-11-15-retroarch-switches-games-without-a-restart}

Fechar um jogo no RetroArch e carregar outro era recusado ("restart
RetroArch"): as threads do guest não podem ser paradas e o estado do runtime é
global, então um segundo jogo não conseguia dar boot na mesma instância da biblioteca.

- **Uma instância por jogo:** o core que o RetroArch carregou roda o primeiro jogo;
  cada jogo seguinte roda numa nova instância do mesmo arquivo
  (`android_dlopen_ext` com `ANDROID_DLEXT_FORCE_LOAD` no Android, uma
  cópia temporária nas outras plataformas), com as suas próprias globais. Os pontos de entrada `retro_*`
  repassam para ela. O ambiente é restaurado antes de cada jogo, então o `x2.env`
  de um jogo não passa para o outro.
- **O que um jogo fechado devolve:** o seu espaço de guest de 4 GiB é remapeado como
  inacessível (páginas liberadas), e nas plataformas ELF os seus blocos grandes de heap
  também: o core é linkado com `--wrap=malloc,...` (`runtime/src/heap.c`), os blocos
  de 256 KiB ou mais são mapeados um a um e liberados no descarregamento. Threads
  estacionadas que acordam depois geram falha na memória liberada e continuam estacionadas
  (as threads iniciadas com `x2_spawn` são distinguidas das do frontend).
- **Medido no tablet** (KOF XII, BlazBlue CT, SSF4, KOF XII,
  BlazBlue CT, SSF4 numa sessão): 67-80 MB liberados por jogo, 4-19 MB de
  blocos pequenos ficam; o RetroArch estava em 320 MB depois do sexto jogo, contra
  750-1100 MB enquanto um está rodando.
- **Iniciado pelo ES-DE**, o RetroArch encerra o processo quando o jogo fecha
  (e com `quit_on_close_content`), então esse caminho sempre começava do zero.
- **Testes:** `retro_host --next <content>` fecha e reabre o core
  entre conteúdos como o RetroArch faz.

## 2026-11-14: Travadas de shader na primeira partida: lotes no Metal, cache do app Android {#2026-11-14-first-play-shader-stalls-metal-batches-android-app-cache}

As primeiras partidas no Mac travavam por até 2 s de cada vez: o Metal compilava cada
shader no primeiro draw que o usava, e o compilador da Apple leva 100-450 ms
por shader (o macOS guarda em cache as bibliotecas compiladas pelo código-fonte exato, então uma primeira
partida compila todos). Medido em 75 s do modo attract do SSF4 com o cache vazio
(`X2_MTL_COLD=1`, `X2_PACELOG=1`):

| | tempo travado | travadas ≥ 200 ms |
|---|---|---|
| antes | 39.7 s | 60 |
| sobrecargas de textura não usadas removidas | 19.3 s | 72 (mais curtas) |
| lotes na criação | 9.2 s, 8.4 s deles nos primeiros 10 s | 7, todas no boot |

- **Shaders menores:** o prelúdio MSL trazia sobrecargas de amostragem para todos os
  tipos de textura; instanciá-las eram 300 ms de uma compilação de 450 ms.
  O `sh_msl_prune` mantém as que um shader pode chamar (saída GLSL / Vulkan
  sem mudanças; todos os 709 shaders dos oito jogos passam no compilador Metal).
- **Lotes:** os shaders são compilados conforme o jogo os cria, nas suas telas de
  carregamento, 64 por biblioteca (cada um no seu namespace, os pixel shaders também
  com o alpha test), em duas filas em segundo plano. 100 shaders compilam em
  0.8 s em vez de 24. Os jogos criam shaders nas mesmas rajadas em toda execução, então
  as execuções seguintes acertam o cache do macOS: as travadas no boot do SSF4 foram de 8.3 s para 0.1 s
  na segunda execução. Um draw que precisa de um shader de um lote aberto o compila
  na hora.
- **Pendente:** pipelines novos ainda custam 5-45 ms cada (cerca de 20 quando uma cena de
  luta aparece pela primeira vez, 250 ms no total, mesmo com o cache do macOS).

**Android (Vulkan):** o app standalone não mantinha nenhum cache de shaders ou pipelines:
a pasta de cache dele vinha do `HOME`, que o Android não define. Agora usa
a pasta de arquivos do app: a segunda execução do SSF4 foi de 2.1 s de travadas de pipeline
em 80 s para 0.1 s (o core do RetroArch já tinha o seu cache). Numa
primeira partida, um draw sem o seu pipeline agora faz o resto do frame ser
varrido e todos os pipelines faltando serem criados juntos (chaves previstas a partir dos
draws gravados: todas as 65 das primeiras cenas foram usadas). O driver da Mali-G57
os compila um de cada vez mesmo em quatro threads com caches
próprios, então uma primeira partida ainda custa cerca de 1.2 s no boot e 0.5 s quando
uma cena nova aparece pela primeira vez.

## 2026-11-14: CI, builds para Linux e Windows, releases versionadas {#2026-11-14-ci-linux-and-windows-builds-versioned-releases}

- **CI** (`.github/workflows/ci.yml`): o recompilador, as ferramentas, o runtime e o
  x2-player compilam no Ubuntu 24.04, no macOS e no Windows (MSYS2 CLANG64) a cada
  push; a versão precisa ser a mesma em todos os arquivos.
- **Standalone para Linux e Windows:** Vulkan por padrão (glslang baixado como no
  Android), GL como alternativa; SDL3 compilado a partir da release fixada onde o
  sistema não tem nenhum.
- **Port para Windows:** o espaço do guest com VirtualAlloc, falhas por um
  vectored handler, bibliotecas de jogo com LoadLibrary contra a biblioteca de import do
  x2-player, GL 2+ por ponteiros (o opengl32 só tem o 1.1), substitutos POSIX
  (`compat_win`: pread/pwrite num offset, funções de tempo, fnmatch, espaço em
  disco), modo de arquivo binário por padrão. O launcher baixa o llvm-mingw como
  compilador ali. Compilado no CI; ainda não rodado com um jogo.
- **Releases:** o `tools/version.sh` mantém a versão em sincronia; o `CHANGELOG.md`
  dá a cada release as suas notas; uma tag `v*` compila o launcher com o seu kit para
  os três sistemas (`.github/workflows/release.yml`) e o publica.

## 2026-11-14: DXT na GPU e uploads lazy (Vulkan) {#2026-11-14-dxt-on-the-gpu-and-lazy-uploads-vulkan}

- **Causa da pausa no início das lutas do BlazBlue CT:** a luta carrega ~900 texturas,
  mais de 100 MB, num só frame. O tablet não tem S3TC, então o DXT era decodificado na
  CPU, e a rajada estourava o ring de upload, que então esperava pela GPU.
- **DXT decodificado na GPU:** os blocos sobem como estão e um passe por
  upload os decodifica no nível de mip com a matemática inteira do gfx_dxt_decode:
  os frames do BlazBlue CT e do KOF XIII são idênticos pixel a pixel à decodificação na CPU.
- **Uploads lazy:** os uploads para texturas que nenhum draw leu ainda esperam numa fila;
  a espera de uma textura é resolvida quando um draw ou blit a lê, e o resto
  sobe aos poucos, 4 MB por frame.
- **Resultado:** a pior travada de replay no início da luta foi de 0.5-0.6 s para
  cerca de 0.25 s. Ainda é uma pausa, menor.
- **Pisos piscando (corrigido):** em alguns estágios do BlazBlue CT uma passarela sumia
  a cada dois frames com Vulkan no tablet. O jogo emitia os mesmos draws
  em todo frame; um render pass que retomava um target que o passe anterior tinha
  armazenado, sem mudança de layout entre eles, não tinha barreira, e a Mali carregava os
  tiles antes de eles serem escritos. Os passes agora esperam os stores anteriores nesse
  caso: no estágio do Arakune uma gravação foi de 97 piscadas para nenhuma, e
  o tempo de GPU do SSF4 não mudou.

## 2026-11-14: Acabaram as engasgadas de shader no Vulkan {#2026-11-14-no-more-shader-hitches-on-vulkan}

- **Causa:** os pipelines são criados no primeiro draw que precisa deles. Com os caches
  quentes a parte do driver era rápida, mas ler o SPIR-V de cada shader do seu
  próprio arquivo no armazenamento compartilhado do Android custava milissegundos por arquivo, e os shaders
  nunca vistos no dispositivo eram compilados pelo glslang naquela hora (até 280 ms):
  as engasgadas em novos efeitos de golpe. SSF4, 150 s de modo attract: 95 pipelines
  acima de 2 ms, o mais lento com 291 ms.
- **Correção:** o SPIR-V fica num único arquivo pack lido na inicialização (`vk-spirv.pack`, os antigos
  arquivos por shader migrados uma vez), e a variante comum de cada shader é
  compilada quando o jogo a cria, durante o carregamento. Mesma execução: nenhum pipeline acima de
  2 ms; a variante de vértice para entradas inteiras e as variantes de pixel com alpha test
  ainda são criadas no primeiro uso.
- **SSF4 no Vulkan:** 10 minutos de lutas do attract têm média de cerca de 12 ms de tempo de GPU
  por frame no Galaxy Tab A11 e mantêm 60 fps; os estágios a 50-55 fps eram
  os do OpenGL.
- **Depuração:** a linha de estatísticas do Vulkan conta os pipelines novos e o tempo deles;
  qualquer um acima de 2 ms é registrado com a divisão por shader.

## 2026-11-13: Metal é o padrão no macOS {#2026-11-13-metal-is-the-default-on-macos}

- **Renderizador padrão:** o app standalone renderiza com Metal no macOS;
  `X2_RENDERER=gl` seleciona OpenGL, que também é a alternativa sem dispositivo
  Metal. Os frames de regressão dos oito jogos batem com o GL (os frames de vídeo e de fade
  variam de uma execução para outra em qualquer renderizador).
- **Overlays:** o Metal também desenha o contador de FPS e os controles de toque.
- **Botões de toque por jogo:** o SSF4 ganha seis (LP MP HP sobre LK MK HK) e
  os A-D do BlazBlue apertam os botões dele (apertavam os do KOF, então B era D).
- **Ferramentas em todos os backends:** o `X2_SHADER_DUMP` foi para o gravador compartilhado;
  `X2_GPUTIME=1` informa o tempo de GPU do Metal por frame.

## 2026-11-13: Vulkan é o padrão no Android; KOF MI no tablet {#2026-11-13-vulkan-is-the-default-on-android-kof-mi-on-the-tablet}

- **Renderizador padrão:** o core do RetroArch e o app standalone renderizam com
  Vulkan no Android; `X2_RENDERER=gl` no `x2.env` seleciona OpenGL ES. O app
  volta para o OpenGL sozinho em dispositivos sem Vulkan 1.3.
- **Varredura (RetroArch no tablet, GL contra Vulkan):** todos os jogos rodam a
  60 fps nos dois sem erros. O tempo de GPU por frame fica perto do GL nos
  jogos leves (BlazBlue CT, KOF XII, XIII Climax, '98 UM) e 18% menor nas
  lutas do SSF4.
- **KOF Maximum Impact Regulation A no Android:** o vídeo de abertura e o
  modo attract rodam a 60 fps no RetroArch e no app, em Vulkan e em GL.
  Lutas ainda não jogadas.
- **Correção:** uploads da CPU para um render target BGRA (o overlay de vídeo do KOF MI) tinham
  vermelho e azul trocados no Vulkan, onde os render targets são RGBA8.
- **Overlays no Vulkan:** os controles de toque e o contador de FPS do app também são desenhados
  pelo present do Vulkan (eram só do GL), então o app os mantém com
  o Vulkan como padrão.

## 2026-11-13: Backend Vulkan no Android {#2026-11-13-vulkan-backend-on-android}

- **`gfx_vk.c`** (`X2_RENDERER=vulkan`, app standalone para Android), desenvolvido no
  Galaxy Tab A11 (Mali-G57, driver Vulkan 1.4):
  - dynamic rendering, push descriptors, estado dinâmico de depth / stencil / cull;
  - shaders: uma saída em GLSL para Vulkan dos dois tradutores, compilada para SPIR-V no
    dispositivo pelo glslang;
  - os clears de um target inteiro viram load ops; os passes sem teste de depth
    deixam o depth buffer em paz; as barreiras nomeiam os estágios exatos.
- **Exatidão:** os frames do KOF '98 UM são idênticos pixel a pixel ao GL no Mac;
  os do KOF XIII ao GL no tablet. SSF4, KOF XII e BlazBlue CT batem com o GL, fora
  o timing (fades, animação).
- **No RetroArch:** o core negocia o seu dispositivo Vulkan com o RetroArch (os
  recursos de que o backend precisa) e entrega cada frame com `set_image`;
  `X2_RENDERER=vulkan` no `x2.env` do jogo o seleciona. O SSF4 roda a 59-60 fps
  exceto em algumas cenas de luta (GPU 16.6 ms contra 13 ms do GL); KOF '98 UM a 60 fps.
- **Velocidade (SSF4 no tablet, RetroArch):** os passes agora se sobrepõem (uma textura amostrada
  só segura os pixel shaders), os render targets são RGBA8 como os do GL. Lutas:
  10.5 ms de tempo de GPU por frame contra 13 ms do GL (a intro 10 contra 11.6),
  60 fps o tempo todo. `X2_GPUTIME=2` dá o tempo de GPU por render target também no
  Vulkan.
- **Caches:** o SPIR-V compilado e o cache de pipelines ficam na pasta de cache de
  shaders (com os binários de programa do GL). Compilar durante o vídeo de abertura do BlazBlue CS
  tinha deixado o decodificador dele sem tempo de CPU (frames quadriculados na primeira execução).
- **Comparação justa:** as lutas são em estágios aleatórios, então GL e Vulkan são comparados em
  execuções cujas sequências de cenas batem: lutas 10.4 ms contra 12.7 (18% menos tempo de
  GPU), a intro 10.2 contra 11.4; cenas leves de interface 2.0 contra 1.66.

## 2026-11-13: Backend Metal {#2026-11-13-metal-backend}

- **Shaders em Metal Shading Language:** os dois tradutores de shaders D3D também
  escrevem MSL. Todos os 705 shaders que os oito jogos criam nas execuções de regressão
  compilam com o compilador Metal, warnings incluídos; a saída GLSL é
  idêntica byte a byte à de antes.
- **Divisão do renderizador:** a gravação (`gfx_record.c`) é separada do replay
  do GL, então outros backends reproduzem os mesmos frames.
- **`gfx_metal.m`** (`X2_RENDERER=metal`, standalone para macOS): todos os
  frames determinísticos de regressão dos oito jogos são idênticos pixel a pixel ao GL.
  Os frames que diferem são vídeos e animações capturados em momentos
  diferentes.
- **Próximo passo:** Metal por padrão no macOS depois de mais testes jogando, depois o
  backend Vulkan para Android, Windows e Linux.

## 2026-11-13: O launcher {#2026-11-13-the-launcher}

- **App para desktop** (`launcher/`, Tauri):
  - uma biblioteca de pastas de jogos, reconhecidas pelos seus executáveis;
  - configurações por jogo;
  - Jogar / Parar com a saída do jogo num log.
- **Builds no computador do usuário:**
  - os jogos são recompilados numa biblioteca que o `x2-player` carrega;
  - os cores do RetroArch e o app Android são exportados pela build do CMake.
- **Ferramentas de build baixadas sob demanda** (clang, CMake, Ninja, o Android NDK)
  na pasta do launcher, conferidas com os checksums publicados.
  O clang baixado não precisa de SDK do sistema (`runtime/include/sdkless/`).
- **Verificado no macOS:** uma build da biblioteca do KOF '98 UM, idêntica pixel a pixel à
  build do CMake, e um export do core para Android usando só ferramentas baixadas.

## 2026-11-13: KOF Maximum Impact Regulation A jogável {#2026-11-13-kof-maximum-impact-regulation-a-playable}

- **Camada Direct3D 8** sobre a implementação do D3D9 (vertex shaders com tokens
  de declaração, sampler states via texture stage states, state blocks).
- **Overlay YUY2 do DirectDraw** para o vídeo de abertura (`hle/ddraw.c`).
- **Recompilador:** seções de código extras são descobertas; instruções MMX / SSE2 de saturação,
  média, multiplicação-soma e pack; `pushf` / `popf` de 16 bits.
- **Runtime:** caminhos relativos ao drive; superfícies liberadas são desalocadas.

## 2026-11-13: KOF Maximum Impact Regulation A iniciado {#2026-11-13-kof-maximum-impact-regulation-a-started}

- **Runtime C como DLL:** os 93 imports da `MSVCR80.dll` implementados
  (`hle/msvcrt.c`). O loader vincula imports de dados como `_acmdln`.
- **Outras peças do Windows:** E/S de arquivos `mmio*` para os WAVs (`hle/mmio.c`),
  stubs de janela / GDI / `lstr*`, `D3DXCreateTextureFromFileA`.
- **Status:** o jogo inicia suas threads, abre o JVS e cria a sua janela,
  e então precisa do Direct3D 8, o renderizador dele. Essa camada é a próxima.

## 2026-11-13: KOF '98 Ultimate Match, o primeiro jogo Type X {#2026-11-13-kof-98-ultimate-match-the-first-type-x-game}

- **Rodando no macOS:** modo attract, seleção de equipe e lutas com os estágios
  completos e som.
- **Pipeline de função fixa:** shaders vs_2_0 / ps_2_0 gerados para draws com
  `SetFVF` e texture stage states (`gfx/ffp.c`). Draws com vertex
  shader mas sem pixel shader, que antes eram pulados, agora também são renderizados.
- **Vértices pré-transformados (XYZRHW)** pulam o vertex shader vinculado, como no
  D3D9.
- **Threads e sincronização:** as pilhas das threads são liberadas quando uma thread termina, e
  o `PulseEvent` libera as threads que estão esperando naquele momento.
- **Executável:** encontrado como `game.exe` ou `launcher.exe`. O corte 16:9 só
  vale para o KOF XIII Climax, então os jogos realmente 4:3 mantêm o frame inteiro.
- **No tablet:** KOF '98 UM a 60 fps no RetroArch, cinco minutos sem
  nenhuma travada. Isso exigiu threads de timer reutilizáveis: timers de disparo único esgotavam a
  tabela de handles. A correção do crash do BlazBlue CT está confirmada em três lutas
  automatizadas completas; as pausas de carregamento dele agora são de 0.3-0.5 s.

## 2026-11-13: BlazBlue CT no Android {#2026-11-13-blazblue-ct-on-android}

- **No tablet:** 60 fps no modo attract e nas lutas no RetroArch. Continuam
  pausas de carregamento de 0.3-0.7 s na seleção de personagens e no início da luta.
- **Decodificador de sprites:** o expansor RLE de sprites do próprio CT virou um native;
  idêntico pixel a pixel.
- **Effects:** os parâmetros de textura do D3DX começam NULL. O CT desenhava antes de definir
  um, o que travava no tablet no início da luta. A correção ainda precisa ser conferida
  no tablet.
- **Documentação:** este conjunto de documentação, com o status de todas as bibliotecas Type X e
  Type X2.

## 2026-11-08: BlazBlue Calamity Trigger {#2026-11-08-blazblue-calamity-trigger}

- **Rodando no macOS:** modo attract, seleção de personagens e lutas.
- **Recompilador:** importadores de flags para as verificações `/RTC` do MSVC; a descoberta não
  fica mais em loop em lacunas rejeitadas.
- **Placa de E/S:** o JVS responde ao handshake do controlador da placa de E/S do CT.
- **Threads:** uma thread que suspende a si mesma agora bloqueia.

## 2026-11-08: BlazBlue Continuum Shift {#2026-11-08-blazblue-continuum-shift}

- **Gráficos:**
  - effects D3DX compilados (parser de fx_2_0, VM de preshaders, `ID3DXEffect`);
  - shaders ps_1_x;
  - `StretchRect` como blit na GPU.
- **Vídeo de abertura:** pelo próprio filtro renderizador DirectShow do jogo.
- **Controles:** layouts de 8 botões por jogo e entrada automatizada do jogador 2.
- **Android:** native de RLE de sprites, uploads com swizzle BGRA e `UpdateTexture`
  a partir da origem: a pior pausa foi de ~430 para ~230 ms. Sair é limpo.
- **Estrutura do projeto:** configuração de lint (`.clang-format`, `.clang-tidy`,
  `tools/lint.sh`), `CLAUDE.md` / `AGENTS.md`.

## 2026-11-07: Super Street Fighter IV Arcade Edition {#2026-11-07-super-street-fighter-iv-arcade-edition}

- **O que o SSF4 precisou:** shader assembly do D3D9, múltiplos render targets,
  stubs de Winsock e um patch no limitador de frames.
- **Acelerações no Android:**
  - um frame em andamento;
  - variantes de shader com alpha test;
  - pixel shaders em fp16;
  - RGB565 para DXT1;
  - prioridades de thread.
- **Switches de profiling:** `X2_PROF`, `X2_CSPROF`, `X2_GPUTIME`, `X2_AB`.

## 2026-11-06: Core do RetroArch, Android, KOF XIII Climax {#2026-11-06-retroarch-core-android-kof-xiii-climax}

- **Core do RetroArch:** um core libretro com todos os jogos, um caminho de boot compartilhado
  e o frontend de teste `retro_host`.
- **Android:** o backend de fontes stb_truetype, um overlay de toque e a integração
  com o ES-DE.
- **Climax:**
  - flags levadas para fora dos helpers x87 da CRT do MSVC (corrigiu o `sin`);
  - backbuffer 2× com corte 16:9.
- **Controles:**
  - a numeração de botões do KOF conferida no teste de E/S;
  - layout de controle compatível com o FBNeo;
  - segure Select para o menu de teste.
- **Pausas de carregamento:**
  - uploads de textura adiados;
  - natives para a zlib e para um loop de preenchimento de bytes.

## 2026-11-05: Primeira release {#2026-11-05-first-release}

- **Recompilador:** a descoberta e o lifter x86 → C.
- **Runtime:**
  - Win32, D3D9 e DirectSound;
  - vídeos DirectShow pelo FFmpeg;
  - a placa JVS;
  - o renderizador GL.
- **Jogos:** o KOF XII roda o modo attract e a jogabilidade a 60 fps no macOS; o KOF
  XIII Climax em fase inicial.
