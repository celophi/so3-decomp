"""Turn a character's scene and animations into a GLB file.

GLB is the single-file form of glTF 2.0, which Blender and most other 3D tools
can open. It covers meshes, bones, face shapes, and animations. What it has no
place for, like reflections and how parts blend with what's behind them, goes
in the "so3" extras of each material and animation, and blender_scene.py knows
what to do with those.
"""

from array import array
from dataclasses import asdict
import json
import math
import struct
import sys

from tools.so3.assets.src.animations import (
    AXIS_KINDS, COLOR, LINK_FOLLOW, MOVE, OPACITY, SHAPE_WEIGHT, STRETCH, TEXTURE_FRAME, TEXTURE_SHIFT,
    TICKS_PER_SECOND, TURN, UV_OFFSETS, VISIBILITY, Animation,
)
from tools.so3.assets.src.images import Image, png_file
from tools.so3.assets.src.links import Links, Pose, settle
from tools.so3.assets.src.scenes import KIND_MESH, KIND_NODE, KIND_ROOT, Material, Mesh, Scene
from tools.so3.assets.src.vectors import invert, move_point, multiply, normalized, subtract, cross, dot, turn

FLOAT, UNSIGNED_SHORT, UNSIGNED_INT = 5126, 5123, 5125
VERTICES, INDICES = 34962, 34963
LINEAR, REPEAT = 9729, 10497
ARRAY_TYPES = {FLOAT: "f", UNSIGNED_SHORT: "H", UNSIGNED_INT: "I"}
VALUE_COUNTS = {"SCALAR": 1, "VEC2": 2, "VEC3": 3, "VEC4": 4, "MAT4": 16}
MAX_JOINTS = 4
GAMMA = 2.2
# The game works in centimeters with Y down, and glTF in meters with Y up.
METERS = 0.01
# GS blend settings. The plain ones mix a part with what's behind it; others add, subtract, or brighten.
PLAIN_BLENDS = (0x44, 0x54)
BLEND_BY_BASE = 0x10  # Blend by the alpha already on screen instead of the part's own.
HALF_TURN = [0.0, 0.0, 1.0, 0.0]
# How long hair and cloth get to come to rest, in ticks.
SETTLE_TICKS = 240
CLIP_SETTLE_TICKS = 60
# How far a value can be off after I drop keys that sit between their neighbors.
MOVE_TOLERANCE = 0.005
TURN_TOLERANCE = 0.0004
OTHER_TOLERANCE = 0.0005


class GlbWriter:
    """Collects a glTF document and the binary data it points into."""

    def __init__(self):
        self.binary = bytearray()
        self.document = {
            "asset": {"version": "2.0", "generator": "so3-decomp"},
            "scene": 0, "scenes": [], "nodes": [], "meshes": [], "skins": [], "materials": [], "textures": [],
            "images": [], "samplers": [], "animations": [], "accessors": [], "bufferViews": [],
        }
        self._times = {}

    def add(self, section: str, value: dict) -> int:
        self.document[section].append(value)
        return len(self.document[section]) - 1

    def view(self, raw: bytes, target: int | None = None) -> int:
        self.binary.extend(bytes(-len(self.binary) % 4))
        view = {"buffer": 0, "byteOffset": len(self.binary), "byteLength": len(raw)}
        if target:
            view["target"] = target
        self.binary.extend(raw)
        return self.add("bufferViews", view)

    def values(self, rows: list, kind: str, component: int = FLOAT, target: int | None = None,
               bounds: bool = False) -> int:
        """Store a list of numbers or tuples, and return its accessor."""
        width = VALUE_COUNTS[kind]
        flat = array(ARRAY_TYPES[component], rows if width == 1 else [value for row in rows for value in row])
        if sys.byteorder == "big":
            flat.byteswap()
        accessor = {"bufferView": self.view(flat.tobytes(), target), "componentType": component,
                    "count": len(rows), "type": kind}
        if bounds:
            accessor["min"] = [min(flat[at::width]) for at in range(width)]
            accessor["max"] = [max(flat[at::width]) for at in range(width)]
        return self.add("accessors", accessor)

    def times(self, ticks: tuple) -> int:
        if ticks not in self._times:
            self._times[ticks] = self.values([tick / TICKS_PER_SECOND for tick in ticks], "SCALAR", bounds=True)
        return self._times[ticks]

    def finish(self) -> bytes:
        self.binary.extend(bytes(-len(self.binary) % 4))
        document = {key: value for key, value in self.document.items() if value != []}
        document["buffers"] = [{"byteLength": len(self.binary)}]
        text = json.dumps(document, separators=(",", ":")).encode("utf-8")
        text += b" " * (-len(text) % 4)
        size = 12 + 8 + len(text) + 8 + len(self.binary)
        return (struct.pack("<4sII", b"glTF", 2, size) + struct.pack("<I4s", len(text), b"JSON") + text
                + struct.pack("<I4s", len(self.binary), b"BIN\0") + bytes(self.binary))


def keep_keys(values: list, tolerance: float) -> list[int]:
    """Pick the keys that matter: the rest are close enough to a straight line between them."""
    last = len(values) - 1
    if all(abs(a - b) <= tolerance for value in values for a, b in zip(value, values[0])):
        return [0]
    kept, spans = {0, last}, [(0, last)]
    while spans:
        start, end = spans.pop()
        if end - start < 2:
            continue
        first, final = values[start], values[end]
        worst, where = tolerance, 0
        for at in range(start + 1, end):
            t = (at - start) / (end - start)
            off = max(abs(a + (b - a) * t - value) for a, b, value in zip(first, final, values[at]))
            if off > worst:
                worst, where = off, at
        if where:
            kept.add(where)
            spans += [(start, where), (where, end)]
    return sorted(kept)


def same_side(rotations: list) -> list:
    """Flip rotations where needed so each is next to the one before. Both signs mean the same rotation."""
    result = [rotations[0]]
    for rotation in rotations[1:]:
        if sum(a * b for a, b in zip(rotation, result[-1])) < 0:
            rotation = tuple(-value for value in rotation)
        result.append(rotation)
    return result


def linear_color(color: tuple) -> tuple:
    """glTF multiplies colors as light, but the game multiplies them as they'd show on a TV."""
    return (*(value ** GAMMA for value in color[:3]), color[3])


def reflection_uv(normal: tuple) -> tuple:
    """Where the front of the character reflects its environment texture.

    The game works this out for each frame from where the camera is. For
    something looking straight at a surface, it comes down to this.
    """
    length = math.sqrt(sum(value * value for value in normal)) or 1.0
    # Seen from the front, the character is upside down in its own space, which turns both of these around.
    return 0.5 - 0.5 * normal[0] / length, 0.5 + 0.5 * normal[1] / length


def triangles(part, normals: list, first: int) -> list[tuple]:
    """Split a part's strips into triangles, and face each one the way its normals point."""
    result, at = [], 0
    for length in part.strips:
        for step in range(length - 2):
            a, b, c = at + step, at + step + 1, at + step + 2
            if step & 1:
                a, b = b, a
            facing = cross(subtract(part.positions[b], part.positions[a]), subtract(part.positions[c], part.positions[a]))
            if not any(facing):
                continue
            if normals and sum(dot(facing, normals[corner]) for corner in (a, b, c)) < 0:
                a, b = b, a
            result.append((first + a, first + b, first + c))
        at += length
    return result


def face_normals(part) -> list:
    """Work out normals for a part that was stored without any."""
    sums = [(0.0, 0.0, 0.0)] * len(part.positions)
    for corners in triangles(part, [], 0):
        a, b, c = (part.positions[corner] for corner in corners)
        facing = cross(subtract(b, a), subtract(c, a))
        for corner in corners:
            sums[corner] = tuple(x + y for x, y in zip(sums[corner], facing))
    return [normalized(value) if any(value) else (0.0, 0.0, 1.0) for value in sums]


class ModelWriter:
    """Writes one character."""

    def __init__(self, scene: Scene, physics: bool = True):
        self.scene = scene
        self.glb = GlbWriter()
        self.notes = []
        self.file_pose = Pose(scene)
        self.pose = self.file_pose.copy()
        self.systems = [Links(scene, system, self.file_pose) for system in scene.link_systems] if physics else []
        settle(self.systems, self.pose, SETTLE_TICKS)
        self.images = {(image.name, image.ident): image
                       for mesh in scene.meshes for image in mesh.images.values()}
        self._textures = {}
        self._materials = {}
        self.nodes = {}
        self.mesh_nodes = {}
        self.binds = {}
        self.glb.add("samplers", {"magFilter": LINEAR, "minFilter": LINEAR, "wrapS": REPEAT, "wrapT": REPEAT})

    def write(self, name: str, extras: dict) -> None:
        document = self.glb.document
        self._add_nodes()
        root = self.glb.add("nodes", {"name": name, "rotation": HALF_TURN, "scale": [METERS] * 3,
                                      "children": [node for entry, node in self.nodes.items() if self._is_top(entry)],
                                      "extras": {"so3": extras | self._physics_notes()}})
        document["scenes"] = [{"nodes": [root]}]
        # The biggest mesh gets the say in how the bones sit when several disagree.
        for mesh in sorted(self.scene.meshes, key=lambda mesh: -mesh.vertex_count):
            if mesh.vertex_count:
                self._add_mesh(mesh, document["nodes"][root])

    def _is_top(self, entry: int) -> bool:
        parent = self.scene.entries[entry].parent
        return parent == entry or parent not in self.nodes  # The scene's own root is its own parent.

    def _physics_notes(self) -> dict:
        if not self.scene.link_systems:
            return {}
        names = [entry.name for entry in self.scene.entries]
        systems = []
        for system in self.scene.link_systems:
            systems.append({
                "name": system.name, "follow": system.follow, "force": system.force, "aims_last": system.aims_last,
                "shapes": [names[index] for index in system.shapes],
                "nodes": [asdict(node) | {"entry": names[node.entry],
                                          "collider": names[node.collider] if node.collider else None}
                          for node in system.nodes],
                "links": [asdict(link) for link in system.links],
            })
        colliders = {names[index]: {"parent": names[self.scene.entries[index].parent], **asdict(collider),
                                    **asdict(self.scene.entries[index].place)}
                     for index, collider in self.scene.colliders.items()}
        return {"link_systems": systems, "colliders": colliders}

    def _add_nodes(self) -> None:
        kept = {entry.index for entry in self.scene.entries
                if entry.kind in (KIND_ROOT, KIND_NODE) or (entry.kind == KIND_MESH and not entry.is_shadow)}
        for index in sorted(kept):
            entry = self.scene.entries[index]
            self.nodes[index] = self.glb.add("nodes", {
                "name": entry.name, "translation": self.pose.translations[index],
                "rotation": normalized(self.pose.rotations[index]), "scale": self.pose.scales[index],
            })
        nodes = self.glb.document["nodes"]
        for index, node in self.nodes.items():
            children = [self.nodes[child] for child in self.pose.children[index] if child in self.nodes]
            if children:
                nodes[node]["children"] = children

    def _find_image(self, mesh: Mesh, slot: int, palette: int) -> Image | None:
        found = mesh.images.get(slot) or self.images.get(mesh.borrowed_images.get(slot))
        return found.image(palette) if found else None

    def _texture(self, image: Image) -> int:
        key = image.name, image.ident, image.pixels
        if key not in self._textures:
            name = f"texture_{image.ident}"
            if any(name == other["name"] for other in self.glb.document["images"]):
                name += f"_{len(self._textures)}"
            source = self.glb.add("images", {"name": name, "mimeType": "image/png",
                                             "bufferView": self.glb.view(png_file(image))})
            self._textures[key] = self.glb.add("textures", {"source": source, "sampler": 0})
        return self._textures[key]

    def _material(self, mesh: Mesh, material: Material, see_through: bool) -> int:
        image = second = None
        if material.texture is not None:
            image = self._find_image(mesh, material.texture, material.palette)
            if image is None:
                self.notes.append(f"a part of {self.scene.entries[mesh.entry].name} uses a texture that isn't in a file")
        if material.second_texture is not None:
            second = self._find_image(mesh, material.second_texture, material.second_palette)
        key = (image and (image.ident, image.name, material.palette),
               second and (second.ident, second.name, material.second_palette), see_through,
               material.alpha, material.blended, material.lighting, material.environment, material.uv_offset,
               material.second_alpha, material.second_is_environment)
        if key in self._materials:
            return self._materials[key]

        surface = {"metallicFactor": 0.0, "roughnessFactor": 1.0}
        extras = {"blended": material.blended, "gs_alpha": material.alpha, "lighting": material.lighting}
        name = "color"
        if image:
            texture = self._texture(image)
            surface["baseColorTexture"] = {"index": texture}
            name = self.glb.document["images"][texture]["name"]
        if material.environment:
            extras["environment"] = True
            name += "_reflection"
        if material.uv_offset is not None:
            extras["uv_offset"] = material.uv_offset
            name += f"_moving_{material.uv_offset}"
        if second:
            extras["second_pass"] = {"image": self._texture(second), "gs_alpha": material.second_alpha,
                                     "environment": material.second_is_environment}
        if material.blended and material.alpha not in PLAIN_BLENDS:
            name += f"_blend_{material.alpha:02x}"
        value = {"name": name, "doubleSided": True, "pbrMetallicRoughness": surface, "extras": {"so3": extras}}
        kind = image.alpha_kind() if image else "opaque"
        if second and not material.blended and material.second_alpha & BLEND_BY_BASE:
            # Here the texture's alpha says how much of the second pass to let through.
            kind = "opaque"
        additive = material.blended and material.alpha not in PLAIN_BLENDS
        if see_through or additive or (material.blended and kind == "blend"):
            value["alphaMode"] = "BLEND"
        elif kind != "opaque":
            value.update(alphaMode="MASK", alphaCutoff=0.5)
        self._materials[key] = self.glb.add("materials", value)
        return self._materials[key]

    def _bind(self, mesh: Mesh) -> tuple[list, list]:
        """Work out where a skinned mesh's vertices sit with its bones at rest.

        Each mesh has its own idea of the resting pose, but Blender keeps a
        single one per skeleton. So the first mesh to use a bone decides, and
        the vertices of later ones are moved to match it.
        """
        world = self.file_pose.world(mesh.entry)
        moves = []
        for bone, inverse in zip(mesh.skin.bones, mesh.skin.inverse_binds):
            if bone not in self.binds:
                self.binds[bone] = multiply(world, invert(inverse))
            moves.append(multiply(self.binds[bone], inverse))
        blended = {}
        result = []
        for joints, weights in zip(mesh.skin.joints, mesh.skin.weights):
            key = joints, weights
            if key not in blended:
                blended[key] = tuple(
                    tuple(sum(weight * moves[joint][row][column] for joint, weight in zip(joints, weights))
                          for column in range(4)) for row in range(3))
            result.append(blended[key])
        inverses = [invert(self.binds[bone]) for bone in mesh.skin.bones]
        return result, inverses

    def _add_mesh(self, mesh: Mesh, root: dict) -> None:
        entry = self.scene.entries[mesh.entry]
        positions = [position for part in mesh.parts for position in part.positions]
        part_normals = [part.normals or face_normals(part) for part in mesh.parts]
        normals = [normal for group in part_normals for normal in group]
        moves = inverses = None
        if mesh.skin:
            moves, inverses = self._bind(mesh)
            positions = [move_point(move, value) for move, value in zip(moves, positions)]
            normals = [turn(move, value) for move, value in zip(moves, normals)]
        normals = [normalized(value) if any(value) else (0.0, 0.0, 1.0) for value in normals]

        uvs, at = [], 0
        for part in mesh.parts:
            count = len(part.positions)
            uvs += [reflection_uv(value) for value in normals[at:at + count]] if part.material.environment else part.uvs
            at += count
        attributes = {
            "POSITION": self.glb.values(positions, "VEC3", target=VERTICES, bounds=True),
            "NORMAL": self.glb.values(normals, "VEC3", target=VERTICES),
            "TEXCOORD_0": self.glb.values(uvs, "VEC2", target=VERTICES),
            "COLOR_0": self.glb.values([linear_color(color) for part in mesh.parts for color in part.colors],
                                       "VEC4", target=VERTICES),
        }
        if mesh.skin:
            attributes |= {
                "JOINTS_0": self.glb.values([row + (0,) * (MAX_JOINTS - len(row)) for row in mesh.skin.joints],
                                            "VEC4", UNSIGNED_SHORT, VERTICES),
                "WEIGHTS_0": self.glb.values([row + (0.0,) * (MAX_JOINTS - len(row)) for row in mesh.skin.weights],
                                             "VEC4", target=VERTICES),
            }

        targets = []
        for shape in mesh.shapes:
            offsets = [(0.0, 0.0, 0.0)] * len(positions)
            for vertex, offset in shape.offsets.items():
                offsets[vertex] = turn(moves[vertex], offset) if moves else offset
            targets.append({"POSITION": self.glb.values(offsets, "VEC3", target=VERTICES, bounds=True)})

        corners, first = {}, 0
        for part, group in zip(mesh.parts, part_normals):
            see_through = part.material.blended and min(color[3] for color in part.colors) < 0.98
            material = self._material(mesh, part.material, see_through)
            corners.setdefault(material, []).extend(triangles(part, group, first))
            first += len(part.positions)
        primitives = []
        for material, faces in corners.items():
            if faces:
                indices = self.glb.values([corner for face in faces for corner in face], "SCALAR", UNSIGNED_INT, INDICES)
                primitives.append({"attributes": attributes, "indices": indices, "material": material}
                                  | ({"targets": targets} if targets else {}))
        if not primitives:
            return
        value = {"name": entry.name, "primitives": primitives}
        if targets:
            value |= {"weights": [0.0] * len(targets),
                      "extras": {"targetNames": [f"shape_{shape.ident}" for shape in mesh.shapes]}}
        index = self.glb.add("meshes", value)

        if mesh.skin:
            # The vertices already follow the bones, so this hangs off the top instead of its own entry.
            joints = [self.nodes.get(bone) for bone in mesh.skin.bones]
            skin = self.glb.add("skins", {"joints": joints, "inverseBindMatrices": self.glb.values(
                [[row[column] for column in range(4) for row in (*matrix, (0.0, 0.0, 0.0, 1.0))]
                 for matrix in inverses], "MAT4")})
            node = self.glb.add("nodes", {"name": f"{entry.name}_mesh", "mesh": index, "skin": skin})
            root["children"].append(node)
        elif entry.offset.is_identity():
            node = self.nodes[mesh.entry]
            self.glb.document["nodes"][node]["mesh"] = index
        else:
            node = self.glb.add("nodes", {"name": f"{entry.name}_mesh", "mesh": index,
                                          "translation": entry.offset.translation,
                                          "rotation": normalized(entry.offset.rotation), "scale": entry.offset.scale})
            self.glb.document["nodes"][self.nodes[mesh.entry]].setdefault("children", []).append(node)
        self.mesh_nodes[mesh.entry] = node

    def add_animation(self, name: str, animation: Animation) -> bool:
        """Write one animation, with hair and cloth moved along with it. False if it has nothing for this character."""
        by_name = {}
        for index in self.nodes:
            by_name.setdefault(self.scene.entries[index].name, []).append(index)
        tracks = [(entry, track) for node, found in animation.nodes.items()
                  for entry in by_name.get(node, []) for track in found]
        if not tracks:
            return False
        ticks = max(1, math.ceil(animation.length))
        placed = [(entry, track) for entry, track in tracks if track.kind in (MOVE, TURN, STRETCH, *AXIS_KINDS)]
        follows = [(system, track) for system in self.systems
                   for track in animation.nodes.get(system.system.name, []) if track.kind == LINK_FOLLOW]
        recorded = self._play(animation, placed, follows, ticks)

        output = {"name": name, "channels": [], "samplers": []}
        for (entry, path), values in recorded.items():
            if path == "rotation":
                values = same_side([normalized(value) for value in values])
            tolerance = {"rotation": TURN_TOLERANCE, "translation": MOVE_TOLERANCE}.get(path, OTHER_TOLERANCE)
            self._add_channel(output, self.nodes[entry], path, values, "VEC4" if path == "rotation" else "VEC3", tolerance)
        self._add_shapes(output, tracks, ticks)

        extras = {"ticks": animation.length, "tracks": self._other_tracks(tracks, ticks)}
        if animation.unread:
            extras["unread_track_kinds"] = animation.unread
        output["extras"] = {"so3": extras}
        if output["channels"]:
            self.glb.add("animations", output)
        return bool(output["channels"])

    def _play(self, animation: Animation, placed: list, follows: list, ticks: int) -> dict:
        """Step through an animation, and return the path of every bone that it or the physics moves."""
        pose = self.pose.copy()
        moved = {(entry, {MOVE: "translation", TURN: "rotation", STRETCH: "scale"}[AXIS_KINDS.get(track.kind, track.kind)])
                 for entry, track in placed}
        for system in self.systems:
            turned, slid = system.driven_entries()
            moved |= {(entry, "rotation") for entry in turned if entry in self.nodes}
            moved |= {(entry, "translation") for entry in slid if entry in self.nodes}

        def show(tick: float) -> None:
            for entry, track in placed:
                value = track.sample(tick)
                if track.kind == TURN:
                    pose.rotations[entry] = value
                    continue
                values = pose.translations if AXIS_KINDS.get(track.kind, track.kind) == MOVE else pose.scales
                if track.kind in AXIS_KINDS:
                    current = list(values[entry])
                    current[min(track.axis, 2)] = value[0]
                    value = tuple(current)
                values[entry] = value
            pose.forget_worlds()
            for system, track in follows:
                system.follow = track.sample(tick)[0]

        for system in self.systems:
            system.follow = system.system.follow
        if self.systems:
            show(0)
            for system in self.systems:
                system.restart(pose)
            for _ in range(CLIP_SETTLE_TICKS):
                show(0)
                settle(self.systems, pose, 1)
            if self._loops(placed, animation.length):
                # Once through first, so the hair is already moving when it starts and the loop has no jump.
                for tick in range(ticks):
                    show(tick)
                    settle(self.systems, pose, 1)
        result = {key: [] for key in sorted(moved)}
        for tick in range(ticks + 1):
            show(min(tick, animation.length))
            settle(self.systems, pose, 1)
            for (entry, path), values in result.items():
                values.append({"translation": pose.translations, "rotation": pose.rotations,
                               "scale": pose.scales}[path][entry])
        return result

    @staticmethod
    def _loops(placed: list, length: float) -> bool:
        for _, track in placed:
            start, end = track.sample(0), track.sample(length)
            if track.kind == TURN:
                if abs(sum(a * b for a, b in zip(start, end))) < 0.999:
                    return False
            elif max(abs(a - b) for a, b in zip(start, end)) > 1.0:
                return False
        return True

    def _add_channel(self, output: dict, node: int, path: str, values: list, kind: str, tolerance: float) -> None:
        kept = keep_keys(values, tolerance)
        rows = [values[at] for at in kept]
        if kind == "SCALAR":
            rows = [value for row in rows for value in row]
        output["samplers"].append({"input": self.glb.times(tuple(kept)), "output": self.glb.values(rows, kind),
                                   "interpolation": "LINEAR"})
        output["channels"].append({"sampler": len(output["samplers"]) - 1, "target": {"node": node, "path": path}})

    def _add_shapes(self, output: dict, tracks: list, ticks: int) -> None:
        for mesh in self.scene.meshes:
            if not mesh.shapes or mesh.entry not in self.mesh_nodes:
                continue
            found = {track.binding[0]: track for entry, track in tracks
                     if entry == mesh.entry and track.kind == SHAPE_WEIGHT and track.binding}
            if not found:
                continue
            rows = []
            for tick in range(ticks + 1):
                row = []
                for shape in mesh.shapes:
                    lowest, highest = shape.limits
                    value = found[shape.ident].sample(tick)[0] if shape.ident in found else 0.0
                    row.append(min(max(value, lowest), highest) / (highest or 100.0))
                rows.append(tuple(row))
            self._add_channel(output, self.mesh_nodes[mesh.entry], "weights", rows, "SCALAR", OTHER_TOLERANCE)

    def _other_tracks(self, tracks: list, ticks: int) -> list[dict]:
        """List the tracks glTF can't play, for tools that can do something with them."""
        names = {VISIBILITY: "visible", COLOR: "color", OPACITY: "opacity", TEXTURE_SHIFT: "texture_shift",
                 TEXTURE_FRAME: "texture_frame"} | dict.fromkeys(UV_OFFSETS, "uv_offset")
        result = []
        for entry, track in tracks:
            if track.kind not in names or entry not in self.mesh_nodes:
                continue
            if track.kind == VISIBILITY:
                times, values = track.times, [key[0] for key in track.keys]
            else:
                values = [track.sample(tick) for tick in range(ticks + 1)]
                times = keep_keys(values, OTHER_TOLERANCE)
                values = [values[at] for at in times]
            if track.binding and not any(value for row in values for value in row):
                # Nearly every clip has these, and nearly all of them do nothing.
                continue
            value = {"path": names[track.kind], "node": self.mesh_nodes[entry],
                     "times": [time / TICKS_PER_SECOND for time in times],
                     "values": [row[0] if len(row) == 1 else list(row) for row in values]}
            if track.kind in UV_OFFSETS:
                value["pair"], value["axis"] = divmod(track.kind - UV_OFFSETS[0], 2)
            if track.binding:
                value |= {"texture": track.binding[1], "axis": track.axis}
            result.append(value)
        return result

    def finish(self) -> bytes:
        return self.glb.finish()
