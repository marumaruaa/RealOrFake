# 경량 여성 사무직 캐릭터 — 조사 및 제작 기준

MetaHuman 조립 재시도 금지. MH_ROF_OfficeWoman 보존. 승인되지 않은 임의 캐릭터로 Quinn을 교체하지 않는다.

## 확인된 무료 제작 경로
- MakeHuman/MPFB 기본 에셋: CC0. 소프트웨어의 GPL/AGPL과 모델 라이선스는 별개.
  https://static.makehumancommunity.org/about/license.html
- MPFB: Blender 공식 확장 카탈로그에 등록. Blender 4.2 이상 안내 및 Blender 5 관련 수정 이력 존재. 현재 사용자 Blender 5.2.3에서 실행 검증은 하지 않았다.
  https://extensions.blender.org/add-ons/mpfb/
- 여성 정장 원본: Margaret Toigo, toigo_female_suit, toigo_female_suit_2, toigo_female_double-breasted_suit. 공식 suits01 목록에 CC0 명시.
  https://static.makehumancommunity.org/assets/assetpacks/suits01.html
- 이 의상은 완성된 리깅 Unreal 캐릭터가 아니다. 바디 생성, 핏 조정, 치마 형태 확인/수정, 스키닝 및 재질 제작이 필요하다.
- Hair01은 주로 저폴리/스타일화 헤어. 참고 이미지 수준의 긴 갈색 포니테일을 확보했다고 판단할 수 없다.
- Fab Businesswoman - Modular - Rigged는 기존 UE5.1~5.2 및 MetaHuman 호환 설명이 있으나 무료 여부와 UE5.8.4 실제 동작을 확인하지 못하여 채택하지 않았다.

## UE 호환 범위
https://dev.epicgames.com/documentation/unreal-engine/fbx-skeletal-mesh-pipeline-in-unreal-engine
UE5.8 공식 FBX Skeletal Mesh 파이프라인을 통한 도입이 가능하다. 문서의 FBX 기준은 2020.2이다. MPFB 모델의 UE5.8.4 호환 인증을 의미하지 않으며, 실제 임포트/스켈레톤/재질/리타기팅 검증이 필요하다. Quinn Skeleton에 임의로 강제 연결하지 않는다.

## 제작 목표 (측정 결과가 아닌 초기 예산)
- 전신 LOD0 약 30,000~60,000 triangles, LOD1/2 별도 제작
- 피부/의상 2K 이하, 헤어 카드 또는 저폴리 메시 사용, Groom 제외
- 게임용 단일 바디 리그, 불필요한 얼굴 리그 제외, 머티리얼 슬롯 최소화
- 검은 정장 재킷, 흰 블라우스, 무릎 위 정장 치마, 구두, 회사 사원증
- 한국인 여성 느낌의 얼굴은 바디/얼굴 파라미터와 수작업 조형으로 조정. 참고 이미지 수준의 외형을 기본 프리셋만으로 보장하지 않음

## 적용 순서
1. MPFB로 별도 성인 여성 바디 생성, 얼굴/체형 수정 및 피부 선택.
2. CC0 정장을 체형에 맞추고 치마/블라우스/구두를 구성. 긴 포니테일과 사원증 제작.
3. 머리/의상 가중치, 치마 달리기 관통 및 발 접지 수정. 게임용 LOD/텍스처 준비.
4. 별도 /Game/RealOrFake/Characters/OfficeWomanLite 경로로 FBX 임포트.
5. Quinn -> 새 리그 IK Retargeter, ABP_Unarmed용 애니메이션 복제. 원본 유지.
6. 별도 검증용 캐릭터 Blueprint에서 외형만 연결. 카메라/GameMode/입력/C++ 유지.
7. 대기/걷기/달리기/방향전환/계단/카메라 충돌 테스트 통과 후 던전 BP에 적용.
8. 사무실-던전-사무실 왕복, 컴퓨터 UI 회귀 검사.

## 이번 실행 상태
- 로컬 Content에서 Quinn 및 기존 MH_ROF_OfficeWoman 확인. 게임용 새 사무직 캐릭터는 발견하지 못했다.
- Blender MCP get_addon_status 호출: Could not connect to Blender. 모델 생성/편집 미수행.
- MPFB 설치 흔적을 확인하지 못했다. 설치/활성화/Blender 실제 버전 호환 검증 필요.
- MetaHuman, 기존 게임 코드, 맵, Quinn 설정은 수정하지 않았다.
- C++ 빌드, Blueprint 컴파일, PIE 테스트, 리타기팅, 던전 교체는 미수행.

## 2026-11-24 실제 후속 작업
- Blender MCP 애드온 구버전 문제를 공식 uvx mcp-for-blender install-addon으로 해결. Blender 5.2.3 LTS 실행 후 protocol 16 / addon 2.0 / up_to_date=true 및 실제 Python 호출 성공 확인.
- suits01_cc0.zip 다운로드 완료. 첫 미러는 타임아웃, 두 번째 공식 미러에서 이어받기 성공. ZIP 전체 CRC 검사 통과. 라이선스와 SHA256은 ArtSource/OfficeWoman/ThirdParty/SOURCE_LICENSE.txt에 기록.
- 새 Blender scene ROF_OfficeWoman_WardrobeStudy에 fem_suit.obj를 임포트. 기본 scene 삭제 없음. 14,396 vertices / 27,938 triangles 확인.
- diffuse 텍스처 연결 후 앞/뒤 미리보기 확인: 짙은 줄무늬 재킷, 흰 셔츠, 정장 치마. 참고 이미지와 완전히 동일한 의상은 아니며 수정 가능한 CC0 기반이다.
- 축/스케일을 작업용으로 설정(0.1배, X 90도). 도구의 월드 바운딩 박스 기준 약 0.92 x 0.32 x 0.93 m. 체형 피팅은 미수행.
- 자체 제작 사원증 OBJ/MTL 원본을 별도 오브젝트로 임포트. 114 triangles의 프로토타입이며 인물 사진은 빈 자리 표시, 목걸이 두께/스키닝/피팅은 미완료.
- ArtSource/OfficeWoman/ROF_OfficeWoman_WardrobeStudy.blend 저장. Blender 머티리얼 노드 이름의 현지화로 최초 스크립트 오류가 있었으나 노드 타입 조회로 수정 후 저장 성공.
- MPFB는 Blender addon 조회에서 발견되지 않음. 얼굴/바디, 긴 갈색 포니테일, 구두, 스키닝, 애니메이션 리타기팅은 아직 미완료.
- 완성된 리깅 캐릭터를 확보하지 못했으므로 Quinn 교체 없음. Unreal 에셋 임포트, 빌드/Blueprint 컴파일, PIE 회귀 테스트 미수행.
- MH_ROF_OfficeWoman 및 게임 코드/맵/카메라/포탈/컴퓨터 기능은 이번 작업에서 수정하지 않았다. MetaHuman 조립 재시도 없음.
