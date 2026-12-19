<!-- translated from docs/Architecture.md at dbe9f70 -->

# 아키텍처

> **2026-12-18 기준 번역입니다.** 이 페이지는 최신이 아닐 수 있습니다. 가장 정확한 최신 정보는 [영어 페이지](../Architecture.md)를 참고하세요. <!-- i18n-notice -->

```
game.exe ──x2recomp──► games/<id>/gen/*.c ──clang──► x2gen_<id> (objects) ─┬─► x2-<id> (desktop executable)
                                                                           ├─► x2-<size>-<entry>.so (game pack for the Android app)
runtime/ (C): memory, threads, Win32/D3D9/DSound/DirectShow,               └─► typex2_libretro (all games)
              JVS I/O, GL renderer; SDL3 or libretro platform layer
```

## Recompiler (`recompiler/`, Rust, Capstone) {#recompiler-recompiler-rust-capstone}

1. **탐색(Discovery)** (`discover.rs`). 진입점, export, 재배치된 코드 포인터,
   알려진 테이블 패턴에서 시작하는 재귀 하강으로 모든 함수를 찾습니다.
   - MSVC CRT `_trandisp` 디스크립터는 진입점이 됩니다.
   - 알려진 함수 사이의 빈 공간은 후보로서 각각 한 번씩 시도합니다.
   - 그래도 탐색이 놓친 코드는 실행 중에 "jump to unknown guest address"로
     나타납니다. `--entry 0xADDR`를 넘기거나, 탐색에 그 패턴을 가르치세요.
2. **리프팅(Lifting)** (`lift.rs`, SSE와 MMX는 `lift_vec.rs`). 각 x86 함수는 C 함수 하나가 됩니다.
   - **레지스터와 플래그.** 범용 레지스터와 EFLAGS는 C 지역 변수이며,
     컴파일러가 쓰이지 않는 플래그 계산을 제거합니다.
   - **FPU와 벡터.** x87은 double로 모델링하고, SSE와 MMX는 union을 사용합니다.
   - **호출.** 직접 호출은 C 호출이고, 간접 호출은 런타임의 디스패처를 거칩니다.
3. **플래그 분석** (`Lifter::analyze_flag_exports`):
   - *플래그 exporter*는 호출자가 그 플래그를 읽는 피호출 함수로, MSVC CRT x87
     헬퍼 등이 있습니다.
   - *플래그 importer*는 호출자가 설정한 플래그를 읽는 함수로, MSVC `/RTC`의
     `_RTC_CheckEsp` 등이 있습니다. 호출자는 호출 전에 플래그를 내보내고(spill),
     피호출 함수는 진입 시 다시 불러옵니다.
4. **네이티브와 패치.**
   - 바이트로 인식한 자주 쓰이는 라이브러리 루틴은 `runtime/src/natives.c`의
     C 버전으로 대체됩니다: zlib `inflate_fast`, 바이트 채우기, 그리고 BlazBlue의
     스프라이트 RLE 전개 루틴 두 개.
   - 바이트 패치는 SSF4의 프레임 리미터 spin처럼 런타임에서 잘못 동작하는 부분을
     고칩니다.
   - `--no-natives`는 대신 원래 코드를 리프팅합니다.
5. **출력**은 `games/<id>/gen/`에 저장됩니다: `funcs_*.c`, `funcs.h`, `table.c`,
   그리고 지원하지 않는 명령어를 나열한 `report.txt`. 데이터를 코드로 잘못 읽은 부분은
   그곳에 `outsb` / `insd` / `aas`로 나타나며 무해합니다.

`tools/lifttest`는 Unicorn을 기준으로 lifter를 차등 테스트합니다.

## 런타임 (`runtime/`, C11) {#runtime-runtime-c11}

| 부분 | 파일 |
|---|---|
| 게스트 메모리: 4 GiB 예약, PE 로딩, import 바인딩 | `mem.c`, `loader.c`(`hle_modules[]`가 DLL 이름을 테이블에 매핑) |
| 스레드, 동기화, 간접 호출용 디스패처 | `thread.c`, `dispatch.c`, `hle/k32_sync.c` |
| Win32 | `hle/k32_*.c`, `hle/user32.c`, `hle/gdi32.c`, ... |
| Direct3D 9, D3DX, effect | `hle/d3d9.c`, `hle/d3dx9.c`, `hle/d3dx_effect.c`, `gfx/fx.c` |
| shader 변환 | `gfx/sm3_glsl.c` (bytecode → GLSL / MSL / Vulkan GLSL), `gfx/d3dasm.c`(어셈블리, ps_1_x → ps_2_0), `gfx/hlsl_glsl.c`(HLSL 소스), `gfx/glsl_spv.c`(Vulkan GLSL → SPIR-V, 외부 컴파일러 없음) |
| 고정 기능 파이프라인 | `gfx/ffp.c`: FVF → 정점 선언, 정점 형식과 텍스처 스테이지 상태 → 생성된 vs_2_0 / ps_2_0 bytecode(`hle/d3d9.c`에서 상태별로 캐시). 그 상수는 예약된 레지스터(c248-c252, ps c222)에 있으며, 게임 자체의 다음 shader draw 전에 게임의 원래 값으로 복원됩니다 |
| 렌더러 | `gfx/gfx_gl*.c`: 게스트가 프레임마다 기록한 명령을 플랫폼 스레드에서 재생 |
| 사운드, 동영상 | `hle/dsound.c`, `hle/dmusic.c`(MIDI 음악), `hle/xact.c`, `hle/dshow.c`, `video_ffmpeg.c` |
| 입력 | `jvs.c`(보드), `padmap.c`(패드, `X2_PAD`, `X2_INPUT`) |
| 프런트엔드 | `platform_sdl.c`(독립형), `platform_libretro.c`(core), `boot.c`(공통 시작 처리) |
| 프로파일링 | `prof.c`(`X2_PROF`), 플랫폼 계층의 페이싱 / GPU 타이머 |

HLE 함수는 하나의 패턴을 따릅니다.
- 시그니처는 `static void Name(X2Cpu *c)`;
- 인수는 `ARG(n)`으로 읽고, 결과는 `RET(v)`로 반환;
- 모듈의 `X2Hle` 테이블에 stdcall 인수 개수와 함께 등록.

## 스레드와 프레임 {#threads-and-frames}

- **게스트 스레드.** 모든 게스트 스레드는 호스트 스레드이며, 병렬로 실행됩니다.
- **프레임.** 게임의 메인 스레드가 각 프레임을 기록합니다. 독립형 앱에서는 플랫폼
  스레드가 렌더러(Metal, Vulkan 또는 GL)로 이를 재생합니다. core에서는
  `retro_run`이 재생과 게스트 클럭을 모두 담당하며, 한 프레임이 진행 중인 상태를
  유지합니다. RetroArch가 프레임 N을 보여 주는 동안 게스트는 프레임 N+1을 계산합니다.
- **세션 종료.** 게스트 스레드는 해체할 수 없습니다. libretro unload 시 스레드는
  다음 import 호출에서 대기(park)합니다. 게스트 공간은 접근할 수 없도록 다시
  매핑되고(페이지 해제), ELF 플랫폼에서는 4 KB 이상의 heap 블록도 마찬가지입니다
  (`heap.c`, core는 `--wrap=malloc,...`로 링크). 대기 중인 스레드가 그 영역에
  접근하면 fault가 나고 그대로 대기 상태로 남습니다.
- **게임 전환.** 런타임의 상태는 전역이므로, 첫 번째 이후의 각 게임은 core
  라이브러리의 새 인스턴스에서 실행되며(Android: `ANDROID_DLEXT_FORCE_LOAD`,
  그 외에는 임시 사본), RetroArch가 불러온 인스턴스의 `retro_*` 진입점이 그쪽으로
  전달합니다.
- **리셋.** 마찬가지로 게임은 새 인스턴스에서 다시 시작합니다. RetroArch는 리셋해도
  비디오 컨텍스트를 유지하므로, 실행 중인 인스턴스가 먼저 Vulkan 객체를 파괴하고
  그 메모리를 해제하며(`gfx_vk_release`), 새 인스턴스는 컨텍스트를 요청하는 대신
  이를 넘겨받고, 교체된 인스턴스는 RetroArch의 컨텍스트 콜백을 새 인스턴스로
  전달합니다.

## 세이브 스테이트 {#save-states}

`savestate.c`. 플레이어 관점의 설명은 [세이브 스테이트](Save-States.md)에 있습니다.

- **스테이트에 담기는 것.** 생성된 코드는 모든 호출 전후로 게스트 레지스터를 스레드의
  `X2Cpu`에 내보내므로, import 호출 시점의 스레드 게스트 상태는 `X2Cpu`와 게스트
  메모리입니다. 스테이트에는 다음이 담깁니다.
  - 할당된 모든 게스트 페이지, 영역 맵과 heap 목록;
  - 각 스레드의 레지스터;
  - 핸들 테이블: 상태를 포함한 event, mutex, semaphore, 그리고 경로와 오프셋을
    포함한 파일;
  - COM 객체의 참조 카운트;
  - D3D9 디바이스의 상태, DirectSound 버퍼의 재생 상태, 게스트 클럭.
- **담을 수 없는 것.** 스레드가 들어가 있는 각 게스트 함수는 호스트 스택 위의 C
  프레임입니다. 따라서 스테이트는 호스트 스택에 같은 생성 코드 프레임 체인(반환
  주소, 모듈 기준 상대값으로 비교)을 가진 스레드에만 복원됩니다. 핸들과 COM 객체
  뒤에 있는 호스트 객체(텍스처, 버퍼)도 저장되지 않으므로, 스테이트는 그것을 만든
  실행 안에서만 쓸 수 있습니다. 스테이트를 만든 뒤 해제된 객체는 한동안 보관되므로
  (`keep` 객체 최대 4096개, 게스트 메모리는 평소처럼 해제됩니다), 불러올 때 되살릴 수
  있습니다.
- **스레드 정지.** 모든 스레드는 재현 가능한 지점에서 멈춰야 합니다. 그렇지 않으면
  불러올 때 스테이트에 기록된 위치에서 스레드를 찾을 수 없습니다.
  - 프레임을 출력하는 스레드는 Present(`gfx_present`, 렌더러와 프런트엔드를
    기다리는 동안 포함)에서만 멈춥니다. 그 시점에 critical section을 잡고 있을 수
    있습니다.
  - 나머지 스레드는 그 스레드가 멈출 때까지 계속 실행됩니다. 그 스레드가 프레임을
    위해 다른 스레드를 필요로 할 수 있기 때문입니다. 그다음 각자 대기하는 지점에서
    section을 잡지 않은 채 멈춥니다.
  - section에 들어가려다 막힌 스레드는 멈춘 것으로 간주됩니다. 그 체인은 막히기 전에
    기록됩니다.
  - 불러오기는 각 스레드가 스테이트에 기록된 체인과 section에 도달할 때까지
    기다립니다. 다른 곳에 있는 worker는 이후 프레임에서 다시 시도합니다.
- **프런트엔드.** 플레이어는 worker 스레드에서 파일로 저장합니다(F5 / F7,
  `X2_STATE_AT`). core는 RetroArch의 스레드에서 메모리로 직렬화합니다. core는
  `SINGLE_SESSION`을 보고하며, 프레임 단위 스테이트(되감기, run-ahead)는 거부합니다.

## libretro core {#the-libretro-core}

- **링크.** 모든 게임의 생성된 코드는 심볼을 지역화한 하나의 오브젝트로 부분
  링크됩니다. 게임별 `X2GameTables` 디스크립터가 게임을 지정합니다.
- **게임 선택.** core는 전달받은 `game.exe`의 PE 헤더로 게임을 고릅니다.

## 제한 사항 {#limits}

- **세이브 스테이트**는 그것을 만든 실행 안에서, 같은 화면에서만 불러올 수 있으며,
  동영상 재생 중에는 불가능합니다(위 참고).
- **구조적 예외**(`RaiseException`, C++ `throw`)는 게스트로 전달되지 않습니다.
- **메모리 순서.** 게스트 스레드는 진짜로 병렬 실행됩니다. ARM에서는 공유(스택이
  아닌) 게스트 저장이 release store이므로(`X2_TSO=1`이면 load도 acquire), x86의
  순서에 의존하는 코드(게임의 spinlock)도 올바르게 동작합니다.
- Android의 **GDI 텍스트**는 stb_truetype을 사용합니다. 굵은 글꼴은 1픽셀만
  굵게 처리되므로 macOS(CoreText)보다 가늘게 보입니다.
- **D3DX effect:** `Get*Array`, 파라미터 블록, `CloneEffect`는 구현되어 있지 않으며,
  게임이 호출하면 이름을 밝힌 오류와 함께 멈춥니다.

게임별 문제는 각 게임의 페이지에 있습니다([게임 상태](Game-Status.md)).
