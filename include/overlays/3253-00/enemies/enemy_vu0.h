#ifndef SO3_OVERLAYS_3253_00_ENEMIES_ENEMY_VU0_H
#define SO3_OVERLAYS_3253_00_ENEMIES_ENEMY_VU0_H

#include "types.h"

/**
 * @brief Start moving a point along a direction: load the point into vf1, the direction into vf2 and the scale into vf3.
 * @param point Aligned point.
 * @param direction Aligned direction.
 * @param scale Factor for the direction.
 * @see QMTC2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); vu0_move_along_xyzw.
 */
static inline void vu0_begin_move_along_xyzw(const void* point, const void* direction, float scale)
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
 * @brief Write the point that vu0_begin_move_along_xyzw started to move; w is the one of the point.
 * @param out Aligned destination.
 * @see VMULA/VMADD in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); vu0_move_along_xyzw.
 */
static inline void vu0_store_moved_along_xyzw(void* out)
{
    // TODO: The original stores the result several statements after it loads the vectors, so this is split in two.
    asm __volatile__(
        "vmulaw.xyzw $ACC, $vf1, $vf0w\n"
        "vmaddx.xyz $vf1, $vf2, $vf3x\n"
        "sqc2       $vf1, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

#endif
