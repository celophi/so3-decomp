#ifndef SO3_OVERLAYS_1067_00_MENU_SCREEN_H
#define SO3_OVERLAYS_1067_00_MENU_SCREEN_H

#include "types.h"
#include "overlays/1067-00/object_lists.h"

class FieldClass159A80;

/**
 * @brief Enter or leave the display mode: mode 0 starts it and opens the menu runtime; mode 1 releases the display and
 * the screen text, reloads the field resources and points the runtime back at the script's character names.
 * @param object FieldMenuDisplay owner.
 * @param mode 0 to start, 1 to finish.
 */
void set_display_mode(void* object, u16 mode);

/**
 * @brief Apply the requested state when the global receiver is available.
 * @param object Caller receiver; unused by the imported routine.
 * @param enabled State passed to the imported routine.
 * @return True when the global receiver is available.
 */
bool func_002BC610(void* object, bool enabled);

/** Partial Field object with vtable D_159A80 in main data. */
class FieldClass159A80 : public FieldListObject
{
public:
    /** @brief Start with no attached object and mode 2. */
    FieldClass159A80()
    {
        unk14 = 0;
        unk18 = 2;
    }

    virtual ~FieldClass159A80();

    /**
     * @brief Report this object's default list kind.
     * @return Always 9.
     */
    virtual s32 get_default_list_kind();

    /** @brief Queue the object for release instead of deleting it. */
    virtual void release();

    /** @brief Reset the attached object's mode, then release this object. */
    virtual void update();

    void* unk14;
    u16 unk18;
};

#endif
