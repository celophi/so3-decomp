#ifndef SO3_OVERLAYS_LIB_COLOR_FADE_H
#define SO3_OVERLAYS_LIB_COLOR_FADE_H

#include "types.h"
#include "gs.h"
#include "main/dma_queue.h"
#include "main/system.h"
#include "main/utility.h"
#include "sdk/main/libdma_0012B2C8.h"
#include "overlays/lib/render_channels.h"

#ifdef __cplusplus

/** Depth new colour fades draw at. */
extern "C" s32 D_001B6694;

/** Rectangle of one colour that blends from a start colour to an end colour, then destroys itself (vtable D_179150). */
class LibColorFade : public LibTransformOwner, public LibDmaCallbacks
{
public:
    /** @brief Fade from black (alpha 128) to transparent over 30 frames. */
    LibColorFade()
    {
        reset();
        start_color = 0x80000000;
        color = 0x80000000;
        end_color = 0;
        duration = 30.0f;
        set_type_id(0x300);
        unk65 = 1;
        set_draw_flags(LIB_DRAW_FLAG_0400);
    }

    /** @brief Release the packet. */
    virtual ~LibColorFade();

    /**
     * @brief Return the list a colour fade goes in.
     * @return List kind 3.
     */
    virtual s32 get_default_list_kind();

    /** @brief Blend the colour for the time so far; once the fade is over, destroy it. */
    virtual void update();

    /** @brief Mark the fade pending and submit its packet. */
    virtual void render();

    /** @brief Draw in bucket 10. */
    virtual void set_default_draw_bucket();

    /**
     * @brief Build the packet: one sprite over the rectangle, scaled to the display.
     * @param matrix Matrix supplied by the caller; unused.
     * @param context Opaque caller context; unused.
     */
    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Finish the fade's drawing packet.
     * @param value Notification word.
     */
    virtual void on_packet_complete(u32 value);

    /** @brief Clear the colour and time, take the default area and depth, and allocate the packet. */
    void reset();

    u32 start_color;
    u32 end_color;
    u32 color;
    float elapsed;
    float duration;
    LibScreenRect rect;
    s32 depth;
    LibPacketBuffer* packet;
};
#endif

#endif
