<!-- translated from docs/Launcher.md at 79c41eb -->

# 런처

> **2026-12-21 기준 번역입니다.** 이 페이지는 최신이 아닐 수 있습니다. 가장 정확한 최신 정보는 [영어 페이지](../Launcher.md)를 참고하세요. <!-- i18n-notice -->

![Mac에서 본 런처의 라이브러리](../images/launcher-library.jpg)

런처는 macOS, Linux, Windows용 데스크톱 앱이자, Android의 Type X2 앱입니다.
컴퓨터에서는 터미널 없이 소유한 게임을 네이티브 빌드로 바꿉니다:

- **이 컴퓨터용**: 런처에서 플레이하기 위해;
- **다른 플랫폼용**: Android용 RetroArch core, Android 앱용 게임 팩, 또는 이 컴퓨터용
  RetroArch core.

Android에서는 게임을 플레이합니다: 라이브러리는 ES-DE의 ROMs 폴더에서, 각 게임의 코드는
그 게임의 팩에서 옵니다([Android와 RetroArch](Android-and-RetroArch.md#the-app)).

`launcher/`에 있는 Tauri 앱(Rust 백엔드, React 프런트엔드)입니다.

## 하는 일 {#what-it-does}

| 페이지 | |
|---|---|
| 라이브러리 | 게임 폴더를 추가하거나, 여러 게임이 들어 있는 폴더를 검색합니다(4단계 깊이까지 검색, 숨김 폴더는 건너뜀, 각 게임의 첫 번째 사본만 인정). 게임은 `game.exe` / `launcher.exe`(PE 이미지 크기와 엔트리 포인트)로 인식하므로 폴더 이름은 상관없습니다. 아직 지원하지 않는 게임도 폴더 이름으로 *아직 지원 안 됨*으로 표시됩니다. |
| 설정 | 탭으로 나뉩니다. **일반:** 언어, 업데이트(아래), **변경…**이 있는 데이터 폴더([데이터 폴더](#the-data-folder)), 그리고 `x2-player`를 사용자의 PATH에 넣는 **PATH에 추가**([런처 없이 플레이하기](#playing-without-the-launcher)). **빌드**(데스크톱): 빌드 작업과 Android NDK. **컨트롤러:** 모든 게임의 조작(`pages/settings/ControlsSettings.tsx`, `config.json`에 `Controls`로 저장): 각 플레이어의 컨트롤러(`device`, `device2`: `x2-player --list-pads`가 알려 주는 이름의 컨트롤러, 또는 키보드; 모든 게임에 `X2_PLAYER1` / `X2_PLAYER2`로 기록), 버튼 이름, 배치(게임 기본값을 쓰는 컨트롤러, 또는 아케이드 스틱: 한 줄 4버튼, 3 + 3, 4 + 4, L1 / L2 먼저인 4 + 4, `STICK_PRESETS`; 모든 게임 종류에 한 번에 적용되며 그림도 따라감: `art`, `art2`), 게임 종류별 배치(`games::family`: kof, sf4, bb; `pads`, 그리고 플레이어 2가 별도 배치를 쓸 때 `pads2`, `own2`), 키보드(`keys`, 플레이어별로 키보드에 그려짐, `KeyboardMap`). 게임은 자체 조작이 없는 한 이 설정을 따릅니다(`GameSettings::own_controls`; 이전 설정에서 값이 없으면 배치나 키를 설정한 경우 자체 조작으로 봄). `GameSettings::resolved`가 게임이 실행될 설정을 주며, 이는 게임의 `x2.env`에 첫 줄(`FROM_CONTROLS`)과 함께 기록됩니다. 이 줄 덕분에 Android가 파일을 다시 읽을 때도 게임이 설정을 계속 따릅니다. 페이지를 저장하면 이 설정을 따르는 모든 게임을 다시 씁니다. 따로 설정한 게임이 나열되며, 각각 다시 따르게 할 수 있습니다. |
| 게임 | 이 컴퓨터용 빌드 또는 다시 빌드, 플레이 / 중지, 화면 옵션(전체 화면, vsync, FPS 카운터, 렌더 배율, SD 모드가 있는 게임의 해상도, 화면비, CRT용 전체 화면 디스플레이 모드; Android에서는 터치 패드와 그 버튼: 이 프로젝트의 배치, Neo Geo 또는 사용자 지정, 4개씩 두 줄, `X2_TOUCH_BUTTONS`로 저장), 컨트롤러 배치(게임별 프리셋; 플레이어의 컨트롤러나 아케이드 스틱 그림(한 줄 4버튼, 3 + 3, 4 + 4, L1 / L2 먼저인 4 + 4: `padArt.ts`의 `STICK_ROWS`. 이 파일은 스틱별로 각 게임 계열의 배치도 담고 있으며 *이 게임의 배치 사용*이 이를 적용), 각 버튼이 게임에서 하는 일을 보여 주는 컨트롤러 그림으로 누르고 있는 버튼에 불이 들어오고 버튼을 클릭하면 동작을 고를 수 있음; 좁은 페이지(휴대폰, 세로로 든 태블릿)에서는 패드만 보이고 그 아래에 버튼 목록; 또는 동작별로: 지정을 누른 다음 컨트롤러 버튼 누르기; `X2_PAD` 한 줄로 저장. 버튼 이름은 연결된 컨트롤러를 따릅니다: Gamepad API의 이름으로 구분한 Xbox 또는 PlayStation(`gamepad.ts`의 `padKind`), 또는 직접 골라 기억된 것. 감지된 컨트롤러가 없으면 둘 다 표시. Android에서는 앱이 모든 컨트롤러 버튼과 트리거를 페이지에 직접 넘기므로, Android가 모르는 스틱이나 L2 / R2가 트리거인 스틱도 지정할 수 있음), 데스크톱에서는 컨트롤러 옆의 키보드 탭에서 두 플레이어의 키(키를 클릭하고 새 키 누르기; 기본값과 다른 항목만 `X2_KEYS`로 저장; 방향키는 페이지 이동이 아니라 입력 캡처로 들어감), 로그 상세 수준, 추가 `X2_*` 스위치. |
| 내보내기 | 대상과 게임을 고릅니다. 결과는 런처의 `exports/<target>/` 폴더에 생깁니다. Android 내보내기는 연결된 기기(USB 디버깅, 또는 `adb`로 페어링한 무선 디버깅)로 바로 보낼 수 있습니다: **기기로 보내기**는 게임 팩을 Type X2 앱의 폴더에 넣거나(앱이 열릴 때 설치함), core를 RetroArch의 *Install or Restore a Core*(코어 설치 또는 복원)용으로 `RetroArch/downloads/`에 복사합니다. |
| 빌드 도구 | 빌드에 필요한 것, 각 도구의 출처, 다운로드와 제거. Android의 플랫폼 도구(`adb`, 기기로 보내기용)도 여기서 다운로드하거나 Android SDK에서 가져옵니다. |
| 로그 | 게임의 출력과 빌드 도구의 출력. **문제 신고**는 보고서(런처 버전, 시스템, 각 게임의 빌드 상태, 두 로그의 마지막 200줄; 홈 폴더는 `~`로 표시)를 복사하고, 붙여 넣을 새 GitHub 이슈를 엽니다. |
| 정보 | 런처가 무엇인지: 불법 복제 금지 정책([정책](Policy.md)), 프로젝트를 후원하는 선택적 링크(`.github/FUNDING.yml`과 같음), 설치 정보(버전, 킷). 설정은 설정 페이지에 있습니다. |

**게임 아트.** 라이브러리 카드와 게임 페이지는 게임마다 아트를 보여 줍니다: 먼저 사용자가 직접 ES-DE로 스크랩한 미디어(팬아트, 스크린샷, 타이틀 화면, miximage, 그다음 커버. 게임 폴더 이름을 따르며 ES-DE의 미디어 폴더에 있음: `~/ES-DE/downloaded_media`, Android에서는 `/storage/emulated/0/ES-DE/downloaded_media`, 또는 ES-DE에서 설정한 MediaDirectory), 없으면 libretro 썸네일 서버(`thumbnails.libretro.com`, RetroArch가 쓰는 것; 요청에는 게임 이름만 들어감)에 있는 해당 게임 콘솔판의 이미지를 데이터 폴더의 `art/`에 한 번 받아 옵니다. 둘 다 없으면 카드는 단색 배경을 보여 주며, 새로 고침으로 아트를 다시 불러옵니다. 좁은 창(세로로 든 태블릿)에서는 사이드바가 아이콘 레일로 표시됩니다. 로고 옆의 버튼은 사이드바를 밀어서 숨기고(전체 화면 모드, 기억됨) 로고와 그 버튼만 남기며, 그 버튼으로 다시 불러올 수 있고, 라이브러리가 폭 전체를 차지합니다. `art.rs`.

**컨트롤러.** 런처는 컨트롤러(또는 방향키)로 사용할 수 있습니다: 방향 패드나 왼쪽 스틱은 그 방향의 가장 가까운 컨트롤로 이동하고, A는 누르기, B는 메뉴를 닫거나 라이브러리로 돌아갑니다(Android의 뒤로 가기도 같으며, 라이브러리에서만 앱을 나갑니다). 게임 카드는 한 칸입니다: A는 게임을 플레이하고(여기서 시작할 수 없으면 게임 페이지), X는 게임 페이지를 엽니다. 컨트롤러 버튼(또는 방향키)을 누르면 모든 컨트롤이 포커스 윤곽선 없이 같은 방식으로 강조됩니다: 포커스된 컨트롤은 그대로 선명하게 약간 커지고, 페이지나 사이드바의 나머지는 다음 터치나 클릭 때까지 흐려집니다. 포커스된 컨트롤은 스크롤하는 동안 페이지 가운데에 유지됩니다. 그 방향에 더 이상 컨트롤이 없을 때 위나 아래는 페이지를 스크롤합니다. 컨트롤러를 쓰면 런처가 전체 화면 모드가 되고(세션당 한 번), 그러면 메뉴가 잠깐 페이지 위에 나타납니다: 페이지의 가장 왼쪽 컨트롤에서 왼쪽을 누르거나 Y를 누르면 메뉴가 열리고 그 안으로 이동하며, 페이지로 돌아가면(오른쪽, B, Y 또는 페이지 선택) 다시 숨겨집니다. 방향 패드로 갈 수 있는 로고 옆의 메뉴 버튼은 메뉴를 열어 둔 채로 유지합니다. 게임이 실행 중이거나 런처가 포커스된 창이 아닐 때는 컨트롤러를 무시합니다: Gamepad API는 백그라운드 창에도 입력을 전달하기 때문입니다([#18](https://github.com/PabloVSouza/typex2-recomp/issues/18)). `useControllerNav.ts`, `spatialNav.ts`. Android에서 런처는 디스플레이의 가장 빠른 주사율(테스트 태블릿에서 90 Hz)을 요청하고, 게임은 60을 유지합니다.

**업데이트.** 런처는 시작할 때와 6시간마다 GitHub에 최신 릴리스를 묻습니다(설정 → 일반 → 업데이트에서 끌 수 있으며, 지금 확인은 어느 쪽이든 동작합니다). 새 버전이 있으면 릴리스 노트(HTML이나 이미지 없는 Markdown)와 릴리스 페이지로 가는 버튼이 있는 배너가 나타납니다. 런처는 아무것도 다운로드하거나 설치하지 않습니다. 릴리스 후보 빌드(`release.yml`이 태그를 `X2_RELEASE_TAG`로 넣음)는 더 새로운 후보도 알려 줍니다. `updates.rs`.

**Discord.** 데스크톱에서 게임이 실행되는 동안 Discord 데스크톱 앱이 켜져 있으면, 플레이어의 Discord 프로필에 "Type X2 Recomp 플레이 중"과 게임 제목, 플레이 시간이 표시됩니다(로컬 IPC를 통한 Rich Presence, `runtime/src/discord.c`. 다른 곳으로는 아무것도 보내지 않습니다). 설정 → 일반 → Discord에 게임 표시에서 끌 수 있습니다(각 게임 설정의 `X2_DISCORD=0`).

## 게임이 빌드되는 과정 {#how-a-game-is-built}

1. **생성:** `x2recomp`가 실행 파일을 런처의 데이터 폴더(`work/games/<id>/gen`)에
   C로 변환합니다. 이 단계는 실행 파일이나 킷이 바뀔 때만 다시 수행됩니다. 킷의
   식별 정보는 리컴파일러 바이너리와 `recomp.h`입니다.
2. **이 컴퓨터용:** 생성된 C를 CMake가 생성 코드에 쓰는 플래그로 컴파일한 다음,
   라이브러리 하나(`game.dylib` / `.so`)로 링크합니다. 런타임을 실행 파일로 빌드한
   `x2-player`가 `--game-lib`로 이를 불러옵니다:
   - 라이브러리는 심볼 `x2_game_tables` 하나만 내보냅니다: 멀티 게임 빌드처럼, 생성된
     테이블을 새 이름으로 담은 것입니다.
   - macOS에서는 `x2-player`에 대한 bundle로 링크되므로, 런타임 심볼(스레드 로컬
     포함)이 링크 시점에 플레이어에 바인딩됩니다.
   - KOF '98 UM은 M3 Pro에서 컴파일하는 데 약 7초가 걸리며, 프레임은 CMake 실행
     파일의 프레임과 픽셀 단위로 동일합니다.
3. **내보내기:** 생성된 코드에 대해 프로젝트 자체의 CMake 빌드를 사용합니다
   (`-DX2_GAMES_DIR`, `-DX2_GAMES`). Android용은 NDK 툴체인을 씁니다.

### 런처 없이 플레이하기 {#playing-without-the-launcher}

게임을 한 번 빌드하면 프런트엔드나 기판에서 런처 창 없이 시작할 수 있습니다:

```
x2-player "<game folder>"
```

**설정 → 일반 → PATH에 추가**는 새로 연 모든 터미널에서 `x2-player`를 명령으로 쓸 수 있게 합니다(`player_path.rs`). 같은 버튼으로 제거도 합니다:

- **macOS와 Linux:** 스크립트 `~/.local/bin/x2-player`가 앱의 플레이어를 실행합니다. 이 폴더가 기본적으로 PATH에 없는 macOS에서는 `~/.zprofile`에 표시가 붙은 한 줄이 이를 추가합니다.
- **AppImage:** 스크립트가 AppImage 파일을 `--x2-player`로 실행합니다. AppImage는 시작할 때마다 새 경로에 마운트되므로, 런처가 거기서 자신의 플레이어에게 넘겨줍니다.
- **Windows:** 킷의 `bin` 폴더가 사용자의 Path에 추가됩니다.

제거할 때는 런처의 표시가 붙은 것만 지웁니다. 앱이 이동했을 경우에 대비해 시작할 때마다 스크립트가 다시 앱을 가리키도록 합니다. 버튼을 쓰지 않으면 플레이어는 앱의 `kit/bin` 폴더에 있습니다(macOS: `/Applications/Type X Recomp.app/Contents/Resources/kit/bin/x2-player`).

폴더만 지정해서 시작하면 플레이어는 런처의 데이터 폴더를 찾아봅니다:

- **라이브러리:** 런처와 같은 방식으로 폴더의 `game.exe`로 게임을 식별하고, 그 게임용으로 빌드된 라이브러리(`work/games/<id>/lib/`)를 불러옵니다.
- **설정:** `work/games/<id>/x2.env`에서 게임 설정을 적용합니다. 런처는 설정이 바뀔 때마다(`recomp::write_player_env`), 그리고 0.9.1 이전에 저장된 설정은 시작할 때 이 파일을 씁니다.
- **순서:** 환경에 이미 설정된 변수가 이 파일보다 우선합니다. 게임 폴더 자체의 `x2.env`는 그 뒤에 적용됩니다.

플레이어는 런처와 같은 방식(아래)으로 데이터 폴더를 찾습니다. `--data <folder>`로 다른 폴더를 지정할 수 있습니다. 런처 자체는 여전히 `--game-lib`로 플레이어를 시작하고 설정을 직접 넘깁니다.

### 데이터 폴더 {#the-data-folder}

런처는 설정(`config.json`), 게임 빌드(`work/`), 내보내기, 다운로드한 도구, 커버 아트를 한 폴더에 보관합니다. 런처와 `x2-player`는 다음 순서로 이 폴더를 찾습니다(`datadir.rs`, `runtime/src/main.c`의 `data_dir()`):

1. **`X2_DATA`**: 설정되어 있으면.
2. **포터블:** 앱 옆에 `portable.txt` 파일이 있으면 모든 것을 그 옆의 `data/`에 보관합니다. Windows에서는 런처의 폴더(`Type X Recomp.exe` 옆, 쓰기 가능한 곳에 설치. 각 릴리스의 `x64-portable.zip`이 이 형태로, 설치 프로그램이 없고 레지스트리나 프로그램 추가/제거에 아무것도 남기지 않습니다), Linux에서는 AppImage 파일의 폴더입니다. 앱의 `kit\bin`에 있는 플레이어는 두 단계 위 폴더를 확인합니다.
3. **런처에서 선택한 폴더:** 설정 → 일반 → 데이터 폴더 → **변경…**은 런처 자체의 항목을 그곳으로 옮기고(다른 드라이브면 복사한 뒤 삭제), `work/build`를 지우고(CMake 빌드 폴더는 경로를 기록하므로; 내보내기 때 다시 빌드됨), 기본 폴더의 `data-folder.txt`에 폴더 경로를 쓴 다음 런처를 다시 시작합니다. 대상은 비어 있거나, 이미 런처의 데이터(`config.json`)를 담고 있어야 합니다. 후자라면 아무것도 옮기지 않고 런처가 그 폴더로 전환하며, OS를 다시 설치했을 때 모든 것을 되찾는 방법이 바로 이것입니다. **기본값 사용**은 모두 원래대로 옮깁니다. 선택한 폴더가 없으면(드라이브가 연결되지 않음) 다시 생길 때까지 기본 폴더를 사용합니다.
4. **기본값:** macOS는 `~/Library/Application Support/io.github.typex2-recomp.launcher`, Windows는 `%APPDATA%\io.github.typex2-recomp.launcher`, Linux는 `~/.local/share/io.github.typex2-recomp.launcher`(설정되어 있으면 `$XDG_DATA_HOME`).

포터블 모드나 `X2_DATA`를 쓰면 정보 페이지에 무엇이 폴더를 정했는지가 표시되고 변경 버튼은 나오지 않습니다. Android는 데이터를 앱 안에 보관합니다.

### 복호화 키 {#decryption-keys}

일부 NESiCAxLive 게임은 데이터 파일(TXAC)을 암호화합니다. 기판에서는 Taito의 암호화
서비스가 기판이 가진 RSA 키로 이를 풀기 때문에, 게임 폴더 덤프에는 보통 키가 없습니다.
런타임은 `<game>/TypeXmulti/txac/*.key`에 있는 키로 그 서비스의 일을 대신합니다. 키가
필요한 게임(Persona 4 Arena)을 빌드하거나 내보낼 때 폴더에 키가 없으면, 런처는 고정된
커밋의 OpenParrot 공개 소스를 다운로드해서 거기서 게임의 키를 꺼내고, `keys.rs`에
저장된 SHA-256과 대조한 다음 그 폴더에 씁니다. 프로젝트 자체에는 키가 들어 있지
않습니다. Android 기기에는 `TypeXmulti`를 포함한 게임 폴더 전체를 복사하세요.

## 컴퓨터의 RetroArch {#retroarch-on-a-computer}

core는 빌드하기 전에는 아무 게임도 담고 있지 않습니다: 아무 `game.exe`나 읽는
에뮬레이터가 아니라, 내보낼 때 고른 게임의 재컴파일된 코드이기 때문입니다.

1. 런처에서 게임 폴더를 추가합니다(지원하는 게임만 고를 수 있으며, 나머지는
   *아직 지원 안 됨*으로 표시됩니다).
2. 내보내기 → **이 컴퓨터용 RetroArch 코어**에서 게임을 고릅니다.
3. `typex2_libretro.dll`(Windows), `.so`(Linux) 또는 `.dylib`(macOS)을 RetroArch의
   `cores` 폴더에, `typex2_libretro.info`를 `info` 폴더에 복사합니다.
4. RetroArch에서 Load Core → *Taito - Type X2 (Type X2 recomp)*, 그다음 Load
   Content → 게임의 `game.exe`(KOF '98 UM은 `launcher.exe`)를 선택합니다. core가
   이 파일로 게임을 인식하고 그 게임의 코드를 실행합니다.

Linux와 Windows에서 core는 RetroArch의 비디오 드라이버가 `vulkan`이면 Vulkan으로
(드라이버 전환이 켜져 있으면 RetroArch가 스스로 전환), 그렇지 않으면 OpenGL로
그립니다. core 옵션 Renderer로 OpenGL을 고를 수 있습니다. macOS에서는 OpenGL
(`glcore`)을 씁니다.

나중에 게임을 추가하려면 그 게임을 포함해서 core를 다시 내보내세요. 컴퓨터용 core는
아직 테스트되지 않았습니다(개발과 테스트는 Android core로 이루어집니다).

## 런처 안에 보관되는 빌드 도구 {#build-tools-kept-inside-the-launcher}

런처는 고정된 버전을 자체 `tools/` 폴더에 다운로드하고, 공개된 체크섬과 대조하며,
클릭 한 번으로 제거합니다. 그러면 빌드는 `PATH`에 이 도구들과 OS의 기본 폴더만 둔
상태로 실행됩니다.

| 도구 | 버전 | 용도 | 체크섬 출처 |
|---|---|---|---|
| LLVM clang + ld64.lld (macOS arm64) | 23.1.4, 경량화 | 이 컴퓨터에서 플레이 | SHA-256, 고정 |
| CMake | 4.5.0 | 내보내기 | GitHub 릴리스의 SHA-256 |
| Ninja | 1.13.2 | 내보내기 | GitHub 릴리스의 SHA-256 |
| Android NDK | r30 | Android 내보내기 | Google SDK 저장소 매니페스트의 SHA-1 |
| Android 플랫폼 도구(adb) | 37.0.3 | 내보낸 파일을 기기로 보내기 | Google SDK 저장소 매니페스트의 SHA-1 |

Google은 가끔 같은 이름으로 파일을 다시 빌드합니다(2026-11-16의 platform-tools 37.0.3).
Google 다운로드가 고정값과 맞지 않으면, 런처는 매니페스트(dl.google.com의
`repository2-3.xml`)를 읽고 거기 나온 SHA-1과 맞으면 파일을 받아들입니다.
`launcher/src-tauri`에서 `cargo test -- --ignored`를 실행하면 고정값을 실제
매니페스트와 대조합니다.

다운로드한 clang에는 OS SDK가 없습니다:
- 생성된 코드는 clang 자체의 헤더와 `math.h`, `string.h`를 대신하는 작은 대체 헤더
  (`runtime/include/sdkless/`)로 컴파일됩니다.
- C 라이브러리 함수는 플레이어가 게임을 불러올 때 찾습니다.

다운로드하지 않으면 이미 설치된 도구(Xcode Command Line Tools, CMake, Ninja, Android
SDK 아래에서 찾은 NDK)를 대신 사용합니다. Windows에서는 `PATH`에 있는 clang이
`x2-player`처럼 MinGW용으로 빌드하는 경우에만 사용합니다. LLVM 자체의 Windows clang은
MSVC용으로 빌드하므로, 런처는 대신 다운로드를 요청합니다.

## 릴리스에 들어 있는 것 {#what-a-release-contains}

앱, `x2recomp`, `x2-player`, 이 둘이 링크하는 라이브러리, 그리고 내보내기가 빌드할 때
쓰는 런타임 소스. `launcher/scripts/stage-kit.sh`가 이것들을 `src-tauri/kit`에
모읍니다.

릴리스에는 게임 코드나 데이터가 들어 있지 않습니다. 게임에서 생성된 모든 것은 사용자가
만든 내보내기를 제외하고 런처의 데이터 폴더에 남습니다.

## 현황 {#status}

- **macOS(Apple Silicon):** 확인됨.
  - 다운로드한 clang으로 빌드: KOF '98 UM.
  - 다운로드한 CMake, Ninja, NDK로 Android RetroArch core 내보내기.
- **Linux:** CI에서 빌드됨, 테스트 안 됨.
- **Windows:** CI에서 빌드되며 `x2-player.exe`로 게임이 실행됨. 지금까지 플레이어
  보고 한 건(BlazBlue: Calamity Trigger,
  [#6](https://github.com/PabloVSouza/typex2-recomp/issues/6)). 이 컴퓨터용 RetroArch
  core(`typex2_libretro.dll`)는 빌드됩니다(0.8.1까지는 Windows에서 내보내기가
  실패했음). OpenGL이나 (0.9.1 다음 릴리스부터) Vulkan으로 RetroArch에서 직접 실행해
  보지는 않았습니다.
- **Android:** 앱은 CI에서 Tauri로 빌드됩니다(`launcher/src-tauri/gen/android`). 기기에서는
  내보내기와 빌드 도구를 숨기고, 게임 페이지에 빌드 대신 팩을 보여 줍니다.

## 개발 {#developing}

```sh
cd launcher && npm install
npm run tauri dev       # uses the checkout's build/recompiler/x2recomp and build/x2-player
npm run dev             # the pages in a browser with mock data (#tools, #export, #game:kof13)
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> tools llvm
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> library "<game dir>"
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> scan "<folder>"
cargo run --manifest-path src-tauri/Cargo.toml --example cli -- <data dir> export android-retroarch "<game dir>"...
```

커밋하기 전에: `npm run check`(타입, ESLint, 로케일)와 `npm run build`, 그리고
`src-tauri`에서 `cargo clippy`. CI는 프런트엔드 검사를 실행합니다.

### 프런트엔드 규칙 {#front-end-conventions}

ESLint(`eslint.config.js`)가 강제할 수 있는 것은 강제합니다:

- **파일 하나에 컴포넌트 하나**(`react/no-multi-comp`). shadcn이 생성한
  `src/components/ui`는 예외입니다.
- **import는 `@/` 별칭**(`src/`)을 거치며, 상대 경로는 쓰지 않습니다.
- **모든 폴더에 `index.ts`**가 있어 내용을 내보냅니다. 폴더 밖의 코드는 폴더를
  import하고(`@/components/common`, `@/hooks`, `@/lib`), 폴더 안의 파일은 형제 파일을
  전체 경로로 import합니다(`@/pages/game/ActionRow`).
- **폴더 하나에 기능 하나와 그 부품:** `pages/<page>/`에는 페이지와 그 행과 섹션,
  `components/sidebar`에는 사이드바와 그 항목, `components/games`에는 빌드 / 플레이
  버튼과 상태 배지가 있습니다.
- **상태:** 백엔드 데이터는 TanStack Query로(`src/hooks`: `useAppState`, 명령용
  `useAction`, 백엔드 이벤트용 `useEvents`), 클라이언트 상태는 Zustand 스토어에
  (`src/stores`: 표시 중인 페이지, 작업 진행 상황, 로그), 컴포넌트 상태는 `useState`에.
- **모든 텍스트는 i18n에서**(`src/i18n/locales/*.json`, react-i18next). `en.json`이
  기준이며 키에 타입이 붙어 있으므로(`i18next.d.ts`) 키가 빠지면 타입 오류가 됩니다.
  번역이 빠지면 영어로 대체됩니다. `scripts/check-locales.mjs`가 모든 로케일을 이와
  대조합니다(키, `{{values}}`, 태그). 백엔드가 보내는 이름(배치, 내보내기 대상, 도구)은
  `src/lib/data/names.ts`에서 id로 번역하며, 백엔드의 오류 메시지는 영어입니다.
- **UI 컴포넌트는 shadcn에서**(`npx shadcn@latest add <name>`, 그다음
  `src/components/ui/index.ts`에서 내보내기).

언어: 영어, 스페인어, 프랑스어, 포르투갈어(브라질과 포르투갈), 독일어, 일본어,
한국어, 중국어 간체. 정보 페이지에서 언어를 고르지 않으면 시스템 언어를 씁니다. 새
언어는 `locales/`의 파일 하나와 `LAUNCHER_LANGUAGES`(`src/i18n/i18n.ts`)의 한 줄입니다.
