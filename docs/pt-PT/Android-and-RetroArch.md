<!-- translated from docs/Android-and-RetroArch.md at 94cebc6 -->

# Android e RetroArch

> **Tradução de 2026-12-17.** Esta página pode estar desatualizada: a [página em inglês](../Android-and-RetroArch.md) é a referência mais exata e atual. <!-- i18n-notice -->

## Compilar {#building}

O runtime precisa do NDK; a app (o launcher, compilado com Tauri) precisa
também do SDK, de um JDK e do target `aarch64-linux-android` do Rust.

```sh
git clone -b release-3.4.20 --depth 1 https://github.com/libsdl-org/SDL.git third_party/SDL
git clone -b n7.1.1 --depth 1 https://git.ffmpeg.org/ffmpeg.git third_party/ffmpeg   # movies (optional)
tools/android/build_ffmpeg.sh third_party/ffmpeg third_party/ffmpeg-android
cmake -S . -B build-android -G Ninja -DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK/build/cmake/android.toolchain.cmake \
      -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-33
cmake --build build-android --target x2app packs typex2_libretro
# the app: its game side comes from build-android/app (X2_APP_NATIVE to use another folder)
cd launcher && ANDROID_HOME=... NDK_HOME=$ANDROID_NDK npx tauri android build --apk --target aarch64 [--debug]
```

- **Targets.**
  - `x2app`: o lado de jogo da app, sem jogos: `libmain.so`, `libSDL3.so`
    e a activity Java do SDL, em `build-android/app`.
  - `packs`: um pacote por jogo, `build-android/packs/x2-<size>-<entry>.so`.
  - `typex2_libretro`: o core. Indique-o pelo nome: o target predefinido não o
    recompila. A build guarda também um `typex2_libretro_android.so.sym` sem
    strip para o profiler.
- **O projeto Android** é `launcher/src-tauri/gen/android`. O Tauri reescreve
  o seu `app/build.gradle.kts` em cada build, por isso as definições Gradle
  da própria app ficam no `build.gradle.kts` da raiz.
- **As builds de depuração** são `com.typex2.recomp.dev`, instaladas ao lado
  da app de release. As builds de release são assinadas quando
  `X2_KEYSTORE` e `X2_KEYSTORE_PASSWORD` estão definidos (CI).

## Jogos no dispositivo {#games-on-the-device}

- **Pastas.** Cada jogo fica numa pasta própria chamada `<Game>.x2`, por
  exemplo `ROMs/arcade/The King of Fighters XIII.x2/game.exe`.
- **`x2.env`.** Um ficheiro na pasta do jogo com linhas `KEY=VALUE`. Estas
  definem switches `X2_*`, como um esquema de comando ou `X2_FPS=1`. A app
  escreve-o a partir das definições de cada jogo.
- **Os registos** vão para o logcat com a tag `x2`.

## A app {#the-app}

**Type X2** (`com.typex2.recomp`) é o launcher, compilado para Android. Não
contém código de jogos: o código de cada jogo vem num **pacote de jogo**,
compilado num computador.

<table>
  <tr>
    <td><img src="../images/android-library.jpg" width="400" alt="A biblioteca da app Android"></td>
    <td><img src="../images/android-game.jpg" width="400" alt="A página de um jogo na app Android"></td>
  </tr>
  <tr>
    <td><img src="../images/android-settings.jpg" width="400" alt="Definições de ecrã: contador de FPS, escala de renderização, comando tátil e botões táteis"></td>
    <td><img src="../images/android-controls.jpg" width="400" alt="Definições dos controlos: uma predefinição de esquema e a atribuição de cada botão"></td>
  </tr>
</table>

1. **Instale a app** a partir da página de versões (`typex2-android.apk`). No
   primeiro arranque, permita o "Acesso a todos os ficheiros": a app lê a
   pasta ROMs e escreve o `x2.env` de cada jogo. Se vem de uma app Type X2
   anterior à 0.2.0, desinstale-a primeiro: a nova app é assinada com a chave
   de release, e o Android não a instala por cima da antiga (as gravações e
   as definições ficam nas pastas dos jogos).
2. **Crie os pacotes** num computador: no launcher, Exportar → **Pacotes de
   jogo para a app Android**, com os jogos que possui.
3. **Envie-os:** Exportar → Últimas exportações → **Enviar para o
   dispositivo**, com o dispositivo ligado (depuração USB ativada). Ou copie
   os ficheiros `x2-*.so` para `TypeX2/packs` no armazenamento interno do
   dispositivo.
4. **Abra a app.** Instala os pacotes, encontra os jogos na pasta ROMs do
   ES-DE (`ROMs/arcade`, ou a definição de diretório de ROMs do próprio
   ES-DE) e lista-os. Os jogos que ainda não consegue jogar também aparecem,
   como *Ainda não suportado*.

- **A página de um jogo:** Jogar, o contador de FPS, a escala de
  renderização, o comando tátil no ecrã (automático, sempre, nunca), o
  esquema do comando e switches `X2_*` adicionais. As definições vão para o
  `x2.env` do jogo.
- **A partir do ES-DE** um jogo arranca de imediato, com as mesmas
  definições: o ES-DE inicia a activity de jogo da app (`es_find_rules.xml`).
- **Como um jogo corre:** num processo próprio, na activity do SDL. O
  `libmain` identifica o jogo pelo seu executável e carrega o seu pacote a
  partir do armazenamento privado da app, o único sítio além do APK de onde o
  Android carrega código.
- **Atualizar um jogo** após uma correção no runtime significa enviar um novo
  pacote, não reinstalar a app.

## O core do RetroArch {#the-retroarch-core}

1. Copie `typex2_libretro_android.so` para `RetroArch/downloads/` no
   armazenamento partilhado, ou deixe o launcher fazê-lo: Exportar → Últimas
   exportações → **Enviar para o dispositivo**, com o dispositivo ligado
   (depuração USB ativada).
2. No RetroArch: *Load Core → Install or Restore a Core*, e escolha o
   ficheiro. O Android só carrega cores a partir da pasta de dados do próprio
   RetroArch.

Definições e limites:
- **As definições** estão em *Quick Menu → Core Options*, com o que a app
  oferece na página de um jogo: renderer, escala de renderização, contador de
  FPS, esquema de botões (a predefinição do jogo ou o arcade stick de 8
  botões), comando tátil no ecrã, botões táteis (a disposição do projeto, Neo
  Geo ou personalizada, botão a botão) e detalhe do registo. Cada jogo
  guarda as suas: o core grava cada alteração em `<saves>/typex2/<game>.opt`
  e carrega-a quando o jogo arranca (as predefinições para um jogo nunca
  alterado), por isso não é preciso o "Save Game Options" do RetroArch. O
  core não lê as definições da app: no `x2.env`, só os switches de depuração
  continuam a aplicar-se. O renderer, a escala de renderização e o detalhe do
  registo têm efeito no arranque seguinte; o resto de imediato. Requer o
  RetroArch 1.15 ou posterior (as versões mais antigas guardam uma única
  definição para todos os jogos).
- **Comando tátil.** O core desenha o mesmo comando tátil da app, até às
  margens do ecrã. Desligue o overlay do próprio RetroArch (*Settings →
  On-Screen Display → On-Screen Overlay*) para o usar. Em *Automático*
  aparece quando se toca no ecrã e esconde-se quando se prime um botão do
  comando.
- **Vídeo.** O core e a app renderizam com Vulkan 1.3 (a maioria dos
  dispositivos a partir de 2022, com Android 13 ou posterior). O RetroArch
  muda sozinho para o seu driver `vulkan` enquanto "Allow driver switching"
  (Settings → Drivers) estiver ligado, a predefinição. Os dispositivos mais
  antigos usam OpenGL ES: a app muda sozinha quando falta o Vulkan 1.3; no
  RetroArch, defina o driver de vídeo como `gl` e a opção do core Renderer
  como OpenGL. Os dois renderers desenham o mesmo; o OpenGL ES é normalmente
  mais lento na mesma GPU.
- **Relógio.** O ciclo de frames do RetroArch dá o ritmo ao jogo, por isso a
  pausa, o avanço rápido e a câmara lenta funcionam.
- **Os estados guardados** funcionam dentro de uma execução do jogo, no ecrã
  em que foram guardados ([Estados guardados](Save-States.md)). Sem rewind
  nem run-ahead. O Reset (Quick Menu → Restart) reinicia o jogo, com Vulkan e
  com OpenGL.
- **Trocar de jogo.** Feche um jogo (Quick Menu → Close Content) e carregue
  outro, sem precisar de reiniciar. Um jogo fechado devolve quase toda a sua
  memória; 1-3 MB ficam até o RetroArch ser encerrado. Iniciado a partir do
  ES-DE, o RetroArch encerra quando o jogo fecha (como faz com Settings →
  User Interface → "Quit on Close Content").
- **Latência.** Um frame em curso: o jogo calcula o frame N+1 enquanto o
  RetroArch mostra o frame N, como no driver da máquina. `X2_PIPELINE=0`
  corre em lockstep (um frame a menos de latência, perde frames quando o
  trabalho de um frame excede 16.7 ms).
- **Remaps.** Os remaps do RetroArch funcionam como no FinalBurn Neo: copie
  `remaps/FinalBurn Neo/FinalBurn Neo.rmp` para `remaps/Type X2/Type X2.rmp`
  (com `input_libretro_device_p1/p2 = "1"`) para partilhar um esquema. Os
  esquemas de botões por jogo: [Controlos](Controls.md).
- **Dois botões ao mesmo tempo** (Focus Attack, agarrões, AB / CD do KOF). O
  Android entrega a uma app um evento de comando de cada vez, e com o
  *Settings → Input → Input Block Timeout* predefinido do RetroArch a 0, um
  segundo botão premido no mesmo instante chega ao core um ou dois frames
  depois: o SSF4 vê então MP e MK como dois toques separados. Defina-o para
  2 ms (`input_block_timeout = "2"` no `retroarch.cfg`). A aplicação autónoma
  lê os dois em conjunto sem isso.

## ES-DE {#es-de}

1. Copie o bloco `<system>` de `tools/es-de/android/es_systems.xml` para
   `ES-DE/custom_systems/es_systems.xml`.
2. Copie `es_find_rules.xml` para `ES-DE/custom_systems/`.
3. Em cada jogo Type X2, defina "Alternative emulator".

O bloco substitui o sistema Arcade incorporado. Mantém os comandos do MAME /
FBNeo e acrescenta "Type X2 recomp (Standalone)" e "Type X2 (RetroArch)". O
MAME continua a ser a predefinição, e é por isso que o passo 3 é necessário.

## Trabalho de desempenho em GPUs tile-based (Mali) {#performance-work-on-tile-based-gpus-mali}

Cada alteração foi medida no tablet de testes, um Samsung Galaxy Tab A11
(8 GB / 128 GB, Mali-G57 MC2; consulte os
[dispositivos de teste](Hardware.md#test-devices)), com `X2_AB`, que corre as
duas variantes na mesma sessão porque os jogos escolhem cenários ao acaso.

| Alteração | Efeito |
|---|---|
| Um frame em curso (core) | O maior ganho: os frames atrasados em cenas pesadas passaram de 37-59 em 60 para 7-9. |
| Alpha test só nas variantes de shaders que precisam dele | Mantém o early-Z: combates do SSF4 15.0 → 11.6 ms de GPU por frame. |
| Pixel shaders em fp16 | 2.5-4 % nos combates, ~10 % em cenas leves. |
| RGB565 para DXT1 opaco sem S3TC | Metade do tamanho de envio e da memória. |
| Respeitar o `SetThreadPriority` | As threads do guest HIGHEST / TIME_CRITICAL correm nos núcleos grandes. |
| Envios de texturas adiados para lá de um orçamento por frame | Menos pausas de carregamento. |
| BGRA8 enviado sem troca, reordenado ao ser amostrado; `UpdateTexture` a partir da origem | A pior pausa do BlazBlue ~430 → ~230 ms. |
| Nativas para rotinas críticas (zlib, RLE de sprites, preenchimentos) | Carregamentos mais curtos. |
| ThinLTO para o código gerado (`X2_GEN_LTO`, ligado para Android) | As funções do guest fazem inline entre os ficheiros gerados. Thread do jogo do Climax em cenários pesados: 15.3-17.5 → 10.8-13.2 ms por frame; SSF4 cerca de 1.5 ms a menos. |
| Cache por local de chamada para chamadas indiretas (`X2_ICALL`); importações despachadas antes da tabela de código | Elimina a consulta à tabela de 27 MB das chamadas virtuais e de cerca de um milhão de chamadas a importações por segundo (Climax): `x2_lookup` 4.2 % da thread do jogo → desaparece. |

### Medir {#measuring}

| Switch | Mostra |
|---|---|
| `X2_PACELOG=1` | A cada 2 s: intervalos do retro_run, o frame do guest mais lento ("guest work max"), o replay mais lento. |
| `X2_PROF=1` `X2_PROF_OUT=<file>` | Um perfil por amostragem por segundo e por thread. Simbolize os offsets com o ficheiro `.sym`. |
| `X2_PROF_SLOW=<ms>` | Com `X2_PROF`: o que a thread do jogo fez em cada frame mais lento do que `<ms>`. |
| `X2_GPUTIME=1` / `=2` | Tempo de GPU por frame / por pass. |
| `X2_CSPROF=1` | Contenção de locks. |

Meça apenas com o tablet acordado e desbloqueado: abranda enquanto está
bloqueado ou em repouso. Verifique com `dumpsys window | grep isKeyguardShowing`.
