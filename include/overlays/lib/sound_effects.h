#ifndef SO3_OVERLAYS_LIB_SOUND_EFFECTS_H
#define SO3_OVERLAYS_LIB_SOUND_EFFECTS_H

#include "types.h"
#include "main/main.h"
#include "main/dma_queue.h"
#include "gs.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/lib/save_data.h"

/**
 * @brief Read one character's relationship value toward another from the settings' 10 by 10 grid.
 * @param settings System settings.
 * @param row Character ID, 1 through 10.
 * @param column The other character's ID, 1 through 10.
 * @return Entry, or zero when the checksum is invalid or the position is out of range.
 */
s32 lib_get_relationship(LibSystemSettings* settings, s32 row, s32 column);

#endif
