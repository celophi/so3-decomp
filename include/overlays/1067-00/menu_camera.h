#ifndef SO3_OVERLAYS_1067_00_MENU_CAMERA_H
#define SO3_OVERLAYS_1067_00_MENU_CAMERA_H

#include "types.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/menu_runtime.h"

struct FieldEntryOwner293F0;
struct ResidentContextLoader;

/**
 * @brief Return 8 when bit 1 of the resident context byte at 0xDF is clear.
 * @param camera Camera controller; unused.
 * @return 8 if the bit is clear, otherwise zero.
 */
s32 get_menu_flags(void* camera);

/**
 * @brief Create the screen text drawer if the system font resource is loaded and none exists yet.
 * @param object Unused.
 */
void create_screen_text_drawer(struct ResidentContextLoader* object);

/**
 * @brief Clear bit 0 in inactive entries of a 26-entry array.
 * @param object Receiver holding the entry array.
 */
void forget_unbuffered_reads(FieldEntryOwner293F0* object);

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
     * @brief Handle the FieldCallback request.
     * @param arg Request argument.
     */
    virtual void on_notify(void* arg);

    class LibClass1726C0* unk18;
    class LibClass172630* unk1c;
    float button_delay;
    float fade_timer;
    class FieldMenuOwner* menu;
    s32 requested_menu;
    u32 menu_argument;
    u32 open_packet_offset;
    u8 open_packet[4];
    u32 close_packet_offset;
    u32 close_packet;
    s32 party_ids[3];
    s8 saved_map_mode;
    u8 menu_locked : 1;
    u8 invention_info_open : 1;
    u8 open_requested : 1;
    u8 unk51_3 : 1;
    u8 fading : 1;
    u8 unk51_5 : 1;
    u8 keep_menu_active : 1;
    u8 fog_cleared : 1;
    u8 map_mode_saved : 1;
    u8 unk52_1_7 : 7;
    u8 unk53;
};

/** Partial input state with its held-button word. */
struct FieldInputWord
{
    u8 unk00[0x24];
    u32 held;
};

#endif
