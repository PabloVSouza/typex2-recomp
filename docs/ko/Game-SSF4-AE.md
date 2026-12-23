<!-- translated from docs/Game-SSF4-AE.md at 733af81 -->

# Super Street Fighter IV Arcade Edition

> **2026-12-23 기준 번역입니다.** 이 페이지는 최신이 아닐 수 있습니다. 가장 정확한 최신 정보는 [영어 페이지](../Game-SSF4-AE.md)를 참고하세요. <!-- i18n-notice -->

![typex2-recomp에서 실행 중인 Super Street Fighter IV Arcade Edition](../images/ssf4ae.jpg)

| | |
|---|---|
| 보드 | Type X2 (2010, Capcom) |
| `games/` ID | `ssf4ae` |
| 상태 | macOS에서 **플레이 가능**. Android의 RetroArch에서 **플레이 가능**: Vulkan으로 60 fps(Galaxy Tab A11의 대전에서 GPU 프레임당 약 12 ms). Android 앱은 테스트하지 않았습니다. |
| 실행 파일 | `game.exe` |
| 테스트한 SHA-256 | `23b91933652b62d35ce86c268bea4d57f7497d786dd267e266416d8df4203f3e` (`game.exe`). [테스트한 실행 파일](Game-Status.md#tested-executables) 참고 |
| 해상도 | 1280×720 (HD); 640×480 (SD, 4:3 화면) |

## 조작 {#controls}

버튼 6개:

| 기체 버튼 | 기술 |
|---|---|
| SHOT1 | LP |
| SHOT2 | MP |
| SHOT3 | HP |
| SHOT4 | LK |
| SHOT5 | MK |
| SHOT6 | HK |

기본 패드 배치:

| 패드 버튼 | 기술 |
|---|---|
| Y X R1 | LP MP HP |
| B A R2 | LK MK HK |
| L1 | 펀치 3개 모두 |
| L2 | 킥 3개 모두 |

줄이 L1 Y X R1 / L2 B A R2인 8버튼 스틱에서는 RetroArch처럼 기본 배치가 이미
맞습니다(L1 / L2가 펀치 전부 / 킥 전부):

```
X2_PAD=l1=123,west=1,north=2,r1=3,l2=456,south=4,east=5,r2=6
```

## 필요했던 작업 {#what-it-needed}

- **셰이더.** D3D9 셰이더 어셈블리(`gfx/d3dasm.c`)를 바이트코드처럼 번역합니다.
- **다중 렌더 타깃.** 이것이 없으면 블룸이 빠졌습니다.
- **네트워크.** Winsock 스텁이 네트워크가 끊겼다고 보고합니다. 이 빌드는
  "스탠드얼론" 빌드라 링크 플레이가 꺼져 있습니다.
- **프레임 리미터.** 게임은 1/60초가 지날 때까지 `QueryPerformanceCounter`에서
  돌며 기다립니다. RetroArch의 자체 시계와 맞물려 프레임을 잃었기 때문에,
  `lift.rs`의 바이트 패치가 이 대기를 건너뜁니다.
- **오디오 스레드.** 오디오 믹서는 TIME_CRITICAL 우선순위로 돕니다.
  `SetThreadPriority`를 따르면 빅 코어에서 돌게 되어, 메인 스레드가 그 락을 덜
  기다립니다.
- **Android GPU 작업.**
  - 알파 테스트는 그것이 필요한 셰이더 변형에만 컴파일되어 early-Z가 유지됩니다:
    대전이 프레임당 GPU 시간 15.0 ms에서 11.6 ms로 줄었습니다.
  - fp16 픽셀 셰이더.
  - 불투명한 DXT1 텍스처에는 RGB565.

## 알려진 문제 {#known-issues}

- OpenGL(`X2_RENDERER=gl`)에서는 Galaxy Tab A11(Mali-G57 MC2)에서 일부 스테이지가 GPU에 묶여 50-55 fps입니다.
- 최종 버전(2012, 1.1)만 지원합니다. v1.0 Export 같은 초기 빌드는 데이터 파일을
  런처가 받아 오지 않는 키로 암호화(TXAC)하므로 "Initializing..."에서 멈춥니다
  ([#11](https://github.com/PabloVSouza/typex2-recomp/issues/11)).
- 링크 플레이는 꺼져 있습니다: 스탠드얼론 빌드입니다.
- 오프닝 무비의 별도 영어 음성 트랙은 이 빌드의 파일에 없습니다.
- Android의 RetroArch: MP+MK(Focus Attack)와 잡기에는 RetroArch의 *Input Block
  Timeout*을 2 ms로 해야 합니다. 기본값 0에서는 두 버튼을 같은 순간에 보고하는
  스틱이라도 두 버튼이 16-31 ms 간격으로 코어에 도착하며(`getevent`와 비교한
  `X2_PADLOG=1`), 게임은 이를 두 번의 입력으로 받아들입니다
  ([자세히](Android-and-RetroArch.md#the-retroarch-core)).
