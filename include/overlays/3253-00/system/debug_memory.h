#ifndef SO3_OVERLAYS_3253_00_SYSTEM_DEBUG_MEMORY_H
#define SO3_OVERLAYS_3253_00_SYSTEM_DEBUG_MEMORY_H

#include "overlays/3253-00/battle_debug.h"
#include "overlays/3253-00/outside_functions.h"

extern const char g_gcc_free_addr_x_format[];
extern const char g_src_format[];
extern const char g_newline_text[];

/**
 * @brief Free a block and print where that was done.
 * @param block Address of the block.
 * @param line Source line of the call.
 * @param file Source file name.
 */
static inline void free_battle_block(s32 block, s32 line, const char* file)
{
    printf(g_gcc_free_addr_x_format, block);
    printf(g_src_format, file, line);
    free((void*)block);
}

/**
 * @brief Free a block and print where that was done.
 * @param block Address of the block.
 * @param file Source file name, or null when it isn't known.
 * @param line Source line of the call.
 */
void free_debug_block(s32 block, const char* file, s32 line);

#endif
