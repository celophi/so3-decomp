#ifndef SO3_OVERLAYS_1067_00_MENU_SCREEN_H
#define SO3_OVERLAYS_1067_00_MENU_SCREEN_H

#include "types.h"
#include "overlays/1067-00/CharacterManager.h"

class FieldDisplayModeRequest;

/**
 * @brief Enter or leave the display mode: mode 0 starts it and opens the menu runtime; mode 1 releases the display and
 * the screen text, reloads the field resources and points the runtime back at the script's character names.
 * @param object FieldMenuDisplay owner.
 * @param mode 0 to start, 1 to finish.
 */
void set_display_mode(void* object, u16 mode);

/**
 * @brief Turn the display's video output on or off.
 * @param object Unused.
 * @param enabled Nonzero to show the picture.
 * @return False when there is no display.
 */
bool set_display_output(void* object, bool enabled);

/** One-frame request that runs set_display_mode for the menu display from the update list. */
class FieldDisplayModeRequest : public FieldListObject
{
public:
    /** @brief Start with no menu display and mode 2 (no change). */
    FieldDisplayModeRequest()
    {
        menu_display = 0;
        mode = 2;
    }

    virtual ~FieldDisplayModeRequest();

    /**
     * @brief Report this object's default list kind.
     * @return Always 9.
     */
    virtual s32 get_default_list_kind();

    /** @brief Queue the object for release instead of deleting it. */
    virtual void release();

    /** @brief Switch the menu display's mode, then release this request. */
    virtual void update();

    void* menu_display;
    u16 mode;
};

#endif
