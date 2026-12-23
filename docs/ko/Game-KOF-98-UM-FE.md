<!-- translated from docs/Game-KOF-98-UM-FE.md at 733af81 -->

# The King of Fighters '98 Ultimate Match Final Edition

> **2026-12-23 기준 번역입니다.** 이 페이지는 최신이 아닐 수 있습니다. 가장 정확한 최신 정보는 [영어 페이지](../Game-KOF-98-UM-FE.md)를 참고하세요. <!-- i18n-notice -->

![typex2-recomp에서 실행 중인 The King of Fighters '98 Ultimate Match Final Edition](../images/kof98umfe.jpg)

| | |
|---|---|
| 보드 | Type X2, NESiCAxLive (SNK Playmore, 2011; 이 빌드: 버전 1.10, 2011/11/25) |
| `games/` ID | `kof98umfe` |
| 상태 | macOS와 Android 앱에서 **플레이 가능**: 어트랙트 모드, 코인 / 시작, NESiCA 안내, How to Play, 모드, 멤버와 순서 선택, 대전, 테스트 메뉴. 테스트 태블릿에서 대전은 60 fps(프레임당 게임 작업 약 3 ms); RetroArch는 아직 테스트하지 않았습니다. |
| 실행 파일 | `game.exe` (TeknoParrot 형식 덤프도 동작합니다: 폴더의 추가 파일은 무시합니다) |
| 테스트한 SHA-256 | `61948abaaabb1b4dba9fa443936978e053fef15b741d917f287fea0cb38190ca` (`game.exe`). [테스트한 실행 파일](Game-Status.md#tested-executables) 참고 |
| 해상도 | 640×480 |

## 조작 {#controls}

테스트 메뉴의 INPUT SETTING은 약 / 강 펀치를 기체 버튼 A와 B에, 약 / 강 킥을 D와
E에 둡니다(INPUT TEST는 SHOT1-6에 A-F를 표시): KOF XII의 배치(SHOT1 SHOT2 위
SHOT4 SHOT5)이므로, 패드는 KOF 배치를 쓰고 `X2_PAD`의 글자 a-d는 다른 KOF
게임처럼 동작합니다. 테스트 메뉴는 테스트 스위치(F2, 또는 Select 길게 누르기)로
엽니다. [조작](Controls.md).

## 필요했던 작업 {#what-it-needed}

새로운 것은 거의 없습니다: 게임이 KOF 2002 UM과 같은 방식으로 만들어져 같은
부품을 씁니다.

- **I/O.** 조작은 Taito의 FAST I/O 보드(`iDmacDrv32.dll`, Goketsuji와 KOF 2002
  UM과 같음)에서 옵니다. COM2의 JVS 장치는 NESiCA 카드 리더입니다(카드 없음).
  NESiCAxLive 클라이언트 파이프는 KOF 2002 UM의 것(`hle/nesys.c`)입니다.
- **Shift-JIS.** NESiCA 안내와 테스트 메뉴는 `GetGlyphOutlineA`로 그리는 일본어
  텍스트입니다: 게임은 다른 NESiCAxLive 게임처럼 코드 페이지 932로 돕니다.
- **D3DX의 BMP 파일.** 로고 화면은 `D3DXCreateTextureFromFileExA`로 불러오는
  24비트 BMP인데, 이 함수는 DDS와 PNG만 읽었습니다. 게임은 불러온 텍스처를 결과를
  확인하지 않고 목록에 넣기 때문에, 실패한 로드가 그곳에 낡은 포인터(팔레트
  텍스처)를 남겼고, 어트랙트 모드가 반복될 때 두 번 해제되었습니다: 약 2분 뒤
  크래시. 이제 D3DX는 비압축 BMP(8, 24, 32비트)를 읽습니다. KOF 2002 UM도 같은
  파일을 불러와 같은 크래시가 있었습니다.

## 알려진 문제 {#known-issues}

- 멤버 선택에서 약 10프레임보다 짧은 스크립트 입력은 놓쳤습니다(더 긴 입력은
  동작합니다).
