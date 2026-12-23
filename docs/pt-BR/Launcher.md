<!-- translated from docs/Launcher.md at 79c41eb -->

# Launcher

> **Tradução de 2026-12-21.** Esta página pode estar desatualizada: a [página em inglês](../Launcher.md) é a referência mais precisa e atual. <!-- i18n-notice -->

![A biblioteca do launcher em um Mac](../images/launcher-library.jpg)

O launcher é um app de desktop para macOS, Linux e Windows, e o app Type X2 no
Android. Em um computador, ele transforma os jogos que você possui em builds
nativos, sem terminal:

- **para este computador**, para jogá-los pelo launcher;
- **para outras plataformas**: o core do RetroArch para Android, pacotes de jogo
  para o app Android, ou o core do RetroArch para este computador.

No Android ele os roda: a biblioteca vem da pasta ROMs do ES-DE e o código de
cada jogo do seu pacote ([Android e RetroArch](Android-and-RetroArch.md#the-app)).

É um app Tauri (back end em Rust, front end em React) em `launcher/`.

## O que ele faz {#what-it-does}

| Página | |
|---|---|
| Biblioteca | Adicione pastas de jogos, ou procure em uma pasta que tenha várias (busca até 4 níveis de profundidade; pastas ocultas são ignoradas; vale a primeira cópia de cada jogo). Um jogo é reconhecido pelo seu `game.exe` / `launcher.exe` (tamanho da imagem PE e ponto de entrada), então o nome da pasta não importa. Jogos ainda não suportados também aparecem, com o nome da pasta, como *Ainda não suportado*. |
| Configurações | Abas. **Geral:** o idioma, as atualizações (abaixo), a pasta de dados com **Alterar…** ([A pasta de dados](#the-data-folder)) e **Adicionar ao PATH**, que coloca o `x2-player` no PATH do usuário ([Jogando sem o launcher](#playing-without-the-launcher)). **Compilação** (desktop): os trabalhos de compilação e o Android NDK. **Controles:** os controles de todos os jogos (`pages/settings/ControlsSettings.tsx`, salvos como `Controls` no `config.json`): o controle de cada jogador (`device`, `device2`: um controle pelo nome, como o `x2-player --list-pads` o informa, ou o teclado; gravados como `X2_PLAYER1` / `X2_PLAYER2` para todos os jogos), os nomes dos botões, o layout (um controle com o padrão do jogo, ou um arcade stick: 4 em fila, 3 + 3, 4 + 4, 4 + 4 com L1 / L2 primeiro, `STICK_PRESETS`; definido para todos os tipos de jogo de uma vez, o desenho o acompanha: `art`, `art2`), um layout por tipo de jogo (`games::family`: kof, sf4, bb; `pads`, e `pads2` quando o jogador 2 tem o seu próprio, `own2`) e o teclado (`keys`, desenhado em um teclado por jogador, `KeyboardMap`). Um jogo segue essas configurações a menos que tenha controles próprios (`GameSettings::own_controls`; sem valor em configurações antigas: próprios se um layout ou teclas foram definidos); `GameSettings::resolved` dá aquilo com que ele roda, gravado no seu `x2.env` com uma primeira linha (`FROM_CONTROLS`) que mantém o jogo seguindo as configurações quando o Android lê o arquivo de volta. Salvar a página reescreve todos os jogos que a seguem. Os jogos personalizados são listados, e cada um pode voltar a segui-la. |
| Jogo | Compilar ou recompilar para este computador, Jogar / Parar, opções de tela (tela cheia, vsync, contador de FPS, escala de renderização, a resolução para jogos com modo SD, a proporção da tela, o modo de vídeo em tela cheia para um CRT; no Android, o controle de toque e os seus botões: o layout do projeto, Neo Geo ou personalizado, duas fileiras de quatro, salvo como `X2_TOUCH_BUTTONS`), o layout do controle (presets por jogo; um desenho do controle ou do arcade stick do jogador (4 em fila, 3 + 3, 4 + 4, 4 + 4 com L1 / L2 primeiro: `STICK_ROWS` em `padArt.ts`, que também guarda o layout de cada família de jogos por stick, aplicado por *Usar o layout deste jogo*), um controle desenhado com o que cada botão faz no jogo, os botões segurados acesos, onde clicar em um botão escolhe a sua ação; numa página estreita, celulares e tablets na vertical, só o controle com uma lista dos seus botões abaixo; ou ação por ação: Atribuir, depois aperte o botão do controle; salvo como uma linha `X2_PAD`. Os nomes dos botões seguem o controle conectado: Xbox ou PlayStation, diferenciados pelo nome que a Gamepad API informa (`padKind` em `gamepad.ts`), ou escolhidos à mão e lembrados; sem nenhum controle detectado, os dois são mostrados. No Android o app passa todos os botões e gatilhos do controle para a própria página, então sticks que o Android não conhece, cujos L2 / R2 são gatilhos, também podem ser atribuídos), no desktop, em uma aba Teclado ao lado do controle, as teclas dos dois jogadores (clique numa tecla, aperte a nova; salvas como `X2_KEYS` com as entradas que diferem do padrão; as setas vão para a captura, não para a navegação da página), o nível de detalhe do log e switches `X2_*` extras. |
| Exportar | Escolha um destino e os jogos; o resultado vai para a pasta `exports/<target>/` do launcher. Uma exportação Android pode ir direto para um dispositivo conectado (depuração USB, ou depuração sem fio pareada com o `adb`): **Enviar ao dispositivo** coloca os pacotes de jogo na pasta do app Type X2 (ele os instala quando abre), ou copia o core para `RetroArch/downloads/`, para o *Install or Restore a Core* do RetroArch. |
| Ferramentas | O que a compilação precisa, de onde vem cada ferramenta, os downloads e a remoção deles. As platform tools do Android (`adb`, para Enviar ao dispositivo) também são baixadas aqui, ou vêm do Android SDK. |
| Log | A saída do jogo e a das ferramentas de compilação. **Relatar um problema** copia um relatório (versão do launcher, sistema, o estado de compilação de cada jogo, as últimas 200 linhas dos dois logs; pastas pessoais mostradas como `~`) e abre uma nova issue no GitHub para você colá-lo. |
| Sobre | O que o launcher é: a política contra pirataria ([Política](Policy.md)), links opcionais para apoiar o projeto (os mesmos do `.github/FUNDING.yml`), e a instalação (versão, kit). As configurações dele ficam na página Configurações. |

**Arte dos jogos.** Os cards da biblioteca e a página do jogo mostram uma arte
para cada jogo: primeiro as mídias raspadas pelo próprio usuário no ES-DE (fanart,
capturas de tela, telas de título, miximages, depois capas, com o nome da pasta do
jogo, na pasta de mídias do ES-DE: `~/ES-DE/downloaded_media`,
`/storage/emulated/0/ES-DE/downloaded_media` no Android, ou o MediaDirectory
definido no ES-DE), senão a imagem do port de console do jogo no servidor de
thumbnails do libretro (`thumbnails.libretro.com`, o do RetroArch; a requisição
informa só o jogo), baixada uma vez para a pasta `art/` da pasta de dados. Sem
nenhuma das duas, o card mostra um fundo simples; Atualizar recarrega a arte.
Janelas estreitas (um tablet na vertical) mostram a barra lateral como uma faixa
de ícones; o botão ao lado do logo a esconde (modo tela cheia, lembrado), deixando
o logo e esse botão, que a traz de volta, e a biblioteca ocupa a largura. `art.rs`.

**Controles.** O launcher pode ser usado com um controle (ou com as setas): o
direcional ou o analógico esquerdo vai para o controle da interface mais próximo
naquela direção, A o aciona, B fecha um menu ou volta para a biblioteca (o Voltar
do Android faz o mesmo, e só sai do app a partir da biblioteca). Um card de jogo é
uma parada só: A abre o jogo (a página dele quando ele não pode ser iniciado
aqui), X abre a página dele. Assim que um botão do controle (ou uma seta) é
apertado, todos os controles da interface são destacados do mesmo jeito, sem
contorno de foco: o focado fica com intensidade total e cresce um pouco, os outros
na página ou na barra lateral ficam esmaecidos, até o próximo toque ou clique. O
controle focado é mantido no meio da página enquanto ela rola; cima ou baixo sem
mais nenhum controle naquela direção rola a página; um controle coloca o launcher
em modo tela cheia (uma vez por sessão); o menu então aparece sobre a página por
um instante: esquerda a partir do controle mais à esquerda da página, ou Y, o abre
e entra nele, e voltar para a página (direita, B, Y ou escolher uma página) o
esconde de novo. O botão de menu ao lado do logo, alcançável com o direcional, o
mantém aberto. Enquanto um jogo roda, ou enquanto o launcher não é a janela em
foco, ele ignora os controles: a Gamepad API informa os toques também a uma janela
em segundo plano ([#18](https://github.com/PabloVSouza/typex2-recomp/issues/18)).
`useControllerNav.ts`, `spatialNav.ts`. No Android o launcher pede a taxa de
atualização mais rápida da tela (90 Hz no tablet de teste), e os jogos mantêm 60.

**Atualizações.** O launcher pergunta ao GitHub pela última release ao iniciar e a
cada seis horas (Configurações → Geral → Atualizações desliga isso; Verificar
agora funciona de qualquer jeito). Uma mais nova mostra um banner com as suas
notas (Markdown sem HTML nem imagens) e um botão para a página da release; nada é
baixado nem instalado pelo launcher. Um build release candidate (com a sua tag
embutida como `X2_RELEASE_TAG` pelo `release.yml`) também fica sabendo de
candidatos mais novos. `updates.rs`.

**Discord.** Enquanto um jogo roda no desktop, o perfil do Discord do jogador mostra "Jogando Type X2 Recomp" com o título do jogo e o tempo jogado, se o app de desktop do Discord estiver aberto (Rich Presence pelo IPC local dele, `runtime/src/discord.c`; nada vai para outro lugar). Configurações → Geral → Mostrar o jogo no Discord desliga isso (`X2_DISCORD=0` nas configurações de cada jogo).

## Como um jogo é compilado {#how-a-game-is-built}

1. **Gerar:** o `x2recomp` transforma o executável em C na pasta de dados do
   launcher (`work/games/<id>/gen`). Essa etapa só é refeita quando o
   executável ou o kit muda. A identidade do kit é o binário do recompilador
   mais o `recomp.h`.
2. **Para este computador:** o C gerado é compilado com as flags que o CMake
   usa para código gerado, e depois vinculado em uma biblioteca (`game.dylib` /
   `.so`). O `x2-player`, o runtime compilado como executável, a carrega com
   `--game-lib`:
   - A biblioteca exporta um símbolo, `x2_game_tables`: as tabelas geradas
     com nomes novos, como fazem os builds com vários jogos.
   - No macOS ela é vinculada como bundle contra o `x2-player`, então os
     símbolos do runtime (thread-locals incluídos) se ligam ao player em tempo
     de link.
   - O KOF '98 UM leva cerca de 7 segundos para compilar em um M3 Pro, e os seus
     frames são idênticos pixel a pixel aos do executável do CMake.
3. **Exportações:** o build CMake do próprio projeto sobre o código gerado
   (`-DX2_GAMES_DIR`, `-DX2_GAMES`). Para Android ele usa a toolchain do NDK.

### Jogando sem o launcher {#playing-without-the-launcher}

Depois que um jogo é compilado, um front end ou um gabinete pode iniciá-lo sem a janela do launcher:

```
x2-player "<game folder>"
```

**Configurações → Geral → Adicionar ao PATH** transforma o `x2-player` em um comando em qualquer terminal novo (`player_path.rs`); o mesmo botão o remove:

- **macOS e Linux:** um script `~/.local/bin/x2-player` roda o player do app. No macOS, onde essa pasta não está no PATH por padrão, uma linha marcada no `~/.zprofile` a adiciona.
- **AppImage:** o script roda o arquivo AppImage com `--x2-player`. O AppImage é montado em um caminho novo a cada início, então o launcher passa a vez para o seu próprio player a partir dali.
- **Windows:** a pasta `bin` do kit vai para o Path do usuário.

Remover tira apenas o que tem a marca do launcher. A cada início, o script é apontado para o app de novo, caso ele tenha mudado de lugar. Sem o botão, o player fica na pasta `kit/bin` do app (macOS: `/Applications/Type X Recomp.app/Contents/Resources/kit/bin/x2-player`).

Iniciado só com a pasta, o player procura na pasta de dados do launcher:

- **Biblioteca:** ele identifica o jogo pelo `game.exe` da pasta, como o launcher faz, e carrega a biblioteca compilada para ele (`work/games/<id>/lib/`).
- **Configurações:** ele aplica as configurações do jogo a partir de `work/games/<id>/x2.env`. O launcher grava esse arquivo sempre que as configurações mudam (`recomp::write_player_env`), e ao iniciar, para configurações salvas antes da 0.9.1.
- **Ordem:** variáveis já definidas no ambiente têm prioridade sobre esse arquivo. O próprio `x2.env` da pasta do jogo é aplicado depois dele.

O player encontra a pasta de dados do mesmo jeito que o launcher (abaixo); `--data <folder>` indica outra. O próprio launcher continua iniciando o player com `--game-lib` e passa as configurações diretamente.

### A pasta de dados {#the-data-folder}

O launcher guarda as suas configurações (`config.json`), os builds dos jogos (`work/`), as exportações, as ferramentas baixadas e as capas em uma pasta. O launcher e o `x2-player` a procuram nesta ordem (`datadir.rs`, `data_dir()` em `runtime/src/main.c`):

1. **`X2_DATA`**, se definido.
2. **Portátil:** um arquivo `portable.txt` ao lado do app mantém tudo em `data/` ao lado dele. No Windows essa é a pasta do launcher (ao lado do `Type X Recomp.exe`, instalado em algum lugar com permissão de escrita; o `x64-portable.zip` de cada versão já vem assim, sem instalador e sem nada no registro nem em Adicionar ou remover programas); no Linux, a pasta do arquivo AppImage. O player, na `kit\bin` do app, verifica duas pastas acima.
3. **Uma pasta escolhida no launcher:** Configurações → Geral → Pasta de dados → **Alterar…** move os itens do próprio launcher para lá (em outra unidade: copiados e depois removidos), exclui `work/build` (as pastas de build do CMake registram o seu caminho; as exportações o recompilam), grava o caminho da pasta em `data-folder.txt` na pasta padrão e reinicia o launcher. O destino precisa estar vazio, ou já conter os dados de um launcher (`config.json`): nesse caso nada é movido e o launcher passa a usá-lo, que é como um sistema reinstalado recupera tudo. **Usar padrão** move tudo de volta. Se a pasta escolhida não existir (uma unidade não conectada), a padrão é usada até ela voltar.
4. **A padrão:** `~/Library/Application Support/io.github.typex2-recomp.launcher` no macOS, `%APPDATA%\io.github.typex2-recomp.launcher` no Windows e `~/.local/share/io.github.typex2-recomp.launcher` no Linux (`$XDG_DATA_HOME` se definido).

Com o modo portátil ou `X2_DATA`, a página Sobre mostra o que definiu a pasta e não oferece o botão Alterar. O Android guarda os seus dados no app.

### Chaves de descriptografia {#decryption-keys}

Alguns jogos NESiCAxLive criptografam arquivos de dados (TXAC). Em um gabinete, o
serviço de criptografia da Taito os desembrulha com uma chave RSA que o gabinete
guarda, então os dumps da pasta do jogo geralmente não a têm; o runtime faz o
trabalho do serviço com a chave em `<game>/TypeXmulti/txac/*.key`. Quando um jogo
que precisa de uma (Persona 4 Arena) é compilado ou exportado e a sua pasta não
tem chave, o launcher baixa a fonte pública do OpenParrot em um commit fixo, tira
dela a chave do jogo, a confere com o SHA-256 guardado em `keys.rs`, e a grava
nessa pasta. O próprio projeto não contém chaves. Copie a pasta inteira do jogo,
com `TypeXmulti`, para um dispositivo Android.

## RetroArch em um computador {#retroarch-on-a-computer}

O core não contém nenhum jogo até você compilá-lo: ele não é um emulador que lê
qualquer `game.exe`, mas o código recompilado dos jogos escolhidos na exportação.

1. No launcher, adicione as pastas dos seus jogos (só jogos suportados podem ser
   escolhidos; os outros aparecem como *Ainda não suportado*).
2. Exportar → **Core do RetroArch para este computador**, escolha os jogos.
3. Copie o `typex2_libretro.dll` (Windows), `.so` (Linux) ou `.dylib` (macOS)
   para a pasta `cores` do RetroArch, e o `typex2_libretro.info` para a pasta
   `info` dele.
4. No RetroArch, Load Core → *Taito - Type X2 (Type X2 recomp)*, depois Load
   Content → o `game.exe` do jogo (`launcher.exe` no KOF '98 UM). O core
   reconhece o jogo por ele e roda o código desse jogo.

No Linux e no Windows o core desenha com Vulkan quando o driver de vídeo do RetroArch é `vulkan`
(o RetroArch troca para ele sozinho quando a troca de driver está ligada) e com OpenGL nos outros casos;
a opção Renderer do core escolhe o OpenGL. No macOS ele usa OpenGL (`glcore`).

Para adicionar um jogo depois, exporte o core de novo com ele. Em computadores o
core ainda não foi testado (o desenvolvimento e os testes acontecem com o core de
Android).

## Ferramentas de compilação, mantidas dentro do launcher {#build-tools-kept-inside-the-launcher}

O launcher baixa versões fixas para a sua própria pasta `tools/`, as confere com
os checksums publicados e as remove com um clique. Os builds então rodam só com
essas ferramentas e as pastas básicas do sistema no `PATH`.

| Ferramenta | Versão | Para | Origem do checksum |
|---|---|---|---|
| LLVM clang + ld64.lld (macOS arm64) | 23.1.4, reduzido | Jogar neste computador | SHA-256, fixo |
| CMake | 4.5.0 | Exportações | SHA-256 da release no GitHub |
| Ninja | 1.13.2 | Exportações | SHA-256 da release no GitHub |
| Android NDK | r30 | Exportações para Android | SHA-1 do manifesto do repositório de SDK do Google |
| Android platform tools (adb) | 37.0.3 | Enviar exportações a um dispositivo | SHA-1 do manifesto do repositório de SDK do Google |

O Google às vezes recompila um arquivo com o mesmo nome (platform-tools 37.0.3 em
2026-11-16). Quando um download do Google não bate com o valor fixado, o launcher
lê o manifesto (`repository2-3.xml` em dl.google.com) e aceita o arquivo se ele
bater com o SHA-1 listado lá. `cargo test -- --ignored` em `launcher/src-tauri`
confere os valores fixados com o manifesto atual.

O clang baixado não tem SDK do sistema:
- O código gerado é compilado com os próprios headers do clang mais pequenos
  substitutos de `math.h` e `string.h` (`runtime/include/sdkless/`).
- As funções da biblioteca C são resolvidas quando o player carrega o jogo.

Sem downloads, as ferramentas já instaladas são usadas no lugar (Xcode Command
Line Tools, CMake, Ninja, um NDK encontrado no Android SDK). No Windows, um clang
no `PATH` só é usado se ele compilar para MinGW, como o `x2-player` é compilado; o
clang do próprio LLVM para Windows compila para MSVC, então o launcher pede o
download no lugar.

## O que uma release contém {#what-a-release-contains}

O app, o `x2recomp`, o `x2-player`, as bibliotecas que esses dois vinculam e os
fontes do runtime a partir dos quais as exportações são compiladas. O
`launcher/scripts/stage-kit.sh` reúne tudo isso em `src-tauri/kit`.

Uma release não contém nenhum código ou dado de jogo. Tudo o que é gerado a partir
de um jogo fica na pasta de dados do launcher, fora as exportações que o usuário
faz.

## Status {#status}

- **macOS (Apple Silicon):** verificado.
  - Compilando com o clang baixado: KOF '98 UM.
  - Exportando o core do RetroArch para Android com o CMake, o Ninja e o NDK
    baixados.
- **Linux:** compila no CI; não testado.
- **Windows:** compila no CI e roda jogos com o `x2-player.exe`; até agora, o
  relato de um jogador (BlazBlue: Calamity Trigger,
  [#6](https://github.com/PabloVSouza/typex2-recomp/issues/6)). O core do
  RetroArch para este computador (`typex2_libretro.dll`) compila (até a 0.8.1 a
  exportação dele falhava no Windows); ainda não foi rodado no RetroArch por nós,
  nem com OpenGL nem (desde a release depois da 0.9.1) com Vulkan.
- **Android:** o app é compilado no CI com Tauri (`launcher/src-tauri/gen/android`); no dispositivo ele esconde Exportar e Ferramentas, e a página do jogo mostra o pacote em vez da compilação.

## Desenvolvimento {#developing}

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
`cargo clippy` em `src-tauri`. O CI roda as verificações do front end.

### Convenções do front end {#front-end-conventions}

O ESLint (`eslint.config.js`) impõe o que consegue:

- **Um componente por arquivo** (`react/no-multi-comp`); o `src/components/ui`
  gerado pelo shadcn fica de fora.
- **Os imports passam pelo alias `@/`** (`src/`), nunca por caminhos relativos.
- **Toda pasta tem um `index.ts`** que exporta o seu conteúdo. O código fora de uma
  pasta importa a pasta (`@/components/common`, `@/hooks`, `@/lib`); os arquivos
  dentro dela importam os vizinhos pelo caminho completo (`@/pages/game/ActionRow`).
- **Uma pasta contém um recurso e as suas partes:** `pages/<page>/` tem a página e
  as suas linhas e seções, `components/sidebar` a barra lateral e os seus itens,
  `components/games` o botão Compilar / Jogar e o selo de status.
- **Estado:** dados do backend pelo TanStack Query (`src/hooks`: `useAppState`,
  `useAction` para comandos, `useEvents` para os eventos do backend); estado do
  cliente em stores do Zustand (`src/stores`: a página mostrada, o progresso do
  trabalho e os logs); estado de componente em `useState`.
- **Todo texto vem do i18n** (`src/i18n/locales/*.json`, react-i18next).
  O `en.json` é a referência e as suas chaves são tipadas (`i18next.d.ts`), então
  uma chave faltando é um erro de tipo; uma tradução faltando cai para o inglês.
  O `scripts/check-locales.mjs` confere cada locale com ele (chaves, `{{values}}`
  e tags). Os nomes que o backend envia (layouts, destinos de exportação,
  ferramentas) são traduzidos por id em `src/lib/data/names.ts`; as mensagens de
  erro do backend são em inglês.
- **Os componentes de interface vêm do shadcn** (`npx shadcn@latest add <name>`,
  depois exporte-os em `src/components/ui/index.ts`).

Idiomas: inglês, espanhol, francês, português (Brasil e Portugal), alemão,
japonês, coreano e chinês simplificado. O idioma do sistema é usado, a menos que
um seja escolhido em Sobre; um idioma novo é um arquivo em `locales/` mais uma
linha em `LAUNCHER_LANGUAGES` (`src/i18n/i18n.ts`).
