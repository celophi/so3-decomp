#ifndef SO3_OVERLAYS_3253_00_SYSTEM_DEBUG_MENU_H
#define SO3_OVERLAYS_3253_00_SYSTEM_DEBUG_MENU_H

#include "types.h"
#include "overlays/3253-00/battle_debug.h"
#include "overlays/lib/clip_region.h"

struct FieldShapeDescriptor;

struct FieldShapeResource;

/** Lines around the shapes of a collision resource. */
class LibShapeLines : public LibPositionTransform
{
public:
    /** @brief Start without lines. */
    LibShapeLines();

    virtual ~LibShapeLines();

    /**
     * @brief Choose the color of a shape.
     * @param shape Shape.
     * @return Color.
     */
    virtual u32 get_shape_color(const FieldShapeDescriptor* shape);

    /**
     * @brief Create the lines for every shape of a resource.
     * @param resource Shape resource.
     */
    void func_003F9CD0(FieldShapeResource* resource);

    u8 unk30[0x24];
    LibUpdateList shapes;
    u8 unkcc_0 : 2;
    u8 shows_group_0 : 1;
    u8 shows_group_1 : 1;
    u8 shows_group_2 : 1;
    u8 unkcc_5 : 3;
};

/** Lines around the shapes of a collision resource, colored by the kind of each shape; vtable D_157720 in main data. */
class BattleShapeLines : public LibShapeLines
{
public:
    /**
     * @brief Create the lines for every shape of a resource.
     * @param resource Shape resource.
     */
    BattleShapeLines(FieldShapeResource* resource)
    {
        func_003F9CD0(resource);
        reset_marked_shapes();
    }

    virtual ~BattleShapeLines();

    /** @brief Detach the object and queue it on the resident object queue. */
    virtual void destroy();

    /** @brief Color the lines of the shapes that are shown, then update them. */
    virtual void update();

    /**
     * @brief Choose the color of a shape by its kind.
     * @param shape Shape.
     * @return Color.
     */
    virtual u32 get_shape_color(const FieldShapeDescriptor* shape);

    /** @brief Forget the two marked shapes. */
    void reset_marked_shapes();
};

/** One line of a debug menu. */
struct BattleDebugMenuEntry
{
    const char* name;
    s64 value;
    s64 min;
    s64 max;
};

/** Pages of the debug menu. */
enum BattleDebugMenuPage
{
    DEBUG_PAGE_MAIN,
    DEBUG_PAGE_INFORMATION,
    DEBUG_PAGE_COLOR_AND_SOUND,
    DEBUG_PAGE_CHARACTERS,
    DEBUG_PAGE_CLOSED = 0xFF
};

/** Debug menu of the older battle build, with vtable D_157750 in main data. */
class BattleDebugMenu : public LibListObject
{
public:
    /** @brief Start closed, with an empty packet and no memory taken. */
    BattleDebugMenu();

    /** @brief Delete the packet and free the memory the menu took. */
    virtual ~BattleDebugMenu();

    virtual s32 get_default_list_kind();

    /** @brief Read the pad, then draw the page that is open and carry out its commands. */
    virtual void update();

    /** @brief Show the main page with the options as they are now. */
    void open();

    /**
     * @brief Move the cursor and change the value of the line it is on.
     * @param line Line the cursor is on.
     * @param count Number of lines.
     * @param entries Lines of the menu.
     * @return New line.
     */
    s32 move_cursor(s32 line, s32 count, BattleDebugMenuEntry* entries);

    /** @brief Draw the menu that changes every party member or every enemy. */
    void update_character_page();

    /** @brief Draw the page that changes the background color and plays sounds. */
    void update_color_and_sound_page();

    /** @brief Draw the page that lists how much of the pools is in use. */
    void draw_information_page();

    /** @brief Draw the main page. */
    void draw_main_page();

    u8 page;
    u8 unk15;
    u8 unk16;
    u8 unk17;
    s32 held;
    s32 pressed;
    s32 repeated;
    s32 line;
    s32 color_line;
    s32 sound_number;
    s32 sound_pitch;
    s32 sound_volume;
    s32 sound_handle;
    s32 character_line;
    s32 full_active_presses;
    float cursor_offset;
    float cursor_speed;
    float unk4c;
    s32 unk50;
    s32 unk54;
    s32 item_message_x;
    s32 collection_message_x;
    void* dummy_blocks[3];
    LibPacketBuffer* packet;
};

/** Reads the debug buttons and shows a stop watch, with vtable D_157770 in main data. */
class BattleDebugKeys : public LibListObject
{
public:
    /** @brief Create the debug menu and add it to the update list. */
    BattleDebugKeys();

    /** @brief Destroy the menu. */
    virtual ~BattleDebugKeys();

    virtual s32 get_default_list_kind();

    /** @brief Read the debug buttons, then advance and draw the stop watch. */
    virtual void update();

    s32 is_stepping;
    float times[8];
    BattleDebugMenu* menu;
    u8 is_always_enabled;
    u8 is_timing;
};

#endif
