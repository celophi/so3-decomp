#ifndef SO3_OVERLAYS_3454_00_BATTLE_VU0_H
#define SO3_OVERLAYS_3454_00_BATTLE_VU0_H

#include "types.h"
#include "overlays/lib/vector.h"
#include "vu0.h"

/**
 * @brief Scale the first three components of a vector.
 * @param out Aligned destination.
 * @param vector Aligned vector.
 * @param scale Factor.
 * @see VMULx in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); set_spark_velocity in 3454-00.
 */
static inline void vu0_scale_xyz(void* out, const void* vector, float scale)
{
    // TODO: The two statements let the destination's address be computed between them, as in the game; check whether
    // the original was one operator per statement.
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "mfc1       $8, %1\n"
        "nop\n"
        "qmtc2.ni   $8, $vf2\n"
        :
        : "r"(vector), "f"(scale)
        : "$8");
    asm __volatile__(
        "vmulx.xyz  $vf1, $vf1, $vf2x\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Add a scaled direction to a point; w comes from the point.
 * @param out Aligned destination.
 * @param point Aligned point.
 * @param direction Aligned direction.
 * @param scale Factor for the direction.
 * @see VMULAw/VMADDx in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); is_lure_target_caught in 3454-00.
 */
static inline void vu0_move_along_xyz(void* out, const void* point, const void* direction, float scale)
{
    // TODO: Two statements for the same reason as in vu0_scale_xyz.
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x0(%1)\n"
        "mfc1       $8, %2\n"
        "nop\n"
        "qmtc2.ni   $8, $vf3\n"
        :
        : "r"(point), "r"(direction), "f"(scale)
        : "$8");
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmaddx.xyz $vf1, $vf2, $vf3x\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Add a scaled direction to a point, reading the direction first; w comes from the direction.
 * @param out Aligned destination.
 * @param direction Aligned direction.
 * @param point Aligned point.
 * @param scale Factor for the direction.
 * @see VMULAw/VMADDx in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); hit_actors_near_shadow_savant in 3454-00.
 */
static inline void vu0_scale_and_add_xyz(void* out, const void* direction, const void* point, float scale)
{
    // TODO: Two statements for the same reason as in vu0_scale_xyz.
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x0(%1)\n"
        "mfc1       $8, %2\n"
        "nop\n"
        "qmtc2.ni   $8, $vf3\n"
        :
        : "r"(direction), "r"(point), "f"(scale)
        : "$8");
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf2, $vf0w\n"
        "vmaddx.xyz $vf1, $vf1, $vf3x\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Add a scaled direction to the point that an earlier step left in vf2; w comes from the direction.
 * @param out Aligned destination.
 * @param direction Aligned direction.
 * @param scale Factor for the direction.
 * @see VMULAw/VMADDx in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); BattleCannonShieldMissile::update_homing in 3454-00.
 */
static inline void vu0_scale_and_add_vf2_xyz(void* out, const void* direction, float scale)
{
    // TODO: Two statements for the same reason as in vu0_scale_xyz.
    asm __volatile__(
        "mfc1       $8, %1\n"
        "nop\n"
        "qmtc2.ni   $8, $vf3\n"
        "lqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(direction), "f"(scale)
        : "$8");
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf2, $vf0w\n"
        "vmaddx.xyz $vf1, $vf1, $vf3x\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Add a scaled direction to a point; the accumulator takes all four parts of the point.
 * @param out Aligned destination.
 * @param point Aligned point.
 * @param direction Aligned direction.
 * @param scale Factor for the direction.
 * @see VMULAw/VMADDx in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); create_earth_pluto_ground_attack in 3454-00.
 */
static inline void vu0_move_along_xyzw(void* out, const void* point, const void* direction, float scale)
{
    // TODO: Two statements for the same reason as in vu0_scale_xyz.
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x0(%1)\n"
        "mfc1       $8, %2\n"
        "nop\n"
        "qmtc2.ni   $8, $vf3\n"
        :
        : "r"(point), "r"(direction), "f"(scale)
        : "$8");
    asm __volatile__(
        "vmulaw.xyzw $ACC, $vf1, $vf0w\n"
        "vmaddx.xyz $vf1, $vf2, $vf3x\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Subtract a scaled direction from a point; w comes from the point.
 * @param out Aligned destination.
 * @param point Aligned point.
 * @param direction Aligned direction.
 * @param scale Factor for the direction.
 * @see VMULAw/VMSUBx in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); place_uraouka_sakkou in 3454-00.
 */
static inline void vu0_move_against_xyz(void* out, const void* point, const void* direction, float scale)
{
    // TODO: Two statements for the same reason as in vu0_scale_xyz.
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x0(%1)\n"
        "mfc1       $8, %2\n"
        "nop\n"
        "qmtc2.ni   $8, $vf3\n"
        :
        : "r"(point), "r"(direction), "f"(scale)
        : "$8");
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmsubx.xyz $vf1, $vf2, $vf3x\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Subtract one vector from another in the first three components; w comes from the first.
 * @param out Aligned destination.
 * @param first Aligned vector to subtract from.
 * @param second Aligned vector to subtract.
 * @see VSUB in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); hit_actors_with_cliff_burst_tackle in 3454-00.
 */
static inline void vu0_subtract_xyz(void* out, const void* first, const void* second)
{
    // TODO: Two statements for the same reason as in vu0_scale_xyz.
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x0(%1)\n"
        :
        : "r"(first), "r"(second));
    asm __volatile__(
        "vsub.xyz   $vf1, $vf1, $vf2\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Store the vector from one point to another in the first three components.
 * @param out Aligned destination.
 * @param from Aligned start point.
 * @param to Aligned end point.
 * @see VSUB in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); start_path_to_destination in 3454-00.
 */
static inline void vu0_difference_xyz(void* out, const void* from, const void* to)
{
    // TODO: Two statements for the same reason as in vu0_scale_xyz.
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x0(%1)\n"
        "vsub.xyz   $vf3, $vf2, $vf1\n"
        :
        : "r"(from), "r"(to));
    asm __volatile__(
        "sqc2       $vf3, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Store the vector from one point to another and the distance between them.
 * @param out Aligned destination of the difference (x, y and z).
 * @param distance Aligned destination of the distance (x).
 * @param from Aligned start point.
 * @param to Aligned end point.
 * @see VSQRT in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); BattleThunderModel::set_direction_between in 3454-00.
 */
static inline void vu0_difference_and_distance_xyz(void* out, void* distance, const void* from, const void* to)
{
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x0(%1)\n"
        "vsub.xyz   $vf24, $vf1, $vf2\n"
        "vmul.xyz   $vf24, $vf24, $vf24\n"
        "vaddw.xyz  $vf25, $vf0, $vf0w\n"
        "vadday.x   $ACC, $vf24, $vf24y\n"
        "vmaddz.x   $vf24, $vf25, $vf24z\n"
        "vsqrt      $Q, $vf24x\n"
        "vsub.xyz   $vf1, $vf2, $vf1\n"
        "sqc2       $vf1, 0x0(%3)\n"
        "vwaitq\n"
        "vaddq.x    $vf24, $vf0, $Q\n"
        "sqc2       $vf24, 0x0(%2)\n"
        :
        : "r"(from), "r"(to), "r"(distance), "r"(out)
        : "memory");
}

/**
 * @brief Store the cross product of two vectors' first three components, with 1 in w.
 * @param out Aligned destination.
 * @param left Aligned first vector.
 * @param right Aligned second vector.
 * @see VOPMULA/VOPMSUB in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); get_ground_normal in 3454-00.
 */
static inline void vu0_cross_xyz_unit_w(void* out, const void* left, const void* right)
{
    asm __volatile__(
        "lqc2        $vf1, 0x0(%0)\n"
        "lqc2        $vf2, 0x0(%1)\n"
        "vmax.w      $vf3, $vf0, $vf0\n"
        "vopmula.xyz $ACC, $vf1, $vf2\n"
        "vopmsub.xyz $vf3, $vf2, $vf1\n"
        "sqc2        $vf3, 0x0(%2)\n"
        :
        : "r"(left), "r"(right), "r"(out)
        : "memory");
}

/**
 * @brief Multiply two quaternions.
 * @param out Aligned destination.
 * @param left Aligned first quaternion.
 * @param right Aligned second quaternion.
 * @see VOPMULA/VMADDAw in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); shoot_lesser_eye_projectile in 3454-00.
 */
static inline void vu0_multiply_quaternion_unit_w(void* out, const void* left, const void* right)
{
    // TODO: Two statements for the same reason as in vu0_scale_xyz.
    asm __volatile__(
        "lqc2        $vf1, 0x0(%0)\n"
        "lqc2        $vf2, 0x0(%1)\n"
        "vmaxw.xyzw  $vf5, $vf0, $vf0w\n"
        :
        : "r"(left), "r"(right));
    asm __volatile__(
        "vopmula.xyz $ACC, $vf1, $vf2\n"
        "vopmsub.xyz $vf3, $vf2, $vf1\n"
        "vmul.xyzw   $vf4, $vf1, $vf2\n"
        "vmulaw.xyz  $ACC, $vf2, $vf1w\n"
        "vmaddaw.xyz $ACC, $vf1, $vf2w\n"
        "vmaddw.xyz  $vf1, $vf3, $vf0w\n"
        "vsubaz.w    $ACC, $vf4, $vf4z\n"
        "vmsubay.w   $ACC, $vf5, $vf4y\n"
        "vmsubx.w    $vf1, $vf5, $vf4x\n"
        "sqc2        $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Blend two vectors linearly.
 * @param out Aligned destination.
 * @param from Aligned vector at zero.
 * @param to Aligned vector at one.
 * @param t Blend position.
 * @see VMULAx/VMADDx in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_machine05_skill_3 in 3454-00.
 */
static inline void vu0_blend_xyzw(void* out, const void* from, const void* to, float t)
{
    u32 scratch;

    asm __volatile__(
        "lqc2        $vf4, 0x0(%1)\n"
        "lqc2        $vf5, 0x0(%2)\n"
        "mfc1        %0, %3\n"
        "nop\n"
        "qmtc2.ni    %0, $vf6\n"
        "vaddw.x     $vf7, $vf0, $vf0w\n"
        "vsub.x      $vf7, $vf7, $vf6\n"
        "vmulax.xyzw $ACC, $vf4, $vf6x\n"
        "vmaddx.xyzw $vf6, $vf5, $vf7x\n"
        "sqc2        $vf6, 0x0(%4)\n"
        : "=r"(scratch)
        : "r"(to), "r"(from), "f"(t), "r"(out)
        : "memory");
}

/**
 * @brief Store the distance between two points in out.x.
 *
 * The destination has to come second among the operands to get the original register order.
 * @param first Aligned first point.
 * @param out Aligned destination.
 * @param second Aligned second point.
 * @see VSQRT in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); load_ray_bullet in 3454-00.
 */
static inline void vu0_distance_xyz(const void* first, void* out, const void* second)
{
    asm __volatile__(
        "lqc2      $vf24, 0x0(%0)\n"
        "lqc2      $vf25, 0x0(%2)\n"
        "vsub.xyz  $vf24, $vf24, $vf25\n"
        "vmul.xyz  $vf24, $vf24, $vf24\n"
        "vaddw.xyz $vf25, $vf0, $vf0w\n"
        "vadday.x  $ACC, $vf24, $vf24y\n"
        "vmaddz.x  $vf24, $vf25, $vf24z\n"
        "vsqrt     $Q, $vf24x\n"
        "vwaitq\n"
        "vaddq.x   $vf24, $vf0, $Q\n"
        "sqc2      $vf24, 0x0(%1)\n"
        :
        : "r"(first), "r"(out), "r"(second)
        : "memory");
}

/**
 * @brief Measure the distance between two points.
 * @param first Aligned first point.
 * @param second Aligned second point.
 * @return Distance over x, y and z.
 */
static inline float vector_distance(const void* first, const void* second)
{
    FieldVec4A out;
    vu0_distance_xyz(first, &out, second);
    return out.x;
}

/**
 * @brief Measure the length of a vector.
 * @param vector Aligned vector.
 * @return Length over x, y and z.
 */
static inline float vector_length(const void* vector)
{
    FieldVec4A out;
    vu0_length_xyz(&out, vector);
    return out.x;
}

/**
 * @brief Move a scalar into vf6 (one qmtc2).
 * @param value Value for the x component.
 * @see QMTC2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_cockatrice_rockfall in 3454-00.
 */
static inline void vu0_move_to_vf6(float value)
{
    asm __volatile__("qmtc2.ni %0, $vf6\n" : : "r"(value));
}

/**
 * @brief Move a scalar into vf12 (one qmtc2).
 * @param value Value for the x component.
 * @see QMTC2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); BattleThunderModel::emit_strands in 3454-00.
 */
static inline void vu0_move_to_vf12(float value)
{
    asm __volatile__("qmtc2.ni %0, $vf12\n" : : "r"(value));
}

/**
 * @brief Read the x component of vf2 (one qmfc2).
 * @return The component.
 * @see QMFC2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); trace_battle_ray in 3454-00.
 */
static inline float vu0_get_vf2()
{
    float value;
    asm __volatile__("qmfc2.ni %0, $vf2" : "=r"(value));
    return value;
}

/**
 * @brief Read the x component of vf4 (one qmfc2).
 * @return The component.
 * @see QMFC2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); start_tiled_spark_trail in 3454-00.
 */
static inline float vu0_get_vf4()
{
    float value;
    asm __volatile__("qmfc2.ni %0, $vf4" : "=r"(value));
    return value;
}

/**
 * @brief Read the x component of vf31 (one qmfc2).
 * @return The component.
 * @see QMFC2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); find_nearest_point in 3454-00.
 */
static inline float vu0_get_vf31()
{
    float value;
    asm __volatile__("qmfc2.ni %0, $vf31" : "=r"(value));
    return value;
}

/**
 * @brief Load a point and a direction, and put the factor for the direction in vf3.
 * @param point Aligned point (vf1).
 * @param direction Aligned direction (vf2).
 * @param scale Factor (vf3).
 * @see LQC2 and QMTC2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); set_tiled_spark_motion in 3454-00.
 */
static inline void vu0_load_point_scale_direction(const void* point, const void* direction, float scale)
{
    asm __volatile__(
        "lqc2     $vf1, 0x0(%0)\n"
        "mfc1     $8, %2\n"
        "lqc2     $vf2, 0x0(%1)\n"
        "qmtc2.ni $8, $vf3\n"
        :
        : "r"(point), "r"(direction), "f"(scale)
        : "$8");
}

/**
 * @brief Load two vectors, and put two factors in vf3 and vf4.
 * @param first Aligned vector (vf1).
 * @param second Aligned vector (vf2).
 * @param factor0 Value for vf3.
 * @param factor1 Value for vf4.
 * @see LQC2 and QMTC2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); get_departure_point in 3454-00.
 */
static inline void vu0_load_pair_and_factors(const void* first, const void* second, float factor0, float factor1)
{
    asm __volatile__(
        "mfc1     $8, %2\n"
        "mfc1     $9, %3\n"
        "lqc2     $vf1, 0x0(%0)\n"
        "lqc2     $vf2, 0x0(%1)\n"
        "qmtc2.ni $8, $vf3\n"
        "qmtc2.ni $9, $vf4\n"
        :
        : "r"(first), "r"(second), "f"(factor0), "f"(factor1)
        : "$8", "$9");
}

/**
 * @brief Load two vectors with the factor for each.
 * @param first Aligned vector (vf2).
 * @param second Aligned vector (vf3).
 * @param factor0 Factor for the first (vf4).
 * @param factor1 Factor for the second (vf5).
 * @see LQC2 and QMTC2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_shock_wave in 3454-00.
 */
static inline void vu0_load_scaled_pair(const void* first, const void* second, float factor0, float factor1)
{
    asm __volatile__(
        "mfc1     $8, %2\n"
        "mfc1     $9, %3\n"
        "lqc2     $vf2, 0x0(%0)\n"
        "qmtc2.ni $8, $vf4\n"
        "lqc2     $vf3, 0x0(%1)\n"
        "qmtc2.ni $9, $vf5\n"
        :
        : "r"(first), "r"(second), "f"(factor0), "f"(factor1)
        : "$8", "$9");
}

/**
 * @brief Add two vectors in the first three components; w comes from the first.
 * @param out Aligned destination.
 * @param first Aligned first vector.
 * @param second Aligned second vector.
 * @see VADD in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); get_cell_tail_position in 3454-00.
 */
static inline void vu0_add_xyz(void* out, const void* first, const void* second)
{
    // TODO: Two statements for the same reason as in vu0_scale_xyz.
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x0(%1)\n"
        :
        : "r"(first), "r"(second));
    asm __volatile__(
        "vadd.xyz   $vf1, $vf1, $vf2\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Store the horizontal vector from one point to another; y becomes 0 and w comes from the end point.
 * @param out Aligned destination.
 * @param to Aligned end point.
 * @param from Aligned start point.
 * @see VMULW and VSUB in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); battle_get_angle_to in 3454-00.
 */
static inline void vu0_horizontal_difference_xyz(void* out, const void* to, const void* from)
{
    // TODO: Two statements for the same reason as in vu0_scale_xyz.
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x0(%1)\n"
        :
        : "r"(to), "r"(from));
    asm __volatile__(
        "vmulw.y    $vf1, $vf2, $vf0w\n"
        "vsub.xyz   $vf1, $vf1, $vf2\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Move the point in vf1 by vf2, take vf3 away from the result, and store both.
 * @param moved Aligned destination of vf1 + vf2.
 * @param offset Aligned destination of that sum minus vf3.
 * @see VADD/VSUB in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); move_arc_demon_beside_actor in 3454-00.
 */
static inline void vu0_store_moved_and_offset(void* moved, void* offset)
{
    asm __volatile__(
        "vadd.xyz $vf1, $vf1, $vf2\n"
        "vsub.xyz $vf2, $vf1, $vf3\n"
        "sqc2     $vf1, 0x0(%0)\n"
        "sqc2     $vf2, 0x0(%1)\n"
        :
        : "r"(moved), "r"(offset)
        : "memory");
}

/**
 * @brief First half of vu0_move_along_xyz: load a point and a direction, and put the factor in vf3.
 * @param point Aligned point (vf1).
 * @param direction Aligned direction (vf2).
 * @param scale Factor (vf3).
 * @see LQC2 and QMTC2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_gravity_bullet in 3454-00.
 */
static inline void vu0_begin_move_along_xyz(const void* point, const void* direction, float scale)
{
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x0(%1)\n"
        "mfc1       $8, %2\n"
        "nop\n"
        "qmtc2.ni   $8, $vf3\n"
        :
        : "r"(point), "r"(direction), "f"(scale)
        : "$8");
}

/**
 * @brief Second half of vu0_move_along_xyz: vf1 plus vf2 times vf3, stored.
 * @param out Aligned destination.
 * @see VMADD in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_gravity_bullet in 3454-00.
 */
static inline void vu0_end_move_along_xyz(void* out)
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmaddx.xyz $vf1, $vf2, $vf3x\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

#ifdef SO3_BATTLE_3253
/**
 * @brief Second half of vu0_move_along_xyzw: vf1 plus vf2 times vf3, stored; the accumulator takes all four parts of vf1.
 * @param out Aligned destination.
 * @see VMADD in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); create_earth_grave_attack in 3253-00.
 */
static inline void vu0_end_move_along_xyzw(void* out)
{
    asm __volatile__(
        "vmulaw.xyzw $ACC, $vf1, $vf0w\n"
        "vmaddx.xyz $vf1, $vf2, $vf3x\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}
#endif

/**
 * @brief Subtract the xyz lanes of two vectors, loading the subtrahend first.
 * @param out Receives first - second; w comes from first.
 * @param second Vector to subtract.
 * @param first Vector to subtract from.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); is_off_screen in 3454-00.
 */
static inline void vu0_subtract_loaded_xyz(void* out, const void* second, const void* first)
{
    asm __volatile__(
        "lqc2 $vf30, 0x0(%1)\n"
        "lqc2 $vf31, 0x0(%2)\n"
        "vsub.xyz $vf31, $vf31, $vf30\n"
        "sqc2 $vf31, 0x0(%0)\n"
        :
        : "r"(out), "r"(second), "r"(first)
        : "memory");
}

/**
 * @brief Subtract one vector from another in the first three components; w comes from the subtracted one.
 * @param out Aligned destination.
 * @param from Aligned start point.
 * @param to Aligned end point.
 * @see VSUB in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_003B6750 in 3454-00.
 */
static inline void vu0_difference_xyz_vf1(void* out, const void* from, const void* to)
{
    // TODO: Two statements for the same reason as in vu0_scale_xyz.
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x0(%1)\n"
        :
        : "r"(from), "r"(to));
    asm __volatile__(
        "vsub.xyz   $vf1, $vf2, $vf1\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Add a scaled direction to a point like vu0_move_along_xyz, with the result in vf4.
 * @param out Aligned destination.
 * @param point Aligned point.
 * @param direction Aligned direction.
 * @param scale Factor for the direction.
 * @see VMULAw/VMADDx in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); create_gremlin_lair_gate in 3454-00.
 */
static inline void vu0_move_along_xyz_vf4(void* out, const void* point, const void* direction, float scale)
{
    // TODO: Two statements for the same reason as in vu0_scale_xyz.
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x0(%1)\n"
        "mfc1       $8, %2\n"
        "nop\n"
        "qmtc2.ni   $8, $vf3\n"
        :
        : "r"(point), "r"(direction), "f"(scale)
        : "$8");
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmaddx.xyz $vf4, $vf2, $vf3x\n"
        "sqc2       $vf4, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Finish the difference of the two points in vf12 and vf13.
 * @param out Aligned destination; w comes from vf12.
 * @see VSUB in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); turn_direction_toward in 3454-00.
 */
static inline void vu0_store_difference_vf12_vf13(void* out)
{
    asm __volatile__(
        "vsub.xyz   $vf12, $vf12, $vf13\n"
        "sqc2       $vf12, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Turn a vector around an axis by the angle whose sine and cosine are in vf13.
 * @param side Aligned cross product of the vector and the axis (vf12).
 * @param vector Aligned vector to turn (vf16).
 * @param axis Aligned unit axis (vf14).
 * @param along Length of the vector along the axis (vf15).
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); turn_direction_toward in 3454-00, which stores vf12.
 */
static inline void vu0_turn_about_axis_vf12(const void* side, const void* vector, const void* axis, float along)
{
    asm __volatile__(
        "lqc2       $vf14, 0x0(%2)\n"
        "mfc1       $8, %3\n"
        "nop\n"
        "qmtc2.ni   $8, $vf15\n"
        "lqc2       $vf12, 0x0(%0)\n"
        "lqc2       $vf16, 0x0(%1)\n"
        "vmulx.xyz  $vf14, $vf14, $vf15x\n"
        "vmulw.xyz  $vf12, $vf12, $vf13w\n"
        "vsub.xyz   $vf16, $vf16, $vf14\n"
        "vadda.xyz  $ACC, $vf14, $vf12\n"
        "vmaddz.xyz $vf12, $vf16, $vf13z\n"
        :
        : "r"(side), "r"(vector), "r"(axis), "f"(along)
        : "$8");
}

/**
 * @brief Like vu0_difference_xyz, with the subtraction in the second statement.
 * @param out Aligned destination.
 * @param from Aligned start point; stays in vf1.
 * @param to Aligned end point.
 * @see VSUB in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_003BA0D0 in 3454-00.
 */
static inline void vu0_difference_xyz_keep_start(void* out, const void* from, const void* to)
{
    // TODO: Two statements for the same reason as in vu0_scale_xyz.
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x0(%1)\n"
        :
        : "r"(from), "r"(to));
    asm __volatile__(
        "vsub.xyz   $vf3, $vf2, $vf1\n"
        "sqc2       $vf3, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Load a direction and its scale for vu0_end_move_along_xyz; the start point is already in vf1.
 * @param direction Aligned direction (vf2).
 * @param scale Factor (vf3).
 * @see LQC2 and QMTC2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_003BA0D0 in 3454-00.
 */
static inline void vu0_load_direction_and_scale(const void* direction, float scale)
{
    asm __volatile__(
        "lqc2       $vf2, 0x0(%0)\n"
        "mfc1       $8, %1\n"
        "nop\n"
        "qmtc2.ni   $8, $vf3\n"
        :
        : "r"(direction), "f"(scale)
        : "$8");
}

/**
 * @brief Move a point along a direction by an accelerating speed, and step the speed.
 * @param point Aligned point to move.
 * @param direction Aligned direction.
 * @param motion Aligned speed (x) and acceleration (y).
 * @param seconds Length of the step.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); move_flight in 3454-00.
 */
static inline void vu0_move_accelerated_xyz(void* point, const void* direction, void* motion, float seconds)
{
    // TODO: Two statements for the same reason as in vu0_scale_xyz.
    asm __volatile__(
        "mfc1       $8, %3\n"
        "nop\n"
        "qmtc2.ni   $8, $vf4\n"
        "lqc2       $vf3, 0x0(%2)\n"
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x0(%1)\n"
        :
        : "r"(point), "r"(direction), "r"(motion), "f"(seconds)
        : "$8");
    asm __volatile__(
        "vmulx.xyz  $vf5, $vf3, $vf4x\n"
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmaddx.xyz $vf1, $vf2, $vf5x\n"
        "vaddy.x    $vf3, $vf3, $vf5y\n"
        "sqc2       $vf1, 0x0(%0)\n"
        "sqc2       $vf3, 0x0(%1)\n"
        :
        : "r"(point), "r"(motion)
        : "memory");
}

/**
 * @brief Finish the difference of the two points in vf1 and vf2, and leave it in vf3.
 * @param out Aligned destination; w is not defined.
 * @see VSUB in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); hit_actors_with_thunder_flare in 3454-00.
 */
static inline void vu0_store_difference_vf1_vf2(void* out)
{
    asm __volatile__(
        "vsub.xyz   $vf3, $vf1, $vf2\n"
        "sqc2       $vf3, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Move the point in vf1 back by the vector in vf3 and store it.
 * @param out Aligned destination; w comes from the point.
 * @see VSUB in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); hit_actors_with_thunder_flare in 3454-00.
 */
static inline void vu0_store_moved_back_vf1_vf3(void* out)
{
    asm __volatile__(
        "vsub.xyz   $vf1, $vf1, $vf3\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Subtract a second vector from the one in vf1 in the first three components.
 * @param out Aligned destination.
 * @param second Aligned vector to subtract (vf2, which stays loaded).
 * @see VSUB in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_003AA510 in 3454-00.
 */
static inline void vu0_subtract_from_vf1_xyz(void* out, const void* second)
{
    // TODO: Two statements for the same reason as in vu0_scale_xyz.
    asm __volatile__(
        "lqc2       $vf2, 0x0(%0)\n"
        :
        : "r"(second));
    asm __volatile__(
        "vsub.xyz   $vf1, $vf1, $vf2\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Load a direction (vf1) and its scale (vf3) for vu0_store_vf2_moved_along_vf1.
 * @param direction Aligned direction.
 * @param scale Factor for the direction.
 * @see LQC2 and QMTC2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_003AA510 in 3454-00.
 */
static inline void vu0_load_vf1_direction_and_scale(const void* direction, float scale)
{
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "mfc1       $8, %1\n"
        "nop\n"
        "qmtc2.ni   $8, $vf3\n"
        :
        : "r"(direction), "f"(scale)
        : "$8");
}

/**
 * @brief Move the point in vf2 along vf1 by the factor in vf3 and store it.
 * @param out Aligned destination.
 * @see VMULAw/VMADDx in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_003AA510 in 3454-00.
 */
static inline void vu0_store_vf2_moved_along_vf1(void* out)
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf2, $vf0w\n"
        "vmaddx.xyz $vf2, $vf1, $vf3x\n"
        "sqc2       $vf2, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Store the vector in vf1 with its first three components negated.
 * @param out Aligned destination.
 * @see VSUBw/VMULx in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_003AA510 in 3454-00.
 */
static inline void vu0_store_opposite_vf1(void* out)
{
    asm __volatile__(
        "vsubw.x    $vf2, $vf0, $vf0w\n"
        "vmulx.xyz  $vf1, $vf1, $vf2x\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Add a scaled direction to a point, reading the direction first; w comes from the point.
 * @param out Aligned destination.
 * @param direction Aligned direction.
 * @param point Aligned point.
 * @param scale Factor for the direction.
 * @see VMULAw/VMADDx in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); splash_dragon_zombie_attacker in 3454-00.
 */
static inline void vu0_add_scaled_xyz(void* out, const void* direction, const void* point, float scale)
{
    // TODO: Two statements for the same reason as in vu0_scale_xyz.
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x0(%1)\n"
        "mfc1       $8, %2\n"
        "nop\n"
        "qmtc2.ni   $8, $vf3\n"
        :
        : "r"(direction), "r"(point), "f"(scale)
        : "$8");
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf2, $vf0w\n"
        "vmaddx.xyz $vf2, $vf1, $vf3x\n"
        "sqc2       $vf2, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Finish moving a point against a direction, on the ground: vf1 minus vf2 times vf3 in x and z, stored.
 * @param out Aligned destination.
 * @see VMSUB in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); create_gravity_bullet_rings in 3454-00.
 */
static inline void vu0_end_move_against_xz(void* out)
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmsubx.xz  $vf1, $vf2, $vf3x\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Write vf1 - vf2 + vf3, first three components; w is the one of vf1.
 * @param out Aligned destination.
 * @see VSUB/VADD in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_azazel_attack in 3454-00.
 */
static inline void vu0_store_moved_point_vf1_vf2_vf3(void* out)
{
    // TODO: Takes the three points from an earlier load, so the registers are fixed.
    asm __volatile__(
        "vsub.xyz   $vf1, $vf1, $vf2\n"
        "vadd.xyz   $vf1, $vf1, $vf3\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Start moving from one point toward another: load the end into vf1, the start into vf2 and the part into vf3.
 * @param from Aligned start point.
 * @param to Aligned end point.
 * @param t Part of the way to go, 1 for all of it.
 * @see QMTC2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_luther in 3454-00.
 */
static inline void vu0_begin_move_toward_xyz(const void* from, const void* to, float t)
{
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x0(%1)\n"
        "mfc1       $8, %2\n"
        "nop\n"
        "qmtc2.ni   $8, $vf3\n"
        :
        : "r"(to), "r"(from), "f"(t)
        : "$8");
}

/**
 * @brief Finish moving toward a point: vf2 + (vf1 - vf2) * vf3 in the first three components, stored.
 * @param out Aligned destination; its w becomes the one of the end point.
 * @see VSUB/VMADD in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_luther in 3454-00.
 */
static inline void vu0_end_move_toward_xyz(void* out)
{
    asm __volatile__(
        "vsub.xyz   $vf1, $vf1, $vf2\n"
        "vmulaw.xyz $ACC, $vf2, $vf0w\n"
        "vmaddx.xyz $vf1, $vf1, $vf3x\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Add a scaled direction to a point like vu0_move_along_xyz, reading the factor before the vectors.
 * @param out Aligned destination.
 * @param point Aligned point.
 * @param direction Aligned direction.
 * @param scale Factor for the direction.
 * @see VMULAw/VMADDx in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_ice_needle in 3454-00.
 */
static inline void vu0_move_along_xyz_scale_first(void* out, const void* point, const void* direction, float scale)
{
    // TODO: Two statements for the same reason as in vu0_scale_xyz.
    asm __volatile__(
        "mfc1       $8, %2\n"
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x0(%1)\n"
        "qmtc2.ni   $8, $vf3\n"
        :
        : "r"(point), "r"(direction), "f"(scale)
        : "$8");
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmaddx.xyz $vf1, $vf2, $vf3x\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Add a scaled direction to a point like vu0_move_along_xyz, working in vf2 to vf4.
 * @param out Aligned destination.
 * @param point Aligned point.
 * @param direction Aligned direction.
 * @param scale Factor for the direction.
 * @see VMULAw/VMADDx in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); trace_battle_ray in 3454-00.
 */
static inline void vu0_move_along_xyz_vf2(void* out, const void* point, const void* direction, float scale)
{
    // TODO: Two statements for the same reason as in vu0_scale_xyz.
    asm __volatile__(
        "lqc2       $vf2, 0x0(%0)\n"
        "lqc2       $vf3, 0x0(%1)\n"
        "mfc1       $8, %2\n"
        "nop\n"
        "qmtc2.ni   $8, $vf4\n"
        :
        : "r"(point), "r"(direction), "f"(scale)
        : "$8");
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf2, $vf0w\n"
        "vmaddx.xyz $vf2, $vf3, $vf4x\n"
        "sqc2       $vf2, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Write vf1 + vf2 - vf3, first three components; w is the one of vf1.
 * @param out Aligned destination.
 * @see VADD/VSUB in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_stag_beetle_skill_1 in 3454-00.
 */
static inline void vu0_store_offset_vf1_vf2_vf3(void* out)
{
    // TODO: Takes the three points from an earlier load, so the registers are fixed.
    asm __volatile__(
        "vadd.xyz   $vf2, $vf1, $vf2\n"
        "vsub.xyz   $vf1, $vf2, $vf3\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Start a weighted sum of two points: load them into vf1/vf2 and their weights into vf3/vf4.
 * @param first Aligned first point.
 * @param second Aligned second point.
 * @param weight0 Weight of the first point.
 * @param weight1 Weight of the second point.
 * @see QMTC2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_machine05_skill_2 in 3454-00.
 */
static inline void vu0_begin_weighted_sum_xyz(const void* first, const void* second, float weight0, float weight1)
{
    asm __volatile__(
        "lqc2     $vf1, 0x0(%0)\n"
        "lqc2     $vf2, 0x0(%1)\n"
        "mfc1     $8, %2\n"
        "mfc1     $9, %3\n"
        "qmtc2.ni $8, $vf3\n"
        "qmtc2.ni $9, $vf4\n"
        :
        : "r"(first), "r"(second), "f"(weight0), "f"(weight1)
        : "$8", "$9");
}

/**
 * @brief Finish a weighted sum of two points: vf1 * vf3 + vf2 * vf4 in the first three components, stored.
 * @param out Aligned destination; its w is the one of the first point.
 * @see VMULA/VMADD in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_machine05_skill_2 in 3454-00.
 */
static inline void vu0_end_weighted_sum_xyz(void* out)
{
    asm __volatile__(
        "vmulax.xyz $ACC, $vf1, $vf3x\n"
        "vmaddx.xyz $vf1, $vf2, $vf4x\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Scale the vector in vf1 by vf3, take it away from the point in vf2, and store only the scaled vector.
 * @param scaled Aligned destination of vf1 * vf3.
 * @param moved Destination for the moved point; it is worked out but not written.
 * @see VMUL/VSUB in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_gabriel_celesta_lightning_feather in 3454-00.
 */
static inline void vu0_store_scaled_vf1(void* scaled, void* moved)
{
    // TODO: The original works out the second address here and never stores to it; I haven't worked out why.
    asm __volatile__("" : : "r"(moved));
    asm __volatile__(
        "vmulx.xyz $vf1, $vf1, $vf3x\n"
        "vsub.xyz  $vf2, $vf2, $vf1\n"
        "sqc2      $vf1, 0x0(%0)\n"
        :
        : "r"(scaled)
        : "memory");
}

/**
 * @brief Store the length of the vector whose squared components are in vf24 in out.x.
 * @param out Aligned destination.
 * @see VSQRT in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); calculate_breath_fade_start in 3454-00.
 */
static inline void vu0_store_length_vf24(void* out)
{
    asm __volatile__(
        "vaddw.xyz $vf25, $vf0, $vf0w\n"
        "vadday.x  $ACC, $vf24, $vf24y\n"
        "vmaddz.x  $vf24, $vf25, $vf24z\n"
        "vsqrt     $Q, $vf24x\n"
        "vwaitq\n"
        "vaddq.x   $vf24, $vf0, $Q\n"
        "sqc2      $vf24, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Load the start and step of a walk into vf3 and vf4, its scale into vf2, and clear the xyz sum in vf1.
 * @param start Aligned start.
 * @param step Aligned step.
 * @param scale Aligned scale.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); calculate_breath_fade_start in 3454-00.
 */
static inline void vu0_begin_scaled_walk(const void* start, const void* step, const void* scale)
{
    asm __volatile__(
        "lqc2      $vf3, 0x0(%0)\n"
        "lqc2      $vf4, 0x0(%1)\n"
        "vmulx.xyz $vf1, $vf0, $vf0x\n"
        "lqc2      $vf2, 0x0(%2)\n"
        :
        : "r"(start), "r"(step), "r"(scale)
        : "memory");
}

/**
 * @brief Move a point over a time step the way the attack at update_cockatrice_rockfall does it.
 * @param point Aligned point to move.
 * @param velocity Aligned velocity (loaded into vf5, but not used).
 * @param seconds Length of the step.
 * @see VMULAx/VMADDw in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_cockatrice_rockfall in 3454-00.
 */
static inline void vu0_step_point_xyz(void* point, const void* velocity, float seconds)
{
    asm __volatile__(
        "mfc1       $2, %2\n"
        "nop\n"
        "qmtc2.ni   $2, $vf6\n"
        "lqc2       $vf4, 0x0(%0)\n"
        "lqc2       $vf5, 0x0(%1)\n"
        "vmulax.xyz $ACC, $vf4, $vf6x\n"
        "vmaddw.xyz $vf4, $vf4, $vf0w\n"
        "sqc2       $vf4, 0x0(%0)\n"
        :
        : "r"(point), "r"(velocity), "f"(seconds)
        : "$2", "memory");
}

/**
 * @brief Scale a direction, then subtract it from a point; w comes from the point.
 * @param out Aligned destination.
 * @param direction Aligned direction.
 * @param point Aligned point.
 * @param scale Factor for the direction.
 * @see VMULx/VSUB in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_strayer_void_skill in 3454-00.
 */
static inline void vu0_scale_and_subtract_xyz(void* out, const void* direction, const void* point, float scale)
{
    // TODO: Two statements for the same reason as in vu0_scale_xyz.
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x0(%1)\n"
        "mfc1       $8, %2\n"
        "nop\n"
        "qmtc2.ni   $8, $vf3\n"
        :
        : "r"(direction), "r"(point), "f"(scale)
        : "$8");
    asm __volatile__(
        "vmulx.xyz  $vf1, $vf1, $vf3x\n"
        "vsub.xyz   $vf2, $vf2, $vf1\n"
        "sqc2       $vf2, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Scale the direction in vf1 by vf3.x, step the point in vf2 back by it and store both.
 * @param direction Aligned destination of the scaled direction.
 * @param point Aligned destination of the moved point.
 * @see vmulx, vsub and sqc2 in the VU User's Manual.
 */
static inline void vu0_store_scaled_and_moved_back_vf1_vf2_vf3(void* direction, void* point)
{
    asm __volatile__(
        "vmulx.xyz  $vf1, $vf1, $vf3x\n"
        "vsub.xyz   $vf2, $vf2, $vf1\n"
        "sqc2       $vf1, 0x0(%0)\n"
        "sqc2       $vf2, 0x0(%1)\n"
        :
        : "r"(direction), "r"(point)
        : "memory");
}

/**
 * @brief Load a direction into vf2, a length into vf3.x and a point into vf1.
 * @param direction Aligned direction.
 * @param length Length to scale the direction by.
 * @param point Aligned point.
 * @see lqc2 and qmtc2.ni in the VU User's Manual; the scaling is in vu0_store_ends_around_vf1_vf2_vf3.
 */
static inline void vu0_load_direction_length_point(const void* direction, float length, const void* point)
{
    asm __volatile__(
        "lqc2       $vf2, 0x0(%0)\n"
        "mfc1       $8, %1\n"
        "nop\n"
        "qmtc2.ni   $8, $vf3\n"
        "lqc2       $vf1, 0x0(%2)\n"
        :
        : "r"(direction), "f"(length), "r"(point)
        : "$8");
}

/**
 * @brief Scale the direction in vf2 by vf3.x and store the points it reaches backwards and forwards from vf1.
 * @param back Aligned destination of the point behind.
 * @param ahead Aligned destination of the point ahead.
 * @see vmulx, vsub, vadd and sqc2 in the VU User's Manual.
 */
static inline void vu0_store_ends_around_vf1_vf2_vf3(void* back, void* ahead)
{
    asm __volatile__(
        "vmulx.xyz  $vf2, $vf2, $vf3x\n"
        "vsub.xyz   $vf4, $vf1, $vf2\n"
        "vadd.xyz   $vf5, $vf1, $vf2\n"
        "sqc2       $vf4, 0x0(%0)\n"
        "sqc2       $vf5, 0x0(%1)\n"
        :
        : "r"(back), "r"(ahead)
        : "memory");
}

/**
 * @brief Subtract a scaled direction from a point; the whole point goes through the accumulator.
 * @param out Aligned destination.
 * @param point Aligned point.
 * @param direction Aligned direction.
 * @param scale Factor for the direction.
 * @see VMULAw/VMSUBx in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_fairy_arts in 3454-00.
 */
static inline void vu0_move_against_xyzw(void* out, const void* point, const void* direction, float scale)
{
    // TODO: Two statements for the same reason as in vu0_scale_xyz.
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x0(%1)\n"
        "mfc1       $8, %2\n"
        "nop\n"
        "qmtc2.ni   $8, $vf3\n"
        :
        : "r"(point), "r"(direction), "f"(scale)
        : "$8");
    asm __volatile__(
        "vmulaw.xyzw $ACC, $vf1, $vf0w\n"
        "vmsubx.xyz $vf1, $vf2, $vf3x\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Blend two vectors linearly like vu0_blend_xyzw, moving the blend position through a fixed register.
 *
 * The fixed register and the operand order are what give the original registers around the call.
 * @param out Aligned destination.
 * @param from Aligned vector at zero.
 * @param to Aligned vector at one.
 * @param t Blend position.
 * @see VMULAx/VMADDx in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_sound_wave in 3454-00.
 */
static inline void vu0_blend_xyzw_fixed(void* out, const void* from, const void* to, float t)
{
    asm __volatile__(
        "lqc2        $vf4, 0x0(%2)\n"
        "lqc2        $vf5, 0x0(%3)\n"
        "mfc1        $2, %0\n"
        "nop\n"
        "qmtc2.ni    $2, $vf6\n"
        "vaddw.x     $vf7, $vf0, $vf0w\n"
        "vsub.x      $vf7, $vf7, $vf6\n"
        "vmulax.xyzw $ACC, $vf4, $vf6x\n"
        "vmaddx.xyzw $vf6, $vf5, $vf7x\n"
        "sqc2        $vf6, 0x0(%1)\n"
        :
        : "f"(t), "r"(out), "r"(to), "r"(from)
        : "$2", "memory");
}

/**
 * @brief Finish moving a point along a direction, on the ground: vf1 plus vf2 times vf3 in x and z, stored.
 * @param out Aligned destination.
 * @see VMADD in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_frozen_dagger in 3454-00.
 */
static inline void vu0_end_move_along_xz(void* out)
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmaddx.xz  $vf1, $vf2, $vf3x\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Store ones in the xyz lanes of a vector, with vf1's w.
 * @param out Aligned destination.
 * @see VADDbc in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_frozen_dagger in 3454-00.
 */
static inline void vu0_store_ones_xyz(void* out)
{
    asm __volatile__(
        "vaddw.xyz $vf1, $vf0, $vf0w\n"
        "sqc2      $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Store the distance between the points in vf1 and vf2 in out.x.
 * @param out Aligned destination.
 * @see VSQRT in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_frozen_dagger in 3454-00.
 */
static inline void vu0_store_distance_vf1_vf2(void* out)
{
    asm __volatile__(
        "vsub.xyz  $vf24, $vf1, $vf2\n"
        "vmul.xyz  $vf24, $vf24, $vf24\n"
        "vaddw.xyz $vf25, $vf0, $vf0w\n"
        "vadday.x  $ACC, $vf24, $vf24y\n"
        "vmaddz.x  $vf24, $vf25, $vf24z\n"
        "vsqrt     $Q, $vf24x\n"
        "vwaitq\n"
        "vaddq.x   $vf24, $vf0, $Q\n"
        "sqc2      $vf24, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Store the difference in vf3 and its absolute value in vf4 together.
 * @param difference Aligned destination of vf3.
 * @param size Aligned destination of vf4.
 * @see SQC2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); step_path in 3454-00.
 */
static inline void vu0_store_vf3_vf4(void* difference, void* size)
{
    asm __volatile__(
        "sqc2 $vf3, 0x0(%0)\n"
        "sqc2 $vf4, 0x0(%1)\n"
        :
        : "r"(difference), "r"(size)
        : "memory");
}

/**
 * @brief Load the center of a ring into vf25 and the inner and outer sizes, each moved by its own offset, into vf28 and vf29.
 * @param inner_size Radius and height of the inner circle.
 * @param inner_offset Offset added to the inner size.
 * @param outer_size Radius and height of the outer circle.
 * @param outer_offset Offset added to the outer size.
 * @param center Center of the ring.
 * @see lqc2 and vadd in the VU0 (COP2) chapters of the EE Core Instruction Set Manual; battle overlay 0x3A0984.
 */
static inline void vu0_load_ring_frame(const void* inner_size, const void* inner_offset, const void* outer_size, const void* outer_offset, const void* center)
{
    asm __volatile__(
        "lqc2 $vf28, 0x0(%0)\n"
        "lqc2 $vf1, 0x0(%1)\n"
        "lqc2 $vf29, 0x0(%2)\n"
        "lqc2 $vf2, 0x0(%3)\n"
        "lqc2 $vf25, 0x0(%4)\n"
        "vadd.xyz $vf28, $vf28, $vf1\n"
        "vadd.xyz $vf29, $vf29, $vf2\n"
        :
        : "r"(inner_size), "r"(inner_offset), "r"(outer_size), "r"(outer_offset), "r"(center)
        : "memory");
}

/**
 * @brief Store the distance of both corners of the bounds in vf26 and vf27 from the origin in vf24.
 * @param min_distance Receives the distance of the lower corner in x.
 * @param max_distance Receives the distance of the upper corner in x.
 * @see vsqrt and vwaitq in the VU0 (COP2) chapters of the EE Core Instruction Set Manual; battle overlay 0x3A1108.
 */
static inline void vu0_store_bounds_distances(void* min_distance, void* max_distance)
{
    asm __volatile__(
        "vaddw.xyz $vf25, $vf0, $vf0w\n"
        "vsub.xyz $vf26, $vf26, $vf24\n"
        "vsub.xyz $vf27, $vf27, $vf24\n"
        "vmul.xyz $vf26, $vf26, $vf26\n"
        "vmul.xyz $vf27, $vf27, $vf27\n"
        "vadday.x $ACC, $vf26, $vf26y\n"
        "vmaddz.x $vf26, $vf25, $vf26z\n"
        "vsqrt $Q, $vf26x\n"
        "vadday.x $ACC, $vf27, $vf27y\n"
        "vmaddz.x $vf27, $vf25, $vf27z\n"
        "vwaitq\n"
        "vaddq.x $vf26, $vf0, $Q\n"
        "vsqrt $Q, $vf27x\n"
        "sqc2 $vf26, 0x0(%0)\n"
        "vwaitq\n"
        "vaddq.x $vf27, $vf0, $Q\n"
        "sqc2 $vf27, 0x0(%1)\n"
        :
        : "r"(min_distance), "r"(max_distance)
        : "memory");
}

/**
 * @brief Finish blending from vf20 to vf21 by the factor in vf1x (its complement is in vf2w) and store the result.
 * @param out Aligned destination.
 * @see VMULAx/VMADDw in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); advance_breath_particles in 3454-00.
 */
static inline void vu0_store_blend_vf20_vf21(void* out)
{
    asm __volatile__(
        "vmulax.xyz $ACC, $vf21, $vf1x\n"
        "vmaddw.xyz $vf1, $vf20, $vf2w\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Finish blending from vf21 to vf22 by the factor in vf1x (its complement is in vf2w) and store the result.
 * @param out Aligned destination.
 * @see VMULAx/VMADDw in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); advance_breath_particles in 3454-00.
 */
static inline void vu0_store_blend_vf21_vf22(void* out)
{
    asm __volatile__(
        "vmulax.xyz $ACC, $vf22, $vf1x\n"
        "vmaddw.xyz $vf1, $vf21, $vf2w\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Store the point in vf1 and the same point moved by the origin in vf25.
 * @param local Receives the point.
 * @param world Receives the moved point.
 * @see VADD in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); advance_breath_particles in 3454-00.
 */
static inline void vu0_store_point_and_world(void* local, void* world)
{
    asm __volatile__(
        "vadd.xyz $vf2, $vf1, $vf25\n"
        "sqc2     $vf1, 0x0(%0)\n"
        "sqc2     $vf2, 0x0(%1)\n"
        :
        : "r"(local), "r"(world)
        : "memory");
}

/**
 * @brief Move the point in vf1 by the origin in vf25 and store it.
 * @param world Receives the moved point.
 * @see VADD in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); advance_breath_particles in 3454-00.
 */
static inline void vu0_store_world_point(void* world)
{
    asm __volatile__(
        "vadd.xyz $vf1, $vf1, $vf25\n"
        "sqc2     $vf1, 0x0(%0)\n"
        :
        : "r"(world)
        : "memory");
}

/**
 * @brief Turn a vector of random fractions into one with components between -1 and 1 (1 - 2 * vector).
 * @param out Aligned destination.
 * @param vector Aligned vector.
 * @see VADDAw/VMSUBw in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); emit_breath_particles in 3454-00.
 */
static inline void vu0_signed_fractions(void* out, const void* vector)
{
    // TODO: Two statements for the same reason as in vu0_scale_xyz.
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "vaddw.w    $vf2, $vf0, $vf0w\n"
        :
        : "r"(vector));
    asm __volatile__(
        "vaddaw.xyz $ACC, $vf0, $vf0w\n"
        "vmsubw.xyz $vf1, $vf1, $vf2w\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Add a scaled direction to the point in vf29; w comes from the direction.
 * @param out Aligned destination.
 * @param direction Aligned direction.
 * @param scale Factor for the direction.
 * @see VMULAw/VMADDx in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); emit_breath_particles in 3454-00.
 */
static inline void vu0_move_vf29_along_xyz(void* out, const void* direction, float scale)
{
    // TODO: Two statements for the same reason as in vu0_scale_xyz.
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "mfc1       $8, %1\n"
        "nop\n"
        "qmtc2.ni   $8, $vf2\n"
        :
        : "r"(direction), "f"(scale)
        : "$8");
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf29, $vf0w\n"
        "vmaddx.xyz $vf1, $vf1, $vf2x\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Scale the unit corner in vf1 by the inner ring size from vu0_load_ring_frame and store it around the ring's center.
 * @param out Aligned destination.
 * @see VMULAw/VMADD in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); battle overlay 0x3A0000.
 */
static inline void vu0_store_inner_ring_corner_vf1(void* out)
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf25, $vf0w\n"
        "vmadd.xyz $vf5, $vf28, $vf1\n"
        "sqc2 $vf5, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Scale the unit corner in vf2 by the inner ring size from vu0_load_ring_frame and store it around the ring's center.
 * @param out Aligned destination.
 * @see vu0_store_inner_ring_corner_vf1.
 */
static inline void vu0_store_inner_ring_corner_vf2(void* out)
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf25, $vf0w\n"
        "vmadd.xyz $vf5, $vf28, $vf2\n"
        "sqc2 $vf5, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Scale the unit corner in vf3 by the inner ring size from vu0_load_ring_frame and store it around the ring's center.
 * @param out Aligned destination.
 * @see vu0_store_inner_ring_corner_vf1.
 */
static inline void vu0_store_inner_ring_corner_vf3(void* out)
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf25, $vf0w\n"
        "vmadd.xyz $vf5, $vf28, $vf3\n"
        "sqc2 $vf5, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Scale the unit corner in vf4 by the inner ring size from vu0_load_ring_frame and store it around the ring's center.
 * @param out Aligned destination.
 * @see vu0_store_inner_ring_corner_vf1.
 */
static inline void vu0_store_inner_ring_corner_vf4(void* out)
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf25, $vf0w\n"
        "vmadd.xyz $vf5, $vf28, $vf4\n"
        "sqc2 $vf5, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Scale the unit corner in vf1 by the outer ring size from vu0_load_ring_frame and store it around the ring's center.
 * @param out Aligned destination.
 * @see vu0_store_inner_ring_corner_vf1.
 */
static inline void vu0_store_outer_ring_corner_vf1(void* out)
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf25, $vf0w\n"
        "vmadd.xyz $vf5, $vf29, $vf1\n"
        "sqc2 $vf5, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Scale the unit corner in vf2 by the outer ring size from vu0_load_ring_frame and store it around the ring's center.
 * @param out Aligned destination.
 * @see vu0_store_inner_ring_corner_vf1.
 */
static inline void vu0_store_outer_ring_corner_vf2(void* out)
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf25, $vf0w\n"
        "vmadd.xyz $vf5, $vf29, $vf2\n"
        "sqc2 $vf5, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Scale the unit corner in vf3 by the outer ring size from vu0_load_ring_frame and store it around the ring's center.
 * @param out Aligned destination.
 * @see vu0_store_inner_ring_corner_vf1.
 */
static inline void vu0_store_outer_ring_corner_vf3(void* out)
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf25, $vf0w\n"
        "vmadd.xyz $vf5, $vf29, $vf3\n"
        "sqc2 $vf5, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Scale the unit corner in vf4 by the outer ring size from vu0_load_ring_frame and store it around the ring's center.
 * @param out Aligned destination.
 * @see vu0_store_inner_ring_corner_vf1.
 */
static inline void vu0_store_outer_ring_corner_vf4(void* out)
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf25, $vf0w\n"
        "vmadd.xyz $vf5, $vf29, $vf4\n"
        "sqc2 $vf5, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Load a vector into vf4.
 * @param vector Aligned source.
 * @see lqc2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); battle overlay 0x3A0000.
 */
static inline void vu0_load_vf4(const void* vector)
{
    asm __volatile__("lqc2 $vf4, 0x0(%0)\n" : : "r"(vector) : "memory");
}

/**
 * @brief Load the spin of a battle particle: speed into vf7, acceleration into vf8 and start angle into vf9.
 * @param speed Aligned vector loaded into vf7.
 * @param acceleration Aligned vector loaded into vf8.
 * @param angle Aligned vector loaded into vf9.
 * @see lqc2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); start_tiled_spark_trail in 3454-00.
 */
static inline void vu0_load_spin_vf7_vf8_vf9(const void* speed, const void* acceleration, const void* angle)
{
    asm __volatile__(
        "lqc2 $vf7, 0x0(%0)\n"
        "lqc2 $vf8, 0x0(%1)\n"
        "lqc2 $vf9, 0x0(%2)\n"
        :
        : "r"(speed), "r"(acceleration), "r"(angle)
        : "memory");
}

/**
 * @brief Load the path of a battle particle into vf3, vf4 and vf5.
 * @param direction Aligned vector loaded into vf3.
 * @param second Aligned vector loaded into vf4.
 * @param third Aligned vector loaded into vf5.
 * @see lqc2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); start_tiled_spark_trail in 3454-00.
 */
static inline void vu0_load_path_vf3_vf4_vf5(const void* direction, const void* second, const void* third)
{
    asm __volatile__(
        "lqc2 $vf3, 0x0(%0)\n"
        "lqc2 $vf4, 0x0(%1)\n"
        "lqc2 $vf5, 0x0(%2)\n"
        :
        : "r"(direction), "r"(second), "r"(third)
        : "memory");
}

/**
 * @brief Work out the path offset in vf6 for the time in vf21 and its square in vf22, then load the start into vf1.
 * @param start Aligned start position.
 * @see vu0_load_path_vf3_vf4_vf5; Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf).
 */
static inline void vu0_path_offset_vf6(const void* start)
{
    asm __volatile__(
        "vmulx.xyz $vf6, $vf4, $vf21x\n"
        "vmulx.xyz $vf22, $vf3, $vf22x\n"
        "vmula.xyz $ACC, $vf6, $vf3\n"
        "vmadd.xyz $vf6, $vf5, $vf22\n"
        "lqc2 $vf1, 0x0(%0)\n"
        :
        : "r"(start)
        : "memory");
}

/**
 * @brief Work out the spin angles in vf10 for the time in vf22.
 * @param base Aligned base angles.
 * @see vu0_load_spin_vf7_vf8_vf9; Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf).
 */
static inline void vu0_spin_angle_vf10(const void* base)
{
    asm __volatile__(
        "lqc2 $vf11, 0x0(%0)\n"
        "vmulx.x $vf20, $vf22, $vf22x\n"
        "vmulaw.xyz $ACC, $vf11, $vf0w\n"
        "vmaddax.xyz $ACC, $vf8, $vf22x\n"
        "vmaddx.xyz $vf10, $vf9, $vf20x\n"
        :
        : "r"(base)
        : "memory");
}

/**
 * @brief Start a walk: load the scaled step into vf2 and the start into vf1.
 * @param scale Step scale.
 * @param step Aligned step vector.
 * @param start Aligned start position.
 * @see vu0_walk_back_vf1_vf2; Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf).
 */
static inline void vu0_begin_walk_vf1_vf2(float scale, const void* step, const void* start)
{
    asm __volatile__(
        "mfc1 $8, %0\n"
        "nop\n"
        "qmtc2.ni $8, $vf3\n"
        "lqc2 $vf2, 0x0(%1)\n"
        "lqc2 $vf1, 0x0(%2)\n"
        "vmulx.xyz $vf2, $vf2, $vf3x\n"
        :
        : "f"(scale), "r"(step), "r"(start)
        : "$8", "memory");
}

/**
 * @brief Step vf1 back by vf2 and store it.
 * @param out Aligned destination.
 * @see vu0_begin_walk_vf1_vf2; Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf).
 */
static inline void vu0_walk_back_vf1_vf2(void* out)
{
    asm __volatile__(
        "vsub.xyz $vf1, $vf1, $vf2\n"
        "sqc2 $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Move the point in vf1 along a direction by a speed for a frame's time.
 * @param direction Aligned direction.
 * @param speed Distance per tick.
 * @param delta Ticks of the frame.
 * @see VMULAw/VMADDx in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_fire_bolt in 3454-00.
 */
static inline void vu0_advance_vf1(const void* direction, float speed, const float& delta)
{
    asm __volatile__(
        "mfc1       $8, %1\n"
        "mfc1       $9, %2\n"
        "qmtc2.ni   $8, $vf3\n"
        "qmtc2.ni   $9, $vf4\n"
        "lqc2       $vf2, 0x0(%0)\n"
        "vmulx.x    $vf3, $vf3, $vf4x\n"
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmaddx.xyz $vf1, $vf2, $vf3x\n"
        :
        : "r"(direction), "f"(speed), "f"(delta)
        : "$8", "$9");
}

/**
 * @brief Leave in vf1 a point moved along a direction by a speed for a part of a frame's time.
 * @param direction Aligned direction.
 * @param position Aligned point.
 * @param speed Distance per tick.
 * @param delta Ticks of the frame.
 * @param factor Part of the time to use.
 * @see vu0_advance_vf1.
 */
static inline void vu0_load_vf1_advanced(const void* direction, const void* position, float speed, const float& delta, float factor)
{
    asm __volatile__(
        "lqc2       $vf2, 0x0(%1)\n"
        "mfc1       $8, %2\n"
        "mfc1       $9, %3\n"
        "mfc1       $10, %4\n"
        "qmtc2.ni   $8, $vf3\n"
        "qmtc2.ni   $9, $vf4\n"
        "qmtc2.ni   $10, $vf5\n"
        "lqc2       $vf1, 0x0(%0)\n"
        "vmulx.xyz  $vf2, $vf2, $vf3x\n"
        "vmulx.x    $vf4, $vf4, $vf5x\n"
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmaddx.xyz $vf1, $vf2, $vf4x\n"
        :
        : "r"(position), "r"(direction), "f"(speed), "f"(delta), "f"(factor)
        : "$8", "$9", "$10");
}

/**
 * @brief Store a point moved back by a distance along the direction in vf2.
 * @param place Aligned point.
 * @param distance Distance to go back.
 * @param out Aligned destination.
 * @see VMULAw/VMSUBx in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_meteor_swarm_spell in 3454-00.
 */
static inline void vu0_move_back_along_vf2(const void* place, float distance, void* out)
{
    // TODO: Two statements for the same reason as in vu0_scale_xyz.
    asm __volatile__(
        "lqc2        $vf1, 0x0(%0)\n"
        "mfc1        $8, %1\n"
        "nop\n"
        "qmtc2.ni    $8, $vf3\n"
        :
        : "r"(place), "f"(distance)
        : "$8");
    asm __volatile__(
        "vmulaw.xyzw $ACC, $vf1, $vf0w\n"
        "vmsubx.xyz  $vf1, $vf2, $vf3x\n"
        "sqc2        $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Load a path's start into vf1 and its three directions into vf3 to vf5, and clear w of vf2.
 * @param start Aligned start.
 * @param first Aligned first direction.
 * @param second Aligned second direction.
 * @param third Aligned third direction.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_tiled_sparks in 3454-00.
 */
static inline void vu0_load_path_vf1_vf3_vf4_vf5(const void* start, const void* first, const void* second, const void* third)
{
    asm __volatile__(
        "lqc2 $vf1, 0x0(%0)\n"
        "lqc2 $vf3, 0x0(%1)\n"
        "lqc2 $vf4, 0x0(%2)\n"
        "lqc2 $vf5, 0x0(%3)\n"
        "vaddx.w $vf2, $vf0, $vf0x\n"
        :
        : "r"(start), "r"(first), "r"(second), "r"(third)
        : "memory");
}

/**
 * @brief Load the speed, the acceleration and the start of a turn into vf8, vf9 and vf11.
 * @param speed Aligned speed.
 * @param acceleration Aligned acceleration.
 * @param start Aligned start angles.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_tiled_sparks in 3454-00.
 */
static inline void vu0_load_spin_vf8_vf9_vf11(const void* speed, const void* acceleration, const void* start)
{
    asm __volatile__(
        "lqc2 $vf8, 0x0(%0)\n"
        "lqc2 $vf9, 0x0(%1)\n"
        "lqc2 $vf11, 0x0(%2)\n"
        :
        : "r"(speed), "r"(acceleration), "r"(start)
        : "memory");
}

/**
 * @brief Store the offset from one point to another and leave the first point in vf1.
 * @param from Aligned first point.
 * @param to Aligned second point.
 * @param out Aligned destination of to - from; w comes from to.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_tiled_sparks in 3454-00.
 */
static inline void vu0_store_difference_vf2(const void* from, const void* to, void* out)
{
    asm __volatile__(
        "lqc2 $vf1, 0x0(%0)\n"
        "lqc2 $vf2, 0x0(%1)\n"
        "vsub.xyz $vf2, $vf2, $vf1\n"
        "sqc2 $vf2, 0x0(%2)\n"
        :
        : "r"(from), "r"(to), "r"(out)
        : "memory");
}

/**
 * @brief Load a direction into vf2 and scale it.
 * @param scale Factor.
 * @param direction Aligned direction.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_tiled_sparks in 3454-00.
 */
static inline void vu0_load_scaled_vf2(float scale, const void* direction)
{
    asm __volatile__(
        "mfc1 $8, %0\n"
        "lqc2 $vf2, 0x0(%1)\n"
        "qmtc2.ni $8, $vf3\n"
        "vmulx.xyz $vf2, $vf2, $vf3x\n"
        :
        : "f"(scale), "r"(direction)
        : "$8", "memory");
}

/**
 * @brief Move the point in vf1 by the step in vf2 and store it.
 * @param out Aligned destination.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_tiled_sparks in 3454-00.
 */
static inline void vu0_store_advanced_vf1(void* out)
{
    asm __volatile__(
        "vadd.xyz $vf1, $vf1, $vf2\n"
        "sqc2 $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Move the point in vf10 along vf1 by the x of vf2 and store it.
 * @param out Aligned destination.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_tiled_sparks in 3454-00.
 */
static inline void vu0_store_advanced_vf10(void* out)
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf10, $vf0w\n"
        "vmaddx.xyz $vf10, $vf1, $vf2x\n"
        "sqc2 $vf10, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Add a scaled offset to a point: vf10 = vf10 + vf11 * vf12x.
 * @param point Aligned point to move.
 * @param offset Aligned offset.
 * @param scale Factor for the offset.
 * @see VMULAw/VMADD in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); BattleThunderModel::emit_strands in 3454-00.
 */
static inline void vu0_add_spread_xyz(void* point, const void* offset, float scale)
{
    // TODO: Two statements for the same reason as in vu0_scale_xyz.
    asm __volatile__(
        "mfc1       $8, %2\n"
        "lqc2       $vf10, 0x0(%0)\n"
        "qmtc2.ni   $8, $vf12\n"
        "lqc2       $vf11, 0x0(%1)\n"
        :
        : "r"(point), "r"(offset), "f"(scale)
        : "$8");
    asm __volatile__(
        "vmulx.xyz  $vf13, $vf10, $vf12x\n"
        "vmulaw.xyz $ACC, $vf10, $vf0w\n"
        "vmadd.xyz  $vf10, $vf11, $vf13\n"
        "sqc2       $vf10, 0x0(%0)\n"
        :
        : "r"(point)
        : "memory");
}

/**
 * @brief Finish the difference of the two points in vf1 and vf2, and leave it in vf1.
 * @param out Aligned destination; w comes from the first point.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_003BAFB0 in 3454-00.
 */
static inline void vu0_store_vf2_minus_vf1(void* out)
{
    asm __volatile__(
        "vsub.xyz   $vf1, $vf2, $vf1\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Store the point in vf2, and the point one step back from it along the direction in vf1 and the scale in vf3.
 * @param from Aligned destination of the point.
 * @param to Aligned destination of the point after the step, which stays in vf2.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_003BAFB0 in 3454-00.
 */
static inline void vu0_store_step_back_vf2(void* from, void* to)
{
    asm __volatile__(
        "sqc2       $vf2, 0x0(%0)\n"
        "vmulaw.xyz $ACC, $vf2, $vf0w\n"
        "vmsubx.xyz $vf2, $vf1, $vf3x\n"
        "sqc2       $vf2, 0x0(%1)\n"
        :
        : "r"(from), "r"(to)
        : "memory");
}

/**
 * @brief Load two points, a direction and its scale into vf1 to vf4, ready for vu0_move_points_vf1_vf4.
 * @param first Aligned point loaded into vf1.
 * @param direction Aligned direction loaded into vf2.
 * @param scale Scale moved into the x component of vf3.
 * @param second Aligned point loaded into vf4.
 * @see lqc2 and qmtc2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_003C6D60 in 3454-00.
 */
static inline void vu0_load_points_and_step(const void* first, const void* direction, float scale, const void* second)
{
    asm __volatile__(
        "lqc2 $vf1, 0x0(%0)\n"
        "lqc2 $vf2, 0x0(%1)\n"
        "mfc1 $8, %2\n"
        "nop\n"
        "qmtc2.ni $8, $vf3\n"
        "lqc2 $vf4, 0x0(%3)\n"
        :
        : "r"(first), "r"(direction), "f"(scale), "r"(second)
        : "$8", "memory");
}

/**
 * @brief Move the points in vf1 and vf4 along the direction in vf2, scaled by vf3x, and store their x, y and z with
 *        the w they were loaded with.
 * @param first Receives the point in vf1.
 * @param second Receives the point in vf4.
 * @see vu0_load_points_and_step; Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf).
 */
static inline void vu0_move_points_vf1_vf4(void* first, void* second)
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmaddx.xyz $vf1, $vf2, $vf3x\n"
        "vmulaw.xyz $ACC, $vf4, $vf0w\n"
        "vmaddx.xyz $vf4, $vf2, $vf3x\n"
        "sqc2 $vf1, 0x0(%0)\n"
        "sqc2 $vf4, 0x0(%1)\n"
        :
        : "r"(first), "r"(second)
        : "memory");
}

/**
 * @brief Load two vectors into vf1 and vf2, and add them in the first three components of vf1.
 * @param first Aligned first vector; w stays in vf1.
 * @param second Aligned second vector, which stays in vf2.
 * @see VADD in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_fairy_light in 3454-00.
 */
static inline void vu0_load_sum_vf1(const void* first, const void* second)
{
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x0(%1)\n"
        "vadd.xyz   $vf1, $vf1, $vf2\n"
        :
        : "r"(first), "r"(second));
}

/**
 * @brief Load a vector into vf2 and a scale into the x component of vf3.
 * @param vector Aligned vector.
 * @param scale Scale.
 * @see lqc2 and qmtc2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_fairy_light in 3454-00.
 */
static inline void vu0_load_vf2_and_scale(const void* vector, float scale)
{
    asm __volatile__(
        "mfc1       $8, %1\n"
        "lqc2       $vf2, 0x0(%0)\n"
        "qmtc2.ni   $8, $vf3\n"
        :
        : "r"(vector), "f"(scale)
        : "$8");
}

/**
 * @brief Store the sum of the vectors in vf2 and vf1, scaled by vf3x.
 * @param out Aligned destination; w comes from vf2.
 * @see VADD/VMULx in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_fairy_light in 3454-00.
 */
static inline void vu0_store_scaled_sum_vf2(void* out)
{
    asm __volatile__(
        "vadd.xyz   $vf2, $vf2, $vf1\n"
        "vmulx.xyz  $vf2, $vf2, $vf3x\n"
        "sqc2       $vf2, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Load a direction into vf2, and a scale and a height into the x components of vf3 and vf4.
 * @param direction Aligned direction.
 * @param scale Scale for the direction.
 * @param height Height.
 * @see lqc2 and qmtc2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_fairy_light in 3454-00.
 */
static inline void vu0_load_direction_scale_height(const void* direction, float scale, float height)
{
    asm __volatile__(
        "mfc1       $8, %1\n"
        "mfc1       $9, %2\n"
        "lqc2       $vf2, 0x0(%0)\n"
        "qmtc2.ni   $8, $vf3\n"
        "qmtc2.ni   $9, $vf4\n"
        :
        : "r"(direction), "f"(scale), "f"(height)
        : "$8", "$9");
}

/**
 * @brief Store the point in vf1 moved back in x and z along the direction in vf2 scaled by vf3x, with y lowered by vf4x.
 * @param out Aligned destination; w comes from vf5.
 * @see VMULAw/VMSUBx in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_fairy_light in 3454-00.
 */
static inline void vu0_store_moved_back_xz_lowered_vf5(void* out)
{
    asm __volatile__(
        "vmulaw.xz  $ACC, $vf1, $vf0w\n"
        "vmsubx.xz  $vf5, $vf2, $vf3x\n"
        "vsubx.y    $vf5, $vf1, $vf4x\n"
        "sqc2       $vf5, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Move the point in vf1 along the velocity in vf3 scaled by vf4x, keep it in vf1 and store it.
 * @param out Aligned destination.
 * @see VMULAw/VMADDx in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); advance_laser_trails in 3454-00.
 */
static inline void vu0_store_moved_vf1_vf3_vf4(void* out)
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmaddx.xyz $vf1, $vf3, $vf4x\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Move the point in vf1 along the velocity in vf3 scaled by vf4x like vu0_store_moved_vf1_vf3_vf4, with the result in vf25.
 * @param out Aligned destination.
 * @see VMULAw/VMADDx in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); advance_laser_trails in 3454-00.
 */
static inline void vu0_store_moved_vf25_vf3_vf4(void* out)
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmaddx.xyz $vf25, $vf3, $vf4x\n"
        "sqc2       $vf25, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Start the square root for the distance from the point in vf25 to another point; vu0_store_root_vf24 finishes it.
 * @param point Aligned point.
 * @see VSQRT in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); advance_laser_trails in 3454-00.
 */
static inline void vu0_begin_distance_vf25(const void* point)
{
    asm __volatile__(
        "lqc2      $vf24, 0x0(%0)\n"
        "vsub.xyz  $vf24, $vf24, $vf25\n"
        "vmul.xyz  $vf24, $vf24, $vf24\n"
        "vaddw.xyz $vf25, $vf0, $vf0w\n"
        "vadday.x  $ACC, $vf24, $vf24y\n"
        "vmaddz.x  $vf24, $vf25, $vf24z\n"
        "vsqrt     $Q, $vf24x\n"
        :
        : "r"(point)
        : "memory");
}

/**
 * @brief Wait for a square root and store it in out.x.
 * @param out Aligned destination.
 * @see VWAITQ in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); advance_laser_trails in 3454-00.
 */
static inline void vu0_store_root_vf24(void* out)
{
    asm __volatile__(
        "vwaitq\n"
        "vaddq.x   $vf24, $vf0, $Q\n"
        "sqc2      $vf24, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Load the speed and acceleration of a motion with the factor for each; the acceleration comes last.
 * @param speed Aligned vector (vf1).
 * @param acceleration Aligned vector (vf2).
 * @param factor0 Factor for the speed (vf3).
 * @param factor1 Factor for the acceleration (vf4).
 * @see LQC2 and QMTC2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); advance_shock_wave in 3454-00.
 */
static inline void vu0_load_motion_vf1_vf2(const void* speed, const void* acceleration, float factor0, float factor1)
{
    asm __volatile__(
        "lqc2     $vf1, 0x0(%0)\n"
        "mfc1     $8, %2\n"
        "mfc1     $9, %3\n"
        "qmtc2.ni $8, $vf3\n"
        "qmtc2.ni $9, $vf4\n"
        "lqc2     $vf2, 0x0(%1)\n"
        :
        : "r"(speed), "r"(acceleration), "f"(factor0), "f"(factor1)
        : "$8", "$9");
}

/**
 * @brief Load two vectors into vf9 and vf10.
 * @param first Aligned vector (vf9).
 * @param second Aligned vector (vf10).
 * @see LQC2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); advance_thunder_strands in 3454-00.
 */
static inline void vu0_load_vf9_and_vf10(const void* first, const void* second)
{
    asm __volatile__(
        "lqc2 $vf9, 0x0(%0)\n"
        "lqc2 $vf10, 0x0(%1)\n"
        :
        : "r"(first), "r"(second));
}

/**
 * @brief Load the time factors and both bodies of a rigid step, the factors first.
 * @param time Step time (vf7).
 * @param square Square of the step time (vf8).
 * @param position Aligned position of the first body (vf1).
 * @param speed Aligned speed of the first body (vf2).
 * @param force Aligned acceleration of the first body (vf3).
 * @param position2 Aligned position of the second body (vf4).
 * @param speed2 Aligned speed of the second body (vf5).
 * @param force2 Aligned acceleration of the second body (vf6).
 * @see LQC2 and QMTC2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); calculate_shock_wave_end in 3454-00.
 */
static inline void vu0_load_timed_rigid_steps(float time, float square, const void* position, const void* speed, const void* force, const void* position2, const void* speed2, const void* force2)
{
    asm __volatile__(
        "mfc1 $8, %0\n"
        "mfc1 $9, %1\n"
        "qmtc2.ni $8, $vf7\n"
        "qmtc2.ni $9, $vf8\n"
        "lqc2 $vf1, 0x0(%2)\n"
        "lqc2 $vf2, 0x0(%3)\n"
        "lqc2 $vf3, 0x0(%4)\n"
        "lqc2 $vf4, 0x0(%5)\n"
        "lqc2 $vf5, 0x0(%6)\n"
        "lqc2 $vf6, 0x0(%7)\n"
        :
        : "f"(time), "f"(square), "r"(position), "r"(speed), "r"(force), "r"(position2), "r"(speed2), "r"(force2)
        : "$8", "$9");
}

/**
 * @brief Load the speed and acceleration of two bodies and leave their positions in vf1 and vf4 alone.
 * @param speed Aligned speed of the first body (vf2).
 * @param force Aligned acceleration of the first body (vf3).
 * @param speed2 Aligned speed of the second body (vf5).
 * @param force2 Aligned acceleration of the second body (vf6).
 * @see LQC2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); calculate_shock_wave_end in 3454-00.
 */
static inline void vu0_load_rigid_step_motions(const void* speed, const void* force, const void* speed2, const void* force2)
{
    asm __volatile__(
        "lqc2 $vf2, 0x0(%0)\n"
        "lqc2 $vf3, 0x0(%1)\n"
        "lqc2 $vf5, 0x0(%2)\n"
        "lqc2 $vf6, 0x0(%3)\n"
        :
        : "r"(speed), "r"(force), "r"(speed2), "r"(force2));
}

/**
 * @brief Store vf1 and vf4 through separate pointers.
 * @param first Aligned destination of vf1.
 * @param second Aligned destination of vf4.
 * @see SQC2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); calculate_shock_wave_end in 3454-00.
 */
static inline void vu0_store_vf1_and_vf4(void* first, void* second)
{
    asm __volatile__(
        "sqc2 $vf1, 0x0(%0)\n"
        "sqc2 $vf4, 0x0(%1)\n"
        :
        : "r"(first), "r"(second)
        : "memory");
}

/**
 * @brief Square the x, y and z of vf1 into vf2 and store them.
 * @param out Aligned destination.
 * @see VMUL and SQC2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); emit_sparks in 3454-00.
 */
static inline void vu0_store_squares_vf1(void* out)
{
    asm __volatile__(
        "vmul.xyz $vf2, $vf1, $vf1\n"
        "sqc2 $vf2, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Load the four rows of a matrix into vf6 to vf9.
 * @param matrix Aligned matrix.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); calculate_disc_weights in 3454-00.
 */
static inline void vu0_load_matrix_vf6_vf9(const void* matrix)
{
    asm __volatile__(
        "lqc2       $vf6, 0x0(%0)\n"
        "lqc2       $vf7, 0x10(%0)\n"
        "lqc2       $vf8, 0x20(%0)\n"
        "lqc2       $vf9, 0x30(%0)\n"
        :
        : "r"(matrix)
        : "memory");
}

/**
 * @brief Scale the x and y of a point and move it by an offset, all in one asm block.
 * @param point Aligned point, changed in place.
 * @param scale Factor for x and y.
 * @param offset Aligned offset added to x, y and z.
 * @see VMULAw, VMADD and QMTC2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_shock_wave_vertices in 3454-00.
 */
static inline void vu0_scale_xy_and_move(void* point, float scale, const void* offset)
{
    asm __volatile__(
        "vaddw.z $vf4, $vf0, $vf0w\n"
        "mfc1 $8, %1\n"
        "nop\n"
        "qmtc2.ni $8, $vf3\n"
        "lqc2 $vf1, 0x0(%0)\n"
        "lqc2 $vf2, 0x0(%2)\n"
        "vmulx.xy $vf4, $vf1, $vf3x\n"
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmadd.xyz $vf1, $vf4, $vf2\n"
        "sqc2 $vf1, 0x0(%0)\n"
        :
        : "r"(point), "f"(scale), "r"(offset)
        : "$8", "memory");
}

#endif
