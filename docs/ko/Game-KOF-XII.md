<!-- translated from docs/Game-KOF-XII.md at 733af81 -->

# The King of Fighters XII

> **2026-12-23 기준 번역입니다.** 이 페이지는 최신이 아닐 수 있습니다. 가장 정확한 최신 정보는 [영어 페이지](../Game-KOF-XII.md)를 참고하세요. <!-- i18n-notice -->

![typex2-recomp에서 실행 중인 The King of Fighters XII](../images/kof12.jpg)

| | |
|---|---|
| 보드 | Type X2 (2009, SNK Playmore) |
| `games/` ID | `kof12` |
| 상태 | macOS, Android 앱, Android의 RetroArch에서 **플레이 가능** |
| 실행 파일 | `game.exe` (데이터는 `gamediskimg.arc`, `media/`) |
| 테스트한 SHA-256 | `507e057466fd517da90dd19e0fd741d6b630656a352e62570603127f1c8ef395` (`game.exe`). [테스트한 실행 파일](Game-Status.md#tested-executables) 참고 |
| 해상도 | 1280×720 (HD); 640×480 (SD: 위아래 띠 사이의 16:9 화면) |

## 조작 {#controls}

버튼은 A B C D 4개입니다. KOF XII의 I/O 테스트가 보여 주듯, 기체에서는 SHOT1-4가
아니라 SHOT1 (A), SHOT4 (B), SHOT2 (C), SHOT5 (D)에 있습니다. 기본 패드는
FinalBurn Neo의 네오지오 "Modern" 배치라서, FBNeo용 RetroArch 리맵이 그대로
동작합니다. [조작](Controls.md)을 참고하세요.

## 필요했던 작업 {#what-it-needed}

프로젝트의 첫 게임이라 런타임의 대부분이 여기서 시작했습니다:
- Win32, D3D9, DirectSound, COM2의 JVS 보드, GL 렌더러.
- 이 게임의 "JVS Libraly 1.06"은 폴링을 시작할 때마다 노드 0에 `01 02`를 보내고
  응답을 기다립니다(`jvs.c`).
- zlib 1.2.3의 `inflate_fast`를 네이티브 루틴으로 바꿨습니다(Android의 로딩 속도).
- `tools/arc`는 확인용으로 `gamediskimg.arc`를 풉니다. 게임은 아카이브를 직접
  읽습니다.

## 알려진 문제 {#known-issues}

열린 문제는 없습니다.
