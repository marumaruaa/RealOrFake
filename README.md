# REAL OR FAKE

Unreal Engine **5.8.4**, C++ 기반 개발 프로젝트. 사무실의 CCTV 영상 판별 업무, 균열 포탈, 3인칭 던전 프로토타입을 포함한다.

저장소: https://github.com/marumaruaa/RealOrFake (**Private**, 계정 접근 권한 필요).

## 노트북에서 처음 시작하기

1. Git for Windows와 Git LFS를 설치한다. GitHub Desktop을 사용한다면 `marumaruaa` 계정으로 로그인한다.
2. Epic Games Launcher에서 **UE 5.8.4**를 설치한다. 엔진 버전을 변환하지 않는다. `.uproject`의 `EngineAssociation: 5.8`은 5.8.4 설치를 가리키는 계열 식별자다.
3. Visual Studio에 C++ 게임 개발/데스크톱 개발, MSVC 및 Windows SDK를 설치한다. 저장소의 `.vsconfig`를 가져올 수 있다. 데스크탑 빌드에서 확인된 도구는 Visual Studio 18 Community의 **MSVC 14.50.35717 / Windows SDK 10.0.26100.0**이다. `.vsconfig`에는 SDK 22621 항목도 있으므로 실제 UE5.8.4 빌드 요구 사항에 맞춰 26100 SDK도 확인한다.
4. 충분한 디스크 공간이 있는 짧은 로컬 경로(예: `C:\Dev`)에서 Clone한다. OneDrive 같은 실시간 동기화 폴더는 피한다.

```powershell
git lfs install
git clone https://github.com/marumaruaa/RealOrFake.git
cd RealOrFake
git lfs pull
git lfs fsck
& .\Scripts\Initialize-Git.ps1
git status --short
```

GitHub Desktop에서는 File → Clone repository → URL로 같은 주소를 지정할 수 있다. 비공개 저장소 인증은 GitHub의 로그인 절차로 처리하며 토큰을 파일/명령줄/채팅에 붙여넣지 않는다. Download ZIP은 개발 동기화에 사용하지 않는다.

`Initialize-Git.ps1`은 LFS 훅을 유지하며 Android 개발 토큰의 재커밋을 차단하는 pre-commit 훅을 설치한다. 기존 사용자 훅이 있으면 덮어쓰지 않고 중단한다. 이 훅은 Clone만으로 자동 설치되지 않으므로 각 PC에서 실행한다.

5. [MCP/플러그인 설치 문서](Docs/MCP_SETUP.md)에 따라 동일 엔진 플러그인을 확인한다. 별도 프로젝트 Plugins 폴더는 없으며, 엔진 제공 플러그인은 GitHub에 재배포하지 않는다.
6. `RealOrFake.uproject` 우클릭 → Generate Visual Studio project files. 또는 다음 명령으로 에디터 타깃을 직접 빌드한다:

```powershell
$env:UE_ROOT = 'C:\Program Files\Epic Games\UE_5.8' # 노트북 실제 경로
& .\Scripts\Build-Editor.ps1 -EngineRoot $env:UE_ROOT
```

생성된 솔루션에서 **Development Editor / Win64 / RealOrFake**로 빌드해도 된다. `.sln`, Binaries, Intermediate는 PC마다 재생성한다. 첫 빌드와 셰이더 컴파일은 시간이 걸린다.

7. `RealOrFake.uproject`를 열고 `/Game/RealOrFake/Maps/L_Office_Prototype`을 연다. 기본 시작 맵은 기존 템플릿 맵 그대로다.
8. PIE에서 컴퓨터 E 상호작용, PLAY 영상, 판정 및 포탈, 던전 이동·복귀를 확인한다. 현재 캐릭터는 Quinn이다. MetaHuman 조립 버튼은 누르지 않는다.
9. Blender 작업에는 **Blender 5.2.3 LTS**로 `ArtSource/OfficeWoman/ROF_OfficeWoman_WardrobeStudy.blend`를 연다. 미완성 의상 연구 파일이며 완성된 게임용 캐릭터가 아니다.
10. Codex에서 이 폴더를 프로젝트로 열고 `AGENTS.md`, [현재 개발 상황](Docs/DEVELOPMENT_STATUS.md)을 읽도록 한다. MCP는 각 PC에서 별도로 설치·연결한다.

## 매번 PC를 바꿀 때

작업 시작 전 에디터/Blender를 닫고:

```powershell
git status --short
# 위 결과가 비어 있을 때만 진행
git pull --ff-only
git lfs pull
```

작업 종료 시 에디터/Blender에서 저장하고 종료한 뒤 변경 목록을 검토한다. 개발 진행 상황도 문서에 기록한다.

```powershell
git status --short
git diff --stat
git add Source Config Content ArtSource Docs Scripts README.md AGENTS.md .gitignore .gitattributes RealOrFake.uproject
git diff --cached --stat
git commit -m "Describe the completed work"
git push
git status -sb
```

새 Plugins/Build 파일 등을 추가했다면 검토 후 따로 stage한다. 푸시가 성공한 것을 확인하고 다른 PC에서 Pull한다. 두 PC에서 같은 Blueprint/맵/Blender 파일을 동시에 편집하지 않는다. `pull --ff-only`가 실패하면 로컬 변경을 보존하고 이력을 확인한다. force push, `reset --hard`, 바이너리 충돌의 임의 덮어쓰기를 하지 않는다.

Codex에 요청할 예: “README와 AGENTS, 개발 상황 문서를 읽고 작업 트리 확인 후 최신 내용을 Pull해 줘.” / “이번 변경을 검증하고 개발 상황 문서에 기록한 뒤 Commit 및 Push해 줘.”

## 저장소 구성

| 경로 | 내용 |
|---|---|
| Source/RealOrFake/Office | 상호작용, C++ UMG CCTV UI, 영상, 판정, 포탈, 시네마틱, 캐릭터/카메라 |
| Source/RealOrFake/Variant_* | 기존 Shooter/Horror 템플릿 |
| Content/RealOrFake | 전용 Blueprint, 맵, Cases, UI 머티리얼, 캐릭터/던전 에셋 |
| Content/Movies | 실제 case_001.mp4 및 File Media Source |
| Content/Characters, Content/Weapons 등 | 마네킹·애니메이션·템플릿 에셋 |
| Content/__ExternalActors__, Content/__ExternalObjects__ | 맵 외부 액터 데이터. 반드시 함께 보존 |
| ArtSource | Blender 원본, OBJ/MTL, 텍스처, CC0 의상 ZIP 및 출처/라이선스 |
| Config | 공유 프로젝트 설정. 개인 인증값 제외 |
| Docs | 기존 기획/진행 기록, MCP 설치, 동기화 검증 |
| Scripts | 기존 생성 스크립트 및 빌드·복원 확인 도구 |

## 복원 확인 도구

```powershell
git lfs fsck
$project = (Resolve-Path .\RealOrFake.uproject).Path
$audit = (Resolve-Path .\Scripts\audit_unreal_restore.py).Path
& "$env:UE_ROOT\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" $project -run=pythonscript "-script=$audit" -unattended -nop4 -NullRHI
& 'C:\Program Files\Blender Foundation\Blender 5.2\blender.exe' --background --factory-startup --disable-autoexec --python .\Scripts\audit_blender_paths.py
```

에디터를 닫고 실행한다. 결과는 `Saved/MigrationAudit`에 남는다. 이는 에셋/경로 로드 검사이며 실제 영상·음향 출력, PIE 조작, 패키징 테스트를 대신하지 않는다.

## 백업·제외·비용

GitHub에서는 Binaries, Intermediate, DerivedDataCache, Saved, .vs, 솔루션 자동 생성물, `.blend1/.blend2`, 로컬 인증 설정을 제외한다. 원본은 삭제하지 않았다. 프로젝트 콘텐츠의 Backups 맵은 보존한다. 플러그인의 Binaries는 binary-only 플러그인 누락 방지를 위해 일괄 제외하지 않는다.

업로드 전 **전체 프로젝트와 .git, Saved 복구 파일, Blender 백업을 프로젝트 밖에 별도 복사하고 SHA-256 대조**했다. 위치와 검증 결과는 [마이그레이션 기록](Docs/GITHUB_MIGRATION.md)에 있다. 백업에는 비공개 로컬 설정이 포함될 수 있으므로 GitHub에 올리지 않는다. 기존 Saved의 로그/검사 스크립트는 이 백업에서 복구할 수 있다.

`.uasset/.umap/.blend/.fbx`, 영상·텍스처·오디오·압축 리소스는 Git LFS로 관리한다. 업로드 전 계정에서 LFS 저장/다운로드 사용량 0, 무료 10GB 표시, 추가 지출 예산 $0을 확인했다. 이번 초기 업로드와 검증/노트북 Clone은 무료 범위 안이며 예상 추가 비용은 **$0**. 예산은 변경하지 않는다. LFS 바이너리를 수정할 때마다 전체 새 버전만큼 저장량이 누적된다.

현재 용량·검증 상세는 [마이그레이션 기록](Docs/GITHUB_MIGRATION.md), 요금 기준은 [GitHub 공식 LFS 안내](https://docs.github.com/en/billing/concepts/product-billing/git-lfs)를 참조한다. 기존 무료량을 다 쓰면 결제 대신 중단하고 사용자에게 알린다.
