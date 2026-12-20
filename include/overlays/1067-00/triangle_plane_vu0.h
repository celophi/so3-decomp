#ifndef SO3_OVERLAYS_1067_00_TRIANGLE_PLANE_VU0_H
#define SO3_OVERLAYS_1067_00_TRIANGLE_PLANE_VU0_H

/**
 * @brief Store the plane through three points: the unit normal from Newell's sum in x, y and z, and in w the
 * negated distance of the first point along it.
 * @param first Aligned first point.
 * @param second Aligned second point.
 * @param third Aligned third point.
 * @param plane Aligned destination.
 * @see vsqrt and vdiv in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); triangle_plane in 1067-00.
 */
static inline void vu0_triangle_plane(const void* first, const void* second, const void* third, void* plane)
{
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x0(%1)\n"
        "vsub.xyz   $vf4, $vf1, $vf2\n"
        "lqc2       $vf3, 0x0(%2)\n"
        "vsub.xyz   $vf5, $vf2, $vf3\n"
        "vsub.xyz   $vf6, $vf3, $vf1\n"
        "vmuly.z    $vf7, $vf5, $vf1y\n"
        "vmuly.z    $vf8, $vf6, $vf2y\n"
        "vaddz.x    $vf10, $vf0, $vf7z\n"
        "vmuly.z    $vf9, $vf4, $vf3y\n"
        "vaddz.x    $vf10, $vf10, $vf8z\n"
        "vaddz.x    $vf10, $vf10, $vf9z\n"
        "vmulz.x    $vf7, $vf5, $vf1z\n"
        "vmulz.x    $vf8, $vf6, $vf2z\n"
        "vaddx.y    $vf10, $vf0, $vf7x\n"
        "vmulz.x    $vf9, $vf4, $vf3z\n"
        "vaddx.y    $vf10, $vf10, $vf8x\n"
        "vaddx.y    $vf10, $vf10, $vf9x\n"
        "vmulx.y    $vf7, $vf5, $vf1x\n"
        "vmulx.y    $vf8, $vf6, $vf2x\n"
        "vaddy.z    $vf10, $vf0, $vf7y\n"
        "vmulx.y    $vf9, $vf4, $vf3x\n"
        "vaddy.z    $vf10, $vf10, $vf8y\n"
        "vaddy.z    $vf10, $vf10, $vf9y\n"
        "vmul.xyz   $vf12, $vf10, $vf10\n"
        "vaddy.x    $vf11, $vf12, $vf12y\n"
        "vaddz.x    $vf11, $vf11, $vf12z\n"
        "vsqrt      $Q, $vf11x\n"
        "vwaitq\n"
        "vaddq.x    $vf11, $vf0, $Q\n"
        "vnop\n"
        "vnop\n"
        "vdiv       $Q, $vf10x, $vf11x\n"
        "vwaitq\n"
        "vaddq.x    $vf12, $vf0, $Q\n"
        "vnop\n"
        "vnop\n"
        "vdiv       $Q, $vf10y, $vf11x\n"
        "vwaitq\n"
        "vaddq.y    $vf12, $vf0, $Q\n"
        "vnop\n"
        "vnop\n"
        "vdiv       $Q, $vf10z, $vf11x\n"
        "vwaitq\n"
        "vaddq.z    $vf12, $vf0, $Q\n"
        "vmul.xyz   $vf13, $vf12, $vf1\n"
        "vaddy.x    $vf14, $vf13, $vf13y\n"
        "vaddz.x    $vf14, $vf14, $vf13z\n"
        "vsubw.w    $vf14, $vf0, $vf0w\n"
        "vsubx.w    $vf12, $vf14, $vf14x\n"
        "sqc2       $vf12, 0x0(%3)\n"
        :
        : "r"(first), "r"(second), "r"(third), "r"(plane)
        : "memory");
}

#endif
