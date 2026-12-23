<!-- translated from docs/Game-KOF-98-UM.md at 733af81 -->

# The King of Fighters '98 Ultimate Match

> **2026-12-23 기준 번역입니다.** 이 페이지는 최신이 아닐 수 있습니다. 가장 정확한 최신 정보는 [영어 페이지](../Game-KOF-98-UM.md)를 참고하세요. <!-- i18n-notice -->

![typex2-recomp에서 실행 중인 The King of Fighters '98 Ultimate Match](../images/kof98um.jpg)

| | |
|---|---|
| 보드 | Type X (2008, SNK Playmore): 프로젝트의 첫 Type X 게임 |
| `games/` ID | `kof98um` |
| 상태 | macOS와 Android의 RetroArch에서 **플레이 가능**: 어트랙트 모드, 코인 / 시작, 팀 선택, 스테이지와 소리가 모두 갖춰진 대전; 테스트 태블릿에서 60 fps(5분 실행 중 가장 긴 멈춤 약 120 ms). Android 앱은 스크립트로 진행한 대전을 60 fps로 실행합니다. |
| 실행 파일 | `launcher.exe`. 런타임은 `game.exe`를 찾고, 없으면 `launcher.exe`를 찾습니다. |
| 테스트한 SHA-256 | `34df7228c337bfc37bce881bef384a5bc15136b28c2fd7651c3f99fa03d507fa` (`launcher.exe`). [테스트한 실행 파일](Game-Status.md#tested-executables) 참고 |
| 해상도 | 640×480 |

## 조작 {#controls}

패널과 기본 배치는 [KOF XII](Game-KOF-XII.md)와 같습니다. 게임의 INPUT TEST에서
A B C D가 기체의 SHOT1, SHOT4, SHOT2, SHOT5임을 확인했습니다. 테스트 메뉴는 테스트
버튼(F2, 또는 Select 길게 누르기)으로 엽니다.

## 필요했던 작업 {#what-it-needed}

- **고정 기능 그래픽.** 게임은 일부를 Direct3D의 고정 기능 파이프라인(`SetFVF`와
  텍스처 스테이지 상태, 셰이더 없음)으로 그립니다. `gfx/ffp.c`가 이에 해당하는
  vs_2_0 / ps_2_0 셰이더를 생성하고, 그 뒤로는 일반 셰이더 경로를 탑니다.
  [아키텍처](Architecture.md)를 참고하세요.
- **변환이 끝난 정점은 정점 셰이더를 건너뜁니다.** 스테이지는 게임 자신의 정점
  셰이더가 바인딩된 채로 `SetFVF(XYZRHW | DIFFUSE | TEX1)`로 그려집니다. D3D9에서
  변환이 끝난(XYZRHW) 정점은 정점 처리를 거치지 않으므로, 너비 320 공간을 매핑하는
  셰이더 행렬을 이 640×480 픽셀 위치에 적용하면 안 됩니다.
- **팔레트 그래픽.** 스프라이트와 스테이지 타일은 L8 인덱스 텍스처이며, 게임의
  픽셀 셰이더가 16×256 A4R4G4B4 팔레트에서 색을 찾습니다.
- **수명이 짧은 스레드.** 모든 사운드 타이머는 16 ms마다 다시 거는 일회성
  `timeSetEvent`입니다. 이제 타이머 슬롯마다 재사용하는 스레드 하나를 둡니다.
  타이머마다 스레드를 만들면 태블릿에서 몇 분 안에 핸들 테이블이 바닥났습니다.
  스레드가 끝나면 스레드 스택과 스레드 블록도 해제합니다. 전에는 약 30초 뒤
  주소 공간이 바닥났습니다.
- **PulseEvent.** 사운드 스레드는 타이머의 `PulseEvent`를 기다립니다. 예전의
  설정-양보-리셋 방식은 스레드를 굶겨 소리가 나지 않았습니다. 이제 대기자는 펄스
  횟수를 비교합니다.
- **Windows 부분.** `PostMessageA`, `wsprintfA`, `GetMessageA`, 그리기와 대화 상자
  스텁(아무도 열 수 없는 메뉴 뒤의 About 창), `SetCurrentDirectoryA`, 디버그 D3DX
  `d3dx9d_36.dll` 별칭, `D3DXGetShaderVersion`.

## 알려진 문제 {#known-issues}

- 게임은 팔레트를 밉 레벨 9개 전부와 함께 매 프레임 다시 업로드합니다. 지금까지는
  문제없습니다: 태블릿은 프레임당 게임 작업 약 3 ms로 60 fps를 유지합니다.
