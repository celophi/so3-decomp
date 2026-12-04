#ifndef SO3_OVERLAYS_LIB_DEPTH_OF_FIELD_H
#define SO3_OVERLAYS_LIB_DEPTH_OF_FIELD_H

#include "types.h"
#include "main/main.h"
#include "main/dma_queue.h"
#include "gs.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "overlays/lib/display_manager.h"
#include "overlays/lib/image_capture.h"

#ifdef __cplusplus

#define LIB_CLASS_1745F0_STRIP_WORDS 64
#define LIB_CLASS_1745F0_CAPTURE_COUNT 5
#endif

#ifdef __cplusplus
extern "C" {
#endif

/** Return the fixed integer value 14. */
s32 func_0044A5E0(void* object);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/** List object that keeps up to five VRAM captures and their positions, with vtable D_1745F0 in main data. */
class LibClass1745F0 : public LibListObject
{
public:
    /**
     * @brief Set up the capture positions and one capture.
     * @param display Display the captures read from.
     * @param unk78 Object whose transform the update reads.
     */
    LibClass1745F0(LibCameraContext* display, void* unk78);

    /** @brief Destroy the captures, then the list object. */
    virtual ~LibClass1745F0();

    /**
     * @brief Return the fixed list kind 14.
     * @return Always 14.
     */
    virtual s32 get_default_list_kind();

    /** @brief Destroy the captures, then queue the object for release. */
    virtual void destroy();

    /** @brief Queue this frame's captures. */
    virtual void update();

    /**
     * @brief Destroy the current captures and create new ones, registering each with the renderer.
     * @param count Captures to create.
     */
    void set_capture_count(s32 count);

    /** @brief Detach and destroy every capture. */
    void release_captures()
    {
        for (s32 i = 0; i < LIB_CLASS_1745F0_CAPTURE_COUNT; i++)
        {
            if (captures[i])
            {
                lib_object_detach_owner(captures[i]);
                captures[i]->destroy();
                captures[i] = 0;
            }
        }
    }

    u8 unk14[0xC];
    FieldVec4A positions[LIB_CLASS_1745F0_CAPTURE_COUNT];
    s32 capture_count;
    LibCameraContext* display;
    void* unk78;
    float focus;
    float focus_velocity;
    float focus_acceleration;
    u8 unk88;
    u8 recreated;
    u8 unk8a[6];
    u32 strips[LIB_CLASS_1745F0_CAPTURE_COUNT][LIB_CLASS_1745F0_STRIP_WORDS];
    LibImageCapture* captures[LIB_CLASS_1745F0_CAPTURE_COUNT];
};

/** Transform owner with vtable D_00174570 in main data that sends its display manager's effect packet. */
class LibClass174570 : public LibTransformOwner
{
public:
    /** @brief Start as a type 0x800 object with draw flag 0x400. */
    LibClass174570()
    {
        unk65 = 1;
        type_id = 0x800;
        draw_flags = 0x400;
    }

    virtual ~LibClass174570();

    /** @brief Send the effect display's ready packet and finish this object's packet. */
    virtual void render();

    /** @brief Draw in bucket 8. */
    virtual void set_default_draw_bucket();

    /**
     * @brief Return a bounding sphere at the origin with a huge radius, so the object is never culled.
     * @return Bounding sphere; it lives on this function's stack.
     */
    virtual const LibVector4* get_bounding_sphere();

    /**
     * @brief Promote the effect display's pending packet to the ready one when the effect is on.
     * @param matrix Unused.
     * @param context Unused.
     */
    virtual void build_packet(const void* matrix, void* context);

    LibDisplayManager* manager;
};
#endif

#endif
