<!-- translated from docs/Game-BlazBlue-CS.md at 733af81 -->

# BlazBlue: Continuum Shift

> **2026-12-23 기준 번역입니다.** 이 페이지는 최신이 아닐 수 있습니다. 가장 정확한 최신 정보는 [영어 페이지](../Game-BlazBlue-CS.md)를 참고하세요. <!-- i18n-notice -->

![typex2-recomp에서 실행 중인 BlazBlue: Continuum Shift](../images/bbcs.jpg)

| | |
|---|---|
| 보드 | Type X2 (2009, Arc System Works) |
| `games/` ID | `bbcs` |
| 상태 | macOS와 Android의 RetroArch에서 **플레이 가능**: 오프닝 무비, 아케이드, 대전이 60 fps. Android 앱은 테스트하지 않았습니다. |
| 실행 파일 | `game.exe` (`d3dx9_31.dll`) |
| 테스트한 SHA-256 | `52f22a979460431213ba26c1fa6e59f877cb8b21a5cf466a109a2f1ac5a6c74a` (`game.exe`). [테스트한 실행 파일](Game-Status.md#tested-executables) 참고 |
| 해상도 | 1280×768 (HD); 640×480 (SD: 위아래 띠 사이의 5:3 화면) |

## 조작 {#controls}

버튼은 A B C D 4개이며 기체의 SHOT1-4에 있습니다. INPUT DEVICE TEST에서는
BUTTON 1-4라고 부릅니다.

기본 배치는 PS3판의 배치입니다(괄호 안은 Xbox 이름):

| 패드 버튼 | 게임 버튼 |
|---|---|
| 네모 (X), 세모 (Y), 동그라미 (B) | A B C |
| 엑스 (A) | D |
| R1 | B+C (잡기) |
| R2 | A+B (배리어) |
| L1 | A+B+C (래피드 캔슬) |
| L2 | A+B+C+D |

줄이 L1 Y X R1 / L2 B A R2인 8버튼 스틱에서는:

```
X2_PAD=l1=1,west=2,north=3,r1=123,l2=4,south=23,east=12,r2=1234
```

## 필요했던 작업 {#what-it-needed}

- **컴파일된 D3DX 이펙트.**
  - fx_2_0 파서와 프리셰이더 VM (`gfx/fx.c`).
  - 디바이스 자신의 vtable을 통해 디바이스를 구동하는 `ID3DXEffect`
    (`hle/d3dx_effect.c`).
  - `tools/fxdump`는 실행 파일에 포함된 모든 이펙트를 나열합니다.
- **셰이더.** ps_1_x 바이트코드는 번역 전에 결과 시프트 수식자와 함께 ps_2_0으로
  다시 씁니다. 픽셀 셰이더가 쓰이지 않은 출력도 읽기 때문에, vs_1/2 셰이더는 모든
  레거시 출력을 선언합니다.
- **`StretchRect`**를 GPU 블릿으로.
- **오프닝 무비.** 게임은 자체 DirectShow 렌더러 필터로 무비를 재생합니다.
  런타임은 RGB24 출력 핀을 그 필터에 연결하고, 게스트 스레드가 프레임을 필터의
  입력 핀으로 밀어 넣습니다.
- **리컴파일러.** MSVC CRT의 `_trandisp` 핸들러 테이블이 진입점이 됩니다.
- **로딩 멈춤.**
  - 네이티브 스프라이트 RLE 전개기. 바이트로 찾아내고 픽셀 단위로 동일한지
    검증했습니다.
  - BGRA8 텍스처는 게임의 바이트 순서대로 업로드하고, 샘플링할 때 채널을 바꿉니다.
  - `UpdateTexture`는 원본에서 바로 업로드합니다.
  - 가장 긴 전환 멈춤이 약 430 ms에서 약 230 ms로 줄었습니다.

## 알려진 문제 {#known-issues}

- D3DX 이펙트의 `Get*Array`, 파라미터 블록, `CloneEffect`가 없습니다.
  게임이 호출하면 이름이 붙은 오류로 멈추지만, BlazBlue는 호출하지 않습니다.
- 이펙트는 Begin / End 앞뒤로 디바이스 상태를 저장하거나 복원하지 않습니다.
  게임은 이에 의존하지 않습니다.
- 태블릿에서는 대전 밖에서 최대 약 230 ms의 로딩 멈춤이 남아 있습니다.
