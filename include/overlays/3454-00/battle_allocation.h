#ifndef SO3_OVERLAYS_3454_00_BATTLE_ALLOCATION_H
#define SO3_OVERLAYS_3454_00_BATTLE_ALLOCATION_H

#include "main/main.h"
#ifdef SO3_BATTLE_3253
#include "overlays/3253-00/debug_allocation.h"
#include "overlays/3253-00/system/debug_memory.h"
#endif

/**
 * Allocate from the default heap, and free again. The debug build of the battle also records the source line and the file of each
 * call, which the release build leaves out.
 */
#ifdef SO3_BATTLE_3253
#define BATTLE_NEW(line, file) new (line, file)
#define BATTLE_FREE(block, file, line) free_debug_block((s32)(block), file, line)
#else
#define BATTLE_NEW(line, file) new (0)
#define BATTLE_FREE(block, file, line) free((void*)(block))
#endif

#endif
