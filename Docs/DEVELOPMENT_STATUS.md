# 개발 진행 상황

갱신: 2026-11-28. 이 문서는 다른 PC와 새 Codex 채팅의 시작점이다. 상세 원본 Docs/ROF_*.md는 유지한다.

## 현재 게임

- 사무실 `/Game/RealOrFake/Maps/L_Office_Prototype`: 1인칭, E키 컴퓨터 상호작용, CCTV 업무 UI, 진입/퇴장 카메라 보간.
- 실제 영상 `Content/Movies/case_001.mp4`: PLAY/PAUSE/STOP, 탐색 및 지원 배속, REAL/AI 판정. UI는 C++ UMG 중심이다.
- 판정에 따른 포탈 생성과 `/Game/RealOrFake/Maps/L_Fracture_Test` 이동, 던전의 Quinn 3인칭 및 사무실 복귀.
- 2층 던전 블록아웃: 중앙 홀, 좌측 미로, 우측 전투실, 계단, 보스룸 및 마커. 전투 AI/보스 게임플레이 완성 상태가 아니다.
- 시작 맵 설정은 기존 FirstPerson 템플릿이며 프로토타입 사무실은 직접 열어 테스트한다.

## 캐릭터 작업

- 2026-11-24: CC0 suits01 의상 자료, Blender 의상 연구 장면, 자체 사원증 OBJ/MTL 저장 완료.
- 바디/얼굴, 긴 포니테일, 구두, 피팅/스키닝, LOD, 리타기팅 및 게임 적용은 미완료. Quinn을 유지한다.
- MetaHuman MH_ROF_OfficeWoman은 보존한다. 조립은 RAM 부족으로 중단했으며 자동 재시도하지 않는다.
- 자세한 기준: ROF_OfficeWomanLite.md, ROF_MetaHuman_Progress.md.

## 기존 검증과 남은 작업

- 2026-11-15 기록: 사무실 컴퓨터/실제 영상/판정 → 포탈 진입 → 던전 Quinn → 사무실 복귀 → 컴퓨터 재진입/EXIT 및 입력 잠금 해제 확인.
- 던전 경로 48개 중 46개 성공 기록. 보조 계단 하행, 전체 경계/낙하, 벽 근접 카메라와 좁은 복도, 장거리 이동 품질은 추가 검증 필요.
- 영상 오디오 청취 품질, 다양한 코덱/플랫폼, 모든 분기 및 최종 패키징은 미검증.
- 초기 문서의 미완료 항목 중 후속 기록으로 완료된 항목은 날짜를 비교한다. 예: ROF_MediaPrototype의 초기 Unset 기록보다 ROF_CharacterCamera의 11월 15일 실제 판정 검증이 최신이다.

## 2026-11-28 GitHub/PC 이동 준비

- 전체 원본 백업 및 해시 검증, Git LFS 및 Unreal ignore 보완.
- Android 파일 서버를 비활성화하고 공유 설정의 토큰을 빈 값으로 고정했다. 재생성 토큰이 최초 비공개 커밋에 들어간 경위와 후속 조치는 GITHUB_MIGRATION.md에 기록했다. 게임 소스·맵·Blueprint는 변경하지 않는다.
- Blender 텍스처 경로 한 개를 동일 파일을 가리키는 상대 경로로 변환. 모델/재질 디자인 변경 없음.
- README, AGENTS, MCP 설치 및 마이그레이션 기록, 빌드/읽기 전용 복원 점검 스크립트 추가.
- GitHub/복원 최종 검증 상태는 GITHUB_MIGRATION.md 참조. 노트북 실제 설치·GPU/영상 재생·PIE는 노트북에서 별도 확인해야 한다.
- 읽기 전용 Unreal 검사에서 주요 에셋은 모두 로드됐지만, 엔진 시작 시 GameFeatureData의 Asset Manager 등록 누락 오류가 기록됐다. 기존 설정 문제로 별도 검토가 필요하며 이번 동기화 작업에서는 수정하지 않았다.

## 다음 작업 시작 순서

1. 깨끗한 작업 트리에서 Pull/LFS 다운로드, 엔진 5.8.4와 필수 플러그인 확인.
2. Editor 빌드 및 사무실 PIE 회귀 검사. 기존 기능 수정이 필요하다고 추측해 임의 수정하지 않는다.
3. 캐릭터 개발을 요청받았다면 OfficeWomanLite 문서의 미완료 제작 단계부터 진행한다.
4. 작업 종료 시 변경 이유/검증/남은 작업을 이 문서에 추가하고 Commit/Push한다.

## 2026-12-01 노트북 — 던전 1층 근접 전투

- 시작 시 main 5b9ffb9, git pull --ff-only 최신 및 git lfs pull 완료. UE 5.8.4 에디터 모듈 빌드 성공. 로컬 Unreal MCP HTTP 초기화 성공.
- 변경 파일은 Office의 ROFCombatCharacter, ROFFractureMonster, ROFCombatHUD(각 .h/.cpp 신규), ROFThirdPersonCharacter, ROFFractureGameMode(각 .h/.cpp 수정), L_Fracture_Test.umap 및 이 문서. 맵 원본 백업은 Saved/L_Fracture_Test_PreCombat_20261201135430.umap.
- 기존 Quinn, 카메라, 이동, 점프와 ABP_Unarmed를 재사용. 좌클릭은 카메라 수평 방향으로 전방 구체 스윕, Shift는 달리기. 공격력/거리/쿨타임은 전투 캐릭터 기본값에서 조정 가능. 전투실 A에 Manny 기반 경비 1기 생성. NavMesh와 시야를 사용해 추격. 양쪽 체력 100, 피해 25/10, 피격 시 체력 막대 점멸. 처치 시 COMBAT COMPLETE, 플레이어 사망 시 2초 후 던전 재시작.
- 던전 맵에 1층 NavMeshBoundsVolume 추가, 저장 전 전투실 A 경로 확인. 프로젝트 전용 Blueprint 5개 컴파일. 기존 에디터 로그에도 있었던 AutomationTest Condition failed 및 GameFeatureData 설정 오류는 남아 있음.
- 자동 PIE에서 E 단말기 진입, CCTV 재생/일시정지/일반 퇴장, CASE 001 AI 제출 및 강제 퇴장, 포탈 생성, E 던전 진입, Quinn BP와 전투 HUD 생성 확인. 전투실 내 380cm 거리에서 몬스터가 추격해 플레이어 체력 100→90. 좌클릭 4회로 적 체력 75→50→25→처치. 복귀 포탈 상호작용 호출 후 사무실 1인칭 캐릭터 확인. 별도 PIE에서 W+Shift 이동, 속도 700→450 복원, 점프 상승, 체력 0 및 재시작 후 100 확인.
- 자동 검사는 플레이어를 단말기/포탈/전투실 근처로 재배치하고 엔진 입력 및 UI 함수를 사용했다. 전체 동선 수동 플레이, 화면에서 애니메이션/피격 효과/승리 문구의 가독성, 패키징은 미검증. 로컬 결과는 Saved/rof_route_results.txt 및 Saved/Logs/CombatPIE.log. 사용자 플레이 확인까지 커밋/푸시 보류.

## 2026-12-01 — 던전 전투 애니메이션과 입력

- 시작 시 main a2fa169, 로컬 작업 트리는 깨끗했다. Quinn과 Manny는 PIE에서 모두 SK_Mannequin을 사용했다.
- Office의 ROFCombatCharacter.h/.cpp, ROFThirdPersonCharacter.h/.cpp, ROFFractureMonster.cpp 수정. Content/RealOrFake/Combat에 MM_Attack_01~03, MM_ChargedAttack, AS_ShoulderRoll, SW_Swing, SW_Impact 추가. 원본 애니메이션과 맵은 보존했다. ArtSource/Combat에 효과음 원본 WAV 2개를 보관했다.
- 원본 공격은 전신 루트 모션이 있지만 PIE에서 공격 중 두 발의 앞뒤 좌표가 캡슐 중심 근처로 모였다. 전투용 복제본에서 IK 발 목표를 실제 발 궤적에 맞춰 굽고 DisableLegIK 곡선을 적용했다. 몽타주 루트 모션을 CharacterMovement로 소비하며 준비 중 조준 방향으로 회전한다. 이동·점프 입력은 동작이 끝나면 복원된다.
- 좌클릭 3단은 오른손, 왼손, 오른발을 사용한다. FROFStrike에 클립, 접촉 뼈, 접촉·입력·연결 시점 및 재생 속도를 둔다. 몽타주 재생 위치와 소켓 스윕을 함께 사용해 1회 피해를 적용한다. 1·2타의 클립 시간 0.32초부터 각각 0.78/0.76초까지 다음 입력 하나를 저장한다. 회피는 왼쪽 Alt 및 WASD, 무입력은 캐릭터 후방. 구르기는 기존 Dash의 웅크림을 바탕으로 회전·높이·225cm 루트 트랙을 제작한 임시 클립이다. 무적은 클립 시간 0.14~0.46초다.
- 경비는 차지 클립으로 예고하고 클립 시간 1.04초부터 접촉을 검사한다. 피격은 기존 소총용 경량 피격 클립을 임시 재사용한다. 사망은 기존 전방 사망 클립. 타격 정지 45ms, 카메라 피치 반동 최대 0.65도, 순간 조명, 자체 합성 효과음 적용.
- UE 5.8.4 Development Editor 빌드, 게임 BP 5개 및 ABP_Unarmed 컴파일. 자동 PIE에서 정지 공격 약 151~154cm, 발 들림/착지/골반 이동, 달리기 대신 W 이동 중 콤보 1→2→3, WASD 네 방향 및 무입력 회피 약 210~215cm, 무적 구간 피해 무시를 확인했다. 실제 던전 벽 앞에서 공격/회피 모두 약 71cm에 정지. 경비를 향해 구른 뒤 중심 간 최소 거리 68.9cm, 시작한 쪽에 남았다. 경비 준비 중 플레이어 HP 100, 명중 후 90. 3단 명중 뒤 경비 HP 25, 별도 4회 명중으로 처치. 플레이어 HP 0 및 재시작 HP 100 확인.
- CCTV 재생/일시정지, CASE 001 AI 제출/강제 퇴장, E 포탈 이동, 처치 후 사무실 1인칭 복귀 확인. 테스트는 근접 배치를 위해 PIE 캐릭터를 재배치하고 복귀 포탈 함수를 호출했다. Saved/rof_polish_results.txt와 Saved/Logs/CombatPolishFinal.log에 측정 결과가 있다. Saved/Screenshots/WindowsEditor/ScreenShot00002~00006.png에서 보폭, 착지 전 자세, 구르기와 명중/종료 화면을 확인했다. 직접 연속 수동 플레이 및 청감·주관적 조작감, 패키징은 미검증. 커밋/푸시 보류.
