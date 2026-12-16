#ifndef SO3_OVERLAYS_1067_00_SCREEN_TRANSITIONS_H
#define SO3_OVERLAYS_1067_00_SCREEN_TRANSITIONS_H

#include "types.h"
#include "overlays/lib/screen_rect_inlines.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/1067-00/selection_widgets.h"

#ifdef __cplusplus
class FieldClass1525F0;
class FieldClass152600;
class LibCameraContext;
class LibImageCapture;
#else
typedef struct FieldClass1525F0 FieldClass1525F0;
typedef struct FieldClass152600 FieldClass152600;
typedef struct LibCameraContext LibCameraContext;
typedef struct LibImageCapture LibImageCapture;
#endif

#ifdef __cplusplus
extern "C" {

    /**
     * @brief Report whether the timed object is still running: modes 1 and 2 run until their flag is set, others
     * until the elapsed time reaches the limit.
     * @param object Timed object.
     * @return One while running, zero otherwise.
     */
    s32 func_0022A160(void* object);
}

#endif

/* Lib.bin data, not owned by this overlay: GS register values passed to resident_packet_set_alpha_2. */
extern "C" u64 D_4ED330[];
#ifdef __cplusplus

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
class FieldClass152600 : public LibTransformOwner, public FieldClass1DD400
{
public:
    /** @brief Clear the rectangle and corner points, reset the transition and place it at the screen depth. */
    FieldClass152600();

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
    virtual ~FieldClass152600();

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
    virtual void func_001DDB30(void* arg);

    /**
     * @brief Start the transition.
     * @param first Start colour.
     * @param second End colour.
     * @param duration Time the transition runs for.
     * @param mode Transition mode.
     * @param flag Byte kept at 0xF4.
     * @param angle Start angle of the corner points.
     * @param third Value kept at 0xCC.
     * @return Always 1.
     */
    virtual s32 start(u32 first, u32 second, float duration, s8 mode, u32 flag, float angle, float third);

    /** @brief Clear the field object's link to this transition. */
    virtual void unlink();

    u8 unk94[4];
    u32 start_color;
    u32 end_color;
    u32 color;
    float elapsed;
    float duration;
    float unkac;
    LibScreenRect rect;
    s32 depth;
    FieldClass1525F0* packet;
    float angle;
    float unkcc;
    FieldTransitionCorner corners[4];
    u8 draw_bucket_default;
    u8 index;
    s8 done;
    s8 mode;
    u8 unkf4;
    u8 unkf5_0 : 1;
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
class FieldClass1524C0 : public FieldClass152600
{
public:
    /** @brief Clear the attached objects and the buffer. */
    FieldClass1524C0();

    /** @brief Free the buffer and release the transition's texture. */
    virtual ~FieldClass1524C0();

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
    virtual void func_001DDB30(void* arg);

    /**
     * @brief Start the transition.
     * @param first Starting colour.
     * @param second Unused.
     * @param duration Time the transition runs for.
     * @param mode Transition mode.
     * @param flag Unused.
     * @param angle Start angle.
     * @param third Third start value.
     * @return Nonzero when the transition started.
     */
    virtual s32 start(u32 first, u32 second, float duration, s8 mode, u32 flag, float angle, float third);

    /** @brief Clear the field object's link to this transition. */
    virtual void unlink();

    u8 unk100[0x40];
    u64 chain[0x108];
    u64* chain_cursor;
    LibImageCapture* captures[16];
    void* buffer;
    u32 unk9c8;
    s32 unk9cc;
    s32 capture_frame;
    u32 unk9d4;
    s8 capture_state;
    u8 unk9d9;
    u8 unk9da[2];
    FieldTransitionChunk chunks[16];
    u32 extra_packets[16];
    s32 chunk_count;
    s32 extra_count;
    u8 unkaa4[0xC];
};
#endif

#endif
