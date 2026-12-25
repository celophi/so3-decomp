"""Export the characters in an extracted disc as GLB files, with their animations."""

import argparse
from collections import Counter
from concurrent.futures import ProcessPoolExecutor, as_completed
from dataclasses import dataclass, field
import json
import os
from pathlib import Path
import re
import sys

from tools.so3 import ROOT
from tools.so3.assets.src.animations import read_animation
from tools.so3.assets.src.containers import write_json
from tools.so3.assets.src.gltf import ModelWriter
from tools.so3.assets.src.scenes import Scene, read_scene
from tools.so3.disc.archives import FIELD_HEADER, field_entries, is_field_header
from tools.so3.disc.extract import digest
from tools.so3.formats import FormatError, decode_chain, require

CHARACTER = "CHAR"
ANIMATION = "ANIM"
# An animation's key is its own number and the character's, packed together.
CHARACTER_BITS = 0xFFFF
ANIMATION_SHIFT = 16
# Animations also turn up under the numbers of characters they weren't made for.
MIN_MATCHING_NODES = 0.5
DEFAULT_NAME = re.compile(r"(Box|Cylinder|Sphere|Plane|Object|Line|Loft|Cone|GeoSphere|entry_)\d*", re.IGNORECASE)
# Members are SLZ, which doesn't use a key.
NO_KEY = bytes(16)


@dataclass
class Member:
    """One version of a field archive member, and every resource with a copy of it."""
    key: int
    resource: Path
    offset: int
    end: int
    found_in: list = field(default_factory=list)

    def read(self) -> bytes:
        with self.resource.open("rb") as stream:
            stream.seek(self.offset)
            data = stream.read(self.end - self.offset)
        if data[:3] not in (b"SLZ", b"SLE"):
            return data
        return next(decode_chain(data, NO_KEY)).data


def _read_directory(path: Path) -> list[dict]:
    """List a resource's members, or nothing if it isn't a field archive."""
    size = path.stat().st_size
    with path.open("rb") as stream:
        header = stream.read(FIELD_HEADER.size)
        if not is_field_header(header):
            return []
        _, _, directory_end, _ = FIELD_HEADER.unpack(header)
        directory = header + stream.read(max(0, directory_end - FIELD_HEADER.size))
    try:
        return field_entries(directory, size)
    except FormatError:
        return []


def find_members(resources: Path, characters: set[int] | None = None) -> dict[str, dict]:
    """List the different characters and animations in the field archives, or only the ones for some characters."""
    found = {CHARACTER: {}, ANIMATION: {}}
    numbers = None if characters is None else {key & CHARACTER_BITS for key in characters}
    for path in sorted(resources.glob("[0-9]*/data.bin")):
        wanted = [entry for entry in _read_directory(path)
                  if entry["tag"] in found and (numbers is None or entry["key"] & CHARACTER_BITS in numbers)]
        if not wanted:
            continue
        with path.open("rb") as stream:
            for entry in wanted:
                stream.seek(entry["offset"])
                key = entry["key"], digest(stream.read(entry["end"] - entry["offset"]))
                member = found[entry["tag"]].setdefault(
                    key, Member(entry["key"], path, entry["offset"], entry["end"]))
                member.found_in.append(int(path.parent.name))
    return found


def model_name(scene: Scene) -> str:
    """Name a model after its biggest mesh, since the files have no names of their own."""
    if not scene.meshes:
        return "empty"
    names = [scene.entries[mesh.entry].name for mesh in sorted(scene.meshes, key=lambda mesh: -mesh.vertex_count)]
    # Skip the names 3ds Max gives things by itself, unless there's nothing better.
    name = next((name for name in names if not DEFAULT_NAME.fullmatch(name)), names[0])
    return "".join(letter if letter.isalnum() or letter in "_-" else "_" for letter in name)


def export_model(member: Member, animations: list[Member], destination: Path, suffix: str = "",
                 physics: bool = True) -> dict:
    """Write one character, and return what the index says about it."""
    scene = read_scene(member.read())
    writer = ModelWriter(scene, physics=physics)
    name = model_name(scene)
    writer.write(f"character_{member.key:x}", {"key": member.key, "resources": member.found_in})
    names = {entry.name for entry in scene.entries}
    clips, used, unread = [], Counter(), Counter()
    for source in animations:
        animation = read_animation(source.read())
        matching = sum(node in names for node in animation.nodes)
        if not matching or matching < MIN_MATCHING_NODES * len(animation.nodes):
            continue
        clip = f"anim_{source.key >> ANIMATION_SHIFT:04x}"
        used[clip] += 1
        if used[clip] > 1:
            clip += f"_{used[clip]}"
        if writer.add_animation(clip, animation):
            clips.append({"name": clip, "seconds": round(animation.length / 60, 3), "resources": source.found_in})
            unread.update(animation.unread)
    file = f"{member.key:08x}-{name}{suffix}.glb"
    (destination / file).write_bytes(writer.finish())
    return {
        "file": file, "key": member.key, "name": name, "resources": member.found_in,
        "vertices": sum(mesh.vertex_count for mesh in scene.meshes),
        "bones": len({bone for mesh in scene.meshes if mesh.skin for bone in mesh.skin.bones}),
        "face_shapes": sum(len(mesh.shapes) for mesh in scene.meshes),
        "link_systems": len(scene.link_systems), "animations": clips,
        "unread_track_kinds": dict(sorted(unread.items())), "notes": sorted(set(writer.notes)),
    }


def export_models(assets: Path, destination: Path, characters: list[int] | None = None, jobs: int = 1,
                  with_animations: bool = True, physics: bool = True) -> dict:
    resources = assets / "resources"
    require(resources.is_dir(), f"{assets} isn't an extracted disc; run make extract-assets first")
    print("Looking through the field archives...", file=sys.stderr, flush=True)
    found = find_members(resources, None if characters is None else set(characters))
    by_character = {}
    for member in found[ANIMATION].values():
        by_character.setdefault(member.key & CHARACTER_BITS, []).append(member)
    chosen = [member for member in found[CHARACTER].values() if characters is None or member.key in characters]
    if characters is not None:
        missing = sorted(set(characters) - {member.key for member in chosen})
        require(not missing, f"no characters with these keys: {missing}")
    require(bool(chosen), "no characters found")
    destination.mkdir(parents=True, exist_ok=True)

    models, failures, seen = [], [], Counter()
    with ProcessPoolExecutor(max_workers=jobs) as pool:
        waiting = {}
        for member in chosen:
            seen[member.key] += 1
            suffix = f"-{seen[member.key]}" if seen[member.key] > 1 else ""
            clips = sorted(by_character.get(member.key & CHARACTER_BITS, []), key=lambda clip: clip.key)
            waiting[pool.submit(export_model, member, clips if with_animations else [], destination, suffix,
                                physics)] = member
        for done, future in enumerate(as_completed(waiting), 1):
            member = waiting[future]
            try:
                models.append(future.result())
            except (ValueError, KeyError, IndexError, ArithmeticError) as error:
                # One bad file shouldn't cost the rest. They're all listed at the end.
                failures.append({"key": member.key, "resources": member.found_in,
                                 "error": f"{type(error).__name__}: {error}"})
            if done % 50 == 0:
                print(f"Exported {done} of {len(waiting)}", file=sys.stderr, flush=True)
    index = {"models": sorted(models, key=lambda model: model["file"]),
             "failures": sorted(failures, key=lambda failure: failure["key"])}
    write_json(destination / "models.json", index)
    return index


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("assets", type=Path, help="extracted disc, like assets/us-disc1")
    parser.add_argument("--output", type=Path, help="default assets/models/<disc>")
    parser.add_argument("--character", action="append", type=lambda value: int(value, 0),
                        help="export only the character with this key; repeat for more")
    parser.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 2) // 2),
                        help="how many to work on at once; default half the processors")
    parser.add_argument("--no-animations", action="store_true", help="leave out the animations")
    parser.add_argument("--no-physics", action="store_true",
                        help="keep hair and cloth as stored instead of working out how they hang and swing")
    args = parser.parse_args(argv)
    try:
        destination = args.output or ROOT / "assets" / "models" / args.assets.resolve().name
        index = export_models(args.assets, destination, args.character, args.jobs, not args.no_animations,
                              not args.no_physics)
        print(json.dumps({"models": len(index["models"]), "failures": len(index["failures"]),
                          "animations": sum(len(model["animations"]) for model in index["models"])}))
        print(f"Exported models to {destination}")
        return 1 if index["failures"] else 0
    except (OSError, ValueError) as error:
        print(f"Model export failed: {error}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
