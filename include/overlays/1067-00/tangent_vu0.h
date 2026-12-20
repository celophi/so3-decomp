#ifndef SO3_OVERLAYS_1067_00_TANGENT_VU0_H
#define SO3_OVERLAYS_1067_00_TANGENT_VU0_H

/**
 * @brief Store the part of a vector along a plane, v - n (v . n), and its squared length in x of a second vector.
 * @param vector Aligned vector v.
 * @param normal Aligned plane normal n.
 * @param tangent Aligned destination for the projected vector.
 * @param length_squared Aligned destination for the squared length.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); plane_friction in 1067-00.
 */
static inline void vu0_plane_tangent(const void* vector, const void* normal, void* tangent, void* length_squared)
{
    asm __volatile__(
        "lqc2       $vf27, 0x0(%0)\n"
        "lqc2       $vf28, 0x0(%1)\n"
        "vmul.xyz   $vf31, $vf27, $vf28\n"
        "vaddy.x    $vf30, $vf31, $vf31y\n"
        "vaddz.x    $vf30, $vf30, $vf31z\n"
        "vmulx.xyz  $vf31, $vf28, $vf30x\n"
        "vsub.xyz   $vf30, $vf27, $vf31\n"
        "vmul.xyz   $vf31, $vf30, $vf30\n"
        "vaddy.x    $vf29, $vf31, $vf31y\n"
        "vaddz.x    $vf29, $vf29, $vf31z\n"
        "sqc2       $vf30, 0x0(%2)\n"
        "sqc2       $vf29, 0x0(%3)\n"
        :
        : "r"(vector), "r"(normal), "r"(tangent), "r"(length_squared)
        : "memory");
}

#endif
