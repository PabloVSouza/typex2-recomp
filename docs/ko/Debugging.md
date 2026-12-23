<!-- translated from docs/Debugging.md at bcb3efa -->

# 디버깅

> **2026-12-20 기준 번역입니다.** 이 페이지는 최신이 아닐 수 있습니다. 가장 정확한 최신 정보는 [영어 페이지](../Debugging.md)를 참고하세요. <!-- i18n-notice -->

`X2_*` 스위치는 [이 페이지의 끝](#switches)에 있습니다. 그 앞에는 실제 버그를
찾아낸 방법들을 정리했습니다.

## 크래시와 잘못된 동작 {#crashes-and-wrong-behaviour}

| 증상 | 살펴볼 곳 |
|---|---|
| "unimplemented import DLL!Name" | 해당하는 `hle/*.c` 테이블에 구현하세요(`-vv`가 로드 시 전부 나열합니다). |
| "jump to unknown guest address" | 탐색이 놓친 테이블을 통해서만 도달하는 코드입니다. 그 주소를 저장하는 곳을 찾아 `discover.rs`에 패턴을 가르치거나, `--entry 0xADDR`를 넘기세요. |
| 스택 불균형 / 잘못된 호출 규약 | 생성된 C의 각 호출 전후에 esp 검사를 넣어 계측하세요. |
| 절차적 텍스처가 0/255 격자로 바뀜 | 호출자가 플래그를 읽는 피호출 함수를 `analyze_flag_exports`가 놓쳤습니다(MSVC CRT x87 헬퍼). |
| "the game called DebugBreak" | 대개 MSVC `/RTC` 검사의 실패입니다(`_RTC_CheckEsp`, `failwithmessage`). HLE를 탓하기 전에 그 검사가 무엇을 비교하는지 보세요. |
| "guest memory fault at guest address 0000000x" | 실제로는 인덱스나 핸들인 게스트 포인터입니다. fault 핸들러가 호스트 backtrace를 출력하니 심볼화하세요. Android에서는 strip되지 않은 `.sym` 파일과 `on_fault` 프레임에서 유추되는 베이스 주소를 사용하세요. |
| I/O ERROR / 입력 없음 | 게임 자체의 I/O 스레드를 따라가세요. 무엇을 쓰는지, 무엇을 기다리는지, 응답 파서가 무엇을 받아들이는지. |
| ARM에서만 spinlock이 멈춤 | x86 메모리 순서에 대한 가정입니다. `X2_TSO`를 참고하세요. |
| worker 스레드가 깨어나지 않음(소리 없음, 멈춘 로더) | 게스트 backtrace(`X2_BT=<secs>`)를 찍고 그 스레드가 기다리는 import를 확인하세요(`table.c`). 자기 일시 중단 / 재개 핸드셰이크와 `PulseEvent` 타이머는 Windows 의미론을 정확히 따라야 합니다. |
| 한동안 지나면 "cannot allocate guest stack" | 스레드가 만들어지기만 하고 회수되지 않습니다(일회성 `timeSetEvent` 타이머도 스레드입니다). 스택은 스레드가 끝날 때 해제되므로, 스레드별 다른 할당을 찾아보세요. |
| Android의 Java 스레드에서 "at 0x0" fault | 우리 것이 아니라 ART의 암묵적 null 검사입니다. 핸들러는 우리 모듈 안이나 게스트 스레드의 fault만 보고합니다. |

## 그래픽 {#graphics}

- **draw가 일어나는데 화면이 검은 경우.** `X2_DRAWLOG=<frame>`을 사용해 비어 있는
  vertex shader 본문을 찾으세요. 각 draw 후의 대상 픽셀과, 게임이 `StretchRect`로
  장면을 복사하는지 확인하세요.
- **shader와 텍스처 살펴보기.** `X2_SHADERLOG=<id>`는 변환된 shader를 출력하고,
  `X2_DUMPTEX=<id>`는 텍스처를 덤프하며, F9는 다음 프레임의 모든 draw를 기록합니다.
- **컴파일된 effect.** `build/tools/fxdump [-v] game.exe`는 포함된 모든 D3DX
  effect를 나열합니다: 파라미터, pass, 상태, 상수 테이블, preshader.
- **shader bytecode 스캔.** bytecode에는 자체 END 토큰을 가진 주석(preshader)이
  들어 있을 수 있으므로, 항상 주석을 건너뛰세요.
- **지오메트리가 엉뚱한 곳에 있거나 없는 경우.** draw의 정점 몇 개(위치, 색상,
  텍스처 좌표)와 vertex shader가 읽는 shader 상수를 기록하세요. -0.5, 15.5,
  31.5 같은 위치는 vertex shader를 거치지 않는 D3D9의 사전 변환된 화면 좌표입니다.
- **텍스처에 실제로 담긴 것.** `X2_DUMPTEX=<id>@<frame>`으로 덤프하고,
  `X2_UPLOADLOG=1`로 모든 업로드를 사각형 영역과 함께 나열하세요.

## Recompiler {#recompiler}

- **lifter 테스트.** lifter 변경은 Unicorn과 비교하는 `tools/lifttest`로
  확인하세요.
- **전부 다시 생성.** recompiler를 변경한 뒤에는 모든 게임을 다시 생성하고,
  결정적인 화면을 픽셀 단위로 비교하세요.
- **네이티브.** 네이티브 대체 함수는 리프팅된 원본과 픽셀 단위로 동일한 스크린샷을
  내야 합니다.

## 성능 {#performance}

[Android와 RetroArch](Android-and-RetroArch.md#measuring)를 참고하세요. 자주 실행되는
게스트 루틴은 `X2_PROF` 출력에 `f_xxxxxxxx`로 나타납니다. 게임 자체의 프레임 리미터
spin은 작업처럼 보일 수 있습니다. QueryPerformanceCounter 루프에서 호출된
`x2_time_ns`의 시간으로 나타납니다.

## 도구 사용 시 함정 {#tooling-pitfalls}

- **`perl -0pi`.** 패턴에 `|`나 `.`가 있으면 파일 맨 위에 텍스트를 삽입한 적이
  있습니다. 편집기나 한 줄 단위의 `sed`를 사용하고, `git diff`를 확인하세요.
- **`x2recomp`를 `head`로 파이프하지 마세요.** SIGPIPE가 도중에 멈추게 해서 망가진
  `gen/`이 남습니다.
- **큰 로그 검색.** 대화형 셸의 `grep`은 바이너리 바이트가 섞인 큰 로그에서 아무
  말 없이 아무것도 출력하지 않을 수 있습니다. `/usr/bin/grep -a`를 사용하세요.
- **빌드 간 스크린샷 비교.** 동영상이나 시간 기반 페이드가 있는 attract mode
  프레임은 실행마다 달라집니다. 먼저 같은 빌드를 두 번 실행하고, 둘 사이에서
  일치하는 프레임만 비교하세요.

## 스위치 {#switches}

환경 변수이며, 시작 시 한 번 읽습니다. Android에서는 게임 폴더의 `x2.env`에
넣으세요(한 줄에 `KEY=VALUE` 하나). 로그는 태그 `x2`로 logcat에 출력됩니다.
RetroArch core는 `X2_RENDERER`, `X2_BB_SCALE`, `X2_HD`, `X2_FPS`, `X2_PAD`, `X2_TOUCH`,
`X2_TOUCH_BUTTONS`, `X2_LOG`를 `x2.env` 대신 Core Options에서 가져옵니다.

| 변수 | 효과 |
|---|---|
| `X2_LOG=0..3` | 로그 수준(-v/-vv/-vvv와 동일) |
| `X2_ACP=932` / `1252` | 게임이 보는 ANSI 코드 페이지: KOF 2002 UM과 Gouketsuji는 932(Shift-JIS, 캐비닛의 일본어 Windows와 동일), 나머지는 1252(Latin-1)(`cp932.c`) |
| `X2_SHOT=f1,f2,...` `X2_SHOT_PATH=x.png` `X2_SHOT_EXIT=1` | 프레임을 PNG로 저장 |
| `X2_SHOT_WINDOW=1` | 스크린샷이 창을 캡처(오버레이 포함, GL 전용) |
| `X2_STATE_AT=s600,l900,...` | 프레임 수가 각 숫자에 도달하면 스테이트를 저장(`s`)하거나 불러옴(`l`)(플레이어) |
| `X2_STATE_PATH=file` | 플레이어의 스테이트 파일(기본값: 데이터 폴더의 `states/<game>.state`) |
| `X2_FPS=1` | FPS 오버레이를 켠 상태로 시작 |
| `X2_FRAME_CLOCK=0` | 게스트의 시계(QueryPerformanceCounter, timeGetTime, GetTickCount)를 그냥 실제 시간으로. 기본값에서는 Present 사이마다 최소 1/60 초씩 진행하므로, 게임 자체의 프레임 리미터가 런타임의 페이싱과 어긋나지 않습니다 |
| `X2_WAKE_ALL=1` | 대기 가능한 객체의 모든 변경(SetEvent, ReleaseSemaphore, ...)이 대상 지정 깨우기 이전처럼 대기 중인 모든 스레드를 깨움(A/B 비교) |
| `X2_RING_SPILL=0` | Vulkan: 가득 찬 업로드 링이 새 링으로 넘어가는 대신 (이전처럼) GPU를 기다림 |
| `X2_HEAP_MID=0` | libretro core(ELF): 4-256 KB 블록을 인스턴스의 해제 가능한 크기별 청크 대신 시스템 할당자에서 가져옴(A/B) |
| `X2_TOUCH=0/1` | 화면 터치 패드 끄기 / 켜기 |
| `X2_TOUCH_BUTTONS=neogeo` / `1=a,2=c,5=b,6=d` | 터치 패드 버튼: 지정하지 않으면 게임의 배치, `neogeo`는 A B C D를 한 줄로(SSF4 제외), 또는 슬롯 1-4(윗줄)와 5-8(아랫줄)이 각각 `X2_PAD`처럼 키를 누름 |
| `X2_PAD=south=b,east=ab,...` | 게임패드 버튼(south east west north l1 r1 l2 r2 l3 r3 back start misc p1-p4, SDL에 매핑이 없는 컨트롤러는 b0-b31) → 캐비닛 버튼(a-f 중 어느 것이든 = KOF의 A-F, 1-6 = 캐비닛 SHOT1-6, t 테스트, v 서비스, k 코인(길게 누르면 테스트), s 스타트, `-`는 없음. 게임마다 기본값이 있고, 모든 게임에서 back = k, start = s). `runtime/src/padmap.h`와 [조작](Controls.md#cabinets-and-arcade-encoders) 참고 |
| `X2_PLAYER1=<name>` / `X2_PLAYER2=<name>` | 각 플레이어가 사용하는 컨트롤러를 이름으로 지정(대소문자 무시, 한 이름이 다른 이름을 포함하면 일치. `x2-player --list-pads`가 목록을 보여 줌), 없으면 `keyboard`. 지정하지 않았거나 연결되지 않았으면 첫 번째 / 두 번째로 연결된 컨트롤러. SDL 플레이어 전용(RetroArch는 컨트롤러를 포트에 직접 할당함) |
| `X2_PAD2=...` | 플레이어 2의 배치(두 번째 컨트롤러, 키보드 플레이어 2 키), 게임 기본값 위에 `X2_PAD`와 같은 문법으로 적용. 지정하지 않으면 플레이어 2는 `X2_PAD`를 사용 |
| `X2_KEYS=1west=KeyQ,2start=Enter,...` | 키보드 키(독립형 플레이어): `<player 1 or 2><action>=<key>`, 동작은 up down left right start coin과 패드 버튼 south east west north l1 r1 l2 r2 l3 r3(이 경우 `X2_PAD`가 지정한 것을 누름). 키는 브라우저가 부르는 이름(KeyboardEvent.code: KeyA, Digit1, ArrowUp, Numpad4, Semicolon), `-`는 없음. [컨트롤](Controls.md)의 기본값 중 개별 항목을 바꿉니다 |
| `X2_PADLOG=1` | 컨트롤러 버튼의 각 변경과 그것이 캐비닛에서 누르는 버튼을 기록: RetroArch core는 프런트엔드가 보고하는 방향과 RetroPad 버튼을, 독립형 플레이어와 Android 앱은 SDL 게임패드 버튼(south, west, l1, l2 ...)과 컨트롤러 이름을 기록(버튼을 옮기는 리매핑을 찾고, `adb shell getevent -lt`와 비교해 프런트엔드가 나누거나 버린 입력이나 움직임을 찾음) |
| `X2_INPUT="600:c,606:-,700:s"` | 스크립트 입력(c 코인, s 스타트, udlr, a b x y 5 6 = 캐비닛 SHOT1-6(KOF: A C - B D -), t 테스트, v 서비스, p F9 캡처. 대문자 C S U D L R A B X Y = 플레이어 2) |
| `X2_DRAWLOG=<frame>[-<last>]` | 해당 프레임의 모든 draw를 기록(GL: `X2_DRAWLOG_VERTS=<n>`으로 각 draw의 처음 n개 정점을 float와 hex로, `X2_DRAWLOG_PX=x,y[,x,y...]`로 각 draw 후 최대 4개의 대상 픽셀을 glReadPixels가 읽는 값으로 보고, 기본값 640,360) |
| `X2_SHADERLOG=<id>` / `X2_DUMPTEX=<id>[@frame]` `X2_DUMPDIR=dir` | 변환된 shader 출력 / 텍스처 덤프(`tex<id>-f<frame>.png`) |
| `X2_SHADER_DUMP=<dir>` | 게임이 만드는 모든 shader를 저장(`<hash>.vs.tok` / `.ps.tok`). `build/tools/shadertest <glsl\|essl\|msl> <dir> <out>`이 이를 모두 오프라인으로 변환(msl: 각각 Metal 컴파일러로 검사). 게임 데이터이므로 절대 커밋하지 마세요 |
| `X2_GLPROF=1` / `X2_UPLOADLOG=1` | 명령 유형별 재생 시간 / 텍스처+버퍼 업로드 로그 |
| `X2_PACELOG=1` | 120 프레임마다 프레임 페이싱(깨어남 간격, 프레임당 게스트 작업). Vulkan은 100 ms를 넘는 재생 프레임도 기록(`X2_PACELOG=<ms>`: 그 시간 초과, 초당 최대 하나)하며, GPU의 이전 프레임 대기 시간, 명령 유형별 시간, 업로드 MB, 링 flush를 함께 기록. Metal은 2 ms를 넘은 모든 pipeline을 그 안의 shader 컴파일 또는 대기 시간과 함께 기록(Vulkan은 항상 기록) |
| `X2_MTL_EARLY=0` | Metal: 게임이 shader를 만들 때 백그라운드 배치로 컴파일하는 대신, 필요한 첫 draw에서 하나씩 컴파일(처음 플레이할 때 최대 2 초의 shader 컴파일 멈춤이 측정된 이후 배치가 기본값) |
| `X2_MTL_COLD=1` | Metal: 실행마다 shader 진입점에 고유한 이름을 붙여, 처음 플레이할 때처럼 macOS의 shader 캐시가 적중하지 않게 함. `X2_PACELOG=1`(2 ms를 넘는 각 pipeline과 그 shader 시간, 120 프레임당 합계)과 함께 쓰면 새 플레이어가 겪는 상황을 측정 |
| `X2_PREBUILD=0` | Vulkan: 없는 pipeline을 각 draw에서 하나씩 빌드. 기본값에서는 pipeline이 없는 draw가 프레임의 나머지를 스캔해 기록된 상태로부터 다른 draw의 pipeline을 예측하고, 없는 것을 worker 스레드에서 함께 빌드(한 장면의 멈춤이 한 번으로 줄어듦. Mali는 어차피 하나씩 컴파일함) |
| `X2_DXT_GPU=0` / `X2_LAZY_UPLOAD=0` | Vulkan: DXT 텍스처를 다시 CPU에서 디코딩(기본값: S3TC가 없는 GPU를 위해 GPU에서) / 모든 텍스처를 즉시 업로드(기본값: 아직 어떤 draw도 읽지 않은 텍스처로의 업로드는, 프레임당 몇 MB씩, 무언가 읽을 때까지 대기) |
| `X2_DXT_CHECK=1` | Vulkan: GPU가 디코딩한 각 DXT 텍스처를 다시 읽어 CPU 디코더와 비교하고, 다른 texel을 기록("dxt check: ..."). 느림 |
| `X2_GPUTIME=1` / `=2` | 프레임당 / 렌더 타깃 pass당 GPU 시간(timer query. Metal: `=1`만, command buffer 시간에서) |
| `X2_AB=<frames>` `X2_AB_TEST=pipeline\|mediump` | `<frames>`마다 실험 하나를 번갈아 적용. 그러면 `X2_GPUTIME=1`과 `X2_PACELOG=1`이 같은 장면의 양쪽 절반을 보고 |
| `X2_PROF=<secs>` `X2_PROF_OUT=file` | 런타임 스레드의 샘플링 프로파일러(1 ms). 오프셋은 strip되지 않은 `typex2_libretro_android.so.sym`으로 해석 |
| `X2_PROF_SLOW=<ms>` | `X2_PROF`와 함께: 게스트 작업이 `<ms>` 이상 걸린 각 프레임에서 게스트 스레드가 가장 많이 머문 주소를 기록(가끔 생기는 긴 프레임) |
| `X2_CSPROF=1` | 스레드가 가장 오래 기다리는 critical section과, 그때 소유자가 하던 일 |
| `X2_PIPELINE=0` | libretro: 한 프레임 진행 중 상태 대신 엄격한 lockstep(지연 한 프레임 감소, 게스트 + 재생 + GPU가 한 프레임을 넘으면 프레임 드롭) |
| `X2_REPLAY_THREAD=0` | libretro, Vulkan: 게임의 프레임을 별도 스레드 대신 `retro_run` 안에서 재생(기본값은 별도 스레드: 재생이 RetroArch의 비디오와 오디오 대기와 겹침) |
| `X2_LIMITER=1` | libretro, Gouketsuji: 게임 자체의 프레임 리미터를 유지(기본값에서 core가 끔: RetroArch의 클럭과 어긋나기 때문) |
| `X2_PS_MEDIUMP=0` | GLES: 완전 정밀도 pixel shader(기본값 fp16) |
| `X2_DXT565=0` | S3TC가 없을 때 불투명 DXT1을 RGB565 대신 RGBA8로 디코딩 |
| `X2_PRIO=0` | 게임의 SetThreadPriority를 무시(기본값: HIGHEST / TIME_CRITICAL 스레드가 빠른 코어를 받음) |
| `X2_WORKERS=little` | 다른 게스트 스레드를 리틀 코어에 둠 |
| CMake `-DX2_ASAN=ON` | 런타임에 AddressSanitizer 적용 |
| `X2_BT=<secs>` `X2_PEEK=addr,...` | 주기적인 게스트 backtrace(각 스레드가 잡고 있거나 기다리는 critical section과, 기다리는 section의 소유자 포함) / 메모리 엿보기 |
| `X2_TRACE_READS=1` | 파일 읽기 기록(오프셋을 `arc locate`로 파이프) |
| `X2_CALL="addr:args"` (+ `X2_POKE`, `X2_CALL_DELAY`) | 게스트 함수 호출 |
| `X2_GIL=1` | 게스트 스레드를 직렬화 |
| `X2_RENDERER=gl` / `metal` / `vulkan` | 렌더러. Linux와 Windows: 독립형 플레이어와 RetroArch core 모두 기본값 Vulkan(core는 Vulkan 함수를 RetroArch에서 가져오므로(`X2_VK_LOAD`) Vulkan 드라이버가 없는 컴퓨터에서도 로드되며, 그 경우 core 옵션 Renderer를 OpenGL로 설정하면 GL을 유지). `gl`은 OpenGL 3.3을 선택. Android: 기본값 Vulkan(`gfx/gfx_vk.c`, Vulkan 1.3, `gfx/glsl_spv.c`가 SPIR-V로 컴파일한 shader. 앱과, RetroArch의 Vulkan 드라이버를 통한 RetroArch core. driver switching이 켜져 있으면 core가 스스로 전환). `gl`은 OpenGL ES를 선택(Vulkan 1.3이 없으면 앱도 이것으로 폴백). macOS: 기본값 Metal(`gfx/gfx_metal.m`, 독립형 앱. Metal 디바이스가 없으면 GL), `gl`은 OpenGL 3.3. Vulkan: `X2_GPUTIME=1`(프레임당 GPU ms), `X2_PS_MEDIUMP=0`, `X2_DXT565=0`은 GL과 같음. Vulkan과 Metal도 FPS와 터치 오버레이를 그림. Metal: 결정적인 회귀 프레임이 GL과 픽셀 단위로 일치. `X2_DRAWLOG`, `X2_DUMPTEX`(BGRA8 / R8), `X2_SHADERLOG`(MSL 출력), `X2_UPLOADLOG`가 동작 |
| `X2_VK_VALIDATE=1` | Vulkan, 독립형 플레이어(Windows, Linux, Android 앱): Khronos의 validation layer를 synchronisation validation과 함께 사용하며, 메시지를 우리 로그에 기록("vulkan validation ...". 메시지 id마다 최대 3회, 전체 500개). layer가 필요: Windows / Linux에서는 [Vulkan SDK](https://vulkan.lunarg.com/sdk/home), Android에서는 `libVkLayer_khronos_validation.so`(Khronos의 `android-binaries` 릴리스)를 `run-as`로 데이터 폴더에 복사한 debug 앱과 `settings put global enable_gpu_debug_layers 1`, `gpu_debug_app com.typex2.recomp.dev`, `gpu_debug_layers VK_LAYER_KHRONOS_validation`(끝나면 세 가지를 삭제). 몇 배 느려짐 |
| `X2_VSYNC=1` / `X2_NOPRESENT=1` | vsync 출력 / 출력하지 않음(headless 실행, 숨겨진 창. 무음으로 하려면 `SDL_AUDIO_DRIVER=dummy` 추가) |
| `X2_BB_SCALE=n` | backbuffer를 n배로 렌더링(기본값: 1280×1024에 맞는 가장 큰 배수이므로 640×480 게임은 2배. Gouketsuji는 자체 해상도로 스프라이트를 만들기 때문에 1배) |
| `X2_HD=0` / `=1` | Type X2 게임을 SD 모드(640×480) 또는 HD(1280×720 / 1280×768)로. 기본값 HD, 단 Android의 Samurai Shodown: Edge of Destiny는 SD. 게임은 I/O 보드 기능 목록의 첫 번째 기능에서 HD를 판단하므로, SD에서는 에뮬레이션된 보드가 코인 입력을 먼저 나열. SSF4 AE, BlazBlue CT, Samurai Shodown EoD는 SD에서 4:3 화면을 배치하고, KOF XII(16:9), BlazBlue CS, Persona 4 Arena(5:3)는 와이드 화면을 레터박스 사이에 그리며, 프런트엔드는 그 띠만 보여 줌(`x2_picture_height`). KOF XIII는 1280×768만, 다른 게임은 640×480만 지원 |
| `X2_ASPECT=stretch` / `4:3` / `16:9` | 창 안에서 화면의 형태: 늘려서 채우기 또는 고정 형태. 기본값은 화면 자체의 형태(세 렌더러 모두, `gfx_present_fit`. RetroArch core는 제외: RetroArch 자체의 화면비 설정이 적용됨) |
| `X2_DISPLAY_MODE=640x480[@60]` | 전체 화면에서 디스플레이를 가장 가까운 모드로 전환(게임 해상도의 CRT). 기본값은 데스크톱의 모드 |
| `X2_EXCLUSIVE=0` | Windows, OpenGL: 디스플레이 모드를 고르지 않은 전체 화면을, 화면을 덮는 테두리 없는 창으로 (기본값: 데스크톱 모드의 독점 전체 화면. 오래된 AMD 드라이버는 테두리 없는 창에서 깜박입니다, [#19](https://github.com/PabloVSouza/typex2-recomp/issues/19)) |
| `X2_DISCORD=0` | Discord Rich Presence 끔 (데스크톱 플레이어: 기본적으로 Discord 데스크톱 앱을 실행 중인 플레이어의 프로필에, 그 로컬 소켓 / 파이프를 통해 게임과 플레이 시간이 표시됩니다. `discord.c`). 런처의 설정 → 일반에서 씁니다. `X2_NOPRESENT`로도 꺼짐 |
| `X2_FULLSCREEN=1` | `--game-lib` 없이 시작한 x2-player([런처](Launcher.md#playing-without-the-launcher) 참고): `-f`처럼 전체 화면으로 시작. 런처가 그 경우를 위해 보관하는 설정에 기록함 |
| `X2_DATA=<folder>` | 런처의 데이터 폴더. 런처와 `--game-lib` 없이 시작한 x2-player에 적용(플레이어는 `--data <folder>`도 받음). 기본값: 포터블, 선택한 폴더 또는 OS의 앱 데이터 폴더([데이터 폴더](Launcher.md#the-data-folder)) |
| `X2_SCENE_SCALE=<0.5-1>` | 선택 사항: GPU 작업을 줄이기 위해 게임 자체의 렌더 타깃과 depth buffer(3D 장면과 그 효과)를 원래 크기의 해당 비율로 렌더링. backbuffer 크기인 것(HUD, 전체 화면 pass)과 작은 것은 원래 크기를 유지. 테스트 태블릿에서 HD의 Samurai Shodown EoD: `0.75`이면 60 fps 유지(GPU 12.7 ms, 기존 16.5) |
| `X2_NO_S3TC=1` | DXT 텍스처를 CPU에서 디코딩(S3TC가 없는 GPU에서는 기본값) |
| `X2_FONT=file.ttc` | CoreText를 쓸 수 없는 곳에서 GDI 텍스트에 쓸 글꼴(기본값: Noto Sans CJK) |
| `X2_AUDIOLOG=1` | 2 초마다 오디오 피크 레벨 |
| `X2_AUDIO_DUMP=<file.wav>` | 게임이 믹싱하는 모든 것(사운드, 동영상, 음악)을 32비트 float 스테레오 WAV로 기록. 실행이 강제 종료되어도 읽을 수 있음. ffmpeg의 `astats`로 측정 |
| `X2_SOUNDFONT=<file.sf2>` | 게임 빌드에 포함된 것 대신 MIDI 음악(DirectMusic: Chaos Breaker)에 쓸 General MIDI SoundFont |
| CMake `-DX2_FN_TRACE=ON` / `-DX2_WATCH=ON` + `X2_WATCH=lo-hi` | 함수 진입 링 / 저장 watchpoint |
| CMake `-DX2_TSO=0/1/2` | ARM에서의 게스트 메모리 순서: 없음 / 완전한 TSO / release store만(Android 기본값) |
| CMake `-DX2_GEN_OPT=n` | 생성된 코드의 최적화 수준(Android 기본값 2, 데스크톱 1) |
