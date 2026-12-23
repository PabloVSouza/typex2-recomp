<!-- translated from docs/Game-Samurai-Shodown-EoD.md at 733af81 -->

# Samurai Shodown: Edge of Destiny

> **2026-12-23 기준 번역입니다.** 이 페이지는 최신이 아닐 수 있습니다. 가장 정확한 최신 정보는 [영어 페이지](../Game-Samurai-Shodown-EoD.md)를 참고하세요. <!-- i18n-notice -->

![typex2-recomp에서 실행 중인 Samurai Shodown: Edge of Destiny](../images/sse.jpg)

Samurai Shodown: Edge of Destiny(サムライスピリッツ閃, *사무라이 스피리츠
섬*), SNK Playmore, 2008, Taito Type X2. `games/sse`. SHA-256이 `8a004756dc9ee6807738275e0fe247d14339265cb72b98008dc4bfc71555e3ab`인 `game.exe`로 테스트했습니다([테스트한 실행 파일](Game-Status.md#tested-executables) 참고).

**상태: 대전 동작**(macOS와 Android, 스크립트 입력). 무비가 있는 어트랙트 모드,
코인과 시작, 캐릭터 선택, 스토리 화면, 대전이 모두 동작하며, 스테이지와 툰
셰이딩된 캐릭터, 그 그림자까지 렌더링됩니다: macOS에서는 게임의 HD 모드
(1280×720)로 60 fps, Android 테스트 태블릿에서는 SD 모드(640×480)로 앱과
RetroArch 모두 60 fps입니다. 런처와 Android 앱에 들어 있습니다. macOS에서
스크립트로 진행한 아케이드(EASY, 1라운드)는 두 번 이기고 세 번째에 졌으며,
이어하기 후 캐릭터를 다시 골라 계속 싸웠습니다. 이후 스테이지, 보스, 엔딩은
스크립트로 도달하지 못해 실제 플레이를 기다리고 있습니다.

## 조작 {#controls}

기체에는 버튼 A B C R(SHOT1-4) 4개가 있습니다: BlazBlue와 같은 패널이며, D
자리에 R이 있는 같은 패드 배치를 씁니다([조작](Controls.md)).

## 피 {#blood}

피는 기본적으로 꺼져 있으며, 테스트 메뉴의 GAME SETTING은 게임이 설정을 저장한
뒤에야(`sv/CONFIG.BIN`) BLOOD를 보여 줍니다. 리컴프가 숨기는 것이 아니라 게임
자체가 그렇게 동작합니다. 켜려면:

1. 테스트 메뉴를 열고 GAME SETTING, SAVE & EXIT를 차례로 선택합니다. 이 첫 저장이
   설정 파일을 만듭니다.
2. 게임을 다시 시작하고 GAME SETTING을 다시 엽니다: 이제 CONTINUE 아래에 BLOOD가
   있습니다. 오른쪽으로 ON으로 바꾼 뒤 SAVE & EXIT.

## 파일 {#files}

게임 폴더에는 `game.exe`가 있어야 합니다: 런타임은 `launcher.exe`가 아니라 이것을
리컴파일합니다. 메시와 텍스처는 `Bin/`(`.K2MP` 아카이브), 컴파일된 이펙트는
`Shader/`, 무비는 `Bin/MOVIE`(WMV; `J_SD`에 SD판)에 있습니다.

## 필요했던 작업 {#what-it-needed}

- **HD 모드.** 시작할 때 게임은 I/O 보드 기능 목록의 첫 기능을 봅니다: 스위치
  입력(0x01)처럼 홀수 코드면 HD 모드, 즉 HD 무비와 함께 1280×720을 고르고, 아니면
  SD, 640×480(4:3)으로 돕니다. 에뮬레이션한 보드는 스위치 입력을 먼저 나열하므로
  게임은 HD로 돕니다. SD로 하려면 코인 입력을 먼저 나열합니다: Android의
  기본값이며, 테스트 태블릿에서 HD 대전 프레임은 GPU 시간이 약 16.5 ms(3D 장면은
  1152×648) 필요해 화면에 35-40 fps가 나왔습니다. SD는 약 11 ms가 필요합니다.
  `x2.env`의 `X2_HD=1` / `X2_HD=0`으로 고릅니다. 제공하는 디스플레이 모드에는
  1280×720이 들어 있습니다.
- **I/O 보드 시작.** 흔한 `game.exe` 사본에서는 보드 폴링을 설정하는 호출(`main`의
  0x40117a)과 첫 응답을 기다리는 부분이 NOP로 바뀌어 있어, `main`이 폴링 전에
  스위치를 읽었고 게임은 늘 SD로 돌았습니다. 리컴파일러는 그 바이트를 알아보면
  원래 명령을 되돌려 놓습니다(`lift.rs`의 `PATCHES`).
- **`.X` 메시.** 스테이지는 `.X` 메시입니다: `D3DXLoadMeshFromXInMemory`가 바이너리
  `.X` 파일(템플릿, 법선, 텍스처 좌표, 정점 색, 머티리얼, `DeclData`)을
  `ID3DXMesh`로 읽고, 게임은 그 `DrawSubset`을 호출합니다(`hle/d3dx_mesh.c`).
- **이펙트 상태.** `D3DXFX_DONOTSAVESTATE` 없는 `ID3DXEffect::Begin`은 패스가 바꾸는
  디바이스 상태를 저장하고, `End`가 D3DX처럼 이를 복원합니다.
- **D3D9 셰이더 수학.** 캐릭터 셰이더는 점광원을 더하는데, 광원이 없으면 그
  1/범위가 무한대입니다. 하드웨어의 `cmp`는 연산 없이 다른 쪽을 고르지만, 번역은
  양쪽을 섞었고 inf × 0이 캐릭터를 검게 만들었습니다. 이제 `cmp` / `cnd`는
  선택하며(불리언 벡터를 쓴 `mix`), `pow(0, 0)`은 D3D9 하드웨어처럼 1입니다.
- **섀도 맵.** 캐릭터의 그림자는 깊이 텍스처를 샘플링하는데, Type X2의 NVIDIA
  GPU에서는 필터링된 깊이 비교 결과가 나옵니다. Metal도 같게 하며(깊이 텍스처에
  바인딩된 샘플러마다 셰이더 변형에서 `sample_compare`), Vulkan과
  OpenGL(`sampler2DShadow`)도 같습니다. 게임은 샘플러의 테두리를 1.0f의 비트, 즉
  맵 밖의 깊이 1(빛을 받음)로 설정합니다: 비교 샘플러는 테두리의 빨강 채널을
  깊이로 씁니다. 스테이지는 같은 테두리로 맵의 색 사본(빨강에 깊이)도 읽습니다:
  색으로 보면 빨강 0.5지만, 그러면 빛 범위의 절반보다 먼 배경이 모두 그늘이
  지므로(캐릭터와 함께 움직이는 어두운 형태), 모든 렌더러가 게임의 의도대로 흰색을
  돌려줍니다. 투명한 검정은 맵 밖의 바닥을 모두 어둡게 남겨, 캐릭터를 따라다니는
  밝은 사각형이 생겼습니다. 다른 테두리 색은 드라이버에
  `VK_EXT_custom_border_color`가 있으면 Vulkan에서 정확합니다.
- **프레임 리미터.** 게임은 매 `Present` 전에 이전 `Present`가 돌아온 뒤 1/60초가
  지날 때까지 잠듭니다. 런타임은 `Present`의 속도를 스스로 맞춥니다.
  RetroArch에서는 프런트엔드의 프레임이 시작할 때 `Present`가 돌아오므로, 코어의
  매 프레임이 게임을 위해 1/60초를 통째로 기다렸습니다. 리컴파일러가 리미터의
  속도를 0으로 설정하며, 게임은 이를 제한 없음으로 받아들입니다.
- **Direct3D 열거.** 게임의 DXUT식 열거는 caps에
  `D3DPMISCCAPS_NULLREFERENCE`가 있는 디바이스를 버립니다. 이제 caps에 이를 넣지
  않으며, HAL 디바이스만 존재합니다.
- **DirectInput.** `joyGetNumDevs`는 Windows처럼 16(드라이버가 지원하는 조이스틱
  수)을 돌려줍니다. 0이면 게임의 DirectInput 설정이 실패했습니다.
- **DirectSound 알림.** 게임은 버퍼에 `IDirectSoundNotify`를 요청하고, 해제한 뒤
  다시 요청합니다: 이제 알림 인터페이스는 DirectSound처럼 버퍼의 참조 카운트를
  공유하며, 해제된 뒤 다시 건네지지 않습니다.
- **스왑 체인.** `GetSwapChain` / `GetNumberOfSwapChains`: 디바이스의 체인 하나.
- 작은 HLE들: 빈 레지스트리(키 없음), `GetAdaptersInfo`, 창 배치와 단축키, 메모리
  DC, D3DX 수학(`D3DXMatrixLookAtRH`, `D3DXMatrixPerspectiveFovRH`,
  `D3DXMatrixAffineTransformation`, 쿼터니언, `D3DXVec3Hermite`...),
  `D3DXFillTexture`, `D3DXFrameFind`, `D3DXCreateEffectFromFileA`, Ex가 없는
  텍스처 로더.

게임은 스마트카드 리더 클라이언트인 `Dic32.dll`을 이 `game.exe`가 실행하지 않는
코드에서만 엽니다.

## 알려진 문제 {#known-issues}

- **무비 깜박임**이 Android에서 있었습니다: 한 프레임짜리 검은 화면이 어떤
  실행에서는 1분에 몇 번, 다른 실행에서는 전혀 없었습니다. 검은 화면 위에
  오버레이가 보였는데, Vulkan present가 블릿 없이 지우기만 하면 그렇게 됩니다.
  이제 present는 한 패스로 화면을 그립니다(Mali GPU에서 4:3 화면 옆에 생기던
  쓰레기 블록도 없앴습니다). 이후로는 보이지 않았지만, 깜박임은 마음대로 재현된
  적이 없습니다.
- **Android에서 HD**(`X2_HD=1`): 테스트 태블릿에서 대전 프레임에 GPU 시간이 약
  16.5 ms 필요해, 대전은 대체로 60 fps를 유지하지만 큰 애니메이션(라운드 시작)에서
  떨어집니다. `X2_SCENE_SCALE=0.75`는 3D 장면을 75%로 렌더링합니다(HUD는 원래
  크기): 12.7 ms, 내내 60 fps.
- **컷신 소리**(Linux에서 보고됨,
  [#12](https://github.com/PabloVSouza/typex2-recomp/issues/12)): 아케이드 모드에서
  두 번째 스테이지 뒤 컷신의 대사가 끊겼다가 대전이 시작되면 돌아옵니다. 아직
  재현되지 않았습니다.
