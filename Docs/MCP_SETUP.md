# 노트북 MCP 설치 및 연결

확인 기준: 2026-11-28. 현재 데스크탑의 설정과 설치 파일을 조사했으며 노트북 자체는 아직 검증하지 않았다.

## Unreal Engine

1. 데스크탑과 동일한 UE **5.8.4**를 설치한다. .uproject의 EngineAssociation `5.8`은 그대로 유지한다.
2. 이 프로젝트에는 로컬 Plugins 폴더가 없다. .uproject에 켜진 ModelingToolsEditorMode, StateTree, GameplayStateTree, ModelContextProtocol, AllToolsets, MetaHumanCoreTech, MetaHumanCharacter는 설치된 엔진의 플러그인이다.
3. 데스크탑에서 확인한 MCP 경로는 엔진 아래 `Engine/Plugins/Experimental/ModelContextProtocol`, `Engine/Plugins/Experimental/Toolsets/AllToolsets`이다. 두 플러그인의 NoRedist 표시를 확인했으므로 엔진 파일을 GitHub에 복사하지 않는다. 노트북에서 누락되면 동일 엔진 배포/설치를 확인하고, 임의의 다른 MCP 플러그인으로 교체하거나 프로젝트 플러그인을 끄지 않는다.
4. 프로젝트 빌드 후 에디터 실행. Project Settings에서 **Model Context Protocol** 검색. 로컬 사용자 설정의 Server Port Number=8000, Server URL Path=/mcp를 확인하고 작업할 때 서버를 시작한다. 자동 시작이 필요하면 해당 PC에서 bAutoStartServer를 켠다. 공유 Config에는 자동 실행 설정을 강제로 추가하지 않았다.
5. 또는 PowerShell에서 엔진 위치를 지정한 후 실행한다:

```powershell
$env:UE_ROOT = 'C:\Program Files\Epic Games\UE_5.8' # 실제 설치 위치로 변경
$project = (Resolve-Path .\RealOrFake.uproject).Path
& "$env:UE_ROOT\Engine\Binaries\Win64\UnrealEditor.exe" $project -ModelContextProtocolStartServer
```

`-ModelContextProtocolStartServer`, 포트 8000 및 `/mcp`는 설치된 UE5.8.4의 ModelContextProtocolSettings 소스에서 확인했다. 외부 인터넷으로 포트를 공개하지 않는다.

## Blender

1. Blender **5.2.3 LTS**와 uv를 설치한다. 새 PowerShell에서 `uvx --version` 확인.
2. 데스크탑은 **MCP for Blender** 애드온 2.0, protocol 16을 사용한다. 이는 Blender 자체 공식 기능이 아니라 별도 오픈소스 통합이다.
3. 설치 명령: `uvx mcp-for-blender install-addon`.
4. Blender → Edit → Preferences → Add-ons → **Interface: MCP for Blender** 활성화. 3D 뷰에서 N → MCP for Blender → 서버 상태 확인. 실행 중이 아니면 Start MCP Server.
5. `ArtSource/OfficeWoman/ROF_OfficeWoman_WardrobeStudy.blend`를 연다. 텍스처는 이 파일 기준 `//ThirdParty/...` 상대 경로다.
6. 새 PC에서 get_addon_status로 protocol/버전 및 연결을 먼저 확인한다. 설치 시점의 패키지 버전이 바뀌었으면 데스크탑과 비교한 뒤 호환 여부를 판단한다. 유료 생성 API나 외부 서비스를 활성화할 필요는 없다.

공급자 설치 안내: https://pypi.org/project/mcp-for-blender/ (2026-11-28 확인).

## Codex 연결

노트북의 Codex/ChatGPT 데스크탑에 본인 계정으로 로그인한다. MCP 설정에서 두 서버를 등록하거나 **기존 사용자 config.toml에 아래 항목만 병합**한다. 기존 파일 전체를 덮어쓰지 않는다. uvx가 PATH에 없다면 노트북의 `Get-Command uvx` 결과로 command를 지정한다.

```toml
[mcp_servers.unreal]
url = "http://127.0.0.1:8000/mcp"

[mcp_servers.blender]
command = "uvx"
args = ["mcp-for-blender"]
```

CLI가 설치되어 있다면 `codex mcp add unreal --url http://127.0.0.1:8000/mcp`, `codex mcp add blender -- uvx mcp-for-blender`로 등록할 수도 있다. 중복 등록은 하지 않는다. 앱을 완전히 다시 열어 연결 목록을 확인한다.

Unreal은 list_toolsets 등 읽기 전용 호출, Blender는 get_addon_status와 scene 조회로 먼저 검증한다. 실행 중인 에디터가 없으면 연결 실패가 정상이다. 같은 포트를 여러 에디터가 사용하지 않게 한다.

`~/.codex/config.toml`, 인증 파일, Blender 사용자 설정 및 이전 MCP 세션 ID는 GitHub에 복사하지 않는다. Git에 저장한 AGENTS.md/개발 문서는 다른 PC에서 읽을 수 있지만 로컬 앱 인증·MCP 프로세스·이 채팅의 상태가 Clone으로 설치되는 것은 아니다.

공식 Codex 안내: https://learn.chatgpt.com/docs/agent-configuration/agents-md 및 https://developers.openai.com/codex/mcp .
