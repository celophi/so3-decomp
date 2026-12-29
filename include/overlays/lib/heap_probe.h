#ifndef SO3_OVERLAYS_LIB_HEAP_PROBE_H
#define SO3_OVERLAYS_LIB_HEAP_PROBE_H

#include "types.h"

/**
 * @brief Multiply a vector by the 4x4 matrix whose rows are already loaded in vf1-vf4.
 *
 * Callers load the rows once with vu0_load_matrix and then transform several
 * vectors. Each result component is the dot product of one row with the vector.
 * @param vector 16-byte aligned source vector.
 * @param result 16-byte aligned destination; may equal vector.
 */
void lib_transform_vector_loaded(const void* vector, void* result);

/**
 * @brief Load a 4x4 matrix into vf1-vf4, then multiply a vector by it as lib_transform_vector_loaded does.
 * @param matrix 16-byte aligned matrix of four rows.
 * @param vector 16-byte aligned source vector.
 * @param result 16-byte aligned destination.
 */
void lib_transform_vector(const void* matrix, const void* vector, void* result);

/** @brief Allocate and release temporary blocks before a buffer allocation. */
void lib_settle_c_heap(void);

/**
 * @brief Allocate an aligned block from the C heap.
 * @param alignment Byte alignment of the block.
 * @param size Block size in bytes.
 * @return The block, or null when the heap has no room.
 */
void* lib_memalign(u32 alignment, u32 size);

/**
 * @brief Find, to within a few bytes, the largest block the heap can hand out below 0x1FE0000.
 * @return Block size.
 */
s32 lib_largest_free_block(void);

/** @brief Free the shared font (archive resources 8 and 9) and remove it from the entry table. */
void lib_release_shared_font(void);

#endif
