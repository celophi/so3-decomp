#ifndef SO3_OVERLAYS_1067_00_PLANE_INTERSECT_VU0_H
#define SO3_OVERLAYS_1067_00_PLANE_INTERSECT_VU0_H

/**
 * @brief Store where the line origin + t * direction meets the plane n . p + d = 0, with w = 1.
 * @param plane Aligned plane: normal in x, y and z, distance in w.
 * @param origin Aligned point on the line.
 * @param direction Aligned line direction.
 * @param output Aligned destination.
 * @see vdiv in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); intersect_line_plane in 1067-00.
 */
static inline void vu0_intersect_plane(const void* plane, const void* origin, const void* direction, void* output)
{
    asm __volatile__(
        "lqc2       $vf1, 0x0(%1)\n"
        "lqc2       $vf2, 0x0(%0)\n"
        "vmul.xyz   $vf4, $vf1, $vf2\n"
        "lqc2       $vf3, 0x0(%2)\n"
        "vaddy.x    $vf6, $vf4, $vf4y\n"
        "vmul.xyz   $vf5, $vf2, $vf3\n"
        "vaddz.x    $vf6, $vf6, $vf4z\n"
        "vaddy.x    $vf7, $vf5, $vf5y\n"
        "vaddw.x    $vf6, $vf6, $vf2w\n"
        "vaddz.x    $vf7, $vf7, $vf5z\n"
        "vsubx.x    $vf6, $vf0, $vf6x\n"
        "vdiv       $Q, $vf6x, $vf7x\n"
        "vmove.w    $vf8, $vf0\n"
        "vwaitq\n"
        "vmulq.xyz  $vf8, $vf3, $Q\n"
        "vnop\n"
        "vnop\n"
        "vadd.xyz   $vf8, $vf8, $vf1\n"
        "sqc2       $vf8, 0x0(%3)\n"
        :
        : "r"(plane), "r"(origin), "r"(direction), "r"(output)
        : "memory");
}

#endif
