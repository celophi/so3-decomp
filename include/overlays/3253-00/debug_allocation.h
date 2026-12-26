#ifndef SO3_OVERLAYS_3253_00_DEBUG_ALLOCATION_H
#define SO3_OVERLAYS_3253_00_DEBUG_ALLOCATION_H

#include "types.h"

extern const char D_3E08B8[];
extern const char D_3E11A0[];
extern const char D_3E1200[];

/**
 * @brief Allocate an object, recording where the allocation was made.
 * @param size Size in bytes.
 * @param line Source line of the allocation.
 * @param file Source file name.
 * @return The block, or null when the heap is full.
 */
void* operator new(u32 size, s32 line, const char* file);

/**
 * @brief Allocate an array, recording where the allocation was made.
 * @param size Size in bytes.
 * @param line Source line of the allocation.
 * @param file Source file name.
 * @return The block, or null when the heap is full.
 */
void* operator new[](u32 size, s32 line, const char* file);

#endif
