<!-- translated from docs/On-Device-Builds.md at 94cebc6 -->

# Proposta: compilar os jogos no próprio dispositivo Android

> **Tradução de 2026-12-17.** Esta página pode estar desatualizada: a [página em inglês](../On-Device-Builds.md) é a referência mais precisa e atual. <!-- i18n-notice -->

**Status: em aberto, a decidir.** Esta é uma direção possível, não um trabalho
planejado: precisamos decidir se é um caminho que queremos seguir. Opiniões são
bem-vindas no [Discord](https://discord.gg/bEQYMsEe9A) ou nas
[issues do GitHub](https://github.com/PabloVSouza/typex2-recomp/issues).

## A ideia {#the-idea}

Hoje um jogo chega ao Android passando por um computador: o [launcher](Launcher.md)
o recompila lá e exporta o core do RetroArch ou o app, que depois é
copiado para o dispositivo. Um app Android autossuficiente faria tudo no
próprio dispositivo: encontrar as pastas dos jogos, recompilar cada jogo, compilar o resultado e
jogá-lo, sem nenhum computador envolvido.

## O que é preciso {#what-it-takes}

- **O recompilador no Android.** O `x2recomp` (C++20 e Capstone) e as
  bibliotecas do runtime (runtime, glslang, FFmpeg) fazem cross-compile para Android
  sem problemas. O runtime viria pré-compilado no app, então o dispositivo
  só compila o C gerado de cada jogo e faz o link.
- **Um compilador C no dispositivo.** O app leva clang e lld compilados para
  Android, cerca de 150-250 MB (parte do app, ou baixados no primeiro uso).
  O Android não deixa um app executar programas a partir do seu armazenamento gravável, então eles
  vêm como bibliotecas nativas do app (`lib*.so` no APK, executadas a partir da
  pasta de bibliotecas nativas), como faz o Termux.
- **Carregar o que foi compilado.** O app carrega a biblioteca do jogo que compilou a partir
  do seu próprio armazenamento, o que o Android permite.
- **A interface.** O front end do launcher provavelmente poderia ser reaproveitado:
  o Tauri 2 roda no Android. Ler as pastas dos jogos exige acesso amplo ao
  armazenamento, como o app atual já tem.
- **RetroArch.** Um core compilado no dispositivo ainda precisa ser instalado à mão
  (Load Core → Install or Restore a Core): as pastas do RetroArch são privadas
  dele. O app standalone, que carrega diretamente o que compila, é o alvo
  natural.

## O risco: tempo de compilação no dispositivo {#the-risk-build-time-on-the-device}

O C gerado de cada jogo tem 24-75 MB (KOF '98 UM e BlazBlue CT os
menores, KOF MI e SSF4 os maiores). Um Apple M3 Pro compila um jogo em um
ou dois minutos. O tablet de teste (Helio G99: 2 núcleos rápidos, 6 lentos, 8 GB)
deve ser 15-30 vezes mais lento: uma estimativa de **30-60 minutos ou mais por
jogo**. O tablet esquentaria e ficaria mais lento, e a memória limita quantos
compiladores podem rodar ao mesmo tempo. Um nível de otimização mais leve compila mais rápido, mas
o jogo roda mais devagar; isso importa num dispositivo que mal consegue manter 60 fps.

## Custo {#cost}

Algumas semanas de trabalho, a maior parte no empacotamento do compilador e no
fluxo de compilação no dispositivo, com o tempo de compilação como o risco em aberto.

## Antes de decidir {#before-deciding}

Uma medição de um dia: compilar o clang para o tablet, compilar ali o C gerado de um jogo
e cronometrar (e medir o pico de memória) nos níveis de otimização
que usamos. Abaixo de uns 20-30 minutos por jogo, o resto vale a pena;
se levar horas, a ideia é abandonada.
