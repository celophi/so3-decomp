"""Read a character's scene file: its skeleton, meshes, textures, face shapes, and hair and cloth links.

A scene file is a chain of chunks, with their four-letter names stored
backwards. The FSS chunk describes the scene as a list of entries. Each entry
has a parent, a position, and a kind, and most kinds point at more data in one
of the other chunks. The game reads all this in LibScene, and draws the meshes
with LibModel, which is where most of the layouts here come from.

Everything is in the game's own space: Y points down, and a unit is about a
centimeter.
"""

from dataclasses import dataclass, field, replace
import struct

from tools.so3.assets.src.images import Texture, decode_image
from tools.so3.assets.src.vectors import NO_ROTATION, normalized
from tools.so3.formats import FormatError, require

CHUNK_HEADER = 16
SCENE_CHUNK = b"FSS\0"
MESH_CHUNK = b"FPS\0"

# Scene blocks, by type. The scene ends with SCENE_END.
SCENE_END = 1
SCENE_COUNT = 2
SCENE_ENTRIES = 3
# The other blocks set up lights, cameras, and screen effects. This is how many words to skip for each.
SCENE_BLOCK_WORDS = {4: 8, 6: 64, 7: 1, 8: 5, 9: 5, 10: 1, 11: 1}

# Entry kinds.
KIND_ROOT = 0
KIND_MESH = 1
KIND_NODE = 9
KIND_LINKS = 23
KIND_CAPSULE = 24
KIND_SPHERE = 25
KIND_PLANE = 26
KIND_BOX = 30
KIND_SKIN = 64
KIND_SHAPE = 65
# These have a place in the scene, so they become nodes.
PLACED_KINDS = (KIND_ROOT, KIND_MESH, KIND_NODE, KIND_CAPSULE, KIND_SPHERE, KIND_PLANE, KIND_BOX)

ENTRY_HEADER = struct.Struct("<HHiihBB")
ENTRY_SOURCE = 0x18
ENTRY_FLAGS = 0x1C
SHADOW_FLAGS = 0x4080
ENTRY_ROTATION = 0x24
ENTRY_TRANSLATION = 0x34
ENTRY_SCALE = 0x44
ENTRY_OFFSET_ROTATION = 0x54
ENTRY_OFFSET_TRANSLATION = 0x64
ENTRY_OFFSET_SCALE = 0x74
ENTRY_FIXED_SIZE = 0x8C
NAME_SIZE = 16

# Offsets in a mesh, and in the part records that follow its header.
MESH_IMAGES = 0x08
MESH_PART_COUNT = 0x34
MESH_IMAGE_COUNT = 0x40
MESH_PARTS = 0x60
# Where an image record keeps its image. Any other value borrows one from another mesh.
IMAGE_HERE = 0
IMAGE_AT_OFFSET = 4
PART_SIZE = 0x04
PART_FLAGS = 0x14
PART_PARAMETERS = 0x24
PART_MARKERS = 0x2C
PART_MATERIAL = 0x40
OWN_MATERIAL = 1
# Offsets in a part's material.
MATERIAL_ALPHA = 0x20
MATERIAL_LIGHTING = 0x24
MATERIAL_TAG = 0x64
MATERIAL_HAS_SECOND = 0x84
MATERIAL_TEXTURE = 0x88
MATERIAL_PALETTE = 0x8C
MATERIAL_SECOND_ALPHA = 0x90
MATERIAL_SECOND_TEXTURE = 0xE8
MATERIAL_SECOND_PALETTE = 0xEC
# The GS primitive settings sit at bit 15 of the tag.
TAG_PRIMITIVE_SHIFT = 15
PRIMITIVE_TEXTURED = 0x10
PRIMITIVE_BLENDED = 0x40
# Parts list up to four extra steps for the vector unit to run on their vertices,
# and where in its memory it can find the settings for each.
MARKER_SECOND_PASS = 22
MARKER_ENVIRONMENT = 26
MARKER_MOVE_UV = 48

# Commands to the PS2's vector unit interface (VIF), and what each is followed by.
VIF_STROW, VIF_STCOL, VIF_STMASK = 0x30, 0x31, 0x20
VIF_EXTRA = {VIF_STMASK: 4, VIF_STROW: 16, VIF_STCOL: 16}
VIF_STCYCL = 0x01
VIF_UNPACK = 0x60
# A part's first four arrays go below this address. They're settings, not vertices.
VERTEX_ADDRESS = 0x15
UV_SCALE = 4096.0
NORMAL_SCALE = 4096.0
POSITION_SCALE = 16.0

MAX_COUNT = 1 << 16


@dataclass
class Transform:
    translation: tuple = (0.0, 0.0, 0.0)
    rotation: tuple = NO_ROTATION
    scale: tuple = (1.0, 1.0, 1.0)

    def is_identity(self) -> bool:
        return (max(map(abs, self.translation + self.rotation[:3])) < 1e-4
                and max(abs(value - 1) for value in self.scale) < 1e-4)


@dataclass
class Entry:
    index: int
    name: str
    parent: int
    kind: int
    position: int  # Where its data is in the file.
    place: Transform
    offset: Transform  # Moves what the entry draws, but not its children.
    source: int = 0  # The entry whose mesh this one shares, if it has none of its own.
    is_shadow: bool = False


@dataclass(frozen=True)
class Material:
    """How a part is drawn. Texture slots are the mesh's own, or None for a part with only vertex colors."""
    texture: int | None
    alpha: int
    blended: bool
    lighting: int
    environment: bool = False
    # Which pair of the model's four animated texture offsets moves this part's texture.
    uv_offset: int | None = None
    palette: int = 0
    second_texture: int | None = None
    second_palette: int = 0
    second_alpha: int = 0
    second_is_environment: bool = False


@dataclass
class Part:
    material: Material
    strips: list
    positions: list
    normals: list
    uvs: list
    colors: list  # Red, green, blue, alpha. 1.0 leaves a texture as it is.


@dataclass
class Skin:
    bones: tuple
    inverse_binds: list
    joints: list  # For each vertex, up to four indices into bones.
    weights: list


@dataclass
class Shape:
    """A face shape: how far each vertex moves at full weight."""
    ident: int
    limits: tuple
    offsets: dict


@dataclass
class Mesh:
    entry: int
    parts: list
    images: dict
    # Texture slots that use an image from somewhere else, as the image's name and ID.
    borrowed_images: dict = field(default_factory=dict)
    skin: Skin | None = None
    shapes: list = field(default_factory=list)

    @property
    def vertex_count(self) -> int:
        return sum(len(part.positions) for part in self.parts)


@dataclass
class LinkNode:
    entry: int
    collider: int
    weight: float
    radius: float
    follow: float
    damping: float
    ease: float
    fixed: bool
    has_gravity: bool
    has_damping: bool
    eases: bool
    hits_ground: bool
    resets: bool
    has_force: bool


@dataclass
class Link:
    node: int
    target: int
    stiffness: float
    radius: float
    trim_start: float
    trim_end: float
    soft: bool
    collides: bool
    has_offset: bool
    squashed: bool
    offset: tuple = (0.0, 0.0, 0.0)
    squash: tuple = (0.0, 0.0, 0.0)


@dataclass
class LinkSystem:
    """Hair or cloth: points joined by links, which the game moves around each frame."""
    name: str
    follow: float
    force: tuple
    nodes: list
    links: list
    shapes: tuple
    aims_last: bool


@dataclass
class Collider:
    kind: int
    size: tuple  # A capsule's radius and length, a sphere's radius, or a box's half sizes.
    friction: float


@dataclass
class Scene:
    entries: list
    meshes: list
    link_systems: list
    colliders: dict


class Reader:
    def __init__(self, data: bytes):
        self.data = data

    def unpack(self, layout: str, offset: int) -> tuple:
        try:
            return struct.unpack_from("<" + layout, self.data, offset)
        except struct.error as error:
            raise FormatError(f"scene data ends inside a record at {offset:#x}") from error

    def one(self, layout: str, offset: int):
        return self.unpack(layout, offset)[0]


def find_chunk(data: bytes, name: bytes) -> int:
    """Follow the chain of chunks to the first with this name."""
    offset = 0
    while True:
        require(offset + CHUNK_HEADER <= len(data), "chunk chain exceeds file")
        if data[offset:offset + 4] == name:
            return offset
        step, = struct.unpack_from("<I", data, offset + 12)
        require(step >= CHUNK_HEADER, f"missing {name[::-1].strip(bytes(1)).decode('ascii')} chunk")
        offset += step


def file_rotation(stored: tuple) -> tuple:
    """The game stores rotations the opposite way round from glTF and Blender."""
    return -stored[0], -stored[1], -stored[2], stored[3]


def _entry_name(raw: bytes) -> str:
    name = raw[:NAME_SIZE].split(b"\0", 1)[0]
    return name.decode("ascii", errors="replace").strip()


def _read_entry(reader: Reader, offset: int, index: int) -> tuple[Entry, int]:
    size, name_at, parent, position, _, _, kind = ENTRY_HEADER.unpack_from(reader.data, offset)
    require(size >= ENTRY_FIXED_SIZE and offset + size <= len(reader.data), "invalid scene entry size")
    require(-1 <= parent < MAX_COUNT, "invalid scene entry parent")
    place = Transform(reader.unpack("3f", offset + ENTRY_TRANSLATION),
                      file_rotation(reader.unpack("4f", offset + ENTRY_ROTATION)),
                      reader.unpack("3f", offset + ENTRY_SCALE))
    moved = Transform(reader.unpack("3f", offset + ENTRY_OFFSET_TRANSLATION),
                      file_rotation(reader.unpack("4f", offset + ENTRY_OFFSET_ROTATION)),
                      reader.unpack("3f", offset + ENTRY_OFFSET_SCALE))
    name = _entry_name(reader.data[offset + name_at:offset + size]) or f"entry_{index}"
    if kind == KIND_ROOT:
        # The game never uses the root's own position, and the file has zeros there.
        place, moved = Transform(), Transform()
    source, flags = reader.unpack("2I", offset + ENTRY_SOURCE)
    # Some shadows are missing the flag, but they all have the name, or nearly.
    is_shadow = bool(flags & SHADOW_FLAGS) or name.upper().startswith(("SHAD", "SAHD"))
    return Entry(index, name, parent, kind, position, place, moved, source, is_shadow), size


def _read_entries(reader: Reader) -> list[Entry]:
    cursor = find_chunk(reader.data, SCENE_CHUNK) + CHUNK_HEADER
    count = 0
    while True:
        block = reader.one("I", cursor)
        cursor += 4
        if block == SCENE_END:
            return []
        if block == SCENE_COUNT:
            count = reader.one("I", cursor + 4)
            require(count < MAX_COUNT, "too many scene entries")
            cursor += 8
        elif block == SCENE_ENTRIES:
            break
        else:
            require(block in SCENE_BLOCK_WORDS, f"unknown scene block {block}")
            cursor += 4 * SCENE_BLOCK_WORDS[block]
    entries = []
    for index in range(count):
        require(cursor + ENTRY_FIXED_SIZE <= len(reader.data), "truncated scene entry")
        entry, size = _read_entry(reader, cursor, index)
        entries.append(entry)
        cursor += size
    for entry in entries:
        require(entry.parent < count, "scene entry has a missing parent")
    return entries


def _read_uploads(reader: Reader, offset: int, end: int):
    """Go through a part's VIF commands, and list what each one sends to the vector unit.

    Each upload comes back as its address there, its values per vertex, its
    bits per value, how many vertices it's for, and where it is in the file.
    A cycle setting comes back as None, since it marks a change of layout.
    """
    while offset < end:
        word = reader.one("I", offset)
        command, count = word >> 24 & 0x7F, word >> 16 & 0xFF
        offset += 4
        if command >= VIF_UNPACK:
            values, bits = (command >> 2 & 3) + 1, 32 >> (command & 3)
            yield word & 0x3FF, values, bits, count, offset
            offset += (bits * values * count + 31) // 32 * 4
        else:
            if command == VIF_STCYCL:
                yield None
            offset += VIF_EXTRA.get(command, 0)


def _read_arrays(reader: Reader, offset: int, end: int) -> list[tuple[int, int, list]]:
    """Collect a part's vertex arrays: the values per vertex, the bits per value, and the values."""
    arrays = []
    for upload in _read_uploads(reader, offset, end):
        if upload is None:
            if len(arrays) > 1:
                break
            continue
        address, values, bits, count, at = upload
        if address >= VERTEX_ADDRESS:
            require(bits in (8, 16, 32), "unsupported vertex format")
            raw = reader.unpack(f"{count * values}{ {8: 'B', 16: 'h', 32: 'f'}[bits]}", at)
            arrays.append((values, bits, [raw[first:first + values] for first in range(0, len(raw), values)]))
    return arrays


def _read_colors(values: int, raw: list, textured: bool) -> list[tuple]:
    # The GS multiplies a texture by the color over 128, but draws a plain color as it is.
    full = 128 if textured else 255
    if values == 1:
        return [(gray[0] / full,) * 3 + (1.0,) for gray in raw]
    if values == 3:
        return [(r / full, g / full, b / full, 1.0) for r, g, b in raw]
    return [(r / full, g / full, b / full, min(a / 128, 1.0)) for r, g, b, a in raw]


def _read_part(reader: Reader, offset: int, end: int, material: Material) -> Part:
    arrays = _read_arrays(reader, offset, end)
    require(len(arrays) >= 4, "part is missing vertex arrays")
    strips = [length for length, in arrays[0][2]] if arrays[0][0] == 1 else []
    normal_values, normal_bits, normals = arrays[1]
    position_bits, positions = arrays[-1][1:]
    uvs, colors = [], []
    for values, bits, raw in arrays[2:-1]:
        if values == 2 and bits == 16:
            uvs = [(u / UV_SCALE, v / UV_SCALE) for u, v in raw]
        elif bits == 8:
            colors = _read_colors(values, raw, material.texture is not None)
    scale = 1.0 if position_bits == 32 else POSITION_SCALE
    positions = [(p[0] / scale, p[1] / scale, p[2] / scale) for p in positions]
    require(sum(strips) == len(positions) == len(colors), "part vertex counts disagree")
    if normal_values >= 3 and len(normals) == len(positions):
        scale = 1.0 if normal_bits == 32 else NORMAL_SCALE
        normals = [normalized((n[0] / scale, n[1] / scale, n[2] / scale)) for n in normals]
    else:
        normals = []
    return Part(material, strips, positions, normals, uvs or [(0.0, 0.0)] * len(positions), colors)


def _read_material(reader: Reader, record: int) -> Material:
    start = record + PART_MATERIAL
    primitive = reader.one("I", start + MATERIAL_TAG) >> TAG_PRIMITIVE_SHIFT
    textured = primitive & PRIMITIVE_TEXTURED
    has_second = reader.one("I", start + MATERIAL_HAS_SECOND)
    return Material(
        texture=reader.one("I", start + MATERIAL_TEXTURE) if textured else None,
        alpha=reader.one("I", start + MATERIAL_ALPHA) & 0xFF,
        blended=bool(primitive & PRIMITIVE_BLENDED),
        lighting=reader.one("I", start + MATERIAL_LIGHTING),
        palette=reader.one("I", start + MATERIAL_PALETTE) if textured else 0,
        second_texture=reader.one("I", start + MATERIAL_SECOND_TEXTURE) if has_second else None,
        second_palette=reader.one("I", start + MATERIAL_SECOND_PALETTE) if has_second else 0,
        second_alpha=reader.one("I", start + MATERIAL_SECOND_ALPHA) & 0xFF if has_second else 0,
    )


def _with_markers(reader: Reader, record: int, material: Material) -> Material:
    """Add what this part's extra vertex steps do to its material."""
    markers = reader.unpack("4H", record + PART_MARKERS)
    parameters = reader.unpack("4H", record + PART_PARAMETERS)
    offset = None
    if MARKER_MOVE_UV in markers:
        address, offset = parameters[markers.index(MARKER_MOVE_UV)], 0
        end = record + reader.one("h", record + PART_SIZE)
        for upload in _read_uploads(reader, record + PART_MATERIAL, end):
            if upload and upload[0] == address and upload[2] == 32:
                # TODO: I got the pair from the code that adds it, but haven't watched it move in the running game.
                offset = reader.one("I", upload[4]) & 1
    return replace(material, environment=MARKER_ENVIRONMENT in markers and material.texture is not None,
                   uv_offset=offset, second_is_environment=MARKER_SECOND_PASS in markers)


def _read_images(reader: Reader, start: int, count: int) -> tuple[dict[int, Texture], dict[int, tuple]]:
    images, borrowed = {}, {}
    first = reader.one("I", start + MESH_IMAGES)
    if not first:
        return images, borrowed
    record = start + first
    for _ in range(count):
        following, storage, index = reader.unpack("Ihh", record)
        if storage == IMAGE_HERE:
            images[index] = decode_image(reader.data, record + 0x40)
        elif storage == IMAGE_AT_OFFSET:
            images[index] = decode_image(reader.data, record + reader.one("i", record + 0x28))
        else:
            borrowed[index] = reader.unpack("2I", record + 8)
        if not following:
            break
        record = start + following
    return images, borrowed


def _read_mesh(reader: Reader, entry: Entry, entries: list) -> Mesh:
    position = entry.position
    if reader.data[position:position + 4] != MESH_CHUNK:
        require(entry.source < len(entries), "mesh entry has no mesh")
        position = entries[entry.source].position
        require(reader.data[position:position + 4] == MESH_CHUNK, "mesh entry has no mesh")
    start = position + CHUNK_HEADER
    count = reader.one("I", start + MESH_PART_COUNT)
    require(count < MAX_COUNT, "too many mesh parts")
    parts, material, record = [], None, start + MESH_PARTS
    for _ in range(count):
        size = reader.one("h", record + PART_SIZE)
        require(size > PART_MATERIAL and record + size <= len(reader.data), "invalid mesh part size")
        if reader.one("H", record + PART_FLAGS) & OWN_MATERIAL:
            material = _read_material(reader, record)
        require(material is not None, "first mesh part has no material")
        parts.append(_read_part(reader, record + PART_MATERIAL, record + size, _with_markers(reader, record, material)))
        record += size
    return Mesh(entry.index, parts, *_read_images(reader, start, reader.one("I", start + MESH_IMAGE_COUNT)))


def _read_skin(reader: Reader, position: int, mesh: Mesh, entry_count: int) -> Skin:
    start = position + CHUNK_HEADER
    count, records = reader.unpack("II", start + 4)
    require(0 < count < MAX_COUNT, "invalid skin bone count")
    bones = reader.unpack(f"{count}I", start + 16)
    require(max(bones) < entry_count, "skin uses a missing bone")
    values = reader.unpack(f"{count * 12}f", start + 16 + count * 4)
    # Stored as four columns of three.
    binds = [tuple(tuple(values[bone * 12 + column * 3 + row] for column in range(4)) for row in range(3))
             for bone in range(count)]
    joints, weights = [], []
    record = start + records
    for part in mesh.parts:
        size, vertices, _, single = reader.unpack("3HB", record)
        while not vertices and size:
            # Some skins have empty records between the real ones.
            record += size
            size, vertices, _, single = reader.unpack("3HB", record)
        require(vertices == len(part.positions), "skin and mesh vertex counts disagree")
        bone_at, weight_at = (record + offset for offset in reader.unpack("II", record + 8))
        for vertex in range(len(part.positions)):
            used = 1 if single else min(reader.one("B", record + 16 + vertex), 3) + 1
            raw = reader.unpack(f"{used}B", bone_at)
            # The first is an address in the vector unit's memory, the rest are plain numbers.
            chosen = (raw[0] // 4 - 4, *raw[1:])
            require(0 <= min(chosen) and max(chosen) < count, "vertex uses a missing bone")
            share = (1.0,) if single else reader.unpack(f"{used}f", weight_at)
            total = sum(share) or 1.0
            joints.append(chosen)
            weights.append(tuple(value / total for value in share))
            bone_at += used
            weight_at += 4 * used
        record += size
    return Skin(bones, binds, joints, weights)


def _read_shape(reader: Reader, position: int, mesh: Mesh) -> Shape:
    start = position + CHUNK_HEADER
    ident, bits, _, records, _, _, lowest, highest = reader.unpack("iIIiIfff", start)
    words = reader.unpack(f"{(bits + 31) // 32}I", start + 32)
    offsets, first, record = {}, 0, start + records
    for index, part in enumerate(mesh.parts):
        if index < bits and words[index // 32] >> (index % 32) & 1:
            count, _, size = reader.unpack("3I", record)
            for moved in range(count):
                x, y, z, vertex = reader.unpack("3f16xi", record + 16 + moved * 32)[:4]
                require(0 <= vertex < len(part.positions), "face shape moves a missing vertex")
                offsets[first + vertex] = x, y, z
            record += size
        first += len(part.positions)
    full = highest or 100.0
    # The file has the movement for a weight of one, and weights usually run to 100.
    return Shape(ident, (lowest, highest),
                 {vertex: (x * full, y * full, z * full) for vertex, (x, y, z) in offsets.items()})


def _read_links(reader: Reader, entry: Entry, entry_count: int) -> LinkSystem:
    cursor = entry.position + CHUNK_HEADER
    follow, *force, node_count, link_count, shape_count, aims_last, has_owner = reader.unpack("4f3h2B", cursor)
    require(min(node_count, link_count, shape_count) >= 0, "invalid link system")
    cursor += 0x18 + (4 if has_owner else 0)
    nodes = []
    for _ in range(node_count):
        place, collider, weight, radius, pull, damping, ease = reader.unpack("2I5f", cursor)
        fixed, gravity, damped, eases, ground, _, resets, forced = reader.unpack("8B", cursor + 28)
        require(place < entry_count and collider < entry_count, "link node uses a missing entry")
        nodes.append(LinkNode(place, collider, weight, radius, pull, damping, ease, *(
            bool(value) for value in (fixed, gravity, damped, eases, ground, resets, forced))))
        cursor += 36
    extended = bool(link_count) and reader.one("B", cursor + 26)
    links = []
    for _ in range(link_count):
        node, target, stiffness, radius, start, end = reader.unpack("2i4f", cursor)
        soft, collides, _, flags = reader.unpack("4B", cursor + 24)
        require(0 <= node < node_count and 0 <= target < node_count, "link joins a missing node")
        link = Link(node, target, stiffness, radius, start, end, bool(soft), bool(collides), False, False)
        cursor += 28
        if extended:
            link.has_offset, link.squashed = bool(flags & 1), flags > 1
            link.offset, link.squash = reader.unpack("3f", cursor), reader.unpack("3f", cursor + 12)
            cursor += 24
        links.append(link)
    shapes = reader.unpack(f"{shape_count}I", cursor)
    require(not shapes or max(shapes) < entry_count, "link system uses a missing shape")
    return LinkSystem(entry.name, follow, tuple(force), nodes, links, shapes, bool(aims_last))


def _read_collider(reader: Reader, entry: Entry) -> Collider:
    start = entry.position + CHUNK_HEADER
    if entry.kind == KIND_CAPSULE:
        radius, length, friction = reader.unpack("3f", start)
        return Collider(entry.kind, (radius, length), friction)
    if entry.kind == KIND_SPHERE:
        radius, friction = reader.unpack("2f", start)
        return Collider(entry.kind, (radius,), friction)
    if entry.kind == KIND_BOX:
        x, z, y = reader.unpack("3f", start + 4)
        return Collider(entry.kind, (x, y, z), 0.0)
    return Collider(entry.kind, (), 0.0)


def read_scene(data: bytes) -> Scene:
    """Read everything I understand in a scene file."""
    reader = Reader(data)
    entries = _read_entries(reader)
    scene = Scene(entries, [], [], {})
    meshes = {}
    for entry in entries:
        # The game casts shadows with a simplified copy of the model, which would only get in the way here.
        if entry.kind == KIND_MESH and not entry.is_shadow:
            meshes[entry.index] = _read_mesh(reader, entry, entries)
    for entry in entries:
        if entry.kind in (KIND_CAPSULE, KIND_SPHERE, KIND_PLANE, KIND_BOX):
            scene.colliders[entry.index] = _read_collider(reader, entry)
        elif entry.kind == KIND_LINKS:
            scene.link_systems.append(_read_links(reader, entry, len(entries)))
        elif entry.kind == KIND_SKIN and entry.parent in meshes:
            meshes[entry.parent].skin = _read_skin(reader, entry.position, meshes[entry.parent], len(entries))
        elif entry.kind == KIND_SHAPE and entry.parent in meshes:
            meshes[entry.parent].shapes.append(_read_shape(reader, entry.position, meshes[entry.parent]))
    scene.meshes = list(meshes.values())
    return scene
