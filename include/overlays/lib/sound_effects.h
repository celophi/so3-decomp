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

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Read an entry of the settings' 10 by 10 byte grid.
 * @param settings System settings.
 * @param row Row, 1 through 10.
 * @param column Column, 1 through 10.
 * @return Entry, or zero when the checksum is invalid or the position is out of range.
 */
s32 func_00457980(LibSystemSettings* settings, s32 row, s32 column);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/**
 * @brief Upload an occluder to VU0 data memory at a slot if it's in view.
 * @param occluder Occluder.
 * @param position Camera position, w one.
 * @param slot First VU0 data qword to write.
 * @return Nonzero when the occluder was uploaded.
 */
extern "C" s32 func_00431090(LibOccluder* occluder, const LibVector4* position, s32 slot);
#endif

#endif
