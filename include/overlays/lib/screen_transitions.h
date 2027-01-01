#ifndef SO3_OVERLAYS_LIB_SCREEN_TRANSITIONS_H
#define SO3_OVERLAYS_LIB_SCREEN_TRANSITIONS_H

#include "types.h"
#include "main/dma_queue.h"
#include "main/object.h"
#include "main/packet.h"
#include "sdk/main/libdma_0012B2C8.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/model_base.h"
#include "overlays/lib/render_buffer.h"

class LibClass171F40;

/** Screen point, zeroed on construction: LibScreenWarp's warp grid at unka0 and LibExpandingRings's ring points. */
struct LibScreenGridPoint
{
    LibScreenGridPoint()
    {
        y = 0;
        x = 0;
    }

    float x;
    float y;
};

/** One of LibExpandingRings's six expanding rings. */
struct LibExpandingRing
{
    float size;
    float offset;
    u8 enabled : 1;
    u8 unk08_1_7 : 7;
    u8 unk09[3];
};

/**
 * LibPacketTransform that draws six expanding rings from a 128 KiB uncached buffer of its own, with vtables D_172080 and
 * D_172104 in main data.
 */
class LibExpandingRings : public LibPacketTransform
{
public:
    /** @brief Allocate the packet buffer over a buffer of its own and clear the records. */
    LibExpandingRings();

    /** @brief Delete the extra buffer. */
    virtual ~LibExpandingRings();

    /** @brief Update through the base. */
    virtual void update();

    virtual void build_packet(const void* matrix, void* context);

    float unk260;
    LibExpandingRing records[6];
    float unk2ac;
    float unk2b0;
    float unk2b4;
    float frame_step;
    s32 depth_offset;
    u8* unk2c0;
    u8 unk2c4_0 : 1;
    u8 unk2c4_1 : 1;
    u8 unk2c4_2 : 1;
    u8 unk2c4_3_7 : 5;
};

/** LibScreenWarp::stage values. */
enum LibScreenWarpStage
{
    SCREEN_WARP_START_CAPTURE = 0,
    SCREEN_WARP_CAPTURING = 1,
    SCREEN_WARP_RUNNING = 2,
    SCREEN_WARP_FINISHED = 3
};

/** LibScreenWarp::style values. */
enum LibScreenWarpStyle
{
    SCREEN_WARP_SWIRL = 0,
    SCREEN_WARP_RINGS = 1
};

/**
 * Transform owner that sends a DMA chain built at 0x150 and draws through a display of its own, with vtable
 * D_172120 in main data. It runs a timed transition (start_transition) on itself and on the held LibExpandingRings.
 */
class LibScreenWarp : public LibTransformOwner, public DmaSubmission
{
public:
    /** @brief Set up the transform, its packet buffer, entry array and own display, with the transition idle. */
    LibScreenWarp();

    virtual ~LibScreenWarp();

    /**
     * @brief Finish the object's packet.
     * @param channel DMA channel; unused.
     */
    virtual void complete_dma(u32 channel);

    /**
     * @brief Start the object's DMA chain on channel 1 (VIF1).
     * @param channel DMA channel; unused.
     */
    virtual void submit_dma(u32 channel);

    /**
     * @brief Report the list kind used when registration requests the default.
     * @return Always 14.
     */
    virtual s32 get_default_list_kind();

    /** @brief Destroy the transform, then the held object. */
    virtual void destroy();

    virtual void update();

    /** @brief Queue this object's DMA submission on the VIF1 queue. */
    virtual void render();

    /** @brief Use draw bucket 7. */
    virtual void set_default_draw_bucket();

    /**
     * @brief Return a bounding sphere that covers everything.
     * @return Sphere at the origin with a huge radius.
     */
    virtual const LibVector4* get_bounding_sphere();

    /**
     * @brief Build this object's packet.
     * @param matrix View matrix.
     * @param context Packet building context.
     */
    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Start a timed transition unless one is running: store its mode, duration and rate, and in mode 1 the step
     *        towards 208. When style is 1 it also starts the held object's own transition.
     * @param mode Transition mode.
     * @param duration Duration.
     * @param rate Rate the step is derived from.
     */
    void start_transition(u8 mode, float duration, float rate);

    /**
     * @brief Draw the captured screen strips. In mode 1 each strip's upload chain is sent straight to the GIF and the
     *        strip is drawn flat; in mode 0 the uploads are chained, each strip is drawn as two quads warped by the
     *        unka0 grid, and then the display's second frame buffer is drawn back over the screen in 64x32 tiles.
     * @param mode 1 for the flat pass, 0 for the warped pass.
     */
    void func_003F1330(s32 mode);

    /**
     * @brief Set how far the effect and its rings advance per update.
     * @param step Ticks per update; zero stops them.
     */
    void set_frame_step(float step)
    {
        frame_step = step;
        LibExpandingRings* rings = held;

        if (rings != 0)
        {
            rings->frame_step = step;
        }
    }

    /**
     * @brief Set how far below the overlay depth the effect and its rings are drawn.
     * @param offset Depth offset.
     */
    void set_depth_offset(s32 offset)
    {
        depth_offset = offset;
        LibExpandingRings* rings = held;

        if (rings != 0)
        {
            rings->depth_offset = offset;
        }
    }

    LibDisplay* display;
    LibPacketBuffer* packet;
    void* strips;
    LibScreenGridPoint* unka0;
    LibExpandingRings* held;
    LibClass171F40* capture;
    u8 unkac[4];
    float unkb0;
    float unkb4;
    float unkb8;
    float unkbc;
    float unkc0;
    float unkc4;
    float unkc8;
    float unkcc;
    float unkd0;
    float unkd4;
    float unkd8;
    float unkdc;
    u32 depth_offset;
    s32 unke4;
    float frame_step;
    u32* unkec;
    u32* unkf0;
    u8 unkf4[4];
    u8 stage;
    u8 style;
    u8 unkfa;
    u8 unkfb;
    u32 strip_size;
    s32 strip_count;
    u32 unk104;
    u8 unk108[0x48];
    u8 chain[0x840];
    DmaSourceTag* chain_cursor;
    u64* packet_start;

#ifdef SO3_FIELD_1070
    // TODO: the older Field build (1070-00) sets a flag here when blocks are still allocated at shutdown.
    u8 unk998_0 : 1;
    u8 unk998_1 : 1;
    u8 unk998_2_7 : 6;
#endif
};

#endif
