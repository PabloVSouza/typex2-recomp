<!-- translated from docs/Known-Issues.md at 79c41eb -->

# Problemas conhecidos

> **Tradução de 2026-12-21.** Esta página pode estar desatualizada: a [página em inglês](../Known-Issues.md) é a referência mais exata e atual. <!-- i18n-notice -->

O que ainda não funciona, ou funciona com uma ressalva, na versão atual. A
página de cada jogo tem os pormenores; os problemas corrigidos saem desta
lista. Encontrou algo que não está aqui? Reporte-o nas
[issues do GitHub](https://github.com/PabloVSouza/typex2-recomp/issues) ou no
[Discord](https://discord.gg/bEQYMsEe9A).

## Em todo o lado {#everywhere}

- **Linux e Windows:** jogar nestes sistemas está muito pouco testado: o
  desenvolvimento é feito num Mac. No Windows, há um relato de um jogador de
  que o BlazBlue: Calamity Trigger funciona
  ([#6](https://github.com/PabloVSouza/typex2-recomp/issues/6)); os outros
  jogos, e o Linux, não estão testados. Relatos são bem-vindos, quer funcione
  quer não.
- **Os estados guardados** só carregam no ecrã em que foram guardados, e só
  até o jogo ser fechado; nunca durante vídeos. Sem rewind nem run-ahead
  ([pormenores](Save-States.md)).
- **RetroArch, ao trocar de jogo:** um jogo fechado deixa 1-3 MB para trás
  até o RetroArch ser encerrado.

## Jogos {#games}

- **BlazBlue: Calamity Trigger:** em dispositivos Android mais lentos, o
  início do combate faz uma pausa de 0.3-0.6 s enquanto o jogo o carrega,
  sobretudo trabalho do próprio jogo
  ([pormenores](Game-BlazBlue-CT.md#known-issues)).
- **BlazBlue: Continuum Shift:** pausas de carregamento de até cerca de
  230 ms em dispositivos Android mais lentos, fora dos combates
  ([pormenores](Game-BlazBlue-CS.md#known-issues)).
- **The King of Fighters: Maximum Impact Regulation A:** no Android, um
  combate começa após um carregamento de ~1 s, e cada membro seguinte da
  equipa após 0.3-0.5 s (o carregamento do próprio jogo). Raramente, o efeito
  branco de defesa é desenhado como uma forma preta durante um instante;
  visto por um jogador no Windows com Vulkan e OpenGL, ainda não reproduzido
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12),
  [pormenores](Game-KOF-MI-Regulation-A.md#known-issues)).
- **Samurai Shodown: Edge of Destiny** (em curso): o Android corre-o no seu
  modo SD (640×480) para manter 60 fps; em HD (`X2_HD=1`) os combates descem
  durante as animações grandes, a menos que `X2_SCENE_SCALE=0.75` baixe a
  resolução 3D. Os vídeos piscavam no Android antes de uma correção no
  renderer; não voltou a ser visto. No modo arcade, o som dos diálogos da
  cutscene após o segundo nível corta-se até o combate começar
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12), ainda não
  reproduzido)
  ([pormenores](Game-Samurai-Shodown-EoD.md#known-issues)).
- **Super Street Fighter IV Arcade Edition:** em dispositivos Android mais
  lentos, alguns cenários ainda perdem frames nos combates: 1-7 atrasados em
  cada 120 no tablet de testes. Vêm de frames ocasionais de 20-30 ms; a
  thread do jogo tem em média 12-13.5 ms e a GPU 10-12.5 ms. Com OpenGL
  (dispositivos sem Vulkan 1.3) alguns cenários correm a 50-55 fps. Ao testar o novo compilador de shaders do Vulkan, uma execução automática do modo attract no tablet de testes bloqueou durante um carregamento e outra abrandou; outras execuções da mesma build correram bem. A causa está a ser investigada (pode não ser o compilador): se lhe acontecer, um relatório ajuda. Sem jogo
  em rede; a faixa de áudio em inglês do vídeo de abertura não está nos
  ficheiros do jogo
  ([pormenores](Game-SSF4-AE.md#known-issues)).
- **RetroArch no Android, dois botões ao mesmo tempo** (o Focus Attack e os
  agarrões do SSF4): defina *Settings → Input → Input Block Timeout* para
  2 ms, ou o segundo botão chega um ou dois frames atrasado
  ([pormenores](Android-and-RetroArch.md#the-retroarch-core)).
