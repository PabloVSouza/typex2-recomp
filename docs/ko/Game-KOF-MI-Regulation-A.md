<!-- translated from docs/Game-KOF-MI-Regulation-A.md at 733af81 -->

# The King of Fighters: Maximum Impact Regulation A

> **2026-12-23 기준 번역입니다.** 이 페이지는 최신이 아닐 수 있습니다. 가장 정확한 최신 정보는 [영어 페이지](../Game-KOF-MI-Regulation-A.md)를 참고하세요. <!-- i18n-notice -->

![typex2-recomp에서 실행 중인 The King of Fighters: Maximum Impact Regulation A](../images/kofmira.jpg)

| | |
|---|---|
| 보드 | Type X2 (2007, SNK Playmore) |
| `games/` ID | `kofmira` |
| 상태 | macOS와 Android 앱에서 **플레이 가능**: 오프닝 무비, 어트랙트 데모, 테스트 메뉴, 캐릭터 선택과 대전. RetroArch에서는 대전(스크립트: 캐릭터 3명, 색, 순서)이 60 fps. |
| 실행 파일 | `game.exe` (PE32, 28 MB 이미지; RenderWare 엔진; 데이터는 `data/`, `diskimg/`) |
| 테스트한 SHA-256 | `cc40c926e19f17dd373c87a3d83120cb6c22c2f3ca9b492e28a6178813f6256f` (`game.exe`). [테스트한 실행 파일](Game-Status.md#tested-executables) 참고 |
| 해상도 | 640×480 |

## 조작 {#controls}

패널과 기본 배치는 [KOF XII](Game-KOF-XII.md)와 같습니다. 게임의 INPUT TEST에서
A B C D가 기체의 SHOT1, SHOT4, SHOT2, SHOT5임을 확인했습니다.

**테스트 메뉴.** 위아래로 고르고, 좌우로 값을 바꿉니다. 하위 페이지(GAME
SETTING에서 확인)의 SAVE&EXIT와 EXIT는 A, Start, 테스트 스위치가 아니라
**C**(기체 SHOT2)에만 반응합니다: A로는 아무 일도 일어나지 않습니다. SAVE&EXIT는
설정을 게임 폴더의 `OptionData`에 쓰고, 시작할 때 다시 읽습니다.

## 필요했던 작업 {#what-it-needed}

- **프레임 페이싱.** 메인 루프(0x40a8b0)는 `timeGetTime`에서 돌며, 경과 ms × 60이
  1000을 넘을 때마다 한 프레임을 실행합니다. 디스플레이의 시계와 맞물려 가끔 두
  프레임이 연달아 돌았습니다: Android에서는 선택 화면과 대전 전 장면에서 프레임의
  3분의 1이 늦었습니다(수정 후 120 중 12-17). `lift.rs`의 바이트 패치로 한 번에
  한 프레임만 실행하게 했습니다.

- **DLL로서의 C 런타임.** 실행 파일에 CRT를 넣지 않고 `MSVCR80.dll`을 링크합니다.
  `hle/msvcrt.c`가 임포트 93개를 구현합니다. 그중 두 개(`_acmdln`,
  `_adjust_fdiv`)는 변수이며, 로더가 이제 데이터 임포트로 바인딩합니다.
- **Direct3D 8.** 게임은 D3D8로 렌더링합니다. `hle/d3d9.c`에는 D3D9 구현 위의
  D3D8 계층이 있습니다:
  - IDirect3D8 / IDirect3DDevice8과 D3D8 텍스처, 서피스 vtable;
  - D3D8 선언 토큰으로 만드는 정점 셰이더(삽입한 `dcl` 명령으로 입력 레지스터를
    바인딩);
  - 텍스처 스테이지 상태로 설정하는 샘플러 상태;
  - 기본 정점이 있는 `SetIndices`, `CopyRects`;
  - 토큰 기반 상태 블록.
- **DirectDraw 오버레이 무비.** 오프닝 무비는 YUY2 오버레이 서피스에서 재생됩니다:
  `hle/ddraw.c`가 서피스와 플리핑을 제공합니다. 오버레이는 `Present` 때 프레임
  위에 그려지고, 게임이 해제하면 사라집니다.
- **리컴파일러:**
  - 두 번째 섹션(`PSFD00`, 무비 미들웨어)의 코드도 이제 찾아냅니다;
  - 무비 디코더가 쓰는 MMX / SSE2의 포화, 평균, 곱셈-덧셈, 팩, 워드 셔플 명령;
  - 16비트 `pushf` / `popf`(CPUID 검사).
- **파일:** `mmio*` WAV 읽기와, 드라이브 상대 경로(`C:data\x.bmp`, RenderWare의
  파일 시스템).
- **메모리:** 서피스는 해제할 때 정리합니다. 게임은 매 프레임 이미지 서피스를
  만듭니다.
- **타격음:** 게임은 복제한 버퍼 풀에서 각 소리를 `Play`만으로 계속 재생합니다.
  DirectSound에서 끝까지 재생된 일회성 버퍼는 커서가 처음으로 돌아갑니다. 끝에
  남겨 두었더니 대전에서 타격의 절반 이상이 소리가 나지 않았습니다
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)). 로그의
  `mmioOpen` 실패는 게임이 각 사운드 폴더의 마지막 파일 다음 하나를 확인하는
  것으로, 빠진 파일은 없습니다.

## 알려진 문제 {#known-issues}

- Android: 테스트 태블릿에서 오프닝 무비와 어트랙트 모드는 60 fps입니다(RetroArch와 앱, Vulkan과 GL). RetroArch에서 스크립트로 진행한 대전(`X2_INPUT`: 코인, 시작, 색을 고른 캐릭터 3명, A B C로 순서)은 59.5-60.5 fps이며 120 중 13-17 프레임이 늦습니다. 게임 스레드의 프레임은 15-23 ms로 예산에 가깝습니다. 대전 시작은 약 1초짜리 한 프레임에 불러오고, 다음 팀원마다 0.3-0.5초: 대부분 게임 자체의 로딩입니다.
- 드물게 흰 가드(방어) 이펙트가 잠깐 검은 형태로 그려집니다. 한 플레이어가
  Windows에서 Vulkan과 OpenGL 모두로 보았습니다
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)). macOS에서 긴
  스크립트 대전으로는 재현되지 않았고, 아직 스크린샷이 없습니다.
- C 런타임에서 `longjmp`와 C++ / SEH 예외 디스패치는 지원하지 않습니다. 이름이
  붙은 오류로 멈춥니다.
