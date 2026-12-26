#ifndef SO3_OVERLAYS_3253_00_SYSTEM_DEBUG_MEMORY_H
#define SO3_OVERLAYS_3253_00_SYSTEM_DEBUG_MEMORY_H

#include "overlays/3253-00/battle_debug.h"
#include "overlays/3253-00/outside_functions.h"

extern const char D_3DF5E0[];
extern const char D_3DF5F8[];
extern const char D_3DFAB8[];

/**
 * @brief Free a block and print where that was done.
 * @param block Address of the block.
 * @param line Source line of the call.
 * @param file Source file name.
 */
static inline void free_battle_block(s32 block, s32 line, const char* file)
{
    printf(D_3DF5E0, block);
    printf(D_3DF5F8, file, line);
    func_00137038(block);
}

/**
 * @brief Free a block and print where that was done.
 * @param block Address of the block.
 * @param file Source file name, or null when it isn't known.
 * @param line Source line of the call.
 */
void free_debug_block(s32 block, const char* file, s32 line);

#endif
