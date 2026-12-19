<!-- translated from docs/Porting-a-Game.md at 4f5b983 -->

# Portando um jogo

> **Tradução de 2026-12-18.** Esta página pode estar desatualizada: a [página em inglês](../Porting-a-Game.md) é a referência mais precisa e atual. <!-- i18n-notice -->

Aqui está o que foi preciso para portar os seis jogos suportados, passo a passo. Tenha
em mente as [regras do projeto](../../CLAUDE.md): só as linguagens do projeto (C, Rust, TypeScript, shell), nada protegido por direitos autorais no
git, e nunca escrever na pasta do jogo.

## 1. Recompilar {#1-recompile}

```sh
cmake --build build --target x2recomp
build/recompiler/x2recomp "<game dir>/game.exe" games/<id>/gen
```

- **Confira o `report.txt`.** Ele lista as instruções não suportadas. `outsb` /
  `insd` / `aas` vêm de dados lidos por engano como código e são inofensivas.
- **Não passe a saída do `x2recomp` por pipe para o `head`.** O SIGPIPE o interrompe no meio, e
  `funcs.h` e `table.c` ficam inconsistentes entre si.

## 2. Compilar {#2-build}

1. Adicione o rótulo do jogo na cadeia `if(game STREQUAL ...)` do
   `runtime/CMakeLists.txt`.
2. Configure e compile:

```sh
cmake -S . -B build && cmake --build build --target x2-<id>
```

## 3. Rodar headless e implementar os imports {#3-run-headless-and-fill-in-imports}

```sh
cd "<game dir>"
SDL_AUDIO_DRIVER=dummy X2_NOPRESENT=1 X2_SHOT=300,600 X2_SHOT_PATH=$TMPDIR/s.png \
    /path/to/build/x2-<id> . -vv
```

- **Imports faltando.** O `-vv` os lista ("unimplemented import DLL!Name").
  A primeira chamada a um deles para o jogo e indica quem chamou. Implemente-o
  na tabela correspondente em `runtime/src/hle/*.c`.
- **Novas versões de DLL.** Uma nova versão de uma DLL (`d3dx9_31.dll`, ...) é um
  alias em `hle_modules[]` (`loader.c`) e em `fake_modules[]`
  (`hle/k32_misc.c`).
- **Siga o código do jogo.** Antes de chutar um protocolo, leia o que o
  jogo faz. O disassembly do `game.exe` e o C gerado lado a lado
  respondem à maioria das perguntas.

## 4. Entradas {#4-inputs}

- **Descubra o layout dos botões.** Abra o INPUT TEST do jogo no menu de teste.
  `X2_INPUT=900:t,910:-,...` automatiza a chave de teste e os botões.
- **Se a placa de E/S nunca aparece**, veja como o jogo a abre. O BlazBlue
  CT conversa com um controlador da placa de E/S antes do JVS, e sua thread de E/S
  se suspende a cada frame.
- **Adicione um layout de controle padrão** em `padmap.c` se o painel não for no estilo KOF.
  Documente a linha `X2_PAD` para sticks de 8 botões.

## 5. Android {#5-android}

1. Adicione o jogo a `X2_GAMES` e compile o core:
   `cmake --build build-android --target typex2_libretro`. Um simples
   `cmake --build build-android` **não** recompila o core.
2. Copie o jogo para `ROMs/arcade/<Game>.x2/`.
3. Meça com `X2_PACELOG` e `X2_PROF`. Veja
   [Android e RetroArch](Android-and-RetroArch.md).

## 6. Verificação de regressão e documentação {#6-regression-check-and-docs}

- **Mudanças no recompilador.** Depois de qualquer mudança no recompilador, regenere
  o `gen/` de todos os jogos.
- **Confira os outros jogos.** Pelo menos o modo attract. Use screenshots
  idênticas pixel a pixel de uma tela determinística (título, seleção de personagens) quando uma
  mudança não deveria alterar a saída.
- **Atualize a documentação:**
  - a página do jogo e o [Status dos jogos](Game-Status.md);
  - a tabela de jogos do README, e [Depuração](Debugging.md#switches) para novos switches;
  - `CLAUDE.md` (tabela de jogos).
- **Faça commit e push.**
