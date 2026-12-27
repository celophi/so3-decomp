#ifndef SO3_OVERLAYS_LIB_DEBUG_ALLOCATION_H
#define SO3_OVERLAYS_LIB_DEBUG_ALLOCATION_H

#include "types.h"

/**
 * Two of the overlays are debug builds. They record the source line and the file of every allocation and report
 * errors that the release build lets pass; LIB_NEW leaves both out where they aren't wanted.
 */
#if defined(SO3_FIELD_1070) || defined(SO3_BATTLE_3253)
#define LIB_DEBUG_BUILD
#define LIB_NEW(line, file) new (line, file)

class LibDisplay;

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
void debug_report_error(s32 line, const char* file, s32 code, s32 value0, s32 value1, s32 value2, s32 value3);

/**
 * @brief Show the reported errors.
 * @param display Display to show them on, or null.
 */
void debug_show_errors(LibDisplay* display);
#else
#define LIB_NEW(line, file) new (0)
#endif

#endif
