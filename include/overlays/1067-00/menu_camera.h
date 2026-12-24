#ifndef SO3_OVERLAYS_1067_00_MENU_CAMERA_H
#define SO3_OVERLAYS_1067_00_MENU_CAMERA_H

#include "types.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/menu_runtime.h"


/**
 * @brief Report the main menu's argument, which allows saving only near a save point.
 * @param camera Camera controller; unused.
 * @return Zero near a save point, otherwise FIELD_MENU_NO_SAVE.
 */
s32 get_menu_flags(void* camera);

/**
 * @brief Create the screen text drawer if the system font resource is loaded and none exists yet.
 * @param object Unused.
 */
void create_screen_text_drawer(FieldLoader* object);

/** Camera controller retained by the field context. */
class FieldMenuCamera : public FieldListObject, public FieldCallback
{
public:
    FieldMenuCamera();

    virtual ~FieldMenuCamera();

    /**
     * @brief Report this object's default list kind.
     * @return Always 3.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach from the owning list and queue the object for release. */
    virtual void release();

    /** @brief Update the camera. */
    virtual void update();

    /**
     * @brief Close the menu and restore the field: leave the field program when the startup load was cancelled, restart
     *        the field state after a load, and fade the field back in unless the screen should stay black.
     * @param arg FieldMenuResult bits.
     */
    virtual void on_notify(void* arg);

    class LibBlurPass* saved_blur;
    class LibGlowPass* saved_glow;
    float button_delay;
    float fade_timer;
    class FieldMenuOwner* menu;
    s32 requested_menu;
    u32 menu_argument;
    u32 open_packet_offset;
    u32 open_packet;
    u32 close_packet_offset;
    u32 close_packet;
    s32 party_ids[3];
    // The older Field build (1070-00) has no map mode override.
#ifndef SO3_FIELD_1070
    s8 saved_map_mode;
#endif
    u8 menu_locked : 1;
    u8 invention_info_open : 1;
    u8 open_requested : 1;
    u8 menu_opened : 1;
    u8 fading : 1;
    u8 menu_closed : 1;
    u8 keep_menu_active : 1;
    u8 screen_passes_cleared : 1;
#ifndef SO3_FIELD_1070
    u8 override_map_mode : 1;
    u8 unk52_1_7 : 7;
    u8 unk53;
#endif
};

#endif
