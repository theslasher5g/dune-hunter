"""Resolve the template's actual appearance instead of assuming animation names."""

from pathlib import Path


def appearance(ue):
    content = Path(ue.Paths.convert_relative_path_to_full(ue.Paths.project_content_dir()))
    candidates = sorted((content / "ThirdPerson").rglob("BP_ThirdPersonCharacter.uasset"))
    results = []
    for path in candidates:
        reference = "/Game/" + path.relative_to(content).with_suffix("").as_posix()
        character = ue.EditorAssetLibrary.load_blueprint_class(reference)
        if not character:
            continue
        defaults = ue.get_default_object(character)
        component = defaults.get_component_by_class(ue.SkeletalMeshComponent)
        if not component:
            continue
        mesh = component.get_editor_property("skeletal_mesh_asset")
        animation = component.get_editor_property("anim_class")
        if mesh and animation:
            results.append((reference, mesh, animation))
    if len(results) != 1:
        files = sorted(str(p.relative_to(content)) for p in content.rglob("ABP_*.uasset")
                       if p.relative_to(content).parts[0] in {"Characters", "ThirdPerson"})
        raise RuntimeError("Expected one Third Person character Blueprint with a mesh and an animation class. "
                           f"Found {len(results)} usable character defaults. "
                           f"Character files: {[str(p.relative_to(content)) for p in candidates]}. "
                           f"Animation files: {files}")
    reference, mesh, animation = results[0]
    ue.log(f"Using appearance from {reference}: {mesh.get_path_name()}, {animation.get_path_name()}")
    return mesh, animation
