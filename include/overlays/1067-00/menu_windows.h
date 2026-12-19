#ifndef SO3_OVERLAYS_1067_00_MENU_WINDOWS_H
#define SO3_OVERLAYS_1067_00_MENU_WINDOWS_H

#include "types.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/list_window.h"
#include "overlays/1067-00/resource_widgets.h"

class FieldCommunicatorNoticeWindow;
class FieldDictionaryTermWindow;
class FieldDictionaryCategoryWindow;
class FieldMainMenuHelpWindow;
class FieldMainMenuInfoWindow;
class FieldMainMenuPartyWindow;
class FieldMainMenuCommandWindow;
class FieldMainMenu;
class ItemCreationClass1746A0;
struct LibTextWidget;

/** Partial field object using the D_15AD40 vtable. */
typedef struct FieldObject15AD40
{
    void func_00265490(u8 value);

    u8 unk00[0x12C];
    u8 unk12C;
} FieldObject15AD40;

/**
 * @brief Find a list's node by position.
 * @param object List to walk.
 * @param count Zero-based node index.
 * @return The node, or null when the list is shorter.
 */
void* number_node_at(void* object, s32 count);

/**
 * @brief Find a list's node by position.
 * @param object List to walk.
 * @param count Zero-based node index.
 * @return The node, or null when the list is shorter.
 */
void* text_node_at(void* object, s32 count);

/**
 * @brief Remove the first object from a list.
 * @param list List to take from.
 * @param item Receives the removed object.
 * @return One when an object was removed, otherwise zero.
 */
s32 take_gauge(void* list, struct FieldListObject** item);

/**
 * @brief Delete every node after the head node and reset the count.
 * @param list List to clear.
 */
void clear_gauges(void* list);

/**
 * @brief Delete every node after the head node and reset the count.
 * @param list List to clear.
 */
void clear_owned_objects(void* list);

/**
 * @brief Remove the first object from a list.
 * @param list List to take from.
 * @param item Receives the removed object.
 * @return One when an object was removed, otherwise zero.
 */
s32 take_owned_object(void* list, struct FieldListObject** item);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_0026E390(void* object);

/**
 * Dictionary term list: the chosen category's terms with their descriptions, unread ones in green; vtable D_1541B0 in
 * main data. Partial.
 */
class FieldDictionaryListWindow : public FieldMenuListWindow
{
public:
    /**
     * @brief Create the list window for a menu controller.
     * @param owner Controller that owns the window.
     */
    FieldDictionaryListWindow(FieldMainMenu* owner);

    virtual ~FieldDictionaryListWindow();

    virtual void func_slot5c();

    virtual u8 func_slotb0();

    virtual u8 func_slotb4();

    virtual s32 func_slot104(u32 associated);

    virtual void func_slot108(u8 category);

    virtual void func_slot10c(u32 value, u32 alternate);

    /**
     * @brief Fill the visible rows from the controller's term codes, tinting unread terms green.
     * @param start First list index.
     */
    virtual void refresh_rows(s32 start);

    /**
     * @brief Position the rows.
     * @param start Vertical offset.
     */
    virtual void set_scroll_position(float start);

    FieldMainMenu* controller;
    LibWidget* panel;
    LibTextWidget* descriptions[15];
    float name_x;
    FieldRuntimeValues* runtime_values;
    u16 row_count;
    u16 category;
    s32 saved_start[5];
    s32 saved_selected[5];
};

/** Field message window with vtable D_153FD0 in main data, notifying an attached window when its text ends. */
class FieldAttachedMessageWindow : public LibMessageWindow
{
public:
    /**
     * @brief Create the window attached to another window.
     * @param attached Window notified when the text ends.
     */
    FieldAttachedMessageWindow(FieldMenuWindow* attached);

    virtual ~FieldAttachedMessageWindow();

    /** @brief Play the menu sound and notify the attached window when the text ends. */
    virtual void func_00461970();

    /** @brief Queue the window for release through its callback-transform base. */
    virtual void destroy();

    FieldMenuWindow* window;
};

/** Pointer list with vtable D_154B90 in main data. */
class FieldOwnedObjectList : public FieldCountedList
{
public:
    /** @brief Allocate the head node and initialize the empty list. */
    FieldOwnedObjectList();

    /** @brief Release the list nodes and head node storage. */
    virtual ~FieldOwnedObjectList();
};

/**
 * Field main menu controller (menu 1): creates and links its windows; vtables D_154AD0 and D_154AE0 in main data.
 * Partial.
 */
class FieldMainMenu : public FieldCallback, public FieldMenuController
{
    public:
        /** @brief Initialize both bases and clear the controller state. */
        FieldMainMenu();

        virtual ~FieldMainMenu();

        /**
         * @brief Apply a queued command selection and a queued character refresh, then create the shared cursor.
         * @return One on success, or zero when an allocation or the cursor fails.
         */
        virtual u8 func_00264110();

        /**
         * @brief Report whether window setup finished.
         * @return Setup flag.
         */
        virtual u8 windows_ready();

        /**
         * @brief Load the completed menu resource and create the windows.
         * @param buffer Completed resource buffer.
         * @return Window creation result.
         */
        virtual s32 on_resource_loaded(void* buffer);

        /**
         * @brief Create the menu windows.
         * @return One after setup.
         */
        virtual s32 init_windows();

        /**
         * @brief Return the loaded resource slot.
         * @return Resource slot.
         */
        virtual u32 get_resource_slot();

        /** @brief Release the controller's resources and dispatch its release handler. */
        virtual void func_slot5c();

        /** @brief Submit the controller to the resident object queue. */
        virtual void release();

        u32 resource_slot;
        u8 windows_ready_flag;
        u8 unk3d[3];
        u32 unk40;
        u8 unk44;
        u8 unk45[3];
        FieldDictionaryCategoryWindow* category_window;
        u32 unk4c;
        FieldDictionaryListWindow* list_window;
        FieldDictionaryTermWindow* term_window;
        u16 term_codes[200];
        FieldMainMenuPartyWindow* party_window;
        FieldMainMenuCommandWindow* command_window;
        FieldMainMenuInfoWindow* info_window;
        FieldCommunicatorNoticeWindow* notice_window;
        FieldListObject* unk1f8;
        u8 unk1fc;
        u8 unk1fd;
        s16 unk1fe;
};

/** Pointer list with vtable D_154BA0 in main data. */
class FieldGaugeList : public FieldCountedList
{
public:
    /** @brief Allocate the head node and initialize the empty list. */
    FieldGaugeList();

    /** @brief Release the list nodes and head node storage. */
    virtual ~FieldGaugeList();
};

/**
 * Main menu party window: a panel per party member, three at a time, to pick who a command is for; vtable D_1547D0 in
 * main data. Partial.
 */
class FieldMainMenuPartyWindow : public FieldMenuWindow
{
public:
    /** @brief Clear the window state. */
    FieldMainMenuPartyWindow();

    virtual ~FieldMainMenuPartyWindow();

    /** @brief Release the listed gauges, reset the list, then run the base handler. */
    virtual void func_slot0c();

    virtual void func_slot5c();

    /** @brief Step the selection up unless a step is already running, scrolling the panels at the top edge. */
    virtual void func_slot68();

    /** @brief Step the selection down unless a step is already running, scrolling the panels at the bottom edge. */
    virtual void func_slot6c();

    /**
     * @brief Confirm the selected character and open the skill, equipment or status menu for them.
     * @return Zero while stepping, three for an empty slot, otherwise one.
     */
    virtual u8 func_slotb0();

    /**
     * @brief Cancel the window, remembering the selection.
     * @return Zero while stepping, otherwise two.
     */
    virtual u8 func_slotb4();

    /**
     * @brief Find the character records and collect the ids of the filled party slots.
     * @return One when both resident record blocks exist; otherwise zero.
     */
    u8 load_characters();

    virtual s32 func_slotf4(u32 slot);

    LibCharacterRecord* records;
    LibCharacterEquipment* record_inputs;
    u8 character_count;
    u8 unkb1[3];
    s32 character_ids[8];
    FieldSteppedGridSelector* stepper;
    float step;
    float row_width;
    s16 selected;
    s16 selected_index;
    s16 command_row;
    s16 skill_menu_argument;
    float velocity;
    u8 stepping;
    u8 unked;
    u16 step_frames;
    ItemCreationClass1746A0* clip;
    FieldMainMenuHelpWindow* help_window;
    s8 scroll_row;
    u8 unkf9[3];
    FieldGaugeList objects;
    s16 unk108;
    u8 unk10a[8];
    u8 unk112[2];
    ItemCreationOptionResourceDisplay* status_icons[24];
    float icon_brightness;
    u8 brightening;
    u8 unk179[7];
};

/** Partial view of the command window's FieldSelectionWidget. */
struct FieldWindowMarker
{
    u8 unk00[0x3C];
    u8 needs_redraw;
    u8 unk3d[0x13];
    LibPoint2 position;
    u8 unk58[0x18];
    float alpha;
    u8 speed_ready;
    u8 arrived;
};

/**
 * Main menu command window: the ten commands with their icons, the selector and the underline; vtable D_1548D0 in main
 * data. Partial.
 */
class FieldMainMenuCommandWindow : public FieldMenuWindow
{
public:
    /**
     * @brief Create the window for a menu controller.
     * @param owner Controller that owns the window.
     */
    FieldMainMenuCommandWindow(FieldMainMenu* owner);

    virtual ~FieldMainMenuCommandWindow();

    /** @brief Run the base handler, then release the listed objects. */
    virtual void func_slot0c();

    virtual void func_slot5c();

    /** @brief Light the selector again when a child window hands the input back. */
    virtual void func_slot64();

    /** @brief Move the selection up. */
    virtual void func_slot68();

    /** @brief Move the selection down. */
    virtual void func_slot6c();

    virtual u8 func_slotb0();

    /**
     * @brief Close the menu.
     * @return Always 2.
     */
    virtual u8 func_slotb4();

    /**
     * @brief Create the panel, the ten rows with their displays, the selector and the row marker.
     * @param slot Resource slot for the text.
     * @return One after creating the displays, or zero when a row allocation fails.
     */
    virtual s32 func_slotf4(u32 slot);

    /**
     * @brief Show or hide every widget list.
     * @param flag Nonzero to show them.
     */
    virtual void func_slotf8(u32 flag);

    /**
     * @brief Highlight the selected row and dim the others, leaving a greyed-out Invention Info row alone.
     * @param selected Selected row index.
     */
    void highlight_row(s32 selected);

    /**
     * @brief Move the selection, jumping over the Invention Info row while it's hidden.
     * @param direction Zero moves up, one moves down.
     */
    void move_selection(u16 direction);

    /**
     * @brief Create the icon for one row, plus the extra icon beside Tactics, Dictionary and Card.
     * @param row Row index.
     * @param x Horizontal position.
     * @param y Row position.
     * @return One after creating the display, or zero when the allocation fails.
     */
    s32 create_row_display(s16 row, float x, float y);

    s8 selected_row;
    s8 shown_row;
    u8 unkaa[2];
    u32 unkac;
    float selected_width;
    u8 unkb4[4];
    FieldOwnedObjectList objects;
    s16 unkc4;
    u8 invention_info_mode;
    u8 unkc7;
    FieldMainMenu* controller;
    FieldDictionaryCategoryWindow* category_window;
    FieldCommunicatorNoticeWindow* notice_window;
    FieldWindowMarker* selector;
    FieldTextUnderlineView* underline;
    u8 unkdc;
};

/**
 * @brief Read the settings' difficulty when the settings block passes its checksum.
 * @param settings System settings.
 * @return The difficulty, or zero when the checksum fails.
 */
static inline u8 checked_difficulty(LibSystemSettings* settings)
{
    if (settings->checksum != lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        return 0;
    }

    return settings->difficulty;
}

#endif
