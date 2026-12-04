#ifndef SO3_OVERLAYS_LIB_EQUIP_TOOLTIP_H
#define SO3_OVERLAYS_LIB_EQUIP_TOOLTIP_H

#include "types.h"
#include "gs.h"
#include "main/dma_queue.h"
#include "main/system.h"
#include "main/utility.h"
#include "sdk/main/libdma_0012B2C8.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Hide the equipment menu's factor tooltip by clearing its visible byte at 0xCB. */
void lib_factor_tooltip_hide(void* object);
#ifdef __cplusplus
}
#endif

#endif
