# MH_ROF_OfficeWoman 제작 진행 — 2026-11-15

## 실제 수행
- MetaHumanCharacter 및 MetaHumanCoreTech 프로젝트 활성화, Core Data Optional 폴더 확인.
- Saved/Backups/MetaHuman_20261115에 기존 uproject, ROFThirdPersonCharacter.cpp/.h, BP_ROFThirdPersonCharacter.uasset, DefaultEngine.ini 백업.
- 공식 MetaHumanCharacterFactoryNew로 /Game/RealOrFake/Characters/OfficeWoman/MH_ROF_OfficeWoman 생성.
- MetaHuman Creator에서 Aera 프리셋 적용, Short Low Ponytail 착용, Hair Lightness 0.65 설정 후 저장.
- 기본 피부와 여성 체형은 Aera에서 유지. 참고 이미지 맞춤 얼굴 조형/체형 수치 조정은 아직 미수행.
- 에디터의 Enable Missing으로 r.GPUSkin.Support16BitBoneIndex, r.GPUSkin.UnlimitedBoneInfluences 요구 설정 적용. 재시작 필요 알림 표시.
- Full Rig는 최소 10 GiB 여유 메모리 대비 3.161 GiB만 있다는 경고로 취소.
- Create Joints Only Rig 요청 실행. Epic EOS 계정 인증 대기로 브라우저 로그인 흐름이 열림. 인증 자동 조작 없이 사용자에게 요청.

## 아직 완료되지 않은 사항
- 리깅 완료, 고해상도 텍스처 다운로드, UE Optimized 조립, 애니메이션 리타기팅, 던전 교체, 빌드/PIE 테스트.
- 긴 포니테일(현재 기본 Short Low Ponytail), 정장 재킷/블라우스/스커트/구두/사원증.
- 설치된 기본 Outfit은 WI_DefaultGarment / OA_DefaultGarment. 목표 정장 세트는 발견하지 못함. 유료 에셋 구매 없음.

## 후속 구현 방향
기존 C++/GameMode/입력/카메라는 유지한다. 완성된 MetaHuman body를 대상으로 ABP_Unarmed 복제 리타기팅 후 전용 Blueprint의 시각 컴포넌트만 연결한다. 얼굴과 Groom, 의상은 생성된 MetaHuman 구성과 동기화하고 기존 캡슐 충돌을 유지한다. 실제 생성된 Skeleton 확인 전 Quinn AnimBP를 그대로 할당하지 않는다.

커스텀 의상은 선택한 체형을 DCC로 내보내 정장과 블라우스/스커트/구두를 제작하고 스키닝 또는 Chaos Outfit으로 연결할 수 있다. 사원증은 가슴 본에 부착할 별도 메시로 제작 가능하다. 좁은 스커트는 달리기/방향 전환 시 관통 검증이 필요하다.
공식 경로: https://dev.epicgames.com/documentation/metahuman/creating-parametric-clothing-for-metahuman

## 보호 상태
기존 던전 캐릭터는 Quinn 유지. 사무실/던전 맵, GameMode, 포탈, 컴퓨터/UI, C++ 게임 기능은 이번 작업에서 수정하지 않음.

## 인증 이후 확인 및 조립 시도
- 사용자 인증 완료 후 Joints Only 리그 생성 완료 및 저장을 확인했다.
- 에디터 재시작 후 캐릭터를 다시 열어 Rig State: Joints Only, Texture Sources: Up to date를 확인했다. 얼굴/바디 텍스처는 2k이다.
- Assembly를 UE Optimized / High로 선택하고 Assemble을 실제 실행했다.
- 에디터가 조립에 최소 10 GiB 여유 메모리가 필요하지만 2.124 GiB만 남았다는 경고를 표시했다. 충돌 위험을 피하기 위해 Cancel을 선택했다. 게임용 조립은 완료되지 않았다.
- 저장 버튼을 누르고 All Saved를 확인했다. UnrealEditor 프로세스의 Working Set은 약 8.54 GiB였다. Windows 전체 RAM 조회는 접근 거부되어 확인하지 못했다.
- 위의 인증 대기/리깅 미완료/텍스처 미완료 항목은 이 기록으로 대체한다.
- 현재 차단 조건: MetaHuman을 연 상태에서 조립에 필요한 여유 메모리 확보. 다른 앱을 종료하거나 더 많은 RAM을 사용할 수 있는 환경에서 다시 Assemble이 필요하다.
- 조립 이후의 리타기팅, 던전 교체, C++ 빌드, Blueprint 컴파일, PIE 및 포탈 왕복 검증은 이번 작업에서 수행하지 않았다. 기존 Quinn은 유지한다.

## 16GB 환경 Low 조립 재시도
- 기존 MH_ROF_OfficeWoman.uasset를 Saved/Backups/MetaHuman_LowMemory_20261115에 백업했다.
- Windows GlobalMemoryStatusEx로 측정: 시작 RAM 총 15.740 GiB, 여유 2.993 GiB, 커밋 한도 30.740 GiB, 커밋 여유 4.019 GiB.
- 페이지 파일 레지스트리: PagingFiles = ?:\pagefile.sys, ExistingPageFiles = C:\pagefile.sys. 설정 변경이나 프로그램 강제 종료 없음.
- UI에서 UE Optimized 품질 Low/Medium/High 확인. Low로 변경하고 저장했다.
- 기존 맵을 변경하지 않고 저장하지 않는 Empty Level(Untitled)로 전환하여 사무실을 언로드했다. 공식 unreal.collect_garbage() 실행을 로그에서 확인했다.
- Low로 Assemble 재시도: 최소 10 GiB 여유 RAM 요구, 실제 2.917 GiB 경고. Cancel 선택, 강제 실행하지 않음. 이 수치는 에디터 사전 검사 기준이며 실제 조립 피크 측정치는 아니다.
- 이후 측정: RAM 여유 2.863 GiB, 커밋 사용 28.176/30.740 GiB, 커밋 여유 2.564 GiB. Saved/MetaHumanLowMemory.json 기록.
- Low 조립 설정 저장 및 All Saved 확인. 현재 편집기 레벨은 미저장 빈 Untitled이며 기존 사무실 맵 파일은 유지.
- 게임용 조립/던전 교체/리타기팅 미완료. 이번 실행에서 외형 추가 변경, C++ 빌드, Blueprint 컴파일, PIE 테스트는 수행하지 않음. Quinn과 기존 게임 코드는 유지.
