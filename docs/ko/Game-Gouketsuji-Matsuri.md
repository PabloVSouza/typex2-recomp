<!-- translated from docs/Game-Gouketsuji-Matsuri.md at 733af81 -->

# Gouketsuji Ichizoku Matsuri Senzo Kuyou

> **2026-12-23 기준 번역입니다.** 이 페이지는 최신이 아닐 수 있습니다. 가장 정확한 최신 정보는 [영어 페이지](../Game-Gouketsuji-Matsuri.md)를 참고하세요. <!-- i18n-notice -->

![typex2-recomp에서 실행 중인 Gouketsuji Ichizoku Matsuri Senzo Kuyou](../images/goketsuji.jpg)

| | |
|---|---|
| 보드 | Type X2, NESiCAxLive (Atlus / Noise Factory; 이 빌드: 버전 1.0.1, 2011/12/1) |
| `games/` ID | `goketsuji` |
| 상태 | macOS와 Android 앱에서 **플레이 가능**: 오프닝 무비가 있는 어트랙트 모드, 코인 / 시작, 캐릭터 선택, 소리가 나는 대전, 테스트 메뉴. 테스트 태블릿에서 앱과 RetroArch 코어(스크립트로 진행한 대전) 모두 대전이 60 fps. |
| 실행 파일 | `Game.exe` (런타임과 런처는 대소문자와 상관없이 찾습니다). |
| 테스트한 SHA-256 | `49efbf1cc34ce912eec5385224fdd0ea5be9736cd25cf2fb83e59fc5e3bb509d` (`Game.exe`). [테스트한 실행 파일](Game-Status.md#tested-executables) 참고 |
| 해상도 | 640×480 |

## 조작 {#controls}

게임 자체의 BUTTON SETTINGS는 약 / 강 펀치를 기체 버튼 1과 2에, 약 / 강 킥을 4와
5에 둡니다. KOF의 A C 위 B D와 같은 버튼이므로, 패드는 버튼 이름을 LP HP / LK
HK로 한 KOF 배치를 씁니다. 플레이어마다 별도의 I/O 노드이며, 테스트 스위치(F2,
또는 Select 길게 누르기)로 일본어 테스트 메뉴가 열립니다. 배치:
[조작](Controls.md).

## 필요했던 작업 {#what-it-needed}

- **iDmacDrv32.dll.** NESiCAxLive 기체는 Taito의 "FAST I/O" 보드로 조작을
  읽습니다. 이 보드는 `iDmacDrv32.dll`에서 서수로 열고 레지스터로 폴링합니다:
  0x4000 / 0x4004의 노드 상태 워드(두 노드 모두 연결된 것으로 읽혀야 하며, 아니면
  게임이 FAST IO INITIALIZE ERROR에서 멈춥니다), 0x4120 / 0x41a0의 플레이어별 입력
  워드, 0x4140 / 0x41c0의 코인 카운터. `hle/idmac.c`는 JVS 보드와 같은 입력
  상태(`jvs_get_switches`)에서 이를 제공합니다. 이제 `GetProcAddress`가 서수를
  해석합니다.
- **setjmp / longjmp.** 게임의 태스크 시스템은 스케줄러로 `longjmp`해서 태스크를
  끝냅니다. 리컴파일러는 MSVC의 `_setjmp3`를 인식해 각 호출을 같은 프레임의 호스트
  `setjmp`와 짝짓습니다. 게스트의 `longjmp`가 그 호출의 리턴 주소로 돌아오면,
  디스패처가 호스트를 그곳으로 `longjmp`합니다(`X2_SETJMP`, `dispatch.c`). KOF
  XII, XIII, XIII Climax, SSF4도 이미지 디코더에서 `_setjmp3`를 호출하지만 문제는
  없습니다.
- **ID3DXSprite와 ID3DXFont.** 모든 것을 `ID3DXSprite`로 그리고
  (`hle/d3dx_sprite.c`: `Draw`가 대기열에 넣은 화면 공간 사각형을 `End`에서
  디바이스 자신의 메서드로 그림), 테스트 메뉴는 `ID3DXFont`로 그립니다
  (`hle/d3dx_font.c`: 호스트 글꼴 백엔드의 글리프를 아틀라스 텍스처에 넣어
  스프라이트로 그림).
- **오프닝 무비.** 무비 크기의 RGB24를 요청하는 샘플 그래버(KOF XII의 YV12
  1280×720으로 고정되어 있어, 게임이 720줄을 480줄짜리 텍스처에 복사했습니다),
  `IVideoWindow`, 그리고 끝에서만 완료를 알리는
  `IMediaEvent::WaitForCompletion`(즉시 "완료"라고 해서 무비가 한 프레임 뒤에
  멈췄습니다).
- **NESiCAxLive 클라이언트.** 게임은 명명된 파이프, 공유 메모리,
  `HKLM\SOFTWARE\TAITO\NESiCAxLive`로 클라이언트를 찾고, 아무것도 없으면 기본값으로
  플레이합니다. 이를 위해 파일 매핑과 와이드 레지스트리 호출을 구현했습니다.
- **바이트 링으로서의 사운드 버퍼.** 음악과 음성은 22050바이트 단위로 56447바이트
  (16비트 스테레오)와 14111바이트(16비트 모노)의 DirectSound 버퍼에 흘러들어
  갑니다. 이 크기는 프레임 단위로 나누어떨어지지 않고, 오프셋은 버퍼 크기로
  감깁니다. 감길 때마다 프레임은 몇 바이트 뒤에서 시작합니다. `hle/dsound.c`는
  이를 따라가며(`phase`) 버퍼 끝을 넘어 프레임을 읽습니다. 프레임 정렬된
  오프셋에서 읽으면 광대역 노이즈로 재생되었습니다
  ([#13](https://github.com/PabloVSouza/typex2-recomp/issues/13)).
- **설정.** `Debug.ini`는 `GetPrivateProfileIntW` / `WritePrivateProfileStringW`로
  읽습니다(테스트 메뉴가 씁니다).
- **대소문자.** 게임은 `Data/Effect` 폴더에서 `data\effect\...`를 요청합니다:
  대소문자를 구분하는 저장소(Android, Linux)에서는 대소문자를 무시하고 경로를
  맞춥니다.
- **RetroArch에서 60 fps**에는 세 가지 변경이 필요했습니다(대전에서 약 46으로
  돌았습니다):
  - 게임은 스프라이트 묶음마다 자신의 해상도로 2048x1024 타깃에 그린 뒤 백버퍼에
    복사하며, 프레임당 약 146번 타깃을 바꿉니다. 백버퍼가 커져도 디테일이
    늘지 않으므로 1배로 렌더링합니다(`X2_BB_SCALE`이 여전히 우선): 태블릿의
    Mali-G57에서 프레임당 GPU 시간이 약 4 ms 줄었습니다.
  - 코어는 자체 스레드에서 프레임을 재생하므로(모든 게임), 그 작업이 RetroArch의
    비디오와 오디오 대기에 더해지지 않고 겹칩니다.
  - 게임 자체의 프레임 리미터(`0x4be530`의 메인 루프는 이전 프레임 후 15.78 ms까지
    기다립니다)는 코어에서 끕니다: RetroArch의 시계와 맥놀이를 일으켰습니다
    (`X2_LIMITER=1`이면 유지).

## 알려진 문제 {#known-issues}
