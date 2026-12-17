<!-- translated from docs/Progress-Log.md at 94cebc6 -->

# 진행 기록

마일스톤을 최신순으로 정리했습니다. 자세한 내용은 `git log`에 있습니다.

## 2026-12-17: 기본값이 된 콘솔 컨트롤러 배치 {#2026-12-17-console-controller-layouts-by-default}

- 각 게임의 기본 패드 배치(`padmap.c`, 런처의 `controls.ts`)가 이제 콘솔 설명서와 가이드를 바탕으로 한 PS3 / Xbox 360 버전의 배치입니다. 모든 KOF는 KOF XII / XIII와 같고(A C는 Square Triangle, B D는 Cross Circle, L1 A+C, L2 B+D, R1 A+B, R2 C+D), BlazBlue CT / CS, Chaos Breaker, Samurai Shodown EoD는 BlazBlue CS의 PS3 face 버튼(A B C D가 Square Triangle Circle Cross), Persona 4 Arena는 자체 배치(A B C D가 Square Cross Triangle Circle)입니다. SSF4 AE의 기본값은 이미 PS3 배치였습니다.
- 어떤 콘솔에서도 찾지 못한 것: Samurai Shodown Sen과 Dark Awake(Chaos Breaker의 PS3 이식판)의 전체 버튼 맵, KOF '98 UM과 2002 UM의 숄더 버튼. 이 게임들은 같은 계열을 따릅니다.

## 2026-12-14: Chaos Breaker의 MIDI 음악(DirectMusic) {#2026-12-14-chaos-breakers-midi-music-directmusic}

- Chaos Breaker는 38개의 BGM 트랙(`sound/midi/NN.mid`)을 DirectMusic 8로 재생합니다. `CoCreateInstance(CLSID_DirectMusic)`가 실패해서 게임은 효과음 외에는 소리 없이 실행되었습니다([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)에서 보고).
- 게임 코드에서 읽어 낸 사용 방식: `IDirectMusic8`(`SetDirectSound`, `GetDefaultPort`, `Activate`, `EnumPort`), performance(`InitAudio`, `PlaySegmentEx`, `StopEx`, `CloseDown`, 볼륨과 페이드용 `GUID_PerfMasterVolume`), loader(메모리에서 `GetObject`), segment(`SetRepeats`, segment 전체 반복). 트랙이 바뀔 때마다 이 모든 것을 해체하고 다시 만듭니다.
- `hle/dmusic.c`는 이 객체들을 TinySoundFont(MIT, `tsf.h` / `tml.h`) 위의 시퀀서로 구현하며, `x2_dsound_mix`가 믹싱하므로 음악이 오디오 클럭을 따릅니다. SoundFont는 GeneralUser GS 2.0.3이며, `.incbin`(`x2/embed.h`)으로 게임 라이브러리에 포함되고 새 `X2GameTables` 필드가 이를 가리킵니다. CMake와 런처는 프로젝트의 릴리스 에셋에서 이를 다운로드하고 SHA-256을 검사합니다.
- 새 `X2_AUDIO_DUMP` WAV 덤프로 측정한 레벨: 0 dB에서 attract 음악의 피크는 +5 dBFS로, 대전 효과음보다 약 10 dB 컸습니다. 이제 신시사이저는 -12 dB로 렌더링합니다(게임 기본 마스터 볼륨 -3.7 dB에서 음악은 약 -21 dB RMS, 피크 -6 ~ -10 dBFS).

## 2026-12-11: 데이터 폴더 이동 가능, 데스크톱 RetroArch core의 Vulkan {#2026-12-11-the-data-folder-can-move-vulkan-in-the-desktop-retroarch-core}

- **정보 → 데이터 폴더 → 변경…** ([#15](https://github.com/PabloVSouza/typex2-recomp/issues/15): 설정과 빌드를 게임과 같은 드라이브에 두고, OS를 다시 설치해도 유지):
  - `datadir.rs`가 폴더를 결정합니다: `X2_DATA`, 다음으로 앱 옆의 `portable.txt`(Windows: 런처의 폴더, Linux: AppImage의 폴더)가 있으면 그곳의 `data/`, 다음으로 기본 폴더의 `data-folder.txt`에 적힌 경로, 마지막으로 기본값. `x2-player`의 `data_dir()`도 같은 순서를 따릅니다.
  - 변경하면 런처의 항목만 옮기고(Linux에서는 web view의 저장소가 기본 폴더를 공유합니다), 드라이브가 다르면 LLVM의 symlink를 유지하며 복사하고, `work/build`를 버린 뒤(CMake 캐시가 경로를 담고 있기 때문) 앱을 다시 시작합니다. 이미 `config.json`이 있는 대상은 아무것도 옮기지 않고 그대로 사용합니다.
  - 단위 테스트: 이동, 거부(외부 파일, 현재 폴더 안의 폴더), 그대로 사용, 되돌리기. 플레이어는 임시 HOME 아래에서 `data-folder.txt`를 통해 라이브러리와 그 설정을 찾았고, 폴더가 없을 때는 기본값으로 돌아갔습니다.
- **데스크톱 RetroArch core의 Vulkan** (Linux, Windows. Raspberry Pi core를 향한 한 걸음):
  - core의 Vulkan 경로(RetroArch의 negotiation 인터페이스, 그 디바이스 위의 `gfx_vk.c`)는 빌드 선택상 Android 전용이었습니다. 이제 Linux와 Windows용으로도 빌드됩니다(`X2_CORE_VULKAN`, 켜짐).
  - `gfx/vk_api.h`: `X2_VK_LOAD`를 쓰면 core는 `VK_NO_PROTOTYPES`로 컴파일되고, 호출하는 89개 진입점 전부를 RetroArch의 `vkGetInstanceProcAddr`에서 가져옵니다(디바이스 생성 시, 그리고 새 라이브러리 인스턴스의 경우 `context_reset`에서 다시). Vulkan 라이브러리를 링크하지 않으므로 Vulkan 드라이버가 없는 곳에서도 core가 로드됩니다. 헤더: 시스템의 것, 없으면 가져온 Vulkan-Headers.
  - Linux core는 오래된 배포판에서도 로드되도록 libstdc++를 정적으로 링크합니다(glslang이 C++이기 때문).
  - 여기서 Windows용으로 크로스 빌드했습니다. DLL은 Vulkan이나 C++ 런타임 DLL을 import하지 않고 `retro_*`만 export합니다. macOS와 Android core는 그대로 빌드됩니다. Linux나 Windows의 RetroArch에서는 아직 실행해 보지 않았습니다.

## 2026-12-11: 런처 없이 시작하는 게임, 게임 코드로 답한 두 가지 보고 {#2026-12-11-games-start-without-the-launcher-two-reports-answered-from-the-games-code}

- **`x2-player "<game folder>"`** ([#15](https://github.com/PabloVSouza/typex2-recomp/issues/15), 아케이드 캐비닛):
  - `--game-lib` 없이 실행하면 플레이어는 폴더의 `game.exe`(base, size, entry)를 읽고, 런처의 `work/games/*/lib/`에 있는 라이브러리를 하나씩 열어 일치하는 것을 찾은 다음, 그곳에 있는 그 게임의 `x2.env`를 적용합니다. 파일의 줄은 이미 설정된 변수를 덮어쓰지 않습니다.
  - 런처는 설정이 바뀔 때마다, 그리고 예전 설정의 경우 시작할 때 그 파일을 씁니다. Android의 `x2.env`에 `X2_FULLSCREEN`을 더한 것입니다.
  - 임시 데이터 폴더에 빌드한 라이브러리로 KOF '98 UM에서 테스트했습니다.
- **정보 → PATH에 추가** (`player_path.rs`):
  - macOS / Linux: `~/.local/bin`에 표시를 단 스크립트, macOS에서는 표시를 단 `~/.zprofile` 줄도 추가합니다.
  - AppImage: 스크립트가 AppImage를 `--x2-player`로 실행하고, 런처가 자체 플레이어를 exec합니다.
  - Windows: PowerShell로 kit의 `bin`을 사용자의 Path에 추가합니다.
  - 임시 HOME을 쓰는 단위 테스트가 스크립트, 프로필 줄, 외부 파일을 건드리지 않는 것을 확인합니다.
- **KOF XII의 DIFFICULTY가 동작합니다** ([#17](https://github.com/PabloVSouza/typex2-recomp/issues/17)):
  - 이 값은 0x6e7458의 설정 싱글턴에 있습니다(+8: 0 EASY, 1 NORMAL, 2 HARD). 이 주소는 설정을 저장한 상태와 저장하지 않은 상태로 부팅한 메모리 덤프를 비교해서 찾았습니다.
  - 아케이드 코드는 CPU 레벨을 `0.1 × (stage − 1) + 0.5 × difficulty`로 설정하고 0..1로 제한합니다. EASY에서 추적한 대전은 0.0을 읽었습니다.
  - 설정은 SAVE & EXIT 후에도 유지됩니다. "versus" 모드에서는 게임이 대신 +0x24를 읽습니다.
- **Samurai Shodown EoD의 피** ([#16](https://github.com/PabloVSouza/typex2-recomp/issues/16)): GAME SETTING은 `sv/CONFIG.BIN`이 로드되었을 때만(0x18aa9b0의 플래그, 0x41e0b8의 로더가 설정) BLOOD가 있는 메뉴를 고릅니다. 새로 설치한 경우 첫 SAVE & EXIT 후에 나타납니다. BLOOD ON이면 대전에서 피가 그려집니다.

## 2026-12-08: KOF MI RA의 타격음 {#2026-12-08-kof-mi-ras-hit-sounds}

- **일회성 버퍼는 끝에서 처음으로 되감깁니다.** "일부 타격 효과음이 들리지 않음"으로
  보고되었습니다([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)). 게임은 각
  사운드를 풀에 복제하고, 그 사본을 `Play`만으로 다시 재생합니다(대전 한 번에
  `SetCurrentPosition` 호출 6번). `advance`(`dsound.c`)는 끝까지 재생한 비반복 버퍼의
  커서를 끝에 그대로 두었기 때문에, 스크립트로 진행한 대전에서 133번의 재생 중 70번이
  끝에서 시작해 즉시 멈췄습니다. DirectSound(와 Wine)는 커서를 0으로 되돌리므로 여기서도
  그렇게 했습니다. 타격음이 돌아오면서 대전 오디오는 평균 3.8 dB 커졌습니다.

## 2026-12-07: 키보드 하나로 두 명의 플레이어 {#2026-12-07-two-players-on-one-keyboard}

- **패드처럼 동작하는 키.** 독립형 플레이어의 키보드는 고정되어 있었습니다(플레이어 1은
  화살표와 Z X C V, 플레이어 2는 스타트와 코인만). 이제 각 플레이어의 키는 게임패드를
  대신합니다. 방향, 스타트, 코인, 패드의 버튼 10개이며, 버튼은 게임의 패드 배치가 정한
  것을 누르므로 모든 게임이 자기 버튼을 갖게 되고 사용자 지정 `X2_PAD`도 키에 적용됩니다.
  키는 브라우저처럼 위치로 이름을 붙이므로(KeyboardEvent.code), 런처의 키보드 섹션이
  누르는 그대로 키를 캡처하고 기본값과 다른 부분을 `X2_KEYS`로 저장합니다
  (`keymap_init`, `platform_sdl.c`).

## 2026-12-07: 모든 게임의 해상도, 화면비, 디스플레이 모드 {#2026-12-07-resolution-aspect-ratio-and-display-mode-for-every-game}

- **SD 모드.** CRT에서 4:3을 원한다는 요청([#15](https://github.com/PabloVSouza/typex2-recomp/issues/15)):
  KOF XII는 I/O 보드 정보의 한 바이트(`0x6da3c4`)로 1280×720이나 640×480을 고르며, 이는
  Samurai Shodown EoD를 전환하는 것과 같은 기능 목록 순서입니다. 이제 `X2_HD=0`이 모든
  게임에 적용됩니다. 14개 게임 모두에서 실행해 보니 SSF4 AE, 두 BlazBlue, KOF XII, Persona 4
  Arena에서도 640×480이 나옵니다. SSF4 AE와 BlazBlue CT는 4:3 화면을 배치하고(BlazBlue는
  아트의 양옆을 잘라 냅니다), KOF XII는 16:9 화면을, BlazBlue CS와 Persona 4 Arena는 5:3
  화면을(1280×768에서처럼) 레터박스 사이에 그립니다. `x2_picture_height`(`boot.c`)가 각
  프런트엔드에 그 띠를 알려 주며, KOF XIII Climax의 잘라 내기를 일반화한 것입니다.
- **화면비와 디스플레이 모드.** 세 렌더러가 공유하는 `gfx_present_fit`의 `X2_ASPECT`
  (stretch, 4:3, 16:9). `X2_DISPLAY_MODE`는 전체 화면에서 디스플레이를 전환합니다. 런처는
  각 게임의 해상도를 보여 주고(`games.rs`), RetroArch core에는 Resolution 옵션이 있습니다.

## 2026-12-06: 인코딩과 상관없이 게임 출력을 읽는 런처 {#2026-12-06-the-launcher-reads-game-output-whatever-its-encoding}

- **런처에서 시작한 게임이 UTF-8이 아닌 줄을 출력하면 멈췄습니다.** 런처는
  Rust의 `lines()`로 출력을 읽었는데, 이 함수는 잘못된 UTF-8에서 실패하고
  `map_while(Ok)`가 reader를 끝냈습니다. 그 뒤로는 아무도 파이프를 비우지 않아서, 게임은
  다음 쓰기에서 막혔습니다. KOF '98 UM은 멤버 선택에서 Shift-JIS를 출력하고 테스트 메뉴의
  SAVE&EXIT에서 멈췄습니다([#14](https://github.com/PabloVSouza/typex2-recomp/issues/14)).
  셸에서 시작하면 절대 멈추지 않았습니다. 이제 `output_lines`(`lib.rs`)가 게임과 빌드
  도구 모두에 대해 잘못된 바이트를 대체합니다.

## 2026-12-06: Gouketsuji의 스트리밍 사운드 {#2026-12-06-gouketsujis-streamed-sound}

- **크기가 프레임 단위로 나누어떨어지지 않는 DirectSound 버퍼**는 바이트 링으로 재생됩니다.
  Gouketsuji는 22050바이트 청크를 56447바이트짜리 16비트 스테레오 버퍼에 크기로 나눈
  나머지 오프셋으로 스트리밍하므로, 한 바퀴 돌 때마다 프레임이 시작하는 위치가 (여기서는
  3바이트씩) 움직입니다. 믹서는 그 위상을 추적하고 버퍼 끝을 넘어 프레임을 읽습니다.
  프레임 정렬 읽기는 첫 바퀴 이후 음악을 잡음으로 만들었습니다
  ([#13](https://github.com/PabloVSouza/typex2-recomp/issues/13)). 프레임 단위 크기의
  버퍼(다른 모든 게임)는 예전과 똑같이 읽힙니다.

## 2026-12-05: 볼륨 텍스처 {#2026-12-05-volume-textures}

- 세 렌더러 모두에서 **볼륨(3D) 텍스처**를 지원합니다(GL `GL_TEXTURE_3D`, Metal
  `MTLTextureType3D`, Vulkan 3D 이미지). D3D9 / D3D8 `CreateVolumeTexture`(LockBox,
  UnlockBox, GetLevelDesc)와 D3DX의 `D3DXCreateVolumeTextureFromFileInMemoryEx`도 구현했습니다.
  업로드는 큐브 면처럼 레벨 l의 슬라이스 z를 `z << 4 | l`로 지정합니다. 프런트엔드가 볼륨을
  BGRA8로 변환하므로(또는 RGBA16F / RGBA32F를 유지), 렌더러는 압축되거나 16비트인 3D 형식을
  다루지 않습니다. Persona 4 Arena는 일부 스테이지에서 하나(128×128×8 DXT1)를 불러오며,
  이것이 없어서 그곳에서 크래시가 났습니다
  ([#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)).

## 2026-12-02: macOS와 Android에서 모든 게임을 직접 테스트 {#2026-12-02-every-game-tested-by-hand-on-macos-and-android}

- 메인테이너가 Samurai Shodown: Edge of Destiny(진행 중)를 제외한 모든 지원 게임을 macOS와
  Android 앱에서 플레이했습니다. 문서에서 "스크립트로 진행" 및 "아직 직접 플레이하지 않음"
  표기를 뺐습니다. RetroArch 상태는 바뀌지 않았습니다.

## 2026-12-01: Persona 4 The Ultimate in Mayonaka Arena, XACT 3 {#2026-12-01-persona-4-the-ultimate-in-mayonaka-arena-xact-3}

- **XACT 3** (`hle/xact.c`): COM으로 만드는 Persona 4 Arena의 사운드 엔진입니다. 전역 설정
  (카테고리, 변수), 사운드 뱅크(단순 및 복합 cue, sound, track, play-wave 이벤트, wave와
  sound 변형), 메모리 내 wave 뱅크(MS ADPCM과 PCM)를 읽고, cue의 voice를 DirectSound
  출력에 믹싱합니다. 레이아웃은 FAudio의 FACT를 따릅니다. 아직 미구현: RPC 곡선, DSP,
  전환, 볼륨 / 피치 이벤트, 알림, 스트리밍 뱅크.
- **Persona 4 Arena**는 사운드 시작과 NESiCAxLive 부팅을 통과하고 오프라인으로 attract
  mode를 재생합니다("NESiCA can't be used"). libnesys는 각 응답에서 상태를 먼저 읽고
  (1 = ok: hello, 전역 IP, 네트워크 설정), `card_id` 키를 카드로 받아들이며(이것이 MSXML 4로
  이어집니다), hello 후에는 카드 상태 요청 0x2를 기다리는데, 이에 응답 0x106(카드 없음)으로
  답합니다. 코인과 스타트가 동작하고, 두 가지 요청에 더 응답하면 캐릭터 선택(로스터,
  프로필, 타이머)이 나타납니다: 게임 시작(0x4, 응답 0x110)과 수입 로그(0x1d, 요청의 처음
  8바이트를 되돌려 주는 응답 0x124). 그 장면은 NESiCA 작업 큐가 비기를 기다립니다.
  `CreateFontA`가 실제 글꼴을 만듭니다(예전에는 대체 핸들이어서 `GetGlyphOutline`에 글꼴이
  없었고 게임은 `bad_alloc`을 냈습니다).
- **대전:** 캐릭터 스크립트는 TXAC로 암호화되어 있고, 이 덤프에는
  `TypeXmulti/txac` 키가 없습니다(KOF XIII Climax의 키로는 열리지 않습니다). TeknoParrot /
  OpenParrot과 windowsarcadeloader는 소스에 게임별 서비스 키를 담고 있지만, 이 프로젝트는
  키를 하나도 저장하지 않습니다(메인테이너의 결정). 런처가 고정된 커밋의 OpenParrot 소스를
  다운로드해 키의 SHA-256을 검사하고 게임 폴더에 씁니다(`keys.rs`). 키가 있으면 대전이
  HUD, 해설, 사운드(최대 8개의 XACT voice)와 함께 실행됩니다. 패널은 BlazBlue와 같으며
  (A B C D가 SHOT1-4), Metal과 GL이 캐릭터 선택을 똑같이 그립니다.

## 2026-11-30: Chaos Breaker {#2026-11-30-chaos-breaker}

- **Chaos Breaker** (Type X, 2004, `chaosbreaker`): Taito 자체 엔진을 쓰는 첫 게임으로,
  macOS에서 실행됩니다. attract mode, 코인 / 스타트, How to Play, 캐릭터와 순서 선택,
  입력이 동작하는 대전, 테스트 메뉴. Metal과 GL이 같은 프레임을 그립니다. Win32 호출 두 개
  (`SystemParametersInfoA`의 작업 영역, `SearchPathA`)가 필요했습니다. Direct3D 8은 KOF MI
  Regulation A처럼 D3D9 위에서 동작하며, I/O 보드는 COM2의 JVS입니다.
- 패널이 BlazBlue와 같으므로(A B C D가 SHOT1-4), `padmap.c`, core의 스틱 프리셋, 런처의
  배치에서 그 계열에 합류했습니다. 오늘 앞서 추가한 KOF '98 UM FE가 core의 KOF 스틱
  프리셋에서 빠져 있었습니다.

## 2026-11-30: The King of Fighters '98 Ultimate Match Final Edition, D3DX의 BMP 파일 {#2026-11-30-the-king-of-fighters-98-ultimate-match-final-edition-bmp-files-in-d3dx}

- **KOF '98 UM Final Edition** (NESiCAxLive, `kof98umfe`)이 실행됩니다. macOS(Metal과 GL)에서
  attract mode, 테스트 메뉴, NESiCA 안내, 모드 / 멤버 / 순서 선택, 대전이 동작하고, Android
  앱에서는 스크립트로 진행한 대전이 60 fps로 실행됩니다(Vulkan, 프레임당 게임 작업 약 3 ms).
  KOF 2002 UM과 같은 방식으로 만들어져 새로운 I/O가 필요 없었습니다. 조작용 FAST I/O 보드
  (`iDmacDrv32.dll`), COM2의 NESiCA 카드 리더, nesys 파이프 클라이언트. 일본어 텍스트에는
  다른 NESiCAxLive 게임처럼 코드 페이지 932가 필요했습니다.
- **D3DX의 BMP 파일** (`image.c`: 비압축 8, 24, 32비트). attract mode가 약 2분 30초 뒤
  주소 0x410을 통한 호출에서 크래시가 났습니다. 게임은 로고 화면을 24비트 BMP에서
  `D3DXCreateTextureFromFileExA`로 불러오고, 각 결과를 확인하지 않은 채 초기화되지 않은
  변수에서 목록에 추가합니다. 실패한 로드가 그곳에 오래된 포인터, 즉 게임이 나중에 다시
  해제한 팔레트 텍스처를 남겼습니다. KOF 2002 UM은 같은 파일을 불러오며 attract mode에서
  같은 크래시가 있었습니다(이제 수정됨). BMP 이름을 쓰는 다른 게임인 KOF MI Regulation A는
  직접 불러옵니다(프레임 변화 없음).
- 그 과정에서 발견한 것: `X2_SHOT`은 `X2_SHOT_EXIT=1`을 설정하지 않으면 마지막 프레임 이후에도
  게임을 계속 실행하며, SIGTERM으로 멈춘 실행은 `ExitProcess(0)`을 기록합니다. 둘 다 게임이
  스스로 종료한 것이 아닙니다.

## 2026-11-26: 빈 텍스처 슬롯은 투명한 검은색으로 읽힘(BlazBlue CT의 Bang 스테이지) {#2026-11-26-empty-texture-slots-read-transparent-black-blazblue-cts-bang-stage}

- **Bang 스테이지의 검은 형상** (issue #7): 사원, 전경의 기둥과 사슬, 톱니바퀴가 모든
  렌더러에서 검은 실루엣으로 나왔습니다. 이들의 pixel shader는 sampler 0(두 번째 텍스처
  좌표)에서 오버레이를, sampler 1에서 diffuse 텍스처를 샘플링하며, 오버레이는 알파가
  0보다 큰 곳에서만 사용합니다. 게임은 이 메시들에서 sampler 0을 비워 두는데, 빈 슬롯을
  위한 우리의 대체 텍스처가 불투명한 검은색이어서 오버레이가 색을 검은색으로 곱해 버렸습니다.
  이제 GL, Metal, Vulkan에서 대체 값이 (0, 0, 0, 0)이며, 캐비닛이 분명히 반환하는 값입니다.
  모든 게임의 attract mode 스크린샷은 실행 간 타이밍 차이 외에는 변화가 없습니다(예전
  빌드를 다시 빌드해도 그만큼 스스로와 다릅니다).
- `X2_DRAWLOG_PX=x,y`는 GL draw 로그가 각 draw 후에 보고할 픽셀을 고릅니다.

## 2026-11-26: 스레드 실행 전의 스레드 id, 자체 스레드에서 재생하는 core(RetroArch에서 Gouketsuji 60 fps) {#2026-11-26-thread-ids-before-the-thread-runs-the-core-replays-on-its-own-thread-gouketsuji-60-fps-in-retroarch}

- **서버 인증 단계에서 멈추던 KOF 2002 UM의 부팅** (부팅 8번 중 약 1번): libnesys는
  `_beginthreadex(..., &entry->id)`로 파이프 스레드를 시작하고, 각 스레드는
  `GetCurrentThreadId`로 그 테이블에서 자신을 찾습니다. `CreateThread`가 스레드를 시작한 뒤에
  `*lpThreadId`를 썼기 때문에, 먼저 실행된 스레드는 자신을 찾지 못하고 종료했습니다. 이제
  `CreateThread`와 HLE `_beginthreadex`는 스레드를 일시 중단 상태로 만들고, id를 쓴 다음
  재개합니다. 16번의 부팅 중 16번이 통과했고, 모든 게임의 attract mode를 확인했습니다.
- **RetroArch의 Gouketsuji: 60 fps** (대전에서 약 46이었음). 세 가지 제한이 겹쳐 있었습니다.
  - **`retro_run` 안의 재생.** core는 게임의 프레임을 RetroArch의 스레드에서 재생했는데,
    `video_cb`의 vsync 대기와 오디오 동기화와 직렬로 이어졌습니다(재생 4-6 ms + 4-8 +
    4-6 ms). 이제 Vulkan core는 자체 스레드에서 재생합니다(예전 방식은
    `X2_REPLAY_THREAD=0`). `retro_run`은 호출마다 재생된 프레임 하나를 가져와, 재생과
    공유하는 lock 아래에서 복사해 냅니다. 그 과정의 함정 두 가지: 게스트의 시계가 재생된
    프레임 수를 세었는데, 스레드는 이를 한꺼번에 재생하므로 게스트가 두 배 속도로
    실행되었습니다(이제 프런트엔드에 넘긴 프레임을 셉니다, `gfx_clock_count_shown`). 또한
    재생된 프레임을 한꺼번에 모두 가져오거나, `gfx_vk_run_frames`가 두 프레임을 재생할 때
    호출당 하나로 세면, 한 프레임의 앞섬을 잃고 lockstep(30 fps)으로 돌아갔습니다.
  - **GPU.** 프레임당 약 146번의 렌더 타깃 전환(게임 해상도로 2048x1024 타깃에 스프라이트를
    만든 뒤 backbuffer로 복사): 2x에서 GPU 15 ms로, RetroArch 자체의 그리기와 함께 하기에는
    너무 많았습니다. 여기서는 2x가 세부 묘사를 더하지 않으므로, 이 게임은 backbuffer 기본값이
    1x입니다(7-11 ms). 렌더 영역을 줄이자 Mali에서 backbuffer pass가 6.2 ms에서 3.8 ms로
    줄었지만, 2048x1024 pass는 줄지 않았습니다(더 추진하지 않음).
  - **게임의 프레임 리미터** (이전 프레임 후 15.78 ms)가 RetroArch의 클럭과 어긋났습니다.
    core에서는 꺼져 있습니다(`X2_LIMITER=1`이면 유지). 리미터가 있으면 재생 스레드를 써도
    대전이 프레임당 18-24 ms로 실행되었습니다.
  - RetroArch의 SSF4: 스레드가 있든 없든 늦은 프레임의 비율이 같았습니다(각각 두 번 실행).
    리셋, 닫기, 게임 전환을 태블릿에서 확인했습니다.

## 2026-11-26: 0.7.0, NESiCAxLive 게임을 위한 Shift-JIS {#2026-11-26-070-shift-jis-for-the-nesicaxlive-games}

- KOF 2002 UM과 Gouketsuji를 위한 **코드 페이지 932** (`cp932.c`, 호스트의 iconv로 한 번
  생성한 테이블): `GetACP`, `GetCPInfo`, `IsDBCSLeadByte`, 양방향 변환,
  `GetGlyphOutlineA`, D3DX의 `DrawTextA`와 글꼴 이름. KOF 2002 UM의 부팅 화면이 올바르게
  읽힙니다. 클라이언트가 카드 없음을 보고하므로 NESiCA의 배타 제어가 실패했다고 표시됩니다
  (카드 id가 있으면 MSXML 4로 이어집니다).
- **Android의 Black 굵기**: Gouketsuji는 굵기 900을 요청합니다. 이를 위한 합성 볼드는 획을
  em / 9만큼 키웁니다(예전에는 em / 14).
- 태블릿에서 **RetroArch 실행**: KOF 2002 UM은 대전이 60 fps(프레임당 게임 작업 1.9 ms).
  Gouketsuji는 40-58 fps로 실행됩니다. 각 Present 후 자체 타이머를 기다리는데, 이것이
  RetroArch의 클럭과 직렬로 이어집니다. 두 프레임을 진행 중으로 두는 것도, 프레임을 전혀
  기다리지 않는 것도 모두 더 나빴습니다(큐에 쌓인 프레임을 재생). 릴리스 이후로 미뤘습니다.
- 0.7.0 릴리스: KOF 2002 UM, Gouketsuji, core의 설정과 터치 패드, Vulkan barrier 수정,
  OpenGL ES 16비트 텍스처.

## 2026-11-25: 터치 버튼 배치, 게임별로 모든 설정을 갖춘 RetroArch core, OpenGL ES 16비트 텍스처 {#2026-11-25-touch-button-layouts-the-retroarch-core-gets-every-setting-per-game-opengl-es-16-bit-textures}

- **터치 버튼** (독립형과 앱): 이 프로젝트의 배치, Neo Geo(A B C D를 한 줄로), 또는 네 개씩
  두 줄인 사용자 지정 패드(`X2_TOUCH_BUTTONS`, 런처의 게임 설정). 버튼은 화면 가장자리에 더
  가까워졌고, COIN / START는 아래쪽 가운데로 옮겼습니다(세 열이나 네 열이라 공간이 없으면
  위쪽으로).
- **오버레이 공유** (`overlay.c`): FPS 카운터와 터치 패드를 `platform_sdl.c`에서 변경 없이
  분리했으므로(독립형의 GL 프레임은 바이트 단위로 동일), core도 이를 그립니다. GL에서는
  RetroArch의 framebuffer에, Vulkan에서는 오버레이가 대기 중일 때 출력 이미지를 복사하는 대신
  그려서 그립니다(`gfx_vk_output`). RetroArch의 포인터는 터치에 순서대로 번호를 매기므로, 각
  터치를 이전 프레임에서 가장 가까운 손가락과 대응시킵니다.
- **화면 가장자리까지.** RetroArch는 core의 이미지를 레터박스 처리하므로, 화면 안에 그린
  오버레이는 그 가장자리에서 끝났습니다. 터치 패드나 FPS 카운터가 보이는 동안에는 core의
  이미지가 디스플레이의 형태를 따르고(JNI로 Android에 요청: `getRealMetrics`, 회전에 대비해
  초당 한 번), 화면은 그 가운데에, 세로 방향일 때는 위쪽에 두고 그 아래에 패드를 둡니다.
- **Core options**는 앱 게임 페이지의 모든 설정을 담습니다. RetroArch의 "Save Game Options"
  없이도 게임별로: core는 `<saves>/typex2/<game>.opt`를 유지하고, 게임이 시작될 때 그 값을
  메뉴에 넣으며(`RETRO_ENVIRONMENT_SET_VARIABLE`) 변경할 때마다 저장합니다. 현재 게임의
  사용자 지정 터치 슬롯만 나열됩니다(버튼 계열당 여덟 개, 게임의 버튼 이름으로 표시).
  `x2.env`는 디버깅 스위치를 유지하며, core의 설정이 그보다 우선합니다(`x2_boot`가 `x2.env`를
  다시 읽은 뒤 `x2_env_override`).
- **OpenGL ES가 KOF '98 UM의 스프라이트를 검게 그렸습니다.** 팔레트가 A1R5G5B5 텍스처이고
  `GL_BGRA` + `GL_UNSIGNED_SHORT_1_5_5_5_REV`로 업로드되는데, OpenGL ES 3은 이를 거부하므로
  팔레트가 비어 있었습니다. 이제 이것(과 A4R4G4B4)은 업로드할 때 `5_5_5_1` / `4_4_4_4`로
  변환됩니다. 태블릿과 Mac에서 팔레트 텍스처를 덤프해서(`X2_DUMPTEX`) 찾았습니다.
- `retro_host`에 core 옵션(`--option`, `--option-at`)과 터치(`--touch`)가 생겨, RetroArch
  없이도 테스트할 수 있습니다.

## 2026-11-25: The King of Fighters 2002 Unlimited Match {#2026-11-25-the-king-of-fighters-2002-unlimited-match}

- **같은 날 두 번째 NESiCAxLive 게임**, TeknoParrot 형식의 덤프입니다
  ([페이지](Game-KOF-2002-UM.md)). 누락된 import 24개(OLE Automation, ANSI GDI 글꼴, named
  pipe, debug D3DX)를 채운 뒤에도 NESiCAxLive 클라이언트 없이는 시작하지 않았습니다. 매초
  `\\.\pipe\nesys_games` 파이프를 다시 시도합니다.
- **클라이언트** (`hle/nesys.c`): 응답이 생길 때까지 overlapped 읽기가 대기 상태로 남는
  파이프입니다. 부팅 순서의 요청과 그것이 기다리는 응답은 게임 자체의 코드에서 알아냈습니다.
  응답 파서가 응답 유형을 이벤트에 매핑하고, 각 부팅 상태가 기다리는 이벤트를 표시한 뒤
  요청 번호를 넣는 송신 함수를 호출합니다. 빈 페이로드면 충분합니다(게임은 내용과 상관없이
  그 이벤트를 완료로 표시합니다). 빈 `card_id`는 MSXML 4 요청으로 가지 않게 합니다.
- **그 과정에서:** iDmacDrv32 함수는 cdecl입니다(HLE의 stdcall 정리가 저장된 `this`를
  망가뜨렸습니다). 객체가 아닌 것에 대한 대기는 Windows처럼 즉시 실패합니다. 빈 글리프는
  `GDI_ERROR`가 아니라 0바이트입니다(그렇지 않으면 4 GB `new`와 `std::bad_alloc`이
  되었습니다. 이제 `RaiseException`이 C++ 타입과 게스트 호출 체인을 알려 줍니다). JVS의
  NESiCA 카드 리더(`0x26`, `0x61`, `0x62`). A B C D는 캐비닛 SHOT1-4(`padmap.c`의
  `kof_button`).
- Metal과 GL 프레임이 동일하고, 나머지 열 개 게임은 변화가 없습니다. 태블릿에서: 스크립트로
  진행한 대전이 프레임당 게임 작업 약 1.3 ms로 60 fps.

## 2026-11-25: Gouketsuji Ichizoku Matsuri Senzo Kuyou, Vulkan write-after-write barrier {#2026-11-25-gouketsuji-ichizoku-matsuri-senzo-kuyou-vulkan-write-after-write-barriers}

- **새 게임** (Discord에서 요청), NESiCAxLive 빌드(버전 1.0.1, 2011/12/1). 첫 실행부터
  대전까지 하루가 걸렸습니다. 자세한 내용은 [게임 페이지](Game-Gouketsuji-Matsuri.md)에
  있습니다.
  - 누락된 import 18개(와이드 문자 파일, 레지스트리, ini 호출, 파일 매핑,
    `d3dx9_39.dll`), 그다음 레지스터로 읽는 Taito의 `iDmacDrv32.dll` I/O 보드
    (`hle/idmac.c`): 두 노드 모두 연결된 것으로 읽혀야 하며, 그렇지 않으면 게임이 FAST IO
    INITIALIZE ERROR를 표시합니다. 플레이어당 노드 하나입니다.
  - 태스크 시스템은 `longjmp`로 태스크를 빠져나옵니다. lifter는 MSVC의 `_setjmp3` 호출마다
    호스트 `setjmp`를 짝지어 두고, 게스트가 다시 점프하면 디스패처가 그곳에서 재개합니다.
  - 모든 것을 `ID3DXSprite`로, 테스트 메뉴는 `ID3DXFont`로 그립니다. 이제 둘 다 실제로
    구현되었습니다(`hle/d3dx_sprite.c`, `hle/d3dx_font.c`).
  - 오프닝 동영상: sample grabber가 무엇을 요청하든 KOF XII의 1280×720 YV12를 보고했고(게임이
    480행 텍스처에 720행을 복사했으며, store watchpoint로 찾았습니다), `WaitForCompletion`이
    즉시 "완료"라고 답했습니다.
  - Metal과 GL 프레임이 바이트 단위로 동일하고, 나머지 아홉 개 게임의 attract mode는 변화가
    없습니다. 태블릿에서: 앱에서 스크립트로 진행한 대전이 60 fps.
- **Vulkan validation (#7):** `X2_VK_VALIDATE=1`은 Khronos의 layer를 동기화 검사와 함께
  실행합니다. 태블릿(데이터 폴더에 layer를 넣은 debug 앱)에서 BlazBlue CT가
  WRITE_AFTER_WRITE를 보였습니다. 여전히 `TRANSFER_DST`인 타깃으로의 `StretchRect`와 연속된
  텍스처 업로드에 barrier가 없었는데, layout이 바뀌지 않으면 `transition()`이 아무것도 기록하지
  않기 때문이었습니다. `to_transfer_dst()`가 write-to-write barrier를 추가합니다. 이제 대전
  내내 layer가 조용하고, CT는 늦은 프레임 없이 여전히 60 fps를 유지합니다. NVIDIA의 데스크톱
  드라이버는 그 쓰기를 순서 없이 실행하고 있었을 수 있습니다.
- **Android 팩은 런타임을 담고 있습니다:** 런타임 수정은 팩을 다시 빌드해서 push해야 합니다.
  앱(`x2app`)만 다시 빌드하면 런처만 바뀝니다.

## 2026-11-23: 해제된 텍스처가 레벨을 해제함(BlazBlue CT 크래시) {#2026-11-23-released-textures-free-their-levels-blazblue-ct-crash}

- **보고 (#6, Windows):** BlazBlue CT가 약 11,000 프레임 후 크래시했습니다:
  `vm_alloc(00000000, 100020, heap-large) failed`, 그다음 게임이 돌려받은 NULL에서 호스트
  fault.
- **macOS에서 재현:** 사용 중인 게스트 메모리가 attract mode 대전마다 약 300 MiB씩
  늘어났습니다(27,000 프레임에서 1.25 GB, 게스트의 메모리는 2 GB). 살아 있는 큰 블록은 한
  로더(`0x415750`)에서 쌍으로 나왔습니다. 텍스처와 그 시스템 메모리 스테이징 사본으로,
  채운 다음 `UpdateTexture`로 복사합니다.
- **원인:** 텍스처의 레벨 surface는 텍스처로부터의 참조와 게스트 메모리의 픽셀을 가진 COM
  객체입니다. 텍스처를 해제하면 텍스처는 해제되었지만 그 참조는 끝내 놓지 않았으므로, 모든
  레벨이 살아 있었습니다. 모든 게임이 이렇게 누수가 있었고, CT는 대전마다 텍스처를 새로
  불러옵니다.
- **수정:** 텍스처(또는 큐브 텍스처)를 파괴하면 레벨을 해제하고(`x2_com_release`), 레벨은
  마지막 참조가 사라질 때 픽셀을 해제합니다. 게임이 아직 잡고 있는 레벨(`GetSurfaceLevel`)은
  계속 살아 있습니다. 세이브 스테이트를 사용 중이면 텍스처는 예전처럼 유지되다가 keep 목록에서
  빠질 때 레벨을 해제합니다. 이제 CT는 30,000 프레임 동안 약 400 MiB에서 안정됩니다.

## 2026-11-19: Android의 RetroArch 입력, Vulkan에서의 SSF4 텍스트 {#2026-11-19-retroarch-input-on-android-ssf4s-text-on-vulkan}

- 아케이드 스틱으로 RetroArch에서 MP+MK(Focus Attack)가 실패했습니다. 스틱은 두 버튼을 하나의
  evdev 리포트로 보고하지만, Android는 RetroArch에 키 이벤트를 하나씩 넘기며 Input Block
  Timeout 0이면 두 번째가 16-31 ms 뒤에 도착합니다. 2 ms로 해결됩니다(RetroArch 설정, 문서화함).
  `getevent -lt`와 비교한 `X2_PADLOG`로 알아냈습니다. 이제 방향도 기록하며, 그 덕분에 초필살기
  커맨드 실패가 프런트엔드가 아니라 스틱에서 왔다는 것을 알았습니다.
- Vulkan에서 SSF4의 작은 텍스트 주변에 생기는 얼룩: 글리프 캐시는 한 글자씩 채워지는데, 새
  Vulkan 이미지에는 해제된 텍스처가 그 메모리에 남긴 내용이 들어 있습니다(GL과 Metal은 0으로
  채운 저장 공간을 줍니다). 이제 첫 업로드가 부분 업로드인 텍스처는 먼저 지웁니다. 그 과정에서
  `X2_DXT_CHECK=1`(GPU DXT 디코딩 결과를 다시 읽어 CPU 디코더와 비교)로 디코더 문제는 배제했습니다.

## 2026-11-18: Android에서 60 fps로 실행되는 Samurai Shodown: Edge of Destiny(SD 모드) {#2026-11-18-samurai-shodown-edge-of-destiny-at-60-fps-on-android-sd-mode}

- HD 스위치는 시스템 스위치 bit 0이 아니었습니다. `main`은 I/O 보드 기능 목록의 첫 번째
  function code의 bit 0을 검사합니다(스위치 입력, 0x01이므로 보드가 응답하면 항상 HD). 코인
  입력을 먼저 나열하면 SD 모드 640×480이 됩니다. 태블릿에서 대전 프레임당 GPU 시간이 HD의
  16.5 ms에 비해 약 11 ms이므로, 대전이 60 fps를 유지합니다. Android에서는 SD가 기본값이며,
  `X2_HD`로 선택합니다.
- Vulkan present는 swapchain 이미지를 지우고 게임 이미지를 그 안에 blit했습니다. Mali-G57에서는
  이 때문에 4:3 화면이 끝나는 화면 타일에 쓰레기 블록이 남았고, 동영상의 화면 녹화에서는
  검은 화면 위에 오버레이만 있는 단일 프레임이 보였습니다(blit 없이 clear). 이제 present는
  하나의 render pass입니다: clear, quad로 그린 화면, 오버레이.

## 2026-11-18: Android와 런처에서의 Samurai Shodown: Edge of Destiny {#2026-11-18-samurai-shodown-edge-of-destiny-on-android-in-the-launcher}

- **런처:** 게임이 8버튼 스틱 프리셋과 함께 목록에 올라갔습니다(이미지 크기 0x3344000, 진입점
  0x4d9fa0. `launcher.exe`도 같은 식별값을 가지며, `game.exe`를 먼저 찾습니다).
- **버튼:** 테스트 메뉴의 INPUT TEST에서 A B C R이 캐비닛 SHOT1-4에 있어 BlazBlue의 패널과
  같습니다. 기본 패드 배치도 같고, D 자리에 R이 있습니다.
- **Vulkan shadow map:** `x2_t2d` / `x2_t2dp`로만 읽는 pixel 2D sampler
  (`Sm3Info.samplers_shadow`)는 `X2_SHADOW<n>` 변형(pixel shader 변형 키 bit 1-16)에서
  `sampler2DShadow`가 되며, compare sampler로 샘플링합니다(depth 형식이 필터링을 지원하면
  linear). Metal도 같은 마스크를 사용합니다. 명시적 LOD로도 읽는 sampler는 절대 depth2d가 되지
  않습니다. 덤프한 모든 shader가 shadow define이 있든 없든 glslang으로 컴파일됩니다.
- **Shadow map 테두리:** 게임은 테두리를 1.0f의 비트(0x3f800000), 즉 "맵 바깥은 밝음"으로
  설정합니다. 색으로 읽으면 투명한 검은색, depth 0이었으므로, 캐릭터 주변 사각형 바깥의 바닥이
  그림자 속에 있었습니다. compare sampler는 테두리의 빨간 채널(depth)을 사용합니다.
- **Android:** 테스트 태블릿의 Vulkan에서 게임 60 fps로 실행되지만, GPU가 대전 프레임당 약
  16.5 ms가 필요하므로(1152×648의 장면, ~9 ms) 디스플레이에서 프레임이 떨어집니다.

## 2026-11-17: Samurai Shodown: Edge of Destiny의 대전 렌더링 {#2026-11-17-samurai-shodown-edge-of-destinys-fights-render}

- **스테이지:** `ID3DXMesh::DrawSubset`으로 그리는 `.X` 메시인데, 그 `SetStreamSource` 호출이
  인수를 하나 덜 넘겼습니다. stride가 쓰레기 값이어서 모든 삼각형이 무너졌습니다. 이제 메시
  코드의 게스트 호출은 인수 개수를 셉니다.
- **캐릭터:** 검은 실루엣. 그 shader는 점광원을 더하는데, 광원이 없으면 1/range 상수가
  무한대입니다. D3D9의 `cmp`는 다른 쪽을 선택하지만, 변환된 코드는 양쪽을 섞었고 inf × 0이
  NaN이 되었습니다. 이제 `cmp` / `cnd`는 선택 연산이며(boolean 벡터를 쓰는 `mix`, MSL
  overload), `pow(0, 0)`은 D3D9 하드웨어처럼 1입니다. 덤프한 774개 shader 중 136개가 바뀌며,
  모두 컴파일됩니다(Metal, Vulkan용 glslang).
- **Effect 상태:** `D3DXFX_DONOTSAVESTATE` 없는 `Begin`은 pass가 바꾸는 각 디바이스 상태를
  기억하고, `End`는 D3DX처럼 이를 복원합니다.
- 다른 모든 게임의 attract mode를 다시 확인했습니다.

## 2026-11-17: Samurai Shodown: Edge of Destiny 부팅 {#2026-11-17-samurai-shodown-edge-of-destiny-boots}

- **새 게임:** `game.exe`에서 만든 `games/sse`. macOS에서 attract mode, 동영상, 코인, 캐릭터
  선택, 스토리 화면, 대전이 60 fps로 실행됩니다.
- **HD 모드:** 시작 시 I/O 보드의 시스템 스위치 bit 0이 HD 모니터(1280×720)를 선택합니다.
  돌아다니는 `game.exe` 사본들은 JVS 시작 호출과 그 대기가 NOP 처리되어 있어서, 폴링 전에
  스위치를 읽었습니다. `kPatches` 항목이 이를 복원하고, 에뮬레이션된 보드가 이 게임에 대해
  그 비트를 설정합니다. 이제 1280×720이 디스플레이 모드에 포함됩니다.
- **D3DX 메시:** 바이너리 `.X` 리더와 `ID3DXMesh`(`hle/d3dx_mesh.c`). 시작 시 38개의 메시를
  불러옵니다.
- **다른 게임과 공유하는 수정:** `PrimitiveMiscCaps`가 더 이상 `NULLREFERENCE`를 주장하지
  않습니다(DXUT 방식의 열거가 디바이스를 버렸습니다). REF와 SW 디바이스는 사용할 수 없습니다.
  `joyGetNumDevs`는 Windows처럼 16을 반환합니다. `IDirectSoundNotify`는 버퍼의 참조 카운트를
  공유합니다(게임의 재조회가 해제된 객체를 반환해서 텍스처 쪽으로 크래시가 났습니다). 디바이스
  swap chain. 다른 모든 게임의 attract mode를 확인했고, shader 변환기의 GLSL, ESSL, Vulkan
  출력은 덤프한 774개 shader 모두에서 바이트 단위로 동일하며, MSL은 컴파일됩니다.
- **Shadow map (Metal):** 2D sampler의 depth 텍스처를 NVIDIA 하드웨어처럼, 즉 z(z/w)와 저장된
  depth의 필터링된 비교로 읽습니다. `depth2d` shader 변형과 compare sampler.
- **미해결:** 대전의 주 3D pass가 거의 검습니다(정점 색과 상수는 정상으로 보이며, 원인은 아직
  찾지 못했습니다).

## 2026-11-17: Android의 RetroArch에서 세이브 스테이트 테스트 {#2026-11-17-save-states-tested-in-retroarch-on-android}

- 태블릿에서 BlazBlue CT의 attract 대전으로 **테스트**: 저장 343-370 MB, 일시 정지 약 20 ms,
  복사 230-270 ms. 불러오기 일시 정지 17 ms, 복원 190 ms.
- **불러오기가 조용히 거부됨:** RetroArch는 각 불러오기 직전에 "Undo Load State" 백업을
  직렬화하는데, core가 0.5 초 안의 두 번째 작업을 모두 거부했습니다(되감기와 run-ahead를
  위한 것이었음). 이제 1 초 안의 세 번째 작업만 메시지와 함께 거부합니다.
- **동영상 후 1초 일시 정지:** DirectShow feeder 스레드는 동영상보다 오래 살아 있는데 정지
  지점이 없어서, 모든 스테이트가 1 초 폴백을 기다렸습니다. 이제 33 ms sleep에서 멈춥니다.
  정지가 느리면 그것을 붙잡은 스레드를 기록합니다.
- RetroArch는 저장 후 파일을 압축합니다(태블릿에서 343 MB에 약 20 초). 그때까지 Load
  State는 아무것도 하지 않습니다.
