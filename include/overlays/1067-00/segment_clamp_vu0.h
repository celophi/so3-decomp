#ifndef SO3_OVERLAYS_1067_00_SEGMENT_CLAMP_VU0_H
#define SO3_OVERLAYS_1067_00_SEGMENT_CLAMP_VU0_H

#include "vu0.h"

/**
 * @brief Store base + vector * scale in x, y and z of the destination.
 * @param output Aligned destination.
 * @param vector Aligned vector to scale.
 * @param base Aligned base point.
 * @param scale Scale.
 * @see vmulaw and vmaddx in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update__16FieldClass1556F0Fv in 1067-00.
 */
static inline void vu0_add_scaled_xyz(void* output, const void* vector, const void* base, float scale)
{
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x0(%2)\n"
        "qmtc2.ni   %3, $vf3\n"
        "vmulaw.xyz $ACC, $vf2, $vf0w\n"
        "vmaddx.xyz $vf1, $vf1, $vf3x\n"
        "sqc2       $vf1, 0x0(%1)\n"
        :
        : "r"(vector), "r"(output), "r"(base), "r"(scale)
        : "memory");
}

/**
 * @brief Store base + vector * scale in x, y and z of the destination, with the output as the last asm operand.
 * @param output Aligned destination.
 * @param vector Aligned vector to scale.
 * @param base Aligned base point.
 * @param scale Scale.
 * @see vu0_add_scaled_xyz; FieldNamedActorBase::func_0023D390 (0x2CB710) in 1067-00.
 */
static inline void vu0_add_scaled_xyz_output_last(void* output, const void* vector, const void* base, float scale)
{
    // TODO: Same as vu0_add_scaled_xyz, but the operand order changes which registers the addresses get; check
    // whether the original had two helpers.
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x0(%1)\n"
        "qmtc2.ni   %3, $vf3\n"
        "vmulaw.xyz $ACC, $vf2, $vf0w\n"
        "vmaddx.xyz $vf1, $vf1, $vf3x\n"
        "sqc2       $vf1, 0x0(%2)\n"
        :
        : "r"(vector), "r"(base), "r"(output), "r"(scale)
        : "memory");
}

/**
 * @brief Project a point onto the line through a segment: vf1 = start, vf2 = end, vf3 = point, vf4 = end - start
 *        and vf5 = the closest point on the line.
 * @param start Aligned segment start.
 * @param end Aligned segment end.
 * @param point Aligned point.
 * @see vdiv in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update__16FieldClass1556F0Fv in 1067-00.
 */
static inline void vu0_project_on_segment(const void* start, const void* end, const void* point)
{
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x0(%1)\n"
        "lqc2       $vf3, 0x0(%2)\n"
        "vsub.xyz   $vf4, $vf2, $vf1\n"
        "vsub.xyz   $vf5, $vf3, $vf1\n"
        "vmul.xyz   $vf6, $vf4, $vf4\n"
        "vmul.xyz   $vf7, $vf5, $vf4\n"
        "vaddy.x    $vf8, $vf7, $vf7y\n"
        "vaddz.x    $vf8, $vf8, $vf7z\n"
        "vaddx.y    $vf8, $vf6, $vf6x\n"
        "vaddz.y    $vf8, $vf8, $vf6z\n"
        "vdiv       $Q, $vf8x, $vf8y\n"
        "vwaitq\n"
        "vmulq.xyz  $vf5, $vf4, $Q\n"
        "vadd.xyz   $vf5, $vf1, $vf5\n"
        :
        : "r"(start), "r"(end), "r"(point)
        : "memory");
}

/**
 * @brief Store the projection's closest point, the segment's axis and the point's offsets from both ends.
 * @param closest Aligned destination for the closest point on the line.
 * @param axis Aligned destination for end - start.
 * @param from_start Aligned destination for point - start.
 * @param from_end Aligned destination for point - end.
 * @see vu0_project_on_segment.
 */
static inline void vu0_store_segment_projection(void* closest, void* axis, void* from_start, void* from_end)
{
    asm __volatile__(
        "vsub.xyz   $vf6, $vf3, $vf1\n"
        "vsub.xyz   $vf8, $vf3, $vf2\n"
        "sqc2       $vf5, 0x0(%0)\n"
        "sqc2       $vf4, 0x0(%1)\n"
        "sqc2       $vf6, 0x0(%2)\n"
        "sqc2       $vf8, 0x0(%3)\n"
        :
        : "r"(closest), "r"(axis), "r"(from_start), "r"(from_end)
        : "memory");
}

#endif
