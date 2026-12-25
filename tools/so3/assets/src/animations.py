"""Read the game's animation files, and work out where everything is at any moment.

An animation is a list of nodes, matched to a character's bones by name. Each
node has tracks, and each track has keys for one thing: a position, a
rotation, the strength of a face shape, and so on. Times count in ticks of
1/60 of a second, which is how fast the game plays them at normal speed.

The layouts come from LibAnimation, and the curves from its track classes.
"""

from bisect import bisect_right
from dataclasses import dataclass
import struct

from tools.so3.assets.src.scenes import CHUNK_HEADER, Reader, file_rotation, find_chunk
from tools.so3.assets.src.vectors import normalized, slerp
from tools.so3.formats import require

TICKS_PER_SECOND = 60
ANIMATION_CHUNK = b"HFAS"
SUPPORTED_VERSION = 8

NODE_HEADER = struct.Struct("<16sIhhi4x")
TRACK_HEADER = struct.Struct("<4B2hi2B2x")
BINDING_SIZE = 16

# Track kinds.
MOVE, TURN, STRETCH = 0, 1, 2
AXIS_KINDS = {3: MOVE, 5: STRETCH}
SHAPE_WEIGHT = 22
VISIBILITY = 7
# A texture moved by whole pixels, and which of a texture's frames to show.
TEXTURE_SHIFT, TEXTURE_FRAME = 11, 12
# These multiply the color and alpha of a whole mesh.
COLOR, OPACITY = 13, 15
# How firmly a link system's hair or cloth keeps to the animated pose.
LINK_FOLLOW = 123
# These start with two IDs that say which shape or texture they drive.
BOUND_KINDS = (TEXTURE_SHIFT, TEXTURE_FRAME, SHAPE_WEIGHT, 27)
# These four move the textures of parts that have a UV offset, like eyes.
UV_OFFSETS = (110, 111, 112, 113)

# How each track type stores its keys.
VECTOR_CURVES = (0x00, 0x02, 0x07, 0x09)
VECTOR_LINES = (0x01, 0x08)
COLOR_LINES = (0x25, 0x26)
COLOR_CURVES = (0x27,)
EASED_TURNS = (0x03, 0x05)
PLAIN_TURNS = (0x04,)
CURVED_TURNS = (0x06,)
PACKED_TURNS = (0x135,)
PACKED_SCALE = 32768.0


@dataclass
class Track:
    kind: int
    type: int
    axis: int
    binding: tuple | None
    times: list
    keys: list
    sample_between: object  # Turns two keys and a fraction into a value, or None to hold the first.

    def sample(self, time: float):
        """The value at a time. Before the first key and after the last, the nearest one holds."""
        after = bisect_right(self.times, time)
        if after == 0:
            return self.keys[0][0]
        if after == len(self.times) or self.sample_between is None:
            return self.keys[after - 1][0]
        start, end = self.times[after - 1], self.times[after]
        return self.sample_between(self.keys[after - 1], self.keys[after], (time - start) / (end - start))


@dataclass
class Animation:
    length: float
    nodes: dict  # Tracks by node name.
    unread: dict  # How many tracks of each other kind there were.


def _curve_weights(t: float) -> tuple[float, float, float, float]:
    rest = 1 - t
    return rest * rest * (1 + 2 * t), t * t * (3 - 2 * t), rest * rest * t, -t * t * rest


def _vector_curve(a, b, t):
    first, second, leaving, arriving = _curve_weights(t)
    return tuple(first * p + second * q + leaving * u + arriving * v
                 for p, q, u, v in zip(a[0], b[0], a[2], b[1]))


def _vector_line(a, b, t):
    return tuple(p + (q - p) * t for p, q in zip(a[0], b[0]))


def _eased_turn(a, b, t):
    _, second, leaving, arriving = _curve_weights(t)
    return slerp(a[0], b[0], second + leaving * a[2] + arriving * b[1])


def _plain_turn(a, b, t):
    return slerp(a[0], b[0], t)


def _curved_turn(a, b, t):
    return slerp(slerp(a[0], b[0], t), slerp(a[1], b[1], t), 2 * t * (1 - t))


def _packed_turn(raw: tuple) -> tuple:
    x, y, z = (value / PACKED_SCALE for value in raw)
    return file_rotation((x, y, z, max(0.0, 1 - x * x - y * y - z * z) ** 0.5))


def _turn(raw: tuple) -> tuple:
    return file_rotation(normalized(raw))


def _read_keys(reader: Reader, kind: int, track_type: int, at: int, count: int, size: int):
    """Return the keys' times, their values, and how to go from one to the next, or None for a type I can't read."""
    def rows(layout: str, step: int):
        return [reader.unpack(layout, at + index * step) for index in range(count)]

    if kind in (MOVE, STRETCH, COLOR):
        if track_type in VECTOR_CURVES + COLOR_CURVES:
            raw = rows("12f", 48)
            return [r[3] for r in raw], [(r[0:3], r[4:7], r[8:11]) for r in raw], _vector_curve
        if track_type in VECTOR_LINES + COLOR_LINES:
            raw = rows("4f", 16)
            return [r[3] for r in raw], [(r[0:3],) for r in raw], _vector_line
    elif kind == TURN:
        if track_type in EASED_TURNS:
            raw = rows("8f", 32)
            return [r[0] for r in raw], [(_turn(r[4:8]), r[1], r[2]) for r in raw], _eased_turn
        if track_type in PLAIN_TURNS:
            raw = rows("8f", 32)
            return [r[0] for r in raw], [(_turn(r[4:8]),) for r in raw], _plain_turn
        if track_type in CURVED_TURNS:
            raw = rows("12f", 48)
            return [r[0] for r in raw], [(_turn(r[4:8]), _turn(r[8:12])) for r in raw], _curved_turn
        if track_type in PACKED_TURNS:
            raw = rows("4h", 8)
            return [float(r[3]) for r in raw], [(_packed_turn(r[:3]),) for r in raw], _plain_turn
    elif size >= count * 16:
        raw = rows("4f", 16)
        return [r[0] for r in raw], [((r[1],), (r[2],), (r[3],)) for r in raw], _vector_curve
    elif size >= count * 8:
        # An odd number of these is followed by padding.
        raw = rows("2f", 8)
        return [r[0] for r in raw], [((r[1],),) for r in raw], None if kind == VISIBILITY else _vector_line
    return None


READABLE = (MOVE, TURN, STRETCH, *AXIS_KINDS, SHAPE_WEIGHT, VISIBILITY, *UV_OFFSETS, TEXTURE_SHIFT, TEXTURE_FRAME,
            COLOR, OPACITY, LINK_FOLLOW)


def read_animation(data: bytes) -> Animation:
    reader = Reader(data)
    start = find_chunk(data, ANIMATION_CHUNK)
    node_count, _, version, length = reader.unpack("3if", start + CHUNK_HEADER)
    require(version == SUPPORTED_VERSION, f"unsupported animation version {version}")
    require(0 <= node_count < 1 << 16, "invalid animation node count")
    nodes, unread = {}, {}
    for offset in reader.unpack(f"{node_count}I", start + CHUNK_HEADER + 16):
        require(offset + NODE_HEADER.size <= len(data), "animation node exceeds file")
        raw_name, _, track_count, _, _ = NODE_HEADER.unpack_from(data, offset)
        name = raw_name.split(b"\0", 1)[0].decode("ascii", errors="replace").strip()
        tracks = nodes.setdefault(name, [])
        at = offset + NODE_HEADER.size
        for _ in range(track_count):
            require(at + TRACK_HEADER.size <= len(data), "animation track exceeds file")
            _, _, flags, kind, track_type, count, size, _, _ = TRACK_HEADER.unpack_from(data, at)
            require(size >= TRACK_HEADER.size and at + size <= len(data), "invalid animation track size")
            first, binding = at + TRACK_HEADER.size, None
            if kind in BOUND_KINDS:
                binding = reader.unpack("2i", first)
                first += BINDING_SIZE
            keys = None
            if kind in READABLE and count > 0:
                keys = _read_keys(reader, kind, track_type, first, count, at + size - first)
            if keys:
                tracks.append(Track(kind, track_type, flags & 0xF, binding, *keys))
            else:
                unread[kind] = unread.get(kind, 0) + 1
            at += size
    return Animation(length, nodes, unread)
