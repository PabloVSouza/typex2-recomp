<!-- translated from docs/Game-Chaos-Breaker.md at 733af81 -->

# Chaos Breaker

> **2026-12-23 기준 번역입니다.** 이 페이지는 최신이 아닐 수 있습니다. 가장 정확한 최신 정보는 [영어 페이지](../Game-Chaos-Breaker.md)를 참고하세요. <!-- i18n-notice -->

![typex2-recomp에서 실행 중인 Chaos Breaker](../images/chaosbreaker.jpg)

| | |
|---|---|
| 보드 | Type X (Taito, 2004; 이 빌드: 버전 2.02A, 2004/12/07) |
| `games/` ID | `chaosbreaker` |
| 상태 | macOS와 Android 앱에서 **플레이 가능**: 어트랙트 모드, 코인 / 시작, How to Play, 캐릭터와 순서 선택, 대전, 테스트 메뉴. 테스트 태블릿에서 대전은 60 fps(프레임당 게임 작업 약 2.5 ms); RetroArch는 아직 테스트하지 않았습니다. |
| 실행 파일 | `game.exe` (일부 덤프에 들어 있는 `dinput8.dll`과 `Detoured.dll`은 무시합니다) |
| 테스트한 SHA-256 | `2bd0d01ebb77d3145e42df401dc10952ac5ffc389f9a97574d3a7301471f3b8f` (`game.exe`). [테스트한 실행 파일](Game-Status.md#tested-executables) 참고 |
| 해상도 | 640×480 |

## 조작 {#controls}

버튼은 A B C D(약, 중, 강 공격, 블로) 4개이며 기체의 SHOT1-4에 한 줄로 있습니다:
BlazBlue와 같은 패널이므로 패드는 BlazBlue의 배치를 쓰고, `X2_PAD`는 버튼 번호
1-4를 씁니다. 헬퍼 공격은 A+B와 B+C, 아이템은 C+D입니다. 테스트 메뉴는 테스트
스위치(F2, 또는 Select 길게 누르기)로 엽니다.
[조작](Controls.md).

## 필요했던 작업 {#what-it-needed}

거의 없습니다: Taito 자체 엔진의 첫 게임이며, 여기서 가장 오래된 게임입니다.

- **Direct3D 8**, KOF Maximum Impact Regulation A와 마찬가지로 D3D8 인터페이스가
  D3D9 인터페이스 위에서 동작합니다.
- **COM2의 JVS**: 다른 Type X 게임처럼 SEGA 계열 I/O 보드입니다.
- **Win32 호출 두 개:** `SystemParametersInfoA`(데스크톱 작업 영역)와
  `SearchPathA`(자신의 파일 찾기).
- **음악용 DirectMusic.** 배경 음악은 MIDI 파일 38개(`sound/midi`)이며,
  DirectMusic의 퍼포먼스, 로더, 세그먼트로 재생됩니다. Windows는 이를 재배포할 수
  없는 GS 음원 세트(`gm.dls`)로 합성합니다. `hle/dmusic.c`는 TinySoundFont와,
  게임 빌드에 내장된 무료 General MIDI SoundFont인 GeneralUser GS(32 MB)로 이를
  재생하므로, 악기 소리는 기체와 비슷하지만 같지는 않습니다. 게임은 곡이 바뀔
  때마다 DirectMusic을 다시 만들고, 마스터 볼륨을 설정해 페이드합니다. 이것이
  추가되기 전에는 게임에 음악이 전혀 없었습니다.
