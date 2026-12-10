#ifndef SO3_OVERLAYS_1067_00_TRIANGLE_OVERLAP_VU0_H
#define SO3_OVERLAYS_1067_00_TRIANGLE_OVERLAP_VU0_H

#include "types.h"
#include "overlays/lib/vector.h"

/**
 * @brief Load triangle a into vf4-vf6, keep its edges in vf1-vf3 and its normal in vf14, and put the normal's
 * dot product with the first vertex in x of vf30.
 * @param first Aligned first vertex.
 * @param second Aligned second vertex.
 * @param third Aligned third vertex.
 * @see vopmula and vopmsub in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_00243B30 in
 *      1067-00.
 */
static inline void vu0_triangle_a_setup(const FieldVec4A* const* vertices)
{
    asm __volatile__(
        "lqc2       $vf4, 0x0(%0)\n"
        "lqc2       $vf5, 0x0(%1)\n"
        "lqc2       $vf6, 0x0(%2)\n"
        "vsub.xyz   $vf1, $vf5, $vf4\n"
        "vsub.xyz   $vf2, $vf6, $vf5\n"
        "vsub.xyz   $vf3, $vf4, $vf6\n"
        "vopmula.xyz $ACC, $vf1, $vf2\n"
        "vopmsub.xyz $vf14, $vf2, $vf1\n"
        "vmul.xyz   $vf31, $vf4, $vf14\n"
        "vaddy.x    $vf30, $vf31, $vf31y\n"
        "vaddz.x    $vf30, $vf30, $vf31z\n"
        :
        : "r"(vertices[0]), "r"(vertices[1]), "r"(vertices[2])
        : "memory");
}

/**
 * @brief Store triangle a's plane distance (x of vf30) and normal (vf14).
 * @param distance Aligned destination for vf30.
 * @param normal Aligned destination for vf14.
 * @see vu0_triangle_a_setup; Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_00243B30 in
 *      1067-00.
 */
static inline void vu0_store_triangle_a_plane(void* distance, void* normal)
{
    asm __volatile__(
        "sqc2       $vf30, 0x0(%0)\n"
        "sqc2       $vf14, 0x0(%1)\n"
        :
        : "r"(distance), "r"(normal)
        : "memory");
}

/**
 * @brief Load triangle b into vf7-vf9, keep its edges in vf10-vf12 and its normal in vf15 (also stored), and put
 * the squared lengths of the planes' cross product, of a's normal and of b's normal in x, y and z of vf30, with y
 * then multiplied by z.
 * @param first Aligned first vertex.
 * @param second Aligned second vertex.
 * @param third Aligned third vertex.
 * @param normal Aligned destination for b's normal.
 * @see vu0_triangle_a_setup, which leaves a's normal in vf14; Sony's EE/VU manual
 *      (https://docs.alexrp.com/mips/ee_vu.pdf); func_00243B30 in 1067-00.
 */
static inline void vu0_triangle_b_setup(const FieldVec4A* const* vertices, void* normal)
{
    asm __volatile__(
        "lqc2       $vf7, 0x0(%1)\n"
        "lqc2       $vf8, 0x0(%2)\n"
        "lqc2       $vf9, 0x0(%3)\n"
        "vsub.xyz   $vf10, $vf8, $vf7\n"
        "vsub.xyz   $vf11, $vf9, $vf8\n"
        "vsub.xyz   $vf12, $vf7, $vf9\n"
        "vopmula.xyz $ACC, $vf10, $vf11\n"
        "vopmsub.xyz $vf15, $vf11, $vf10\n"
        "vopmula.xyz $ACC, $vf14, $vf15\n"
        "vopmsub.xyz $vf13, $vf15, $vf14\n"
        "sqc2       $vf15, 0x0(%0)\n"
        "vmul.xyz   $vf31, $vf13, $vf13\n"
        "vaddy.x    $vf30, $vf31, $vf31y\n"
        "vaddz.x    $vf30, $vf30, $vf31z\n"
        "vmul.xyz   $vf31, $vf14, $vf14\n"
        "vaddx.y    $vf30, $vf31, $vf31x\n"
        "vaddz.y    $vf30, $vf30, $vf31z\n"
        "vmul.xyz   $vf31, $vf15, $vf15\n"
        "vaddx.z    $vf30, $vf31, $vf31x\n"
        "vaddy.z    $vf30, $vf30, $vf31y\n"
        "vmulz.y    $vf30, $vf30, $vf30z\n"
        :
        : "r"(normal), "r"(vertices[0]), "r"(vertices[1]), "r"(vertices[2])
        : "memory");
}

/**
 * @brief Store vf30.
 * @param output Aligned destination.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_00243B30 in 1067-00.
 */
static inline void vu0_store_vf30(void* output)
{
    asm __volatile__("sqc2       $vf30, 0x0(%0)\n" : : "r"(output) : "memory");
}

/**
 * @brief Store b's plane distance, the dot product of its normal (vf15) and first vertex (vf7), in x.
 * @param distance Aligned destination.
 * @see vu0_triangle_b_setup; Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_00243B30 in
 *      1067-00.
 */
static inline void vu0_triangle_b_distance(void* distance)
{
    asm __volatile__(
        "vmul.xyz   $vf31, $vf15, $vf7\n"
        "vaddy.x    $vf30, $vf31, $vf31y\n"
        "vaddz.x    $vf30, $vf30, $vf31z\n"
        "sqc2       $vf30, 0x0(%0)\n"
        :
        : "r"(distance)
        : "memory");
}

/**
 * @brief Copy one of b's edges (vf10-vf12) into vf28.
 * @param index Edge index, 0 to 2.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_00243B30 in 1067-00.
 */
static inline void vu0_select_b_edge_vf28(s32 index)
{
    switch (index)
    {
    case 0:
        asm __volatile__("vmove.xyz  $vf28, $vf10\n");
        break;
    case 1:
        asm __volatile__("vmove.xyz  $vf28, $vf11\n");
        break;
    case 2:
        asm __volatile__("vmove.xyz  $vf28, $vf12\n");
        break;
    }
}

/**
 * @brief Copy one of a's edges (vf1-vf3) into vf30.
 * @param index Edge index, 0 to 2.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_00243B30 in 1067-00.
 */
static inline void vu0_select_a_edge_vf30(s32 index)
{
    switch (index)
    {
    case 0:
        asm __volatile__("vmove.xyz  $vf30, $vf1\n");
        break;
    case 1:
        asm __volatile__("vmove.xyz  $vf30, $vf2\n");
        break;
    case 2:
        asm __volatile__("vmove.xyz  $vf30, $vf3\n");
        break;
    }
}

/**
 * @brief Copy one of b's edges (vf10-vf12) into vf30.
 * @param index Edge index, 0 to 2.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_00243B30 in 1067-00.
 */
static inline void vu0_select_b_edge_vf30(s32 index)
{
    switch (index)
    {
    case 0:
        asm __volatile__("vmove.xyz  $vf30, $vf10\n");
        break;
    case 1:
        asm __volatile__("vmove.xyz  $vf30, $vf11\n");
        break;
    case 2:
        asm __volatile__("vmove.xyz  $vf30, $vf12\n");
        break;
    }
}

/**
 * @brief Store the cross product of the selected edges, vf30 x vf28.
 * @param axis Aligned destination.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_00243B30 in 1067-00.
 */
static inline void vu0_store_edge_cross(void* axis)
{
    asm __volatile__(
        "vopmula.xyz $ACC, $vf30, $vf28\n"
        "vopmsub.xyz $vf29, $vf28, $vf30\n"
        "sqc2       $vf29, 0x0(%0)\n"
        :
        : "r"(axis)
        : "memory");
}

/**
 * @brief Store the cross product of a's normal and the selected edge, vf14 x vf30.
 * @param axis Aligned destination.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_00243B30 in 1067-00.
 */
static inline void vu0_store_a_normal_cross(void* axis)
{
    asm __volatile__(
        "vopmula.xyz $ACC, $vf14, $vf30\n"
        "vopmsub.xyz $vf29, $vf30, $vf14\n"
        "sqc2       $vf29, 0x0(%0)\n"
        :
        : "r"(axis)
        : "memory");
}

/**
 * @brief Store the cross product of b's normal and the selected edge, vf15 x vf30.
 * @param axis Aligned destination.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_00243B30 in 1067-00.
 */
static inline void vu0_store_b_normal_cross(void* axis)
{
    asm __volatile__(
        "vopmula.xyz $ACC, $vf15, $vf30\n"
        "vopmsub.xyz $vf29, $vf30, $vf15\n"
        "sqc2       $vf29, 0x0(%0)\n"
        :
        : "r"(axis)
        : "memory");
}

#endif
