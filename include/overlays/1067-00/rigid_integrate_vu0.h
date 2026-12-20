#ifndef SO3_OVERLAYS_1067_00_RIGID_INTEGRATE_VU0_H
#define SO3_OVERLAYS_1067_00_RIGID_INTEGRATE_VU0_H

/**
 * @brief Store base - vector * scale in x, y and z of the destination.
 * @param output Aligned destination.
 * @param vector Aligned vector to scale.
 * @param base Aligned base vector.
 * @param scale Scale.
 * @see vmulaw and vmsubx in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf);
 *      FieldRigidBody::step_motion in 1067-00.
 */
static inline void vu0_subtract_scaled_xyz(void* output, const void* vector, const void* base, float scale)
{
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x0(%2)\n"
        "qmtc2.ni   %3, $vf3\n"
        "vmulaw.xyz $ACC, $vf2, $vf0w\n"
        "vmsubx.xyz $vf1, $vf1, $vf3x\n"
        "sqc2       $vf1, 0x0(%1)\n"
        :
        : "r"(vector), "r"(output), "r"(base), "r"(scale)
        : "memory");
}

/**
 * @brief Load the step weights into vf31 and the starting quaternion into vf30 for the quaternion steps.
 * @param weights Aligned step weights.
 * @param quaternion Aligned starting quaternion.
 * @see lqc2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); FieldRigidBody::step_motion in
 *      1067-00.
 */
static inline void vu0_load_quaternion_step(const void* weights, const void* quaternion)
{
    asm __volatile__(
        "lqc2 $vf31, 0x0(%0)\n"
        "lqc2 $vf30, 0x0(%1)"
        :
        : "r"(weights), "r"(quaternion)
        : "memory");
}

/**
 * @brief Store the starting quaternion (vf30) plus a slope times the step weights (vf31).
 * @param output Aligned destination.
 * @param slope Aligned slope.
 * @see vu0_load_quaternion_step.
 */
static inline void vu0_quaternion_weighted_step(void* output, const void* slope)
{
    asm __volatile__(
        "lqc2      $vf1, 0x0(%0)\n"
        "vmul.xyzw $vf2, $vf31, $vf1\n"
        "vadd.xyzw $vf3, $vf30, $vf2\n"
        "sqc2      $vf3, 0x0(%1)"
        :
        : "r"(slope), "r"(output)
        : "memory");
}

/**
 * @brief Store the starting quaternion (vf30) plus a slope.
 * @param output Aligned destination.
 * @param slope Aligned slope.
 * @see vu0_load_quaternion_step.
 */
static inline void vu0_quaternion_full_step(void* output, const void* slope)
{
    asm __volatile__(
        "lqc2      $vf1, 0x0(%0)\n"
        "vadd.xyzw $vf2, $vf30, $vf1\n"
        "sqc2      $vf2, 0x0(%1)"
        :
        : "r"(slope), "r"(output)
        : "memory");
}

/**
 * @brief Store the starting quaternion (vf30) minus the weighted Runge-Kutta sum (first + 2 * second + 2 * third +
 *        fourth) * weights.
 * @param output Aligned destination.
 * @param first Aligned first slope.
 * @param second Aligned second slope.
 * @param third Aligned third slope.
 * @param fourth Aligned fourth slope.
 * @param weights Aligned weights.
 * @see vu0_load_quaternion_step.
 */
static inline void vu0_quaternion_rk4_sum(void* output, const void* first, const void* second, const void* third,
                                          const void* fourth, const void* weights)
{
    asm __volatile__(
        "lqc2      $vf2, 0x0(%1)\n"
        "vadd.xyzw $vf2, $vf2, $vf2\n"
        "lqc2      $vf1, 0x0(%0)\n"
        "lqc2      $vf3, 0x0(%2)\n"
        "vadd.xyzw $vf3, $vf3, $vf3\n"
        "lqc2      $vf4, 0x0(%3)\n"
        "lqc2      $vf5, 0x0(%4)\n"
        "vadd.xyzw $vf1, $vf1, $vf2\n"
        "vadd.xyzw $vf1, $vf1, $vf3\n"
        "vadd.xyzw $vf1, $vf1, $vf4\n"
        "vmul.xyzw $vf1, $vf1, $vf5\n"
        "vsub.xyzw $vf1, $vf30, $vf1\n"
        "sqc2      $vf1, 0x0(%5)"
        :
        : "r"(first), "r"(second), "r"(third), "r"(fourth), "r"(weights), "r"(output)
        : "memory");
}

/**
 * @brief Add before - vf5 to x, y and z of a point, where vf5 still holds the last result of lib_transform_vector.
 * @param point Aligned point, updated in place.
 * @param before Aligned earlier value of the result.
 * @see vsub and vadd in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); lib_transform_vector in Lib leaves
 *      its result in vf5; FieldRigidBody::step_motion in 1067-00.
 */
static inline void vu0_add_change_from_vf5_xyz(void* point, const void* before)
{
    asm __volatile__(
        "lqc2     $vf1, 0x0(%0)\n"
        "lqc2     $vf2, 0x0(%1)\n"
        "vsub.xyz $vf3, $vf2, $vf5\n"
        "vadd.xyz $vf3, $vf1, $vf3\n"
        "sqc2     $vf3, 0x0(%0)"
        :
        : "r"(point), "r"(before)
        : "memory");
}

#endif
