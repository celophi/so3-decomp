#ifndef SO3_OVERLAYS_LIB_SHADOW_CASTER_H
#define SO3_OVERLAYS_LIB_SHADOW_CASTER_H

#include "types.h"
#include "main/dma_queue.h"
#include "gs.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "main/main.h"
#include "sdk/main/libgraph_0012EAC8.h"

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Upload the palette image at D_004EC600. */
void lib_upload_default_palette(void);

/** 16x16 CT32 image (256 colors) in Lib data. */
extern const u32 D_004EC600[];
#ifdef __cplusplus
}
#endif

typedef struct {
    u8 unk000[0x60];
    u8 unk60;
    u8 unk61;
    u8 unk62;
    u8 unk63;
    u8 unk64;
    u8 unk65[0x1AB];
    u8 unk210;
    u8 unk211[0x34F];
    unsigned __int128 base_color_factor;
    unsigned __int128 color_modulation;
    unsigned __int128 combined_color_factor;
    u8 unk590[0xD];
    u8 unk59d_0_2 : 3;
    u8 unk59d_3 : 1;
    u8 unk59d_4_7 : 4;
    u8 unk59e[0x166];
    u32 unk704;
    u8 unk708[0x8C];
    u8 unk794;
    u8 unk795[7];
    u8 unk79C[0x84];
    unsigned __int128 unk820;
    u8 unk830[0x0C];
    u8 unk83C;
} LibTextBufferState;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Recompute the RGBA factor from the stored base and modulation factors.
 * @param object Rendering state whose combined factor is updated.
 */
void lib_update_color_factor(LibTextBufferState* object);
#ifdef __cplusplus
}
#endif

#endif
