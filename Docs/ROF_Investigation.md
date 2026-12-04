# 사건 현장 인물 에셋

Content/Investigation/Witnesses의 인물 메시와 텍스처는 MakeHuman Community의 기본 인체와 시스템 에셋에서 제작했다. 기본 인체, 의상, 머리카락, 눈 및 피부 이미지의 라이선스는 CC0 1.0 Universal이며 상업용 게임에 사용할 수 있다. 이번 작업에서 MakeHuman 프로그램 코드는 가져오지 않았다.

- 기본 인체 hm08: https://github.com/makehumancommunity/makehuman/blob/master/makehuman/data/3dobjs/base.obj
- 에셋 라이선스: https://github.com/makehumancommunity/makehuman/blob/master/LICENSE.md
- 배포처와 개별 라이선스 목록: https://static.makehumancommunity.org/assets/assetpacks/makehuman_system_assets.html
- 시스템 팩: https://files2.makehumancommunity.org/asset_packs/makehuman_system_assets/makehuman_system_assets_cc0.zip
- 원제작자: MakeHuman Team, Data Collection AB, Joel Palmius, Jonas Hauquier 및 시스템 에셋 기여자.

사용한 시스템 에셋은 male_casualsuit03·05·06, male_worksuit01, female_elegantsuit01, female_casualsuit01, shoes01, short01, bob01, low-poly eyes, brown_eye, young_asian_male 및 young_asian_female이다. 기본 인체에 의상 프록시를 맞춘 뒤 의상 아래 가려지는 면을 제거하고 서 있는 자세와 의자에 앉은 자세로 변형했다. 얼굴과 몸통을 분리하여 대화 시 고개를 돌릴 수 있게 했다. 피부는 1024px, 의상·눈·머리카락은 512px로 축소했으며 같은 원본의 재질과 텍스처는 공유한다.

## 사건 데이터

Content/Investigation의 JSON 파일 하나가 한 사건의 정의다. id는 사건 키, map은 PIE 접두사를 제외한 대상 레벨 이름이다. 현재는 맵 하나에 사건 하나를 연결한다. subjects의 position은 Unreal 월드 좌표(cm)다. NPC 원점은 가슴 높이, 조사물 원점은 표면 중심이다. questions가 있는 대상은 인물, 나머지는 물건으로 표시한다. bodyMesh와 headMesh는 프로젝트 에셋 경로이며 몸과 머리가 공유하는 목 피벗을 사용한다. bodyScale과 seated로 역할별 체형 및 착석 여부를 지정한다.

질문의 id는 해당 인물 안에서 고유하다. grants가 빈 물건은 일반 조사물이다. grants가 있으면 사건 안에서 고유한 수집 키를 사용한다. requires에는 물증·증언의 grants 또는 인물ID/질문ID를 넣어 선행 조건을 지정할 수 있다. 수첩과 질문 이력은 게임 인스턴스 동안 유지된다. 다른 사건에 동일한 수집 키가 있어도 사건 ID로 구분된다.


ArtSource/CaseWitnesses에는 편집 및 재임포트 가능한 표준 glTF 2.0 메시 10개와 이들이 공유하는 PNG 13개가 있다. 바리스타의 앞치마 형상과 OHU 패치는 프로젝트에서 추가했다. 메시에는 데이터에 기록한 원래 피벗을 유지한다.

같은 인물 ID로 period가 있는 행을 추가하면 다음 진입 때 해당 시간대의 위치·복장·착석 여부·대사를 선택할 수 있다. Blueprint에서 게임 인스턴스의 ROFFieldJournal 서브시스템에 SetPeriodForNextEntry(사건 ID, 시간대 값)를 호출한다. 기본 행은 period를 비워 둔다. 수집 시점의 장소·내용·인물·날짜·시간을 복사해 기록하므로 이후 배치가 달라져도 이전 수첩은 유지된다.

## 사무실 사건 분석 보드

사무실 출입 복도의 사건 분석 보드를 바라보고 E를 누른다. 현재 사건에서 획득한 물적 증거 카드와 증언 카드를 각각 선택한 뒤 연결 버튼을 누른다. 연결을 재검토하거나 다른 조합을 시도해도 이미 확보한 자료는 유지된다. 분석 기록은 보드와 Tab 수첩에서 읽을 수 있다.

사건 JSON의 inferences 배열에 id, evidence(물건의 grants), testimony(질문 답변의 grants), kind, title, detail을 지정한다. 추론 ID는 같은 사건의 모든 물증·증언·질문 진행 키와 겹치지 않게 작성한다. NPC 질문의 requires에 그 추론 ID를 넣으면 연결이 성립한 뒤 질문이 열린다. 현재 사건의 세 규칙은 시나리오 검증용이다.
