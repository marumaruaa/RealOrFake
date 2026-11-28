"""Read-only Blender dependency audit. Run with Blender --background --python."""
import bpy
import json
import os
from pathlib import Path

root = Path(__file__).resolve().parents[1]
report = []
for blend in (root / "ArtSource").rglob("*.blend"):
    bpy.ops.wm.open_mainfile(filepath=str(blend), load_ui=False)
    dependencies = []
    for image in bpy.data.images:
        if image.source != 'FILE' or not image.filepath:
            continue
        resolved = Path(bpy.path.abspath(image.filepath))
        packed = bool(image.packed_file or image.packed_files)
        dependencies.append({"name": image.name, "path": image.filepath,
            "packed": packed, "exists": resolved.is_file(),
            "within_project": resolved.is_relative_to(root)})
    for library in bpy.data.libraries:
        resolved = Path(bpy.path.abspath(library.filepath))
        dependencies.append({"name": library.name, "path": library.filepath,
            "packed": False, "exists": resolved.is_file(),
            "within_project": resolved.is_relative_to(root)})
    report.append({"blend": blend.relative_to(root).as_posix(), "dependencies": dependencies})
output = root / "Saved" / "MigrationAudit" / "blender-paths.json"
output.parent.mkdir(parents=True, exist_ok=True)
output.write_text(json.dumps(report, ensure_ascii=False, indent=2), encoding="utf-8")
print(json.dumps(report, ensure_ascii=False, indent=2))
