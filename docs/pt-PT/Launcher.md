<!-- translated from docs/Launcher.md at 79c41eb -->

# Launcher

> **Tradução de 2026-12-21.** Esta página pode estar desatualizada: a [página em inglês](../Launcher.md) é a referência mais exata e atual. <!-- i18n-notice -->

![A biblioteca do launcher num Mac](../images/launcher-library.jpg)

O launcher é uma aplicação de computador para macOS, Linux e Windows, e a app
Type X2 no Android. Num computador, transforma os jogos que possui em builds
nativas, sem terminal:

- **para este computador**, para os jogar a partir do launcher;
- **para outras plataformas**: o core do RetroArch para Android, pacotes de
  jogo para a app Android, ou o core do RetroArch para este computador.

No Android, joga-os: a biblioteca vem da pasta ROMs do ES-DE e o código de
cada jogo do seu pacote ([Android e RetroArch](Android-and-RetroArch.md#the-app)).

É uma app Tauri (back end em Rust, front end em React) em `launcher/`.

## O que faz {#what-it-does}

| Página | |
|---|---|
| Biblioteca | Adicione pastas de jogos, ou procure numa pasta que contenha várias (pesquisada até 4 níveis de profundidade; as pastas ocultas são ignoradas; conta a primeira cópia de cada jogo). Um jogo é reconhecido pelo seu `game.exe` / `launcher.exe` (tamanho da imagem PE e ponto de entrada), por isso o nome da pasta não importa. Os jogos ainda não suportados também aparecem, com o nome da sua pasta, como *Ainda não suportado*. |
| Definições | Separadores. **Geral:** o idioma, as atualizações (abaixo), a pasta de dados com **Alterar…** ([A pasta de dados](#the-data-folder)) e **Adicionar ao PATH**, que coloca o `x2-player` no PATH do utilizador ([Jogar sem o launcher](#playing-without-the-launcher)). **Compilação** (computador): tarefas de compilação e o Android NDK. **Comandos:** os controlos de todos os jogos (`pages/settings/ControlsSettings.tsx`, guardados como `Controls` em `config.json`): o comando de cada jogador (`device`, `device2`: um comando pelo nome tal como o `x2-player --list-pads` o indica, ou o teclado; escrito como `X2_PLAYER1` / `X2_PLAYER2` para todos os jogos), os nomes dos botões, o esquema (um comando com a predefinição do jogo, ou um arcade stick: 4 em fila, 3 + 3, 4 + 4, 4 + 4 com L1 / L2 primeiro, `STICK_PRESETS`; definido para todos os tipos de jogo de uma vez, o desenho acompanha-o: `art`, `art2`), um esquema por tipo de jogo (`games::family`: kof, sf4, bb; `pads`, e `pads2` quando o jogador 2 tem o seu próprio, `own2`) e o teclado (`keys`, desenhado num teclado por jogador, `KeyboardMap`). Um jogo segue estas definições, a menos que tenha controlos próprios (`GameSettings::own_controls`; não definido em definições mais antigas: próprios se tiver sido definido um esquema ou teclas); o `GameSettings::resolved` dá aquilo com que corre, escrito no seu `x2.env` com uma primeira linha (`FROM_CONTROLS`) que mantém o jogo a segui-las quando o Android volta a ler o ficheiro. Guardar a página reescreve todos os jogos que as seguem. Os jogos personalizados são listados, e cada um pode voltar a segui-las. |
| Jogo | Compilar ou recompilar para este computador, Jogar / Parar, opções de ecrã (ecrã inteiro, vsync, contador de FPS, escala de renderização, a resolução nos jogos com modo SD, a proporção, o modo de ecrã inteiro para um CRT; no Android o comando tátil e os seus botões: a disposição do projeto, Neo Geo ou personalizada, duas filas de quatro, guardada como `X2_TOUCH_BUTTONS`), o esquema do comando (predefinições por jogo; um desenho do comando ou arcade stick do jogador (4 em fila, 3 + 3, 4 + 4, 4 + 4 com L1 / L2 primeiro: `STICK_ROWS` em `padArt.ts`, que também contém o esquema de cada família de jogos por stick, aplicado por *Usar o esquema deste jogo*), um comando desenhado com o que cada botão faz no jogo, os botões premidos acesos, onde clicar num botão escolhe a sua ação; numa página estreita, telemóveis e tablets na vertical, só o comando com uma lista dos seus botões por baixo; ou ação a ação: Atribuir, e depois premir o botão do comando; guardado como uma linha `X2_PAD`. Os nomes dos botões seguem o comando ligado: Xbox ou PlayStation, distinguidos pelo nome na Gamepad API (`padKind` em `gamepad.ts`), ou escolhidos à mão e memorizados; sem nenhum comando detetado, mostram-se os dois. No Android a app passa todos os botões e gatilhos do comando à própria página, por isso também se podem atribuir sticks que o Android não conhece, cujos L2 / R2 são gatilhos), no computador, num separador Teclado ao lado do comando, as teclas dos dois jogadores (clique numa tecla e prima a nova; guardadas como `X2_KEYS` com as entradas que diferem das predefinições; as setas chegam à captura, não à navegação da página), o detalhe do registo e switches `X2_*` adicionais. |
| Exportar | Escolha um destino e os jogos; o resultado fica na pasta `exports/<target>/` do launcher. Uma exportação para Android pode ir diretamente para um dispositivo ligado (depuração USB, ou depuração sem fios emparelhada com o `adb`): **Enviar para o dispositivo** coloca os pacotes de jogo na pasta da app Type X2 (que os instala quando abre), ou copia o core para `RetroArch/downloads/` para o *Install or Restore a Core* do RetroArch. |
| Ferramentas | O que a compilação requer, de onde vem cada ferramenta, as transferências e a sua remoção. As platform tools do Android (`adb`, para Enviar para o dispositivo) também se transferem aqui, ou vêm do Android SDK. |
| Registo | A saída do jogo e a saída das ferramentas de compilação. **Reportar um problema** copia um relatório (versão do launcher, sistema, estado de compilação de cada jogo, as últimas 200 linhas dos dois registos; pastas pessoais mostradas como `~`) e abre uma nova issue no GitHub para o colar. |
| Acerca de | O que é o launcher: a política contra a pirataria ([Política](Policy.md)), ligações opcionais para apoiar o projeto (as mesmas do `.github/FUNDING.yml`), e a instalação (versão, kit). As suas definições estão na página Definições. |

**Arte dos jogos.** Os cartões da biblioteca e a página do jogo mostram arte de cada jogo: primeiro os media obtidos pelo próprio utilizador com o scraper do ES-DE (fanart, capturas de ecrã, ecrãs de título, miximages e depois capas, com o nome da pasta do jogo, na pasta de media do ES-DE: `~/ES-DE/downloaded_media`, `/storage/emulated/0/ES-DE/downloaded_media` no Android, ou o MediaDirectory definido no ES-DE); se não houver, a imagem do port para consola do jogo no servidor de miniaturas do libretro (`thumbnails.libretro.com`, o do RetroArch; o pedido indica apenas o jogo), obtida uma vez para a pasta `art/` da pasta de dados. Sem nenhuma delas, o cartão mostra um fundo simples; Atualizar volta a carregar a arte. As janelas estreitas (um tablet na vertical) mostram a barra lateral como uma faixa de ícones; o botão junto ao logótipo esconde-a (modo de ecrã inteiro, memorizado), deixando o logótipo e esse botão, que a traz de volta, e a biblioteca ocupa a largura. `art.rs`.

**Comandos.** O launcher pode ser usado com um comando (ou com as setas): o d-pad ou o stick esquerdo move-se para o controlo mais próximo nessa direção, A prime-o, B fecha um menu ou volta à biblioteca (o Voltar do Android faz o mesmo, e só sai da app a partir da biblioteca). Um cartão de jogo é uma só paragem: A joga o jogo (a sua página quando não pode arrancar aqui), X abre a sua página. Assim que se prime um botão do comando (ou uma seta), todos os controlos são realçados da mesma forma, sem contorno de foco: o que tem o foco fica com intensidade total e cresce ligeiramente, os outros na página ou na barra lateral desvanecem-se, até ao toque ou clique seguinte. O controlo com o foco é mantido no meio da página enquanto esta se desloca; cima ou baixo sem mais nenhum controlo nessa direção desloca a página; um comando põe o launcher em modo de ecrã inteiro (uma vez por sessão); o menu aparece então sobre a página durante um instante: esquerda a partir do controlo mais à esquerda da página, ou Y, abre-o e entra nele, e voltar à página (direita, B, Y ou escolher uma página) esconde-o de novo. O botão de menu junto ao logótipo, acessível com o d-pad, mantém-no aberto. Enquanto um jogo corre, ou enquanto o launcher não é a janela com o foco, ignora os comandos: a Gamepad API também comunica toques a uma janela em segundo plano ([#18](https://github.com/PabloVSouza/typex2-recomp/issues/18)). `useControllerNav.ts`, `spatialNav.ts`. No Android o launcher pede a taxa de atualização mais rápida do ecrã (90 Hz no tablet de testes); os jogos mantêm os 60.

**Atualizações.** O launcher pergunta ao GitHub pela versão mais recente no arranque e a cada seis horas (Definições → Geral → Atualizações desliga isso; Verificar agora funciona de qualquer forma). Uma versão mais recente mostra uma faixa com as suas notas (Markdown sem HTML nem imagens) e um botão para a sua página de versão; o launcher não transfere nem instala nada. Uma build release candidate (com a sua tag incorporada como `X2_RELEASE_TAG` pelo `release.yml`) também fica a saber de candidatas mais recentes. `updates.rs`.

**Discord.** Enquanto um jogo corre no computador, o perfil do Discord do jogador mostra "A jogar Type X2 Recomp" com o título do jogo e o tempo de jogo, se a app de computador do Discord estiver aberta (Rich Presence pelo seu IPC local, `runtime/src/discord.c`; nada vai para mais lado nenhum). Definições → Geral → Mostrar o jogo no Discord desliga-o (`X2_DISCORD=0` nas definições de cada jogo).

## Como um jogo é compilado {#how-a-game-is-built}

1. **Gerar:** o `x2recomp` transforma o executável em C na pasta de dados do
   launcher (`work/games/<id>/gen`). Este passo só é refeito quando o
   executável ou o kit mudam. A identidade do kit é o binário do recompilador
   mais o `recomp.h`.
2. **Para este computador:** o C gerado é compilado com as flags que o CMake
   usa para o código gerado e depois ligado numa única biblioteca
   (`game.dylib` / `.so`). O `x2-player`, o runtime compilado como
   executável, carrega-a com `--game-lib`:
   - A biblioteca exporta um único símbolo, `x2_game_tables`: as tabelas
     geradas com novos nomes, como fazem as builds multi-jogo.
   - No macOS é ligada como bundle contra o `x2-player`, por isso os símbolos
     do runtime (thread-locals incluídos) associam-se ao player no momento da
     ligação.
   - O KOF '98 UM demora cerca de 7 segundos a compilar num M3 Pro, e os seus
     frames são idênticos ao píxel aos do executável CMake.
3. **Exportações:** a própria build CMake do projeto sobre o código gerado
   (`-DX2_GAMES_DIR`, `-DX2_GAMES`). Para Android usa a toolchain do NDK.

### Jogar sem o launcher {#playing-without-the-launcher}

Depois de um jogo estar compilado, um front end ou uma máquina pode iniciá-lo sem a janela do launcher:

```
x2-player "<game folder>"
```

**Definições → Geral → Adicionar ao PATH** torna o `x2-player` um comando em qualquer novo terminal (`player_path.rs`); o mesmo botão remove-o:

- **macOS e Linux:** um script `~/.local/bin/x2-player` executa o player da app. No macOS, onde essa pasta não está no PATH por predefinição, uma linha marcada em `~/.zprofile` acrescenta-a.
- **AppImage:** o script executa o ficheiro AppImage com `--x2-player`. A AppImage é montada num caminho novo a cada arranque, por isso o launcher passa a vez ao seu próprio player a partir daí.
- **Windows:** a pasta `bin` do kit vai para o Path do utilizador.

Remover tira apenas o que tem a marca do launcher. Em cada arranque, o script é apontado de novo para a app, caso esta tenha mudado de sítio. Sem o botão, o player está na pasta `kit/bin` da app (macOS: `/Applications/Type X Recomp.app/Contents/Resources/kit/bin/x2-player`).

Iniciado apenas com a pasta, o player procura na pasta de dados do launcher:

- **Biblioteca:** identifica o jogo pelo `game.exe` da pasta, tal como o launcher faz, e carrega a biblioteca compilada para ele (`work/games/<id>/lib/`).
- **Definições:** aplica as definições do jogo a partir de `work/games/<id>/x2.env`. O launcher escreve esse ficheiro sempre que as definições mudam (`recomp::write_player_env`), e no arranque para as definições guardadas antes da 0.9.1.
- **Ordem:** as variáveis já definidas no ambiente prevalecem sobre esse ficheiro. O `x2.env` da própria pasta do jogo é aplicado depois dele.

O player encontra a pasta de dados da mesma forma que o launcher (abaixo); `--data <folder>` indica outra. O próprio launcher continua a iniciar o player com `--game-lib` e passa-lhe as definições diretamente.

### A pasta de dados {#the-data-folder}

O launcher guarda as suas definições (`config.json`), as builds dos jogos (`work/`), as exportações, as ferramentas transferidas e a arte das capas numa única pasta. O launcher e o `x2-player` procuram-na por esta ordem (`datadir.rs`, `data_dir()` em `runtime/src/main.c`):

1. **`X2_DATA`**, se estiver definida.
2. **Portátil:** um ficheiro `portable.txt` junto da app guarda tudo em `data/` ao lado dela. No Windows é a pasta do launcher (junto de `Type X Recomp.exe`, instalado num sítio onde se possa escrever; o `x64-portable.zip` de cada versão já vem assim, sem instalador e sem nada no registo nem em Adicionar ou remover programas); no Linux, a pasta do ficheiro AppImage. O player, em `kit\bin` da app, verifica duas pastas acima.
3. **Uma pasta escolhida no launcher:** Definições → Geral → Pasta de dados → **Alterar…** move para lá os itens do próprio launcher (noutra unidade: copiados e depois removidos), elimina `work/build` (as pastas de build do CMake registam o seu caminho; as exportações reconstroem-no), escreve o caminho da pasta em `data-folder.txt` na pasta predefinida e reinicia o launcher. O destino tem de estar vazio, ou conter já os dados de um launcher (`config.json`): nesse caso nada é movido e o launcher passa a usá-la, que é como um sistema operativo reinstalado recupera tudo. **Usar predefinida** move tudo de volta. Se a pasta escolhida estiver em falta (uma unidade não ligada), é usada a predefinida até ela voltar.
4. **A predefinida:** `~/Library/Application Support/io.github.typex2-recomp.launcher` no macOS, `%APPDATA%\io.github.typex2-recomp.launcher` no Windows e `~/.local/share/io.github.typex2-recomp.launcher` no Linux (`$XDG_DATA_HOME` se estiver definida).

Com o modo portátil ou `X2_DATA`, o Acerca de mostra o que definiu a pasta e não oferece o botão Alterar. O Android guarda os seus dados na app.

### Chaves de desencriptação {#decryption-keys}

Alguns jogos NESiCAxLive encriptam ficheiros de dados (TXAC). Numa máquina, o
serviço de criptografia da Taito desembrulha-os com uma chave RSA que a
máquina contém, por isso os dumps da pasta do jogo normalmente não a têm; o
runtime faz o trabalho do serviço com a chave em
`<game>/TypeXmulti/txac/*.key`. Quando um jogo que precisa de uma (Persona 4
Arena) é compilado ou exportado e a sua pasta não tem chave, o launcher
transfere o código-fonte público do OpenParrot num commit fixo, retira dele a
chave do jogo, verifica-a contra o SHA-256 guardado em `keys.rs`, e escreve-a
nessa pasta. O próprio projeto não contém chaves. Copie a pasta inteira do
jogo, `TypeXmulti` incluída, para um dispositivo Android.

## RetroArch num computador {#retroarch-on-a-computer}

O core não contém jogos até o compilar: não é um emulador que lê qualquer
`game.exe`, mas sim o código recompilado dos jogos escolhidos na exportação.

1. No launcher, adicione as pastas dos seus jogos (só os jogos suportados
   podem ser escolhidos; os outros aparecem como *Ainda não suportado*).
2. Exportar → **Core do RetroArch para este computador**, e escolha os jogos.
3. Copie `typex2_libretro.dll` (Windows), `.so` (Linux) ou `.dylib` (macOS)
   para a pasta `cores` do RetroArch, e `typex2_libretro.info` para a sua
   pasta `info`.
4. No RetroArch, Load Core → *Taito - Type X2 (Type X2 recomp)*, e depois
   Load Content → o `game.exe` do jogo (`launcher.exe` no KOF '98 UM). O core
   reconhece o jogo a partir dele e executa o código desse jogo.

No Linux e no Windows, o core desenha com Vulkan quando o driver de vídeo do RetroArch é `vulkan`
(o RetroArch muda para ele sozinho quando a troca de drivers está ligada) e com OpenGL caso contrário;
a opção do core Renderer escolhe o OpenGL. No macOS usa OpenGL (`glcore`).

Para acrescentar um jogo mais tarde, exporte o core de novo com ele. Nos
computadores, o core ainda não foi testado (o desenvolvimento e os testes são
feitos com o core Android).

## Ferramentas de compilação, guardadas dentro do launcher {#build-tools-kept-inside-the-launcher}

O launcher transfere versões fixas para a sua própria pasta `tools/`,
verifica-as contra as checksums publicadas, e remove-as com um clique. As
compilações correm então apenas com essas ferramentas e as pastas base do
sistema operativo no `PATH`.

| Ferramenta | Versão | Para | Origem da checksum |
|---|---|---|---|
| LLVM clang + ld64.lld (macOS arm64) | 23.1.4, reduzido | Jogar neste computador | SHA-256, fixa |
| CMake | 4.5.0 | Exportações | SHA-256 da release no GitHub |
| Ninja | 1.13.2 | Exportações | SHA-256 da release no GitHub |
| Android NDK | r30 | Exportações para Android | SHA-1 do manifesto do repositório do SDK da Google |
| Android platform tools (adb) | 37.0.3 | Enviar exportações para um dispositivo | SHA-1 do manifesto do repositório do SDK da Google |

A Google por vezes reconstrói um ficheiro com o mesmo nome (platform-tools
37.0.3 em 2026-11-16). Quando uma transferência da Google não corresponde ao
valor fixado, o launcher lê o manifesto (`repository2-3.xml` em
dl.google.com) e aceita o ficheiro se corresponder ao SHA-1 lá indicado.
`cargo test -- --ignored` em `launcher/src-tauri` verifica os valores fixados
contra o manifesto atual.

O clang transferido não tem SDK do sistema operativo:
- O código gerado compila contra os próprios headers do clang mais pequenos
  substitutos de `math.h` e `string.h` (`runtime/include/sdkless/`).
- As funções da biblioteca C são procuradas quando o player carrega o jogo.

Sem transferências, são usadas as ferramentas já instaladas (Xcode Command
Line Tools, CMake, Ninja, um NDK encontrado no Android SDK). No Windows, um
clang no `PATH` só é usado se compilar para MinGW, como o `x2-player` é
compilado; o próprio clang do LLVM para Windows compila para MSVC, por isso o
launcher pede a transferência.

## O que uma versão contém {#what-a-release-contains}

A app, o `x2recomp`, o `x2-player`, as bibliotecas a que esses dois se ligam,
e o código-fonte do runtime a partir do qual as exportações são compiladas. O
`launcher/scripts/stage-kit.sh` reúne-os em `src-tauri/kit`.

Uma versão não contém código nem dados de jogos. Tudo o que é gerado a partir
de um jogo fica na pasta de dados do launcher, além das exportações que o
utilizador faz.

## Estado {#status}

- **macOS (Apple Silicon):** verificado.
  - Compilar com o clang transferido: KOF '98 UM.
  - Exportar o core do RetroArch para Android com o CMake, o Ninja e o NDK
    transferidos.
- **Linux:** compila na CI; não testado.
- **Windows:** compila na CI e joga jogos com o `x2-player.exe`; até agora,
  o relato de um jogador (BlazBlue: Calamity Trigger,
  [#6](https://github.com/PabloVSouza/typex2-recomp/issues/6)). O core do
  RetroArch para este computador (`typex2_libretro.dll`) compila (até à 0.8.1 a sua exportação falhava no
  Windows); ainda não foi corrido por nós no RetroArch, com OpenGL ou (desde a versão a seguir à 0.9.1)
  Vulkan.
- **Android:** a app é compilada na CI com Tauri (`launcher/src-tauri/gen/android`); no dispositivo esconde Exportar e Ferramentas, e a página do jogo mostra o pacote em vez da compilação.

## Desenvolver {#developing}

```sh
cd launcher && npm install
npm run tauri dev       # uses the checkout's build/recompiler/x2recomp and build/x2-player
npm run dev             # the pages in a browser with mock data (#tools, #export, #game:kof13)
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> tools llvm
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> library "<game dir>"
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> scan "<folder>"
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> export android-retroarch "<game dir>"...
```

Antes de fazer commit: `npm run check` (tipos, ESLint, locales) e `npm run build`;
`cargo clippy` em `src-tauri`. A CI corre as verificações do front end.

### Convenções do front end {#front-end-conventions}

O ESLint (`eslint.config.js`) impõe o que consegue:

- **Um componente por ficheiro** (`react/no-multi-comp`); o
  `src/components/ui` gerado pelo shadcn está isento.
- **Os imports passam pelo alias `@/`** (`src/`), nunca por caminhos
  relativos.
- **Cada pasta tem um `index.ts`** que exporta o seu conteúdo. O código fora
  de uma pasta importa a pasta (`@/components/common`, `@/hooks`, `@/lib`);
  os ficheiros dentro dela importam os irmãos pelo caminho completo
  (`@/pages/game/ActionRow`).
- **Uma pasta contém uma funcionalidade e as suas partes:** `pages/<page>/`
  tem a página e as suas linhas e secções, `components/sidebar` a barra
  lateral e os seus itens, `components/games` o botão Compilar / Jogar e o
  emblema de estado.
- **Estado:** os dados do backend através do TanStack Query (`src/hooks`:
  `useAppState`, `useAction` para comandos, `useEvents` para os eventos do
  backend); o estado do cliente em stores Zustand (`src/stores`: a página
  mostrada, o progresso da tarefa e os registos); o estado dos componentes em
  `useState`.
- **Todo o texto vem do i18n** (`src/i18n/locales/*.json`, react-i18next).
  O `en.json` é a referência e as suas chaves têm tipos (`i18next.d.ts`), por
  isso uma chave em falta é um erro de tipos; uma tradução em falta recorre
  ao inglês. O `scripts/check-locales.mjs` verifica cada locale contra ele
  (chaves, `{{values}}` e tags). Os nomes que o backend envia (esquemas,
  destinos de exportação, ferramentas) são traduzidos por id em
  `src/lib/data/names.ts`; as mensagens de erro do backend estão em inglês.
- **Os componentes de UI vêm do shadcn** (`npx shadcn@latest add <name>`, e
  depois exportá-los a partir de `src/components/ui/index.ts`).

Idiomas: inglês, espanhol, francês, português (Brasil e Portugal), alemão,
japonês, coreano e chinês simplificado. É usado o idioma do sistema, a menos
que se escolha um no Acerca de; um novo idioma é um ficheiro em `locales/`
mais uma linha em `LAUNCHER_LANGUAGES` (`src/i18n/i18n.ts`).
