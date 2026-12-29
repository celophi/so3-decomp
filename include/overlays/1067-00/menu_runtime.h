#ifndef SO3_OVERLAYS_1067_00_MENU_RUNTIME_H
#define SO3_OVERLAYS_1067_00_MENU_RUNTIME_H

#include "types.h"
#include "overlays/1067-00/menu_resources.h"
#include "overlays/1067-00/menu_screen.h"
#include "overlays/1067-00/screen_drawer.h"

class FieldCallback;
class FieldMenuOwner;
class FieldResourceRequestHandler;
struct LibCharacterEquipment;
struct LibCharacterRecord;
struct LibSystemSettings;
class FieldMenuManager;
class FieldDelayedDisplaySwitch;
class FieldMenuDisplayCamera;
class LibCamera;
class LibLight;
class LibLightList;
class LibListObject;
class LibTransform;

/**
 * Menus the field can open, each run by its own module (cequip.bin and the rest) except the main menu. A window's
 * state names the menu to switch to, or FIELD_MENU_CLOSE.
 */
enum FieldMenuId
{
    FIELD_MENU_NONE = 0,
    FIELD_MENU_MAIN = 1,
    FIELD_MENU_EQUIP = 2,
    FIELD_MENU_STATUS = 3,
    FIELD_MENU_SKILL = 4,
    FIELD_MENU_ITEM = 5,
    FIELD_MENU_CONFIG = 6,
    FIELD_MENU_CARD = 7,
    FIELD_MENU_TACTICS = 8,
    FIELD_MENU_SHOP = 11,
    FIELD_MENU_ITEM_CREATION = 12,
    FIELD_MENU_CLOSE = 0xFF
};

/**
 * Bits of a menu argument: the card menu's save or load and its record-only mode (which loads just the sealed record
 * from a save), no saving (the main menu away from a save point), close without fading the field back in, or (from a
 * window) keep the current argument. The main menu also takes the FieldMainMenuRow to start on, shifted by
 * FIELD_MENU_START_ROW_SHIFT.
 */
enum FieldMenuArgument
{
    FIELD_MENU_CARD_SAVE = 0x1,
    FIELD_MENU_CARD_LOAD = 0x2,
    FIELD_MENU_NO_SAVE = 0x8,
    FIELD_MENU_CARD_RECORD_ONLY = 0x10,
    FIELD_MENU_CLOSE_WITHOUT_FADE = 0x40,
    FIELD_MENU_KEEP_ARGUMENT = 0x80
};

#define FIELD_MENU_START_ROW_SHIFT 8

/** Rows of the main menu's command window. */
enum FieldMainMenuRow
{
    MAIN_MENU_SYMBOLOGY,
#ifndef SO3_FIELD_1070
    MAIN_MENU_SKILLS,
#endif
    MAIN_MENU_ITEMS,
    MAIN_MENU_EQUIPMENT,
    MAIN_MENU_STATUS,
    MAIN_MENU_CONFIG,
    MAIN_MENU_TACTICS,
    MAIN_MENU_DICTIONARY,
    MAIN_MENU_INVENTION_INFO,
    MAIN_MENU_CARD,
    MAIN_MENU_ROW_COUNT
};

/**
 * Bits a menu owner passes its result callback once the menu is gone: the card menu was cancelled, a saved game was
 * loaded, the record-only card menu was cancelled, or the screen stays black for whoever opened the menu.
 */
enum FieldMenuResult
{
    FIELD_MENU_RESULT_CANCELLED = 0x1,
    FIELD_MENU_RESULT_GAME_LOADED = 0x2,
    FIELD_MENU_RESULT_RECORD_CANCELLED = 0x4,
    FIELD_MENU_RESULT_KEEP_BLACK = 0x8
};

/**
 * @brief Ask the active menu window to close without fading the field back in.
 * @param object Unused.
 * @return Zero when no menu is open, one otherwise.
 */
s32 field_close_menu_without_fade(void* object);

/**
 * @brief Set the menu the manager loads and its argument; argument bit 3 clears the manager's unk88.
 * @param manager Menu manager.
 * @param menu FieldMenuId to load.
 * @param argument Menu argument.
 * @return Always 1.
 */
s32 field_select_menu(FieldMenuManager* manager, s32 menu, u32 argument);

/**
 * Opens a field menu: waits until the heap has room, creates the menu systems and the menu display, runs the menu and
 * gives the field back its display, lights and heap when the menu closes.
 */
class FieldMenuOwner : public FieldListObject
{
public:
    /**
     * @brief Set up the owner for a menu.
     * @param requested_menu FieldMenuId to open; FIELD_MENU_MAIN sets is_main_menu.
     * @param argument Menu argument.
     */
    FieldMenuOwner(s32 requested_menu, u32 argument);

    virtual ~FieldMenuOwner();

    /**
     * @brief Report this owner's default list kind.
     * @return Always 3.
     */
    virtual s32 get_default_list_kind();

    /** @brief Release the display camera's look-at transform. */
    virtual void func_slot1c();

    /**
     * @brief Create the menu display unless one exists.
     * @return True when it was created.
     */
    u8 create_menu_display();

    /**
     * @brief Create the request handler, the menu manager, the menu resources and the menu runtime.
     * @return True when all four were created.
     */
    u8 create_systems();

    /** @brief Release the request handler, the menu manager, the menu resources and the menu runtime. */
    void release_systems();

    /**
     * @brief Create the resource request handler and add it to the update list.
     * @return True when it was created.
     */
    u8 create_request_handler();

    /**
     * @brief Create the menu manager for the requested menu and add it to the update list.
     * @return True when it was created.
     */
    u8 create_menu_manager();

    /**
     * @brief Create the menu resources and add them to the update list.
     * @return True when they were created.
     */
    u8 create_menu_resources();

    /**
     * @brief Create the menu runtime shared through g_menu_runtime.
     * @return True when it was created.
     */
    u8 create_runtime();

    /**
     * @brief Pick the menu's module resource and its text resource for the game's language.
     * @param menu FieldMenuId to open.
     * @param argument Menu argument; unused.
     * @return The menu's module resource key, or -1 for the main menu, which has no module.
     */
    s32 select_menu_resources(s32 menu, s32 argument);

    /**
     * @brief Step the menu owner: wait until the heap has room and create the menu systems, then run the menu's open,
     * wait, close and release states.
     */
    void step_menu_owner();

    /**
     * @brief Start the display owner once: attach it to the menu display, set its mode and add it to the update list, then
     * run the mode's light and display setup.
     * @param mode Display mode; zero sets up the owner's own light and display.
     */
    void start_display_owner(u16 mode);

    /** @brief Make the scene's display current again and destroy the owner's display. */
    void restore_scene_display();

    /**
     * @brief Set a display camera's pixel aspect from the display size, widened for a 16:9 screen.
     * @param target Camera to update.
     */
    void set_pixel_aspect(LibListObject* target);

    /** @brief Create the owner's camera, aimed through a new transform, fit it to the screen and make it current. */
    void create_display();

    /** @brief Fit the owner's display to the screen, then set its pixel aspect. */
    void fit_display();

    /** @brief Give the renderer back the light list the owner replaced, and release the owner's scene light. */
    void restore_light_list();

    /** @brief Give the owner its own light list with one white light, and make it the renderer's light list. */
    void create_light();

    /**
     * @brief Report whether the menu window has closed; on closing, start the field fade-in unless the window asked
     * to skip it.
     * @return Zero while the window is open, otherwise one.
     */
    u8 is_window_closed();

    /**
     * @brief Clear the new item flags when asked, free the owner's buffer, display and light list, queue the owner for
     * release and restore the context's flag bit.
     */
    void close_menu();

    /**
     * @brief Set the callback the owner notifies with its result flags when the menu is gone, and a second value.
     * @param callback Callback to notify.
     * @param value Value stored next to it.
     */
    void set_result_callback(FieldCallback* callback, void* value);

    /**
     * @brief Report whether this owner runs the main menu.
     * @return Whether the owner was opened for FIELD_MENU_MAIN.
     */
    bool opened_main_menu() const
    {
        return is_main_menu;
    }

    /**
     * @brief Reset the owner for a menu: save the allocation heap and the context's single-payload flag, then create
     *        the menu display.
     * @param requested_menu FieldMenuId to open.
     * @param argument Menu argument.
     */
    void prepare(s32 requested_menu, u32 argument);

    FieldResourceRequestHandler* request_handler;
    FieldMenuManager* menu_manager;
    s32 menu;
    u32 menu_argument;
    FieldCallback* result_callback;
    void* result_value;
    u8 unk2c;
    u8 is_main_menu;
    u8 field_hidden;
    u8 unk2f;
    s32 module_key;
    u32 menu_resource_key;
    u16 step;
    u8 unk3a[2];
    FieldMenuDisplay* menu_display;
    u8 closed_without_fade;
    u8 unk41[3];
    FieldDisplayModeRequest* display_owner;
    float close_delay;
    LibTransform* look_at;
    FieldMenuDisplayCamera* display;
    FieldDelayedDisplaySwitch* display_switch;
    u32 saved_heap;
    LibLight* light;
    u8 saved_single_payload;
    u8 unk61[3];
    LibLightList* previous_lights;
    LibLightList* lights;
    u8 started;
    u8 unk6d;
    u8 refresh_characters;
    u8 unk6f;
    FieldMenuResources* resources;
    u8 unk74;
    u8 unk75[3];
    s32 unk78;
    u8 unk7c;
    u8 unk7d[3];
    u32 unk80;
    u8 unk84;
    u8 unk85[3];
    u32 unk88;
    u8 unk8c;
    u8 unk8d[3];
    u16 unk90;
    u16 unk92;
    u32 buffer;
    u8 unk98[2];
    u8 clear_new_items;
    u8 game_loaded;
    u8 cancelled;
    u8 record_cancelled;
    u8 keep_black;
    u8 unk9f;
    s32 heap_wait_frames;
    s16 heap_step;
    u8 systems_created;
    u8 first_selection;
    float open_delay;
};

/** Menu runtime shared through g_menu_runtime, with vtable D_153D40 in main data. */
class FieldMenuRuntime
{
public:
    LibSystemSettings* settings;
    LibCharacterRecord* characters;
    LibCharacterEquipment* equipment;
    FieldMenuOwner* owner;
    FieldMenuManager* manager;
    FieldResourceRequestHandler* request;
    u32 unk18;
    LibCamera* camera;
    FieldMenuResources* resources;

    /**
     * @brief Look up the resident entries the menus read.
     * @param manager Menu manager.
     */
    FieldMenuRuntime(FieldMenuManager* manager);

    virtual ~FieldMenuRuntime();
};

#endif
