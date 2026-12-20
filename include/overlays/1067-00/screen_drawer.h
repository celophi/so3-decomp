#ifndef SO3_OVERLAYS_1067_00_SCREEN_DRAWER_H
#define SO3_OVERLAYS_1067_00_SCREEN_DRAWER_H

#include "types.h"

class FieldMenuDisplay;
class LibCamera;
class LibCameraContext;

/** The 640x224 display the field menus draw on, plus what the field had before it was swapped in. */
class FieldMenuDisplay
{
public:
    LibCameraContext* display;
    LibCamera* field_camera;
    u8 mode_done;
    u8 menu_display_ready;
    u32 saved_heap;

    /** @brief Start with no display and every state clear. */
    FieldMenuDisplay();

    /** @brief Delete the display. */
    virtual ~FieldMenuDisplay();

    /**
     * @brief Clear the used VRAM to black, one 256x256 32-bit block per 0x40 pages, waiting for each upload.
     */
    void clear_vram();

    /**
     * @brief Replace the field display with a 640x224 one for the menu screen, then rebuild the texture cache, the field
     *        runtime, the scene camera's screen bounds and the screen text.
     * @return One on success, zero when the display cannot be created or the context has no character names.
     */
    u8 enter_menu_display();
};

#endif
