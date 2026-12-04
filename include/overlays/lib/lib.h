#ifndef SO3_OVERLAYS_LIB_LIB_H
#define SO3_OVERLAYS_LIB_LIB_H

#include "types.h"
#include "main/dma_queue.h"
#include "gs.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "main/main.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "main/system.h"
#include "main/utility.h"
#include "sdk/main/libdma_0012B2C8.h"
#include "angle.h"
#include "include_asm.h"
#include "main/resident_data.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "clamp.h"
#include "overlays/lib/tracks.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Create Lib's global objects, link them into the update lists and set up the scene camera.
 * @param display Display Lib draws to.
 * @param depth_far Integer depth at the scene camera's far plane.
 * @param texture_cache_size Texture cache size in bytes.
 * @param texture_cache_blocks Texture cache block count.
 * @param node_count Node pointers the temporary node buffer holds.
 * @param first First extra renderer argument; with second, both nonzero turn the extra renderer state on.
 * @param second Second extra renderer argument.
 */
void lib_initialize(LibCameraContext* display, s32 depth_far, s32 texture_cache_size, s32 texture_cache_blocks, s32 node_count,
                    s32 first, s32 second);

/** @brief Destroy Lib's global objects, free their storage and clear the pointers. */
void lib_shutdown(void);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/** DMA callbacks object g_display_callbacks that records the display (vtable D_0014FDE0 in main data). */
class LibDebugListener : public LibDmaCallbacks
{
public:
    /**
     * @brief Record the display.
     * @param display Display.
     */
    LibDebugListener(LibCameraContext* display) : display(display)
    {
    }

    /**
     * @brief Main's reserved hook.
     * @param value Notification value.
     */
    virtual void on_packet_notify(u32 value);

    /**
     * @brief Main's debug notification.
     * @param value Notification word or packet address.
     */
    virtual void on_packet_complete(u32 value);

    LibCameraContext* display;
};
#endif
extern LibTrackPool<LibPooledVectorTrack>* g_vector_track_pool;
extern LibTrackPool<LibPooledVectorCurveTrack>* g_vector_curve_track_pool;

extern LibTrackPool<LibPooledQuaternionTrack>* g_quaternion_track_pool;

#endif
