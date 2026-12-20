#ifndef SO3_OVERLAYS_1067_00_PROJECT_TRIANGLE_VU0_H
#define SO3_OVERLAYS_1067_00_PROJECT_TRIANGLE_VU0_H

/**
 * @brief Project three points onto an axis and store the smallest projection in x and the largest in y.
 * @param axis Aligned axis.
 * @param first Aligned first point.
 * @param second Aligned second point.
 * @param third Aligned third point.
 * @param output Aligned destination.
 * @see vmini and vmax in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); project_triangle in 1067-00.
 */
static inline void vu0_project_triangle(const void* axis, const void* first, const void* second, const void* third,
                                        void* output)
{
    asm __volatile__(
        "lqc2       $vf27, 0x0(%0)\n"
        "lqc2       $vf24, 0x0(%1)\n"
        "vmul.xyz   $vf31, $vf24, $vf27\n"
        "lqc2       $vf25, 0x0(%2)\n"
        "lqc2       $vf26, 0x0(%3)\n"
        "vmul.xyz   $vf23, $vf25, $vf27\n"
        "vaddy.x    $vf30, $vf31, $vf31y\n"
        "vaddz.x    $vf30, $vf30, $vf31z\n"
        "vmul.xyz   $vf22, $vf26, $vf27\n"
        "vaddx.y    $vf30, $vf23, $vf23x\n"
        "vaddz.y    $vf30, $vf30, $vf23z\n"
        "vaddx.z    $vf30, $vf22, $vf22x\n"
        "vaddy.z    $vf30, $vf30, $vf22y\n"
        "vminiy.x   $vf29, $vf30, $vf30y\n"
        "vminiz.x   $vf29, $vf29, $vf30z\n"
        "vmaxx.y    $vf29, $vf30, $vf30x\n"
        "vmaxz.y    $vf29, $vf29, $vf30z\n"
        "sqc2       $vf29, 0x0(%4)\n"
        :
        : "r"(axis), "r"(first), "r"(second), "r"(third), "r"(output)
        : "memory");
}

#endif
