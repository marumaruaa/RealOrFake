# REAL OR FAKE: FRACTURED — 영상 업무 프로토타입

## 사건 설정

1. Content Browser에서 `/Game/RealOrFake/Cases/DA_Case_001`을 연다.
2. `Case Id`는 사건마다 고유하게 지정한다. `Title`은 업무 UI에 표시된다.
3. `Video Source`에 File Media Source를 연결한다.
4. `Correct Answer`는 기본 `Unset`이다. 개발자가 직접 Real / AI / Manipulated 중 하나를 선택한다. Unset 상태에서는 사용자 선택을 표시하되 정답/오답을 판정하지 않는다.
5. MANIPULATED 판정을 사용하려면 `Allow Manipulated`를 켠다. 첫 사건은 REAL / AI만 사용한다.

새 사건은 Content Browser → Miscellaneous → Data Asset → ROFCaseData로 만든다. 사무실의 `ROF_ComputerTerminal` 액터를 선택하고 Details → ROF → Cases 배열에 추가한다. 사건이 둘 이상이면 UI의 NEXT CASE로 순환한다.

영상 교체는 MP4를 `Content/Movies`에 복사하고 File Media Source를 만든 후 사건의 Video Source를 교체한다. File Path는 프로젝트 상대 경로 `./Movies/파일명.mp4`를 사용한다. MP4 코덱 지원은 플랫폼 재생기에 따라 달라진다.

## 재생과 판정

- E로 열기. 자동 재생하지 않고 PLAY를 기다린다.
- PLAY: 선택 배속으로 재생. 끝이나 STOP 상태이면 처음부터 재생.
- PAUSE: 현재 프레임과 시간 유지.
- STOP: 일시정지 후 0초로 이동하고 화면을 가린다.
- 배속 버튼: 0.5 / 1 / 1.5 / 2 중 재생기가 지원하는 값을 순환한다.
- 진행 바: 현재 시간 표시 및 클릭/드래그 탐색. 드래그 중 일시정지하고 이전 재생 상태를 복원한다.
- REAL / AI: 기존 OnVerdictRequested를 방송하고 사건 정답과 비교한다. 정답 미설정이면 채점 대기.
- 답변은 현재 업무 화면 세션에서 사건별로 유지되며, 화면을 닫으면 초기화된다. 영구 저장은 이번 범위에 포함하지 않는다.
- ESC / E / EXIT 및 캐릭터 해제 시 미디어 플레이어와 오디오 컴포넌트를 정리한다.

## 기술 구성

ROFCaseData + 터미널 Cases 배열 → ROFWorkWidget → MediaPlayer / MediaTexture / MediaSoundComponent.
UI 머티리얼 `/Game/RealOrFake/UI/M_ROFVideo`의 VideoTexture 파라미터에 런타임 미디어 텍스처를 연결한다. 화면 비율은 동영상 트랙의 실제 크기를 사용한다.

참고: [Epic Media Framework](https://dev.epicgames.com/documentation/unreal-engine/media-framework-overview-for-unreal-engine), [MediaTexture NewStyleOutput](https://dev.epicgames.com/documentation/unreal-engine/API/Runtime/MediaAssets/UMediaTexture).

## 입력 파일 확인

사용자 지정 경로에는 최초 확인 시 MP4가 없고 `/Game/Movies/case_001` File Media Source만 존재했다. 해당 에셋이 참조하는 기존 Bandicam MP4를 `Content/Movies/case_001.mp4`로 복사했으며 원본은 보존했다. 미디어 소스 경로를 프로젝트 상대 경로로 변경했다.

MP4 SHA256: D102D0A45395AF1DE5386492E846C469C8D65F3FFAFFCFF6D659C9BE5D9D5952

## 실제 검증 결과 (2026-11-05~06)

- C++ RealOrFakeEditor Win64 Development 빌드 성공. 시간 표시 괄호 오류와 AudioMixer 링크 의존성 누락을 수정한 후 성공했다.
- 전용 BP_ROFComputerTerminal / BP_ROFPlayerController / BP_ROFOfficeGameMode를 warnings_as_errors=true로 컴파일 성공.
- 사무실 PIE에서 E로 열고 중앙 영역에서 실제 MP4 프레임 변화를 확인했다. 길이 36.866초.
- PLAY: 시간 증가 및 프레임 출력 확인. PAUSE: 15.0333초를 두 번 조회해 동일한 시간과 bPlaying=false 확인.
- 진행 바 클릭: 약 25초로 탐색 확인. 재접속 후 중앙 클릭으로 18.4025초와 해당 프레임 확인.
- STOP: 0초 및 STOPPED 화면 확인. 영상 끝 END 표시 후 PLAY로 처음부터 재생 확인.
- 재생 중 1.5x / 2x / 0.5x 전환과 1x 복귀 확인.
- REAL 선택: selectionCount=1, Real, AwaitingAnswerKey. AI 선택: selectionCount=2, AI, AwaitingAnswerKey. 실제 정답은 계속 Unset이다.
- UI 중 W와 마우스 드래그 후 캐릭터 위치(-200,-100), yaw=90 유지 및 커서 활성 상태 확인.
- ESC: bWorkOpen=false, workWidget=None, bShowMouseCursor=false, 이전 위젯 bMediaReady=false / bPlaying=false 확인. E 재진입 확인.
- EXIT: 화면 종료 및 같은 컨트롤러 종료 상태 확인. 종료 후 W와 마우스 입력으로 y=-91.459, yaw=40.65로 변하여 조작 복원 확인.
- 테스트 종료 후 PIE 중지. 사무실 맵에는 터미널 Cases 배열의 첫 사건 연결만 저장했다.
- 11월 6일에는 Codex의 Unreal 도구 등록이 없었으나 로컬 MCP HTTP 초기화 및 도구 호출은 정상 작동했다. 이 연결과 에디터 직접 조작으로 남은 검증을 수행했다.

## 추가 수동 확인 범위

- 진행 바 클릭 탐색은 검증했다. 자동화 드래그 입력은 원하는 슬라이더 이동을 재현하지 못해, 마우스로 손잡이를 연속 드래그하는 동작은 별도 수동 확인이 필요하다.
- 오디오 컴포넌트를 연결하고 종료 시 정리하지만 실제 청취 품질은 검증하지 않았다.
- 정답을 임의로 설정하지 않았으므로 Correct / Incorrect 표시의 실제 사건 PIE 테스트는 정답 지정 후 수행해야 한다.
- 두 번째 사건 전환, 파일 열기 실패 화면, 패키징 및 다른 코덱/플랫폼은 미검증이다.

## 변경 파일

- 추가: Source/RealOrFake/Office/ROFCaseData.h
- 수정: Source/RealOrFake/Office/ROFWorkWidget.h, ROFWorkWidget.cpp, ROFComputerTerminal.h, ROFPlayerController.cpp
- 수정: Source/RealOrFake/RealOrFake.Build.cs (MediaAssets, AudioMixer 의존성)
- 추가: Content/RealOrFake/Cases/DA_Case_001.uasset, Content/RealOrFake/UI/M_ROFVideo.uasset, Content/Movies/case_001.mp4
- 수정: Content/Movies/case_001.uasset (프로젝트 상대 경로), Content/RealOrFake/Maps/L_Office_Prototype.umap (Cases 연결)
