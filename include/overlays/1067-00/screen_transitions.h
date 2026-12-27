#ifndef SO3_OVERLAYS_1067_00_SCREEN_TRANSITIONS_H
#define SO3_OVERLAYS_1067_00_SCREEN_TRANSITIONS_H

#include "types.h"
#include "overlays/lib/screen_rect_inlines.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/1067-00/selection_widgets.h"

class LibPacketBuffer;
class LibPacketBuffer;
class FieldColorTransition;
class LibImageCapture;

/**
 * @brief Report whether a screen transition is still running: strip and fan transitions run until their second
 * half is done, others until the elapsed time reaches the duration.
 * @param transition Screen transition.
 * @return One while running, zero otherwise.
 */
s32 is_transition_running(FieldColorTransition* transition);

/* Lib.bin data, not owned by this overlay: GS register values passed to resident_packet_set_alpha_2. */
extern u64 g_normal_blend_alpha[];

/**
 * Transition shapes: a full-screen rectangle, a rotated strip over the corner points, or a fan out of the centre.
 * Strip and fan transitions run twice, in and then out.
 */
enum
{
    TRANSITION_FULL_SCREEN = 0,
    TRANSITION_STRIP = 1,
    TRANSITION_FAN = 2
};

/** Corner point of a transition in screen pixels. */
struct FieldTransitionCorner
{
    /** @brief Start at the origin. */
    FieldTransitionCorner()
    {
        x = y = 0;
    }

    s32 x;
    s32 y;
};

/** Screen transition with vtable D_152600 in main data; it draws through a packet of its own. */
class FieldColorTransition : public LibTransformOwner, public FieldCallback
{
public:
    /** @brief Clear the rectangle and corner points, reset the transition and place it at the screen depth. */
    FieldColorTransition();

    /**
     * @brief Allocate storage from the field heap.
     * @param size Size in bytes.
     * @return Storage.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the field heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Destroy the packet. */
    virtual ~FieldColorTransition();

    /**
     * @brief Return the list kind the transition is added to.
     * @return Always 3.
     */
    virtual s32 get_default_list_kind();

    /** @brief Unlink the transition, then destroy it. */
    virtual void destroy();

    /** @brief Advance the transition. */
    virtual void update();

    /** @brief Mark the transition drawn and submit its packet. */
    virtual void render();

    /** @brief Use the transition's own draw bucket. */
    virtual void set_default_draw_bucket();

    /**
     * @brief Build the transition's packet.
     * @param matrix Unused transform.
     * @param context Draw context.
     */
    virtual void build_packet(const void* matrix, void* context);

    /** @brief Clear the timers and mode, cover the whole screen and allocate the packet. */
    virtual void reset();

    /** @brief Allocate the transition's packet from the field context's heap. */
    virtual void allocate_packet();

    /**
     * @brief Finish the transition's packet.
     * @param arg Unused.
     */
    virtual void on_notify(void* arg);

    /**
     * @brief Start the transition.
     * @param from_color Start colour.
     * @param to_color End colour; an alpha of 0x80 keeps the transition on screen once it is over.
     * @param duration Time the transition runs for.
     * @param mode TRANSITION_* shape.
     * @param blend Blend mode index (0 to 2 pick ALPHA_2 entries 2, 7 and 1).
     * @param angle Strip rotation, or the fan centre's horizontal offset.
     * @param offset_y The fan centre's vertical offset.
     * @return Always 1.
     */
    virtual s32 start(u32 from_color, u32 to_color, float duration, s8 mode, u32 blend, float angle, float offset_y);

    /** @brief Clear the field object's link to this transition. */
    virtual void unlink();

    /**
     * @brief Add the drawing state packet to the transition's packet: TEXFLUSH, TEXCLUT, TEX1_2, ALPHA_2, TEST_2, TEXA
     * and the display's depth buffer as ZBUF_2.
     */
    void add_drawing_state();

    /**
     * @brief Set the area the transition covers and its depth.
     * @param area Area in screen pixels.
     * @param area_depth Depth the transition draws at.
     */
    void set_area(const LibScreenRect& area, s32 area_depth)
    {
        const s32* source = &area.x;

        for (s32 i = 0; i < 4; i++)
        {
            (&rect.x)[i] = source[i];
        }

        depth = area_depth;
    }

    u8 unk94[4];
    u32 start_color;
    u32 end_color;
    u32 color;
    float elapsed;
    float duration;
    float start_delay;
    LibScreenRect rect;
    s32 depth;
#ifdef SO3_FIELD_1070
    LibPacketBuffer* packet;
#else
    LibPacketBuffer* packet;
#endif
    float angle;
    float offset_y;
    FieldTransitionCorner corners[4];
    u8 draw_bucket_default;
    u8 index;
    s8 done;
    s8 mode;
    u8 blend_mode;
    u8 fixed_step : 1;
    u8 unkf5_1_7 : 7;
    u8 unkf6[0xA];
};

/** Packet chunk a transition queues: its address and size. */
struct FieldTransitionChunk
{
    u32 address;
    u32 size;
};

/** Screen transition with vtable D_1524C0 in main data, using a 0x40-sized texture and 16 attached objects. */
class FieldTextureTransition : public FieldColorTransition
{
public:
    /** @brief Clear the attached objects and the buffer. */
    FieldTextureTransition();

    /** @brief Free the buffer and release the transition's texture. */
    virtual ~FieldTextureTransition();

    /** @brief Unlink the transition, destroy it and release the attached objects. */
    virtual void destroy();

    /** @brief Advance the transition. */
    virtual void update();

    /** @brief Mark the transition drawn and submit its packet. */
    virtual void render();

    /**
     * @brief Build the transition's packet.
     * @param matrix Unused transform.
     * @param context Draw context.
     */
    virtual void build_packet(const void* matrix, void* context);

    /** @brief Reset as the base does, one step deeper, without a buffer. */
    virtual void reset();

    /** @brief Allocate the transition's packet from the field context's heap. */
    virtual void allocate_packet();

    /**
     * @brief Finish the transition's packet.
     * @param arg Unused.
     */
    virtual void on_notify(void* arg);

    /** @brief Free the capture buffer, which the loader gives up when memory runs out. */
    void release_buffer()
    {
        delete buffer;
        buffer = 0;
    }

    /**
     * @brief Start the transition.
     * @param from_color Starting colour.
     * @param to_color Unused.
     * @param duration Time the transition runs for.
     * @param mode TRANSITION_* shape.
     * @param blend Unused.
     * @param angle Strip rotation, or the fan centre's horizontal offset.
     * @param offset_y The fan centre's vertical offset.
     * @return Nonzero when the transition started.
     */
    virtual s32 start(u32 from_color, u32 to_color, float duration, s8 mode, u32 blend, float angle, float offset_y);

    /** @brief Clear the field object's link to this transition. */
    virtual void unlink();

    u8 unk100[0x40];
    u64 chain[0x108];
    u64* chain_cursor;
    LibImageCapture* captures[16];
    void* buffer;
    u32 strip_size;
    s32 strip_count;
    s32 capture_frame;
    u32 texture_address;
    s8 capture_state;
    u8 capture_draw_bucket;
    u8 unk9da[2];
    FieldTransitionChunk chunks[16];
    u32 extra_packets[16];
    s32 chunk_count;
    s32 extra_count;
    u8 unkaa4[0xC];
};

#endif
