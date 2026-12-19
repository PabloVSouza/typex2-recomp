<!-- translated from docs/Porting-a-Game.md at 4f5b983 -->

# 게임 이식하기

> **2026-12-18 기준 번역입니다.** 이 페이지는 최신이 아닐 수 있습니다. 가장 정확한 최신 정보는 [영어 페이지](../Porting-a-Game.md)를 참고하세요. <!-- i18n-notice -->

지원하는 게임 여섯 개를 이식하는 데 필요했던 과정을 단계별로 정리했습니다.
[프로젝트 규칙](../../CLAUDE.md)을 염두에 두세요. 프로젝트의 언어(C, Rust, TypeScript, 셸)만 사용하고, 저작권이 있는 것은
git에 넣지 않으며, 게임 폴더에는 절대 쓰지 않습니다.

## 1. 재컴파일 {#1-recompile}

```sh
cmake --build build --target x2recomp
build/recompiler/x2recomp "<game dir>/game.exe" games/<id>/gen
```

- **`report.txt`를 확인하세요.** 지원하지 않는 명령어가 나열됩니다. `outsb` /
  `insd` / `aas`는 데이터를 코드로 잘못 읽은 것이며 무해합니다.
- **`x2recomp`를 `head`로 파이프하지 마세요.** SIGPIPE가 도중에 멈추게 해서
  `funcs.h`와 `table.c`가 서로 맞지 않게 됩니다.

## 2. 빌드 {#2-build}

1. `runtime/CMakeLists.txt`의 `if(game STREQUAL ...)` 체인에 게임의 레이블을
   추가합니다.
2. 구성하고 빌드합니다.

```sh
cmake -S . -B build && cmake --build build --target x2-<id>
```

## 3. headless로 실행하고 import 채우기 {#3-run-headless-and-fill-in-imports}

```sh
cd "<game dir>"
SDL_AUDIO_DRIVER=dummy X2_NOPRESENT=1 X2_SHOT=300,600 X2_SHOT_PATH=$TMPDIR/s.png \
    /path/to/build/x2-<id> . -vv
```

- **누락된 import.** `-vv`가 목록을 보여 줍니다("unimplemented import DLL!Name").
  그중 하나를 처음 호출하면 게임이 멈추고 호출한 곳을 알려 줍니다. 해당하는
  `runtime/src/hle/*.c` 테이블에 구현하세요.
- **새 DLL 버전.** DLL의 새 버전(`d3dx9_31.dll`, ...)은 `hle_modules[]`
  (`loader.c`)와 `fake_modules[]`(`hle/k32_misc.c`)의 별칭입니다.
- **게임의 코드를 따라가세요.** 프로토콜을 추측하기 전에 게임이 무엇을 하는지
  읽으세요. `game.exe`의 디스어셈블리와 생성된 C를 나란히 놓고 보면 대부분의
  질문이 풀립니다.

## 4. 입력 {#4-inputs}

- **버튼 배치 찾기.** 게임의 테스트 메뉴에서 INPUT TEST를 여세요.
  `X2_INPUT=900:t,910:-,...`로 테스트 스위치와 버튼을 스크립트로 조작합니다.
- **I/O 보드가 끝내 올라오지 않는다면**, 게임이 보드를 여는 방식을 살펴보세요.
  BlazBlue CT는 JVS 전에 I/O 보드 컨트롤러와 통신하고, I/O 스레드는 매 프레임
  스스로를 일시 중단합니다.
- 패널이 KOF와 같은 형태가 아니라면 `padmap.c`에 **기본 패드 배치를 추가하세요**.
  8버튼 스틱용 `X2_PAD` 줄을 문서화하세요.

## 5. Android {#5-android}

1. 게임을 `X2_GAMES`에 추가하고 core를 빌드합니다:
   `cmake --build build-android --target typex2_libretro`. 그냥
   `cmake --build build-android`만 실행하면 core는 다시 빌드되지 **않습니다**.
2. 게임을 `ROMs/arcade/<Game>.x2/`에 복사합니다.
3. `X2_PACELOG`와 `X2_PROF`로 측정합니다.
   [Android와 RetroArch](Android-and-RetroArch.md)를 참고하세요.

## 6. 회귀 확인과 문서 {#6-regression-check-and-docs}

- **recompiler 변경.** recompiler를 변경한 뒤에는 모든 게임의 `gen/`을
  다시 생성하세요.
- **다른 게임 확인.** 최소한 attract mode는 확인하세요. 출력이 바뀌지 않아야 하는
  변경이라면 결정적인 화면(타이틀, 캐릭터 선택)의 픽셀 단위로 동일한 스크린샷을
  사용하세요.
- **문서 업데이트:**
  - 게임의 페이지와 [게임 상태](Game-Status.md);
  - README의 게임 표, 새 스위치는 [디버깅](Debugging.md#switches);
  - `CLAUDE.md`(게임 표).
- **커밋하고 push하세요.**
