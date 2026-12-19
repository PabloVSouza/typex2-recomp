<!-- translated from docs/Building.md at 4f5b983 -->

# Compilar a partir do código-fonte

> **Tradução de 2026-12-18.** Esta página pode estar desatualizada: a [página em inglês](../Building.md) é a referência mais exata e atual. <!-- i18n-notice -->

A maioria dos jogadores não precisa disto: o [launcher](Launcher.md) compila
tudo a partir de uma versão publicada. Esta página destina-se ao
desenvolvimento: o recompilador, o runtime e os jogos compilados a partir de um
checkout.

## Desktop (macOS, Linux, Windows) {#desktop-macos-linux-windows}

O recompilador e as suas ferramentas são Rust: instale-o primeiro com o [rustup](https://rustup.rs)
(stable), em qualquer sistema. O CMake corre o cargo para eles, por isso `cmake --build`
compila tudo como antes; `cargo build --release` na raiz do checkout compila
apenas os programas em Rust (em `target/`).

macOS:

```sh
brew install sdl3 ffmpeg ninja pkg-config     # unicorn too, for tools/lifttest
cmake -S . -B build -G Ninja
cmake --build build --target x2recomp
build/recompiler/x2recomp "<game dir>/game.exe" games/kof12/gen
cmake -S . -B build && cmake --build build
```

Linux (Ubuntu 24.04; as outras distribuições precisam dos mesmos pacotes): a
lista de pacotes está no job `linux` de
[`.github/workflows/ci.yml`](../../.github/workflows/ci.yml). O SDL3 é compilado
a partir da versão fixada quando o sistema não o tem.

Windows: o ambiente CLANG64 do MSYS2 com os pacotes indicados no job `windows`
do mesmo ficheiro, e a toolchain MSVC do rustup (o CMake encontra o `cargo` em
`%USERPROFILE%\.cargo\bin`). A versão para Windows compila no CI, mas ainda não executou
nenhum jogo.

Os jogos são recompilados para `games/<id>/gen`: `kof12`, `kof13`, `kof13cl`
(XIII Climax), `kof98um`, `kofmira`, `ssf4ae`, `bbcs`, `bbct` (BlazBlue
Continuum Shift / Calamity Trigger). O KOF '98 UM arranca a partir de
`launcher.exe`: passe esse ficheiro ao x2recomp; o runtime encontra qualquer um
dos nomes. O código gerado nunca é incluído no repositório (é o código do jogo).

A compilação produz `build/x2-<game>` para cada `games/<game>/gen`, o core do
RetroArch `build/typex2_libretro.dylib` / `.so` (`-DX2_LIBRETRO=OFF` /
`-DX2_STANDALONE=OFF` para omitir um deles) e `build/x2-player`, o anfitrião do
launcher (`x2-player <game dir> --game-lib <library>`).
`-DX2_GAMES_DIR=<folder>` vai buscar o código gerado a uma pasta que não
`games/`. `-DX2_GEN_LTO=ON` compila o código gerado com ThinLTO (a predefinição
no Android, onde poupa 10-30 % do tempo da thread do jogo). A ligação LTO de
cada jogo ocupa todos os núcleos e vários GB, por isso as ligações correm uma
de cada vez.

A música de Chaos Breaker é MIDI: a sua compilação incorpora uma SoundFont
General MIDI (GeneralUser GS, 32 MB), que o CMake transfere uma única vez para
`build/soundfont` e verifica com o seu SHA-256.
`-DX2_SOUNDFONT_FILE=<GeneralUser-GS.sf2>` usa antes uma cópia local
(compilações sem rede).

Renderers: Metal no macOS, Vulkan no Linux e no Windows (com OpenGL como
alternativa); `X2_RENDERER=gl` seleciona o OpenGL em qualquer sistema. O core do
RetroArch desenha com Vulkan quando o driver de vídeo do RetroArch é `vulkan`
(Android, Linux, Windows; obtém as funções Vulkan do próprio RetroArch e não se
liga a nenhuma biblioteca Vulkan, `-DX2_CORE_VULKAN=OFF` deixa-o de fora); caso
contrário, com OpenGL; no macOS, apenas com OpenGL.

## Executar {#running}

```sh
build/x2-kof12 "<KOF XII folder>"     # -f fullscreen, -v / -vv / -vvv logs
build/tools/retro_host build/typex2_libretro.dylib "<game folder>"   # the core, without RetroArch
```

Teclas, comandos e esquemas de botões: [Controlos](Controls.md). Variáveis de
ambiente para registos, capturas e experiências:
[Depuração](Debugging.md#switches).

O core do RetroArch para desktop: copie-o, juntamente com
[`tools/libretro/typex2_libretro.info`](../../tools/libretro/typex2_libretro.info),
para a pasta de cores do RetroArch.

## Android {#android}

[Android e RetroArch](Android-and-RetroArch.md#building): as build-tools do NDK
e do SDK, sem Gradle; um APK para todos os jogos, mais o core do RetroArch.

## Ferramentas (`tools/`) {#tools-tools}

- `arc`: desempacota `gamediskimg.arc`.
- `kofarc`: lista e extrai o `media.kof` do KOF XIII, desencriptando as
  entradas TXAC com a chave `TypeXmulti/txac` do jogo.
- `lifttest`: teste diferencial do lifter face ao Unicorn (instalado com
  pkg-config). Gere os testes a partir de um jogo e depois compile-o e execute-o:
  `build/recompiler/x2recomp <game.exe> build/lifttest/tests.c`,
  `cmake -S . -B build && cmake --build build --target lifttest`,
  `build/tools/lifttest <game.exe> [trials] [filter]`.
- `fxdump`: lista os efeitos D3DX compilados num ficheiro (por exemplo, um
  `game.exe`).
- `shadertest`: traduz offline uma pasta de shaders extraídos
  ([Depuração](Debugging.md#switches), `X2_SHADER_DUMP`).
- `retro_host`: um frontend libretro mínimo para testar o core;
  `--next <game folder>` (repetível) fecha e volta a abrir o core entre jogos,
  como faz o RetroArch, para testar a troca de jogo; `--reset N,M` chama
  Restart nesses frames; `--state s600,l900` grava e carrega um estado;
  `--option K=V` / `--option-at N:K=V` alteram uma opção do core como faz o
  menu; `--touch F1-F2:x,y` mantém um toque (frações da imagem) entre esses
  frames.
- `android/` (empacotamento do APK, compilação cruzada do FFmpeg), `es-de/`
  (ficheiros de sistema do ES-DE), `libretro/` (o ficheiro info do core),
  `version.sh`, `lint.sh`.

O launcher: [Launcher → Desenvolvimento](Launcher.md#developing). Uma app ao
estilo de uma versão publicada, com o seu kit:
`launcher/scripts/stage-kit.sh && cd launcher && npx tauri build --config src-tauri/tauri.release.conf.json`.

## Contribuir {#contributing}

Contribuições são bem-vindas: o [Contribuir](Contributing.md) explica como enviar uma, o que um pull request tem de cumprir antes de ser aberto e porque é melhor do que manter um fork.

Agentes e pessoas: leiam [`CLAUDE.md`](../../CLAUDE.md) (também `AGENTS.md`)
para conhecer as regras do projeto. O estilo é o `.clang-format`, aplicado
apenas às linhas novas e alteradas (`tools/lint.sh format`,
`tools/lint.sh fix`); as verificações que procuram bugs são o `.clang-tidy`
(`tools/lint.sh tidy` depois de configurar `build/`); os editores seguem o
`.editorconfig`. O CI compila Linux, macOS e Windows para cada tag de versão (ou
manualmente: Actions → CI → Run workflow).

## Versões e lançamentos {#versions-and-releases}

`tools/version.sh` mantém uma única versão em todos os ficheiros que a contêm
(o CI verifica que coincidem). Um lançamento: `tools/version.sh set X.Y.Z`, uma
secção datada em [`CHANGELOG.md`](../../CHANGELOG.md), um commit, depois
`git tag vX.Y.Z` e o push da tag.
[`.github/workflows/release.yml`](../../.github/workflows/release.yml) compara
a tag com a versão, compila o launcher para macOS, Linux e Windows e publica a
versão com a secção do changelog como notas. As tags `vX.Y.Z-rc.N` criam
pré-lançamentos. Depois, `tools/discord_release.sh` publica-a no canal
#releases do servidor Discord (o secret `DISCORD_RELEASES_WEBHOOK`): o resumo,
as novidades (um ponto por cada parágrafo ou lista `**Label:**`) e os problemas
conhecidos da mesma secção. `DRY_RUN=1 tools/discord_release.sh vX.Y.Z` mostra
a publicação; `gh workflow run discord-release.yml -f tag=vX.Y.Z` volta a
publicá-la.
