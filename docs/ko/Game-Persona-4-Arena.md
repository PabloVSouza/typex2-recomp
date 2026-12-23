<!-- translated from docs/Game-Persona-4-Arena.md at 733af81 -->

# Persona 4 The Ultimate in Mayonaka Arena

> **2026-12-23 기준 번역입니다.** 이 페이지는 최신이 아닐 수 있습니다. 가장 정확한 최신 정보는 [영어 페이지](../Game-Persona-4-Arena.md)를 참고하세요. <!-- i18n-notice -->

![typex2-recomp에서 실행 중인 Persona 4 The Ultimate in Mayonaka Arena](../images/p4u.jpg)

| | |
|---|---|
| 보드 | Type X2, NESiCAxLive (Atlus / Arc System Works; 이 빌드: 버전 1.03, 2012/9/20) |
| `games/` ID | `p4u` |
| 상태 | macOS와 Android 앱에서 **플레이 가능**: 무비가 있는 어트랙트 모드, 타이틀, 코인 / 시작, 캐릭터 선택, 색 선택, 소리가 나는 대전, 테스트 메뉴. 테스트 태블릿에서 대전은 60 fps(프레임당 게임 작업 약 8.5 ms); RetroArch는 아직 테스트하지 않았습니다. |
| 실행 파일 | `game.exe` (TeknoParrot 형식 덤프도 동작합니다) |
| 테스트한 SHA-256 | `c05040a80dc4573dc5b6aee436175f7afffdfacf688cb10659f33c7f803d0326` (`game.exe`). [테스트한 실행 파일](Game-Status.md#tested-executables) 참고 |
| 해상도 | 1280×768 (HD); 640×480 (SD: 위아래 띠 사이의 5:3 화면) |
| 필요 | 복호화 키: 런처가 `TypeXmulti/txac/`로 받아 옵니다([런처](Launcher.md#decryption-keys)) |

## 조작 {#controls}

A B C D(약, 강 공격, 약, 강 페르소나)가 BlazBlue처럼 기체의 SHOT1-4에 한 줄로
있습니다(테스트 메뉴의 INPUT DEVICE TEST는 버튼 1-5를 표시): 패드는 BlazBlue의
배치를 쓰고, `X2_PAD`는 번호 1-4를 씁니다. 게임의 How to Play 카드는 이를 A C 위
B D로 그립니다. 테스트 메뉴는 테스트 스위치(F2, 또는 Select 길게 누르기)로
엽니다. [조작](Controls.md).

## 필요했던 작업 {#what-it-needed}

- **XACT 3**, 게임이 COM으로 만드는 Microsoft의 사운드 엔진: `hle/xact.c`는 전역
  설정, 사운드 뱅크(큐, 사운드, 트랙, 웨이브 이벤트, 베리에이션), 메모리 내 웨이브
  뱅크(MS ADPCM)를 읽고 큐를 DirectSound 출력에 믹스합니다. 뱅크는 `.pac`
  파일(`FPAC`: 웨이브 뱅크와 사운드 뱅크가 하나씩)에 들어 있습니다.
- **NESiCAxLive 클라이언트**는 KOF 2002 UM보다 더 많이 응답합니다: 각 응답은 게임이
  확인하는 상태로 시작하고(1 = 정상), hello에는 `card_id`가 없으며(키만 있어도
  카드가 있다는 뜻이 되어 MSXML 4로 이어짐), 카드 상태(요청 0x2)에는 "카드 없음"
  (0x106), 게임 시작(0x4)에는 0x110, 수입 기록(0x1d)에는 요청의 처음 8바이트를
  되돌린 0x124를 줍니다. 그러면 게임은 오프라인으로 돕니다("NESiCA can't be
  used"). 장면들은 NESiCA 태스크 대기열이 빌 때까지 기다리므로, 응답이 없는
  요청이 있으면 화면이 검게 남습니다.
- **복호화 키.** 캐릭터 스크립트 등의 데이터는 TXAC로 암호화되어 있습니다. 키는
  덤프가 아니라 기체에 속합니다. 프로젝트에는 키가 없습니다: 런처가 받아
  옵니다(위 참고).
- **Windows 부분:** `d3dx9_40.dll`, `CreateFontA`(진짜 글꼴: 대체 핸들로는
  `GetGlyphOutline`에 글꼴이 없어 게임이 `bad_alloc`을 던졌습니다), `crypt32.dll`의
  base64, 비공개 글꼴 파일(`AddFontResourceExA`: 게임의 Rodin, Skip 글꼴은 폴더에
  없어 시스템 글꼴이 대신합니다).
- **볼륨 텍스처**(`D3DXCreateVolumeTextureFromFileInMemoryEx`, 128×128×8 DXT1
  파일): 일부 스테이지가 이를 불러오며, TV 스튜디오도 그중 하나입니다. 볼륨을
  지원하기 전에는 로드가 실패해, 스테이지가 시작될 때 게임이 그 텍스처를 쓰다가
  크래시했습니다([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)).

## 알려진 문제 {#known-issues}

- 게임 자체의 글꼴(FOT-NewRodinPro, FOT-Skip)이 덤프에 없습니다: 메뉴 텍스트는
  시스템 글꼴을 씁니다.
- XACT: RPC 커브, DSP 이펙트, 음악 전환은 아직 구현하지 않았습니다.
