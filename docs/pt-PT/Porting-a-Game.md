<!-- translated from docs/Porting-a-Game.md at 4f5b983 -->

# Portar um jogo

> **Tradução de 2026-12-18.** Esta página pode estar desatualizada: a [página em inglês](../Porting-a-Game.md) é a referência mais exata e atual. <!-- i18n-notice -->

Eis o que foi preciso para portar os seis jogos suportados, passo a passo.
Tenha presentes as [regras do projeto](../../CLAUDE.md): apenas as linguagens do projeto (C, Rust, TypeScript, shell), nada
protegido por direitos de autor no git, e nunca escrever na pasta do jogo.

## 1. Recompilar {#1-recompile}

```sh
cmake --build build --target x2recomp
build/recompiler/x2recomp "<game dir>/game.exe" games/<id>/gen
```

- **Verifique o `report.txt`.** Lista as instruções não suportadas. `outsb` /
  `insd` / `aas` vêm de dados lidos por engano como código e são inofensivas.
- **Não encaminhe o `x2recomp` para o `head`.** O SIGPIPE interrompe-o a meio,
  e o `funcs.h` e o `table.c` deixam de coincidir.

## 2. Compilar {#2-build}

1. Adicione a etiqueta do jogo à cadeia `if(game STREQUAL ...)` de
   `runtime/CMakeLists.txt`.
2. Configure e compile:

```sh
cmake -S . -B build && cmake --build build --target x2-<id>
```

## 3. Executar sem ecrã e completar as importações {#3-run-headless-and-fill-in-imports}

```sh
cd "<game dir>"
SDL_AUDIO_DRIVER=dummy X2_NOPRESENT=1 X2_SHOT=300,600 X2_SHOT_PATH=$TMPDIR/s.png \
    /path/to/build/x2-<id> . -vv
```

- **Importações em falta.** O `-vv` lista-as ("unimplemented import
  DLL!Name"). A primeira chamada a uma delas para o jogo e indica quem a
  chamou. Implemente-a na tabela `runtime/src/hle/*.c` correspondente.
- **Novas versões de DLL.** Uma nova versão de uma DLL (`d3dx9_31.dll`, ...) é
  um alias em `hle_modules[]` (`loader.c`) e em `fake_modules[]`
  (`hle/k32_misc.c`).
- **Siga o código do jogo.** Antes de tentar adivinhar um protocolo, leia o
  que o jogo faz. A desmontagem do `game.exe` e o C gerado lado a lado
  respondem à maioria das perguntas.

## 4. Entradas {#4-inputs}

- **Descubra o esquema de botões.** Abra o INPUT TEST no menu de teste do
  jogo. `X2_INPUT=900:t,910:-,...` automatiza o interruptor de teste e os
  botões.
- **Se a placa de I/O nunca arrancar**, veja como o jogo a abre. O BlazBlue CT
  fala com um controlador da placa de I/O antes do JVS, e a sua thread de I/O
  suspende-se a si própria em cada frame.
- **Adicione um esquema de comando predefinido** em `padmap.c` se o painel não
  for do género do KOF. Documente a linha `X2_PAD` para sticks de 8 botões.

## 5. Android {#5-android}

1. Adicione o jogo a `X2_GAMES` e compile o core:
   `cmake --build build-android --target typex2_libretro`. Um simples
   `cmake --build build-android` **não** recompila o core.
2. Copie o jogo para `ROMs/arcade/<Game>.x2/`.
3. Meça com `X2_PACELOG` e `X2_PROF`. Consulte
   [Android e RetroArch](Android-and-RetroArch.md).

## 6. Verificação de regressões e documentação {#6-regression-check-and-docs}

- **Alterações ao recompilador.** Depois de qualquer alteração ao
  recompilador, regenere o `gen/` de todos os jogos.
- **Verifique os outros jogos.** Pelo menos o modo attract. Use capturas de
  ecrã idênticas pixel a pixel de um ecrã determinístico (título, seleção de
  personagem) quando uma alteração não deve mudar o resultado.
- **Atualize a documentação:**
  - a página do jogo e o [Estado dos jogos](Game-Status.md);
  - a tabela de jogos do README e a [Depuração](Debugging.md#switches) para
    novas variáveis;
  - `CLAUDE.md` (tabela de jogos).
- **Faça commit e push.**
