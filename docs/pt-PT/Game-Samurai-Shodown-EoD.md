<!-- translated from docs/Game-Samurai-Shodown-EoD.md at 733af81 -->

# Samurai Shodown: Edge of Destiny

> **Tradução de 2026-12-23.** Esta página pode estar desatualizada: a [página em inglês](../Game-Samurai-Shodown-EoD.md) é a referência mais exata e atual. <!-- i18n-notice -->

![Samurai Shodown: Edge of Destiny, a correr no typex2-recomp](../images/sse.jpg)

Samurai Shodown: Edge of Destiny (サムライスピリッツ閃, *Samurai Spirits
Sen*), SNK Playmore, 2008, Taito Type X2. `games/sse`. Testado com o `game.exe` de SHA-256 `8a004756dc9ee6807738275e0fe247d14339265cb72b98008dc4bfc71555e3ab` (ver [executáveis testados](Game-Status.md#tested-executables)).

**Estado: os combates correm** (macOS e Android, entrada com script). O modo
attract com os seus vídeos, a moeda e o start, a seleção de personagens, os
ecrãs de história e os combates correm todos, com os cenários, os lutadores
em toon shading e as suas sombras renderizados: a 60 fps no modo HD do jogo
(1280×720) no macOS, e a 60 fps no seu modo SD (640×480) no tablet Android de
testes, na app e no RetroArch. No launcher e na app Android. Uma sessão
arcade com script (EASY, um round) no macOS ganhou dois combates, perdeu o
terceiro, continuou, escolheu de novo a personagem e continuou a lutar; os
níveis posteriores, o boss e os finais não são alcançados por um script e
aguardam uma partida real.

## Controlos {#controls}

A máquina tem quatro botões, A B C R (SHOT1-4): o mesmo painel do BlazBlue,
e os mesmos esquemas de comando com R em vez de D
([Controlos](Controls.md)).

## Sangue {#blood}

O sangue está desligado por predefinição, e o GAME SETTING do menu de teste
só lista BLOOD depois de o jogo ter guardado as suas definições
(`sv/CONFIG.BIN`). É assim que o próprio jogo funciona, não é algo que o
recomp esconda. Para o ligar:

1. Abra o menu de teste, depois GAME SETTING e depois SAVE & EXIT. Esta
   primeira gravação cria o ficheiro de definições.
2. Reinicie o jogo e abra de novo GAME SETTING: BLOOD aparece agora por baixo
   de CONTINUE. Ponha-o em ON com direita, e depois SAVE & EXIT.

## Ficheiros {#files}

A pasta do jogo precisa do `game.exe`: é ele que o runtime recompila, não o
`launcher.exe`. As meshes e as texturas estão em `Bin/` (arquivos `.K2MP`),
os efeitos compilados em `Shader/`, os vídeos em `Bin/MOVIE` (WMV; `J_SD`
contém as versões SD).

## O que foi preciso {#what-it-needed}

- **Modo HD.** No arranque, o jogo olha para a primeira função na lista de
  funcionalidades da placa de I/O: um código ímpar, como o das entradas de
  interruptores (0x01), seleciona HD, 1280×720 com os vídeos HD; caso
  contrário corre em SD, 640×480 (4:3). A placa emulada lista primeiro as
  entradas de interruptores, por isso o jogo corre em HD; para SD lista
  primeiro as entradas de moedas: a predefinição no Android, onde um frame de
  combate em HD precisa de cerca de 16.5 ms de tempo de GPU no tablet de
  testes (a cena 3D a 1152×648) e o ecrã mostrava 35-40 fps; o SD precisa de
  cerca de 11 ms. `X2_HD=1` / `X2_HD=0` no `x2.env` escolhem. Os modos de
  ecrã oferecidos incluem 1280×720.
- **O arranque da placa de I/O.** As cópias comuns do `game.exe` têm a
  chamada que configura o polling da placa (0x40117a em `main`) e a espera
  pela sua primeira resposta substituídas por NOPs, por isso o `main` lia os
  interruptores antes de qualquer poll e o jogo corria sempre em SD. O
  recompilador repõe as instruções originais quando reconhece esses bytes
  (`PATCHES` em `lift.rs`).
- **Meshes `.X`.** Os cenários são meshes `.X`: o `D3DXLoadMeshFromXInMemory`
  lê ficheiros `.X` binários (templates, normais, coordenadas de textura,
  cores dos vértices, materiais, `DeclData`) para um `ID3DXMesh` cujo
  `DrawSubset` o jogo chama (`hle/d3dx_mesh.c`).
- **Estado dos efeitos.** O `ID3DXEffect::Begin` sem `D3DXFX_DONOTSAVESTATE`
  guarda os estados do dispositivo que os passes alteram, e o `End`
  restaura-os, como o D3DX faz.
- **Matemática dos shaders D3D9.** O shader dos lutadores acrescenta uma luz
  pontual cujo 1/alcance é infinito quando não há nenhuma; o `cmp` do
  hardware escolhe o outro lado sem aritmética, mas a tradução misturava os
  dois lados, e inf × 0 deixava os lutadores pretos. O `cmp` / `cnd` agora
  selecionam (`mix` com um vetor booleano), e `pow(0, 0)` é 1 como no
  hardware D3D9.
- **Shadow maps.** As sombras dos lutadores amostram uma textura de
  profundidade, que na GPU NVIDIA da Type X2 devolve uma comparação de
  profundidade filtrada. O Metal faz o mesmo (`sample_compare` numa variante
  de shader por sampler associado a uma textura de profundidade), tal como o
  Vulkan e o OpenGL (`sampler2DShadow`). O jogo define a borda do sampler com
  os bits de 1.0f, profundidade 1 fora do mapa (iluminado): os samplers de
  comparação usam o canal vermelho da borda como profundidade. Os cenários
  também leem uma cópia a cores do mapa, profundidade no vermelho, com a
  mesma borda: como cor isso é vermelho 0.5, mas isso põe o fundo na sombra
  sempre que fica para lá de metade do alcance da luz (uma forma escura que
  se move com os lutadores), por isso todos os renderers devolvem branco,
  como o jogo pretende. O preto transparente deixava o chão escuro em todo o
  lado fora do mapa, um quadrado iluminado que seguia os lutadores. As outras
  cores de borda são exatas no Vulkan quando o driver tem
  `VK_EXT_custom_border_color`.
- **Limitador de frames.** Antes de cada `Present`, o jogo dorme até ter
  passado 1/60 s desde que o anterior retornou. O próprio runtime dá o ritmo
  ao `Present`; no RetroArch, onde o `Present` retorna quando o frame do
  frontend começa, cada frame do core esperava os 1/60 s inteiros pelo jogo.
  O recompilador põe a taxa do limitador a 0, o que o jogo interpreta como
  sem limite.
- **Enumeração Direct3D.** A enumeração ao estilo DXUT do jogo descarta um
  dispositivo cujas caps tenham `D3DPMISCCAPS_NULLREFERENCE`; as caps já não
  o definem, e só existe o dispositivo HAL.
- **DirectInput.** O `joyGetNumDevs` devolve 16 (os joysticks que o driver
  suporta), como o Windows faz; 0 fazia falhar a configuração DirectInput do
  jogo.
- **Notificações DirectSound.** O jogo pede a um buffer o
  `IDirectSoundNotify`, liberta-o e volta a pedi-lo: a interface notify
  partilha agora a contagem de referências do buffer, como no DirectSound,
  em vez de ser libertada e entregue de novo.
- **Swap chains.** `GetSwapChain` / `GetNumberOfSwapChains`: a única chain do
  dispositivo.
- HLE menor: um registo vazio (chaves não encontradas), `GetAdaptersInfo`,
  posicionamento de janelas e hot keys, DCs de memória, matemática D3DX
  (`D3DXMatrixLookAtRH`, `D3DXMatrixPerspectiveFovRH`,
  `D3DXMatrixAffineTransformation`, quaterniões, `D3DXVec3Hermite`...),
  `D3DXFillTexture`, `D3DXFrameFind`, `D3DXCreateEffectFromFileA`, os loaders
  de texturas não-Ex.

O jogo abre o `Dic32.dll`, um cliente de leitor de smart cards, apenas a
partir de código que este `game.exe` não executa.

## Problemas conhecidos {#known-issues}

- **Os vídeos piscavam** no Android: frames pretos isolados, alguns por
  minuto em certas sessões e nenhum noutras. Mostravam as sobreposições sobre
  uma imagem preta, como faria o clear do present do Vulkan sem o seu blit; o
  present desenha agora a imagem num único pass (o que também eliminou um
  bloco de lixo ao lado da imagem 4:3 na GPU Mali). Não voltou a ser visto,
  mas o piscar nunca foi reproduzido à vontade.
- **Android em HD** (`X2_HD=1`): um frame de combate precisa de cerca de
  16.5 ms de tempo de GPU no tablet de testes, por isso os combates mantêm
  quase sempre 60 fps e descem durante as animações grandes (o início do
  round). `X2_SCENE_SCALE=0.75` renderiza a cena 3D a 75% (HUD em tamanho
  inteiro): 12.7 ms, 60 fps sempre.
- **Som das cutscenes** (reportado no Linux,
  [#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)): no modo
  arcade, o diálogo da cutscene após o segundo nível corta-se e volta quando
  o combate começa. Ainda não reproduzido.
