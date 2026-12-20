#ifndef SO3_OVERLAYS_LIB_LINK_SYSTEM_VU0_H
#define SO3_OVERLAYS_LIB_LINK_SYSTEM_VU0_H

/**
 * @brief Load a transposed matrix into vf20-vf23 and move the point in vf1 through an inverse matrix.
 * @param transposed 16-byte aligned transposed matrix, left in vf20-vf23.
 * @param inverse 16-byte aligned inverse matrix, loaded into vf24-vf27.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); LibLinkNodeArray::update in Lib.
 */
static inline void vu0_link_point_through_inverse(const void* transposed, const void* inverse)
{
    asm __volatile__("lqc2       $vf24, 0x0(%1)\n"
                     "lqc2       $vf25, 0x10(%1)\n"
                     "lqc2       $vf26, 0x20(%1)\n"
                     "lqc2       $vf27, 0x30(%1)\n"
                     "lqc2       $vf20, 0x0(%0)\n"
                     "lqc2       $vf21, 0x10(%0)\n"
                     "lqc2       $vf22, 0x20(%0)\n"
                     "lqc2       $vf23, 0x30(%0)\n"
                     "vmulax.xyzw $ACC, $vf24, $vf1x\n"
                     "vmadday.xyzw $ACC, $vf25, $vf1y\n"
                     "vmaddaz.xyzw $ACC, $vf26, $vf1z\n"
                     "vmaddw.xyzw $vf1, $vf27, $vf0w\n"
                     :
                     : "r"(transposed), "r"(inverse)
                     : "memory");
}

/**
 * @brief Add an offset to the point in vf1, leaving the offset in vf6.
 * @param offset 16-byte aligned offset.
 * @see LibLinkNodeArray::update in Lib.
 */
static inline void vu0_link_add_offset_vf1(const void* offset)
{
    asm __volatile__("lqc2       $vf6, 0x0(%0)\n"
                     "vadd.xyz   $vf1, $vf1, $vf6\n"
                     :
                     : "r"(offset)
                     : "memory");
}

/**
 * @brief Store vf0, the constant (0, 0, 0, 1).
 * @param output 16-byte aligned destination.
 * @see LibLinkNodeArray::update in Lib.
 */
static inline void vu0_store_vf0(void* output)
{
    asm __volatile__("sqc2       $vf0, 0x0(%0)\n" : : "r"(output) : "memory");
}

/**
 * @brief Set the two segment fractions: vf4.x and vf3.x.
 * @param first Fraction for vf4.
 * @param second Fraction for vf3.
 * @see LibLinkNodeArray::update in Lib.
 */
static inline void vu0_link_set_vf4_vf3(float first, float second)
{
    asm __volatile__("qmtc2.ni   %0, $vf4\n"
                     "qmtc2.ni   %1, $vf3\n"
                     :
                     : "r"(first), "r"(second));
}

/**
 * @brief Scale the vector in vf1 by the two fractions and store both: the start offset and the trimmed axis.
 * @param start 16-byte aligned destination of vf1 scaled by vf4.x.
 * @param axis 16-byte aligned destination of vf1 scaled by vf3.x.
 * @see vu0_link_set_vf4_vf3.
 */
static inline void vu0_link_split_vf1(void* start, void* axis)
{
    asm __volatile__("vmulx.xyzw $vf2, $vf1, $vf4x\n"
                     "vmulx.xyzw $vf1, $vf1, $vf3x\n"
                     "sqc2       $vf2, 0x0(%0)\n"
                     "sqc2       $vf1, 0x0(%1)\n"
                     :
                     : "r"(start), "r"(axis)
                     : "memory");
}

/**
 * @brief Load a direction into vf5 and three matrix rows into vf1-vf3 for vu0_link_rotate_direction.
 * @param direction 16-byte aligned direction.
 * @param matrix 16-byte aligned matrix.
 * @see LibLinkNodeArray::update in Lib.
 */
static inline void vu0_link_load_direction(const void* direction, const void* matrix)
{
    asm __volatile__("lqc2       $vf5, 0x0(%0)\n"
                     "lqc2       $vf1, 0x0(%1)\n"
                     "lqc2       $vf2, 0x10(%1)\n"
                     "lqc2       $vf3, 0x20(%1)\n"
                     :
                     : "r"(direction), "r"(matrix)
                     : "memory");
}

/**
 * @brief Rotate the direction in vf5 by the rows in vf1-vf3 and store it.
 * @param direction 16-byte aligned destination.
 * @see vu0_link_load_direction.
 */
static inline void vu0_link_rotate_direction(void* direction)
{
    asm __volatile__("vmulax.xyzw $ACC, $vf1, $vf5x\n"
                     "vmadday.xyzw $ACC, $vf2, $vf5y\n"
                     "vmaddz.xyzw $vf5, $vf3, $vf5z\n"
                     "sqc2       $vf5, 0x0(%0)\n"
                     :
                     : "r"(direction)
                     : "memory");
}

/**
 * @brief Store vf2.
 * @param output 16-byte aligned destination.
 * @see LibLinkNodeArray::update in Lib.
 */
static inline void vu0_store_vf2(void* output)
{
    asm __volatile__("sqc2       $vf2, 0x0(%0)\n" : : "r"(output) : "memory");
}

/**
 * @brief Load a link's two end points: the far end into vf1 and the near end into vf2.
 * @param end 16-byte aligned far end.
 * @param start 16-byte aligned near end.
 * @see LibLinkNodeArray::update in Lib.
 */
static inline void vu0_link_load_segment(const void* end, const void* start)
{
    asm __volatile__("lqc2       $vf1, 0x0(%0)\n"
                     "lqc2       $vf2, 0x0(%1)\n"
                     :
                     : "r"(end), "r"(start)
                     : "memory");
}

/**
 * @brief Rotate an offset by three matrix rows and add it to both end points in vf1 and vf2.
 * @param offset 16-byte aligned offset.
 * @param matrix 16-byte aligned matrix.
 * @see vu0_link_load_segment.
 */
static inline void vu0_link_rotated_offset(const void* offset, const void* matrix)
{
    asm __volatile__("lqc2       $vf6, 0x0(%0)\n"
                     "lqc2       $vf3, 0x0(%1)\n"
                     "lqc2       $vf4, 0x10(%1)\n"
                     "lqc2       $vf5, 0x20(%1)\n"
                     "vmulax.xyzw $ACC, $vf3, $vf6x\n"
                     "vmadday.xyzw $ACC, $vf4, $vf6y\n"
                     "vmaddz.xyzw $vf6, $vf5, $vf6z\n"
                     "vadd.xyz   $vf1, $vf1, $vf6\n"
                     "vadd.xyz   $vf2, $vf2, $vf6\n"
                     :
                     : "r"(offset), "r"(matrix)
                     : "memory");
}

/**
 * @brief Turn the far end in vf1 into the segment's axis by subtracting the near end in vf2.
 * @see vu0_link_load_segment.
 */
static inline void vu0_link_subtract_start()
{
    asm __volatile__("vsub.xyz   $vf1, $vf1, $vf2\n" : : : "memory");
}

/**
 * @brief Load a segment's axis into vf1 and the two trim fractions into vf4.x and vf3.x.
 * @param axis 16-byte aligned axis.
 * @param start Fraction trimmed from the start.
 * @param trim Fraction trimmed in total.
 * @see vu0_link_trim_segment.
 */
static inline void vu0_link_load_trim(const void* axis, float start, float trim)
{
    asm __volatile__("lqc2       $vf1, 0x0(%0)\n"
                     "qmtc2.ni   %1, $vf4\n"
                     "qmtc2.ni   %2, $vf3\n"
                     :
                     : "r"(axis), "r"(start), "r"(trim)
                     : "memory");
}

/**
 * @brief Move the start in vf2 along the axis by vf4.x, shorten the axis in vf1 by vf3.x and store both.
 * @param new_start 16-byte aligned destination of the start.
 * @param new_axis 16-byte aligned destination of the axis.
 * @see vu0_link_load_trim.
 */
static inline void vu0_link_trim_segment(void* new_start, void* new_axis)
{
    asm __volatile__("vaddax.xyzw $ACC, $vf2, $vf0x\n"
                     "vmaddx.xyz $vf2, $vf1, $vf4x\n"
                     "vaddax.xyzw $ACC, $vf1, $vf0x\n"
                     "vmsubx.xyz $vf1, $vf1, $vf3x\n"
                     "sqc2       $vf2, 0x0(%0)\n"
                     "sqc2       $vf1, 0x0(%1)\n"
                     :
                     : "r"(new_start), "r"(new_axis)
                     : "memory");
}

/**
 * @brief Set the inverse time step the velocity pass divides by (vf1.x).
 * @param inverse_step One over the time step.
 * @see vu0_link_velocity.
 */
static inline void vu0_link_velocity_start(float inverse_step)
{
    asm __volatile__("qmtc2.ni   %0, $vf1\n" : : "r"(inverse_step));
}

/**
 * @brief Work out a node's velocity in vf2: its position minus its previous position, times vf1.x.
 * @param position 16-byte aligned position.
 * @param previous 16-byte aligned previous position.
 * @see vu0_link_velocity_start.
 */
static inline void vu0_link_velocity(const void* position, const void* previous)
{
    asm __volatile__("lqc2       $vf2, 0x0(%0)\n"
                     "lqc2       $vf3, 0x0(%1)\n"
                     "vmulax.xyz $ACC, $vf2, $vf1x\n"
                     "vmsubx.xyz $vf2, $vf3, $vf1x\n"
                     :
                     : "r"(position), "r"(previous)
                     : "memory");
}

/**
 * @brief Scale the velocity in vf2.
 * @param scale Scale.
 * @see vu0_link_velocity.
 */
static inline void vu0_link_scale_velocity(float scale)
{
    asm __volatile__("qmtc2.ni   %0, $vf4\n"
                     "vmulx.xyz  $vf2, $vf2, $vf4x\n"
                     :
                     : "r"(scale));
}

#endif
