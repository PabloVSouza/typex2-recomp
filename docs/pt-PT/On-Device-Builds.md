<!-- translated from docs/On-Device-Builds.md at 94cebc6 -->

# Proposta: compilar os jogos no dispositivo Android

> **Tradução de 2026-12-17.** Esta página pode estar desatualizada: a [página em inglês](../On-Device-Builds.md) é a referência mais exata e atual. <!-- i18n-notice -->

**Estado: em aberto, por decidir.** Isto é uma direção possível, não trabalho
planeado: temos de decidir se é um caminho que queremos seguir. As opiniões são
bem-vindas no [Discord](https://discord.gg/bEQYMsEe9A) ou nas
[issues do GitHub](https://github.com/PabloVSouza/typex2-recomp/issues).

## A ideia {#the-idea}

Hoje, um jogo chega ao Android através de um computador: o
[launcher](Launcher.md) recompila-o lá e exporta o core do RetroArch ou a app,
que é depois copiado para o dispositivo. Uma app Android autónoma faria tudo no
dispositivo: encontrar as pastas dos jogos, recompilar cada jogo, compilar o
resultado e jogá-lo, sem nenhum computador envolvido.

## O que é preciso {#what-it-takes}

- **O recompilador no Android.** O `x2recomp` (C++20 e Capstone) e as
  bibliotecas do runtime (runtime, glslang, FFmpeg) compilam para Android sem
  problemas. O runtime viria pré-compilado na app, pelo que o dispositivo só
  compila o C gerado de cada jogo e faz a ligação.
- **Um compilador de C no dispositivo.** A app traz clang e lld compilados
  para Android, cerca de 150-250 MB (parte da app, ou transferidos na primeira
  utilização). O Android não deixa uma app executar programas a partir do seu
  armazenamento gravável, por isso estes vêm como bibliotecas nativas da app
  (`lib*.so` no APK, executados a partir da pasta de bibliotecas nativas), tal
  como faz o Termux.
- **Carregar o que foi compilado.** A app carrega a biblioteca do jogo que
  compilou a partir do seu próprio armazenamento, o que o Android permite.
- **A interface.** O front end do launcher poderia provavelmente ser
  reaproveitado: o Tauri 2 corre em Android. Ler as pastas dos jogos exige
  acesso amplo ao armazenamento, que a app atual já tem.
- **RetroArch.** Um core compilado no dispositivo continua a ter de ser
  instalado à mão (Load Core → Install or Restore a Core): as pastas do
  RetroArch são privadas. A app autónoma, que carrega diretamente o que
  compila, é o destino natural.

## O risco: o tempo de compilação no dispositivo {#the-risk-build-time-on-the-device}

O C gerado de cada jogo tem 24-75 MB (KOF '98 UM e BlazBlue CT os mais
pequenos, KOF MI e SSF4 os maiores). Um Apple M3 Pro compila um jogo num ou
dois minutos. O tablet de teste (Helio G99: 2 núcleos rápidos, 6 lentos, 8 GB)
deverá ser 15-30 vezes mais lento: uma estimativa de **30-60 minutos ou mais
por jogo**. O tablet aqueceria e abrandaria, e a memória limita quantos
compiladores podem correr ao mesmo tempo. Um nível de otimização mais leve
compila mais depressa, mas o jogo corre mais devagar; isso conta num
dispositivo que mal aguenta os 60 fps.

## Custo {#cost}

Algumas semanas de trabalho, a maior parte no empacotamento do compilador e no
fluxo de compilação no dispositivo, com o tempo de compilação como risco em
aberto.

## Antes de decidir {#before-deciding}

Uma medição de um dia: compilar o clang para o tablet, compilar lá o C gerado
de um jogo e cronometrar (e medir o pico de memória) nos níveis de otimização
que usamos. Abaixo de cerca de 20-30 minutos por jogo, o resto vale a pena;
horas, e a ideia é abandonada.
