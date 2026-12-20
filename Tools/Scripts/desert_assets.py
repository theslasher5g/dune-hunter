"""Editor-only factories for the prototype. Preserve existing authored assets."""

import json
import unreal as ue

BASE = "/Game/DuneHunter"
PALETTE = {
    "Sand": ("Sand", (0.67, 0.405, 0.196)),
    "Dune": ("Sand", (0.79, 0.53, 0.255)),
    "Clay": ("Adobe", (0.58, 0.265, 0.136)),
    "Chalk": ("Adobe", (0.85, 0.65, 0.404)),
    "Stone": ("Adobe", (0.245, 0.142, 0.109)),
    "Rust": ("Metal_Armor", (0.52, 0.115, 0.036)),
    "Metal": ("Metal_Armor", (0.26, 0.31, 0.31)),
    "Indigo": ("Metal_Armor", (0.038, 0.116, 0.165)),
}
LIB = ue.EditorAssetLibrary
EDIT = ue.MaterialEditingLibrary


def make(path, kind, factory, initialize):
    if LIB.does_asset_exist(path):
        asset = LIB.load_asset(path)
    else:
        directory, name = path.rsplit("/", 1)
        asset = ue.AssetToolsHelpers.get_asset_tools().create_asset(name, directory, kind, factory)
        if not asset:
            raise RuntimeError(f"Could not create {path}")
        initialize(asset)
        if not LIB.save_loaded_asset(asset, False):
            raise RuntimeError(f"Could not save {path}")
    if not isinstance(asset, kind):
        raise RuntimeError(f"Unexpected asset type at {path}")
    return asset


def master(material, roughness, metallic):
    props = ue.MaterialProperty
    for row, (name, output, value) in enumerate([
        ("Tint", props.MP_BASE_COLOR, ue.LinearColor(1, 1, 1, 1)),
        ("Roughness", props.MP_ROUGHNESS, roughness),
        ("Metallic", props.MP_METALLIC, metallic),
    ]):
        kind = ue.MaterialExpressionVectorParameter if row == 0 else ue.MaterialExpressionScalarParameter
        node = EDIT.create_material_expression(material, kind, -430, row*220)
        node.set_editor_property("parameter_name", name)
        node.set_editor_property("default_value", value)
        if not EDIT.connect_material_property(node, "", output):
            raise RuntimeError(f"Failed to connect {name}")
    EDIT.recompile_material(material)


def create_materials():
    parents = {}
    for name, rough, metal in [("Sand", 0.98, 0.0), ("Adobe", 0.84, 0.0), ("Metal_Armor", 0.44, 0.65)]:
        parents[name] = make(f"{BASE}/Materials/M_{name}", ue.Material, ue.MaterialFactoryNew(),
                             lambda asset: master(asset, rough, metal))
    materials = {}
    for name, (parent, rgb) in PALETTE.items():
        def initialize(instance):
            EDIT.set_material_instance_parent(instance, parents[parent])
            if not EDIT.set_material_instance_vector_parameter_value(instance, "Tint", ue.LinearColor(*rgb, 1)):
                raise RuntimeError("Material needs a Tint parameter")
            EDIT.update_material_instance(instance)
        materials[name] = make(f"{BASE}/Materials/MI_{name}", ue.MaterialInstanceConstant,
                               ue.MaterialInstanceConstantFactoryNew(), initialize)
    return materials


def data_table(asset_name, row_type, rows):
    factory = ue.DataTableFactory()
    factory.set_editor_property("struct", row_type)

    def initialize(table):
        if not ue.DataTableFunctionLibrary.fill_data_table_from_json_string(table, json.dumps(rows), row_type):
            raise RuntimeError(f"Could not populate {asset_name}")

    return make(f"{BASE}/Data/{asset_name}", ue.DataTable, factory, initialize)


def names():
    return data_table("DT_Names", ue.DHNameRow.static_struct(), [
        {"Name": key, "DisplayName": value} for key, value in [
            ("Settlement", "Kessara"), ("Cantina", "Kupfermond"),
            ("Civilians", "Brunnenbund"), ("Patrol", "Aschewacht")]])


def bounties():
    return data_table("DT_Bounties", ue.DHBounty.static_struct(), [
        {"Name": "Job01", "Alias": "Rava Korr", "Location": "Settlement", "Faction": "Patrol", "Reward": 2800},
        {"Name": "Job02", "Alias": "Oren Vask", "Location": "Cantina", "Faction": "Civilians", "Reward": 1450},
        {"Name": "Job03", "Alias": "Tima Rell", "Location": "Settlement", "Faction": "Civilians", "Reward": 920},
    ])
