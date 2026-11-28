"""Read-only restore smoke check; run with UE PythonScript commandlet.

Does not save packages, run PIE, or assemble MetaHumans.
"""
import json
from pathlib import Path
import unreal

root = Path(unreal.Paths.project_dir()).resolve()
result = {"engine": unreal.SystemLibrary.get_engine_version(), "assets": [], "errors": []}
for path in [
    "/Game/RealOrFake/Maps/L_Office_Prototype",
    "/Game/RealOrFake/Maps/L_Fracture_Test",
    "/Game/RealOrFake/Blueprints/BP_ROFOfficeGameMode",
    "/Game/RealOrFake/Blueprints/BP_ROFComputerTerminal",
    "/Game/RealOrFake/Blueprints/BP_ROFPlayerController",
    "/Game/RealOrFake/Blueprints/BP_ROFFractureGameMode",
    "/Game/RealOrFake/Blueprints/BP_ROFThirdPersonCharacter",
    "/Game/RealOrFake/Cases/DA_Case_001",
    "/Game/RealOrFake/UI/M_ROFVideo",
    "/Game/Characters/Mannequins/Meshes/SKM_Quinn_Simple",
]:
    asset = unreal.load_asset(path)
    result["assets"].append({"path": path, "loaded": asset is not None})
    if asset is None:
        result["errors"].append("Cannot load " + path)
media = unreal.load_asset('/Game/Movies/case_001')
if media:
    stored_path = media.get_editor_property('file_path')
    result['media_path'] = stored_path
    result['media_validate'] = media.validate()
    if not stored_path.replace('\\', '/').startswith('./Movies/'):
        result['errors'].append('Media source is not project-relative')
    if not result['media_validate']:
        result['errors'].append('Media source validation failed')
else:
    result['errors'].append('Media source missing')
result['video_exists'] = (root/'Content/Movies/case_001.mp4').is_file()
if not result['video_exists']:
    result['errors'].append('Video file missing')
out = root/'Saved/MigrationAudit/unreal-restore.json'
out.parent.mkdir(parents=True, exist_ok=True)
out.write_text(json.dumps(result, ensure_ascii=False, indent=2), encoding='utf-8')
unreal.log('ROF_RESTORE_AUDIT ' + json.dumps(result, ensure_ascii=False))
if result['errors']:
    raise RuntimeError('; '.join(result['errors']))
