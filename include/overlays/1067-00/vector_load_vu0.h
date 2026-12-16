#ifndef SO3_OVERLAYS_1067_00_VECTOR_LOAD_VU0_H
#define SO3_OVERLAYS_1067_00_VECTOR_LOAD_VU0_H

/**
 * @brief Load a vector into vf8, where func_0045EA10 takes its point.
 * @param vector 16-byte aligned vector.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf, lqc2); FieldClass152430::func_00227CC0 in 1067-00.
 */
static inline void vu0_load_vf8(const void* vector)
{
    asm __volatile__("lqc2 $vf8, 0x0(%0)" : : "r"(vector) : "memory");
}

#endif
