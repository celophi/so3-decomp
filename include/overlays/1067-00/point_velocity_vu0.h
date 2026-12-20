#ifndef SO3_OVERLAYS_1067_00_POINT_VELOCITY_VU0_H
#define SO3_OVERLAYS_1067_00_POINT_VELOCITY_VU0_H

/**
 * @brief Compute the velocity of a point on a rigid body: linear + angular x (point - centre).
 *
 * Writes x, y and z of the result and leaves w as vf6 held it.
 * @param output Aligned vector receiving the velocity.
 * @param point Aligned point.
 * @param centre Aligned centre of rotation.
 * @param angular Aligned angular velocity.
 * @param linear Aligned linear velocity.
 * @see FieldRigidBody::point_velocity in 1067-00.
 */
static inline void vu0_point_velocity(void* output, const void* point, const void* centre, const void* angular,
                                      const void* linear)
{
    asm __volatile__(
        "lqc2       $vf1, 0x0(%1)\n"
        "lqc2       $vf2, 0x0(%2)\n"
        "lqc2       $vf3, 0x0(%3)\n"
        "lqc2       $vf4, 0x0(%4)\n"
        "vsub.xyz   $vf5, $vf1, $vf2\n"
        "vopmula.xyz $ACC, $vf3, $vf5\n"
        "vopmsub.xyz $vf6, $vf5, $vf3\n"
        "vadd.xyz   $vf6, $vf4, $vf6\n"
        "sqc2       $vf6, 0x0(%0)\n"
        :
        : "r"(output), "r"(point), "r"(centre), "r"(angular), "r"(linear)
        : "memory");
}

#endif
