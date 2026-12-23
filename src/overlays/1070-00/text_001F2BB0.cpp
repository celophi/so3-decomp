#include "include_asm.h"
#include "overlays/1070-00/text_001F2BB0.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/lib/render_channels.h"
#include "main/resident_data.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/lib/heap_probe.h"
#include "vu0.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/script_object.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/look_at_transform.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/save_data.h"
#include "angle.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/menu_windows.h"
#include "types.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_save.h"
#include "overlays/1067-00/field_duration.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/string_label.h"
#include "overlays/1067-00/grid_marker.h"
#include "main/system.h"
#include "main/object.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/text_marker.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/list_indicator_inlines.h"
#include "overlays/lib/message_window_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "main/sound.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/experience_table.h"
#include "overlays/1067-00/hp_mp_gauge.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/1067-00/selection_widgets.h"
#include "overlays/lib/character.h"
#include "overlays/lib/marker.h"
#include "overlays/1067-00/field_object.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/delayed_link_list.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/light_list.h"
#include "main/decode.h"
#include "main/heap.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/camera_commands.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/resource_channel.h"
#include "overlays/lib/message_window.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/quaternion_inlines.h"
#include "main/entry_table.h"
#include "main/utility.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/shape_channel.h"
#include "overlays/1067-00/field_delta.h"
#include "clamp.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/particle_effects.h"

/**
 * @brief Return the field camera.
 * @return The field context's camera.
 */
static inline FieldCamera* field_camera()
{
    return g_field_context_ref->context->camera;
}

extern FieldMenuRuntime* g_menu_runtime;

/** Tactics choice window: Tactics, Replace or Formation; vtable D_1543D0 in main data. Partial. */

class FieldTacticsChoiceWindow : public FieldMenuWindow
{
public:
    /** @brief Create the window with no widgets at the origin. */
    FieldTacticsChoiceWindow()
    {
        grid = 0;
        cursor = 0;
        origin.x = 0.0f;
        origin.y = 0.0f;
    }

    /** @brief Destroy the window. */
    virtual ~FieldTacticsChoiceWindow();

    /**
     * @brief Set the position the window opens from.
     * @param x Horizontal position.
     * @param y Vertical position.
     */
    void set_origin(float x, float y)
    {
        origin.x = x;
        origin.y = y;
    }

    /** @brief While this is the current window, park the cursor once it has arrived. */
    virtual void update();

    /** @brief Move the selection up and highlight the selected choice. */
    virtual void on_up_repeat();

    /** @brief Move the selection down and highlight the selected choice. */
    virtual void on_down_repeat();

    /**
     * @brief Open the tactics menu at the selected page.
     * @return Always 1.
     */
    virtual u8 on_confirm();

    /**
     * @brief Close the window and hand focus back to its parent.
     * @return Always 2.
     */
    virtual u8 on_cancel();

    /**
     * @brief Create the option panel, its three labels, the grid, the cursor and the marker.
     * @param slot Resource slot for the text.
     * @return One after creating the displays, or zero when an allocation fails.
     */
    virtual s32 create_widgets(u32 slot);

    /**
     * @brief Create the three resource displays down the window's left edge.
     * @return One after creating them, or zero when an allocation fails.
     */
    s32 create_resource_displays();

    FieldGridSelector* grid;
    FieldGridSelector* cursor;
    FieldGridUnderline* marker;
    LibPoint2 origin;
};


void func_43ACC0(void* object);

void func_002E63F0(void* first, void* second, s32 value);

void func_001F8420(void* object, s32 value);


extern void* D_001B6620;
extern FieldContextRef* D_001B64B0;

void func_121E80(void* owner, void* object);

void func_001FEC40(FieldFloatTransitions70* object, float target, float duration);

/** Partial callback interface with a method at offset 0x1C. */
class FieldCallbackDispatch1C
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void callback(u32 first, u32 second);
};

#define FIELD_USE_SAVED_FLOAT_TARGET 3.402823466e38f

/** Partial target whose state byte is set before deletion. */
struct FieldDeleteTarget5F4
{
    u8 unk00[0x5F4];
    u8 state;
};

/** Partial owner containing the target pointer at offset four. */
struct FieldDeleteOwner04
{
    u32 unk00;
    FieldDeleteTarget5F4* target;
};

/** Partial transition state showing the observed cached source/destination pairs. */
struct FieldFloatTransitionCopyState
{
    u8 unk00[0x94];
    float source94;
    u8 unk98[4];
    float destination9c;
    u8 unka0[0x10];
    float sourceB0;
    u8 unkb4[4];
    float destinationB8;
    u8 unkbc[0xC];
    float sourceC8;
    u8 unkcc[4];
    float destinationD0;
    u8 unkd4[0x1C];
    unsigned __int128 sourceF0;
    unsigned __int128 destination100;
    u8 unk110[0x20];
    unsigned __int128 source130;
    unsigned __int128 destination140;
};

/** Minimal observed prefix containing the accessed value. */
struct FieldUnsignedByteRead3C
{
    u8 unk00[0x3C];
    u8 unk3C;
};

/** Minimal observed prefix containing the accessed value. */
struct FieldWordRead38
{
    u8 unk00[0x38];
    u32 unk38;
};

/** Minimal target prefix containing the written byte and word. */
struct FieldWordTarget74
{
    u8 unk00[0x40];
    u8 unk40;
    u8 unk41[0x33];
    u32 unk74;
};

/** Minimal receiver prefix containing the optional writable target. */
struct FieldNullableWordOwnerD4
{
    u8 unk00[0xD4];
    FieldWordTarget74* unkD4;
};

/** Partial receiver containing the two float inputs at offsets 0x1C and 0x20. */
struct FieldFloatPair1C
{
    u8 unk00[0x1C];
    float first;
    float second;
};

/**
 * @brief Hide this window, restore its parent and queue this window for removal.
 * @return Always 2.
 */
u8 FieldTacticsChoiceWindow::on_cancel()
{
    FieldMenuWindow::set_lists_visible(0, WINDOW_LIST_ALL);
    static_cast<FieldMenuWindow*>(get_parent_window())->on_focus_returned();
    FieldMenuController* windows = g_menu_runtime->manager->controller;
    windows->set_focus_window(get_parent_window());
    field_queue_window_removal(g_menu_runtime->manager, this);
    return 2;
}

/** Pages of the tactics menu, passed as its argument. */
enum FieldTacticsPage
{
    TACTICS_PAGE_TACTICS = 0x1,
    TACTICS_PAGE_REPLACE = 0x2,
    TACTICS_PAGE_FORMATION = 0x4
};


/**
 * @brief Open the tactics menu at the selected page: Tactics, Replace or Formation.
 * @return Always 1.
 */
u8 FieldTacticsChoiceWindow::on_confirm()
{
    s16 flags = 0;

    switch (grid->selected)
    {
    case 0:
        flags = TACTICS_PAGE_TACTICS;
        break;
    case 1:
        flags = TACTICS_PAGE_REPLACE;
        break;
    case 2:
        flags = TACTICS_PAGE_FORMATION;
        break;
    }

    set_state(FIELD_MENU_TACTICS, flags);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F2CE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F2EB0);

FieldTacticsChoiceWindow::~FieldTacticsChoiceWindow()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F3410);


/**
 * Card choice window: Save or Load, with Save greyed out where the game can't be saved; vtable D_1544D0 in main data.
 * Partial.
 */
class FieldCardChoiceWindow : public FieldMenuWindow
{
public:
    /** @brief Create the window with nothing selected, no widgets, at the origin. */
    FieldCardChoiceWindow()
    {
        selected = -1;
        origin.x = 0.0f;
        origin.y = 0.0f;
        grid = 0;
        cursor = 0;
        marker = 0;
        selected_width = 0.0f;
    }

    /** @brief Destroy the window. */
    virtual ~FieldCardChoiceWindow();

    /**
     * @brief Set the position the window opens from.
     * @param x Horizontal position.
     * @param y Vertical position.
     */
    void set_origin(float x, float y)
    {
        origin.x = x;
        origin.y = y;
    }

    /** @brief While this is the current window, settle the cursor and follow the grid selection. */
    virtual void update();

    /** @brief Move the selection up, unless saving isn't allowed and Load is the only choice. */
    virtual void on_up_repeat();

    /** @brief Move the selection down, unless saving isn't allowed and Load is the only choice. */
    virtual void on_down_repeat();

    /**
     * @brief Confirm the selected choice unless the system is marked as tampered.
     * @return One.
     */
    virtual u8 on_confirm();

    /**
     * @brief Hide this window, restore its parent and queue this window for removal.
     * @return Two.
     */
    virtual u8 on_cancel();

    /**
     * @brief Tint every choice and remember the selected choice's width.
     * @param selected Selected choice index.
     */
    void update_choices(s32 selected);

    /**
     * @brief Create the four resource displays of the choice window.
     * @return One after creating them, or zero when an allocation fails.
     */
    s32 create_resource_displays();

    /**
     * @brief Create the choice panel, its two labels, the marker, the grid and the cursor.
     * @param slot Resource slot for the text.
     * @return One after creating the displays, or zero when an allocation fails.
     */
    virtual s32 create_widgets(u32 slot);

    FieldGridSelector* grid;
    FieldGridSelector* cursor;
    s16 selected;
    u8 unkb2[2];
    LibPoint2 origin;
    float selected_width;
    FieldGridUnderline* marker;
};


/** @brief While this is the current window, settle the cursor and follow the grid selection. */
void FieldCardChoiceWindow::update()
{
    if (g_menu_runtime->manager->controller->get_focus_window() != this)
    {
        return;
    }

    bool moving = cursor->is_moving();

    if (!moving)
    {
        cursor->draws_enabled = 0;
        LibSelectionCursor* current = cursor;
        current->position.x = CURSOR_PARK_POSITION;
        current->position.y = CURSOR_PARK_POSITION;
        current->arrived = 1;
        current->geometry_dirty = 1;
    }

    s32 index = grid->selected;
    update_choices(index);
    marker->move_grid_underline(index, selected_width);
}

/** @brief Move the selection down, unless saving isn't allowed and Load is the only choice. */
void FieldCardChoiceWindow::on_down_repeat()
{
    if (!g_menu_runtime->manager->can_save)
    {
        return;
    }

    if (static_cast<s16>(grid->process_direction(1)) == 1)
    {
        return;
    }
}

/** @brief Move the selection up, unless saving isn't allowed and Load is the only choice. */
void FieldCardChoiceWindow::on_up_repeat()
{
    if (!g_menu_runtime->manager->can_save)
    {
        return;
    }

    if (static_cast<s16>(grid->process_direction(0)) == 1)
    {
        return;
    }
}

/**
 * @brief Hide this window, restore its parent and queue this window for removal.
 * @return Two.
 */
u8 FieldCardChoiceWindow::on_cancel()
{
    FieldMenuWindow::set_lists_visible(0, WINDOW_LIST_ALL);
    static_cast<FieldMenuWindow*>(get_parent_window())->on_focus_returned();
    FieldMenuController* windows = g_menu_runtime->manager->controller;
    windows->set_focus_window(get_parent_window());
    field_queue_window_removal(g_menu_runtime->manager, this);
    return 2;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F3710);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F3770);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F3970);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F3DD0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", scroll__23FieldMainMenuHelpWindowFf);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F3FB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F40B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F4130);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", __dt__23FieldMainMenuHelpWindowFv);

/**
 * Main menu header: the title, the help line for the selected command, which holds then scrolls left and wraps, and the
 * party list's scroll bar; vtable D_1545D0 in main data. Partial.
 */
class FieldMainMenuHelpWindow : public FieldMenuWindow
{
public:
    /** @brief Clear the ticker state. */
    FieldMainMenuHelpWindow();

    /** @brief Destroy the window. */
    virtual ~FieldMainMenuHelpWindow();

    /** @brief Hold the text at its start position, then scroll it left and wrap it around. */
    virtual void update();

    /**
     * @brief Show a ticker message and restart scrolling.
     * @param text_key Message key; keys outside the main menu's help and command keys are ignored.
     */
    virtual void show_help(s32 text_key);

    /**
     * @brief Create the title, the help line, the clipped scrolling text and the list indicator.
     * @param slot Resource slot for the text.
     * @return One after creating the displays, or zero when an allocation fails.
     */
    virtual s32 create_widgets(u32 slot);

    /**
     * @brief Move the list indicator by one step, clamped to 0..100, and swap the labels at the ends.
     * @param direction Positive to step back, otherwise to step forward.
     */
    void scroll(float direction);

    LibTextWidget* text;
    s32 width;
    u8 unkb0;
    s16 timer;
    u8 scrolling;
    LibListIndicator* scroll_bar;
    LibTextWidget* upper_label;
    LibTextWidget* lower_label;
    float step;
    float position;
    u32 unkcc;
    u8 party_focused;
    float title_width;
    float start_x;
    float left;
    float span;
};


/** @brief Clear the header state. */
FieldMainMenuHelpWindow::FieldMainMenuHelpWindow()
{
    text = 0;
    width = 1;
    unkb0 = 0;
    scrolling = 0;
    timer = 0;
    scroll_bar = 0;
    step = 0;
    position = 0;
    unkcc = 0;
    upper_label = 0;
    lower_label = 0;
    party_focused = 0;
    title_width = 0.0f;
    start_x = 0.0f;
    left = 0.0f;
    span = 0.0f;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F4860);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F4BC0);

/** Main menu info strip: play time, fol and encounter count; vtable D_1546D0 in main data. Partial. */
class FieldMainMenuInfoWindow : public FieldMenuWindow
{
public:
    /** @brief Create the status window. */
    FieldMainMenuInfoWindow()
    {
        blink = 0;
        last_second = 0;
        duration = 0;
    }

    /** @brief Destroy the window and its duration. */
    virtual ~FieldMainMenuInfoWindow();

    /** @brief Refresh the numbers and blink the clock separators once a second. */
    virtual void update();

    /**
     * @brief Create the panel, the labels and icons, the play time digits, the fol and the encounter count.
     * @param slot Resource slot for the text.
     * @return One after creating the displays, or zero when an allocation fails.
     */
    virtual s32 create_widgets(u32 slot);

    /**
     * @brief Read the encounter count, from the sealed record when the settings flag and difficulty select it.
     * @return The decoded count, capped at 99999 when read from the sealed record; zero when a checksum fails.
     */
    s32 encounter_count();

    u8 blink;
    s32 last_second;
    FieldDuration* duration;
};


FieldMainMenuInfoWindow::~FieldMainMenuInfoWindow()
{
    if (duration)
    {
        delete duration;
        duration = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", on_cancel__24FieldMainMenuPartyWindowFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F57A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F5890);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F5920);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F59B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F5CD0);

/**
 * @brief Find the character records and collect the ids of the filled party slots.
 * @return One when both resident record blocks exist; otherwise zero.
 */
u8 FieldMainMenuPartyWindow::load_characters()
{
    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    records = reinterpret_cast<LibCharacterRecord*>(resident_find_entry(table, LIB_ENTRY_RECORD_OUTPUTS));
    record_inputs = reinterpret_cast<LibCharacterEquipment*>(resident_find_entry(table, LIB_ENTRY_RECORD_INPUTS));

    if (!records || !record_inputs)
    {
        return 0;
    }

    for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++)
    {
        s32 id = records[i].character_id;

        if (id != 0)
        {
            character_ids[i] = id;
            character_count++;
        }
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", destroy_window__24FieldMainMenuPartyWindowFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F7680);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F76F0);

void func_001F77D0(const void* object)
{
    const FieldNullableWordOwnerD4* state = (const FieldNullableWordOwnerD4*)object;
    FieldWordTarget74* target = state->unkD4;

    if (target)
    {
        target->unk74 = 0x43000000;
        target->unk40 = 1;
    }
}

/** How the command window offers the Invention Info row. */
enum FieldInventionInfoMode
{
    INVENTION_INFO_HIDDEN,
    INVENTION_INFO_AVAILABLE,
    INVENTION_INFO_NO_SIGNAL,
    INVENTION_INFO_DISABLED
};

/** Rows of the main menu's command window. */
enum FieldMainMenuRow
{
    MAIN_MENU_SYMBOLOGY,
    MAIN_MENU_SKILLS,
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

/** Text tints the menu windows use, packed as 0xBBGGRR with 0x80 for full intensity. */
enum FieldMenuTint
{
    MENU_TINT_NORMAL = 0x808080,
    MENU_TINT_HIGHLIGHT = 0x288080,
    MENU_TINT_DISABLED = 0x505050,
    MENU_TINT_GREEN = 0x508050,
    MENU_TINT_RED = 0x505080,
    MENU_TINT_LABEL = 0x806080
};

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", highlight_row__26FieldMainMenuCommandWindowFi);

/**
 * @brief Call the receiver's callback with 0xFF and 0x80, then return two.
 * @param object Receiver with the callback dispatch table at offset zero.
 * @return Two after the callback.
 */
s32 func_001F7980(void* object)
{
    ((FieldCallbackDispatch1C*)object)->callback(0xFF, 0x80);
    return 2;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F79B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F7EB0);

void func_001F83C0(void* first, void* second)
{
    func_002E63F0(first, second, 0x7F);
}

void func_001F83E0(void* object)
{
    func_001F8420(object, 1);
}

void func_001F8400(void* object)
{
    func_001F8420(object, 0);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", move_selection__26FieldMainMenuCommandWindowFUs);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F8540);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F8AC0);

/** @brief Run the base handler, then release the listed objects. */
void FieldMainMenuCommandWindow::destroy_window()
{
    FieldMenuWindow::destroy_window();
    FieldListObject* item = 0;

    while (take_owned_object(&objects, &item))
    {
        item->release();
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", __dt__26FieldMainMenuCommandWindowFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F8F90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F9080);

/** Main menu backdrop: a full-screen image and a three-piece strip along the top; vtable D_1549D0 in main data. */
class FieldMainMenuBackdropWindow : public FieldMenuWindow
{
public:
    /** @brief Create the banner window. */
    FieldMainMenuBackdropWindow()
    {
        displays[0] = 0;
        displays[1] = 0;
        displays[2] = 0;
        banner = 0;
        unkb8 = 0;
    }

    /** @brief Destroy the window. */
    virtual ~FieldMainMenuBackdropWindow();

    /**
     * @brief Create the banner, scaled for the screen shape, and the three resource displays under it.
     * @param slot Resource slot for the window.
     * @return Always one.
     */
    virtual s32 create_widgets(u32 slot);

    FieldImageResourceWidget* displays[3];
    FieldImageResourceWidget* banner;
    u32 unkb8;
};


FieldMainMenuBackdropWindow::~FieldMainMenuBackdropWindow()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F94F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F9AA0);

/**
 * @brief Apply a queued command selection and a queued character refresh, then create the shared cursor.
 * @return One on success, or zero when an allocation or the cursor fails.
 */
u8 FieldMainMenu::setup()
{
    FieldMenuManager* manager = g_menu_runtime->manager;
    u16 queued = manager->argument;
    s32 selection = (queued >> 8) & 0xFF;

    if (selection)
    {
        manager->selected_command = selection;
        g_menu_runtime->manager->argument = queued & 0xFF;
    }

    if (g_menu_runtime->owner->refresh_characters)
    {
        g_field_context_ref->context->script->refresh_field_character_state();
        g_menu_runtime->owner->refresh_characters = 0;
    }

    return FieldMenuController::setup();
}

/**
 * @brief Release the extra object and the resource slot, detach and release the controller, then run the base handler.
 */
void FieldMainMenu::destroy_menu()
{
    if (unk1f8 != 0)
    {
        unk1f8->release();
    }

    if (resource_slot != 0)
    {
        lib_release_resource_slot(g_field_runtime, resource_slot);
    }

    FieldMenuController& receiver = *this;
    lib_object_detach_owner(&receiver);
    release();
    FieldMenuController::destroy_menu();
}

/** @brief Submit the receiver to the resident object queue. */
void FieldMainMenu::release()
{
    FieldMenuController* entry = this;
    resident_enqueue_object(g_resident_release_queues, entry);
}

/** @brief Destroy the controller and its bases. */
FieldMainMenu::~FieldMainMenu()
{
}

/** @brief Clear the windows, the resource slot and the term codes. */
FieldMainMenu::FieldMainMenu()
{
    resource_slot = 0;
    windows_ready_flag = 0;
    party_window = 0;
    command_window = 0;
    info_window = 0;
    unk40 = 0;
    unk1f8 = 0;
    unk1fe = 0;
    unk1fc = 0;
    unk44 = 0;
    unk4c = 0;
    category_window = 0;
    list_window = 0;
    term_window = 0;

    for (s32 i = 0; i < 200; i++)
    {
        term_codes[i] = 0;
    }
}

void func_001F9E40(void* object)
{
}

void func_001F9E50(void* object)
{
}

void func_001F9E60(void* object)
{
}

void func_001F9E70(void* object)
{
}

void func_001F9E80(void* object)
{
}

void func_001F9E90(void* object)
{
}

void func_001F9EA0(void* object)
{
}

void func_001F9EB0(void* object)
{
}

s32 func_001F9EC0(void* object)
{
    return 0;
}

s32 func_001F9ED0(void* object)
{
    return 0;
}

u32 func_001F9EE0(const void* object)
{
    const FieldUnsignedByteRead3C* state = (const FieldUnsignedByteRead3C*)object;

    return state->unk3C;
}

u32 func_001F9EF0(const void* object)
{
    const FieldWordRead38* state = (const FieldWordRead38*)object;

    return state->unk38;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F9F00);

FieldGaugeList::~FieldGaugeList()
{
    clear_gauges(this);

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FA020);

/**
 * @brief Delete every node after the head node and reset the count.
 * @param object List to clear.
 */
void clear_gauges(void* object)
{
    FieldCountedList* list = (FieldCountedList*)object;
    FieldListNode* node = list->head->next;

    if (node == 0)
    {
        return;
    }

    while (node != 0)
    {
        FieldListNode* next = node->next;
        delete node;
        node = next;
    }

    list->head->next = 0;
    list->count = 0;
}

/**
 * @brief Remove the first object from a list.
 * @param object List to take from.
 * @param item Receives the removed object.
 * @return One when an object was removed, otherwise zero.
 */
s32 take_gauge(void* object, FieldListObject** item)
{
    FieldCountedList* list = (FieldCountedList*)object;
    FieldListNode* node = list->head->next;

    if (node != 0)
    {
        *item = (FieldListObject*)node->value;
    }
    else
    {
        return 0;
    }

    list->head->next = node->next;
    delete node;
    list->count--;
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FA1D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FA270);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FA2F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FA370);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FA3E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FA4A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FA560);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FA620);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FA6E0);

FieldIndexedListNode* func_001FA7A0(const FieldIndexedList* list, s32 index)
{
    FieldIndexedListNode* node = list->head->next;

    for (s32 i = 0; i < index; i++)
    {
        if (node == 0)
        {
            return 0;
        }

        node = node->next;
    }

    return node;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FA7E0);

FieldIndexedListNode* func_001FA8A0(const FieldIndexedList* list, s32 index)
{
    FieldIndexedListNode* node = list->head->next;

    for (s32 i = 0; i < index; i++)
    {
        if (node == 0)
        {
            return 0;
        }

        node = node->next;
    }

    return node;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FA8E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FA9A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FAAE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FAAF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FAB00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FAB10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FAB20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FAB30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FAB40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FAB50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FAB60);

void func_001FAC00(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FAC30);

FieldVector1FAD90::FieldVector1FAD90()
{
}

/**
 * @brief Initialize the shared float transition from the receiver's pair.
 * @param object Receiver containing the target and duration floats.
 * @return One after initializing the transition.
 */
s32 func_001FADA0(const FieldFloatPair1C* object)
{
    func_001FE6D0(
        (FieldFloatTransitions70*)((u8*)D_001B64B0->context->unk14 + 0x30),
        object->first,
        object->second);
    return 1;
}

/**
 * @brief Initialize a shared float transition from the receiver's reversed pair.
 * @param object Receiver containing duration and target floats.
 * @return One after initializing the transition.
 */
s32 func_001FADE0(const FieldFloatPair1C* object)
{
    func_001FEBE0(
        (FieldFloatTransitions70*)((u8*)D_001B64B0->context->unk14 + 0x30),
        object->second,
        object->first);
    return 1;
}

/**
 * @brief Ease the camera offset to a new length at its current elevation angle: the ground distance and the height
 * get the length's cosine and sine parts. Puts the camera back in its default mode.
 * @return Always one.
 */
s32 FieldSetOffsetLengthCommand::execute()
{
    FieldCamera* camera = g_field_context_ref->context->camera;
    FieldCameraMotion* motion = &camera->motion;
    float angle = atan2f(motion->offset.y, motion->offset.z);
    float distance = length * lib_cosine(angle);
    float height = length * lib_sine_degree9(angle);
    motion->set_distance_target(distance, duration);
    static_cast<FieldTransformMotion*>(motion)->set_height_target(height, duration);
    camera->mode = 0;
    return 1;
}

/**
 * @brief Wait until the list's motion has finished moving.
 * @return Zero while it is busy (checking again next frame), otherwise one.
 */
s32 FieldWaitMotionCommand::execute()
{
    if (static_cast<FieldMotionCommandList*>(owner)->motion->is_busy())
    {
        static_cast<FieldMotionCommandList*>(owner)->delay = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Ease the camera's ground distance to the target and put the camera back in its default mode.
 * @return Always one.
 */
s32 FieldSetDistanceCommand::execute()
{
    FieldCamera* camera = field_camera();
    camera->motion.set_distance_target(distance, duration);
    camera->mode = 0;
    return 1;
}

/**
 * @brief Ease the list motion's height to the target and put the camera back in its default mode.
 * @return Always one.
 */
s32 FieldSetHeightCommand::execute()
{
    static_cast<FieldMotionCommandList*>(owner)->motion->set_height_target(height, duration);
    field_camera()->mode = 0;
    return 1;
}

void func_001FAFC0(void* object)
{
}

/**
 * @brief Initialize the shared float transition through the alternate helper.
 * @param object Receiver containing duration and target floats.
 * @return One after initializing the transition.
 */
s32 func_001FAFD0(const FieldFloatPair1C* object)
{
    func_001FEC40(
        (FieldFloatTransitions70*)((u8*)D_001B64B0->context->unk14 + 0x30),
        object->second,
        object->first);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FB010);

/**
 * @brief Wait for an event, then hold the list for the stored number of frames.
 * @return One once an event runs, otherwise zero.
 */
s32 FieldEventDelayCommand::execute()
{
    if (!g_field_context_ref->context->script->event_active)
    {
        return 0;
    }

    static_cast<FieldMotionCommandList*>(owner)->delay = (float)delay_frames;
    return 1;
}

/**
 * @brief Wait for an event, then start the list motion along its track.
 * @return One once an event runs, otherwise zero.
 */
s32 FieldStartMotionTrackCommand::execute()
{
    if (!g_field_context_ref->context->script->event_active)
    {
        return 0;
    }

    static_cast<FieldMotionCommandList*>(owner)->motion->start_interpolation();
    return 1;
}

/**
 * @brief Append a keyed node holding three vectors to the track, taking the vectors by reference.
 * @param track Track to append to.
 * @param first First vector.
 * @param second Second vector.
 * @param third Third vector.
 * @param key Node key.
 */
static inline void append_track_key(FieldMotionTrack* track, const FieldVec4A& first, const FieldVec4A& second,
                                    const FieldVec4A& third, float key)
{
    track->append(&first, &second, &third, key);
}


/**
 * Script record of one camera track key: its whole-number key and the three points FieldSetMotionTrackCommand appends
 * under it.
 */
struct FieldCameraTrackKeyRecord
{
    u32 key;
    float first[3];
    float second[3];
    float third[3];
};


/**
 * @brief Rebuild the owner's track from the retained records, then apply the second buffer.
 * @return One when complete, zero while the field holds its messages back or the owner has no track.
 */
s32 FieldSetMotionTrackCommand::execute()
{
    FieldCameraTrackKeyRecord* record;
    s32 i;

    if (!g_field_context_ref->context->script->event_active)
    {
        return 0;
    }

    field_camera()->mode = 1;
    FieldCameraMotionTrack* track = static_cast<FieldMotionCommandList*>(owner)->motion->track;
    track->clear();

    if (track)
    {
        record = static_cast<FieldCameraTrackKeyRecord*>(records);

        for (i = 0; i < record_count; i++)
        {
            float key = record->key;
            FieldVec4A first;
            first = FieldVec4A(record->first[0], record->first[1], record->first[2], 1.0f);
            FieldVec4A second;
            second = FieldVec4A(record->second[0], record->second[1], record->second[2], 1.0f);
            FieldVec4A third;
            third = FieldVec4A(record->third[0], record->third[1], record->third[2], 1.0f);
            append_track_key(track, first, second, third, key);
            record++;
        }

        if (timing_pairs)
        {
            track->set_timing(timing_pairs, timing_pair_count, timing_first, timing_second);
        }

        return 1;
    }

    static_cast<FieldMotionCommandList*>(owner)->delay = 1.0f;
    return 0;
}

/**
 * @brief Apply the retained motion vector when resident state is ready.
 * @return Always one.
 */
s32 FieldSetTargetPositionCommand::execute()
{
    if (!g_field_context_ref->context->script->event_active)
    {
        return 1;
    }

    FieldCamera* camera = field_camera();
    camera->mode = 1;
    FieldTransformMotion* motion = static_cast<FieldMotionCommandList*>(owner)->motion;
    motion->target_position = position;

    if (motion->kind == 1)
    {
        motion->motion_flags &= ~CAMERA_FOLLOWING_TARGET;
    }

    if (!(options & 1))
    {
        motion->current_position = position;
        resident_sound_set_listener(g_sound, camera->active_camera, 75.0f, 1000.0f);
        camera->view_dirty = 1;
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FB3E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FB470);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FB510);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FB5B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FB650);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FB6F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FB790);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FB830);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FB8D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FB970);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FBA10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FBAB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FBB90);

/** @brief Destroy the printer: free the font image unless it is shared, and the packet. */
LibScreenText::~LibScreenText()
{
    if (!shared_font)
    {
        delete font_image;
    }

    delete packet;
}

/** @brief Free the packet storage unless it is borrowed. */
LibPacketBuffer::~LibPacketBuffer()
{
    if (!unk14)
    {
        delete unk04;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FBD30);

void func_001FBDC0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

s32 func_001FBDF0(void* object)
{
    return 14;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FBE00);

/** Bit of the fast-forward request's flags. */
enum
{
    FAST_FORWARD_AT_60_FPS = 0x1
};

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", update__27FieldLinkFastForwardRequestFv);

/** Request that reloads its owner object once the field allows it, with vtable D_150F70 in main data. */
class FieldReloadRequest : public FieldListObject
{
public:
    /** @brief Destroy the request. */
    virtual ~FieldReloadRequest();

    /**
     * @brief Report this request's list kind.
     * @return Fourteen.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the request and queue it for release. */
    virtual void release();

    /** @brief Reload the owner when it is still listed and the field allows it, then release the request. */
    virtual void update();

    FieldObject* target;
};


INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", update__18FieldReloadRequestFv);

void func_001FC8E0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

/**
 * @brief Set the default draw bucket of every shadow model in the object's scene.
 * @param bucket Draw bucket.
 */
void FieldObject::set_shadow_draw_bucket(u8 bucket)
{
    for (LibTransformOwner* entry =
             static_cast<LibTransformOwner*>(lib_find_renderable_entry(scene, 0));
         entry != 0;
         entry = static_cast<LibTransformOwner*>(
             lib_find_next_renderable_entry(scene, entry)))
    {
        if (entry->type_id == LIB_SHADOW_MODEL_TYPE)
        {
            static_cast<LibShadowModel*>(entry)->default_draw_bucket = bucket;
        }
    }
}

/**
 * @brief Set whether the object's shadow models also write their shadow into frame alpha, and rebuild them.
 * @param enabled Whether the shadows write frame alpha.
 */
void FieldObject::set_shadow_alpha_write(u8 enabled)
{
    if (scene == 0)
    {
        return;
    }

    for (LibTransformOwner* entry =
             static_cast<LibTransformOwner*>(lib_find_renderable_entry(scene, 0));
         entry != 0;
         entry = static_cast<LibTransformOwner*>(
             lib_find_next_renderable_entry(scene, entry)))
    {
        if (entry->type_id == LIB_SHADOW_MODEL_TYPE)
        {
            LibShadowModel* model = static_cast<LibShadowModel*>(entry);
            model->writes_shadow_alpha = enabled;

            model->invalidate();
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FCA80);

/**
 * @brief Set the light mask of every renderable entry of the object.
 * @param value Light mask.
 */
void FieldObject::set_light_mask(u32 value)
{
    if (scene == 0)
    {
        return;
    }

    for (LibColorModel* entry =
             static_cast<LibColorModel*>(lib_find_renderable_entry(scene, 0));
         entry != 0;
         entry = static_cast<LibColorModel*>(
             lib_find_next_renderable_entry(scene, entry)))
    {
        entry->light_mask = value;
    }
}

/**
 * @brief Set the start delay of the object's link lists and collision shapes, recording in physics_frozen whether it
 * is negative, which stops them for good.
 * @param object FieldObject with the scene.
 * @param delay Ticks before the physics starts, or negative to keep it stopped.
 */
void set_physics_delay(void* object, float delay)
{
    FieldObject* owner = static_cast<FieldObject*>(object);
    LibEntryManager* manager = owner->scene;

    if (!manager)
    {
        return;
    }

    if (delay < 0.0f)
    {
        owner->physics_frozen = 1;
    }
    else
    {
        owner->physics_frozen = 0;
    }

    s32 count = manager->header->count;

    for (s32 i = 0; i < count; i++)
    {
        switch (manager->entries[i].metadata->kind)
        {
        case LIB_SCENE_ENTRY_LINK_LIST:
            static_cast<FieldDelayedLinkList*>(manager->entries[i].handle)->delay = delay;
            break;
        case LIB_SCENE_ENTRY_CAPSULE:
            static_cast<FieldDelayedCapsule*>(manager->entries[i].handle)->delay = delay;
            break;
        case LIB_SCENE_ENTRY_SPHERE:
            static_cast<FieldDelayedSphere*>(manager->entries[i].handle)->delay = delay;
            break;
        case LIB_SCENE_ENTRY_PLANE:
            static_cast<FieldDelayedPlane*>(manager->entries[i].handle)->delay = delay;
            break;
        case LIB_SCENE_ENTRY_BOX:
            static_cast<FieldDelayedBox*>(manager->entries[i].handle)->delay = delay;
            break;
        }
    }
}

/** @brief Re-apply the stored is_hidden and models_hidden settings to a loaded scene. */
void FieldObject::restore_visibility()
{
    if (scene && type_flags != FIELD_TYPE_MAP_OBJECT)
    {
        if (!is_hidden)
        {
            set_visible(1, 0);
        }

        if (models_hidden)
        {
            set_models_visible(0);
        }
    }
}

/**
 * @brief Store !enable in models_hidden, then show or hide the scene's kind-1 shadow models and shadow model copies.
 * @param enable Nonzero to show.
 */
void FieldObject::set_models_visible(u8 enable)
{
    models_hidden = !enable;

    if (scene)
    {
        s32 count = scene->header->count;

        for (s32 i = 0; i < count; i++)
        {
            LibManagedEntry* entries = scene->entries;

            if (entries[i].metadata->kind == 1)
            {
                LibTransformOwner* object = static_cast<LibTransformOwner*>(entries[i].handle);

                if (object->type_id == LIB_SHADOW_MODEL_COPY_TYPE || object->type_id == LIB_SHADOW_MODEL_TYPE)
                {
                    if (!enable)
                    {
                        object->draw_flags |= LIB_DRAW_HIDDEN;
                    }
                    else
                    {
                        object->draw_flags &= ~LIB_DRAW_HIDDEN;
                    }
                }
            }
        }
    }
}

/**
 * @brief Show or hide the scene and, when showing, re-apply models_hidden; optionally store the setting.
 * @param enable Nonzero to show.
 * @param update Nonzero to store !enable in is_hidden.
 */
void FieldObject::set_visible(u8 enable, s32 update)
{
    if (scene)
    {
        lib_scene_set_hidden(scene, !enable);

        if (enable)
        {
            set_models_visible(!models_hidden);
        }
    }

    if (update)
    {
        is_hidden = !enable;
    }
}

/**
 * @brief Test whether the object is loaded and its activation delay has run out.
 * @return True when the object has a scene, isn't unloaded and its activation delay isn't positive.
 */
bool FieldObject::is_active()
{
    if (scene == 0)
    {
        return false;
    }

    if (is_unloaded)
    {
        return false;
    }

    return !(activation_delay > 0.0f);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FCF10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FD1C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FD390);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FD640);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FD930);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FD9E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FDA90);

/**
 * @brief Push the object's position, rotation and scale to its bound transform.
 */
void FieldObject::push_transform()
{
    if (transform)
    {
        transform->set_orientation(
            reinterpret_cast<const LibVector4*>(&rotation));
        position.w = 1.0f;
        transform->set_translation_vector(
            reinterpret_cast<const LibVector4*>(&position));

        if (transform_locked)
        {
            transform->set_scale_vector(
                reinterpret_cast<const LibVector4*>(&scale));
        }
        else if (scale_changed && scene)
        {
            if (scale.x == 1.0f && scale.y == 1.0f && scale.z == 1.0f)
            {
                scale_changed = 0;
            }

            s32 count = scene->header->count;

            for (s32 i = 0; i < count; i++)
            {
                LibManagedEntry* entries = scene->entries;

                if (entries[i].metadata->kind == 1)
                {
                    LibTransformOwner* entry = static_cast<LibTransformOwner*>(entries[i].handle);

                    if (entry)
                    {
                        entry->set_scale_vector(reinterpret_cast<const LibVector4*>(&scale));
                    }
                }
            }
        }
    }
}

/**
 * @brief Load the object again, from its copy source when it is a copy or from its resource key otherwise, then
 *        re-apply the stored blend mode and visibility settings.
 * @return One on success, zero when the source is not ready or loading fails.
 */
s32 FieldObject::reload()
{
    if (is_copy)
    {
        if (!(copy_source->activation_delay <= 0.0f))
        {
            return 0;
        }

        if (!copy_from(copy_source))
        {
            return 0;
        }
    }
    else if (!load_resource(resource_key))
    {
        return 0;
    }

    apply_blend_mode((void*)blend_mode);

    if (is_hidden)
    {
        set_visible(0, 0);
    }

    if (models_hidden)
    {
        set_models_visible(0);
    }

    if (physics_frozen)
    {
        set_physics_delay(this, -1.0f);
    }

    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FDE00);

/** @brief Destroy the scene, then the list object. */
FieldObject::~FieldObject()
{
    if (scene)
    {
        scene->destroy();
        scene = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FE050);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FE240);

s32 func_001FE2D0(void* object)
{
    return 5;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FE2E0);

s32 func_001FE370(void* object)
{
    return 14;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FE380);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FE430);

/**
 * @brief Delete the motion's zoom curve and clear its ready flag.
 */
void FieldCameraMotion::delete_zoom_curve()
{
    delete zoom_curve;
    zoom_curve = 0;
    zoom_curve_ready = 0;
}

void func_001FE6D0(FieldFloatTransitions70* object, float target, float duration)
{
    object->unke0 = object->owner->unk544;
    object->unke4 = target;
    object->unke8 = duration;

    if (duration > 0.0f)
    {
        object->unkec = (object->unke4 - object->unke0) / object->unke8;
    }
    else
    {
        object->unkec = object->unke4 - object->unke0;
    }

    object->unk70 |= 0x200;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FE740);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FE810);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FE900);

void func_001FEA80(void* receiver)
{
    FieldFloatTransitionCopyState* object = (FieldFloatTransitionCopyState*)receiver;
    object->destinationB8 = object->sourceB0;
    object->destination9c = object->source94;
    object->destinationD0 = object->sourceC8;
    object->destination100 = object->sourceF0;
    object->destination140 = object->source130;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FEAB0);

void func_001FEB00(FieldFloatTransitions70* object, float target, float duration)
{
    if (target == FIELD_USE_SAVED_FLOAT_TARGET)
    {
        target = object->unk108;
    }

    object->unk114 = target - object->unkf8;

    if (duration)
    {
        object->unk114 /= duration;
    }

    object->unk118 = target;
    object->unk110 = duration;
    object->unk70 |= 0x8;
}

void func_001FEB70(FieldFloatTransitions70* object, float target, float duration)
{
    if (target == FIELD_USE_SAVED_FLOAT_TARGET)
    {
        target = object->unk104;
    }

    object->unk78 = target - object->unkf4;

    if (duration)
    {
        object->unk78 /= duration;
    }

    object->unk7c = target;
    object->unk74 = duration;
    object->unk70 |= 0x4;
}

void func_001FEBE0(FieldFloatTransitions70* object, float target, float duration)
{
    if (duration)
    {
        object->unkbc = duration;
        object->unkc4 = target;
        object->unkc0 = (target - object->unkb0) / duration;
        object->unk70 |= 0x20;
    }
    else
    {
        object->unkb0 = target;
        object->unkb4 = target;
        object->unk70 &= ~0x20;
    }
}

/**
 * @brief Wrap an angle into [-pi, pi] by at most one turn.
 * @param angle Angle to wrap in place.
 */
static inline void wrap_half_turn(float& angle)
{
    if (angle > PI)
    {
        angle -= TWO_PI;
    }

    if (angle < -PI)
    {
        angle += TWO_PI;
    }
}

/**
 * @brief Turn the camera's roll towards a target by the shorter way: at once with no duration, otherwise over it.
 * @param target Angle to reach.
 * @param duration Time the turn takes; zero applies it at once.
 */
void FieldCameraMotion::set_roll_target(float target, float duration)
{
    roll_time = duration;
    wrap_half_turn(roll);
    wrap_half_turn(roll_goal);
    float delta = target - roll;
    wrap_half_turn(delta);

    if (delta == 0.0f)
    {
        return;
    }

    if (duration == 0.0f)
    {
        roll = roll_goal = delta + roll;
        return;
    }

    float zero = 0.0f;

    if (duration != zero)
    {
        roll_rate = delta / duration;
    }

    roll_end = delta + roll;
    motion_flags |= CAMERA_ROLL_EASING;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FEE00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FEEA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", aim_controller__17FieldCameraMotionFPvf);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FF130);

/**
 * @brief Measure the camera's look-at target: store the height and ground distance from the camera, and return the
 * heading of the target around the camera.
 * @param camera Camera transform.
 * @return Heading in radians, or zero when the camera has no target.
 */
float FieldCameraMotion::measure_look_at_target(LibLookAtTransform* camera)
{
    LibTransform* target = camera->look_at_target;

    if (!target)
    {
        return 0.0f;
    }

    offset.y = camera->translation.y - target->translation.y;
    float dx = target->translation.x - camera->translation.x;
    float dz = target->translation.z - camera->translation.z;
    offset.z = ee_sqrt_in_place(dx * dx + dz * dz);

    float angle;

    if (dx > 0.01f || dx < -0.01f)
    {
        angle = HALF_PI + atanf(dz / dx);

        if (dx < 0.0f)
        {
            angle = angle + PI;
        }
    }
    else if (dz < 0.0f)
    {
        angle = 0.0f;
    }
    else
    {
        angle = PI;
    }

    return angle;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FF3B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FF540);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", move_behind_target__17FieldCameraMotionFP10FieldActorP10FieldVec4B);

/**
 * @brief Test the actor gate and require its disable flag to be clear.
 * @return Whether the actor passes both tests.
 */
bool FieldActor::is_active()
{
    if (!FieldObject::is_active())
    {
        return false;
    }

    return is_hidden ? false : true;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001FF960);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_00200D70);

/** @brief Delete the zoom curve, then destroy the base motion. */
FieldCameraMotion::~FieldCameraMotion()
{
    delete zoom_curve;
    zoom_curve = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_00200E70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_00200FE0);

void func_002010C0(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_002010D0);

void func_00201180(void* object)
{
    func_43ACC0((u8*)object + 0x20);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", on_closed__27FieldNotifyingMessageWindowFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_002011F0);

void func_00201320(void* object)
{
    func_43ACC0((u8*)object + 0x20);
}

/**
 * @brief Test the field's message hold flag.
 * @param object Field context object holding the flag.
 * @return True when a window holds it.
 */
static inline bool message_hold_taken(const FieldDisplayScript* object)
{
    return object->event_active;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", init__24FieldRisingMessageWindowFP13FieldCallbackUiiUiScUi);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_002015E0);

/** FieldTreasureChest::state values while the chest opens. */
enum FieldChestState
{
    CHEST_STATE_START = 0,
    CHEST_STATE_LIFT_LID = 1,
    CHEST_STATE_MESSAGE = 2,
    CHEST_STATE_PLAYER_MOTION = 3,
    CHEST_STATE_WAIT_PLAYER = 4,
    CHEST_STATE_PLAYER_DONE = 5,
    CHEST_STATE_RELEASE_DELAY = 6,
    CHEST_STATE_FINISHED = 7,
    CHEST_STATE_CHECK_REWARD = 8,
    CHEST_STATE_CLOSE_LID = 9
};

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", on_notify__25FieldChestMessageCallbackFPv);

void func_00201760(void* object)
{
    FieldDeleteTarget5F4* target = ((FieldDeleteOwner04*)object)->target;
    target->state = 5;
    operator delete(object);
}

/**
 * @brief Take an optional position, then reset the saved position and the two motion vectors.
 * @param value New position, or null to keep the current one.
 */
void FieldTreasureChest::set_position(const FieldVec4A* value)
{
    if (value)
    {
        position = *value;
    }

    previous_position = position;
    displacement = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    correction = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Run the grandparent handler, then save the position and direction once.
 * @param arg0 Passed to the base handler.
 * @param arg1 Passed to the base handler.
 * @param arg2 Passed to the base handler.
 * @param value Passed to the base handler.
 */
void FieldTreasureChest::bind_source(void* arg0, void* arg1, void* arg2, float value)
{
    FieldRigidBody::bind_source(arg0, arg1, arg2, value);

    if (!initial_pose_saved)
    {
        initial_pose_saved = 1;
        initial_position = position;
        initial_rotation = rotation;
    }
}

/**
 * @brief Measure the length of a vector's first three components.
 * @param vector Vector to measure.
 * @return The length.
 */
static inline float vector_length(const FieldVec4A* vector)
{
    FieldVec4A length;

    vu0_length_xyz(&length, vector);
    return length.x;
}

/**
 * @brief Unless in water, start a grid effect for a strong enough hit.
 * @param position Hit position.
 * @param vector Hit vector.
 */
void FieldTreasureChest::on_impact(const FieldVec4A* position, const FieldVec4A* vector)
{
    if (!in_water)
    {
        float strength = vector_length(vector);
        play_hit_sound(position, strength);

        if (g_smoke_effect)
        {
            s32 count = (s32)(strength / 200000.0f);

            if (count == 0 && !(strength <= 75000.0f))
            {
                count = 1;
            }

            if (count > 0)
            {
                FieldVec4B direction = *reinterpret_cast<const FieldVec4B*>(vector);
                direction.w = 1.0f;
                lib_normalize4(&direction.x);

                FieldVec4B offset = *reinterpret_cast<const FieldVec4B*>(position) - world_centre;
                offset.w = 1.0f;
                lib_normalize4(&offset.x);

                direction += offset;
                direction.y = 0.0f;

                offset.set(*reinterpret_cast<const FieldVec4B*>(position));
                offset.y -= 12.0f;

                if (count > 6)
                {
                    count = 6;
                }

                static_cast<FieldParticleEffect*>(g_smoke_effect)->launch_cells(&offset, &direction, count);
            }
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_00201A20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_00201A90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_00201B50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_002027C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_002028B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_00202980);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_00202B70);
