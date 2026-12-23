<!-- translated from docs/Game-KOF-2002-UM.md at 733af81 -->

# The King of Fighters 2002 Unlimited Match

> **2026-12-23 기준 번역입니다.** 이 페이지는 최신이 아닐 수 있습니다. 가장 정확한 최신 정보는 [영어 페이지](../Game-KOF-2002-UM.md)를 참고하세요. <!-- i18n-notice -->

![typex2-recomp에서 실행 중인 The King of Fighters 2002 Unlimited Match](../images/kof2002um.jpg)

| | |
|---|---|
| 보드 | Type X2, NESiCAxLive (SNK Playmore, 2011; 이 빌드: 버전 1.20, 2011/11/24) |
| `games/` ID | `kof2002um` |
| 상태 | macOS와 Android 앱에서 **플레이 가능**: 소리가 나는 어트랙트 모드, 코인 / 시작, How to Play, 팀과 순서 선택, 대전, 테스트 메뉴. 앱과 RetroArch 코어(스크립트로 진행한 대전; 테스트 태블릿에서 프레임당 게임 작업 약 1.3-1.9 ms)에서 대전은 60 fps. |
| 실행 파일 | `game.exe` (TeknoParrot 형식 덤프도 동작합니다: 폴더의 추가 DLL은 무시합니다) |
| 테스트한 SHA-256 | `c13d0bc6cca568d5880ee9c6e9e14f5324c21e52e8798e84bcf1e9928a2ea28d` (`game.exe`). [테스트한 실행 파일](Game-Status.md#tested-executables) 참고 |
| 해상도 | 640×480 |

## 조작 {#controls}

A B C D는 KOF XII처럼 기체의 SHOT1 SHOT4 SHOT2 SHOT5에 있습니다: 테스트 메뉴는
SHOT1-6을 A-F라고 부르고, INPUT SETTING의 공장 설정 "A D B E"가 그곳에 약펀치,
약킥, 강펀치, 강킥을 둡니다. 패드는 KOF 배치를 쓰고, `X2_PAD`의 글자 a-d도 이를
따릅니다. (0.10.3 이전에는 플레이어가 A B C D를 SHOT1-4로 보냈습니다: 이를 맞추려고
INPUT SETTING을 "A B C D"로 바꾼 경우 그곳에서 다시 DEFAULT를 고르세요.) 테스트
메뉴는 테스트 스위치(F2, 또는 Select 길게 누르기)로 엽니다. [조작](Controls.md).

## 필요했던 작업 {#what-it-needed}

- **NESiCAxLive 클라이언트.** 이것이 없으면 게임이 시작하지 않습니다: 게임은
  파이프 `\\.\pipe\nesys_games`에 연결해 일련의 부팅 요청(서버 인증, 버전,
  네트워크 설정, 수입 모드, 글로벌 IP)을 보내고, 각각 응답을 기다립니다.
  `hle/nesys.c`가 그 클라이언트입니다: 각 요청에 게임이 기다리는 이벤트로
  바꾸는 응답 유형(게임의 `0x7b9e30` 파서와 부팅 상태에서 읽음)으로 빈
  페이로드(오프라인 기체)와 함께 응답하고, NESiCA 카드가 없다고(`card_id` 비움)
  알려 게임이 MSXML 4 요청으로 가지 않게 합니다. 파이프 읽기는 게임의 오버랩
  리더가 기대하듯 응답이 생길 때까지 대기합니다. 전체 과정은 1초도 걸리지 않아,
  기다리거나 건너뛸 것이 없습니다.
- **스레드가 돌기 전의 스레드 ID.** libnesys는 `_beginthreadex`가 테이블에 저장한
  ID로 자신의 파이프 스레드를 찾습니다. 이제 `CreateThread`는 Windows처럼 스레드가
  시작하기 전에 ID를 씁니다(먼저 돈 스레드는 종료했고, 부팅이 약 8번에 한 번 서버
  인증에서 멈췄습니다).
- **NESiCA 카드 리더**, COM2의 두 번째 JVS 장치: 범용 입력(`0x26`, 카드 없음),
  카드 읽기(`0x61`), `0x62`.
- **iDmacDrv32.dll은 cdecl.** 호출자가 인수를 꺼냅니다. HLE도 꺼내서 스택이
  어긋났습니다(Gouketsuji는 운 좋게 버텼습니다).
- **객체가 아닌 핸들 대기는 즉시 실패**(`WAIT_FAILED`)합니다. Windows와 같습니다:
  게임은 한 번도 열지 않은 클라이언트 연결을 뮤텍스를 기다려 정리합니다.
- **현재 디렉터리.** 테스트 메뉴의 설정은 `D:\Setting<날짜>.txt`(게임 폴더의
  `drive_d/`)에 저장됩니다. 시작할 때 게임은 현재 디렉터리를 기억하고 `d:\`로
  옮겨 가서 `Setting*.txt`, `Ranking*.txt`, `CoinFile*.txt`를 상대 이름으로 찾은
  뒤 돌아옵니다. 플레이어가 이 이동을 무시했기 때문에 검색이 게임 폴더에서
  이뤄져 아무것도 찾지 못했고, 시작할 때마다 기본값을 썼습니다
  ([#22](https://github.com/PabloVSouza/typex2-recomp/issues/22)).
  이제 `SetCurrentDirectory`는 Windows처럼 존재하는 폴더로 이동합니다. KOF '98
  UM과 '98 UM FE도 같습니다.
- **빈 글리프는 오류가 아니라 0바이트.** 게임은 `GetGlyphOutlineA`로 텍스트
  버퍼의 크기를 정합니다. 공백에 대한 `GDI_ERROR`가 4 GB 할당과 `std::bad_alloc`이
  되었습니다. 이제 `RaiseException`은 멈추기 전에 던져진 C++ 타입과 게스트의 호출
  체인을 알려 줍니다.
- **Windows 부분:** `CreateFontIndirectA`, `GetTextMetricsA`, `GetGlyphOutlineA`,
  `D3DXCreateFontA`, 디버그 D3DX `d3dx9d_42.dll`, OLE Automation 문자열과
  variant(`SysAllocString`, `VariantClear`, ...), 명명된 파이프 호출, `lstrlenW`,
  `IsDBCSLeadByte`.
- **Shift-JIS.** 부팅 화면의 상태 줄은 Shift-JIS 문자열이며, `IsDBCSLeadByte`로
  나누고 `GetGlyphOutlineA`로 한 글자씩 그립니다. 게임은 기체의 일본어 Windows처럼
  코드 페이지 932를 봅니다(`cp932.c`).
- **BMP 로고.** 어트랙트 모드는 로고 화면을 24비트 BMP에서
  `D3DXCreateTextureFromFileExA`로 불러옵니다. 0.7.7까지 D3DX는 DDS와 PNG만
  읽었습니다: 실패한 로드가 게임의 목록에 낡은 텍스처 포인터를 남겨, 어트랙트
  모드가 약 2분 30초 뒤 크래시했습니다(같은 방식으로 만든 KOF '98 UM Final
  Edition에서 발견: [해당 페이지](Game-KOF-98-UM-FE.md)).

## 알려진 문제 {#known-issues}

- 부팅 화면이 NESiCA의 배타 제어를 처리할 수 없었다고
  (NESiCAの排他制御が処理できませんでした) 알린 뒤 정상적으로 시작합니다. 이
  단계는 NESiCAxLive 클라이언트에서 카드 ID를 읽는데, 클라이언트는 카드가 없다고
  알립니다: 카드가 있으면 게임은 런타임에 없는 MSXML 4로 XML 요청을 보내게 됩니다.
- 랭킹 등 NESiCAxLive 네트워크 기능은 오프라인입니다.
