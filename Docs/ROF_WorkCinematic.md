# 업무 진입 시네마틱 — 2026-11-07

## 구현 범위

현재 버전은 요청에서 허용한 **카메라 기반 임시 착석 연출**이다. 실제 캐릭터의 의자 접근 이동, 전신 착석/기립, 손 IK 및 마우스 클릭 애니메이션은 구현하지 않았다. 캐릭터를 순간이동시키지 않고 원래 안전한 위치에 유지하며 연출 동안 숨기고 이동/점프/시점을 차단한다.

프로젝트의 Manny, ABP_Unarmed, MM_Idle 및 이동/점프/전투 애니메이션을 조사했지만 적합한 착석/기립/마우스 조작 클립은 찾지 못했다. 따라서 사용한 신규 캐릭터 애니메이션은 없다. MCP에 Sequencer/키프레임/Control Rig 관련 기능은 있으나 자연스러운 새 포즈 제작과 검증이 별도로 필요하다. 현재는 단말기별 앵커와 중단/복원 처리가 쉬운 C++ 카메라 보간 방식을 사용한다.

## 파일

- 생성: Source/RealOrFake/Office/ROFWorkCinematicComponent.h, .cpp
- 생성: Source/RealOrFake/Office/ROFTerminalPresentationWidgets.h, .cpp
- 수정: Source/RealOrFake/Office/ROFComputerTerminal.h, .cpp
- 수정: Source/RealOrFake/Office/ROFPlayerController.h, .cpp

기존 업무 위젯과 영상/판정 코드는 재사용한다. 이번 작업에서 Content 및 Config 파일은 변경하지 않았다. 사무실, 컴퓨터 위치, 템플릿 에셋도 유지한다.

## 상태와 카메라

Exploring → MovingToChair → SittingDown → UsingComputer → StandingUp → Exploring.
CASE 001 강제 종료는 UsingComputer → ForcedExit → Exploring 후 기존 포탈 이벤트를 실행한다.

MovingToChair/SittingDown/StandingUp은 현재 카메라 연출 단계 이름이며 실제 캐릭터 애니메이션 실행을 의미하지 않는다.

- 진입: ShoulderTarget → SitTarget → DetailTarget(마우스 방향) → MonitorTarget. 기본 4초.
- 일반 종료: 업무 UI/미디어를 먼저 정리하고 원래 시점으로 보간. 기본 2.2초.
- 강제 종료: 일반 퇴장과 분리한 빠른 복원. 기본 0.35초.
- 구간별 Smoothstep 위치/FOV 및 쿼터니언 회전 보간. 각 구간 완료 시 상태/완료 이벤트로 UI 연결.
- 카메라는 매 프레임 반경 6cm 구체 sweep을 수행하고 장애물에 막히면 탐색 상태로 안전 복원한다.
- 전환 중 UI 입력 가드가 이동/점프/중복 E를 차단한다. 진입 중 ESC는 취소 퇴장하며, 이미 퇴장 중인 중복 종료는 무시한다.
- 종료 시 기존 ViewTarget, ControlRotation, 캐릭터 표시, MovementMode, 입력 잠금과 커서를 복원한다. UnPossess/EndPlay에도 정리한다.

## 에디터 조정

단말기 컴포넌트 CinematicRig 아래 앵커를 조절한다. Rig는 절대 스케일을 사용하여 기존 모니터의 비균일 스케일이 카메라 오프셋을 찌그러뜨리지 않게 한다. 좌표 단위는 cm이며 단말기 방향을 따른다.

| 앵커 | 기본 상대 위치 | 역할 |
|---|---|---|
| ShoulderTarget | (-65,-175,50) | 의자 뒤쪽 시점 |
| SitTarget | (0,-115,10) | 앉은 높이의 카메라 눈 위치. 골반 위치가 아님 |
| DetailTarget | (-65,-75,15) | 마우스 근접 시점 |
| MouseTarget | (-45,-45,-35) | 오른쪽 마우스 소품 위치 |
| LookTarget | (0,-6,0) | 모니터 주시점 |
| MonitorTarget | (0,-55,8) | UI 전환 직전 시점 |

EntryDuration, ExitDuration, ForcedExitDuration 및 BootSound를 단말기에서 조절할 수 있다. BootSound가 없으면 짧고 낮은 볼륨의 절차적 부팅음을 생성한다. 실제 청취 품질은 별도 확인이 필요하다.

BootScreen은 월드 공간 UMG로 AI HUNTER SYSTEM과 초기화/연결/준비 완료 문구를 표시한다. MouseProp은 엔진 Sphere와 기존 전용 검은 머티리얼을 사용하는 임시 소품이며 움직이는 손은 없다.

## 실제 검증 결과

- Unreal 5.8.4 Development Editor C++ 빌드 성공. Saved/Logs/ROFCinematicBuild.log의 Result: Succeeded 확인.
- MCP로 BP_ROFComputerTerminal, BP_ROFPlayerController, BP_ROFOfficeGameMode, BP_ROFFractureGameMode, BP_ROFThirdPersonCharacter 컴파일 성공(warnings_as_errors).
- 최신 DLL PIE에서 E 중복 입력 시 UI 즉시 생성되지 않음. 약 4초 뒤 기존 UI 1개 표시.
- 모니터 월드 부팅 화면 SESSION READY 실제 표시 확인. 위젯 생성 시점을 NativeOnInitialized로 옮겨 초기 표시 누락 수정.
- MP4 PLAY, PAUSE, STOP, 1x/1.5x/2x/0.5x 선택, 진행 바 탐색 동작 확인. 각 배속의 정확한 시간 비율은 별도 계측하지 않음.
- ESC 및 EXIT 일반 종료, 반복 업무 진입 확인. UI 종료 직후 이동 잠금 유지 후 약 2.2초 뒤 해제 및 원래 시점 복원.
- 진입 중 ESC 취소/중복 E 차단은 초기 PIE 검증 기록에 포함.
- AI 제출 시 INCORRECT와 SYSTEM VERDICT: REAL 표시, 자동 ForcedExit, 탐색 복원 및 포탈 생성 확인. 최신 상태 기록에서 ForcedExit 약 0.33초.
- AI 재제출 시 이벤트 재실행 없이 포탈 1개 유지.
- 실제 E 입력으로 전투 맵 진입/3인칭 표시, E 복귀/사무실 1인칭 표시 및 포탈 유지 확인. 포탈까지의 이동 시간 단축을 위해 PIE 캐릭터 위치만 MCP로 조절했다.
- 복귀 후 W 입력으로 X=700에서 약 695.73으로 이동하고 마우스로 시점 변화 확인.
- 최신 변경 후 전투 맵의 이동/카메라 조작 전체는 재검증하지 않음. 이전 포탈 개발 단계에서는 테스트했다.
- 테스트 종료 후 PIE 중지, 계측 콜백 해제, 사무실 맵 is_dirty=false 확인.
- Saved/ROFCinematicBaseline.json과 비교하여 기존 파일 중 위 4개 C++/헤더만 변경됨. Content/Config 해시 동일.

상태/커서/입력 잠금/ViewTarget/캐릭터 위치 기록: Saved/ROFCinematicVerification.json. 초기 취소 시험: Saved/ROFCinematicVerification_Initial.json.

## 남은 작업

실제 착석/기립/손 클릭은 적합한 Manny 애니메이션 또는 검증된 Control Rig 포즈가 필요하다. 향후 접근 경로와 캡슐 충돌을 처리하고, Montage 종료/AnimNotify 기반 완료 이벤트와 손 IK를 현재 상태기에 연결해야 한다. 현재 카메라 전용 대체 연출을 완성된 전신 착석으로 간주하면 안 된다.

부팅음 청취, 다양한 단말기 배치와 접근 방향, 모든 화면 비율, 패키징 빌드는 미검증이다. CASE 001의 경고/조명 연출 로직은 유지되지만 최신 실행의 짧은 점멸 각 프레임은 별도로 캡처/계측하지 않았다. 사건 상태는 기존 GameInstance 세션 범위이며 게임 재시작 후 저장은 별도 기능이다.
