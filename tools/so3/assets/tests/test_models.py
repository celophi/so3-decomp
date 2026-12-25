"""Scene, animation, and GLB tests using a made-up character."""

import json
from pathlib import Path
import struct
from tempfile import TemporaryDirectory
import unittest

from tools.so3.assets.src.animations import LINK_FOLLOW, MOVE, SHAPE_WEIGHT, TURN, UV_OFFSETS, read_animation
from tools.so3.assets.src.gltf import ModelWriter, keep_keys
from tools.so3.assets.src.images import Texture, decode_image, png_file
from tools.so3.assets.src.links import Links, Pose, push_out, settle
from tools.so3.assets.src.models import export_models
from tools.so3.assets.src.scenes import (
    KIND_BOX, KIND_NODE, KIND_PLANE, KIND_ROOT, Collider, Entry, Link, LinkNode, LinkSystem, Scene, Transform, read_scene,
)
from tools.so3.assets.src.vectors import IDENTITY
from tools.so3.assets.tests import model_fixtures as fixtures
from tools.so3.formats import FormatError
from tools.so3.tests.test_archives import field_archive


def moves() -> bytes:
    """Move the bone, smile, and shift the second eye's texture."""
    return fixtures.animation({
        "Bone": [
            fixtures.track(MOVE, 1, [(0.0, 10.0, 0.0, 0.0), (6.0, 10.0, 0.0, 60.0)], "4f"),
            fixtures.track(TURN, 4, [(0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 1.0)], "8f"),
        ],
        "Body": [
            fixtures.track(SHAPE_WEIGHT, 1, [(0.0, 0.0), (60.0, 100.0)], "2f", binding=fixtures.SHAPE_IDENT),
            fixtures.track(UV_OFFSETS[3], 1, [(0.0, 0.0), (30.0, 0.25)], "2f"),
            fixtures.track(99, 1, [(0.0, 0.0)], "2f"),
        ],
    })


def read_glb(data: bytes) -> tuple[dict, bytes]:
    size, = struct.unpack_from("<I", data, 12)
    return json.loads(data[20:20 + size]), data[28 + size:]


def floats(document: dict, binary: bytes, accessor: int) -> tuple:
    item = document["accessors"][accessor]
    count = item["count"] * {"SCALAR": 1, "VEC2": 2, "VEC3": 3, "VEC4": 4, "MAT4": 16}[item["type"]]
    return struct.unpack_from(f"<{count}f", binary, document["bufferViews"][item["bufferView"]]["byteOffset"])


class SceneTests(unittest.TestCase):
    def test_reads_every_part_of_a_character(self):
        scene = read_scene(fixtures.scene(moving_uv=1))
        self.assertEqual([entry.name for entry in scene.entries], ["Root", "Bone", "Body", "Skin", "Smile"])
        mesh, = scene.meshes
        part, = mesh.parts
        self.assertEqual(part.strips, [3])
        self.assertEqual(part.positions, [(0, 0, 0), (1, 0, 0), (0, 1, 0)])
        self.assertEqual(part.uvs, [(0, 0), (1, 0), (0, 0.5)])
        self.assertEqual(part.colors[0], (1.0, 0.5, 0.0, 1.0))
        self.assertEqual(part.material.uv_offset, 1)
        self.assertEqual(mesh.images[0].image().pixels, b"\xff\0\0\xff\0\0\xff\xff")
        self.assertEqual((mesh.skin.bones, mesh.skin.joints), ((1,), [(0,)] * 3))
        self.assertAlmostEqual(mesh.shapes[0].offsets[2][1], 2.0, places=5)

    def test_rejects_truncated_files(self):
        data = fixtures.scene()
        for size in range(0, len(data) - 32, 64):
            with self.subTest(size=size), self.assertRaises(FormatError):
                read_scene(data[:size])


class ImageTests(unittest.TestCase):
    def test_png_starts_with_the_right_size(self):
        png = png_file(decode_image(fixtures.image(), 0).image())
        self.assertTrue(png.startswith(b"\x89PNG\r\n\x1a\n"))
        self.assertEqual(struct.unpack_from(">II", png, 16), (2, 1))

    def test_each_palette_colors_the_same_pixels(self):
        colors = [bytes([index, 0, 0, 128]) for index in range(32)]
        texture = Texture(0, 0, 2, 1, colors, [0, 15])
        self.assertEqual([list(texture.image(palette).pixels[::4]) for palette in (0, 1)], [[0, 15], [16, 31]])
        with self.assertRaises(FormatError):
            texture.image(2)

    def test_rejects_pixels_outside_the_file(self):
        with self.assertRaises(FormatError):
            decode_image(fixtures.image()[:-1], 0)


class AnimationTests(unittest.TestCase):
    def test_samples_between_and_past_the_keys(self):
        animation = read_animation(moves())
        move = animation.nodes["Bone"][0]
        self.assertEqual([move.sample(time)[0] for time in (-5, 0, 30, 60, 90)], [0, 0, 3, 6, 6])
        self.assertEqual(animation.unread, {99: 1})
        self.assertEqual(animation.nodes["Body"][0].binding, (fixtures.SHAPE_IDENT, 0))

    def test_reads_padded_and_unbound_tracks(self):
        # Three keys of eight bytes leave eight bytes of padding, and this kind has keys where others have IDs.
        keys = [(0.0, 0.5), (10.0, 0.25), (20.0, 0.0)]
        padded = fixtures.track(UV_OFFSETS[0], 1, keys, "2f", padding=8)
        follow = fixtures.track(LINK_FOLLOW, 1, [(0.0, 1.0)], "2f", padding=8)
        animation = read_animation(fixtures.animation({"Body": [padded], "Hair": [follow]}))
        self.assertEqual([animation.nodes["Body"][0].sample(time) for time in (0, 15, 20)], [(0.5,), (0.125,), (0.0,)])
        self.assertEqual(animation.nodes["Hair"][0].sample(5), (1.0,))
        self.assertFalse(animation.unread)

    def test_rejects_other_versions(self):
        data = bytearray(moves())
        struct.pack_into("<i", data, 24, 7)
        with self.assertRaises(FormatError):
            read_animation(bytes(data))


class LinkTests(unittest.TestCase):
    def rope(self, **changes) -> tuple[Scene, LinkSystem]:
        """A fixed point with one bone sticking out sideways from it."""
        entries = [Entry(0, "Root", -1, KIND_ROOT, 0, Transform(), Transform()),
                   Entry(1, "Top", 0, KIND_NODE, 0, Transform(), Transform()),
                   Entry(2, "End", 1, KIND_NODE, 0, Transform((10.0, 0.0, 0.0)), Transform())]
        settings = {"collider": 0, "weight": 1.0, "radius": 0.0, "follow": 0.0, "damping": 0.2, "ease": 0.0,
                    "has_gravity": True, "has_damping": True, "eases": False, "hits_ground": False,
                    "resets": False, "has_force": False} | changes
        nodes = [LinkNode(1, fixed=True, **settings), LinkNode(2, fixed=False, **settings)]
        link = Link(0, 1, 1.0, 0.0, 0.0, 0.0, False, False, False, False)
        system = LinkSystem("Rope", 0.0, (0.0, 0.0, 0.0), nodes, [link], (), False)
        return Scene(entries, [], [system], {}), system

    def test_hangs_straight_down_without_stretching(self):
        scene, system = self.rope()
        pose = Pose(scene)
        settle([Links(scene, system, pose)], pose, 1200)
        x, y, z = pose.position(2)
        self.assertAlmostEqual(x, 0.0, delta=0.05)
        self.assertAlmostEqual(y, 10.0, delta=0.01)  # Y points down.
        self.assertAlmostEqual(z, 0.0, places=5)

    def test_planes_push_out_and_boxes_hold_in(self):
        plane, box = Collider(KIND_PLANE, (), 0.0), Collider(KIND_BOX, (2.0, 2.0, 2.0), 0.0)
        self.assertEqual(push_out(plane, IDENTITY, (0.0, 3.0, 0.0), 1.0), (0.0, -1.0, 0.0))
        self.assertIsNone(push_out(plane, IDENTITY, (0.0, -3.0, 0.0), 1.0))
        self.assertEqual(push_out(box, IDENTITY, (5.0, 0.0, 0.0), 0.5), (1.5, 0.0, 0.0))
        self.assertIsNone(push_out(box, IDENTITY, (1.0, 0.0, 0.0), 0.5))


class GlbTests(unittest.TestCase):
    def setUp(self):
        writer = ModelWriter(read_scene(fixtures.scene(moving_uv=1)))
        writer.write("someone", {})
        self.assertTrue(writer.add_animation("wave", read_animation(moves())))
        self.document, self.binary = read_glb(writer.finish())

    def test_everything_hangs_off_the_turned_and_scaled_top_node(self):
        nodes = self.document["nodes"]
        top, = self.document["scenes"][0]["nodes"]
        self.assertEqual(nodes[top]["scale"], [0.01] * 3)
        reached, waiting = set(), [top]
        while waiting:
            node = waiting.pop()
            self.assertNotIn(node, reached)
            reached.add(node)
            waiting += nodes[node].get("children", [])
        self.assertEqual(reached, set(range(len(nodes))))

    def test_mesh_has_its_skin_shape_and_texture(self):
        mesh, = self.document["meshes"]
        primitive, = mesh["primitives"]
        self.assertEqual(floats(self.document, self.binary, primitive["attributes"]["POSITION"])[:3], (0, 0, 0))
        self.assertAlmostEqual(floats(self.document, self.binary, primitive["targets"][0]["POSITION"])[7], 2.0, places=5)
        self.assertEqual(self.document["skins"][0]["joints"], [1])
        self.assertEqual(self.document["images"][0]["name"], f"texture_{fixtures.IMAGE_IDENT}")
        self.assertEqual(self.document["materials"][0]["extras"]["so3"]["uv_offset"], 1)

    def test_animation_plays_at_sixty_ticks_a_second(self):
        animation, = self.document["animations"]
        channels = {channel["target"]["path"]: animation["samplers"][channel["sampler"]] for channel in animation["channels"]}
        self.assertEqual(floats(self.document, self.binary, channels["translation"]["input"]), (0, 1))
        self.assertEqual(floats(self.document, self.binary, channels["translation"]["output"]), (0, 10, 0, 6, 10, 0))
        self.assertEqual(floats(self.document, self.binary, channels["weights"]["output"]), (0, 1))
        track, = animation["extras"]["so3"]["tracks"]
        self.assertEqual((track["pair"], track["axis"], track["times"], track["values"]), (1, 1, [0, 0.5, 1], [0, 0.25, 0.25]))

    def test_keys_on_a_straight_line_are_dropped(self):
        self.assertEqual(keep_keys([(0,), (1,), (2,), (3,), (0,)], 0.01), [0, 3, 4])
        self.assertEqual(keep_keys([(1,)] * 5, 0.01), [0])


class ExportTests(unittest.TestCase):
    def test_exports_each_version_once_and_lists_failures(self):
        with TemporaryDirectory() as folder:
            root = Path(folder)
            person, broken = ("CHAR", 5, fixtures.scene()), ("CHAR", 6, b"not a scene")
            clip = ("ANIM", 3 << 16 | 5, moves())
            for index, members in ((1, (person, broken)), (2, (person, clip))):
                path = root / "resources" / f"{index:04d}" / "data.bin"
                path.parent.mkdir(parents=True)
                path.write_bytes(field_archive(*members))
            index = export_models(root, root / "models")
            model, = index["models"]
            self.assertEqual((model["file"], model["resources"]), ("00000005-Body.glb", [1, 2]))
            self.assertEqual([clip["name"] for clip in model["animations"]], ["anim_0003"])
            self.assertEqual([failure["key"] for failure in index["failures"]], [6])
            self.assertTrue((root / "models" / model["file"]).is_file())


if __name__ == "__main__":
    unittest.main()
