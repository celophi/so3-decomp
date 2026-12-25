"""The bit of 3D math the model exporter needs, on plain tuples.

Quaternions are (x, y, z, w). A matrix is three rows of four numbers, with the
translation in the last column.
"""

import math

IDENTITY = ((1.0, 0.0, 0.0, 0.0), (0.0, 1.0, 0.0, 0.0), (0.0, 0.0, 1.0, 0.0))
NO_ROTATION = (0.0, 0.0, 0.0, 1.0)


def add(a, b):
    return a[0] + b[0], a[1] + b[1], a[2] + b[2]


def subtract(a, b):
    return a[0] - b[0], a[1] - b[1], a[2] - b[2]


def scaled(a, amount):
    return a[0] * amount, a[1] * amount, a[2] * amount


def dot(a, b):
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]


def cross(a, b):
    return a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]


def normalized(a):
    length = math.sqrt(sum(value * value for value in a))
    return tuple(value / length for value in a) if length > 1e-12 else tuple(a)


def compose(translation, rotation, scale):
    """Build the matrix that scales, then rotates, then moves."""
    x, y, z, w = rotation
    sx, sy, sz = scale
    return (
        ((1 - 2 * (y * y + z * z)) * sx, 2 * (x * y - z * w) * sy, 2 * (x * z + y * w) * sz, translation[0]),
        (2 * (x * y + z * w) * sx, (1 - 2 * (x * x + z * z)) * sy, 2 * (y * z - x * w) * sz, translation[1]),
        (2 * (x * z - y * w) * sx, 2 * (y * z + x * w) * sy, (1 - 2 * (x * x + y * y)) * sz, translation[2]),
    )


def multiply(a, b):
    """The matrix that applies b first, then a."""
    b0, b1, b2 = b
    return tuple(
        (r[0] * b0[0] + r[1] * b1[0] + r[2] * b2[0],
         r[0] * b0[1] + r[1] * b1[1] + r[2] * b2[1],
         r[0] * b0[2] + r[1] * b1[2] + r[2] * b2[2],
         r[0] * b0[3] + r[1] * b1[3] + r[2] * b2[3] + r[3])
        for r in a
    )


def move_point(m, p):
    return (m[0][0] * p[0] + m[0][1] * p[1] + m[0][2] * p[2] + m[0][3],
            m[1][0] * p[0] + m[1][1] * p[1] + m[1][2] * p[2] + m[1][3],
            m[2][0] * p[0] + m[2][1] * p[1] + m[2][2] * p[2] + m[2][3])


def turn(m, v):
    """Move a direction: like move_point, without the translation."""
    return (m[0][0] * v[0] + m[0][1] * v[1] + m[0][2] * v[2],
            m[1][0] * v[0] + m[1][1] * v[1] + m[1][2] * v[2],
            m[2][0] * v[0] + m[2][1] * v[1] + m[2][2] * v[2])


def invert(m):
    a, b, c = m[0][:3], m[1][:3], m[2][:3]
    columns = cross(b, c), cross(c, a), cross(a, b)
    determinant = dot(a, columns[0])
    if abs(determinant) < 1e-20:
        return IDENTITY
    rows = [tuple(column[row] / determinant for column in columns) for row in range(3)]
    offset = m[0][3], m[1][3], m[2][3]
    return tuple((*row, -dot(row, offset)) for row in rows)


def quaternion_multiply(a, b):
    ax, ay, az, aw = a
    bx, by, bz, bw = b
    return (aw * bx + ax * bw + ay * bz - az * by,
            aw * by - ax * bz + ay * bw + az * bx,
            aw * bz + ax * by - ay * bx + az * bw,
            aw * bw - ax * bx - ay * by - az * bz)


def slerp(a, b, amount):
    """Turn from one rotation toward another, the short way round."""
    cosine = a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3]
    if cosine < 0:
        b, cosine = (-b[0], -b[1], -b[2], -b[3]), -cosine
    if cosine > 0.9999:
        first, second = 1 - amount, amount
    else:
        angle = math.acos(min(cosine, 1.0))
        sine = math.sin(angle)
        first, second = math.sin((1 - amount) * angle) / sine, math.sin(amount * angle) / sine
    return normalized(tuple(first * x + second * y for x, y in zip(a, b)))


def rotation_between(a, b):
    """The smallest rotation that turns direction a to point along b."""
    a, b = normalized(a), normalized(b)
    cosine = dot(a, b)
    if cosine > 0.99999988:
        return NO_ROTATION
    if cosine < -0.999999:
        side = cross(a, (1.0, 0.0, 0.0) if abs(a[0]) < 0.9 else (0.0, 1.0, 0.0))
        return (*normalized(side), 0.0)
    return normalized((*cross(a, b), 1 + cosine))
