"""Move hair and cloth the way the game does.

A lot of what hangs off a character isn't in their animations. The scene has
link systems instead: points joined by links, which the game moves a step at
a time. Each step, the free points keep going the way they were, fall, and get
pulled back to the length of their links. Then the bones are turned to point
at them, and anything inside one of the character's collision shapes gets
pushed back out.

This follows LibLinkNodeArray::update step by step, including the order it
does things in, since that's what decides how the hair settles. I leave out
wind, and the ground, because neither is part of the character.
"""

from dataclasses import dataclass, field
import math

from tools.so3.assets.src.scenes import (
    KIND_BOX, KIND_CAPSULE, KIND_PLANE, KIND_SPHERE, Link, LinkSystem, Scene,
)
from tools.so3.assets.src.vectors import (
    IDENTITY, NO_ROTATION, add, compose, cross, dot, invert, move_point, multiply, normalized, quaternion_multiply,
    rotation_between, scaled, slerp, subtract, turn,
)

STEP = 1 / 60
GRAVITY = 980.0
# A push on one end of a link moves it by this much of the overlap.
PUSH_SHARE = 0.5
STRONG_PUSH = 100.0
MAX_FRICTION = 1.9
ORIGIN = (0.0, 0.0, 0.0)
UP = (0.0, -1.0, 0.0)


class Pose:
    """Where every entry in a scene is, with world matrices worked out when they're asked for."""

    def __init__(self, scene: Scene):
        self.entries = scene.entries
        self.translations = [entry.place.translation for entry in scene.entries]
        self.rotations = [entry.place.rotation for entry in scene.entries]
        self.scales = [entry.place.scale for entry in scene.entries]
        self.offsets = {entry.index: compose(entry.offset.translation, entry.offset.rotation, entry.offset.scale)
                        for entry in scene.entries if not entry.offset.is_identity()}
        self.children = [[] for _ in scene.entries]
        for entry in scene.entries:
            if entry.parent >= 0 and entry.parent != entry.index:
                self.children[entry.parent].append(entry.index)
        self._worlds = [None] * len(scene.entries)

    def copy(self) -> "Pose":
        other = object.__new__(Pose)
        other.__dict__.update(self.__dict__)
        other.translations, other.rotations = list(self.translations), list(self.rotations)
        other.scales, other._worlds = list(self.scales), list(self._worlds)
        return other

    def moved(self, index: int) -> None:
        """Forget the matrices of an entry and everything below it."""
        if self._worlds[index] is None:
            # Nothing below it can have been worked out without it.
            return
        self._worlds[index] = None
        for child in self.children[index]:
            self.moved(child)

    def forget_worlds(self) -> None:
        self._worlds = [None] * len(self.entries)

    def turn_to(self, index: int, rotation: tuple) -> None:
        self.rotations[index] = rotation
        self.moved(index)

    def move_to(self, index: int, translation: tuple) -> None:
        self.translations[index] = translation
        self.moved(index)

    def local(self, index: int) -> tuple:
        return compose(self.translations[index], self.rotations[index], self.scales[index])

    def world(self, index: int) -> tuple:
        if index < 0:
            return IDENTITY
        found = self._worlds[index]
        if found is None:
            parent = self.entries[index].parent
            found = self.local(index)
            if parent >= 0 and parent != index:
                found = multiply(self.world(parent), found)
            self._worlds[index] = found
        return found

    def drawn(self, index: int) -> tuple:
        """The matrix an entry is drawn with, which can have an offset of its own."""
        world = self.world(index)
        return multiply(world, self.offsets[index]) if index in self.offsets else world

    def position(self, index: int) -> tuple:
        world = self.world(index)
        return world[0][3], world[1][3], world[2][3]


def closest_on_segment(point, start, axis) -> float:
    """How far along a segment its closest place to a point is, from 0 to 1."""
    length = dot(axis, axis)
    if length < 1e-12:
        return 0.0
    return min(max(dot(subtract(point, start), axis) / length, 0.0), 1.0)


def closest_segments(start, axis, other_start, other_axis) -> tuple[float, float]:
    """How far along each of two segments the place they come closest is."""
    between = subtract(start, other_start)
    a, e = dot(axis, axis), dot(other_axis, other_axis)
    if a < 1e-12:
        return 0.0, closest_on_segment(start, other_start, other_axis)
    if e < 1e-12:
        return closest_on_segment(other_start, start, axis), 0.0
    b, c, f = dot(axis, other_axis), dot(axis, between), dot(other_axis, between)
    determinant = a * e - b * b
    first = min(max((b * f - c * e) / determinant, 0.0), 1.0) if determinant > 1e-5 else 0.0
    second = (b * first + f) / e
    if second < 0:
        return min(max(-c / a, 0.0), 1.0), 0.0
    if second > 1:
        return min(max((b - c) / a, 0.0), 1.0), 1.0
    return first, second


@dataclass
class Point:
    """A link node while it's moving."""
    entry: int
    position: tuple
    previous: tuple
    rotation: tuple
    rest: tuple
    posed: tuple
    velocity: tuple = ORIGIN
    group: int = -1
    is_target: bool = False
    friction: float = 0.0
    links: list = field(default_factory=list)


class Links:
    """One link system, set up from the pose a character starts in."""

    def __init__(self, scene: Scene, system: LinkSystem, pose: Pose):
        self.scene, self.system = scene, system
        self.nodes = system.nodes
        self.follow = system.follow  # Animations can change this one as they play.
        self.points = [Point(node.entry, at := pose.position(node.entry), at, *[pose.rotations[node.entry]] * 3)
                       for node in system.nodes]
        self.lengths = {}
        for index, link in enumerate(system.links):
            self.points[link.node].links.append((index, link))
            self.lengths[index] = math.dist(self.points[link.node].position, self.points[link.target].position)
        self.groups = 0
        for index in range(len(self.points)):
            if self._group(index, self.groups, set()):
                self.groups += 1
        for point in self.points:
            point.group = max(point.group, 0)

    def driven_entries(self) -> tuple[set, set]:
        """The entries this turns, and the ones it moves."""
        turned = {self.points[link.node].entry for link in self.system.links if self._aims(link)}
        targets = {link.target for link in self.system.links}
        moved = {point.entry for index, point in enumerate(self.points)
                 if index not in targets and not self.nodes[index].fixed}
        return turned, moved

    def _parent(self, entry: int) -> int:
        return self.scene.entries[entry].parent

    def _aims(self, link: Link) -> bool:
        return not link.soft and self._parent(self.points[link.target].entry) == self.points[link.node].entry

    def _group(self, index: int, group: int, seen: set) -> bool:
        point, found = self.points[index], False
        if index in seen:
            return False
        seen.add(index)
        for _, link in point.links:
            target = self.points[link.target]
            if point.group >= 0 and target.group >= 0:
                return found
            if self._aims(link):
                point.group = target.group = group
                self._group(link.target, group, seen)
                found = True
        return found

    def restart(self, pose: Pose) -> None:
        """Put the points where the bones are now, at rest."""
        for point in self.points:
            point.position = point.previous = pose.position(point.entry)
            point.rotation = pose.rotations[point.entry]
            point.posed = point.rest
            point.velocity = ORIGIN

    def advance(self, pose: Pose) -> None:
        """Move everything by one tick, and leave the bones where they end up."""
        system = self.system
        if self.follow >= 0.9999:
            # The animation has full control, so the points only keep up with the bones.
            for point in self.points:
                point.previous, point.position = point.position, pose.position(point.entry)
                point.velocity = scaled(subtract(point.position, point.previous), 1 / STEP)
                point.rotation = pose.rotations[point.entry]
            return
        if self.follow > 0:
            for node, point in zip(self.nodes, self.points):
                if node.follow > 1e-6 and pose.rotations[point.entry] != point.rotation:
                    point.posed = pose.rotations[point.entry]
        self._fall(pose)
        for point in self.points:
            for index, link in point.links:
                self._pull(point, link, self.lengths[index])
        hit = set()
        if not system.aims_last:
            self._aim(pose, None)
        self._collide(pose, hit)
        if system.aims_last:
            self._aim(pose, None)
        elif hit:
            self._aim(pose, hit)
        for point in self.points:
            velocity = scaled(subtract(point.position, point.previous), 1 / STEP)
            if point.friction > 0:
                velocity = scaled(velocity, 1 - min(MAX_FRICTION, point.friction))
            point.velocity = velocity
            point.rotation = pose.rotations[point.entry]

    def _fall(self, pose: Pose) -> None:
        for node, point in zip(self.nodes, self.points):
            point.is_target, point.friction = False, 0.0
            point.previous = point.position
            pose.turn_to(point.entry, point.rotation)
            if node.fixed:
                continue
            x, y, z = point.position
            speed = STEP * (1 - node.damping) if node.has_damping else STEP
            x, y, z = add((x, y, z), scaled(point.velocity, speed))
            if node.has_gravity:
                y += GRAVITY * STEP * STEP
            if node.has_force:
                x, y, z = add((x, y, z), scaled(self.system.force, STEP))
            point.position = x, y, z
        for node, point in zip(self.nodes, self.points):
            if node.fixed:
                point.position = pose.position(point.entry)

    def _pull(self, point: Point, link: Link, length: float) -> None:
        """Bring the ends of a link back to its length, or part of the way for a soft one."""
        target = self.points[link.target]
        target.is_target = True
        node, other = self.nodes[link.node], self.nodes[link.target]
        if node.fixed and other.fixed:
            return
        between = subtract(target.position, point.position)
        current = math.sqrt(dot(between, between))
        if current < 1e-9:
            return
        stretch = current - length
        if link.soft:
            stretch *= link.stiffness * STEP
        if node.fixed:
            near, far = 0.0, 1.0
        elif other.fixed:
            near, far = 1.0, 0.0
        elif node.weight == other.weight == 0:
            near = far = 0.5
        else:
            total = node.weight + other.weight
            near, far = other.weight / total, node.weight / total
        direction = scaled(between, 1 / current)
        point.position = add(point.position, scaled(direction, near * stretch))
        target.position = subtract(target.position, scaled(direction, far * stretch))

    def _aim(self, pose: Pose, hit: set | None) -> None:
        """Turn the bones to face the points, then put each point back on the end of its bone.

        After a collision only the groups that were hit need it, and they don't ease toward their resting pose.
        """
        for node, point in zip(self.nodes, self.points):
            for _, link in point.links:
                target = self.points[link.target]
                if not self._aims(link) or (hit is not None and point.group not in hit and target.group not in hit):
                    continue
                bone, child = point.entry, target.entry
                if node.resets and hit is None:
                    pose.turn_to(bone, point.rest)
                back = invert(pose.world(bone))
                aim = rotation_between(pose.translations[child], move_point(back, target.position))
                rotation = pose.rotations[bone]
                if aim != NO_ROTATION:
                    rotation = normalized(quaternion_multiply(rotation, aim))
                if hit is None:
                    if node.eases:
                        rotation = slerp(rotation, point.rest, min(node.ease * STEP, 1.0))
                    follow = self.follow * node.follow
                    if self.follow > 1e-6 and follow > 1e-6:
                        rotation = slerp(rotation, point.posed, min(follow * STEP, 1.0))
                pose.turn_to(bone, rotation)
        for node, point in zip(self.nodes, self.points):
            if not point.is_target and not node.fixed:
                back = invert(pose.world(self._parent(point.entry)))
                pose.move_to(point.entry, move_point(back, point.position))
        for node, point in zip(self.nodes, self.points):
            if hit is None:
                point.friction = 0.0
            if not node.fixed:
                point.position = pose.position(point.entry)

    def _collide(self, pose: Pose, hit: set) -> None:
        shapes = []
        for index in self.system.shapes:
            collider = self.scene.colliders.get(index)
            if collider and collider.kind in (KIND_CAPSULE, KIND_SPHERE):
                world = pose.drawn(index)
                axis = turn(world, (0.0, -collider.size[1], 0.0)) if collider.kind == KIND_CAPSULE else ORIGIN
                shapes.append((collider, move_point(world, ORIGIN), axis))
        if shapes:
            for point in self.points:
                for _, link in point.links:
                    if link.collides:
                        for shape in shapes:
                            self._collide_link(pose, point, link, shape, hit)
        for node, point in zip(self.nodes, self.points):
            collider = self.scene.colliders.get(node.collider) if node.collider and not node.fixed else None
            if collider:
                pushed = push_out(collider, pose.drawn(node.collider), point.position, node.radius)
                if pushed:
                    point.position = pushed
                    point.friction += collider.friction
                    hit.add(point.group)

    def _collide_link(self, pose: Pose, point: Point, link: Link, shape: tuple, hit: set) -> None:
        collider, shape_start, shape_axis = shape
        target = self.points[link.target]
        world = pose.world(point.entry)
        trim, keep = link.trim_start, 1 - (link.trim_start + link.trim_end)
        if link.squashed:
            # Flat links are tested in their own space, squeezed until they're round.
            back = invert(world)
            offset = link.offset if link.has_offset else ORIGIN
            start = offset
            axis = add(move_point(back, target.position), offset)
            shape_start, shape_axis = move_point(back, shape_start), turn(back, shape_axis)
            reach = collider.size[0] + link.radius
            squeeze = [reach / max(collider.size[0] + link.radius * value, 1e-6) for value in link.squash]
            shape_start = tuple(value * by for value, by in zip(shape_start, squeeze))
        else:
            offset = turn(world, link.offset) if link.has_offset else ORIGIN
            start = add(point.position, offset)
            axis = subtract(target.position, point.position)
        if link.trim_start or link.trim_end:
            start, axis = add(start, scaled(axis, trim)), scaled(axis, keep)
        own, other = closest_segments(shape_start, shape_axis, start, axis)
        away = subtract(add(start, scaled(axis, other)), add(shape_start, scaled(shape_axis, own)))
        distance = math.sqrt(dot(away, away))
        overlap = collider.size[0] + link.radius - distance
        if overlap < 0 or distance < 1e-9:
            return
        direction = scaled(away, 1 / distance)
        if link.squashed:
            direction = turn(world, direction)
        if link.trim_start or link.trim_end:
            # The game gives a flat link the other share here, so I do too.
            other = trim + other * ((1 - keep) if link.squashed else keep)
        self._push(point, link, direction, other, overlap)
        half = 0.5 * collider.friction
        point.friction += half
        target.friction += half
        hit.update((point.group, target.group))

    def _push(self, point: Point, link: Link, direction: tuple, along: float, overlap: float) -> None:
        """Move a link's ends out of a shape. The nearer end moves more."""
        target = self.points[link.target]
        node, other = self.nodes[link.node], self.nodes[link.target]
        move = scaled(direction, overlap * PUSH_SHARE)
        if not node.fixed and not other.fixed:
            point.position = add(point.position, scaled(move, 1 - along))
            target.position = add(target.position, scaled(move, along))
        elif node.fixed and not other.fixed:
            target.position = add(target.position, scaled(move, STRONG_PUSH if along < 0.01 else 1 / along))
        elif not node.fixed:
            # With only this end free, the game still divides by the other end's share.
            amount = STRONG_PUSH if along > 0.99 or along < 0.01 else 1 / along
            point.position = add(point.position, scaled(move, amount))


def push_out(collider, world: tuple, center: tuple, radius: float) -> tuple | None:
    """Where a point has to go to be on the right side of a plane or box, or None if it already is."""
    if collider.kind == KIND_PLANE:
        up = turn(world, UP)
        distance = dot(subtract(center, move_point(world, ORIGIN)), up) - radius
        return subtract(center, scaled(up, distance)) if distance <= 0 else None
    if collider.kind == KIND_BOX:
        # A box holds its point in, rather than keeping it out.
        local = move_point(invert(world), center)
        inside = tuple(min(max(value, -size + radius), size - radius) for value, size in zip(local, collider.size))
        return move_point(world, inside) if inside != local else None
    return None


def settle(systems: list, pose: Pose, ticks: int) -> None:
    for _ in range(ticks):
        for system in systems:
            system.advance(pose)
