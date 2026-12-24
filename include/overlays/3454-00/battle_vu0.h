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
 * @see VMULx in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_0039C3A0 in 3454-00.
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
 * @see VMULAw/VMADDx in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_002BB0B0 in 3454-00.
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
 * @brief Subtract a scaled direction from a point; w comes from the point.
 * @param out Aligned destination.
 * @param point Aligned point.
 * @param direction Aligned direction.
 * @param scale Factor for the direction.
 * @see VMULAw/VMSUBx in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_002D0B70 in 3454-00.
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
 * @brief Store the vector from one point to another in the first three components.
 * @param out Aligned destination.
 * @param from Aligned start point.
 * @param to Aligned end point.
 * @see VSUB in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_0029FA80 in 3454-00.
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
 * @see VSQRT in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_00399320 in 3454-00.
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
 * @see VOPMULA/VOPMSUB in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_0026B600 in 3454-00.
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
 * @see VOPMULA/VMADDAw in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_0030EC50 in 3454-00.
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
 * @see VMULAx/VMADDx in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_003318B0 in 3454-00.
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
 * @see VSQRT in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_00382C20 in 3454-00.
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

#endif
