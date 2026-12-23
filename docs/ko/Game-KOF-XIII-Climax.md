<!-- translated from docs/Game-KOF-XIII-Climax.md at 733af81 -->

# The King of Fighters XIII Climax

> **2026-12-23 기준 번역입니다.** 이 페이지는 최신이 아닐 수 있습니다. 가장 정확한 최신 정보는 [영어 페이지](../Game-KOF-XIII-Climax.md)를 참고하세요. <!-- i18n-notice -->

![typex2-recomp에서 실행 중인 The King of Fighters XIII Climax](../images/kof13cl.jpg)

| | |
|---|---|
| 보드 | Type X2 (2012, SNK Playmore) |
| `games/` ID | `kof13cl` |
| 상태 | macOS, Android 앱, Android의 RetroArch에서 **플레이 가능** |
| 실행 파일 | `game.exe` (데이터는 `media.kof`, 키는 `TypeXmulti/`) |
| 테스트한 SHA-256 | `410566560f6cd9ceb1c8cb6e6e5d57a0e26c785694c6884e69ca9be51e98fbb5` (`game.exe`). [테스트한 실행 파일](Game-Status.md#tested-executables) 참고 |
| 해상도 | 640×480 (위아래 띠 사이의 16:9 화면) |

## 조작 {#controls}

[KOF XII](Game-KOF-XII.md)와 같은 패널입니다.

## 필요했던 작업 {#what-it-needed}

- **호출을 넘나드는 플래그.** `sin` 같은 MSVC CRT의 x87 수학 헬퍼는 호출자가
  검사하는 결과를 EFLAGS에 돌려줍니다. 리컴파일러는 플래그를 C 지역 변수에 두기
  때문에 `sin()`이 엉뚱한 값을 돌려줬습니다. 그래서 불꽃 텍스처가 깨지고 스테이지
  요소가 번쩍였습니다. 이제 `Lifter::analyze_flag_exports`가 그 헬퍼들에서
  플래그를 밖으로 전달합니다.
- **4:3 안의 16:9.** Climax는 1280×720 장면을 640×480 백버퍼에 합성합니다.
  백버퍼를 2배(`X2_BB_SCALE`)로 렌더링하고 두 프런트엔드 모두 16:9 띠를 잘라내므로,
  화면에는 진짜 1280×720 영상이 나옵니다.
- **네이티브.** zlib `inflate_fast`와, Android에서 로딩의 대부분을 차지하던
  최적화되지 않은 바이트 채우기 루프.
- **링크 타임 최적화.** 게임은 최적화 없이 빌드되었습니다: 핫 경로가 한 줄짜리
  getter를 호출하고, 호출할 때마다 모든 레지스터를 저장하고 다시 읽었습니다.
  ThinLTO가 생성된 파일 사이에서 이를 인라인합니다. Galaxy Tab A11에서 무거운
  스테이지가 프레임당 16.5-18 ms(약 50 fps)에서 11-13 ms로 줄어, 테스트한 모든
  스테이지가 60을 유지합니다.
- **아카이브 도구.** `tools/kofarc`는 `media.kof`를 나열하고 풀며, TXAC 항목은
  `TypeXmulti/txac`의 키로 복호화합니다.

## 알려진 문제 {#known-issues}

열린 문제는 없습니다.
