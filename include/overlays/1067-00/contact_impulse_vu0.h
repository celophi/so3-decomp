#ifndef SO3_OVERLAYS_1067_00_CONTACT_IMPULSE_VU0_H
#define SO3_OVERLAYS_1067_00_CONTACT_IMPULSE_VU0_H

/**
 * @brief Compute a body's lever arm to a point and the point's velocity, leaving the point in vf1 and the velocity
 * in vf6.
 * @param point Aligned point.
 * @param centre Aligned centre of rotation.
 * @param angular Aligned angular velocity.
 * @param linear Aligned linear velocity.
 * @param arm Aligned destination for point - centre.
 * @param velocity Aligned destination for linear + angular x arm.
 * @see vopmula/vopmsub in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); FieldRigidBody::resolve_contact in 1067-00.
 */
static inline void vu0_contact_arm_vf6(const void* point, const void* centre, const void* angular, const void* linear,
                                       void* arm, void* velocity)
{
    asm __volatile__("lqc2        $vf1, 0x0(%0)\n"
                     "lqc2        $vf2, 0x0(%1)\n"
                     "lqc2        $vf3, 0x0(%2)\n"
                     "lqc2        $vf4, 0x0(%3)"
                     :
                     : "r"(point), "r"(centre), "r"(angular), "r"(linear)
                     : "memory");
    asm __volatile__("vsub.xyz    $vf5, $vf1, $vf2\n"
                     "vopmula.xyz $ACC, $vf3, $vf5\n"
                     "vopmsub.xyz $vf6, $vf5, $vf3\n"
                     "vadd.xyz    $vf6, $vf6, $vf4\n"
                     "sqc2        $vf5, 0x0(%0)\n"
                     "sqc2        $vf6, 0x0(%1)"
                     :
                     : "r"(arm), "r"(velocity)
                     : "memory");
}

/**
 * @brief Compute a second body's lever arm to the point still in vf1 and the point's velocity, leaving the velocity
 * in vf7.
 * @param centre Aligned centre of rotation.
 * @param angular Aligned angular velocity.
 * @param linear Aligned linear velocity.
 * @param arm Aligned destination for point - centre.
 * @param velocity Aligned destination for linear + angular x arm.
 * @see vu0_contact_arm_vf6.
 */
static inline void vu0_contact_arm_vf7(const void* centre, const void* angular, const void* linear, void* arm,
                                       void* velocity)
{
    asm __volatile__("lqc2        $vf2, 0x0(%0)\n"
                     "lqc2        $vf3, 0x0(%1)\n"
                     "lqc2        $vf4, 0x0(%2)"
                     :
                     : "r"(centre), "r"(angular), "r"(linear)
                     : "memory");
    asm __volatile__("vsub.xyz    $vf5, $vf1, $vf2\n"
                     "vopmula.xyz $ACC, $vf3, $vf5\n"
                     "vopmsub.xyz $vf7, $vf5, $vf3\n"
                     "vadd.xyz    $vf7, $vf7, $vf4\n"
                     "sqc2        $vf5, 0x0(%0)\n"
                     "sqc2        $vf7, 0x0(%1)"
                     :
                     : "r"(arm), "r"(velocity)
                     : "memory");
}

/**
 * @brief Set vf7 to (0, 0, 0, 1) and store it.
 * @param velocity Aligned destination.
 * @see vu0_contact_arm_vf7.
 */
static inline void vu0_contact_still_vf7(void* velocity)
{
    asm __volatile__("vmove.xyzw $vf7, $vf0\n"
                     "sqc2       $vf7, 0x0(%0)"
                     :
                     : "r"(velocity)
                     : "memory");
}

/**
 * @brief Store the dot product of a normal with the relative velocity vf6 - vf7 in x.
 * @param normal Aligned normal.
 * @param result Aligned destination.
 * @see vu0_contact_arm_vf6 and vu0_contact_arm_vf7.
 */
static inline void vu0_contact_approach(const void* normal, void* result)
{
    asm __volatile__("vsub.xyz  $vf8, $vf6, $vf7\n"
                     "lqc2      $vf9, 0x0(%0)\n"
                     "vmul.xyz  $vf10, $vf9, $vf8\n"
                     "vaddy.x   $vf11, $vf10, $vf10y\n"
                     "vaddz.x   $vf11, $vf11, $vf10z\n"
                     "sqc2      $vf11, 0x0(%1)"
                     :
                     : "r"(normal), "r"(result)
                     : "memory");
}

#endif
