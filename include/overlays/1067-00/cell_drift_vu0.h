#ifndef SO3_OVERLAYS_1067_00_CELL_DRIFT_VU0_H
#define SO3_OVERLAYS_1067_00_CELL_DRIFT_VU0_H

/**
 * @brief Load the pass step into vf3; its w scales each cell's velocity.
 * @param step Aligned step vector.
 * @see lqc2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); fill_batch__22FieldPrecipitationGridFiPv in
 *      1067-00.
 */
static inline void vu0_load_drift_step(const void* step)
{
    asm __volatile__("lqc2 $vf3, 0x0(%0)" : : "r"(step) : "memory");
}

/**
 * @brief Load a cell's position into vf1 and its velocity into vf2.
 * @param position Aligned position.
 * @param velocity Aligned velocity.
 * @see lqc2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); fill_batch__22FieldPrecipitationGridFiPv in
 *      1067-00.
 */
static inline void vu0_load_cell_motion(const void* position, const void* velocity)
{
    asm __volatile__(
        "lqc2 $vf1, 0x0(%0)\n"
        "lqc2 $vf2, 0x0(%1)"
        :
        : "r"(position), "r"(velocity)
        : "memory");
}

/**
 * @brief Scale the velocity in vf2 by the step in vf3.w.
 * @see vmulw in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); fill_batch__22FieldPrecipitationGridFiPv in
 *      1067-00.
 */
static inline void vu0_scale_cell_velocity(void)
{
    asm __volatile__("vmulw.xyz $vf2, $vf2, $vf3w");
}

/**
 * @brief Move the position in vf1 by the scaled velocity in vf2.
 * @see vadd in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); fill_batch__22FieldPrecipitationGridFiPv in
 *      1067-00.
 */
static inline void vu0_move_cell(void)
{
    asm __volatile__("vadd.xyz $vf1, $vf1, $vf2");
}

/**
 * @brief Store the position in vf1 to two places.
 * @param first Aligned first destination.
 * @param second Aligned second destination.
 * @see sqc2 in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); fill_batch__22FieldPrecipitationGridFiPv in
 *      1067-00.
 */
static inline void vu0_store_vf1_twice(void* first, void* second)
{
    asm __volatile__(
        "sqc2 $vf1, 0x0(%0)\n"
        "sqc2 $vf1, 0x0(%1)"
        :
        : "r"(first), "r"(second)
        : "memory");
}

#endif
