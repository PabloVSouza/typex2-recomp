<!-- translated from docs/Game-KOF-XIII.md at 733af81 -->

# The King of Fighters XIII

> **2026-12-23 기준 번역입니다.** 이 페이지는 최신이 아닐 수 있습니다. 가장 정확한 최신 정보는 [영어 페이지](../Game-KOF-XIII.md)를 참고하세요. <!-- i18n-notice -->

![typex2-recomp에서 실행 중인 The King of Fighters XIII](../images/kof13.jpg)

| | |
|---|---|
| 보드 | Type X2 (2010, SNK Playmore) |
| `games/` ID | `kof13` |
| 상태 | macOS, Android 앱, Android의 RetroArch에서 **플레이 가능** |
| 실행 파일 | `game.exe` (풀린 데이터 폴더: `bg/`, `fighter/`, `ui/`, ...) |
| 테스트한 SHA-256 | `48bd1c15976c65cdf059d0fe409af616ac5b443c855e8bf8c84382638ffe6007` (`game.exe`). [테스트한 실행 파일](Game-Status.md#tested-executables) 참고 |
| 해상도 | 1280×768 |

## 조작 {#controls}

[KOF XII](Game-KOF-XII.md)와 같은 패널입니다: A B C D가 기체의 SHOT1, SHOT4,
SHOT2, SHOT5에 있습니다(XIII의 순서 선택에서 확인).

## 필요했던 작업 {#what-it-needed}

- 네이티브 zlib `inflate_fast`. XII, Climax와 공유합니다.
- GDI 텍스트. macOS에서는 CoreText, Android에서는 stb_truetype으로 렌더링합니다.
  stb_truetype 백엔드는 일본어 텍스트를 위한 CJK 글꼴을 찾습니다.
- 기본은 영어: 리컴파일러가 오너 설정의 공장 기본값(`0x43faf0`)을 일본어에서
  영어로 패치합니다. 테스트 메뉴(SYSTEM SETTINGS → LANGUAGE)에서 고른 언어는
  저장되고 우선합니다. 이미 일본어를 저장한 사본은 그곳에서 바꿀 때까지 일본어를
  유지합니다.

## 알려진 문제 {#known-issues}

- 알려진 문제는 없습니다.
