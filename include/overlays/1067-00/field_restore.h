#ifndef SO3_OVERLAYS_1067_00_FIELD_RESTORE_H
#define SO3_OVERLAYS_1067_00_FIELD_RESTORE_H

#include "types.h"
#include "overlays/1067-00/context_resource_loader.h"

struct FieldVec4A;

/**
 * @brief Brings the field back after the invention info scene, with vtable D_15B860 in main data: it puts back the
 * state and camera motion that FieldInventionInfoEnter kept and reloads the field.
 *
 * The 0x70-byte object keeps the field paused while it exists. Its FieldCallback base hears when the context loader
 * finishes.
 */
class FieldInventionInfoReturn : public FieldListObject, public FieldCallback
{
public:
    /**
     * @brief Store the field to go back to, reset the state and pause the field.
     * @param resource_index Scene resource of the field to go back to.
     */
    FieldInventionInfoReturn(s32 resource_index);

    virtual ~FieldInventionInfoReturn();

    /**
     * @brief Report this object's default list kind.
     * @return Always 5.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach this object and add it to the resident object queue. */
    virtual void release();

    /**
     * @brief Step the return: put the player and the saved script back, load the field again, restore the camera
     * motion, then notify the waiting object.
     */
    virtual void update();

    /**
     * @brief Note that the context loader finished.
     * @param arg Unused.
     */
    virtual void on_notify(void* arg);

#ifdef SO3_FIELD_1070
    u8 unk18[0x18];
#else
    u8 unk18[0x28];
#endif
    FieldVec4A camera_position;
    FieldContextResourceLoader* loader;
    FieldCallback* done_callback;
    s32 resource_index;
    s32 state;
    u8 load_done : 1;
    u8 unk60_1_7 : 7;
    u8 unk61[0xF];
};

#endif
