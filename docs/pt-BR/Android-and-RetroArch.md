<!-- translated from docs/Android-and-RetroArch.md at 0b52e36 -->

# Android e RetroArch

> **Tradução de 2026-12-17.** Esta página pode estar desatualizada: a [página em inglês](../Android-and-RetroArch.md) é a referência mais precisa e atual. <!-- i18n-notice -->

## Compilação {#building}

O runtime precisa do NDK; o app (o launcher, feito com Tauri) também precisa
do SDK, de um JDK e do target `aarch64-linux-android` do Rust.

```sh
git clone -b release-3.4.20 --depth 1 https://github.com/libsdl-org/SDL.git third_party/SDL
git clone -b n7.1.1 --depth 1 https://git.ffmpeg.org/ffmpeg.git third_party/ffmpeg   # vídeos (opcional)
tools/android/build_ffmpeg.sh third_party/ffmpeg third_party/ffmpeg-android
cmake -S . -B build-android -G Ninja -DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK/build/cmake/android.toolchain.cmake \
      -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-33
cmake --build build-android --target x2app packs typex2_libretro
# o app: a parte de jogo vem de build-android/app (X2_APP_NATIVE para usar outra pasta)
cd launcher && ANDROID_HOME=... NDK_HOME=$ANDROID_NDK npx tauri android build --apk --target aarch64 [--debug]
```

- **Targets do CMake.**
  - `x2app`: a parte de jogo do app, sem jogos: `libmain.so`, `libSDL3.so`
    e a activity Java do SDL, em `build-android/app`.
  - `packs`: um pacote de jogo por jogo, `build-android/packs/x2-<size>-<entry>.so`.
  - `typex2_libretro`: o core. É preciso nomeá-lo: o target padrão não o
    recompila. A compilação também guarda um `typex2_libretro_android.so.sym`
    sem strip para o profiler.
- **O projeto Android** é `launcher/src-tauri/gen/android`. O Tauri reescreve
  o `app/build.gradle.kts` dele a cada compilação, então as configurações de
  Gradle próprias do app ficam no `build.gradle.kts` da raiz.
- **Builds de debug** são `com.typex2.recomp.dev`, instalados ao lado do app
  de release. Builds de release são assinados quando `X2_KEYSTORE` e
  `X2_KEYSTORE_PASSWORD` estão definidos (CI).

## Jogos no dispositivo {#games-on-the-device}

- **Pastas.** Cada jogo fica na sua própria pasta, chamada `<Jogo>.x2`, por
  exemplo `ROMs/arcade/The King of Fighters XIII.x2/game.exe`.
- **`x2.env`.** Um arquivo na pasta do jogo com linhas `CHAVE=VALOR`. Elas
  definem chaves `X2_*`, como um layout de controle ou `X2_FPS=1`. O app
  escreve esse arquivo a partir das configurações de cada jogo.
- **Logs** vão para o logcat com a tag `x2`.

## O app {#the-app}

**Type X2** (`com.typex2.recomp`) é o launcher, compilado para Android. Ele
não traz código de nenhum jogo: o código de cada jogo vem como um **pacote de
jogo**, gerado em um computador.

<table>
  <tr>
    <td><img src="../images/android-library.jpg" width="400" alt="A biblioteca do app Android"></td>
    <td><img src="../images/android-game.jpg" width="400" alt="A página de um jogo no app Android"></td>
  </tr>
  <tr>
    <td><img src="../images/android-settings.jpg" width="400" alt="Configurações de tela: contador de FPS, escala de renderização, controle e botões na tela"></td>
    <td><img src="../images/android-controls.jpg" width="400" alt="Configurações de controle: um layout pronto e a função de cada botão"></td>
  </tr>
</table>

1. **Instale o app** pela página de releases (`typex2-android.apk`). Na
   primeira abertura, permita o "Acesso a todos os arquivos": o app lê a
   pasta de ROMs e escreve o `x2.env` de cada jogo. Se você tem um app
   Type X2 anterior à 0.2.0, desinstale-o antes: o app novo é assinado com a
   chave de release, e o Android não o instala por cima do antigo (saves e
   configurações ficam nas pastas dos jogos).
2. **Gere os pacotes** em um computador: no launcher, Exportar → **Pacotes de
   jogo para o app Android**, com os jogos que você tem.
3. **Envie-os:** Exportar → Últimas exportações → **Enviar ao dispositivo**,
   com o dispositivo conectado (depuração USB ativada). Ou copie você mesmo os
   arquivos `x2-*.so` para `TypeX2/packs` no armazenamento interno do
   dispositivo.
4. **Abra o app.** Ele instala os pacotes, encontra os jogos na pasta de ROMs
   do ES-DE (`ROMs/arcade`, ou a pasta de ROMs configurada no próprio ES-DE)
   e os lista. Jogos que ele ainda não roda também aparecem, como *Ainda não
   suportado*.

- **A página de um jogo:** Jogar, o contador de FPS, a escala de
  renderização, o controle na tela (automático, sempre, nunca), o layout do
  controle e chaves `X2_*` extras. As configurações vão para o `x2.env` do
  jogo.
- **Pelo ES-DE** o jogo abre direto, com as mesmas configurações: o ES-DE
  inicia a activity de jogo do app (`es_find_rules.xml`).
- **Como um jogo roda:** no seu próprio processo, na activity do SDL. O
  `libmain` identifica o jogo pelo executável e carrega o pacote dele do
  armazenamento privado do app, o único lugar além do APK de onde o Android
  carrega código.
- **Atualizar um jogo** depois de uma correção no runtime é enviar um pacote
  novo, sem reinstalar o app.

## O core do RetroArch {#the-retroarch-core}

1. Copie `typex2_libretro_android.so` para `RetroArch/downloads/` no
   armazenamento compartilhado, ou deixe o launcher fazer isso: Exportar →
   Últimas exportações → **Enviar ao dispositivo**, com o dispositivo
   conectado (depuração USB ativada).
2. No RetroArch: *Carregar núcleo → Instalar ou restaurar um núcleo*, e
   escolha o arquivo. O Android só carrega cores da pasta de dados do próprio
   RetroArch.

Configurações e limites:
- **Configurações** ficam em *Menu rápido → Opções do núcleo*, com o que o
  app oferece na página de um jogo: renderizador, escala de renderização,
  contador de FPS, layout dos botões (o padrão do jogo ou o arcade stick de 8
  botões), controle na tela, botões na tela (o layout deste projeto, Neo Geo
  ou personalizado, botão por botão) e nível de detalhe do log. Cada jogo
  guarda as suas: o core salva cada mudança em `<saves>/typex2/<jogo>.opt` e
  a carrega quando o jogo começa (os padrões para um jogo nunca alterado),
  então não é preciso usar "Salvar opções do jogo" do RetroArch. O core não lê
  as configurações do app: no `x2.env`, só as chaves de depuração continuam
  valendo. Renderizador, escala de renderização e detalhe do log valem a
  partir da próxima abertura; o resto na hora. Precisa do RetroArch 1.15 ou
  mais novo (versões anteriores guardam uma configuração só para todos os
  jogos).
- **Controle na tela.** O core desenha o mesmo controle na tela que o app,
  até as bordas da tela. Desative o overlay do próprio RetroArch
  (*Configurações → Exibição na tela → Overlay na tela*) para usá-lo. No modo
  *Automático* ele aparece quando a tela é tocada e some quando um botão do
  controle é apertado.
- **Vídeo.** O core e o app renderizam com Vulkan 1.3 (a maioria dos
  dispositivos de 2022 em diante, com Android 13 ou mais novo). O RetroArch
  troca sozinho para o driver `vulkan` enquanto "Permitir troca de driver"
  (Configurações → Drivers) estiver ativado, o padrão. Dispositivos mais
  antigos usam OpenGL ES: o app troca sozinho quando falta Vulkan 1.3; no
  RetroArch, defina o driver de vídeo como `gl` e a opção do core
  Renderizador como OpenGL. Os dois renderizadores desenham o mesmo; OpenGL ES
  costuma ser mais lento na mesma GPU.
- **Relógio.** O loop de quadros do RetroArch dita o ritmo do jogo, então
  pausa, avanço rápido e câmera lenta funcionam.
- **Save states** funcionam dentro de uma mesma execução do jogo, na tela em
  que foram salvos ([Save states](Save-States.md)). Sem rewind nem run-ahead.
  Reiniciar (Menu rápido → Reiniciar) reinicia o jogo, com Vulkan e com
  OpenGL.
- **Trocar de jogo.** Feche um jogo (Menu rápido → Fechar conteúdo) e
  carregue outro, sem reiniciar. Um jogo fechado devolve quase toda a sua
  memória; 1-3 MB ficam até o RetroArch fechar. Aberto pelo ES-DE, o
  RetroArch fecha quando o jogo fecha (como faz com Configurações → Interface
  do usuário → "Sair ao fechar o conteúdo").
- **Latência.** Um quadro em andamento: o jogo calcula o quadro N+1 enquanto
  o RetroArch mostra o quadro N, como no driver do gabinete. `X2_PIPELINE=0`
  roda em sincronia (um quadro a menos de latência, com quedas quando o
  trabalho de um quadro passa de 16,7 ms).
- **Remapeamentos.** Os remaps do RetroArch funcionam como no FinalBurn Neo:
  copie `remaps/FinalBurn Neo/FinalBurn Neo.rmp` para
  `remaps/Type X2/Type X2.rmp` (com `input_libretro_device_p1/p2 = "1"`) para
  usar um layout só. Layouts de botões por jogo: [Controles](Controls.md).
- **Dois botões ao mesmo tempo** (Focus Attack, arremessos, AB / CD do KOF).
  O Android entrega a um app um evento de controle por vez, e com o padrão do
  RetroArch de *Configurações → Entrada → Tempo limite de bloqueio de
  entrada* em 0, um segundo botão apertado no mesmo instante chega ao core um
  ou dois quadros depois: o SSF4 então vê MP e MK como dois toques
  separados. Defina-o como 2 ms (`input_block_timeout = "2"` no
  `retroarch.cfg`). O app lê os dois juntos sem isso.

## ES-DE {#es-de}

1. Copie o bloco `<system>` de `tools/es-de/android/es_systems.xml` para
   `ES-DE/custom_systems/es_systems.xml`.
2. Copie `es_find_rules.xml` para `ES-DE/custom_systems/`.
3. Em cada jogo Type X2, defina "Emulador alternativo".

O bloco substitui o sistema Arcade embutido. Ele mantém os comandos do MAME /
FBNeo e acrescenta "Type X2 recomp (Standalone)" e "Type X2 (RetroArch)". O
MAME continua sendo o padrão, por isso o passo 3 é necessário.

## Otimização para GPUs baseadas em tiles (Mali) {#performance-work-on-tile-based-gpus-mali}

Cada mudança foi medida no tablet de testes, um Samsung Galaxy Tab A11
(8 GB / 128 GB, Mali-G57 MC2; veja os
[dispositivos de teste](Hardware.md#test-devices)), com `X2_AB`, que roda as
duas variantes na mesma sessão, porque os jogos sorteiam o cenário.

| Mudança | Efeito |
|---|---|
| Um quadro em andamento (core) | O maior ganho: quadros atrasados em cenas pesadas caíram de 37-59 a cada 60 para 7-9. |
| Alpha test só nas variantes de shader que precisam | Mantém o early-Z: lutas do SSF4 de 15,0 → 11,6 ms de GPU por quadro. |
| Pixel shaders em fp16 | 2,5-4 % nas lutas, ~10 % em cenas leves. |
| RGB565 para DXT1 opaco sem S3TC | Metade do tamanho de upload e da memória. |
| `SetThreadPriority` respeitado | Threads do jogo em HIGHEST / TIME_CRITICAL rodam nos núcleos grandes. |
| Uploads de textura adiados além de um orçamento por quadro | Menos pausas de carregamento. |
| BGRA8 enviado sem troca de canais, com swizzle na amostragem; `UpdateTexture` a partir da origem | A pior pausa do BlazBlue ~430 → ~230 ms. |
| Rotinas quentes nativas (zlib, RLE de sprites, preenchimentos) | Carregamentos mais curtos. |
| ThinLTO no código gerado (`X2_GEN_LTO`, ativado no Android) | Funções do jogo são inlined entre os arquivos gerados. Thread do jogo do Climax nos cenários pesados: 15,3-17,5 → 10,8-13,2 ms por quadro; SSF4 cerca de 1,5 ms a menos. |
| Cache por chamada para chamadas indiretas (`X2_ICALL`); imports despachados antes da tabela de código | Tira a busca na tabela de 27 MB das chamadas virtuais e de cerca de um milhão de chamadas de import por segundo (Climax): `x2_lookup` 4,2 % da thread do jogo → zero. |

### Medição {#measuring}

| Chave | Mostra |
|---|---|
| `X2_PACELOG=1` | A cada 2 s: intervalos do retro_run, o quadro mais lento do jogo ("guest work max"), o replay mais lento. |
| `X2_PROF=1` `X2_PROF_OUT=<arquivo>` | Um perfil por amostragem por segundo e por thread. Simbolize os offsets com o arquivo `.sym`. |
| `X2_PROF_SLOW=<ms>` | Com `X2_PROF`: o que a thread do jogo fez em cada quadro mais lento que `<ms>`. |
| `X2_GPUTIME=1` / `=2` | Tempo de GPU por quadro / por passada. |
| `X2_CSPROF=1` | Disputa por locks. |

Meça só com o tablet acordado e desbloqueado: ele reduz o desempenho enquanto
está bloqueado ou em repouso. Confira com `dumpsys window | grep isKeyguardShowing`.
