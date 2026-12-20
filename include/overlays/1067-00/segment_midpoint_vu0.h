#ifndef SO3_OVERLAYS_1067_00_SEGMENT_MIDPOINT_VU0_H
#define SO3_OVERLAYS_1067_00_SEGMENT_MIDPOINT_VU0_H

/**
 * @brief Scale the sum of two points by a vector, in x, y and z.
 * @param first Aligned first point.
 * @param second Aligned second point.
 * @param scale Aligned scale, overwritten with the result (0.5 in each component gives the midpoint).
 * @see vadd/vmul in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); FieldRigidBody::record_box_sphere_contact in 1067-00.
 */
static inline void vu0_scale_sum_xyz(const void* first, const void* second, void* scale)
{
    asm __volatile__("lqc2     $vf1, 0x0(%0)\n"
                     "lqc2     $vf2, 0x0(%1)\n"
                     "lqc2     $vf3, 0x0(%2)\n"
                     "vadd.xyz $vf1, $vf1, $vf2\n"
                     "vmul.xyz $vf3, $vf3, $vf1\n"
                     "sqc2     $vf3, 0x0(%2)"
                     :
                     : "r"(first), "r"(second), "r"(scale)
                     : "memory");
}

/**
 * @brief Scale the sum of two points by a vector, store it, then store it less a centre over the scale.
 * @param first Aligned first point.
 * @param second Aligned second point.
 * @param scale Aligned scale (0.5 in each component for the midpoint), overwritten with the result less the centre.
 * @param centre Aligned centre.
 * @param middle Aligned destination for the scaled sum.
 * @see vadd/vmul/vsub in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); FieldRigidBody::record_target_sphere_box_contacts in 1067-00.
 */
static inline void vu0_scale_sum_from_xyz(const void* first, const void* second, void* scale, const void* centre,
                                          void* middle)
{
    asm __volatile__("lqc2     $vf1, 0x0(%0)\n"
                     "lqc2     $vf2, 0x0(%1)\n"
                     "lqc2     $vf3, 0x0(%2)\n"
                     "lqc2     $vf4, 0x0(%3)\n"
                     "vadd.xyz $vf1, $vf1, $vf2\n"
                     "vmul.xyz $vf3, $vf3, $vf1\n"
                     "sqc2     $vf3, 0x0(%4)\n"
                     "vsub.xyz $vf3, $vf3, $vf4\n"
                     "sqc2     $vf3, 0x0(%2)"
                     :
                     : "r"(first), "r"(second), "r"(scale), "r"(centre), "r"(middle)
                     : "memory");
}

#endif
