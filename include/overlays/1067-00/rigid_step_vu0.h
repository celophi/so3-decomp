#ifndef SO3_OVERLAYS_1067_00_RIGID_STEP_VU0_H
#define SO3_OVERLAYS_1067_00_RIGID_STEP_VU0_H

/**
 * @brief Load a body step's inputs: force into vf23, offset into vf24, inverse mass into vf25, linear momentum into
 * vf22, angular momentum into vf21 and the half-step factors into vf20.
 * @param force Aligned force.
 * @param offset Aligned offset from the body's centre.
 * @param inverse_mass Aligned inverse mass in every component.
 * @param momentum Aligned linear momentum.
 * @param angular_momentum Aligned angular momentum.
 * @param half Aligned half-step factors.
 * @see lqc2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); FieldRigidBody::apply_force in 1067-00.
 */
static inline void vu0_load_rigid_step(const void* force, const void* offset, const void* inverse_mass,
                                       const void* momentum, const void* angular_momentum, const void* half)
{
    asm __volatile__(
        "lqc2 $vf23, 0x0(%0)\n"
        "lqc2 $vf24, 0x0(%1)\n"
        "lqc2 $vf25, 0x0(%2)\n"
        "lqc2 $vf22, 0x0(%3)\n"
        "lqc2 $vf21, 0x0(%4)\n"
        "lqc2 $vf20, 0x0(%5)"
        :
        : "r"(force), "r"(offset), "r"(inverse_mass), "r"(momentum), "r"(angular_momentum), "r"(half)
        : "memory");
}

/**
 * @brief Store the velocity of the offset point: linear momentum (vf22) times inverse mass (vf25) plus the angular
 * velocity crossed with the offset (vf24).
 * @param angular_velocity Aligned angular velocity.
 * @param output Aligned destination.
 * @see VOPMULA/VOPMSUB in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); FieldRigidBody::apply_force in 1067-00.
 */
static inline void vu0_rigid_point_velocity(const void* angular_velocity, void* output)
{
    asm __volatile__(
        "lqc2        $vf19, 0x0(%0)\n"
        "vopmula.xyz $ACC, $vf19, $vf24\n"
        "vopmsub.xyz $vf11, $vf24, $vf19\n"
        "vmul.xyz    $vf10, $vf22, $vf25\n"
        "vadd.xyz    $vf10, $vf10, $vf11\n"
        "sqc2        $vf10, 0x0(%1)"
        :
        : "r"(angular_velocity), "r"(output)
        : "memory");
}

/**
 * @brief Add the force (vf23) to a momentum change in place and store the offset (vf24) crossed with vf1 as the torque.
 *
 * The cross product reads vf1, not the momentum change in vf14; the later steps use vf14.
 * @param change Aligned momentum change, updated in place.
 * @param torque Aligned torque destination.
 * @see VOPMULA/VOPMSUB in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); FieldRigidBody::apply_force in 1067-00.
 */
static inline void vu0_rigid_first_torque(void* change, void* torque)
{
    // TODO: The game crosses vf1 here, which holds whatever the last VU0 user left; probably a typo for vf14.
    asm __volatile__(
        "lqc2        $vf19, 0x0(%0)\n"
        "vadd.xyzw   $vf14, $vf19, $vf23\n"
        "vopmula.xyz $ACC, $vf24, $vf1\n"
        "vopmsub.xyz $vf15, $vf14, $vf24\n"
        "sqc2        $vf14, 0x0(%0)\n"
        "sqc2        $vf15, 0x0(%1)"
        :
        : "r"(change), "r"(torque)
        : "memory");
}

/**
 * @brief Add the force (vf23) to a momentum change in place and store the offset (vf24) crossed with it as the torque.
 * @param change Aligned momentum change, updated in place.
 * @param torque Aligned torque destination.
 * @see VOPMULA/VOPMSUB in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); FieldRigidBody::apply_force in 1067-00.
 */
static inline void vu0_rigid_torque(void* change, void* torque)
{
    asm __volatile__(
        "lqc2        $vf19, 0x0(%0)\n"
        "vadd.xyzw   $vf14, $vf19, $vf23\n"
        "vopmula.xyz $ACC, $vf24, $vf14\n"
        "vopmsub.xyz $vf15, $vf14, $vf24\n"
        "sqc2        $vf14, 0x0(%0)\n"
        "sqc2        $vf15, 0x0(%1)"
        :
        : "r"(change), "r"(torque)
        : "memory");
}

/**
 * @brief Store the angular momentum (vf21) plus half the torque in vf15.
 * @param output Aligned destination.
 * @see VMUL/VADD in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); FieldRigidBody::apply_force in 1067-00.
 */
static inline void vu0_rigid_half_angular(void* output)
{
    asm __volatile__(
        "vmul.xyz $vf10, $vf15, $vf20\n"
        "vadd.xyz $vf15, $vf21, $vf10\n"
        "sqc2     $vf15, 0x0(%0)"
        :
        : "r"(output)
        : "memory");
}

/**
 * @brief Store the angular momentum (vf21) plus the whole torque in vf15.
 * @param output Aligned destination.
 * @see VADD in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); FieldRigidBody::apply_force in 1067-00.
 */
static inline void vu0_rigid_full_angular(void* output)
{
    asm __volatile__(
        "vadd.xyz $vf15, $vf21, $vf15\n"
        "sqc2     $vf15, 0x0(%0)"
        :
        : "r"(output)
        : "memory");
}

/**
 * @brief Store the offset point's velocity after half a momentum change: (momentum + change / 2) times inverse mass
 * plus the angular velocity crossed with the offset.
 * @param angular_velocity Aligned angular velocity.
 * @param change Aligned momentum change.
 * @param output Aligned destination.
 * @see VOPMULA/VOPMSUB in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); FieldRigidBody::apply_force in 1067-00.
 */
static inline void vu0_rigid_half_velocity(const void* angular_velocity, const void* change, void* output)
{
    asm __volatile__(
        "lqc2        $vf15, 0x0(%0)\n"
        "lqc2        $vf14, 0x0(%1)\n"
        "vopmula.xyz $ACC, $vf15, $vf24\n"
        "vopmsub.xyz $vf10, $vf24, $vf15\n"
        "vmul.xyz    $vf14, $vf14, $vf20\n"
        "vadd.xyz    $vf14, $vf22, $vf14\n"
        "vmul.xyz    $vf14, $vf14, $vf25\n"
        "vadd.xyz    $vf14, $vf14, $vf10\n"
        "sqc2        $vf14, 0x0(%2)"
        :
        : "r"(angular_velocity), "r"(change), "r"(output)
        : "memory");
}

/**
 * @brief Store the offset point's velocity after a whole momentum change: (momentum + change) times inverse mass plus
 * the angular velocity crossed with the offset.
 * @param angular_velocity Aligned angular velocity.
 * @param change Aligned momentum change.
 * @param output Aligned destination.
 * @see VOPMULA/VOPMSUB in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); FieldRigidBody::apply_force in 1067-00.
 */
static inline void vu0_rigid_full_velocity(const void* angular_velocity, const void* change, void* output)
{
    asm __volatile__(
        "lqc2        $vf15, 0x0(%0)\n"
        "lqc2        $vf14, 0x0(%1)\n"
        "vopmula.xyz $ACC, $vf15, $vf24\n"
        "vopmsub.xyz $vf10, $vf24, $vf15\n"
        "vadd.xyz    $vf14, $vf22, $vf14\n"
        "vmul.xyz    $vf14, $vf14, $vf25\n"
        "vadd.xyz    $vf14, $vf14, $vf10\n"
        "sqc2        $vf14, 0x0(%2)"
        :
        : "r"(angular_velocity), "r"(change), "r"(output)
        : "memory");
}

/**
 * @brief Load four step results into vf1-vf4, two vectors to advance into vf5 and vf6, and the weights into vf7.
 * @param first Aligned first step.
 * @param second Aligned second step.
 * @param third Aligned third step.
 * @param fourth Aligned fourth step.
 * @param target Aligned vector advanced in vf5.
 * @param other Aligned vector advanced in vf6.
 * @param weights Aligned weights.
 * @see lqc2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); FieldRigidBody::apply_force in 1067-00.
 */
static inline void vu0_load_rigid_steps_weighted(const void* first, const void* second, const void* third,
                                                 const void* fourth, const void* target, const void* other,
                                                 const void* weights)
{
    asm __volatile__(
        "lqc2 $vf1, 0x0(%0)\n"
        "lqc2 $vf2, 0x0(%1)\n"
        "lqc2 $vf3, 0x0(%2)\n"
        "lqc2 $vf4, 0x0(%3)\n"
        "lqc2 $vf5, 0x0(%4)\n"
        "lqc2 $vf6, 0x0(%5)\n"
        "lqc2 $vf7, 0x0(%6)"
        :
        : "r"(first), "r"(second), "r"(third), "r"(fourth), "r"(target), "r"(other), "r"(weights)
        : "memory");
}

/**
 * @brief Load four step results into vf1-vf4 and two vectors to advance into vf5 and vf6, keeping the weights in vf7.
 * @param first Aligned first step.
 * @param second Aligned second step.
 * @param third Aligned third step.
 * @param fourth Aligned fourth step.
 * @param target Aligned vector advanced in vf5.
 * @param other Aligned vector advanced in vf6.
 * @see lqc2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); FieldRigidBody::apply_force in 1067-00.
 */
static inline void vu0_load_rigid_steps(const void* first, const void* second, const void* third, const void* fourth,
                                        const void* target, const void* other)
{
    asm __volatile__(
        "lqc2 $vf1, 0x0(%0)\n"
        "lqc2 $vf2, 0x0(%1)\n"
        "lqc2 $vf3, 0x0(%2)\n"
        "lqc2 $vf4, 0x0(%3)\n"
        "lqc2 $vf5, 0x0(%4)\n"
        "lqc2 $vf6, 0x0(%5)"
        :
        : "r"(first), "r"(second), "r"(third), "r"(fourth), "r"(target), "r"(other)
        : "memory");
}

/**
 * @brief Add the weighted step sum (vf1 + 2 vf2 + 2 vf3 + vf4) * vf7 to vf5 and vf6 and store them.
 * @param target Aligned destination of vf5.
 * @param other Aligned destination of vf6.
 * @see VADD/VMUL in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); FieldRigidBody::apply_force in 1067-00.
 */
static inline void vu0_apply_rigid_steps(void* target, void* other)
{
    asm __volatile__(
        "vadd.xyz $vf1, $vf1, $vf4\n"
        "vadd.xyz $vf2, $vf2, $vf2\n"
        "vadd.xyz $vf3, $vf3, $vf3\n"
        "vadd.xyz $vf1, $vf1, $vf2\n"
        "vadd.xyz $vf1, $vf1, $vf3\n"
        "vmul.xyz $vf1, $vf1, $vf7\n"
        "vadd.xyz $vf5, $vf5, $vf1\n"
        "vadd.xyz $vf6, $vf6, $vf1\n"
        "sqc2     $vf5, 0x0(%0)\n"
        "sqc2     $vf6, 0x0(%1)"
        :
        : "r"(target), "r"(other)
        : "memory");
}

#endif
