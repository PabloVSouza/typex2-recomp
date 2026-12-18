<!-- translated from docs/Hardware.md at 94cebc6 -->

# 하드웨어

> **2026-12-17 기준 번역입니다.** 이 페이지는 최신이 아닐 수 있습니다. 가장 정확한 최신 정보는 [영어 페이지](../Hardware.md)를 참고하세요. <!-- i18n-notice -->

## 테스트 기기 {#test-devices}

이 문서의 모든 상태와 성능 수치는 다음 두 기기에서 측정했습니다.

| 기기 | 세부 사항 | 용도 |
|---|---|---|
| Apple M3 Pro 탑재 Mac | macOS, 독립형 SDL3 빌드를 통한 OpenGL 3.3 | 개발, 회귀 스크린샷, headless 테스트 실행 |
| Samsung Galaxy Tab A11, 8 GB RAM / 128 GB (SM-X130) | MediaTek Helio G99: 빅 코어 2개 + 리틀 코어 6개, Mali-G57 MC2 (GLES 3.2, S3TC 없음), Android 16 | Android 성능: RetroArch(`gl` 드라이버)와 독립형 앱, ES-DE에서 실행 |

이 태블릿은 평범한 중급 기기이므로, "태블릿에서 60 fps"라면 최신 휴대폰 대부분에서는
여유가 있습니다. 더 빠른 GPU라면 여기서 GPU에 묶여 있는 스테이지(50-55 fps가
나오는 일부 SSF4 AE 스테이지 등)도 문제없이 넘길 것입니다.

## 원래 기판 {#original-boards}

사양은 Wikipedia의
[Taito Type X](https://en.wikipedia.org/wiki/Taito_Type_X) 문서에서 가져왔습니다.

### Type X / Type X+ (2004–) {#type-x--type-x-2004}

| | |
|---|---|
| OS | Windows XP Embedded |
| CPU | Intel Celeron 2.5 GHz (최대 Pentium 4 3.0 GHz) |
| 칩셋 | Intel 865G |
| RAM | 256 MB DDR (최대 2 GB) |
| GPU | AGP 8x: ATI Radeon 9600 SE / 9600 XT / X700 PRO |
| 저장 장치 | PATA / SATA 하드 디스크 |

Type X+는 그래픽 카드만 더 강력한 같은 기판입니다.

### Type X2 (2007–2015) {#type-x2-20072015}

| | |
|---|---|
| OS | Windows XP Embedded |
| CPU | LGA 775: Celeron D 352, Pentium 4 651, Core 2 Duo E6400 |
| 칩셋 | Intel Q965 + ICH8 |
| RAM | DDR2 667/800, 512 MB – 4 GB |
| GPU | PCIe x16: Radeon X1600 Pro / X1300 LE, GeForce 7900 GS / 7600 GS / 7300 GS |
| 영상 출력 | 640×480, 1280×720, 1920×1080 |
| I/O | JVS 1개, USB 2.0 4개, 시리얼, 패러렐, PS/2, SATA |

Wikipedia에 따르면 Windows XP Embedded 드라이버 차이 때문에 Type X와 Type X2 사이에서는
소프트웨어를 옮길 수 없습니다. 게임이 더 이상 Windows에서 실행되지 않으므로 여기서는
상관없는 이야기입니다.

## 런타임이 에뮬레이션하는 것 {#what-the-runtime-emulates}

| 캐비닛 부품 | typex2-recomp에서 |
|---|---|
| x86 CPU | C로 재컴파일된 코드. 게스트 스레드 하나당 호스트 스레드 하나가 병렬로 실행됩니다. ARM에서는 x86 메모리 의미론을 유지하도록 공유 저장(store)의 순서를 맞춥니다(`X2_TSO`). |
| Windows XP | import된 함수의 호스트 구현: kernel32, user32, gdi32, advapi32 crypto, ole32, winmm, Winsock 스텁(`runtime/src/hle/`). |
| GPU, Direct3D 9 | 호스트 COM 객체로 구현한 D3D9 / D3DX 객체. 프레임은 게임 스레드에서 기록되고 OpenGL 3.3 / GLES 3.2로 재생됩니다. shader는 bytecode, 어셈블리, HLSL 소스 또는 컴파일된 effect에서 GLSL로 변환되며, 고정 기능 파이프라인은 생성된 shader가 됩니다. |
| 사운드 | 런타임이 믹싱하는 DirectSound, SDL3 또는 libretro로 출력합니다. |
| 동영상 | FFmpeg로 디코딩하는 DirectShow 그래프(WMV / WMA). |
| JVS I/O 보드 | COM2에서 에뮬레이션(`runtime/src/jvs.c`): 주소 지정, 스위치, 코인, 아날로그, 램프. BlazBlue CT가 JVS 전에 보내는 컨트롤러 핸드셰이크에도 응답합니다. |
| 테스트 / 서비스 버튼, 코인 투입구 | 키보드, 패드(Select = 코인, 길게 누르면 테스트) 또는 터치 오버레이. |
| 하드 디스크 | 게임 폴더. 세이브는 게임이 쓰는 위치(`sv/`, `Ranking/`, ...)에 저장됩니다. |
