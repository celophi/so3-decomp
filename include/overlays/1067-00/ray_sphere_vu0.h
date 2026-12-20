#ifndef SO3_OVERLAYS_1067_00_RAY_SPHERE_VU0_H
#define SO3_OVERLAYS_1067_00_RAY_SPHERE_VU0_H

/**
 * @brief Store the dot products a ray-sphere test needs: x = 2 (d . d), y = d . (o - c), z = |o - c|^2. Leaves
 * the origin in vf1 and the direction in vf3 for vu0_ray_sphere_points.
 * @param origin Aligned ray origin o.
 * @param center Aligned sphere centre c.
 * @param direction Aligned ray direction d.
 * @param terms Aligned destination.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); intersect_ray_sphere in 1067-00.
 */
static inline void vu0_ray_sphere_terms(const void* origin, const void* center, const void* direction, void* terms)
{
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x0(%1)\n"
        "lqc2       $vf3, 0x0(%2)\n"
        "vsub.xyz   $vf6, $vf1, $vf2\n"
        "vmul.xyz   $vf4, $vf3, $vf3\n"
        "vaddy.x    $vf5, $vf4, $vf4y\n"
        "vaddz.x    $vf5, $vf5, $vf4z\n"
        "vaddx.x    $vf5, $vf5, $vf5x\n"
        "vmul.xyz   $vf4, $vf3, $vf6\n"
        "vaddx.y    $vf5, $vf4, $vf4x\n"
        "vaddz.y    $vf5, $vf5, $vf4z\n"
        "vaddy.y    $vf5, $vf5, $vf5y\n"
        "vmul.xyz   $vf4, $vf6, $vf6\n"
        "vaddx.z    $vf5, $vf4, $vf4x\n"
        "vaddy.z    $vf5, $vf5, $vf4y\n"
        "sqc2       $vf5, 0x0(%3)\n"
        :
        : "r"(origin), "r"(center), "r"(direction), "r"(terms)
        : "memory");
}

/**
 * @brief Store the two points at distances t.x and t.y along the ray that vu0_ray_sphere_terms left in vf1 and vf3.
 * @param distances Aligned distances in x and y.
 * @param first Aligned destination for the point at t.x.
 * @param second Aligned destination for the point at t.y.
 * @see vu0_ray_sphere_terms; intersect_ray_sphere in 1067-00.
 */
static inline void vu0_ray_sphere_points(const void* distances, void* first, void* second)
{
    asm __volatile__(
        "lqc2       $vf6, 0x0(%0)\n"
        "vadda.xyz  $ACC, $vf0, $vf1\n"
        "vmaddx.xyz $vf8, $vf3, $vf6x\n"
        "vmaddy.xyz $vf9, $vf3, $vf6y\n"
        "sqc2       $vf8, 0x0(%1)\n"
        "sqc2       $vf9, 0x0(%2)\n"
        :
        : "r"(distances), "r"(first), "r"(second)
        : "memory");
}

#endif
