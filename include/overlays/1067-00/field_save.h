#ifndef SO3_OVERLAYS_1067_00_FIELD_SAVE_H
#define SO3_OVERLAYS_1067_00_FIELD_SAVE_H

#include "types.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/retained_resource_loader.h"

extern FieldSavedState* g_saved_field_state;
extern FieldCameraMotion* g_saved_camera_motion;

/**
 * @brief Opens the main menu's invention info scene, with vtable D_15B830 in main data: it keeps the field's state and
 * camera motion, releases the field, loads the scene and hands over to the object that waits to go back.
 *
 * The 0x30-byte object (0x2C in overlay 1070) comes from the Lib heap. Its FieldCallback base hears when the change request finishes.
 */
class FieldInventionInfoEnter : public FieldListObject, public FieldCallback
{
public:
    /**
     * @brief Allocate storage through the Lib heap.
     * @param size Byte count.
     * @return Object storage.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Pause the field, drop the pending loaders and queue the invention info scene's load. */
    FieldInventionInfoEnter();

    virtual ~FieldInventionInfoEnter();

    /**
     * @brief Report this object's default list kind.
     * @return Always 9.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach this object and add it to the resident object queue. */
    virtual void release();

    /**
     * @brief Step the hand-over: keep the field's state and camera motion, release the field's objects, then start
     * the invention info scene and hand over to the object that waits to go back.
     */
    virtual void update();

    /**
     * @brief Note that the change request finished.
     * @param arg Unused.
     */
    virtual void on_notify(void* arg);

    u32 unk18;
    FieldInventionInfoLoader* loader;
    s32 state;
    u32 map_index;
#ifndef SO3_FIELD_1070
    s32 music_track;
#endif
    u8 change_done : 1;
    u8 state_saved : 1;
    u8 unk2c_2_7 : 6;
    u8 unk2d[3];
};

/**
 * @brief Copy a camera motion.
 * @param motion Motion to fill.
 * @param source Motion to copy.
 */
static inline void copy_motion(FieldCameraMotion* motion, const FieldCameraMotion* source)
{
    *motion = *source;
}

#endif
