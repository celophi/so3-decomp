#ifndef SO3_OVERLAYS_1070_00_DEBUG_BUILD_H
#define SO3_OVERLAYS_1070_00_DEBUG_BUILD_H

#include "types.h"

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

/**
 * @brief Report an error with the source position it was found at.
 * @param line Source line of the report.
 * @param file Source file name.
 * @param code Error code.
 * @param value0 First extra value.
 * @param value1 Second extra value.
 * @param value2 Third extra value.
 * @param value3 Fourth extra value.
 */
void func_115C20(s32 line, const char* file, s32 code, s32 value0, s32 value1, s32 value2, s32 value3);

#endif
