<!-- translated from docs/Game-Samurai-Shodown-EoD.md at 733af81 -->

# Samurai Shodown: Edge of Destiny

> **Tradução de 2026-12-23.** Esta página pode estar desatualizada: a [página em inglês](../Game-Samurai-Shodown-EoD.md) é a referência mais precisa e atual. <!-- i18n-notice -->

![Samurai Shodown: Edge of Destiny, rodando no typex2-recomp](../images/sse.jpg)

Samurai Shodown: Edge of Destiny (サムライスピリッツ閃, *Samurai Spirits
Sen*), SNK Playmore, 2008, Taito Type X2. `games/sse`. Testado com o `game.exe` de SHA-256 `8a004756dc9ee6807738275e0fe247d14339265cb72b98008dc4bfc71555e3ab` (veja [executáveis testados](Game-Status.md#tested-executables)).

**Status: as lutas rodam** (macOS e Android, input automatizado). O modo attract
com os seus vídeos, ficha e start, seleção de personagens, as telas de história e
as lutas rodam todos, com as fases, os lutadores com toon shading e as suas
sombras renderizados: a 60 fps no modo HD do jogo (1280×720) no macOS, e a 60 fps
no modo SD (640×480) no tablet Android de teste, no app e no RetroArch. Está no
launcher e no app Android. Uma partida automatizada no modo arcade (EASY, um
round) no macOS venceu duas lutas, perdeu a terceira, continuou, escolheu o
personagem de novo e seguiu lutando; as fases seguintes, o chefe e os finais não
são alcançados por um script e esperam por uma partida de verdade.

## Controles {#controls}

O gabinete tem quatro botões, A B C R (SHOT1-4): o mesmo painel do BlazBlue, e
os mesmos layouts de controle com R no lugar do D
([Controles](Controls.md)).

## Sangue {#blood}

O sangue vem desligado por padrão, e o GAME SETTING do menu de teste só mostra
BLOOD depois que o jogo salvou as suas configurações (`sv/CONFIG.BIN`). É assim
que o próprio jogo funciona, não algo que o recomp esconde. Para ligá-lo:

1. Abra o menu de teste, depois GAME SETTING, depois SAVE & EXIT. Esse primeiro
   save cria o arquivo de configurações.
2. Reinicie o jogo e abra o GAME SETTING de novo: agora BLOOD aparece abaixo de
   CONTINUE. Coloque em ON com direita, depois SAVE & EXIT.

## Arquivos {#files}

A pasta do jogo precisa do `game.exe`: o runtime recompila ele, não o
`launcher.exe`. As malhas e texturas estão em `Bin/` (arquivos `.K2MP`), os
efeitos compilados em `Shader/`, os vídeos em `Bin/MOVIE` (WMV; `J_SD` tem as
versões SD).

## O que foi preciso {#what-it-needed}

- **Modo HD.** Na inicialização, o jogo olha a primeira função da lista de
  recursos da placa de I/O: um código ímpar, como o das entradas de botões (0x01),
  seleciona HD, 1280×720 com os vídeos HD; caso contrário ele roda em SD, 640×480
  (4:3). A placa emulada lista as entradas de botões primeiro, então o jogo roda
  em HD; para SD ela lista as entradas de ficha primeiro: o padrão no Android,
  onde um frame de luta em HD precisa de cerca de 16,5 ms de tempo de GPU no
  tablet de teste (a cena 3D em 1152×648) e a tela mostrava 35-40 fps; o SD
  precisa de cerca de 11 ms. `X2_HD=1` / `X2_HD=0` no `x2.env` escolhem. Os modos
  de vídeo oferecidos incluem 1280×720.
- **A inicialização da placa de I/O.** Cópias comuns do `game.exe` têm a chamada
  que configura a consulta da placa (0x40117a em `main`) e a espera pela sua
  primeira resposta substituídas por NOPs, então o `main` lia os botões antes de
  qualquer consulta e o jogo sempre rodava em SD. O recompilador coloca as
  instruções originais de volta quando reconhece esses bytes (`PATCHES` em
  `lift.rs`).
- **Malhas `.X`.** As fases são malhas `.X`: o `D3DXLoadMeshFromXInMemory` lê
  arquivos `.X` binários (templates, normais, coordenadas de textura, cores de
  vértice, materiais, `DeclData`) em um `ID3DXMesh` cujo `DrawSubset` o jogo
  chama (`hle/d3dx_mesh.c`).
- **Estado dos efeitos.** O `ID3DXEffect::Begin` sem `D3DXFX_DONOTSAVESTATE`
  salva os estados do device que os passes alteram, e o `End` os restaura, como
  o D3DX faz.
- **Matemática de shaders do D3D9.** O shader dos lutadores soma uma luz pontual
  cujo 1/alcance é infinito quando ela não existe; o `cmp` do hardware escolhe o
  outro lado sem aritmética, mas a tradução misturava os dois lados, e inf × 0
  deixava os lutadores pretos. O `cmp` / `cnd` agora selecionam (`mix` com um
  vetor booleano), e `pow(0, 0)` é 1 como no hardware D3D9.
- **Shadow maps.** As sombras dos lutadores amostram uma textura de
  profundidade, que na GPU NVIDIA do Type X2 devolve uma comparação de
  profundidade filtrada. O Metal faz o mesmo (`sample_compare` em uma variante de
  shader por sampler ligado a uma textura de profundidade), assim como o Vulkan e
  o OpenGL (`sampler2DShadow`). O jogo define a borda do sampler com os bits de
  1.0f, profundidade 1 fora do mapa (iluminado): samplers de comparação usam o
  canal vermelho da borda como profundidade. As fases também leem uma cópia em
  cor do mapa, profundidade no vermelho, com a mesma borda: como cor isso é
  vermelho 0,5, mas isso sombreia o fundo onde quer que ele fique além da metade
  do alcance da luz (uma forma escura que se move com os lutadores), então todo
  renderizador devolve branco, como o jogo pretende. Preto transparente deixava
  o chão escuro em todo lugar fora do mapa, um quadrado iluminado que seguia os
  lutadores. As outras cores de borda são exatas no Vulkan quando o driver tem
  `VK_EXT_custom_border_color`.
- **Limitador de frames.** Antes de cada `Present`, o jogo dorme até passar 1/60 s
  desde que o anterior retornou. O próprio runtime controla o ritmo do `Present`;
  no RetroArch, onde o `Present` retorna quando o frame do frontend começa, cada
  frame do core esperava o 1/60 s inteiro pelo jogo. O recompilador define a taxa
  do limitador como 0, que o jogo entende como sem limite.
- **Enumeração do Direct3D.** A enumeração no estilo DXUT do jogo descarta um
  device cujos caps têm `D3DPMISCCAPS_NULLREFERENCE`; os caps não o definem mais,
  e só o device HAL existe.
- **DirectInput.** O `joyGetNumDevs` devolve 16 (os joysticks que o driver
  suporta), como o Windows faz; 0 fazia a configuração do DirectInput do jogo
  falhar.
- **Notificações do DirectSound.** O jogo pede a um buffer o
  `IDirectSoundNotify`, o libera e pede de novo: a interface de notificação agora
  compartilha a contagem de referências do buffer, como no DirectSound, em vez de
  ser liberada e entregue de novo.
- **Swap chains.** `GetSwapChain` / `GetNumberOfSwapChains`: a única chain do
  device.
- HLE menor: um registro vazio (chaves não encontradas), `GetAdaptersInfo`,
  posicionamento de janela e hot keys, DCs de memória, matemática do D3DX
  (`D3DXMatrixLookAtRH`, `D3DXMatrixPerspectiveFovRH`,
  `D3DXMatrixAffineTransformation`, quatérnios, `D3DXVec3Hermite`...),
  `D3DXFillTexture`, `D3DXFrameFind`, `D3DXCreateEffectFromFileA`, os loaders de
  textura sem Ex.

O jogo abre o `Dic32.dll`, um cliente de leitor de smart card, apenas a partir de
código que este `game.exe` não executa.

## Problemas conhecidos {#known-issues}

- **Os vídeos piscavam** no Android: frames pretos isolados, alguns por minuto em
  certas execuções e nenhum em outras. Eles mostravam os overlays sobre uma imagem
  preta, como faria o clear do present do Vulkan sem o seu blit; o present agora
  desenha a imagem em um único pass (o que também removeu um bloco de lixo ao lado
  da imagem 4:3 na GPU Mali). Não foi mais visto, mas as piscadas nunca foram
  reproduzidas sob demanda.
- **Android em HD** (`X2_HD=1`): um frame de luta precisa de cerca de 16,5 ms de
  tempo de GPU no tablet de teste, então as lutas mantêm 60 fps na maior parte do
  tempo e caem durante as animações grandes (o início do round).
  `X2_SCENE_SCALE=0.75` renderiza a cena 3D a 75% (HUD em tamanho cheio): 12,7 ms,
  60 fps o tempo todo.
- **Som da cutscene** (relatado no Linux,
  [#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)): no modo arcade,
  o diálogo da cutscene depois da segunda fase some e volta quando a luta começa.
  Ainda não reproduzido.
