"""Open an exported character in Blender, with the parts of its look that GLB can't hold.

Blender runs this, not Python:

    blender --background --python tools/so3/assets/blender_scene.py -- model.glb [model.blend] [--clip anim_0000]

A GLB opens in Blender by itself, but it only has plain textures. This sets up
the rest from what the exporter left in the extras: reflections that follow the
camera, parts that glow or darken what's behind them, second textures, and
eyes that move with each animation. Then it saves a .blend file with
everything packed inside.
"""

import argparse
import json
from pathlib import Path
import struct
import sys
from tempfile import TemporaryDirectory

import bpy

TICKS_PER_SECOND = 60
GAMMA = 2.2
UV_NODE = "Eye movement"
REFLECTION_GROUP = "SO3 reflection"

# GS blending works out (A - B) * C + D for each pixel, with two bits to pick each.
SOURCE, BEHIND, ZERO = 0, 1, 2
BY_OWN_ALPHA, BY_BASE_ALPHA = 0, 1


def read_glb(path: Path) -> tuple[dict, bytes]:
    data = path.read_bytes()
    size, = struct.unpack_from("<I", data, 12)
    return json.loads(data[20:20 + size]), data[20 + size + 8:]


def load_image(document: dict, binary: bytes, texture: int):
    """Get a texture as a Blender image. The importer only loads ones it has a use for."""
    source = document["images"][document["textures"][texture]["source"]]
    found = bpy.data.images.get(source["name"])
    if found:
        return found
    view = document["bufferViews"][source["bufferView"]]
    start = view["byteOffset"]
    with TemporaryDirectory() as folder:
        path = Path(folder) / f"{source['name']}.png"
        path.write_bytes(binary[start:start + view["byteLength"]])
        image = bpy.data.images.load(str(path))
        image.name = source["name"]
        image.pack()
    return image


class Nodes:
    """A shorter way to build a node tree."""

    def __init__(self, tree):
        self.tree = tree

    def add(self, kind: str, label: str = "", **settings):
        node = self.tree.nodes.new(kind)
        node.label = label
        if label:
            node.name = label
        for name, value in settings.items():
            setattr(node, name, value)
        return node

    def link(self, output, target) -> None:
        self.tree.links.new(output, target)

    def math(self, operation: str, a, b=None):
        node = self.add("ShaderNodeMath", operation=operation)
        self._fill(node.inputs[0], a)
        if b is not None:
            self._fill(node.inputs[1], b)
        return node.outputs[0]

    def vector(self, operation: str, a, b=None, output: str = "Vector", scale=None):
        node = self.add("ShaderNodeVectorMath", operation=operation)
        self._fill(node.inputs[0], a)
        if b is not None:
            self._fill(node.inputs[1], b)
        if scale is not None:
            self._fill(node.inputs["Scale"], scale)
        return node.outputs[output]

    def mix(self, amount, a, b, blend: str = "MIX"):
        node = self.add("ShaderNodeMix", data_type="RGBA", blend_type=blend)
        self._fill(node.inputs[0], amount)
        self._fill(node.inputs[6], a)
        self._fill(node.inputs[7], b)
        return node.outputs[2]

    def _fill(self, target, value) -> None:
        if hasattr(value, "is_output"):
            self.link(value, target)
        else:
            target.default_value = value


def reflection_group():
    """Work out where on an environment texture a surface reflects, the way the game's vector unit code does."""
    group = bpy.data.node_groups.get(REFLECTION_GROUP)
    if group:
        return group
    group = bpy.data.node_groups.new(REFLECTION_GROUP, "ShaderNodeTree")
    group.interface.new_socket("UV", in_out="OUTPUT", socket_type="NodeSocketVector")
    nodes = Nodes(group)
    geometry = nodes.add("ShaderNodeNewGeometry")

    def to_camera(vector):
        node = nodes.add("ShaderNodeVectorTransform", vector_type="VECTOR", convert_from="WORLD", convert_to="CAMERA")
        nodes.link(vector, node.inputs[0])
        return node.outputs[0]

    normal, eye = to_camera(geometry.outputs["Normal"]), to_camera(geometry.outputs["Incoming"])
    facing = nodes.vector("DOT_PRODUCT", normal, eye, output="Value")
    twice = nodes.vector("SCALE", normal, scale=nodes.math("MULTIPLY", facing, 2.0))
    reflected = nodes.add("ShaderNodeSeparateXYZ")
    nodes.link(nodes.vector("SUBTRACT", twice, eye), reflected.inputs[0])
    # Camera space here has Z going into the picture, so the way back to the viewer is minus Z.
    toward = nodes.math("MAXIMUM", nodes.math("SUBTRACT", 1.0, reflected.outputs["Z"]), 0.0001)
    size = nodes.math("SQRT", nodes.math("MULTIPLY", toward, 8.0))
    combined = nodes.add("ShaderNodeCombineXYZ")
    for axis in ("X", "Y"):
        nodes.link(nodes.math("ADD", nodes.math("DIVIDE", reflected.outputs[axis], size), 0.5), combined.inputs[axis])
    output = nodes.add("NodeGroupOutput")
    nodes.link(combined.outputs[0], output.inputs[0])
    return group


def reflection_uv(nodes: Nodes):
    return nodes.add("ShaderNodeGroup", node_tree=reflection_group()).outputs[0]


def blend_parts(setting: int) -> tuple[int, int, int, int]:
    return setting & 3, setting >> 2 & 3, setting >> 4 & 3, setting >> 6 & 3


def add_second_pass(nodes: Nodes, second: dict, image, base_uv, color, base_alpha):
    """Draw the second texture over the first."""
    texture = nodes.add("ShaderNodeTexImage", "Second texture", image=image)
    uv = reflection_uv(nodes) if second["environment"] else base_uv
    if uv:
        nodes.link(uv, texture.inputs[0])
    plus, minus, amount, _ = blend_parts(second["gs_alpha"])
    strength = base_alpha if amount == BY_BASE_ALPHA else texture.outputs["Alpha"]
    if plus == SOURCE and minus == ZERO:
        return nodes.mix(strength, color, texture.outputs["Color"], "ADD")
    if plus == ZERO and minus == SOURCE:
        return nodes.mix(strength, color, texture.outputs["Color"], "SUBTRACT")
    return nodes.mix(strength, color, texture.outputs["Color"])


def finish_surface(nodes: Nodes, settings: dict, see_through: bool, color, alpha):
    """Choose the shader for how a part blends with what's behind it."""
    plus, minus, _, _ = blend_parts(settings["gs_alpha"])
    if settings["blended"] and not (plus == SOURCE and minus == BEHIND):
        clear = nodes.add("ShaderNodeBsdfTransparent")
        amount = nodes.vector("SCALE", color, scale=alpha)
        if plus == ZERO:
            # Blender can't subtract from what's behind, but letting less of it through looks close.
            nodes.link(nodes.vector("SUBTRACT", (1.0, 1.0, 1.0), amount), clear.inputs[0])
            return clear.outputs[0]
        if plus == BEHIND:
            brighter = nodes.math("ADD", alpha, 1.0)
            nodes.link(nodes.vector("SCALE", (1.0, 1.0, 1.0), scale=brighter), clear.inputs[0])
            return clear.outputs[0]
        glow = nodes.add("ShaderNodeEmission")
        nodes.link(amount, glow.inputs[0])
        both = nodes.add("ShaderNodeAddShader")
        nodes.link(clear.outputs[0], both.inputs[0])
        nodes.link(glow.outputs[0], both.inputs[1])
        return both.outputs[0]
    shader = nodes.add("ShaderNodeBsdfPrincipled")
    nodes.link(color, shader.inputs["Base Color"])
    shader.inputs["Roughness"].default_value = 1.0
    shader.inputs["Specular IOR Level"].default_value = 0.0
    if see_through:
        nodes.link(alpha, shader.inputs["Alpha"])
    return shader.outputs[0]


def build_material(material, source: dict, document: dict, binary: bytes, tinted: bool) -> None:
    settings = source["extras"]["so3"]
    material.use_nodes = True
    tree = material.node_tree
    tree.nodes.clear()
    nodes = Nodes(tree)
    vertex = nodes.add("ShaderNodeVertexColor", "Vertex color", layer_name="Color")
    color, alpha, base_uv = vertex.outputs["Color"], vertex.outputs["Alpha"], None
    base = source["pbrMetallicRoughness"].get("baseColorTexture")
    if base:
        texture = nodes.add("ShaderNodeTexImage", "Texture", image=load_image(document, binary, base["index"]))
        base_uv = nodes.add("ShaderNodeUVMap", uv_map="UVMap").outputs[0]
        if settings.get("environment"):
            base_uv = reflection_uv(nodes)
        elif "uv_offset" in settings:
            offset = nodes.add("ShaderNodeCombineXYZ", UV_NODE)
            base_uv = nodes.vector("ADD", base_uv, offset.outputs[0])
        nodes.link(base_uv, texture.inputs[0])
        color = nodes.vector("MULTIPLY", texture.outputs["Color"], color)
        alpha = nodes.math("MULTIPLY", texture.outputs["Alpha"], alpha)
    second = settings.get("second_pass")
    if second:
        color = add_second_pass(nodes, second, load_image(document, binary, second["image"]), base_uv, color, alpha)
    mode = source.get("alphaMode", "OPAQUE")
    if mode == "OPAQUE":
        alpha = 1.0
    if mode == "MASK":
        alpha = nodes.math("GREATER_THAN", alpha, source.get("alphaCutoff", 0.5))
    if tinted:
        # Animations change the color of a whole mesh at once, so that comes from the object.
        tint = nodes.add("ShaderNodeObjectInfo")
        color = nodes.vector("MULTIPLY", color, tint.outputs["Color"])
        alpha = nodes.math("MULTIPLY", alpha, tint.outputs["Alpha"])
    output = nodes.add("ShaderNodeOutputMaterial")
    nodes.link(finish_surface(nodes, settings, tinted or mode != "OPAQUE", color, alpha), output.inputs[0])
    material.surface_render_method = "BLENDED" if mode == "BLEND" else "DITHERED"
    material.use_backface_culling = False
    for index, node in enumerate(tree.nodes):
        node.location = (index % 6 * 220, -(index // 6) * 260)


def find_objects(document: dict) -> dict:
    """Match the GLB's mesh nodes with Blender's objects, which can get a number added to their name."""
    result = {}
    for index, node in enumerate(document["nodes"]):
        if "mesh" in node:
            mesh = document["meshes"][node["mesh"]]["name"]
            matches = [item for item in bpy.data.objects if item.type == "MESH"
                       and (item.name == node["name"] or item.name.rsplit(".", 1)[0] == node["name"]
                            or item.data.name == mesh)]
            if matches:
                result[index] = matches[0]
    return result


def find_slot(action, owner, name: str):
    return next((slot for slot in action.slots
                 if slot.name_display == name and slot.target_id_type in (owner.id_type, "UNSPECIFIED")), None)


def add_keys(action, owner, name: str, path: str, times: list, values: list, held: bool = False,
             index: int = 0) -> None:
    """Add one curve to an action.

    The name picks the slot, because every shader tree in Blender has the same name.
    """
    data = owner.animation_data or owner.animation_data_create()
    data.action = action
    data.action_slot = find_slot(action, owner, name) or action.slots.new(owner.id_type, name)
    if action.name not in data.nla_tracks:
        # The importer keeps every clip in a muted track, so the ones it didn't make go in the same way.
        track = data.nla_tracks.new()
        track.name = action.name
        track.mute = True
        strip = track.strips.new(action.name, 0, action)
        strip.action_slot = data.action_slot
    curve = action.fcurve_ensure_for_datablock(owner, path, index=index)
    curve.keyframe_points.clear()
    for time, value in zip(times, values):
        point = curve.keyframe_points.insert(time * TICKS_PER_SECOND, value)
        point.interpolation = "CONSTANT" if held else "LINEAR"


def add_other_tracks(document: dict) -> None:
    """Add the tracks glTF couldn't play to the actions the importer made."""
    objects = find_objects(document)
    for animation in document.get("animations", []):
        action = bpy.data.actions.get(animation["name"])
        if not action:
            continue
        for track in animation["extras"]["so3"]["tracks"]:
            item, times, values = objects.get(track["node"]), track["times"], track["values"]
            if not item:
                continue
            if track["path"] == "visible":
                hidden = [value <= 0 for value in values]
                add_keys(action, item, item.name, "hide_viewport", times, hidden, held=True)
                add_keys(action, item, item.name, "hide_render", times, hidden, held=True)
                continue
            if track["path"] == "color":
                for index in range(3):
                    add_keys(action, item, item.name, "color", times, [value[index] ** GAMMA for value in values],
                             index=index)
                continue
            if track["path"] == "opacity":
                add_keys(action, item, item.name, "color", times, values, index=3)
                continue
            if track["path"] != "uv_offset":
                # TODO: Move and swap textures too. Only a few effects and props do it.
                continue
            if track["axis"]:
                values = [-value for value in values]  # Blender's V runs up the image, and the game's runs down.
            for slot in item.material_slots:
                settings = slot.material.get("so3") if slot.material else None
                if settings and settings.get("uv_offset") == track["pair"]:
                    path = f'nodes["{UV_NODE}"].inputs[{track["axis"]}].default_value'
                    add_keys(action, slot.material.node_tree, slot.material.name, path, times, values)


def show_clip(name: str | None) -> None:
    """Make one animation the current one on everything it moves."""
    action = bpy.data.actions.get(name) if name else None
    if action is None:
        return
    owners = [(item, item.name) for item in [*bpy.data.objects, *bpy.data.shape_keys]]
    owners += [(material.node_tree, material.name) for material in bpy.data.materials if material.node_tree]
    for owner, label in owners:
        slot = find_slot(action, owner, label)
        data = owner.animation_data
        if data:
            data.action = None
            for track in data.nla_tracks:
                track.mute = True
        if slot:
            data = data or owner.animation_data_create()
            data.action = action
            data.action_slot = slot
    scene = bpy.context.scene
    scene.frame_start, scene.frame_end = 0, max(1, round(action.frame_range[1]))
    scene.frame_set(0)


def show_textures() -> None:
    """Have the 3D view open with textures instead of plain gray."""
    for screen in bpy.data.screens:
        for area in screen.areas:
            if area.type == "VIEW_3D":
                area.spaces.active.shading.type = "MATERIAL"


def open_model(path: Path, clip: str | None = None) -> dict:
    document, binary = read_glb(path)
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.context.scene.render.fps = TICKS_PER_SECOND
    bpy.ops.import_scene.gltf(filepath=str(path), bone_heuristic="BLENDER", guess_original_bind_pose=True)
    bpy.context.scene.view_settings.view_transform = "Standard"
    tinted = any(track["path"] in ("color", "opacity") for animation in document.get("animations", [])
                 for track in animation["extras"]["so3"]["tracks"])
    for source in document.get("materials", []):
        # Two materials can share a name, and then Blender numbers them. The settings tell them apart.
        for material in bpy.data.materials:
            same = material.name.rsplit(".", 1)[0] == source["name"] or material.name == source["name"]
            if same and "so3" in material and material["so3"].to_dict() == source["extras"]["so3"]:
                build_material(material, source, document, binary, tinted)
    add_other_tracks(document)
    names = [animation["name"] for animation in document.get("animations", [])]
    show_textures()
    show_clip(clip or (names[0] if names else None))
    return document


def main() -> None:
    parser = argparse.ArgumentParser(prog="blender_scene.py", description=__doc__)
    parser.add_argument("model", type=Path)
    parser.add_argument("output", type=Path, nargs="?", help="default: beside the model")
    parser.add_argument("--clip", help="the animation to start on; default the first")
    args = parser.parse_args(sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else [])
    open_model(args.model, args.clip)
    output = args.output or args.model.with_suffix(".blend")
    bpy.ops.file.pack_all()
    bpy.ops.wm.save_as_mainfile(filepath=str(output.resolve()))
    print(f"Saved {output}")


if __name__ == "__main__":
    main()
