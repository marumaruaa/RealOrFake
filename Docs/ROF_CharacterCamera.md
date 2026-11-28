# 캐릭터 및 카메라 변경 — 2026-11-14

## 구현

기존 GameMode 구조를 재사용한다. 사무실 BP_ROFOfficeGameMode는 BP_FirstPersonCharacter, 던전 BP_ROFFractureGameMode는 BP_ROFThirdPersonCharacter를 사용하며 OpenLevel 시 해당 맵의 캐릭터/입력/카메라가 생성된다. 새로운 전환 시스템을 중복 구현하지 않았다.

- ROFPromptWidget.cpp: 던전용 ROFThirdPersonCharacter에서만 기존 십자가 위젯을 만든다. 사무실에서는 생성하지 않는다. 카메라 LineTrace, E키, 하단 상호작용 안내는 변경하지 않았다.
- ROFThirdPersonCharacter.cpp: 임시 메시를 SKM_Quinn_Simple로 변경하고 전신 메시의 OwnerNoSee/OnlyOwnerSee를 끈다. 기존 ABP_Unarmed 및 Enhanced Input 이동/시점/점프 바인딩을 유지한다.
- SpringArm: 길이 320cm, 루트 상대 높이 65cm, SocketOffset (0,55,10)cm. 캐릭터가 화면 왼쪽에 보이는 오른쪽 숄더뷰다. 끝점 오프셋을 사용하므로 SpringArm 충돌 검사에 어깨 이동이 포함된다.
- 충돌 채널 Camera, ProbeSize 15cm. 위치 보간 속도 12, 최대 지연 거리 35cm. 벽이 가까우면 팔 길이가 줄어든다. 실제 벽 근접 카메라 시각 검사는 별도 필요하다.
- CameraBoom/FollowCamera 컴포넌트의 기본값은 전용 Blueprint에서 조절할 수 있다. 기존에 직접 오버라이드한 값은 프로젝트 정책에 맞게 검토해야 한다. 현재 저장된 Blueprint에서는 새 기본값 반영을 확인했다.

## 에셋 조사와 한계

프로젝트 Content에서 Manny/Quinn과 무기 Skeletal Mesh를 확인했다. MetaHuman 및 긴 머리·정장·블라우스·사원증을 갖춘 여성 회사원 에셋은 찾지 못했다. 따라서 Quinn은 여성형 마네킹 임시 캐릭터이며 참고 이미지의 실제 여성 외형을 완성한 것이 아니다.

향후 필요한 에셋: 라이선스가 확인된 회사원 Skeletal Mesh(정장/흰 블라우스/사원증 포함), 검정/갈색 긴 머리 메시 또는 Groom, 호환 Skeleton 및 PhysicsAsset, 대기/걷기/달리기 애니메이션. 기존 Manny/Quinn Skeleton 호환이면 현재 AnimBP 재사용을 검토할 수 있고, 다른 Skeleton이면 리타기팅과 발/옷/헤어 충돌 검증이 필요하다. 외부 다운로드나 템플릿 원본 수정은 하지 않았다.

## 백업 및 범위

백업: Saved/Backups/CharacterCamera_20261114 (관련 원본 파일 및 Baseline.json).
기존 파일 중 변경 대상은 Source/RealOrFake/Office/ROFPromptWidget.cpp와 ROFThirdPersonCharacter.cpp 두 개다.
맵, 충돌, Blueprint 에셋, 프로젝트 설정, 컴퓨터 시네마틱, CCTV UI, 영상 및 판정, 포탈 로직은 변경하지 않았다.

## 빌드와 기본값 검사

- Development Editor C++ 빌드 성공. Saved/Logs/CharacterCameraBuild.log.
- 관련 Blueprint 5개에 BlueprintEditorLibrary.compile_blueprint 실행 완료. 별도 저장하지 않았다.
- Saved/CharacterCameraAudit.json: 사무실/던전 GameMode와 DefaultPawn, Quinn 메시, ABP_Unarmed, SpringArm 길이/오프셋/충돌 활성화 확인.
- Source/Content/Config 해시 비교에서 위 C++ 2개만 변경된 것을 확인했다.
- Unreal MCP 도구가 현재 세션에 없어 에디터 검사는 공식 Unreal Python과 Computer Use로 진행했다.

PIE 결과는 아래 후속 기록을 참조한다. 패키징 빌드, 모든 시네마틱·판정 분기와 다양한 벽/계단에서의 카메라 충돌 전수 검사는 포함하지 않는다.

## PIE 검증 기록 (최종 정리 2026-11-15)

- 사무실: 1인칭 화면에서 중앙 십자가가 없고 컴퓨터 E키 안내가 유지됨을 직접 확인했다.
- E키로 기존 진입 카메라 연출 후 CCTV 업무 UI가 표시되었다. PLAY 클릭 후 영상 프레임과 00:36/00:36 END를 확인했다.
- AI 클릭 시 INCORRECT / SYSTEM VERDICT: REAL 표시, 업무 UI 강제 종료, 포탈 생성을 확인했다.
- E - ENTER FRACTURE를 실제 E키로 실행하여 L_Fracture_Test에 진입했다. Quinn 전신과 숄더뷰를 확인했다.
- 런타임 조회에서도 BP_ROFThirdPersonCharacter, SKM_Quinn_Simple, ABP_Unarmed, SpringArm 320cm 및 오프셋 (0,55,10), 충돌 활성화를 확인했다.
- E - RETURN TO OFFICE를 실제 E키로 실행하여 사무실에 복귀했다. BP_FirstPersonCharacter와 1인칭 시점, 십자가 제거, 포탈 유지가 확인되었다.
- 복귀 후 컴퓨터를 다시 E키로 사용하여 UI 재진입을 확인했다. EXIT 클릭 시 기존 퇴장 카메라 연출 후 1인칭으로 복원되었다.
- 강제 종료 후, 던전 진입 후, 사무실 복귀 후, EXIT 종료 후 런타임 입력 잠금이 모두 false였다. EXIT 이후 커서도 false로 복원되었다. 원본 기록: Saved/CameraPIEResults.json.
- 테스트 위치까지의 이동은 PIE 전용 Python 보조 스크립트로 위치와 시선을 설정했다. 포탈의 레벨 이동 자체는 실제 E키 상호작용으로 수행했다. 전체 던전을 걸어서 왕복한 테스트는 아니다.
- 짧은 W 입력은 수행했으나 걷기/달리기 전환 품질과 장거리 이동은 충분히 검증하지 않았다. ESC 경로, 벽 근접 SpringArm 수축, 계단/좁은 복도 카메라, 모든 영상 제어 및 판정 분기는 이번 회귀 테스트에서 미검증이다.
- PIE를 종료하고 에디터로 돌아왔으며 맵을 저장하거나 변경하지 않았다.
