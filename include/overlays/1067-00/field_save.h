#ifndef SO3_OVERLAYS_1067_00_FIELD_SAVE_H
#define SO3_OVERLAYS_1067_00_FIELD_SAVE_H

#include "types.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/retained_resource_loader.h"

extern FieldSavedState* D_001B6460;
extern FieldCameraMotion* D_001B6464;

/**
 * @brief Field list object that drives a context resource loader, with vtable D_15B830 in main data.
 *
 * The 0x30-byte object comes from the Lib heap. Its FieldCallback base at
 * offset 0x14 receives the stop request.
 */
class FieldClass15B830 : public FieldListObject, public FieldCallback
{
public:
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    FieldClass15B830();

    virtual ~FieldClass15B830();

    /**
     * @brief Report this object's default list kind.
     * @return Always 9.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach this object and add it to the resident object queue. */
    virtual void release();

    /** @brief Step the shutdown: save the script and camera motion, release the field's objects, then load the menu scene. */
    virtual void update();

    /**
     * @brief Request a stop by setting flag bit zero.
     * @param arg Unused.
     */
    virtual void on_notify(void* arg);

    u32 unk18;
    FieldClass157240* loader;
    s32 state;
    u32 unk24;
    s32 unk28;
    u8 stop_requested : 1;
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
