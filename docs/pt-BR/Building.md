<!-- translated from docs/Building.md at 4f5b983 -->

# Compilando a partir do código-fonte

> **Tradução de 2026-12-18.** Esta página pode estar desatualizada: a [página em inglês](../Building.md) é a referência mais precisa e atual. <!-- i18n-notice -->

A maioria dos jogadores não precisa disto: o [launcher](Launcher.md) compila tudo
a partir de uma release. Esta página é para desenvolvimento: o recompilador, o runtime e
os jogos compilados a partir de um checkout.

## Desktop (macOS, Linux, Windows) {#desktop-macos-linux-windows}

O recompilador e as ferramentas dele são Rust: instale-o antes com o [rustup](https://rustup.rs)
(stable), em qualquer sistema. O CMake roda o cargo para eles, então `cmake --build`
compila tudo como antes; `cargo build --release` na raiz do checkout compila
só os programas em Rust (em `target/`).

macOS:

```sh
brew install sdl3 ffmpeg ninja pkg-config     # unicorn too, for tools/lifttest
cmake -S . -B build -G Ninja
cmake --build build --target x2recomp
build/recompiler/x2recomp "<game dir>/game.exe" games/kof12/gen
cmake -S . -B build && cmake --build build
```

Linux (Ubuntu 24.04; outras distribuições precisam dos mesmos pacotes): veja o
job `linux` em [`.github/workflows/ci.yml`](../../.github/workflows/ci.yml) para
a lista de pacotes. O SDL3 é compilado a partir da release fixada quando o
sistema não tem nenhum.

Windows: o ambiente CLANG64 do MSYS2 com os pacotes listados no
job `windows` do mesmo arquivo, e a toolchain MSVC do rustup (o CMake encontra o
`cargo` em `%USERPROFILE%\.cargo\bin`). O port para Windows compila no CI, mas ainda não rodou
nenhum jogo.

Os jogos são recompilados em `games/<id>/gen`: `kof12`, `kof13`, `kof13cl` (XIII
Climax), `kof98um`, `kofmira`, `ssf4ae`, `bbcs`, `bbct` (BlazBlue Continuum
Shift / Calamity Trigger). O KOF '98 UM começa pelo `launcher.exe`: passe esse
arquivo ao x2recomp; o runtime encontra qualquer um dos dois nomes. O código gerado nunca
vai para o git (é o código do jogo).

A build gera `build/x2-<game>` para cada `games/<game>/gen`, o core do RetroArch
`build/typex2_libretro.dylib` / `.so` (`-DX2_LIBRETRO=OFF` /
`-DX2_STANDALONE=OFF` para pular um deles) e `build/x2-player`, o host do
launcher (`x2-player <game dir> --game-lib <library>`). `-DX2_GAMES_DIR=<folder>`
pega o código gerado de outra pasta que não `games/`.
`-DX2_GEN_LTO=ON` compila o código gerado com ThinLTO (o padrão no
Android, onde economiza 10-30 % do tempo da thread do jogo). O link com LTO de cada jogo
usa todos os núcleos e vários GB, então os links rodam um de cada vez.

A música do Chaos Breaker é MIDI: a build dele embute uma SoundFont General MIDI
(GeneralUser GS, 32 MB), que o CMake baixa uma vez em `build/soundfont`
e confere com o SHA-256. `-DX2_SOUNDFONT_FILE=<GeneralUser-GS.sf2>`
usa uma cópia local no lugar (builds offline).

Renderizadores: Metal no macOS, Vulkan no Linux e no Windows (com OpenGL como
alternativa); `X2_RENDERER=gl` seleciona OpenGL em qualquer lugar. O core do RetroArch desenha com
Vulkan quando o driver de vídeo do RetroArch é `vulkan` (Android, Linux, Windows; ele pega as
funções Vulkan do RetroArch e não faz link com nenhuma biblioteca Vulkan, `-DX2_CORE_VULKAN=OFF` o deixa
de fora), senão com OpenGL; no macOS, só com OpenGL.

## Executando {#running}

```sh
build/x2-kof12 "<KOF XII folder>"     # -f fullscreen, -v / -vv / -vvv logs
build/tools/retro_host build/typex2_libretro.dylib "<game folder>"   # the core, without RetroArch
```

Teclas, controles e layouts de botões: [Controles](Controls.md). Switches de ambiente
para logs, capturas e experimentos: [Depuração](Debugging.md#switches).

O core do RetroArch para desktop: copie-o junto com
[`tools/libretro/typex2_libretro.info`](../../tools/libretro/typex2_libretro.info)
para a pasta de cores do RetroArch.

## Android {#android}

[Android e RetroArch](Android-and-RetroArch.md#building): o NDK e as build-tools do SDK,
sem Gradle; um APK para todos os jogos, mais o core do RetroArch.

## Ferramentas (`tools/`) {#tools-tools}

- `arc`: descompacta o `gamediskimg.arc`.
- `kofarc`: lista e extrai o `media.kof` do KOF XIII, descriptografando as entradas TXAC
  com a chave `TypeXmulti/txac` do jogo.
- `lifttest`: teste diferencial do lifter contra o Unicorn (instalado com
  pkg-config). Gere os testes a partir de um jogo, depois compile e rode:
  `build/recompiler/x2recomp <game.exe> build/lifttest/tests.c`,
  `cmake -S . -B build && cmake --build build --target lifttest`,
  `build/tools/lifttest <game.exe> [trials] [filter]`.
- `fxdump`: lista os effects D3DX compilados em um arquivo (por exemplo um `game.exe`).
- `shadertest`: traduz offline uma pasta de shaders despejados
  ([Depuração](Debugging.md#switches), `X2_SHADER_DUMP`).
- `retro_host`: um frontend libretro mínimo para testar o core;
  `--next <game folder>` (repetível) fecha e reabre o core entre jogos como
  o RetroArch faz, para testar a troca de jogos; `--reset N,M` chama Restart nesses
  frames; `--state s600,l900` salva e carrega um state; `--option K=V` /
  `--option-at N:K=V` mudam uma opção do core como o menu faz; `--touch F1-F2:x,y`
  mantém um toque (frações da imagem) entre esses frames.
- `android/` (empacotamento do APK, cross-build do FFmpeg), `es-de/` (arquivos de sistema
  do ES-DE), `libretro/` (o arquivo info do core), `version.sh`, `lint.sh`.

O launcher: [Launcher → Desenvolvimento](Launcher.md#developing). Um app no estilo de release
com o seu kit: `launcher/scripts/stage-kit.sh && cd launcher && npx tauri build --config src-tauri/tauri.release.conf.json`.

## Contribuindo {#contributing}

Contribuições são bem-vindas: o [Contribuindo](Contributing.md) explica como enviar uma, o que um pull request precisa ter antes de ser aberto e por que isso é melhor do que manter um fork.

Agentes e humanos: leiam o [`CLAUDE.md`](../../CLAUDE.md) (também `AGENTS.md`) para as
regras do projeto. O estilo é o `.clang-format`, só nas linhas novas e alteradas
(`tools/lint.sh format`, `tools/lint.sh fix`); as verificações que procuram bugs são o
`.clang-tidy` (`tools/lint.sh tidy` depois de configurar `build/`); os editores seguem o
`.editorconfig`. O CI compila Linux, macOS e Windows para cada tag de release (ou à mão: Actions → CI → Run workflow).

## Versões e releases {#versions-and-releases}

O `tools/version.sh` mantém uma única versão em todos os arquivos que a contêm (o CI confere
se batem). Uma release: `tools/version.sh set X.Y.Z`, uma seção datada no
[`CHANGELOG.md`](../../CHANGELOG.md), um commit, depois `git tag vX.Y.Z` e push da
tag. O [`.github/workflows/release.yml`](../../.github/workflows/release.yml) confere
a tag com a versão, compila o launcher para macOS, Linux e Windows
e publica a release com a seção do changelog como notas.
Tags `vX.Y.Z-rc.N` geram pré-releases. Depois o `tools/discord_release.sh` a publica no
canal #releases do servidor do Discord (o secret `DISCORD_RELEASES_WEBHOOK`):
o resumo, What's new (um tópico por parágrafo ou lista `**Label:**`) e Known
issues da mesma seção. `DRY_RUN=1 tools/discord_release.sh vX.Y.Z` mostra
o post; `gh workflow run discord-release.yml -f tag=vX.Y.Z` o publica de novo.
