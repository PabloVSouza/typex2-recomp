<!-- translated from docs/Android-and-RetroArch.md at 94cebc6 -->

# Android와 RetroArch

> **2026-12-17 기준 번역입니다.** 이 페이지는 최신이 아닐 수 있습니다. 가장 정확한 최신 정보는 [영어 페이지](../Android-and-RetroArch.md)를 참고하세요. <!-- i18n-notice -->

## 빌드 {#building}

런타임에는 NDK가 필요합니다. 앱(Tauri로 빌드한 런처)에는 추가로 SDK, JDK, 그리고
Rust의 `aarch64-linux-android` 타깃이 필요합니다.

```sh
git clone -b release-3.4.20 --depth 1 https://github.com/libsdl-org/SDL.git third_party/SDL
git clone -b n7.1.1 --depth 1 https://git.ffmpeg.org/ffmpeg.git third_party/ffmpeg   # movies (optional)
tools/android/build_ffmpeg.sh third_party/ffmpeg third_party/ffmpeg-android
cmake -S . -B build-android -G Ninja -DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK/build/cmake/android.toolchain.cmake \
      -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-33
cmake --build build-android --target x2app packs typex2_libretro
# the app: its game side comes from build-android/app (X2_APP_NATIVE to use another folder)
cd launcher && ANDROID_HOME=... NDK_HOME=$ANDROID_NDK npx tauri android build --apk --target aarch64 [--debug]
```

- **타깃.**
  - `x2app`: 게임을 뺀 앱의 게임 쪽 부분: `build-android/app`에 있는 `libmain.so`,
    `libSDL3.so`, SDL의 Java activity.
  - `packs`: 게임마다 게임 팩 하나, `build-android/packs/x2-<size>-<entry>.so`.
  - `typex2_libretro`: core. 이름을 지정해야 합니다: 기본 타깃은 이를 다시 빌드하지
    않습니다. 빌드는 프로파일러용으로 strip하지 않은 `typex2_libretro_android.so.sym`도
    남깁니다.
- **Android 프로젝트**는 `launcher/src-tauri/gen/android`입니다. Tauri는 빌드할 때마다
  그 안의 `app/build.gradle.kts`를 다시 쓰므로, 앱 자체의 Gradle 설정은 루트의
  `build.gradle.kts`에 있습니다.
- **디버그 빌드**는 `com.typex2.recomp.dev`로, 릴리스 앱과 나란히 설치됩니다. 릴리스
  빌드는 `X2_KEYSTORE`와 `X2_KEYSTORE_PASSWORD`가 설정되어 있으면(CI) 서명됩니다.

## 기기의 게임 {#games-on-the-device}

- **폴더.** 각 게임은 `<Game>.x2`라는 이름의 자체 폴더에 있습니다. 예:
  `ROMs/arcade/The King of Fighters XIII.x2/game.exe`.
- **`x2.env`.** 게임 폴더의 이 파일에는 `KEY=VALUE` 줄이 들어 있습니다. 이 줄들은
  패드 배치나 `X2_FPS=1` 같은 `X2_*` 스위치를 설정합니다. 앱이 각 게임의 설정으로 이
  파일을 씁니다.
- **로그**는 태그 `x2`로 logcat에 기록됩니다.

## 앱 {#the-app}

**Type X2**(`com.typex2.recomp`)는 Android용으로 빌드한 런처입니다. 게임 코드는 들어
있지 않습니다: 각 게임의 코드는 컴퓨터에서 빌드한 **게임 팩**으로 제공됩니다.

<table>
  <tr>
    <td><img src="../images/android-library.jpg" width="400" alt="Android 앱의 라이브러리"></td>
    <td><img src="../images/android-game.jpg" width="400" alt="Android 앱의 게임 페이지"></td>
  </tr>
  <tr>
    <td><img src="../images/android-settings.jpg" width="400" alt="화면 설정: FPS 카운터, 렌더 배율, 터치 패드와 터치 버튼"></td>
    <td><img src="../images/android-controls.jpg" width="400" alt="조작 설정: 배치 프리셋과 각 버튼의 지정"></td>
  </tr>
</table>

1. 릴리스 페이지에서 **앱을 설치**합니다(`typex2-android.apk`). 처음 시작할 때
   "모든 파일 접근"을 허용하세요: 앱은 ROMs 폴더를 읽고 각 게임의 `x2.env`를 씁니다.
   0.2.0보다 오래된 Type X2 앱을 쓰고 있었다면 먼저 제거하세요: 새 앱은 릴리스 키로
   서명되어 있어서 Android가 기존 앱 위에 설치하지 않습니다(세이브와 설정은 게임
   폴더에 있습니다).
2. 컴퓨터에서 **팩을 만듭니다**: 런처에서 내보내기 → **Android 앱용 게임 팩**을
   소유한 게임으로 선택합니다.
3. **보냅니다:** 기기를 연결한 상태(USB 디버깅 켜짐)에서 내보내기 → 최근 내보내기 →
   **기기로 보내기**. 또는 `x2-*.so` 파일을 기기 내부 저장소의 `TypeX2/packs`에 직접
   복사합니다.
4. **앱을 엽니다.** 앱이 팩을 설치하고, ES-DE의 ROMs 폴더(`ROMs/arcade`, 또는 ES-DE의
   ROM 디렉터리 설정)에서 게임을 찾아 목록으로 보여 줍니다. 아직 플레이할 수 없는
   게임도 *아직 지원 안 됨*으로 표시됩니다.

- **게임 페이지:** 플레이, FPS 카운터, 렌더 배율, 화면 터치 패드(자동, 항상, 사용 안
  함), 패드 배치, 추가 `X2_*` 스위치. 설정은 게임의 `x2.env`에 저장됩니다.
- **ES-DE에서** 실행하면 같은 설정으로 게임이 바로 시작됩니다: ES-DE가 앱의 게임
  activity를 실행합니다(`es_find_rules.xml`).
- **게임이 실행되는 방식:** SDL의 activity 안에서 자체 프로세스로 실행됩니다.
  `libmain`이 실행 파일로 게임을 식별하고, 앱의 비공개 저장소에서 팩을 불러옵니다. 이
  곳은 APK 외에 Android가 코드를 불러오는 유일한 장소입니다.
- 런타임 수정 후 **게임을 업데이트**하려면 앱을 다시 설치할 필요 없이 새 팩을 보내면
  됩니다.

## RetroArch core {#the-retroarch-core}

1. `typex2_libretro_android.so`를 공유 저장소의 `RetroArch/downloads/`에 복사하거나,
   런처에 맡기세요: 기기를 연결한 상태(USB 디버깅 켜짐)에서 내보내기 → 최근 내보내기 →
   **기기로 보내기**.
2. RetroArch에서: *Load Core → Install or Restore a Core*를 선택한 다음 파일을
   고릅니다. Android는 RetroArch 자체 데이터 폴더에서만 core를 불러옵니다.

설정과 제한:
- **설정**은 *Quick Menu → Core Options*에 있으며, 앱이 게임 페이지에서 제공하는 것과
  같습니다: 렌더러, 렌더 배율, FPS 카운터, 버튼 배치(게임 기본값 또는 8버튼 스틱),
  화면 터치 패드, 터치 버튼(이 프로젝트의 배치, Neo Geo 또는 버튼별 사용자 지정),
  로그 상세 수준. 각 게임은 자체 설정을 유지합니다: core는 모든 변경을
  `<saves>/typex2/<game>.opt`에 저장하고 게임이 시작될 때 불러오므로(한 번도 바꾸지
  않은 게임은 기본값), RetroArch의 "Save Game Options"가 필요 없습니다. core는 앱의
  설정을 읽지 않습니다: `x2.env`에서는 디버깅 스위치만 계속 적용됩니다. 렌더러, 렌더
  배율, 로그 상세 수준은 다음 시작 때 적용되고, 나머지는 즉시 적용됩니다. RetroArch
  1.15 이상이 필요합니다(이전 버전은 모든 게임에 설정 하나만 유지합니다).
- **터치 패드.** core는 앱과 같은 터치 패드를 화면 가장자리까지 그립니다. 이를 쓰려면
  RetroArch 자체 오버레이를 끄세요(*Settings → On-Screen Display → On-Screen
  Overlay*). *Automatic*에서는 화면을 터치하면 나타나고, 컨트롤러 버튼을 누르면
  숨겨집니다.
- **비디오.** core와 앱은 Vulkan 1.3(대부분 2022년 이후, Android 13 이상의 기기)으로
  렌더링합니다. "Allow driver switching"(Settings → Drivers)이 켜져 있으면(기본값)
  RetroArch가 스스로 `vulkan` 드라이버로 전환합니다. 오래된 기기는 대신 OpenGL ES를
  씁니다: 앱은 Vulkan 1.3이 없으면 스스로 전환하고, RetroArch에서는 비디오 드라이버를
  `gl`로, core 옵션 Renderer를 OpenGL로 설정하세요. 두 렌더러는 같은 것을 그리지만,
  같은 GPU에서 OpenGL ES가 보통 더 느립니다.
- **클럭.** RetroArch의 프레임 루프가 게임의 시간을 맞추므로 일시 정지, 빨리 감기,
  슬로 모션이 동작합니다.
- **세이브 스테이트**는 게임의 한 실행 안에서, 저장한 화면에서 동작합니다
  ([세이브 스테이트](Save-States.md)). 되감기(rewind)나 run-ahead는 없습니다. 리셋
  (Quick Menu → Restart)은 Vulkan과 OpenGL 모두에서 게임을 다시 시작합니다.
- **게임 전환.** 게임을 닫고(Quick Menu → Close Content) 다른 게임을 불러오면 되며,
  다시 시작할 필요가 없습니다. 닫은 게임은 메모리를 거의 모두 돌려주며, 1-3 MB는
  RetroArch를 종료할 때까지 남습니다. ES-DE에서 실행한 경우 RetroArch는 게임을 닫으면
  종료됩니다(Settings → User Interface → "Quit on Close Content"와 같은 동작).
- **지연.** 프레임 하나가 진행 중입니다: RetroArch가 프레임 N을 보여 주는 동안 게임은
  프레임 N+1을 계산하며, 기판의 드라이버와 같습니다. `X2_PIPELINE=0`은 lockstep으로
  실행합니다(지연이 한 프레임 줄지만, 한 프레임의 작업이 16.7 ms를 넘으면 프레임이
  떨어집니다).
- **리맵.** RetroArch의 리맵은 FinalBurn Neo와 같은 방식으로 동작합니다: 배치 하나를
  공유하려면 `remaps/FinalBurn Neo/FinalBurn Neo.rmp`를 `remaps/Type X2/Type X2.rmp`로
  복사하세요(`input_libretro_device_p1/p2 = "1"`과 함께). 게임별 버튼 배치:
  [조작](Controls.md).
- **두 버튼 동시 입력**(세이빙 어택, 잡기, KOF의 AB / CD). Android는 앱에 컨트롤러
  이벤트를 하나씩 넘기며, RetroArch의 기본값인 *Settings → Input → Input Block
  Timeout* 0에서는 같은 순간에 누른 두 번째 버튼이 1-2프레임 늦게 core에 도착합니다:
  그러면 SSF4는 MP와 MK를 별개의 두 입력으로 봅니다. 2 ms로 설정하세요
  (`retroarch.cfg`의 `input_block_timeout = "2"`). 독립 실행형 앱은 이 설정 없이도 둘을
  함께 읽습니다.

## ES-DE {#es-de}

1. `tools/es-de/android/es_systems.xml`의 `<system>` 블록을
   `ES-DE/custom_systems/es_systems.xml`에 복사합니다.
2. `es_find_rules.xml`을 `ES-DE/custom_systems/`에 복사합니다.
3. 각 Type X2 게임에서 "Alternative emulator"를 설정합니다.

이 블록은 내장 Arcade 시스템을 대체합니다. MAME / FBNeo 명령을 유지하면서
"Type X2 recomp (Standalone)"와 "Type X2 (RetroArch)"를 추가합니다. 기본값은 여전히
MAME이므로 3단계가 필요합니다.

## 타일 기반 GPU(Mali)에서의 성능 작업 {#performance-work-on-tile-based-gpus-mali}

각 변경은 테스트 태블릿인 Samsung Galaxy Tab A11(8 GB / 128 GB, Mali-G57 MC2;
[테스트 기기](Hardware.md#test-devices) 참고)에서 `X2_AB`로 측정했습니다. 게임이
스테이지를 무작위로 고르기 때문에, `X2_AB`는 두 변형을 같은 세션에서 실행합니다.

| 변경 | 효과 |
|---|---|
| 프레임 하나 진행 중(core) | 가장 큰 개선: 무거운 장면에서 늦은 프레임이 60개 중 37-59개에서 7-9개로 줄었습니다. |
| 알파 테스트는 필요한 shader 변형에서만 | early-Z 유지: SSF4 대전 GPU 프레임당 15.0 → 11.6 ms. |
| fp16 픽셀 shader | 대전에서 2.5-4 %, 가벼운 장면에서 ~10 %. |
| S3TC가 없을 때 불투명 DXT1을 RGB565로 | 업로드 크기와 메모리가 절반. |
| `SetThreadPriority` 반영 | HIGHEST / TIME_CRITICAL 게스트 스레드가 빅 코어에서 실행됩니다. |
| 프레임당 예산을 넘는 텍스처 업로드를 지연 | 로딩 멈춤이 줄어듦. |
| BGRA8을 스왑 없이 업로드하고 샘플링할 때 swizzle; 원본에서 `UpdateTexture` | BlazBlue의 최악의 멈춤 ~430 → ~230 ms. |
| 자주 쓰는 루틴을 네이티브로(zlib, 스프라이트 RLE, 채우기) | 로딩이 짧아짐. |
| 생성 코드에 ThinLTO(`X2_GEN_LTO`, Android에서 켜짐) | 게스트 함수가 생성된 파일 사이에서 인라인됩니다. 무거운 스테이지에서 Climax의 게임 스레드: 프레임당 15.3-17.5 → 10.8-13.2 ms; SSF4는 약 1.5 ms 감소. |
| 간접 호출에 호출 지점별 캐시(`X2_ICALL`); import를 코드 테이블보다 먼저 디스패치 | 가상 호출과 초당 약 100만 회의 import 호출(Climax)에서 27 MB 테이블 조회를 없앰: 게임 스레드의 `x2_lookup` 4.2 % → 사라짐. |

### 측정 {#measuring}

| 스위치 | 보여 주는 것 |
|---|---|
| `X2_PACELOG=1` | 2 s마다: retro_run 간격, 가장 느린 게스트 프레임("guest work max"), 가장 느린 replay. |
| `X2_PROF=1` `X2_PROF_OUT=<file>` | 초당, 스레드별 샘플링 프로파일. 오프셋은 `.sym` 파일로 심볼화합니다. |
| `X2_PROF_SLOW=<ms>` | `X2_PROF`와 함께: `<ms>`보다 느린 각 프레임에서 게임 스레드가 한 일. |
| `X2_GPUTIME=1` / `=2` | 프레임당 / 패스당 GPU 시간. |
| `X2_CSPROF=1` | 락 경합. |

태블릿이 깨어 있고 잠금 해제된 상태에서만 측정하세요: 잠겨 있거나 대기 상태일 때는
성능이 제한됩니다. `dumpsys window | grep isKeyguardShowing`으로 확인하세요.
