#ifndef SO3_OVERLAYS_1067_00_BUTTON_WAIT_H
#define SO3_OVERLAYS_1067_00_BUTTON_WAIT_H

#include "types.h"
#include "overlays/1067-00/object_lists.h"

/** Partial FieldSavedState: the resource index of the field to go back to. */
struct FieldObject1573A0Source
{
    u8 unk00[0x874];
    s32 resource_index;
};

/**
 * Listed object that runs the invention info scene until a button press, then clears it and hands over to a
 * FieldInventionInfoReturn that brings the field back, with vtable D_1573A0 in main data.
 */
class FieldInventionInfoWait : public FieldListObject, public FieldCallback
{
public:
    /** @brief Start in state 0 with a five-tick delay before the field's load, and mark the script as busy. */
    FieldInventionInfoWait();

    virtual ~FieldInventionInfoWait();

    /**
     * @brief Report the list kind this object goes in.
     * @return Always 4.
     */
    virtual s32 get_default_list_kind();

    /** @brief Delete the object through its virtual destructor. */
    virtual void release();

    /**
     * @brief Start loading the field to go back to once the delay ends; on a button press fade out, clear the scene's
     * objects and hand over to a FieldInventionInfoReturn, then finish once the field is back.
     */
    virtual void update();

    /**
     * @brief Reopen the main menu once the field is back, and mark the return as done.
     * @param arg Unused.
     */
    virtual void on_notify(void* arg);

    /**
     * @brief Set the kept field state to go back to, and mark the exit as requested by a button.
     * @param source Field state FieldInventionInfoEnter kept.
     */
    void set_source(FieldObject1573A0Source* source);

    FieldObject1573A0Source* source;
    float timer;
    float load_delay;
    s32 music_track;
    u8 state;
    u8 load_started : 1;
    u8 return_done : 1;
};

#endif
