#ifndef SO3_OVERLAYS_1067_00_SEGMENT_CLOSEST_VU0_H
#define SO3_OVERLAYS_1067_00_SEGMENT_CLOSEST_VU0_H

/**
 * @brief Set up the closest-points test for segments a0-a1 and b0-b1: keeps a0 in vf1, b0 in vf3, the directions
 * u = a1 - a0 in vf5 and v = b1 - b0 in vf6, (u . u, v . v) in vf8 and (u . v, (b0 - a0) . u) in vf9, and stores
 * (u . v)^2 - (u . u)(v . v) in x of the determinant.
 * @param a0 Aligned first point of segment a.
 * @param a1 Aligned second point of segment a.
 * @param b0 Aligned first point of segment b.
 * @param b1 Aligned second point of segment b.
 * @param determinant Aligned destination.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); closest_segment_points in 1067-00.
 */
static inline void vu0_segment_closest_setup(const void* a0, const void* a1, const void* b0, const void* b1,
                                             void* determinant)
{
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x0(%1)\n"
        "vsub.xyz   $vf5, $vf2, $vf1\n"
        "lqc2       $vf3, 0x0(%2)\n"
        "lqc2       $vf4, 0x0(%3)\n"
        "vsub.xyz   $vf6, $vf4, $vf3\n"
        "vmul.xyz   $vf10, $vf5, $vf5\n"
        "vsub.xyz   $vf7, $vf3, $vf1\n"
        "vaddy.x    $vf8, $vf10, $vf10y\n"
        "vaddz.x    $vf8, $vf8, $vf10z\n"
        "vmul.xyz   $vf11, $vf6, $vf6\n"
        "vaddx.y    $vf8, $vf11, $vf11x\n"
        "vaddz.y    $vf8, $vf8, $vf11z\n"
        "vmul.xyz   $vf10, $vf6, $vf5\n"
        "vaddy.x    $vf9, $vf10, $vf10y\n"
        "vaddz.x    $vf9, $vf9, $vf10z\n"
        "vmul.xyz   $vf11, $vf7, $vf5\n"
        "vaddx.y    $vf9, $vf11, $vf11x\n"
        "vaddz.y    $vf9, $vf9, $vf11z\n"
        "vmulax.x   $ACC, $vf9, $vf9x\n"
        "vmsuby.x   $vf11, $vf8, $vf8y\n"
        "sqc2       $vf11, 0x0(%4)\n"
        :
        : "r"(a0), "r"(a1), "r"(b0), "r"(b1), "r"(determinant)
        : "memory");
}

/**
 * @brief Put segment b's parameter, ((b0 - a0) . v (u . u) - (u . v)((b0 - a0) . u)) / determinant, in x of vf12.
 * @see vu0_segment_closest_setup, which leaves the determinant in x of vf11.
 */
static inline void vu0_segment_closest_parameter(void)
{
    asm __volatile__(
        "vmul.xyz   $vf12, $vf7, $vf6\n"
        "vaddy.x    $vf13, $vf12, $vf12y\n"
        "vaddz.x    $vf13, $vf13, $vf12z\n"
        "vmula.x    $ACC, $vf8, $vf13\n"
        "vmsuby.x   $vf14, $vf9, $vf9y\n"
        "vdiv       $Q, $vf14x, $vf11x\n"
        "vwaitq\n");
    asm __volatile__("vaddq.x    $vf12, $vf0, $Q\n");
}

/**
 * @brief Use zero as segment b's parameter, for parallel segments.
 * @see vu0_segment_closest_parameter.
 */
static inline void vu0_segment_closest_parallel(void)
{
    asm __volatile__("vmove.x    $vf12, $vf0\n");
}

/**
 * @brief Store the closest points: on segment a at ((u . v) t + (b0 - a0) . u) / (u . u), and on segment b at t, the
 * parameter in x of vf12; both with w = 1.
 * @param first Aligned destination for the point on segment a.
 * @param second Aligned destination for the point on segment b.
 * @see vu0_segment_closest_setup.
 */
static inline void vu0_segment_closest_points(void* first, void* second)
{
    asm __volatile__(
        "vadday.x   $ACC, $vf0, $vf9y\n"
        "vmadd.x    $vf13, $vf12, $vf9\n"
        "vdiv       $Q, $vf13x, $vf8x\n"
        "vwaitq\n"
        "vadda.xyz  $ACC, $vf0, $vf1\n"
        "vmaddq.xyz $vf13, $vf5, $Q\n"
        "vadda.xyz  $ACC, $vf0, $vf3\n"
        "vmaddx.xyz $vf14, $vf6, $vf12x\n"
        "vmove.w    $vf13, $vf0\n"
        "vmove.w    $vf14, $vf0\n"
        "sqc2       $vf13, 0x0(%0)\n"
        "sqc2       $vf14, 0x0(%1)\n"
        :
        : "r"(first), "r"(second)
        : "memory");
}

#endif
