<!-- translated from docs/Building.md at 4f5b983 -->

# 소스에서 빌드하기

> **2026-12-18 기준 번역입니다.** 이 페이지는 최신이 아닐 수 있습니다. 가장 정확한 최신 정보는 [영어 페이지](../Building.md)를 참고하세요. <!-- i18n-notice -->

대부분의 플레이어에게는 필요 없습니다. [런처](Launcher.md)가 릴리스에서 모든 것을
빌드합니다. 이 페이지는 개발용입니다. checkout에서 recompiler, 런타임, 게임을
빌드하는 방법을 다룹니다.

## 데스크톱 (macOS, Linux, Windows) {#desktop-macos-linux-windows}

리컴파일러와 그 도구는 Rust입니다. 어느 시스템에서든 먼저 [rustup](https://rustup.rs)(stable)으로
설치하세요. CMake가 이들을 위해 cargo를 실행하므로 `cmake --build`는 예전처럼 전부 빌드합니다.
체크아웃 최상위에서 `cargo build --release`를 실행하면 Rust 프로그램만(`target/`에) 빌드합니다.

macOS:

```sh
brew install sdl3 ffmpeg ninja pkg-config     # unicorn too, for tools/lifttest
cmake -S . -B build -G Ninja
cmake --build build --target x2recomp
build/recompiler/x2recomp "<game dir>/game.exe" games/kof12/gen
cmake -S . -B build && cmake --build build
```

Linux(Ubuntu 24.04, 다른 배포판도 같은 패키지가 필요합니다): 패키지 목록은
[`.github/workflows/ci.yml`](../../.github/workflows/ci.yml)의 `linux` job을
참고하세요. 시스템에 SDL3가 없으면 고정된 릴리스에서 SDL3를 빌드합니다.

Windows: 같은 파일의 `windows` job에 나열된 패키지를 설치한 MSYS2의 CLANG64 환경과 rustup의
MSVC 툴체인을 사용합니다(CMake는 `%USERPROFILE%\.cargo\bin`에서 `cargo`를 찾습니다). Windows 포트는
CI에서 빌드되지만 아직 게임을 실행해 본 적은 없습니다.

게임은 `games/<id>/gen`으로 재컴파일됩니다: `kof12`, `kof13`, `kof13cl`(XIII
Climax), `kof98um`, `kofmira`, `ssf4ae`, `bbcs`, `bbct`(BlazBlue Continuum
Shift / Calamity Trigger). KOF '98 UM은 `launcher.exe`에서 시작하므로 x2recomp에
그 파일을 넘기세요. 런타임은 두 이름 중 어느 쪽이든 찾습니다. 생성된 코드는
절대 커밋하지 않습니다(게임의 코드이기 때문입니다).

빌드는 모든 `games/<game>/gen`마다 `build/x2-<game>`을 만들고, RetroArch core
`build/typex2_libretro.dylib` / `.so`(둘 중 하나를 건너뛰려면 `-DX2_LIBRETRO=OFF` /
`-DX2_STANDALONE=OFF`), 그리고 런처의 호스트인 `build/x2-player`
(`x2-player <game dir> --game-lib <library>`)를 만듭니다. `-DX2_GAMES_DIR=<folder>`는
`games/`가 아닌 다른 폴더에서 생성된 코드를 가져옵니다.
`-DX2_GEN_LTO=ON`은 생성된 코드를 ThinLTO로 빌드합니다(Android에서는 기본값이며,
게임 스레드 시간을 10-30 % 줄여 줍니다). 각 게임의 LTO 링크는 모든 코어와 몇 GB의
메모리를 쓰므로, 링크는 한 번에 하나씩 실행됩니다.

Chaos Breaker의 음악은 MIDI입니다. 그 빌드에는 General MIDI SoundFont
(GeneralUser GS, 32 MB)가 포함되며, CMake가 이를 `build/soundfont`에 한 번
다운로드하고 SHA-256으로 검증합니다. `-DX2_SOUNDFONT_FILE=<GeneralUser-GS.sf2>`를
지정하면 대신 로컬 사본을 사용합니다(오프라인 빌드).

렌더러: macOS에서는 Metal, Linux와 Windows에서는 Vulkan(OpenGL을 폴백으로)을
사용합니다. `X2_RENDERER=gl`을 쓰면 어디서든 OpenGL을 선택합니다. RetroArch core는
RetroArch의 비디오 드라이버가 `vulkan`일 때 Vulkan으로 그리고(Android, Linux, Windows.
Vulkan 함수는 RetroArch에서 가져오며 Vulkan 라이브러리를 링크하지 않습니다.
`-DX2_CORE_VULKAN=OFF`로 제외할 수 있습니다), 그 밖에는 OpenGL로 그립니다. macOS에서는
OpenGL만 사용합니다.

## 실행 {#running}

```sh
build/x2-kof12 "<KOF XII folder>"     # -f fullscreen, -v / -vv / -vvv logs
build/tools/retro_host build/typex2_libretro.dylib "<game folder>"   # the core, without RetroArch
```

키, 패드, 버튼 배치: [컨트롤](Controls.md). 로그, 캡처, 실험용 환경 스위치:
[디버깅](Debugging.md#switches).

데스크톱 RetroArch core: core와
[`tools/libretro/typex2_libretro.info`](../../tools/libretro/typex2_libretro.info)를
RetroArch의 cores 폴더에 복사하세요.

## Android {#android}

[Android와 RetroArch](Android-and-RetroArch.md#building): NDK와 SDK
build-tools를 사용하며 Gradle은 쓰지 않습니다. 모든 게임을 위한 APK 하나와
RetroArch core를 만듭니다.

## 도구 (`tools/`) {#tools-tools}

- `arc`: `gamediskimg.arc`의 압축을 풉니다.
- `kofarc`: KOF XIII의 `media.kof`를 나열하고 추출하며, 게임의
  `TypeXmulti/txac` 키로 TXAC 항목을 복호화합니다.
- `lifttest`: Unicorn을 기준으로 lifter를 검증하는 차등 테스트입니다(Unicorn은 pkg-config로
  설치). 게임에서 테스트를 생성한 다음 빌드하고 실행하세요:
  `build/recompiler/x2recomp <game.exe> build/lifttest/tests.c`,
  `cmake -S . -B build && cmake --build build --target lifttest`,
  `build/tools/lifttest <game.exe> [trials] [filter]`.
- `fxdump`: 파일(예: `game.exe`) 안의 컴파일된 D3DX effect를 나열합니다.
- `shadertest`: 덤프한 shader 폴더를 오프라인으로 변환합니다
  ([디버깅](Debugging.md#switches), `X2_SHADER_DUMP`).
- `retro_host`: core 테스트용 최소 libretro 프런트엔드입니다.
  `--next <game folder>`(반복 가능)는 게임 전환을 테스트하기 위해 RetroArch처럼
  게임 사이에서 core를 닫았다가 다시 엽니다. `--reset N,M`은 해당 프레임에서
  Restart를 호출합니다. `--state s600,l900`은 상태를 저장하고 불러옵니다.
  `--option K=V` / `--option-at N:K=V`는 메뉴처럼 core 옵션을 바꿉니다.
  `--touch F1-F2:x,y`는 해당 프레임 사이에서 터치를 유지합니다(화면에 대한 비율).
- `android/`(APK 패키징, FFmpeg 크로스 빌드), `es-de/`(ES-DE 시스템 파일),
  `libretro/`(core의 info 파일), `version.sh`, `lint.sh`.

런처: [런처 → 개발](Launcher.md#developing). kit를 포함한 릴리스 형태의 앱:
`launcher/scripts/stage-kit.sh && cd launcher && npx tauri build --config src-tauri/tauri.release.conf.json`.

## 기여하기 {#contributing}

변경을 환영합니다: 보내는 방법, 풀 리퀘스트를 열기 전에 갖춰야 할 것, 포크를 유지하는 것보다 본 저장소에 보내는 것이 나은 이유는 [기여하기](Contributing.md)에 있습니다.

에이전트와 사람 모두: 프로젝트 규칙은 [`CLAUDE.md`](../../CLAUDE.md)(`AGENTS.md`이기도
합니다)를 읽으세요. 스타일은 새로 추가하거나 변경한 줄에만 `.clang-format`을
적용합니다(`tools/lint.sh format`, `tools/lint.sh fix`). 버그 탐지 검사는
`.clang-tidy`입니다(`build/`를 구성한 뒤 `tools/lint.sh tidy`). 편집기는
`.editorconfig`를 따릅니다. CI는 각 릴리스 태그마다(또는 수동으로: Actions → CI →
Run workflow) Linux, macOS, Windows를 빌드합니다.

## 버전과 릴리스 {#versions-and-releases}

`tools/version.sh`는 버전을 담고 있는 모든 파일의 버전을 하나로 맞춥니다(CI가 일치하는지
검사합니다). 릴리스 절차: `tools/version.sh set X.Y.Z`,
[`CHANGELOG.md`](../../CHANGELOG.md)에 날짜를 붙인 섹션, 커밋, 그리고
`git tag vX.Y.Z` 후 태그를 push합니다.
[`.github/workflows/release.yml`](../../.github/workflows/release.yml)이 태그와 버전을
비교하고, macOS, Linux, Windows용 런처를 빌드한 다음, changelog 섹션을 릴리스 노트로
삼아 릴리스를 게시합니다. `vX.Y.Z-rc.N` 태그는 프리릴리스를 만듭니다. 그다음
`tools/discord_release.sh`가 Discord 서버의 #releases 채널에 게시합니다
(`DISCORD_RELEASES_WEBHOOK` secret): 같은 섹션의 요약, What's new(`**Label:**`
문단이나 목록마다 글머리 기호 하나), Known issues를 올립니다.
`DRY_RUN=1 tools/discord_release.sh vX.Y.Z`는 게시물을 미리 보여 주고,
`gh workflow run discord-release.yml -f tag=vX.Y.Z`는 다시 게시합니다.
