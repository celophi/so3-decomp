#include "include_asm.h"
#include "overlays/1067-00/shape_channel.h"
#include "types.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/bounds_sphere_vu0.h"
#include "vu0.h"
#include "overlays/1067-00/field_duration.h"
#include "main/resident_data.h"
#include "overlays/1067-00/menu_windows.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_save.h"
#include "overlays/1067-00/script_object.h"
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
#include "overlays/lib/save_data.h"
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
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/lib/transform.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/menu_controller.h"
#include "overlays/1067-00/window_base.h"
#include "overlays/1067-00/map_object.h"
#include "overlays/1067-00/release_rings.h"
#include "main/release_queue.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/lib/palette_blend_channel.h"
#include "angle.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/map_effects.h"
#include "overlays/1067-00/shadow_object.h"
#include "ee.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/heap_probe.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "sdk/main/libc_0013CA60.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/light_actor.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/track_actor.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "clamp.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/rigid_body.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/transform_list.h"
#include "main/decode.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/lib/matrix.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/resource_buffer_loader.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/lib/glow.h"
#include "overlays/lib/color_fade.h"
#include "main/entry_table.h"
#include "main/utility.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/1067-00/resource_widgets.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/tooltip_frame.h"
#include "gs.h"
#include "align.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/field_archive.h"
#include "main/heap.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/lib/look_at_transform.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/field_object.h"
#include "overlays/1067-00/delayed_link_list.h"
#include "overlays/lib/light_list.h"
#include "overlays/1067-00/camera_commands.h"
#include "overlays/1067-00/resource_channel.h"
#include "overlays/lib/message_window.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/quaternion_inlines.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/lib/counted_list.h"

extern const char g_ctopview_cpp_name[];
extern const char g_clist_h_name_2[];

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

/**
 * Dictionary category window: New Terms and the four term categories, filling the term list; vtable D_1542D0 in main
 * data. Partial.
 */
class FieldDictionaryCategoryWindow : public FieldMenuWindow
{
public:
    /**
     * @brief Create the category window for a menu controller.
     * @param owner Controller that owns the window.
     */
    FieldDictionaryCategoryWindow(FieldMainMenu* owner)
    {
        selector = 0;
        marker = 0;
        count = 0;
        controller = owner;
        runtime_values = 0;
    }

    /** @brief Destroy the window. */
    virtual ~FieldDictionaryCategoryWindow();

    /** @brief Step the category selector back. */
    virtual void on_up_repeat();

    /** @brief Step the category selector forward. */
    virtual void on_down_repeat();

    virtual u8 on_confirm();

    /**
     * @brief Close the window and hand focus back to its parent.
     * @return Always 2.
     */
    virtual u8 on_cancel();

    /**
     * @brief Create the category panel, its rows, the selector and the marker.
     * @param slot Resource slot for the text.
     * @return One when the resident entry is present, or zero otherwise.
     */
    virtual s32 create_widgets(u32 slot);

    /**
     * @brief Step the category selector and refill the list window for the new category.
     * @param direction Direction passed to the selector.
     */
    void step_category(u16 direction);

    /**
     * @brief Fill the controller's term list with the new terms, or with the unlocked terms of one category.
     * @param category Zero for New Terms, 1 to 4 for a category table.
     * @return Number of terms in the list.
     */
    u16 collect_terms(u16 category);

    FieldSelectionWidget* selector;
    FieldTextUnderline* marker;
    u16 count;
    u8 unkb2[2];
    FieldRuntimeValues* runtime_values;
    FieldMainMenu* controller;
};

/**
 * Dictionary term window: the term's name and description over its explanation in a message window; vtable D_1540B0 in
 * main data. Partial.
 */
class FieldDictionaryTermWindow : public FieldMenuWindow
{
public:
    /**
     * @brief Create the detail window for a menu controller.
     * @param owner Controller that owns the window.
     */
    FieldDictionaryTermWindow(FieldMainMenu* owner)
    {
        controller = owner;
        term_index = 0;
        x = 0.0f;
        y = 0.0f;
        message = 0;
        term_code = 0;
        runtime_values = 0;
    }

    /** @brief Destroy the window. */
    virtual ~FieldDictionaryTermWindow();

    /** @brief Check whether this window is the controller's current one; nothing else is done. */
    virtual void update();

    /**
     * @brief Close the details and give the input back to the list window.
     * @return Always 2.
     */
    virtual u8 on_cancel();

    /**
     * @brief Create the detail panels and the name and description text.
     * @param slot Resource slot for the text.
     * @return One after creating the displays, or zero when the resident entry is missing.
     */
    virtual s32 create_widgets(u32 slot);

    /** @brief Unlock the terms linked to the one being shown and add them to New Terms, then clear the shown code. */
    void unlock_linked_terms();

    /**
     * @brief Show the selected term's name, description and explanation, or close them and refresh the list.
     * @param visible Nonzero to show the details.
     */
    void show_details(u32 visible);

    FieldMainMenu* controller;
    LibTextWidget* name;
    LibTextWidget* description;
    FieldAttachedMessageWindow* message;
    u16 term_index;
    u8 unkba[2];
    float x;
    float y;
    u16 term_code;
    u8 unkc6[2];
    FieldRuntimeValues* runtime_values;
};

/**
 * Notice that the compact communicator doesn't work inside Firewall, shown for Invention Info; vtable D_153ED0 in main
 * data.
 */
class FieldCommunicatorNoticeWindow : public FieldMenuWindow
{
public:
    /** @brief Create the window. */
    FieldCommunicatorNoticeWindow()
    {
    }

    /** @brief Destroy the window. */
    virtual ~FieldCommunicatorNoticeWindow();

    /**
     * @brief Restore the parent window and hide this window.
     * @return One.
     */
    virtual u8 on_confirm();

    /**
     * @brief Restore the parent window and hide this window.
     * @return Two.
     */
    virtual u8 on_cancel();

    /**
     * @brief Create the panel and its text.
     * @param slot Resource slot for the text.
     * @return One after creating the displays, or zero when the panel allocation fails.
     */
    virtual s32 create_widgets(u32 slot);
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

/** Image records of the menu's resource buffer. */
enum FieldMenuImage
{
    MENU_IMAGE_BANNER = 0x0,
    MENU_IMAGE_PORTRAIT = 0x4,
    MENU_IMAGE_STRIP_LEFT = 0x5,
    MENU_IMAGE_STRIP_MIDDLE = 0x6,
    MENU_IMAGE_STRIP_RIGHT = 0x7,
    MENU_IMAGE_CARD = 0x9,
    MENU_IMAGE_LOAD_BADGE = 0xA,
    MENU_IMAGE_SAVE_BADGE = 0xB,
    MENU_IMAGE_CONFIG = 0xC,
    MENU_IMAGE_EQUIPMENT = 0xE,
    MENU_IMAGE_ITEMS = 0xF,
    MENU_IMAGE_SYMBOLOGY = 0x11,
    MENU_IMAGE_SKILLS = 0x13,
    MENU_IMAGE_SYMBOLOGY_CHOICE = 0x16,
    MENU_IMAGE_STATUS = 0x17,
    MENU_IMAGE_ENCOUNTERS = 0x18,
    MENU_IMAGE_FOL = 0x19,
    MENU_IMAGE_TIME = 0x1A,
    MENU_IMAGE_TACTICS = 0x1B,
    MENU_IMAGE_REPLACE = 0x1C,
    MENU_IMAGE_FORMATION = 0x1D,
    MENU_IMAGE_TACTICS_CHOICE = 0x1E,
    MENU_IMAGE_INVENTION_INFO = 0x1F,
    MENU_IMAGE_SUBMENU_MARK = 0x23,
    MENU_IMAGE_STATUS_04 = 0x26,
    MENU_IMAGE_POISON = 0x27,
    MENU_IMAGE_STATUS_02 = 0x28,
    MENU_IMAGE_DOWN = 0x29,
    MENU_IMAGE_DICTIONARY = 0x31
};

/** Rows of the main menu's command window. */
enum FieldMainMenuRow
{
    MAIN_MENU_SYMBOLOGY,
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

/** How the command window offers the Invention Info row. */
enum FieldInventionInfoMode
{
    INVENTION_INFO_HIDDEN,
    INVENTION_INFO_AVAILABLE,
    INVENTION_INFO_NO_SIGNAL,
    INVENTION_INFO_DISABLED
};

/** Sizes of the party window. */
enum FieldPartyLimit
{
    PARTY_RECORD_COUNT = LIB_CHARACTER_RECORD_COUNT,
    PARTY_STATUS_ICON_COUNT = 3 * LIB_CHARACTER_RECORD_COUNT
};

/** Pages of the tactics menu, passed as its argument. */
enum FieldTacticsPage
{
    TACTICS_PAGE_TACTICS = 0x1,
    TACTICS_PAGE_REPLACE = 0x2,
    TACTICS_PAGE_FORMATION = 0x4
};

/** Message keys of the shared menu symbols. */
enum FieldMenuSymbolText
{
    MENU_TEXT_SEPARATOR = 0x7E4,
    MENU_TEXT_SLASH = 0x7E7,
    MENU_TEXT_ARROW_UP = 0x7EA,
    MENU_TEXT_ARROW_DOWN = 0x7EB,
    MENU_TEXT_ARROW_UP_OFF = 0x7FA,
    MENU_TEXT_ARROW_DOWN_OFF = 0x7FB
};

/** Categories of the dictionary, in the category window's order. */
enum FieldDictionaryCategory
{
    DICTIONARY_NEW_TERMS,
    DICTIONARY_PLACES,
    DICTIONARY_PEOPLE,
    DICTIONARY_RACES,
    DICTIONARY_MISCELLANEOUS,
    DICTIONARY_CATEGORY_COUNT
};

/** Message keys of the main menu. */
enum FieldMainMenuText
{
    MAIN_MENU_TEXT_TITLE = 0xBB8,
    MAIN_MENU_TEXT_FIRST_HELP = 0xBBA,
    MAIN_MENU_TEXT_FIRST_COMMAND = 0xBC3,
    MAIN_MENU_TEXT_HP = 0xBCC,
    MAIN_MENU_TEXT_MP = 0xBCD,
    MAIN_MENU_TEXT_LEVEL = 0xBCE,
    MAIN_MENU_TEXT_NEXT = 0xBCF,
    MAIN_MENU_TEXT_FIRST_INFO_LABEL = 0xBD0,
    MAIN_MENU_TEXT_SAVE = 0xBD4,
    MAIN_MENU_TEXT_LOAD = 0xBD5,
    MAIN_MENU_TEXT_TACTICS = 0xBD6,
    MAIN_MENU_TEXT_REPLACE = 0xBD7,
    MAIN_MENU_TEXT_FORMATION = 0xBD8,
    MAIN_MENU_TEXT_EMPTY = 0xBD9,
    MAIN_MENU_TEXT_SKILLS = 0xBDA,
    MAIN_MENU_TEXT_SYMBOLOGY = 0xBDB,
    MAIN_MENU_TEXT_HELP_START = 0xBDC,
    MAIN_MENU_TEXT_FIRST_CATEGORY = 0xBDD,
    MAIN_MENU_TEXT_DICTIONARY = 0xBE2,
    MAIN_MENU_TEXT_NONE = 0xBE3,
    MAIN_MENU_TEXT_MAX = 0xBE4,
    MAIN_MENU_TEXT_COMMUNICATOR_NOTICE = 0xBE5
};

/** Message keys of the dictionary's terms: the first key of each kind, plus the term code. */
enum FieldDictionaryText
{
    DICTIONARY_TEXT_NAME = 10000,
    DICTIONARY_TEXT_DESCRIPTION = 20000,
    DICTIONARY_TEXT_EXPLANATION = 30000,
    DICTIONARY_TEXT_TITLE = 40000
};

/** Sizes of the dictionary's lists. */
enum FieldDictionaryLimit
{
    NEW_TERM_SLOTS = 20,
    DICTIONARY_VISIBLE_ROWS = 13,
    DICTIONARY_LIST_ROWS = 15
};

extern FieldMenuRuntime* g_menu_runtime;

/**
 * @brief Collect the selected category's term codes and store their count in the list window.
 * @param window Category window.
 */
static inline void fill_list(FieldDictionaryCategoryWindow* window)
{
    u16 category = window->selector->get_selection();
    memset(window->controller->term_codes, 0, sizeof(window->controller->term_codes));
    u16 count = window->collect_terms(category);
    FieldDictionaryListWindow* list = static_cast<FieldDictionaryListWindow*>(window->get_next_window());

    if (list != 0)
    {
        list->list_entry_count = count;
    }
}

/**
 * @brief Highlight the selected category's text and move the marker to it.
 * @param window Category window.
 * @param selected Selected category index.
 */
static inline void highlight_category(FieldDictionaryCategoryWindow* window, u16 selected)
{
    if (window->selector != 0)
    {
        for (s32 i = 0; i < window->count; i++)
        {
            LibTextWidget* text = static_cast<LibTextWidget*>(static_cast<FieldListNode*>(text_node_at(&window->texts, i))->value);

            if (i == selected)
            {
                text->set_tint(MENU_TINT_HIGHLIGHT);
                window->marker->set_underline_target(text);
            }
            else
            {
                text->set_tint(MENU_TINT_NORMAL);
            }
        }
    }
}

/** Screen position or spacing for a selector. */
struct FieldSelectorPoint
{
    float x;
    float y;

    /**
     * @brief Store both coordinates.
     * @param x Horizontal coordinate.
     * @param y Vertical coordinate.
     */
    FieldSelectorPoint(float x, float y) : x(x), y(y)
    {
    }
};

/**
 * @brief Set up a single-column selector that snaps to its entries and wraps around.
 * @param selector Selector to set up.
 * @param rows Row count.
 * @param value Selected row.
 * @param origin Position of the first row.
 * @param x_step Horizontal spacing.
 * @param y_step Vertical spacing.
 */
static inline void setup_column_selector(FieldSelectionWidget* selector, u8 rows, u16 value, const FieldSelectorPoint& origin, float x_step, float y_step)
{
    selector->setup_selection_grid(1, rows, 1, value, 1, origin.x, origin.y, x_step, y_step);
}

/**
 * @brief Set up a single-column selector that snaps to its entries and wraps around.
 * @param selector Selector to set up.
 * @param rows Row count.
 * @param value Selected row.
 * @param origin Position of the first row.
 * @param step Spacing between rows.
 */
static inline void setup_column_selector(FieldSelectionWidget* selector, u8 rows, u16 value, const FieldSelectorPoint& origin, const FieldSelectorPoint& step)
{
    setup_column_selector(selector, rows, value, origin, step.x, step.y);
}

/** Four packed panel colors copied as one aligned block. */
union FieldPanelColors
{
    unsigned __int128 packed;
    LibPanelColors colors;
} __attribute__((aligned(16)));

extern const FieldPanelColors g_term_title_colours;

// TODO: LibMessageWindow::setup takes key and mode before the floats, but this call only matches with them after.
s32 lib_message_window_setup(LibMessageWindow* window, u32 source, float x, float y, float width, float height, s32 key, u32 mode, bool flag);

/** @brief Destroy the list receiver. */
LibListReceiver::~LibListReceiver()
{
}

/**
 * @brief Lock or unlock the window's input.
 * @param value Nonzero to lock.
 */
void FieldMenuWindow::set_input_locked(u8 value)
{
    input_locked = value;
}

/**
 * @brief Return whether the window's input is locked.
 * @return Nonzero while locked (a menu switch is pending).
 */
u8 FieldMenuWindow::is_input_locked()
{
    return input_locked;
}

/**
 * @brief Store the menu to switch to.
 * @param value FieldMenuId, or zero for none.
 */
void FieldMenuWindow::set_next_menu(u8 value)
{
    next_menu = value;
}

/**
 * @brief Return the menu the window asks to switch to.
 * @return FieldMenuId, or zero for none.
 */
u8 FieldMenuWindow::get_next_menu()
{
    return next_menu;
}

/**
 * @brief Store the argument for the next menu.
 * @param value Menu argument.
 */
void FieldMenuWindow::set_menu_argument(u16 value)
{
    menu_argument = value;
}

/**
 * @brief Return the argument for the next menu.
 * @return Menu argument, or a FieldMenuArgument value.
 */
u16 FieldMenuWindow::get_menu_argument()
{
    return menu_argument;
}

/**
 * @brief Store the next window.
 * @param window Next window.
 */
void FieldMenuWindow::set_next_window(void* window)
{
    next_window = window;
}

/**
 * @brief Return the next window.
 * @return Next window, or null.
 */
void* FieldMenuWindow::get_next_window()
{
    return next_window;
}

/**
 * @brief Store the resource slot the window's widgets are created from.
 * @param value Resource slot.
 */
void FieldMenuWindow::set_resource_slot(u32 value)
{
    resource_slot = value;
}

/**
 * @brief Return the resource slot the window's widgets are created from.
 * @return Resource slot.
 */
u32 FieldMenuWindow::get_resource_slot()
{
    return resource_slot;
}

/**
 * @brief Return the window's container.
 * @return Container holding the window's widgets.
 */
LibContainer* FieldMenuWindow::get_container()
{
    return window_container;
}

/**
 * @brief Show a help line; the base window does nothing.
 * @param text_key Message key or relative index.
 */
void FieldMenuWindow::show_help(s32 text_key)
{
}

/** @brief React to a child window handing the input back; the base window does nothing. */
void FieldMenuWindow::on_focus_returned()
{
}

/** @brief Handle up on the pad, repeating while held; the base window ignores it. */
void FieldMenuWindow::on_up_repeat()
{
}

/** @brief Handle down on the pad, repeating while held; the base window ignores it. */
void FieldMenuWindow::on_down_repeat()
{
}

/** @brief Handle left on the pad, repeating while held; the base window ignores it. */
void FieldMenuWindow::on_left_repeat()
{
}

/** @brief Handle right on the pad, repeating while held; the base window ignores it. */
void FieldMenuWindow::on_right_repeat()
{
}

/** @brief Handle the configured confirm button while it is held; the base window ignores it. */
void FieldMenuWindow::on_confirm_held()
{
}

/** @brief Handle the configured cancel button while it is held; the base window ignores it. */
void FieldMenuWindow::on_cancel_held()
{
}

/** @brief Handle the button bound to triangle by default while it is held; the base window ignores it. */
void FieldMenuWindow::on_triangle_held()
{
}

/** @brief Handle the button bound to square by default while it is held; the base window ignores it. */
void FieldMenuWindow::on_square_held()
{
}

/** @brief Handle the button bound to L1 by default while it is held; the base window ignores it. */
void FieldMenuWindow::on_l1_held()
{
}

/** @brief Handle the button bound to R1 by default while it is held; the base window ignores it. */
void FieldMenuWindow::on_r1_held()
{
}

/** @brief Handle the button bound to L2 by default while it is held; the base window ignores it. */
void FieldMenuWindow::on_l2_held()
{
}

/** @brief Handle the button bound to R2 by default while it is held; the base window ignores it. */
void FieldMenuWindow::on_r2_held()
{
}

/** @brief Handle Start while it is held; the base window ignores it. */
void FieldMenuWindow::on_start_held()
{
}

/** @brief Handle Select while it is held; the base window ignores it. */
void FieldMenuWindow::on_select_held()
{
}

/** @brief Handle a single up press when the window takes direction presses; the base window ignores it. */
void FieldMenuWindow::on_up()
{
}

/** @brief Handle a single down press when the window takes direction presses; the base window ignores it. */
void FieldMenuWindow::on_down()
{
}

/** @brief Handle a single left press when the window takes direction presses; the base window ignores it. */
void FieldMenuWindow::on_left()
{
}

/** @brief Handle a single right press when the window takes direction presses; the base window ignores it. */
void FieldMenuWindow::on_right()
{
}

/**
 * @brief Handle a press of the button bound to triangle by default.
 * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
 * returns zero.
 */
u8 FieldMenuWindow::on_triangle()
{
    return 0;
}

/**
 * @brief Handle a press of the button bound to square by default.
 * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
 * returns zero.
 */
u8 FieldMenuWindow::on_square()
{
    return 0;
}

/**
 * @brief Handle a press of the button bound to L1 by default.
 * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
 * returns zero.
 */
s32 FieldMenuWindow::on_l1()
{
    return 0;
}

/**
 * @brief Handle a press of the button bound to R1 by default.
 * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
 * returns zero.
 */
s32 FieldMenuWindow::on_r1()
{
    return 0;
}

/**
 * @brief Handle a press of the button bound to L2 by default.
 * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
 * returns zero.
 */
s32 FieldMenuWindow::on_l2()
{
    return 0;
}

/**
 * @brief Handle a press of the button bound to R2 by default.
 * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
 * returns zero.
 */
s32 FieldMenuWindow::on_r2()
{
    return 0;
}

/**
 * @brief Handle the button bound to L1 by default, repeating while held.
 * @return A sound result as for a press, or zero to keep checking the other buttons; the base window returns
 * zero.
 */
s32 FieldMenuWindow::on_l1_repeat()
{
    return 0;
}

/**
 * @brief Handle the button bound to R1 by default, repeating while held.
 * @return A sound result as for a press, or zero to keep checking the other buttons; the base window returns
 * zero.
 */
s32 FieldMenuWindow::on_r1_repeat()
{
    return 0;
}

/**
 * @brief Handle the button bound to L2 by default, repeating while held.
 * @return A sound result as for a press, or zero to keep checking the other buttons; the base window returns
 * zero.
 */
s32 FieldMenuWindow::on_l2_repeat()
{
    return 0;
}

/**
 * @brief Handle the button bound to R2 by default, repeating while held.
 * @return A sound result as for a press, or zero to keep checking the other buttons; the base window returns
 * zero.
 */
s32 FieldMenuWindow::on_r2_repeat()
{
    return 0;
}

/** @brief Handle a press of Start; the base window ignores it. */
void FieldMenuWindow::on_start()
{
}

/** @brief Handle a press of Select; the base window ignores it. */
void FieldMenuWindow::on_select()
{
}

/**
 * @brief Report whether single direction presses go to the on_up to on_right handlers.
 * @return Nonzero when they do.
 */
u8 FieldMenuWindow::uses_direction_presses()
{
    return direction_presses;
}

/**
 * @brief Choose whether single direction presses go to the on_up to on_right handlers.
 * @param value Nonzero to send them there.
 */
void FieldMenuWindow::set_direction_presses(u8 value)
{
    direction_presses = value;
}

/** @brief Unused hook; no window overrides or calls it. */
void FieldMenuWindow::reserved_slot()
{
}

/**
 * @brief Restore the parent window and hide this window.
 * @return Two.
 */
u8 FieldCommunicatorNoticeWindow::on_cancel()
{
    FieldMenuWindow* parent = static_cast<FieldMenuWindow*>(get_parent_window());

    if (parent != 0)
    {
        parent->on_focus_returned();
        g_menu_runtime->manager->controller->set_focus_window(parent);
    }

    set_lists_visible(0, WINDOW_LIST_ALL);
    return 2;
}

/**
 * @brief Restore the parent window and hide this window.
 * @return One.
 */
u8 FieldCommunicatorNoticeWindow::on_confirm()
{
    FieldMenuWindow* parent = static_cast<FieldMenuWindow*>(get_parent_window());

    if (parent != 0)
    {
        parent->on_focus_returned();
        g_menu_runtime->manager->controller->set_focus_window(parent);
    }

    set_lists_visible(0, WINDOW_LIST_ALL);
    return 1;
}

/**
 * @brief Create the panel and its text.
 * @param slot Resource slot for the text.
 * @return One after creating the displays, or zero when the panel allocation fails.
 */
s32 FieldCommunicatorNoticeWindow::create_widgets(u32 slot)
{
    FieldMenuWindow::create_container(slot, 80.0f, 200.0f, 6);
    LibPanel* panel = new (3434, g_ctopview_cpp_name) LibPanel;

    if (!panel)
    {
        debug_report_error(3436, g_ctopview_cpp_name, 0xEA6A, 0, 0, 0, 0);
        return 0;
    }

    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 500.0f, 112.0f, 88.0f);
    panel->dim_fill = 1;
    panel->needs_redraw = 1;
    lib_container_attach_widget(FieldMenuWindow::window_container, panel);
    panels.append_panel(panel);
    LibTextWidget* text = new (3443, g_ctopview_cpp_name) LibTextWidget;
    text->init_resource_rectangle(16.0f, 12.0f, 500.0f, 100.0f, slot, MAIN_MENU_TEXT_COMMUNICATOR_NOTICE, 0);
    texts.append_text(text);
    lib_container_attach_widget(FieldMenuWindow::window_container, text);
    return 1;
}

FieldCommunicatorNoticeWindow::~FieldCommunicatorNoticeWindow()
{
}

/** @brief Queue the window for release through its callback-transform base. */
void FieldAttachedMessageWindow::destroy()
{
    resident_enqueue_object(g_resident_release_queues, static_cast<LibCallbackTransform*>(this));
}

/** @brief Play the menu sound and notify the attached window when the text ends. */
void FieldAttachedMessageWindow::on_text_end()
{
    if (window != 0)
    {
        field_play_menu_sound(g_menu_runtime->manager, 1);
        window->on_cancel();
    }
}

#include "overlays/lib/label_widgets_inlines.h"
#include "overlays/lib/string_label_inlines.h"
#include "overlays/lib/widget_aggregate_inlines.h"
#include "overlays/1067-00/model_actor.h"
#include "overlays/lib/image_header.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/display_manager.h"
#include "overlays/1067-00/field_map.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/display_manager_inlines.h"
#include "overlays/1067-00/screen_transitions.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/script_windows.h"
#include "overlays/lib/marker_widget_inlines.h"
#include "overlays/lib/selection_box_inlines.h"

/** @brief Initialize the panel. */
inline LibAggregateFrame::LibAggregateFrame()
{
    kind = 2;
}

/** @brief Initialize the widget. */
inline LibPageWaitIcon::LibPageWaitIcon()
{
    kind = 8;
}

/** @brief Construct the multiline text. */
inline LibMessageWindowText::LibMessageWindowText()
{
}

inline LibMessageWindow::~LibMessageWindow()
{
}

// TODO: The game calls the member destructors here instead of inlining them, which only an inline depth of one
// reproduces.
#pragma push
#pragma inline_depth(1)
/** @brief Destroy the window. */
FieldAttachedMessageWindow::~FieldAttachedMessageWindow()
{
}

/**
 * @brief Create the window attached to another window.
 * @param attached Window notified when the text ends.
 */
FieldAttachedMessageWindow::FieldAttachedMessageWindow(FieldMenuWindow* attached) : window(0)
{
    window = attached;
}
#pragma pop

extern u16 g_linked_terms[];

/**
 * @brief Put a term at the front of New Terms unless it's already listed, dropping the oldest.
 * @param section Resident entry 4.
 * @param key Key to add.
 */
static inline void add_new_term(FieldRuntimeValues* section, s32 key)
{
    for (s32 i = 0; i < NEW_TERM_SLOTS; i++)
    {
        if (section->new_terms[i] == key)
        {
            return;
        }
    }

    for (s32 i = NEW_TERM_SLOTS - 1; i > 0; i--)
    {
        section->new_terms[i] = section->new_terms[i - 1];
    }

    section->new_terms[0] = key;
}

/** Bit position of a term code's unlocked flag inside its byte. */
enum FieldCodeFlagShift
{
    FIELD_CODE_FLAG_SHIFT_FIRST = 0,
    FIELD_CODE_FLAG_SHIFT_LAST = 7
};

/**
 * @brief Get the byte holding a term code's unlocked flag.
 * @param values Runtime values holding the flags.
 * @param code Term code.
 * @return The flag byte.
 */
static inline u8* code_flag_byte(FieldRuntimeValues* values, s32 code)
{
    return &values->flags[(u16)code / 8];
}

/**
 * @brief Test one flag of a byte.
 * @param bits Flag byte.
 * @param shift Bit position.
 * @return Whether the flag is set.
 */
static inline bool test_code_flag(const u8* bits, FieldCodeFlagShift shift)
{
    return (*bits & (1 << shift)) != 0;
}

/**
 * @brief Set the masked flags of a byte.
 * @param bits Flag byte.
 * @param mask Flags to set.
 */
static inline void set_code_flags(u8* bits, s32 mask)
{
    s32 rest = *bits & ~mask;
    *bits = rest | mask;
}

/**
 * @brief Unlock the terms linked to the one being shown, add the newly unlocked ones to New Terms, and clear the shown
 * code. g_linked_terms holds zero-terminated lists, each a code followed by the codes it unlocks.
 */
void FieldDictionaryTermWindow::unlock_linked_terms()
{
    if (!term_code)
    {
        return;
    }

    s32 i = 0;

    for (;;)
    {
        s32 key = g_linked_terms[i];

        if (!key)
        {
            break;
        }

        if (term_code == key)
        {
            i++;

            for (;;)
            {
                s32 linked = g_linked_terms[i];

                if (!linked)
                {
                    i++;
                    break;
                }

                FieldRuntimeValues* values = runtime_values;

                if (values)
                {
                    // TODO: The shift only matches as an enum; as an s32 the mask ends up in the wrong register.
                    FieldCodeFlagShift shift = static_cast<FieldCodeFlagShift>(linked % 8);

                    if (test_code_flag(code_flag_byte(values, linked), shift) == 0)
                    {
                        s32 mask = 1 << shift;
                        set_code_flags(code_flag_byte(values, linked), mask);
                        add_new_term(runtime_values, (s16)linked);
                    }
                }

                i++;
            }
        }
        else
        {
            for (;;)
            {
                if (!g_linked_terms[i])
                {
                    i++;
                    break;
                }

                i++;
            }
        }
    }

    term_code = 0;
}

/** @brief Check whether this window is the controller's current one; nothing else is done. */
void FieldDictionaryTermWindow::update()
{
    if (g_menu_runtime->manager->controller->get_focus_window() != this)
    {
        return;
    }
}

/**
 * @brief Show the selected term's name, description and explanation, or close them and refresh the list.
 * @param visible Nonzero to show the details.
 */
void FieldDictionaryTermWindow::show_details(u32 visible)
{
    set_visible(visible);

    if (visible)
    {
        term_code = controller->term_codes[term_index];
        lib_text_set_resource(name, get_resource_slot(), term_code + DICTIONARY_TEXT_TITLE, 0);
        lib_text_set_resource(description, get_resource_slot(), term_code + DICTIONARY_TEXT_DESCRIPTION, 0);
        message = new (3230, g_ctopview_cpp_name) FieldAttachedMessageWindow(this);
        lib_message_window_setup(message, get_resource_slot(), 28.0f, 132.0f, 584.0f, 324.0f, term_code + DICTIONARY_TEXT_EXPLANATION, 0x10000, false);
        LibMessageWindowText& text = message->text;
        text.base_char_delay = text.char_delay = 0.0f;
        lib_queue_display_object(g_field_runtime, message);
    }
    else if (message)
    {
        lib_callback_transform_detach(&static_cast<LibCallbackTransform&>(*message));
        message->destroy();
        message = 0;
        unlock_linked_terms();
        FieldDictionaryListWindow* list = static_cast<FieldDictionaryListWindow*>(get_parent_window());
        fill_list(static_cast<FieldDictionaryCategoryWindow*>(list->get_parent_window()));
        list->show_category(list->FieldMenuListNavigator::list_category);
        list->set_list_visible(1, 1);
    }
}

/**
 * @brief Close the details and give the input back to the list window.
 * @return Always 2.
 */
u8 FieldDictionaryTermWindow::on_cancel()
{
    show_details(0);
    FieldDictionaryListWindow* list = static_cast<FieldDictionaryListWindow*>(get_parent_window());
    list->set_list_visible(1, 1);
    fill_list(static_cast<FieldDictionaryCategoryWindow*>(list->get_parent_window()));
    list->show_category(list->FieldMenuListNavigator::list_category);
    list->set_input_active(1);
    list->set_list_visible(1, 1);
    g_menu_runtime->manager->controller->set_focus_window(list);
    return 2;
}

/**
 * @brief Turn the list's input handling on or off.
 * @param value Nonzero to take input.
 */
void FieldMenuListWindow::set_input_active(u8 value)
{
    input_active = value;
}

/**
 * @brief Create the detail panels and the name and description text.
 * @param slot Resource slot for the text.
 * @return One after creating the displays, or zero when the resident entry is missing.
 */
s32 FieldDictionaryTermWindow::create_widgets(u32 slot)
{
    runtime_values = reinterpret_cast<FieldRuntimeValues*>(resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_RUNTIME_VALUES));

    if (runtime_values == 0)
    {
        return 0;
    }

    x = 28.0f;
    y = 82.0f;
    FieldMenuWindow::create_container(slot, x, y, 6);
    LibPanel* panel = new (3144, g_ctopview_cpp_name) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 584.0f, 374.0f, 128.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, panel);
    FieldPanelColors colors = g_term_title_colours;
    panel = new (3157, g_ctopview_cpp_name) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 584.0f, 64.0f, 128.0f);
    lib_panel_set_colors(panel, &colors.colors);
    lib_container_attach_widget(FieldMenuWindow::window_container, panel);
    name = new (3164, g_ctopview_cpp_name) LibTextWidget;
    lib_text_init_resource_rectangle(name, 17.0f, 0.0f, 556.0f, 64.0f, slot, MAIN_MENU_TEXT_DICTIONARY, 1);
    name->set_scale(1.4f, 1.4f);
    name->set_horizontal_align(0);
    name->set_vertical_align(1);
    name->set_glyph_spacing(-1.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, name);
    description = new (3173, g_ctopview_cpp_name) LibTextWidget;
    lib_text_init_resource_rectangle(description, 14.0f, 0.0f, 556.0f, 64.0f, slot, MAIN_MENU_TEXT_DICTIONARY, 1);
    description->set_scale(1.4f, 1.4f);
    description->set_horizontal_align(2);
    description->set_vertical_align(1);
    description->set_glyph_spacing(-1.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, description);
    show_details(0);
    return 1;
}

FieldDictionaryTermWindow::~FieldDictionaryTermWindow()
{
}

/**
 * @brief Position the name and description of every row, 28 units apart.
 * @param start Vertical offset of the first row.
 */
void FieldDictionaryListWindow::set_scroll_position(float start)
{
    s32 row = 0;
    float y = start + 16.0f;

    do
    {
        LibWidget* row_widget = row_texts[row];
        row_widget->rect.x = name_x;
        row_widget->rect.y = y;
        row_widget->needs_redraw = 1;
        row_widget = descriptions[row];
        row_widget->rect.x = 32.0f;
        row_widget->rect.y = y;
        row_widget->needs_redraw = 1;
        y += 28.0f;
        row++;
    } while (row <= DICTIONARY_LIST_ROWS - 1);
}

/**
 * @brief Fill the visible rows from the controller's term codes.
 * @param start First list index.
 */
void FieldDictionaryListWindow::refresh_rows(s32 start)
{
    for (s32 i = 0; i <= DICTIONARY_LIST_ROWS - 1; i++)
    {
        s32 index = i + start;

        if (index >= 199)
        {
            break;
        }

        u16 code = controller->term_codes[static_cast<u16>(index)];

        if (code == 0)
        {
            break;
        }

        lib_text_set_resource(static_cast<LibTextWidget*>(row_texts[i]), get_resource_slot(), code + DICTIONARY_TEXT_NAME, 0);
        lib_text_set_resource(descriptions[i], get_resource_slot(), code + DICTIONARY_TEXT_DESCRIPTION, 0);
    }
}

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma optimization_level 4
/**
 * @brief Show a category: size the visible rows, hide every row, then pull the category's saved scroll start and
 *        selected row back inside the list before applying them.
 * @param category Category to show.
 */
void FieldDictionaryListWindow::show_category(u8 category)
{
    row_count = 0;

    if (FieldMenuListNavigator::list_entry_count >= DICTIONARY_VISIBLE_ROWS)
    {
        row_count = DICTIONARY_VISIBLE_ROWS;
    }
    else
    {
        row_count = FieldMenuListNavigator::list_entry_count;
    }

    configure_list_layout(&static_cast<FieldMenuListState&>(*this), 1, row_count, 378, 28);

    for (s32 i = 0; i <= DICTIONARY_LIST_ROWS - 1; i++)
    {
        row_texts[i]->visible = 0;
        descriptions[i]->visible = 0;
    }

    FieldMenuListNavigator::list_category = category;

    while (FieldMenuListNavigator::list_entry_count < saved_start[FieldMenuListNavigator::list_category] + DICTIONARY_VISIBLE_ROWS)
    {
        if (saved_start[FieldMenuListNavigator::list_category] <= 0)
        {
            break;
        }

        saved_start[FieldMenuListNavigator::list_category]--;

        if (saved_selected[FieldMenuListNavigator::list_category] > 0)
        {
            saved_selected[FieldMenuListNavigator::list_category]--;
        }
    }

    while (saved_start[FieldMenuListNavigator::list_category] + saved_selected[FieldMenuListNavigator::list_category] >= FieldMenuListNavigator::list_entry_count)
    {
        if (saved_selected[FieldMenuListNavigator::list_category] <= 0)
        {
            break;
        }

        saved_selected[FieldMenuListNavigator::list_category]--;
    }

    configure_selection(FieldMenuListNavigator::list_entry_count, saved_start[FieldMenuListNavigator::list_category], saved_selected[FieldMenuListNavigator::list_category]);
    this->category = category;
}
#pragma pop

/**
 * @brief Hide the list, remember the category's scroll and selection, and give the input back to the categories.
 * @return Always 2.
 */
u8 FieldDictionaryListWindow::on_cancel()
{
    set_list_visible(0, 0);
    saved_start[FieldMenuListNavigator::list_category] = FieldMenuListNavigator::top_row;
    saved_selected[FieldMenuListNavigator::list_category] = FieldMenuListNavigator::cursor_cell;
    FieldDictionaryCategoryWindow* parent = static_cast<FieldDictionaryCategoryWindow*>(get_parent_window());
    parent->set_visible(1);
    highlight_category(parent, parent->selector->get_selection());

    g_menu_runtime->manager->controller->set_focus_window(parent);
    return 2;
}

/**
 * @brief Read one of the controller's term codes.
 * @param controller Menu controller.
 * @param index List index.
 * @return Term code.
 */
static inline u16 controller_code(FieldMainMenu* controller, u16 index)
{
    return controller->term_codes[index];
}

/**
 * @brief Remove every copy of a term from New Terms, closing the gap.
 * @param section Resident entry 4.
 * @param key Key to remove.
 */
static inline void remove_new_term(FieldRuntimeValues* section, s16 key)
{
    for (s32 i = 0; i < NEW_TERM_SLOTS; i++)
    {
        if (section->new_terms[i] == key)
        {
            section->new_terms[i] = 0;

            for (s32 j = i; j < NEW_TERM_SLOTS - 1; j++)
            {
                section->new_terms[j] = section->new_terms[j + 1];
            }

            section->new_terms[NEW_TERM_SLOTS - 1] = 0;
        }
    }
}

/**
 * @brief Open the selected term, and drop it from New Terms when that list is the one shown.
 * @return Three when the list is empty, otherwise one.
 */
u8 FieldDictionaryListWindow::on_confirm()
{
    if (!FieldMenuListNavigator::list_entry_count)
    {
        return 3;
    }

    set_input_active(0);
    FieldDictionaryTermWindow* details = static_cast<FieldDictionaryTermWindow*>(get_next_window());
    u16 index = FieldMenuListNavigator::selected_index;
    details->term_index = index;
    details->show_details(1);
    g_menu_runtime->manager->controller->set_focus_window(details);
    u16* keys = 0;

    if (runtime_values)
    {
        keys = reinterpret_cast<u16*>(runtime_values->new_terms);
    }

    saved_start[FieldMenuListNavigator::list_category] = FieldMenuListNavigator::top_row;
    saved_selected[FieldMenuListNavigator::list_category] = FieldMenuListNavigator::cursor_cell;

    if (FieldMenuListNavigator::list_category == DICTIONARY_NEW_TERMS)
    {
        u16 code = controller_code(controller, index);

        for (s32 i = 0; i < NEW_TERM_SLOTS; i++)
        {
            u16* key = keys + i;

            if (runtime_values && keys && *key == code)
            {
                remove_new_term(runtime_values, code);
            }
        }
    }

    return 1;
}

/** @brief While this is the focused window, run the list update and keep the selection marker on the selected row. */
void FieldDictionaryListWindow::update()
{
    if (g_menu_runtime->manager->controller->get_focus_window() != this)
    {
        return;
    }

    FieldMenuListWindow::update();
    LibWidget* row = row_texts[FieldMenuListNavigator::cursor_cell];

    if (row == 0)
    {
        return;
    }

    if (row_count > 0)
    {
        set_selection_marker(static_cast<LibDrawWidget*>(row), MENU_TINT_NORMAL);
    }
    else
    {
        set_selection_marker(0, MENU_TINT_NORMAL);
    }
}

static const float MENU_ALPHA_DIM = 64.0f;

static const float MENU_ALPHA_FULL = 128.0f;

/**
 * @brief Show or hide the panel, the rows, the selection marker, the cursor and the scroll indicator.
 * @param value Nonzero to show them.
 * @param alternate Nonzero for a full-brightness cursor, zero for a dimmed one.
 */
void FieldDictionaryListWindow::set_list_visible(u32 value, u32 alternate)
{
    if (panel != 0)
    {
        panel->visible = value;
    }

    // TODO: guessed shape; only the explicit mask gives the row loop's single hoisted byte conversion.
    for (s32 i = 0; i < row_count; i++)
    {
        row_texts[i]->visible = value & 0xFF;
        descriptions[i]->visible = value & 0xFF;
    }

    if (row_count == DICTIONARY_VISIBLE_ROWS && controller->term_codes[row_count] != 0)
    {
        row_texts[row_count]->visible = value;
        descriptions[row_count]->visible = value;
    }

    if (value != 0)
    {
        if (selection_marker != 0)
        {
            selection_marker->enabled = 1;
        }
    }
    else if (selection_marker != 0)
    {
        selection_marker->enabled = 0;
    }

    if (FieldMenuListNavigator::list_cursor != 0)
    {
        FieldMenuListNavigator::list_cursor->visible = value;

        if (alternate != 0)
        {
            LibMovingWidget* cursor = static_cast<LibMovingWidget*>(FieldMenuListNavigator::list_cursor);
            cursor->LibMovementState::alpha = MENU_ALPHA_FULL;
            cursor->needs_redraw = 1;
        }
        else
        {
            LibMovingWidget* cursor = static_cast<LibMovingWidget*>(FieldMenuListNavigator::list_cursor);
            cursor->LibMovementState::alpha = MENU_ALPHA_DIM;
            cursor->needs_redraw = 1;
        }
    }

    if (FieldMenuListNavigator::scroll_indicator != 0)
    {
        FieldMenuListNavigator::scroll_indicator->visible = value;
    }
}

/**
 * @brief Offset a column position.
 * @param origin Column position.
 * @param offset Distance to add.
 * @return The shifted position.
 */
static inline float shifted_position(float origin, float offset)
{
    return origin + offset;
}

/**
 * @brief Create the list panel, its two text columns, the cursor and the scroll indicator.
 * @param associated Resource slot for the text.
 * @return One after creating the widgets, or zero when the resident entry is missing.
 */
s32 FieldDictionaryListWindow::create_list_widgets(u32 associated)
{
    runtime_values = reinterpret_cast<FieldRuntimeValues*>(resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_RUNTIME_VALUES));

    if (runtime_values == 0)
    {
        return 0;
    }

    name_x = 16.0f;
    FieldMenuWindow::create_container(associated, 184.0f, 72.0f, 7);
    panel = new (2849, g_ctopview_cpp_name) LibPanel;

    if (panel)
    {
        lib_panel_init_rectangle(static_cast<LibPanel*>(panel), 1, 0.0f, 0.0f, 440.0f, 392.0f, 88.0f);
        panel->visible = 0;
        lib_container_attach_widget(FieldMenuWindow::window_container, panel);
    }

    LibScissorWidget* scissor = new (2857, g_ctopview_cpp_name) LibScissorWidget;
    LibScissorWidget* frame = new (2858, g_ctopview_cpp_name) LibScissorWidget;
    lib_scissor_init_rectangle(scissor, 14.0f, 10.0f, 410.0f, 368.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, scissor);

    for (s32 index = 0; index < DICTIONARY_LIST_ROWS; index++)
    {
        row_texts[index] = new (2865, g_ctopview_cpp_name) LibTextWidget;
        float y = 16.0f + 28.0f * index;
        static_cast<LibTextWidget*>(row_texts[index])->init_resource_rectangle(name_x, y, 0.0f, 0.0f, associated, MAIN_MENU_TEXT_NONE, 0);
        LibDrawWidget* display = static_cast<LibDrawWidget*>(row_texts[index]);
        display->unk88 = -1.0f;
        display->needs_redraw = 1;
        display = static_cast<LibDrawWidget*>(row_texts[index]);
        display->set_scale(0.9f, 0.9f);
        lib_container_attach_widget(FieldMenuWindow::window_container, row_texts[index]);
        row_texts[index]->visible = 0;
        descriptions[index] = new (2872, g_ctopview_cpp_name) LibTextWidget;
        descriptions[index]->init_resource_rectangle(shifted_position(name_x, 14.0f), y, 382.0f, 24.0f * 0.9f, associated, MAIN_MENU_TEXT_NONE, 0);
        display = descriptions[index];
        display->unk88 = -1.0f;
        display->needs_redraw = 1;
        descriptions[index]->set_scale(0.9f, 0.9f);
        descriptions[index]->set_horizontal_align(2);
        descriptions[index]->set_vertical_align(1);
        lib_container_attach_widget(FieldMenuWindow::window_container, descriptions[index]);
        descriptions[index]->visible = 0;
    }

    lib_scissor_init_reset(frame, 1);
    lib_container_attach_widget(FieldMenuWindow::window_container, frame);
    FieldMenuListState::cursor_origin_x = name_x;
    FieldMenuListState::cursor_origin_y = 28.0f;
    FieldMenuListState::list_cursor = new (2888, g_ctopview_cpp_name) LibMovingWidget;
    lib_moving_widget_init_position(static_cast<LibMovingWidget*>(FieldMenuListState::list_cursor), name_x, 28.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, FieldMenuListState::list_cursor);
    FieldMenuListState::list_cursor->visible = 0;
    FieldMenuListState::scroll_indicator = new (2894, g_ctopview_cpp_name) LibListIndicator;
    lib_list_indicator_init(static_cast<LibListIndicator*>(FieldMenuListState::scroll_indicator), 416.0f, 16.0f, 362.0f, 10.0f, 0.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, FieldMenuListState::scroll_indicator);
    FieldMenuListState::scroll_indicator->visible = 0;
    configure_list_layout(&static_cast<FieldMenuListState&>(*this), 1, DICTIONARY_VISIBLE_ROWS, 378, 28);
    enabled_directions = 3;
    input_active = 0;
    refresh_pending = 0;
    set_list_visible(0, 0);
    return 1;
}

/** @brief Destroy the list window. */
FieldDictionaryListWindow::~FieldDictionaryListWindow()
{
}

/**
 * @brief Create the list window for a menu controller.
 * @param owner Controller that owns the window.
 */
FieldDictionaryListWindow::FieldDictionaryListWindow(FieldMainMenu* owner)
{
    FieldMenuListState::marker_tracks = 1;
    controller = 0;
    controller = owner;
    name_x = 0.0f;
    panel = 0;

    for (s32 i = 0; i < 14; i++)
    {
        descriptions[i] = 0;
    }

    // TODO: The game builds and destroys an unused FieldMenuListWindow temporary here; I don't know why.
    FieldMenuListWindow();
    runtime_values = 0;
    row_count = 0;
    category = 0;

    for (s32 i = 0; i < DICTIONARY_CATEGORY_COUNT; i++)
    {
        saved_start[i] = 0;
        saved_selected[i] = 0;
    }
}

/**
 * @brief Step the category selector and refill the list window for the new category.
 * @param direction Direction passed to the selector.
 */
void FieldDictionaryCategoryWindow::step_category(u16 direction)
{
    if (selector == 0)
    {
        return;
    }

    if (selector->move_selection(direction) == 1)
    {
        return;
    }

    u16 selected = selector->get_selection();
    highlight_category(this, selected);
    FieldDictionaryListWindow* list = static_cast<FieldDictionaryListWindow*>(get_next_window());

    if (list == 0)
    {
        return;
    }

    fill_list(this);
    list->show_category(selected);
}

/** @brief Step the category selector forward. */
void FieldDictionaryCategoryWindow::on_down_repeat()
{
    step_category(1);
}

/** @brief Step the category selector back. */
void FieldDictionaryCategoryWindow::on_up_repeat()
{
    step_category(0);
}

/**
 * @brief Close the window and hand focus back to its parent.
 * @return Always 2.
 */
u8 FieldDictionaryCategoryWindow::on_cancel()
{
    set_visible(0);
    FieldMenuWindow* parent = static_cast<FieldMenuWindow*>(get_parent_window());

    if (parent != 0)
    {
        parent->on_focus_returned();
        g_menu_runtime->manager->controller->set_focus_window(parent);
    }

    return 2;
}

/**
 * @brief Fill and show the term list for the selected category and give it the input.
 * @return One, or zero without a controller.
 */
u8 FieldDictionaryCategoryWindow::on_confirm()
{
    if (controller == 0)
    {
        return 0;
    }

    set_visible(0);
    u16 selected = selector->get_selection();
    FieldDictionaryListWindow* list = static_cast<FieldDictionaryListWindow*>(get_next_window());
    fill_list(this);
    list->show_category(selected);
    list->set_list_visible(1, 1);
    list->set_input_active(1);
    g_menu_runtime->manager->controller->set_focus_window(list);
    return 1;
}

extern u16 g_place_terms[];
extern u16 g_people_terms[];
extern u16 g_race_terms[];
extern u16 g_misc_terms[];

/**
 * @brief Check whether a term is unlocked.
 * @param window Category window.
 * @param code Term code.
 * @return Whether the bit is set, or false without an entry.
 */
static inline bool term_unlocked(FieldDictionaryCategoryWindow* window, u16 code)
{
    return window->runtime_values ? (window->runtime_values->flags[code / 8] & (1 << (code % 8))) != 0 : false;
}

/**
 * @brief Store a term code in the controller's list.
 * @param controller Controller that owns the list.
 * @param index List slot.
 * @param code Term code.
 */
static inline void store_code(FieldMainMenu* controller, u16 index, u16 code)
{
    controller->term_codes[index] = code;
}

#pragma push
#pragma optimization_level 4
// TODO: Only matches at optimization level 4; I don't know what the rest of the file does differently.
/**
 * @brief Fill the controller's term list with the new terms, or with the unlocked terms of one category.
 * @param category Zero for New Terms, 1 to 4 for a category table.
 * @return Number of terms in the list.
 */
u16 FieldDictionaryCategoryWindow::collect_terms(u16 category)
{
    if (!controller)
    {
        return 0;
    }

    u16 count = 0;
    s32 index = 0;

    switch (category)
    {
    case DICTIONARY_NEW_TERMS:
    {
        FieldRuntimeValues* section = runtime_values;

        if (section)
        {
            s32 i;
            s16* key = section->new_terms;

            for (i = 0; i < NEW_TERM_SLOTS; i++, key++)
            {
                u16 code = *key;

                if (code != 0)
                {
                    store_code(controller, count, code);
                    count++;
                }
            }
        }

        break;
    }

    case DICTIONARY_PLACES:
        while (true)
        {
            u16 code = g_place_terms[index];

            if (code == 0)
            {
                break;
            }

            if (term_unlocked(this, code))
            {
                store_code(controller, count, g_place_terms[index]);
                count++;
            }

            index++;
        }

        break;

    case DICTIONARY_PEOPLE:
        while (true)
        {
            u16 code = g_people_terms[index];

            if (code == 0)
            {
                break;
            }

            if (term_unlocked(this, code))
            {
                store_code(controller, count, g_people_terms[index]);
                count++;
            }

            index++;
        }

        break;

    case DICTIONARY_RACES:
        while (true)
        {
            u16 code = g_race_terms[index];

            if (code == 0)
            {
                break;
            }

            if (term_unlocked(this, code))
            {
                store_code(controller, count, g_race_terms[index]);
                count++;
            }

            index++;
        }

        break;

    case DICTIONARY_MISCELLANEOUS:
        while (true)
        {
            u16 code = g_misc_terms[index];

            if (code == 0)
            {
                break;
            }

            if (term_unlocked(this, code))
            {
                store_code(controller, count, g_misc_terms[index]);
                count++;
            }

            index++;
        }

        break;
    }

    return count;
}
#pragma pop

/**
 * @brief Create the category panel, its rows, the selector and the marker.
 * @param slot Resource slot for the text.
 * @return One when the resident entry is present, or zero otherwise.
 */
s32 FieldDictionaryCategoryWindow::create_widgets(u32 slot)
{
    FieldMenuWindow::create_container(slot, 168.0f, 284.0f, 7);
    LibPanel* panel = new (2515, g_ctopview_cpp_name) LibPanel;
    lib_panel_init_rectangle(panel, 1, 0.0f, 0.0f, 220.0f, 188.0f, 88.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, panel);
    count = DICTIONARY_CATEGORY_COUNT;

    for (s32 i = 0; i < count; i++)
    {
        float y = 16.0f + 32.0f * i;
        LibTextWidget* text = new (2524, g_ctopview_cpp_name) LibTextWidget;
        text->init_resource_rectangle(54.0f, y, 0.0f, 0.0f, slot, i + MAIN_MENU_TEXT_FIRST_CATEGORY, 0);
        text->set_scale(0.9f, 0.9f);
        lib_container_attach_widget(FieldMenuWindow::window_container, text);
        texts.append_text(text);
        FieldImageResourceWidget* display = new (2530, g_ctopview_cpp_name) FieldImageResourceWidget;

        if (display)
        {
            display->image_buffer = field_get_aligned_allocation(g_menu_runtime->buffers, 0);
            display->image_slot = 0;
            display->init_image_display(12.0f, y, field_find_resource_record(g_menu_runtime->buffers, MENU_IMAGE_DICTIONARY));
            lib_container_attach_widget(FieldMenuWindow::window_container, display);
        }
    }

    selector = new (2540, g_ctopview_cpp_name) FieldSelectionWidget;
    setup_column_selector(selector, count, 0, FieldSelectorPoint(12.0f, 28.0f), 0.0f, 32.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, selector);
    LibTextWidget* first = static_cast<LibTextWidget*>(static_cast<FieldListNode*>(text_node_at(&texts, 0))->value);
    marker = new (2545, g_ctopview_cpp_name) FieldTextUnderline;
    marker->init_text_underline(first, MENU_TINT_HIGHLIGHT);
    marker->tracking = 1;
    lib_container_attach_widget(FieldMenuWindow::window_container, marker);
    highlight_category(this, 0);
    runtime_values = reinterpret_cast<FieldRuntimeValues*>(resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_RUNTIME_VALUES));
    return runtime_values != 0;
}

LibImageWidget::~LibImageWidget()
{
}

FieldDictionaryCategoryWindow::~FieldDictionaryCategoryWindow()
{
}

/** Skill choice window: Symbology or Skills, before the party window; vtable 0x16B8E0 in main data. */
class FieldSkillChoiceWindow : public FieldMenuWindow
{
public:
    /** @brief Create the window with no widgets and nothing selected. */
    FieldSkillChoiceWindow()
    {
        grid = 0;
        marker = 0;
        unkb8 = 0;
        selected = -1;
    }

    /** @brief Destroy the window. */
    virtual ~FieldSkillChoiceWindow();

    /** @brief Move the selection up and highlight the selected choice. */
    virtual void on_up_repeat();

    /** @brief Move the selection down and highlight the selected choice. */
    virtual void on_down_repeat();

    /**
     * @brief Hand the selected choice to the party window and give it the input.
     * @return Zero while the grid isn't shown, three without a choice, otherwise one.
     */
    virtual u8 on_confirm();

    /**
     * @brief Hide the choices and give the input back to the parent window.
     * @return Zero while the grid isn't shown, otherwise two.
     */
    virtual u8 on_cancel();

    /**
     * @brief Create the choice panel, its two labels, the grid and the marker.
     * @param slot Resource slot for the text.
     * @return One after creating the displays, or zero when an icon allocation fails.
     */
    virtual s32 create_widgets(u32 slot);

    /**
     * @brief Show or hide the choices, highlighting the selected one when shown.
     * @param visible Nonzero to show them.
     */
    void show_choices(u32 visible);

    /**
     * @brief Create the icons of the two choices.
     * @return One after creating them, or zero when an allocation fails.
     */
    s32 create_resource_displays();

    /**
     * @brief Highlight the label of the selected choice and move the marker under it.
     */
    inline void highlight_choice();

    FieldGridSelector* grid;
    FieldGridUnderline* marker;
    LibTextWidget* symbology_text;
    LibTextWidget* skills_text;
    u32 unkb8;
    s16 selected;
};

/** Choices of the skill choice window, passed on as the skill menu's argument. */
enum FieldSkillChoice
{
    SKILL_CHOICE_NONE = 0,
    SKILL_CHOICE_SYMBOLOGY = 1,
    SKILL_CHOICE_SKILLS = 2
};

/** @brief Highlight the label of the selected choice and move the marker under it. */
inline void FieldSkillChoiceWindow::highlight_choice()
{
    s16 index = grid->selected;

    switch (index + 1)
    {
    case SKILL_CHOICE_SYMBOLOGY:
        symbology_text->set_tint(MENU_TINT_HIGHLIGHT);
        skills_text->set_tint(MENU_TINT_NORMAL);
        break;
    case SKILL_CHOICE_SKILLS:
        symbology_text->set_tint(MENU_TINT_NORMAL);
        skills_text->set_tint(MENU_TINT_HIGHLIGHT);
        break;
    }

    marker->move_grid_underline(index, 120.0f);
}

/** @brief Move the selection down and highlight the selected choice. */
void FieldSkillChoiceWindow::on_down_repeat()
{
    if (static_cast<s16>(grid->process_direction(1)) == 1)
    {
        return;
    }

    highlight_choice();
}

/** @brief Move the selection up and highlight the selected choice. */
void FieldSkillChoiceWindow::on_up_repeat()
{
    if (static_cast<s16>(grid->process_direction(0)) == 1)
    {
        return;
    }

    highlight_choice();
}

/**
 * @brief Hide the choices and give the input back to the parent window.
 * @return Zero while the grid isn't shown, otherwise two.
 */
u8 FieldSkillChoiceWindow::on_cancel()
{
    // TODO: guessed shape; only a bool local gives the game's materialised sltu/xori test.
    bool not_ready = !grid->arrived;

    if (not_ready)
    {
        return 0;
    }

    selected = SKILL_CHOICE_NONE;
    show_choices(0);
    FieldMenuController* windows = g_menu_runtime->manager->controller;
    windows->set_focus_window(get_parent_window());
    FieldMenuWindow* parent = static_cast<FieldMenuWindow*>(get_parent_window());

    if (parent != 0)
    {
        parent->on_focus_returned();
        g_menu_runtime->manager->controller->set_focus_window(parent);
    }

    return 2;
}

/**
 * @brief Hand the selected choice to the party window and give it the input.
 * @return Zero while the grid isn't shown, three without a choice, otherwise one.
 */
u8 FieldSkillChoiceWindow::on_confirm()
{
    // TODO: guessed shape; only a bool local gives the game's materialised sltu/xori test.
    bool not_ready = !grid->arrived;

    if (not_ready)
    {
        return 0;
    }

    switch (grid->selected + 1)
    {
    case SKILL_CHOICE_SYMBOLOGY:
        selected = SKILL_CHOICE_SYMBOLOGY;
        break;
    case SKILL_CHOICE_SKILLS:
        selected = SKILL_CHOICE_SKILLS;
        break;
    default:
        selected = SKILL_CHOICE_NONE;
        return 3;
    }

    FieldMainMenuPartyWindow* party = static_cast<FieldMainMenuPartyWindow*>(get_next_window());
    party->command_row = MAIN_MENU_SYMBOLOGY;
    party->skill_menu_argument = selected;
    show_choices(0);
    static_cast<FieldMenuWindow*>(get_parent_window())->get_container()->set_codes_and_z(0xB, 0, 0.0f, 0, 0);
    static_cast<FieldMenuWindow*>(static_cast<FieldMenuWindow*>(get_parent_window())->get_parent_window())->get_container()->set_codes_and_z(0xB, 0, 0.0f, 0, 0);
    g_menu_runtime->manager->controller->set_focus_window(party);
    g_menu_runtime->manager->selected_command = MAIN_MENU_SYMBOLOGY;
    return 1;
}

/**
 * @brief Show or hide the choices, highlighting the selected one when shown.
 * @param visible Nonzero to show them.
 */
void FieldSkillChoiceWindow::show_choices(u32 visible)
{
    if (FieldMenuWindow::window_container != 0 && grid != 0)
    {
        u8 shown = visible;

        if (shown == 1)
        {
            FieldMenuWindow::window_container->set_codes_and_z(7, 0, 0.0f, 0, 0);
        }
        else
        {
            FieldMenuWindow::window_container->set_codes_and_z(0xB, 0, 0.0f, 0, 0);
        }

        set_grid_visible(grid, visible);
        FieldMenuWindow::window_container->visible = visible;

        if (shown)
        {
            highlight_choice();
        }
    }
}

/**
 * @brief Create the icons of the two choices.
 * @return One after creating them, or zero when an allocation fails.
 */
s32 FieldSkillChoiceWindow::create_resource_displays()
{
    for (s32 i = 0; i < 2; i++)
    {
        FieldImageResourceWidget* display = new (2347, g_ctopview_cpp_name) FieldImageResourceWidget;

        if (!display)
        {
            return 0;
        }

        display->image_buffer = field_get_aligned_allocation(g_menu_runtime->buffers, 0);
        display->image_slot = 0;

        switch (i)
        {
        case 0:
            display->init_image_display(16.0f, 16.0f, field_find_resource_record(g_menu_runtime->buffers, MENU_IMAGE_SYMBOLOGY_CHOICE));
            break;
        case 1:
            display->init_image_display(16.0f, 48.0f, field_find_resource_record(g_menu_runtime->buffers, MENU_IMAGE_SKILLS));
            break;
        }

        lib_container_attach_widget(FieldMenuWindow::window_container, display);
    }

    return 1;
}

/**
 * @brief Create the choice panel, its two labels, the grid and the marker.
 * @param slot Resource slot for the text.
 * @return One after creating the displays, or zero when an icon allocation fails.
 */
s32 FieldSkillChoiceWindow::create_widgets(u32 slot)
{
    FieldMenuWindow::create_container(slot, 168.0f, 92.0f, 7);
    LibPanel* panel = new (2306, g_ctopview_cpp_name) LibPanel;
    skills_text = new (2307, g_ctopview_cpp_name) LibTextWidget;
    symbology_text = new (2308, g_ctopview_cpp_name) LibTextWidget;
    grid = new (2309, g_ctopview_cpp_name) FieldGridSelector;
    marker = new (2310, g_ctopview_cpp_name) FieldGridUnderline;
    lib_panel_init_rectangle(panel, 1, 0.0f, 0.0f, 200.0f, 92.0f, 88.0f);
    symbology_text->init_resource_rectangle(58.0f, 16.0f, 0.0f, 0.0f, slot, MAIN_MENU_TEXT_SYMBOLOGY, 0);
    skills_text->init_resource_rectangle(58.0f, 48.0f, 0.0f, 0.0f, slot, MAIN_MENU_TEXT_SKILLS, 0);
    grid->set_grid_dimensions(1, 2);
    grid->set_grid_spacing(0.0f, 32.0f);
    grid->layout = GRID_LAYOUT_LIST;
    grid->position_grid(0, 184.0f, 108.0f);
    grids.append_grid(grid);
    marker->init_grid_underline(grid, MENU_TINT_HIGHLIGHT, 58.0f, 16.0f, 120.0f, 1.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, panel);
    panels.append_panel(panel);
    lib_container_attach_widget(FieldMenuWindow::window_container, skills_text);
    texts.append_text(skills_text);
    lib_container_attach_widget(FieldMenuWindow::window_container, symbology_text);
    texts.append_text(symbology_text);
    lib_container_attach_widget(FieldMenuWindow::window_container, marker);
    markers.append_marker(marker);

    if (!static_cast<u8>(create_resource_displays()))
    {
        return 0;
    }

    show_choices(0);
    return 1;
}

FieldSkillChoiceWindow::~FieldSkillChoiceWindow()
{
}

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

/** @brief While this is the focused window, park the cursor off screen once it has arrived. */
void FieldTacticsChoiceWindow::update()
{
    if (g_menu_runtime->manager->controller->get_focus_window() != this)
    {
        return;
    }

    if (cursor->is_moving() == false)
    {
        cursor->draws_enabled = 0;
        LibSelectionCursor* current = cursor;
        current->position.x = CURSOR_PARK_POSITION;
        current->position.y = CURSOR_PARK_POSITION;
        current->arrived = 1;
        current->geometry_dirty = 1;
    }
}

/** @brief Move the selection down and highlight the selected choice. */
void FieldTacticsChoiceWindow::on_down_repeat()
{
    if (static_cast<s16>(grid->process_direction(1)) == 1)
    {
        return;
    }

    s32 index = 0;
    s32 selected = grid->selected;
    FieldListNode* node = texts.head->next;

    for (; node != 0; node = node->next, index++)
    {
        LibTextWidget* text = static_cast<LibTextWidget*>(node->value);

        if (index == selected)
        {
            marker->move_grid_underline(index, lib_text_measure_bounds(text)->width);
            text->set_tint(MENU_TINT_HIGHLIGHT);
        }
        else
        {
            text->set_tint(MENU_TINT_NORMAL);
        }
    }
}

/** @brief Move the selection up and highlight the selected choice. */
void FieldTacticsChoiceWindow::on_up_repeat()
{
    if (static_cast<s16>(grid->process_direction(0)) == 1)
    {
        return;
    }

    s32 index = 0;
    s32 selected = grid->selected;
    FieldListNode* node = texts.head->next;

    for (; node != 0; node = node->next, index++)
    {
        LibTextWidget* text = static_cast<LibTextWidget*>(node->value);

        if (index == selected)
        {
            marker->move_grid_underline(index, lib_text_measure_bounds(text)->width);
            text->set_tint(MENU_TINT_HIGHLIGHT);
        }
        else
        {
            text->set_tint(MENU_TINT_NORMAL);
        }
    }
}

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

/**
 * @brief Create the three resource displays down the window's left edge.
 * @return One after creating them, or zero when an allocation fails.
 */
s32 FieldTacticsChoiceWindow::create_resource_displays()
{
    for (s32 i = 0; i < 3; i++)
    {
        FieldImageResourceWidget* display = new (2165, g_ctopview_cpp_name) FieldImageResourceWidget;

        if (!display)
        {
            return 0;
        }

        display->image_buffer = field_get_aligned_allocation(g_menu_runtime->buffers, 0);
        display->image_slot = 0;
        float y = 16.0f + 32.0f * i;

        switch (i)
        {
        case 0:
            display->init_image_display(16.0f, y, field_find_resource_record(g_menu_runtime->buffers, MENU_IMAGE_TACTICS_CHOICE));
            break;
        case 1:
            display->init_image_display(16.0f, y, field_find_resource_record(g_menu_runtime->buffers, MENU_IMAGE_REPLACE));
            break;
        case 2:
            display->init_image_display(16.0f, y, field_find_resource_record(g_menu_runtime->buffers, MENU_IMAGE_FORMATION));
            break;
        }

        lib_container_attach_widget(FieldMenuWindow::window_container, display);
    }

    return 1;
}

/**
 * @brief Create the option panel, its three labels, the grid, the cursor and the marker.
 * @param slot Resource slot for the text.
 * @return One after creating the displays, or zero when an allocation fails.
 */
s32 FieldTacticsChoiceWindow::create_widgets(u32 slot)
{
    FieldMenuWindow::create_container(slot, 168.0f, 252.0f, 7);
    LibPanel* panel = new (2109, g_ctopview_cpp_name) LibPanel;
    LibTextWidget* first = new (2110, g_ctopview_cpp_name) LibTextWidget;
    LibTextWidget* second = new (2111, g_ctopview_cpp_name) LibTextWidget;
    LibTextWidget* third = new (2112, g_ctopview_cpp_name) LibTextWidget;
    grid = new (2113, g_ctopview_cpp_name) FieldGridSelector;
    cursor = new (2114, g_ctopview_cpp_name) FieldGridSelector;
    marker = new (2115, g_ctopview_cpp_name) FieldGridUnderline;

    if (!panel || !grid || !first || !second || !third || !cursor)
    {
        debug_report_error(2118, g_ctopview_cpp_name, 0xea6a, 0, 0, 0, 0);
        return 0;
    }

    lib_panel_init_rectangle(panel, 1, 0.0f, 0.0f, 176.0f, 128.0f, 88.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, panel);
    panels.append_panel(panel);
    first->init_resource_rectangle(58.0f, 16.0f, 0.0f, 0.0f, slot, MAIN_MENU_TEXT_TACTICS, 0);
    second->init_resource_rectangle(58.0f, 48.0f, 0.0f, 0.0f, slot, MAIN_MENU_TEXT_REPLACE, 0);
    third->init_resource_rectangle(58.0f, 80.0f, 0.0f, 0.0f, slot, MAIN_MENU_TEXT_FORMATION, 0);
    lib_container_attach_widget(FieldMenuWindow::window_container, first);
    lib_container_attach_widget(FieldMenuWindow::window_container, second);
    lib_container_attach_widget(FieldMenuWindow::window_container, third);
    texts.append_text(first);
    texts.append_text(second);
    texts.append_text(third);
    grid->set_grid_dimensions(1, 3);
    grid->set_grid_spacing(0.0f, 32.0f);
    grid->layout = 0;
    grid->position_grid(0, 184.0f, 268.0f);
    grids.append_grid(grid);
    cursor->snap_grid_to(CURSOR_PARK_POSITION, CURSOR_PARK_POSITION);
    grids.append_grid(cursor);
    cursor->draws_enabled = 0;
    marker->init_grid_underline(grid, MENU_TINT_HIGHLIGHT, 58.0f, 16.0f, 48.0f, 1.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, marker);
    markers.append_marker(marker);
    create_resource_displays();
    s32 index = 0;
    s32 selected = grid->selected;
    FieldListNode* node = texts.head->next;

    for (; node != 0; node = node->next, index++)
    {
        LibTextWidget* text = static_cast<LibTextWidget*>(node->value);

        if (index == selected)
        {
            marker->move_grid_underline(index, lib_text_measure_bounds(text)->width);
            text->set_tint(MENU_TINT_HIGHLIGHT);
        }
        else
        {
            text->set_tint(MENU_TINT_NORMAL);
        }
    }

    return 1;
}

FieldTacticsChoiceWindow::~FieldTacticsChoiceWindow()
{
}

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
     * @brief Open the card menu at the selected choice.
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

/**
 * @brief Tint every choice and remember the selected choice's width.
 * @param selected Selected choice index.
 */
void FieldCardChoiceWindow::update_choices(s32 selected)
{
    s32 index = 0;

    for (FieldListNode* node = texts.head->next; node != 0; node = node->next, index++)
    {
        LibTextWidget* text = static_cast<LibTextWidget*>(node->value);

        if (!g_menu_runtime->manager->can_save)
        {
            if (index == 0)
            {
                text->set_tint(MENU_TINT_DISABLED);
            }
            else
            {
                text->set_tint(MENU_TINT_HIGHLIGHT);
            }
        }
        else if (index == selected)
        {
            text->set_tint(MENU_TINT_HIGHLIGHT);
            selected_width = text->func_004C6A40() * 24;
        }
        else
        {
            text->set_tint(MENU_TINT_NORMAL);
        }
    }
}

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

/**
 * @brief Open the card menu at the selected choice.
 * @return One.
 */
u8 FieldCardChoiceWindow::on_confirm()
{
    selected = grid->selected;
    g_menu_runtime->manager->argument = selected + 1;
    set_state(FIELD_MENU_CARD, selected + 1);
    return 1;
}

/**
 * @brief Create the four resource displays of the choice window.
 * @return One after creating them, or zero when an allocation fails.
 */
s32 FieldCardChoiceWindow::create_resource_displays()
{
    for (s32 i = 0; i < 4; i++)
    {
        FieldImageResourceWidget* display = new (1975, g_ctopview_cpp_name) FieldImageResourceWidget;

        if (!display)
        {
            return 0;
        }

        display->image_buffer = field_get_aligned_allocation(g_menu_runtime->buffers, 0);
        display->image_slot = 0;

        // TODO: The game tests the display a second time here; I don't know why.
        if (!display)
        {
            return 0;
        }

        switch (i)
        {
        case 0:
            display->init_image_display(16.0f, 16.0f, field_find_resource_record(g_menu_runtime->buffers, MENU_IMAGE_CARD));
            break;
        case 1:
            display->init_image_display(16.0f, 48.0f, field_find_resource_record(g_menu_runtime->buffers, MENU_IMAGE_CARD));
            break;
        case 2:
            display->init_image_display(16.0f, 16.0f, field_find_resource_record(g_menu_runtime->buffers, MENU_IMAGE_SAVE_BADGE));
            break;
        case 3:
            display->init_image_display(16.0f, 48.0f, field_find_resource_record(g_menu_runtime->buffers, MENU_IMAGE_LOAD_BADGE));
            break;
        }

        lib_container_attach_widget(FieldMenuWindow::window_container, display);
    }

    return 1;
}

/**
 * @brief Create the choice panel, its two labels, the marker, the grid and the cursor.
 * @param slot Resource slot for the text.
 * @return One after creating the displays, or zero when an allocation fails.
 */
s32 FieldCardChoiceWindow::create_widgets(u32 slot)
{
    FieldMenuWindow::create_container(slot, 168.0f, 348.0f, 7);
    LibPanel* panel = new (1920, g_ctopview_cpp_name) LibPanel;
    LibTextWidget* first = new (1921, g_ctopview_cpp_name) LibTextWidget;
    LibTextWidget* second = new (1922, g_ctopview_cpp_name) LibTextWidget;
    grid = new (1923, g_ctopview_cpp_name) FieldGridSelector;
    cursor = new (1924, g_ctopview_cpp_name) FieldGridSelector;

    if (!panel || !first || !second || ((grid == 0) | (cursor == 0)))
    {
        debug_report_error(1926, g_ctopview_cpp_name, 0xea6a, 0, 0, 0, 0);
        return 0;
    }

    lib_panel_init_rectangle(panel, 1, 0.0f, 0.0f, 152.0f, 92.0f, 88.0f);
    panels.append_panel(panel);
    lib_container_attach_widget(FieldMenuWindow::window_container, panel);
    first->init_resource_rectangle(58.0f, 16.0f, 0.0f, 0.0f, slot, MAIN_MENU_TEXT_SAVE, 0);
    second->init_resource_rectangle(58.0f, 48.0f, 0.0f, 0.0f, slot, MAIN_MENU_TEXT_LOAD, 0);

    if (!g_menu_runtime->manager->can_save)
    {
        first->set_tint(MENU_TINT_DISABLED);
    }

    lib_container_attach_widget(FieldMenuWindow::window_container, first);
    lib_container_attach_widget(FieldMenuWindow::window_container, second);
    texts.append_text(first);
    texts.append_text(second);
    marker = new (1948, g_ctopview_cpp_name) FieldGridUnderline;
    marker->init_grid_underline(grid, MENU_TINT_HIGHLIGHT, 58.0f, 16.0f, 72.0f, 1.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, marker);
    markers.append_marker(marker);
    grid->set_grid_dimensions(1, 2);
    grid->set_grid_spacing(0.0f, 32.0f);
    grid->layout = 0;

    if (!g_menu_runtime->manager->can_save)
    {
        grid->position_grid(1, 184.0f, 364.0f);
        marker->move_grid_underline(1, 72.0f);
    }
    else
    {
        grid->position_grid(0, 184.0f, 364.0f);
    }

    grids.append_grid(grid);
    cursor->snap_grid_to(CURSOR_PARK_POSITION, CURSOR_PARK_POSITION);
    cursor->draws_enabled = 0;
    grids.append_grid(cursor);
    return static_cast<u8>(create_resource_displays()) != 0;
}

FieldCardChoiceWindow::~FieldCardChoiceWindow()
{
}

/**
 * @brief Move the list indicator by one step, clamped to 0..100, and swap the labels at the ends.
 * @param direction Positive to step back, otherwise to step forward.
 */
void FieldMainMenuHelpWindow::scroll(float direction)
{
    if (direction > 0.0f)
    {
        position -= step;
    }
    else
    {
        position += step;
    }

    if (position < 0.0f)
    {
        position = 0.0f;
    }

    if (position > 100.0f)
    {
        position = 100.0f;
    }

    scroll_bar->set_position(position);

    if (position < 10.0f)
    {
        lib_text_set_resource(upper_label, get_resource_slot(), MENU_TEXT_ARROW_UP_OFF, 0);
    }
    else if (position > 40.0f)
    {
        lib_text_set_resource(lower_label, get_resource_slot(), MENU_TEXT_ARROW_DOWN_OFF, 0);
    }
    else
    {
        lib_text_set_resource(upper_label, get_resource_slot(), MENU_TEXT_ARROW_UP, 0);
        lib_text_set_resource(lower_label, get_resource_slot(), MENU_TEXT_ARROW_DOWN, 0);
    }
}

/** @brief Hold the help line at its start position for 120 frames, then scroll it left and wrap it around. */
void FieldMainMenuHelpWindow::update()
{
    LibTextWidget* label = text;
    float x = label->rect.x;
    float y = label->rect.y;
    float w = label->rect.width;
    float h = label->rect.height;

    if (!scrolling)
    {
        label->set_rect(start_x, y, w, h);
        timer++;

        if (timer > 120.0f)
        {
            timer = 0;
            scrolling = 1;
        }

        return;
    }

    x -= 108.0f * g_frame_seconds;

    if (x < left - width * 24)
    {
        x = 2.0f + (left + span);
    }

    label->set_rect(x, y, w, h);
}

/**
 * @brief Show a help line and restart its scrolling.
 * @param text_key Message key; keys outside the main menu's help and command keys are ignored.
 */
void FieldMainMenuHelpWindow::show_help(s32 text_key)
{
    if (text_key >= MAIN_MENU_TEXT_FIRST_HELP && text_key < MAIN_MENU_TEXT_FIRST_COMMAND + MAIN_MENU_ROW_COUNT)
    {
        scrolling = 0;
        timer = 0;
        lib_text_set_resource(text, get_resource_slot(), text_key, 0);
        width = text->func_004C6A40();
    }
}

/**
 * @brief Create the title, the help line, the clipped scrolling text and the list indicator.
 * @param slot Resource slot for the text.
 * @return One after creating the displays, or zero when an allocation fails.
 */
s32 FieldMainMenuHelpWindow::create_widgets(u32 slot)
{
    FieldMenuWindow::create_container(slot, 16.0f, 16.0f, 19);
    LibTextWidget* title = new (1743, g_ctopview_cpp_name) LibTextWidget;
    LibTextWidget* help = new (1744, g_ctopview_cpp_name) LibTextWidget;
    title->init_resource_rectangle(16.0f, 6.0f, 0.0f, 0.0f, slot, MAIN_MENU_TEXT_TITLE, 0);
    lib_container_attach_widget(FieldMenuWindow::window_container, title);
    texts.append_text(title);
    help->init_resource_rectangle(36.0f, 40.0f, 0.0f, 0.0f, slot, MAIN_MENU_TEXT_HELP_START, 0);
    help->set_scale(0.65f, 0.65f);
    lib_container_attach_widget(FieldMenuWindow::window_container, help);
    texts.append_text(help);
    title_width = lib_text_measure_bounds(title)->width;
    left = 18.0f + title_width;
    float margin = 32.0f;
    span = 640.0f - (16.0f + (left + margin));
    start_x = 24.0f + title_width;
    text = new (1761, g_ctopview_cpp_name) LibTextWidget;
    LibScissorWidget* clip = new (1762, g_ctopview_cpp_name) LibScissorWidget;
    LibScissorWidget* reset = new (1763, g_ctopview_cpp_name) LibScissorWidget;

    if (!text || !clip || !reset)
    {
        debug_report_error(1765, g_ctopview_cpp_name, 0xea6a, 0, 0, 0, 0);
        return 0;
    }

    lib_scissor_init_rectangle(clip, left, 0.0f, span, 56.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, clip);
    scissors.append_scissor(clip);
    text->init_resource_rectangle(start_x, 6.0f, 0.0f, 0.0f, slot, MAIN_MENU_TEXT_FIRST_HELP, 0);
    lib_container_attach_widget(FieldMenuWindow::window_container, text);
    texts.append_text(text);
    lib_scissor_init_reset(reset, 1);
    lib_container_attach_widget(FieldMenuWindow::window_container, reset);
    scissors.append_scissor(reset);
    show_help(MAIN_MENU_TEXT_FIRST_HELP);
    scroll_bar = new (1788, g_ctopview_cpp_name) LibListIndicator;
    upper_label = new (1789, g_ctopview_cpp_name) LibTextWidget;
    lower_label = new (1790, g_ctopview_cpp_name) LibTextWidget;

    if (!scroll_bar || !upper_label || !lower_label)
    {
        debug_report_error(1792, g_ctopview_cpp_name, 0xea6a, 0, 0, 0, 0);
        return 0;
    }

    step = 100.0f / 6.0f;
    position = 0.0f;
    float right = left + span;
    upper_label->init_resource_rectangle(right - 12.0f, 44.0f, 0.0f, 0.0f, slot, MENU_TEXT_ARROW_UP_OFF, 0);
    lower_label->init_resource_rectangle(right - 12.0f, 370.0f, 0.0f, 0.0f, slot, MENU_TEXT_ARROW_DOWN, 0);
    lib_container_attach_widget(FieldMenuWindow::window_container, upper_label);
    lib_container_attach_widget(FieldMenuWindow::window_container, lower_label);
    texts.append_text(upper_label);
    texts.append_text(lower_label);
    upper_label->set_scale(1.1f, 1.1f);
    lower_label->set_scale(1.1f, 1.1f);
    party_focused = 0;
    upper_label->visible = 0;
    lower_label->visible = 0;
    lib_list_indicator_init(scroll_bar, right, 68.0f, 328.0f, 3.0f * step, position);
    lib_container_attach_widget(FieldMenuWindow::window_container, scroll_bar);
    return 1;
}

FieldMainMenuHelpWindow::~FieldMainMenuHelpWindow()
{
}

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

    u8 blink;
    s32 last_second;
    FieldDuration* duration;
};

/** Positions of the clock's blinking separators in the info window's texts, after the three labels. */
enum FieldInfoWindowText
{
    INFO_TEXT_HOURS_SEPARATOR = 3,
    INFO_TEXT_MINUTES_SEPARATOR = 4
};

/**
 * @brief Decode the settings' play time when the settings block passes its checksum.
 * @param settings System settings.
 * @return The decoded play time, or zero when the checksum fails.
 */
static inline u32 checked_play_time(LibSystemSettings* settings)
{
    if (settings->checksum != lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        return 0;
    }

    return settings->encoded_play_time ^ LIB_RECORD_XOR_WORD;
}

/**
 * @brief Decode the settings' fol when the settings block passes its checksum.
 * @param settings System settings.
 * @return The decoded fol, or zero when the checksum fails.
 */
static inline u32 checked_fol(LibSystemSettings* settings)
{
    if (settings->checksum != lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        return 0;
    }

    return settings->encoded_fol ^ LIB_RECORD_XOR_WORD;
}

/**
 * @brief Decode the settings' encounter count when the settings block passes its checksum.
 * @param settings System settings.
 * @return The decoded count, or zero when the checksum fails.
 */
static inline s32 checked_encounters(LibSystemSettings* settings)
{
    if (settings->checksum != lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        return 0;
    }

    return settings->encoded_encounters ^ LIB_RECORD_XOR_WORD;
}

/** @brief Refresh the numbers and blink the clock separators once a second. */
void FieldMainMenuInfoWindow::update()
{
    if (static_cast<FieldMenuWindow*>(g_menu_runtime->manager->controller->get_focus_window())->is_input_locked() == 1)
    {
        return;
    }

    duration->set_unk00(checked_play_time(g_field_context_ref->settings_record));
    duration->set_seconds(duration->get_play_seconds());
    u32 hours = duration->hour_digit(0);
    LibNumberWidget* number = static_cast<LibNumberWidget*>(static_cast<FieldListNode*>(number_node_at(&numbers, 0))->value);
    number->numeric_value = hours;
    number->needs_redraw = 1;
    u32 minutes_tens = duration->minute_digit(2);
    number = static_cast<LibNumberWidget*>(static_cast<FieldListNode*>(number_node_at(&numbers, 1))->value);
    number->numeric_value = minutes_tens;
    number->needs_redraw = 1;
    u32 minutes_units = duration->minute_digit(1);
    number = static_cast<LibNumberWidget*>(static_cast<FieldListNode*>(number_node_at(&numbers, 2))->value);
    number->numeric_value = minutes_units;
    number->needs_redraw = 1;
    u32 seconds_tens = duration->second_digit(2);
    number = static_cast<LibNumberWidget*>(static_cast<FieldListNode*>(number_node_at(&numbers, 3))->value);
    number->numeric_value = seconds_tens;
    number->needs_redraw = 1;
    u32 seconds_units = duration->second_digit(1);
    number = static_cast<LibNumberWidget*>(static_cast<FieldListNode*>(number_node_at(&numbers, 4))->value);
    number->numeric_value = seconds_units;
    number->needs_redraw = 1;
    LibSystemSettings* settings = g_field_context_ref->settings_record;
    u32 fol = checked_fol(settings);
    number = static_cast<LibNumberWidget*>(static_cast<FieldListNode*>(number_node_at(&numbers, 5))->value);
    number->numeric_value = fol;
    number->needs_redraw = 1;
    u32 counter = checked_encounters(settings);
    number = static_cast<LibNumberWidget*>(static_cast<FieldListNode*>(number_node_at(&numbers, 6))->value);
    number->numeric_value = counter;
    number->needs_redraw = 1;
    s32 second = duration->second_digit(0);

    if (second != last_second)
    {
        FieldListNode* node = static_cast<FieldListNode*>(text_node_at(&texts, INFO_TEXT_HOURS_SEPARATOR));
        static_cast<LibWidget*>(node->value)->visible = 1;
        node = static_cast<FieldListNode*>(text_node_at(&texts, INFO_TEXT_MINUTES_SEPARATOR));
        static_cast<LibWidget*>(node->value)->visible = 1;
        blink = 0;
    }
    else if (blink < 30)
    {
        FieldListNode* node = static_cast<FieldListNode*>(text_node_at(&texts, INFO_TEXT_HOURS_SEPARATOR));
        static_cast<LibWidget*>(node->value)->visible = 1;
        node = static_cast<FieldListNode*>(text_node_at(&texts, INFO_TEXT_MINUTES_SEPARATOR));
        static_cast<LibWidget*>(node->value)->visible = 1;
    }
    else
    {
        FieldListNode* node = static_cast<FieldListNode*>(text_node_at(&texts, INFO_TEXT_HOURS_SEPARATOR));
        static_cast<LibWidget*>(node->value)->visible = 0;
        node = static_cast<FieldListNode*>(text_node_at(&texts, INFO_TEXT_MINUTES_SEPARATOR));
        static_cast<LibWidget*>(node->value)->visible = 0;

        if (blink >= 60)
        {
            blink = 0;
        }
    }

    last_second = second;
    blink++;
}

/**
 * @brief Create the panel, the labels and icons, the play time digits, the fol and the encounter count.
 * @param slot Resource slot for the text.
 * @return One after creating the displays, or zero when an allocation fails.
 */
s32 FieldMainMenuInfoWindow::create_widgets(u32 slot)
{
    FieldMenuWindow::create_container(slot, 16.0f, 416.0f, 8);
    LibPanel* panel = new (1546, g_ctopview_cpp_name) LibPanel;
    duration = new (1547, g_ctopview_cpp_name) FieldDuration;

    if (!panel || !duration)
    {
        debug_report_error(1549, g_ctopview_cpp_name, 0xea6a, 0, 0, 0, 0);
        return 0;
    }

    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 608.0f, 48.0f, 88.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, panel);

    for (s32 i = 0; i < 3; i++)
    {
        LibTextWidget* label = new (1560, g_ctopview_cpp_name) LibTextWidget;

        if (!label)
        {
            debug_report_error(1562, g_ctopview_cpp_name, 0xea6a, 0, 0, 0, 0);
            return 0;
        }

        float x = 200.0f * i;
        label->init_resource_rectangle(16.0f + x, 12.0f, 0.0f, 0.0f, slot, i + MAIN_MENU_TEXT_FIRST_INFO_LABEL, 0);
        label->set_tint(MENU_TINT_LABEL);
        lib_container_attach_widget(FieldMenuWindow::window_container, label);
        texts.append_text(label);
        label->set_scale(0.95f, 0.95f);
        label->visible = 0;
        FieldImageResourceWidget* display = new (1571, g_ctopview_cpp_name) FieldImageResourceWidget;

        if (!display)
        {
            return 0;
        }

        display->image_buffer = field_get_aligned_allocation(g_menu_runtime->buffers, 0);
        display->image_slot = 0;

        switch (i)
        {
        case 0:
            display->init_image_display(12.0f + x, 12.0f, field_find_resource_record(g_menu_runtime->buffers, MENU_IMAGE_TIME));
            break;
        case 1:
            display->init_image_display(12.0f + x, 12.0f, field_find_resource_record(g_menu_runtime->buffers, MENU_IMAGE_FOL));
            break;
        case 2:
            display->init_image_display(12.0f + x, 12.0f, field_find_resource_record(g_menu_runtime->buffers, MENU_IMAGE_ENCOUNTERS));
            break;
        }

        lib_container_attach_widget(FieldMenuWindow::window_container, display);
    }

    for (s32 i = 0; i < 2; i++)
    {
        LibTextWidget* separator = new (1601, g_ctopview_cpp_name) LibTextWidget;

        if (!separator)
        {
            debug_report_error(1603, g_ctopview_cpp_name, 0xea6a, 0, 0, 0, 0);
            return 0;
        }

        if (i == 0)
        {
            separator->init_resource_rectangle(99.0f, 10.0f, 0.0f, 0.0f, slot, MENU_TEXT_SEPARATOR, 0);
        }
        else
        {
            separator->init_resource_rectangle(141.0f, 10.0f, 0.0f, 0.0f, slot, MENU_TEXT_SEPARATOR, 0);
        }

        lib_container_attach_widget(FieldMenuWindow::window_container, separator);
        texts.append_text(separator);
        separator->set_scale(0.95f, 0.95f);
    }

    duration->set_unk00(checked_play_time(g_field_context_ref->settings_record));
    duration->set_seconds(duration->get_play_seconds());

    for (s32 i = 0; i < 5; i++)
    {
        LibNumberWidget* digit = new (1615, g_ctopview_cpp_name) LibNumberWidget;

        if (!digit)
        {
            debug_report_error(1617, g_ctopview_cpp_name, 0xea6a, 0, 0, 0, 0);
            return 0;
        }

        switch (i)
        {
        case 0:
            lib_numeric_widget_init_rectangle(digit, duration->hour_digit(0), 0, 0, 50.0f, 12.0f, 42.0f, 24.0f);
            break;
        case 1:
            lib_numeric_widget_init_rectangle(digit, duration->minute_digit(2), 0, 0, 106.0f, 12.0f, 14.0f, 24.0f);
            break;
        case 2:
            lib_numeric_widget_init_rectangle(digit, duration->minute_digit(1), 0, 0, 120.0f, 12.0f, 14.0f, 24.0f);
            break;
        case 3:
            lib_numeric_widget_init_rectangle(digit, duration->second_digit(2), 0, 0, 148.0f, 12.0f, 14.0f, 24.0f);
            break;
        case 4:
            lib_numeric_widget_init_rectangle(digit, duration->second_digit(1), 0, 0, 162.0f, 12.0f, 14.0f, 24.0f);
            break;
        }

        lib_container_attach_widget(FieldMenuWindow::window_container, digit);
        numbers.append_number(digit);
        digit->set_scale(0.95f, 0.95f);
    }

    LibNumberWidget* fol = new (1644, g_ctopview_cpp_name) LibNumberWidget;

    if (!fol)
    {
        debug_report_error(1646, g_ctopview_cpp_name, 0xea6a, 0, 0, 0, 0);
        return 0;
    }

    lib_numeric_widget_init_rectangle(fol, checked_fol(g_field_context_ref->settings_record), slot, 0, 250.0f, 12.0f,
                                      126.0f, 24.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, fol);
    numbers.append_number(fol);
    fol->set_scale(0.95f, 0.95f);
    LibNumberWidget* counter = new (1654, g_ctopview_cpp_name) LibNumberWidget;

    if (!counter)
    {
        debug_report_error(1656, g_ctopview_cpp_name, 0xea6a, 0, 0, 0, 0);
        return 0;
    }

    lib_numeric_widget_init_rectangle(counter, checked_encounters(g_field_context_ref->settings_record), slot, 0, 450.0f, 12.0f, 126.0f, 24.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, counter);
    numbers.append_number(counter);
    counter->set_scale(0.95f, 0.95f);
    return 1;
}

FieldMainMenuInfoWindow::~FieldMainMenuInfoWindow()
{
    if (duration)
    {
        delete duration;
        duration = 0;
    }
}

/**
 * @brief Cancel the window, remembering the selection, and give the input back to the command window.
 * @return Zero while stepping, otherwise two.
 */
u8 FieldMainMenuPartyWindow::on_cancel()
{
    if (stepping)
    {
        return 0;
    }

    selected = stepper->value;
    selected_index = stepper->index;
    static_cast<FieldMenuWindow*>(get_parent_window())->on_focus_returned();
    set_lists_visible(0, WINDOW_LIST_GRIDS);
    FieldMenuController* windows = g_menu_runtime->manager->controller;
    windows->set_focus_window(get_parent_window());
    static_cast<FieldMenuWindow*>(get_parent_window())->get_container()->set_codes_and_z(9, 0, 0.0f, 0, 0);
    static_cast<FieldMenuWindow*>(static_cast<FieldMenuWindow*>(get_parent_window())->get_parent_window())->get_container()->set_codes_and_z(9, 0, 0.0f, 0, 0);
    return 2;
}

/**
 * @brief Confirm the selected character and open the skill, equipment or status menu for them.
 * @return Zero while stepping, three for an empty slot, otherwise one.
 */
u8 FieldMainMenuPartyWindow::on_confirm()
{
    if (stepping)
    {
        return 0;
    }

    selected = stepper->value;

    if (!static_cast<u8>(character_ids[selected]))
    {
        return 3;
    }

    g_menu_runtime->manager->selected_character = selected;

    switch (command_row)
    {
    case MAIN_MENU_EQUIPMENT:
        set_state(FIELD_MENU_EQUIP, FIELD_MENU_KEEP_ARGUMENT);
        break;
    case MAIN_MENU_STATUS:
        set_state(FIELD_MENU_STATUS, FIELD_MENU_KEEP_ARGUMENT);
        break;
    case MAIN_MENU_SYMBOLOGY:
        set_state(FIELD_MENU_SKILL, skill_menu_argument);
        break;
    }

    return 1;
}

/** @brief Step the selection down unless a step is already running, scrolling the panels at the bottom edge. */
void FieldMainMenuPartyWindow::on_down_repeat()
{
    if (stepping)
    {
        return;
    }

    if (stepper->value == PARTY_RECORD_COUNT - 1)
    {
        return;
    }

    s16 result = stepper->process_direction(1);

    if (result == 1)
    {
        return;
    }

    // TODO: guessed shape; the empty branch keeps the repeated compare against 1 the original has.
    if (result == 1)
    {
    }
    else if (result == 3)
    {
        stepping = 1;
        velocity = -step;
        scroll_row++;
    }
}

/** @brief Step the selection up unless a step is already running, scrolling the panels at the top edge. */
void FieldMainMenuPartyWindow::on_up_repeat()
{
    if (stepping)
    {
        return;
    }

    if (!stepper->value)
    {
        return;
    }

    s16 result = stepper->process_direction(0);

    if (result == 1)
    {
        return;
    }

    // TODO: guessed shape; the empty branch keeps the repeated compare against 1 the original has.
    if (result == 1)
    {
    }
    else if (result == 2)
    {
        stepping = 1;
        velocity = step;
        scroll_row--;
    }
}

/**
 * @brief Set a clip widget's rectangle and mark it for redrawing.
 * @param clip Clip widget.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Clip width.
 * @param height Clip height.
 */
static inline void set_clip_rect(LibScissorWidget* clip, float x, float y, float width, float height)
{
    clip->rect.x = x;
    clip->rect.y = y;
    clip->rect.width = width;
    clip->rect.height = height;
    clip->unk50 = 0;
    clip->needs_redraw = 1;
}

/**
 * @brief Set a clip widget's rectangle to three rows of the given step and mark it for redrawing.
 * @param clip Clip widget.
 * @param y Vertical position.
 * @param width Clip width.
 * @param step Row step.
 */
static inline void set_clip_rows(LibScissorWidget* clip, float y, float width, float step)
{
    clip->rect.x = 0.0f;
    clip->rect.y = y;
    clip->rect.width = width;
    clip->rect.height = 3.0f * step;
    clip->unk50 = 0;
    clip->needs_redraw = 1;
}

/** @brief Pulse the character markers, show the ticker labels while focused, and run the list step. */
void FieldMainMenuPartyWindow::update()
{
    for (s32 i = 0; i < PARTY_STATUS_ICON_COUNT; i++)
    {
        FieldImageResourceWidget* marker = status_icons[i];

        if (marker)
        {
            float brightness = icon_brightness;
            marker->animation.red = brightness;
            marker->animation.green = brightness;
            marker->animation.blue = brightness;
            marker->needs_redraw = 1;

            if (brightening)
            {
                icon_brightness += 0.2f;

                if (icon_brightness > MENU_ALPHA_FULL)
                {
                    brightening = 0;
                }
            }
            else
            {
                icon_brightness -= 0.2f;

                if (icon_brightness < MENU_ALPHA_DIM)
                {
                    brightening = 1;
                }
            }
        }
    }

    FieldMainMenuHelpWindow* ticker = help_window;

    if (ticker->party_focused == 1)
    {
        ticker->party_focused = 0;
        ticker->upper_label->visible = 0;
        ticker->lower_label->visible = 0;
    }

    if (g_menu_runtime->manager->controller->get_focus_window() != this)
    {
        return;
    }

    ticker = help_window;

    if (!ticker->party_focused)
    {
        ticker->party_focused = 1;
        ticker->upper_label->visible = 0;
        ticker->lower_label->visible = 0;
    }

    set_lists_visible(1, WINDOW_LIST_GRIDS);

    if (!stepping)
    {
        return;
    }

    if (!stepping)
    {
        return;
    }

    LibCallbackTransform& transform = *FieldMenuWindow::window_container;
    float distance = 16.0f;
    float x = transform.translation.x;
    float y = transform.translation.y;

    if (velocity > 0.0f)
    {
        y += distance;
    }
    else
    {
        y -= distance;
    }

    transform.set_position(x, y);

    if (velocity < 0.0f)
    {
        distance *= -1.0f;
    }

    step_frames++;

    distance = distance >= 0.0f ? distance : -distance;
    float speed = velocity >= 0.0f ? velocity : -velocity;

    if (step_frames >= static_cast<u16>(speed / distance))
    {
        help_window->scroll(velocity);
        stepping = 0;
        velocity = 0.0f;
        step_frames = 0;
        set_clip_rows(clip, step * scroll_row, row_width, step);
    }
    else
    {
        set_clip_rect(clip, 0.0f, 78.0f - y, row_width, 3.0f * step);
    }
}

/** Allocation slots of the menu's images besides the shared icon slot 0 and the character portrait slots. */
enum FieldMenuImageSlot
{
    MENU_SLOT_STRIP = 9,
    MENU_SLOT_BANNER = 10,
    MENU_SLOT_DOWN_PORTRAITS = 0x30
};

/**
 * @brief Set both drawing scales of a resource display to one value and mark it for redraw.
 * @param display Resource display.
 * @param scale Horizontal and vertical scale.
 */
static inline void set_display_scale(FieldImageResourceWidget* display, float scale)
{
    display->animation.scale_y = scale;
    display->animation.scale_x = scale;
    display->needs_redraw = 1;
}

/**
 * @brief Set a resource display's horizontal and vertical drawing scales and mark it for redraw.
 * @param display Resource display.
 * @param x Horizontal scale.
 * @param y Vertical scale.
 */
static inline void set_display_scale(FieldImageResourceWidget* display, float x, float y)
{
    display->animation.scale_x = x;
    display->animation.scale_y = y;
    display->needs_redraw = 1;
}

/**
 * @brief Read a record's flags when the flags and experience pass their checksum.
 * @param record Character record.
 * @return Flags, or five for a failed checksum.
 */
static inline s32 character_flags(const LibCharacterRecord* record)
{
    if (record->flags_experience_checksum != flags_experience_checksum(record))
    {
        return CHARACTER_STATUS_DOWN | CHARACTER_STATUS_04;
    }

    return record->encoded_flags ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Create the row stepper and place it at the middle of the first row.
 * @param window Window that owns the stepper.
 * @return True unless the allocation failed.
 */
static inline bool create_stepper(FieldMainMenuPartyWindow* window)
{
    float y = 78.0f + window->step / 2.0f;
    window->stepper = new (1366, g_ctopview_cpp_name) FieldSteppedGridSelector;

    if (!window->stepper)
    {
        return false;
    }

    window->stepper->set_grid_dimensions(1, 3);
    window->stepper->set_grid_spacing(0.0f, window->step);
    window->stepper->layout = 0;
    window->stepper->wrap = 0;
    window->stepper->configure_stepper(0, PARTY_RECORD_COUNT, 204.0f, y);
    window->stepper->step = 1;
    window->steppers.append_stepper(window->stepper);
    return true;
}

// TODO: Only matches at optimization level 4; I don't know what the rest of the file does differently.
#pragma push
#pragma optimization_level 4
/**
 * @brief Create a panel for every party slot: the portrait, name, labels, level, experience, HP, MP, gauge and status
 * icons, or the empty text, then the row stepper.
 * @param slot Resource slot for the text.
 * @return One after creating the displays, or zero when an allocation fails.
 */
s32 FieldMainMenuPartyWindow::create_widgets(u32 slot)
{
    if (load_characters() == 0)
    {
        return 0;
    }

    row_width = 436.0f;
    step = 112.0f;
    FieldMenuWindow::create_container(slot, 172.0f, 78.0f, 10);
    clip = new (1083, g_ctopview_cpp_name) LibScissorWidget;
    LibScissorWidget* reset = new (1084, g_ctopview_cpp_name) LibScissorWidget;

    if (!clip || !reset)
    {
        debug_report_error(1086, g_ctopview_cpp_name, 0xea6a, 0, 0, 0, 0);
        return 0;
    }

    lib_scissor_init_rectangle(clip, 0.0f, 0.0f, row_width, 3.0f * step);
    lib_container_attach_widget(FieldMenuWindow::window_container, clip);

    for (s32 row = 0; row < PARTY_RECORD_COUNT; row++)
    {
        LibPanel* panel = new (1098, g_ctopview_cpp_name) LibPanel;

        if (!panel)
        {
            debug_report_error(1100, g_ctopview_cpp_name, 0xea6a, 0, 0, 0, 0);
            return 0;
        }

        lib_panel_init_rectangle(panel, 0, 0.0f, step * row, row_width, step, 88.0f);
        lib_container_attach_widget(FieldMenuWindow::window_container, panel);
        panels.append_panel(panel);
        s32 id = lib_character_id(&records[row]);

        if (records[row].stat_limit_type == 0 && id != 0)
        {
            FieldImageResourceWidget* portrait = new (1139, g_ctopview_cpp_name) FieldImageResourceWidget;
            void* allocation;

            if (character_flags(&records[row]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_04))
            {
                allocation = field_get_aligned_allocation(g_menu_runtime->buffers, (u8)(id + MENU_SLOT_DOWN_PORTRAITS));
            }
            else
            {
                allocation = field_get_aligned_allocation(g_menu_runtime->buffers, (u8)id);
            }

            FieldResourceRecord* record = field_find_resource_record(g_menu_runtime->buffers, MENU_IMAGE_PORTRAIT);
            portrait->image_buffer = allocation;
            portrait->image_slot = id;
            portrait->init_image_display(18.0f, 16.0f + step * row, record);
            lib_container_attach_widget(FieldMenuWindow::window_container, portrait);
            LibStringLabel* name = new (1155, g_ctopview_cpp_name) LibStringLabel;
            name->init_text_rectangle(94.0f, 18.0f + step * row, 192.0f * 0.85f, 24.0f * 0.85f, record_inputs[row].character_name, 0);
            name->set_horizontal_align(0);
            name->set_vertical_align(1);
            name->set_scale(0.85f, 0.85f);
            lib_container_attach_widget(FieldMenuWindow::window_container, name);
            string_labels.append_string_label(name);

            if (character_flags(&records[row]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_04))
            {
                name->set_tint(MENU_TINT_RED);
            }

            for (s32 i = 0; i < 6; i++)
            {
                LibTextWidget* label = new (1167, g_ctopview_cpp_name) LibTextWidget;

                if (!label)
                {
                    debug_report_error(1169, g_ctopview_cpp_name, 0xea6a, 0, 0, 0, 0);
                    return 0;
                }

                label->set_scale(0.95f, 0.95f);

                switch (i)
                {
                case 0:
                    label->init_resource_rectangle(94.0f, 50.0f + step * row, 0.0f, 0.0f, slot, MAIN_MENU_TEXT_LEVEL, 0);
                    break;
                case 1:
                    label->init_resource_rectangle(94.0f, 78.0f + step * row, 0.0f, 0.0f, slot, MAIN_MENU_TEXT_NEXT, 0);
                    break;
                case 2:
                    label->init_resource_rectangle(264.0f, 50.0f + step * row, 0.0f, 0.0f, slot, MAIN_MENU_TEXT_HP, 0);
                    break;
                case 3:
                    label->init_resource_rectangle(264.0f, 78.0f + step * row, 0.0f, 0.0f, slot, MAIN_MENU_TEXT_MP, 0);
                    break;
                case 4:
                    label->init_resource_rectangle(358.0f, 50.0f + step * row, 0.0f, 0.0f, slot, MENU_TEXT_SLASH, 0);
                    break;
                case 5:
                    label->init_resource_rectangle(358.0f, 78.0f + step * row, 0.0f, 0.0f, slot, MENU_TEXT_SLASH, 0);
                    break;
                }

                label->set_tint(MENU_TINT_LABEL);
                lib_container_attach_widget(FieldMenuWindow::window_container, label);
                texts.append_text(label);
            }

            lib_character_recalculate_stats(&records[row], &record_inputs[row], 0, -1);
            s32 level = lib_character_level(&records[row]);
            LibNumberWidget* level_number = new (1204, g_ctopview_cpp_name) LibNumberWidget;
            LibNumberWidget* hp_number = new (1205, g_ctopview_cpp_name) LibNumberWidget;
            LibNumberWidget* max_hp_number = new (1206, g_ctopview_cpp_name) LibNumberWidget;
            LibNumberWidget* mp_number = new (1207, g_ctopview_cpp_name) LibNumberWidget;
            LibNumberWidget* max_mp_number = new (1208, g_ctopview_cpp_name) LibNumberWidget;
            LibNumberWidget* next_number = 0;
            LibTextWidget* next_text = 0;

            if (level == 255)
            {
                next_text = new (1212, g_ctopview_cpp_name) LibTextWidget;
            }
            else
            {
                next_number = new (1214, g_ctopview_cpp_name) LibNumberWidget;
            }

            if (!name || !level_number || !hp_number || !max_hp_number || !mp_number || !max_mp_number || (!next_number && !next_text))
            {
                debug_report_error(1217, g_ctopview_cpp_name, 0xea6a, 0, 0, 0, 0);
                return 0;
            }

            level_number->set_scale(0.95f, 0.95f);
            hp_number->set_scale(0.95f, 0.95f);
            max_hp_number->set_scale(0.95f, 0.95f);
            mp_number->set_scale(0.95f, 0.95f);
            max_mp_number->set_scale(0.95f, 0.95f);

            if (next_number)
            {
                next_number->set_scale(0.95f, 0.95f);
            }

            if (next_text)
            {
                next_text->set_scale(0.95f, 0.95f);
            }

            lib_numeric_widget_init_rectangle(level_number, level, 0, 0, 150.0f, 50.0f + step * row, 108.0f, 22.8f);
            lib_container_attach_widget(FieldMenuWindow::window_container, level_number);
            s32 total = 0;
            LibExperienceTable* table = new (1235, g_ctopview_cpp_name) LibExperienceTable;
            s32 needed = lib_experience_needed(table, level + 1, &records[row], &total);

            if (level < 255)
            {
                lib_numeric_widget_init_rectangle(next_number, needed, 0, 0, 150.0f, 78.0f + step * row, 108.0f, 22.8f);
                lib_container_attach_widget(FieldMenuWindow::window_container, next_number);
            }
            else
            {
                next_text->init_resource_rectangle(150.0f, 78.0f + step * row, 108.0f, 22.8f, slot, MAIN_MENU_TEXT_MAX, 0);
                next_text->set_tint(MENU_TINT_GREEN);
                lib_container_attach_widget(FieldMenuWindow::window_container, next_text);
            }

            if (table)
            {
                delete table;
            }

            s32 hp = character_hp(&records[row]);
            lib_numeric_widget_init_rectangle(hp_number, hp, 0, 0, 296.0f, 50.0f + step * row, 60.0f, 22.8f);
            lib_container_attach_widget(FieldMenuWindow::window_container, hp_number);

            if (hp == 0)
            {
                hp_number->set_tint(MENU_TINT_RED);
            }

            s32 max_hp = character_max_hp(&records[row]);
            lib_numeric_widget_init_rectangle(max_hp_number, max_hp, 0, 0, 368.0f, 50.0f + step * row, 60.0f, 22.8f);
            lib_container_attach_widget(FieldMenuWindow::window_container, max_hp_number);
            s32 mp = character_mp(&records[row]);
            lib_numeric_widget_init_rectangle(mp_number, mp, 0, 0, 296.0f, 78.0f + step * row, 60.0f, 22.8f);
            lib_container_attach_widget(FieldMenuWindow::window_container, mp_number);

            if (mp == 0)
            {
                mp_number->set_tint(MENU_TINT_RED);
            }

            s32 max_mp = character_max_mp(&records[row]);
            lib_numeric_widget_init_rectangle(max_mp_number, max_mp, 0, 0, 368.0f, 78.0f + step * row, 60.0f, 22.8f);
            lib_container_attach_widget(FieldMenuWindow::window_container, max_mp_number);
            level_number->set_horizontal_align(2);
            hp_number->set_horizontal_align(2);
            max_hp_number->set_horizontal_align(2);
            mp_number->set_horizontal_align(2);
            max_mp_number->set_horizontal_align(2);

            if (next_number)
            {
                next_number->set_horizontal_align(2);
            }

            if (next_text)
            {
                next_text->set_horizontal_align(2);
            }

            FieldStatusGauges* gauge = new (1271, g_ctopview_cpp_name) FieldStatusGauges;
            gauge->set_gauge_character(id, 0.0f, 0.0f);
            gauge->init_at_origin(1, 0, 0, 0.0f, 0.0f, 0.0f);
            gauge->set_gauge_origin(298.0f, 16.0f + (50.0f + step * row));
            gauge->row_spacing = 28.0f;
            gauge->allocate_packet(0x80);
            gauge->FieldPacketBuilder::parent_container = FieldMenuWindow::window_container;
            gauge->set_scissor(172, 78, (s32)row_width, (s32)(3.0f * step));
            lib_queue_display_object(g_field_runtime, gauge);
            objects.append_gauge(gauge);
            void* icons = field_get_aligned_allocation(g_menu_runtime->buffers, 0);
            s32 count = 0;

            for (s32 i = 0; i < 3; i++)
            {
                FieldImageResourceWidget* icon = new (1293, g_ctopview_cpp_name) FieldImageResourceWidget;
                icon->image_buffer = icons;
                icon->image_slot = 0;

                switch (i)
                {
                case 0:
                    if (character_flags(&records[row]) & CHARACTER_STATUS_02)
                    {
                        record = field_find_resource_record(g_menu_runtime->buffers, MENU_IMAGE_STATUS_02);
                        set_display_scale(icon, 0.9f);
                        icon->init_image_display(332.0f + 32.0f * i, 16.0f + step * row, record);
                        status_icons[count++] = icon;
                    }

                    break;
                case 1:
                    if (character_flags(&records[row]) & CHARACTER_STATUS_POISON)
                    {
                        record = field_find_resource_record(g_menu_runtime->buffers, MENU_IMAGE_POISON);
                        set_display_scale(icon, 0.9f);
                        icon->init_image_display(332.0f + 32.0f * i, 16.0f + step * row, record);
                        status_icons[count++] = icon;
                    }

                    break;
                case 2:
                    if (character_flags(&records[row]) & CHARACTER_STATUS_04)
                    {
                        record = field_find_resource_record(g_menu_runtime->buffers, MENU_IMAGE_STATUS_04);
                        set_display_scale(icon, 0.9f);
                        icon->init_image_display(332.0f + 32.0f * i, 16.0f + step * row, record);
                        status_icons[count++] = icon;
                    }

                    break;
                case 3:
                    if (character_flags(&records[row]) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_04))
                    {
                        record = field_find_resource_record(g_menu_runtime->buffers, MENU_IMAGE_DOWN);
                        icon->init_image_display(94.0f, 16.0f + step * row, record);
                        set_display_scale(icon, 2.0f);
                        icon->draw_alpha = 96.0f;
                        icon->needs_redraw = 1;
                    }

                    break;
                }

                lib_container_attach_widget(FieldMenuWindow::window_container, icon);
            }
        }
        else
        {
            LibTextWidget* empty = new (1339, g_ctopview_cpp_name) LibTextWidget;

            if (!empty)
            {
                debug_report_error(1341, g_ctopview_cpp_name, 0xea6a, 0, 0, 0, 0);
                return 0;
            }

            empty->init_resource_rectangle(0.0f, step * row, row_width, step, slot, MAIN_MENU_TEXT_EMPTY, 0);
            empty->set_horizontal_align(1);
            empty->set_vertical_align(1);
            lib_container_attach_widget(FieldMenuWindow::window_container, empty);
            texts.append_text(empty);
        }
    }

    if (create_stepper(this) == false)
    {
        debug_report_error(1353, g_ctopview_cpp_name, 0xea6a, 0, 0, 0, 0);
        return 0;
    }

    set_lists_visible(0, WINDOW_LIST_GRIDS);
    lib_scissor_init_reset(reset, 1);
    lib_container_attach_widget(FieldMenuWindow::window_container, reset);
    scissors.append_scissor(reset);
    return 1;
}
#pragma pop

/**
 * @brief Find the character records and collect the ids of the filled party slots.
 * @return One when both resident record blocks exist; otherwise zero.
 */
u8 FieldMainMenuPartyWindow::load_characters()
{
    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    records = reinterpret_cast<LibCharacterRecord*>(resident_find_entry(table, RESIDENT_ENTRY_CHARACTER_RECORDS));
    record_inputs = reinterpret_cast<LibCharacterEquipment*>(resident_find_entry(table, RESIDENT_ENTRY_CHARACTER_EQUIPMENT));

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

/** @brief Release the listed gauges, reset the list, then run the base handler. */
void FieldMainMenuPartyWindow::destroy_window()
{
    FieldListObject* item = 0;

    while (take_gauge(&objects, &item))
    {
        item->release();
    }

    clear_gauges(&objects);
    FieldMenuWindow::destroy_window();
}

FieldMainMenuPartyWindow::~FieldMainMenuPartyWindow() {}

/** @brief Clear the window state. */
FieldMainMenuPartyWindow::FieldMainMenuPartyWindow()
{
    character_count = 0;
    records = 0;
    record_inputs = 0;
    memset(character_ids, 0, sizeof(character_ids));
    stepper = 0;
    step = 0.0f;
    row_width = 0;
    selected = 0;
    selected_index = 0;
    command_row = -1;
    skill_menu_argument = -1;
    stepping = 0;
    velocity = 0.0f;
    step_frames = 0;
    clip = 0;
    help_window = 0;
    scroll_row = 0;
    memset(unk10a, 0, sizeof(unk10a));
    unk108 = 0;

    for (s32 i = 0; i < PARTY_STATUS_ICON_COUNT; i++)
    {
        status_icons[i] = 0;
    }

    icon_brightness = MENU_ALPHA_FULL;
    brightening = 0;
}

/** @brief Light the selector again when a child window hands the input back. */
void FieldMainMenuCommandWindow::on_focus_returned()
{
    FieldSelectionWidget* marker = selector;

    if (marker != 0)
    {
        marker->alpha = MENU_ALPHA_FULL;
        marker->needs_redraw = 1;
    }
}

/**
 * @brief Highlight the selected row and dim the others, leaving a greyed-out Invention Info row alone.
 * @param selected Selected row index.
 */
void FieldMainMenuCommandWindow::highlight_row(s32 selected)
{
    s32 index = 0;
    FieldListNode* node = texts.head->next;

    if (underline)
    {
        underline->set_bright_color(MENU_TINT_HIGHLIGHT);
    }

    for (; node; node = node->next, index++)
    {
        LibDrawWidget* row = static_cast<LibDrawWidget*>(node->value);

        if (index == selected)
        {
            if ((index == MAIN_MENU_INVENTION_INFO && this->invention_info_mode == INVENTION_INFO_NO_SIGNAL) ||
                (index == MAIN_MENU_INVENTION_INFO && invention_info_mode == INVENTION_INFO_DISABLED))
            {
                if (underline)
                {
                    underline->set_underline_target(static_cast<LibTextWidget*>(row));
                    underline->set_bright_color(MENU_TINT_DISABLED);
                }
            }
            else
            {
                if (underline)
                {
                    underline->set_underline_target(static_cast<LibTextWidget*>(row));
                }

                row->tint = MENU_TINT_HIGHLIGHT;
                row->needs_redraw = 1;
            }
        }
        else if ((index != MAIN_MENU_INVENTION_INFO || invention_info_mode != INVENTION_INFO_NO_SIGNAL) &&
                 (index != MAIN_MENU_INVENTION_INFO || invention_info_mode != INVENTION_INFO_DISABLED))
        {
            row->tint = MENU_TINT_NORMAL;
            row->needs_redraw = 1;
        }
    }
}

/**
 * @brief Close the menu.
 * @return Always 2.
 */
u8 FieldMainMenuCommandWindow::on_cancel()
{
    set_state(FIELD_MENU_CLOSE, FIELD_MENU_KEEP_ARGUMENT);
    return 2;
}

/**
 * @brief Set the marker's brightness and mark it active.
 * @param marker Marker to update.
 * @param value Brightness.
 */
static inline void set_marker_brightness(FieldSelectionWidget* marker, float value)
{
    marker->alpha = value;
    marker->needs_redraw = 1;
}

/**
 * @brief Put the selection cursor at a position without moving there, and mark it for redraw.
 * @param grid Selection cursor.
 * @param x Horizontal position.
 * @param y Vertical position.
 */
static inline void snap_cursor(LibSelectionCursor* grid, float x, float y)
{
    grid->position.x = x;
    grid->position.y = y;
    grid->arrived = 1;
    grid->geometry_dirty = 1;
}

/**
 * @brief Confirm the selected row: open the skill choice, the party window in the row's mode, the category list, or the notice window.
 * @return Zero while the marker isn't ready, three for an unavailable row, otherwise one.
 */
u8 FieldMainMenuCommandWindow::on_confirm()
{
    // TODO: guessed shape; only a bool local gives the game's materialised sltu/xori test.
    bool not_ready = !selector->arrived;

    if (not_ready == true)
    {
        return 0;
    }

    u8 selection = selector->get_selection();

    switch (selection)
    {
    case MAIN_MENU_SYMBOLOGY:
    {
        FieldSkillChoiceWindow* window = static_cast<FieldMainMenu*>(g_menu_runtime->manager->controller)->skill_window;
        set_marker_brightness(selector, MENU_ALPHA_DIM);
        window->show_choices(1);
        g_menu_runtime->manager->controller->set_focus_window(window);
        g_menu_runtime->manager->selected_command = selection;
        break;
    }
    case MAIN_MENU_EQUIPMENT:
    case MAIN_MENU_STATUS:
    {
        FieldMainMenuPartyWindow* party = static_cast<FieldMainMenuPartyWindow*>(static_cast<FieldMenuWindow*>(get_parent_window())->get_parent_window());
        party->command_row = selection;
        set_marker_brightness(selector, MENU_ALPHA_DIM);
        const LibPoint2& point = selector->position;
        FieldGridSelector* grid = g_menu_runtime->manager->controller->cursor_grid;
        snap_cursor(grid, point.x, point.y);
        snap_cursor(grid, 204.0f, 64.0f + (78.0f + 128.0f * party->selected_index));
        g_menu_runtime->manager->controller->park_cursor = 1;
        FieldMenuWindow::window_container->set_codes_and_z(0xB, 0, 0.0f, 0, 0);
        static_cast<FieldMenuWindow*>(get_parent_window())->get_container()->set_codes_and_z(0xB, 0, 0.0f, 0, 0);
        g_menu_runtime->manager->controller->set_focus_window(party);
        g_menu_runtime->manager->selected_command = selection;
        break;
    }
    case MAIN_MENU_INVENTION_INFO:
        if (invention_info_mode == INVENTION_INFO_HIDDEN)
        {
            return 3;
        }

        if (invention_info_mode == INVENTION_INFO_DISABLED)
        {
            return 3;
        }

        if (invention_info_mode == INVENTION_INFO_NO_SIGNAL)
        {
            if (controller)
            {
                notice_window = controller->notice_window;

                if (notice_window)
                {
                    set_marker_brightness(selector, MENU_ALPHA_DIM);
                    g_menu_runtime->manager->controller->set_focus_window(notice_window);
                    notice_window->set_lists_visible(1, WINDOW_LIST_ALL);
                    resident_sound_play(g_sound, 8, 0, 0, 0x7F, 0x40, 0);
                }

                return 0;
            }
        }
        else
        {
            g_menu_runtime->manager->ready = 0;
            set_state(FIELD_MENU_CLOSE, FIELD_MENU_KEEP_ARGUMENT);
            FieldInventionInfoEnter* loader = new FieldInventionInfoEnter;

            if (loader)
            {
                g_update_list->append_node(loader, -1);
            }
            else if (loader == 0)
            {
                debug_report_error(838, g_ctopview_cpp_name, 0x57, 0, 0, 0, 0);
                debug_show_errors(0);
            }
        }

        break;
    case MAIN_MENU_DICTIONARY:
        if (controller)
        {
            category_window = controller->category_window;

            if (category_window)
            {
                set_marker_brightness(selector, MENU_ALPHA_DIM);
                FieldDictionaryCategoryWindow* window = category_window;
                window->set_visible(1);
                highlight_category(window, window->selector->get_selection());
                g_menu_runtime->manager->controller->set_focus_window(category_window);
            }
        }

        break;
    default:
        set_input_locked(1);
        break;
    }

    return 1;
}

/**
 * @brief Snap a cursor to a position, then onto its grid's position, and show it.
 * @param cursor Selection cursor.
 * @param grid Grid the cursor belongs to.
 * @param from Starting position.
 */
static inline void open_cursor(LibSelectionCursor* cursor, FieldGridSelector* grid, const LibPoint2& from)
{
    snap_cursor(cursor, from.x, from.y);
    snap_cursor(cursor, grid->position.x, grid->position.y);
    cursor->draws_enabled = 1;
}

/**
 * @brief Open a choice window at a position under its owner and move its cursor onto the grid.
 * @param owner Window that opens it.
 * @param window Choice window.
 * @param point Position it opens from.
 */
template <class T>
static inline void open_choice_window(FieldMainMenuCommandWindow* owner, T* window, const LibPoint2& point)
{
    window->set_origin(point.x, point.y);
    window->create_widgets(owner->get_resource_slot());
    window->set_parent_window(owner);
    g_menu_runtime->manager->controller->add_child(window);
    g_menu_runtime->manager->controller->set_focus_window(window);
    open_cursor(window->cursor, window->grid, point);
    owner->set_input_locked(0);
}

/**
 * @brief Open a newly allocated choice window, unless the allocation failed.
 * @param owner Window that opens it.
 * @param window Choice window, or null.
 * @param point Position it opens from.
 */
template <class T>
static inline void open_new_choice_window(FieldMainMenuCommandWindow* owner, T* window, const LibPoint2& point)
{
    if (window == 0)
    {
        debug_report_error(753, g_ctopview_cpp_name, 0xEA6A, 0, 0, 0, 0);
        return;
    }

    window->set_origin(point.x, point.y);
    window->create_widgets(owner->get_resource_slot());
    window->set_parent_window(owner);
    g_menu_runtime->manager->controller->add_child(window);
    g_menu_runtime->manager->controller->set_focus_window(window);
    open_cursor(window->cursor, window->grid, point);
    owner->set_input_locked(0);
}

/**
 * @brief Light the owner's marker and get its position.
 * @param owner Window whose marker to light.
 * @return The marker's position.
 */
static inline const LibPoint2& light_marker(FieldMainMenuCommandWindow* owner)
{
    set_marker_brightness(owner->selector, MENU_ALPHA_DIM);
    return owner->selector->position;
}

/**
 * @brief While this is the focused window, follow the marker's row and open the row's choice window once it's
 * confirmed.
 */
void FieldMainMenuCommandWindow::update()
{
    if (g_menu_runtime->manager->controller->get_focus_window() != this)
    {
        return;
    }

    // TODO: guessed shape; only a bool local gives the game's materialised sltu/xori test.
    bool not_ready = !selector->arrived;

    if (not_ready)
    {
        return;
    }

    selected_row = selector->get_selection();

    if (selected_row != shown_row)
    {
        shown_row = selected_row;
        highlight_row(selected_row);
        FieldMenuWindow* help = static_cast<FieldMenuWindow*>(g_menu_runtime->manager->controller->get_help_window());

        if (help)
        {
            help->show_help(selected_row + MAIN_MENU_TEXT_FIRST_HELP);
        }

        s32 selected = selected_row;
        float width = 0.0f;
        s32 index = 0;

        for (FieldListNode* node = texts.head->next; node != 0; node = node->next, index++)
        {
            LibTextWidget* text = static_cast<LibTextWidget*>(node->value);

            if (index == selected)
            {
                width = lib_text_measure_bounds(text)->width;
                break;
            }
        }

        selected_width = width;
    }

    s16 selection = selector->get_selection();

    if (!is_input_locked())
    {
        return;
    }

    g_menu_runtime->manager->selected_command = selection;

    if (!selector->arrived)
    {
        return;
    }

    switch (selection)
    {
    case MAIN_MENU_ITEMS:
        set_state(FIELD_MENU_ITEM, FIELD_MENU_KEEP_ARGUMENT);
        break;
    case MAIN_MENU_CONFIG:
        set_state(FIELD_MENU_CONFIG, FIELD_MENU_KEEP_ARGUMENT);
        break;
    case MAIN_MENU_CARD:
    {
        if (g_menu_runtime->manager->controller->get_focus_window() != this)
        {
            return;
        }

        set_marker_brightness(selector, MENU_ALPHA_DIM);
        FieldCardChoiceWindow* window = new (726, g_ctopview_cpp_name) FieldCardChoiceWindow;

        if (window == 0)
        {
            debug_report_error(728, g_ctopview_cpp_name, 0xEA6A, 0, 0, 0, 0);
            return;
        }

        open_choice_window(this, window, selector->position);
        break;
    }
    case MAIN_MENU_TACTICS:
        if (g_menu_runtime->manager->controller->get_focus_window() != this)
        {
            return;
        }

        // TODO: guessed shape; the game reads the marker's position before the allocation but numbers it after.
        open_new_choice_window(this, new (751, g_ctopview_cpp_name) FieldTacticsChoiceWindow, light_marker(this));
        break;
    case MAIN_MENU_INVENTION_INFO:
        break;
    }
}

/**
 * @brief Show or hide every widget list.
 * @param flag Nonzero to show them.
 */
void FieldMainMenuCommandWindow::func_slotf8(u32 flag)
{
    FieldMenuWindow::set_lists_visible(flag, WINDOW_LIST_ALL);
}

/** @brief Move the selection down. */
void FieldMainMenuCommandWindow::on_down_repeat()
{
    move_selection(1);
}

/** @brief Move the selection up. */
void FieldMainMenuCommandWindow::on_up_repeat()
{
    move_selection(0);
}

/**
 * @brief Move the selection, jumping over the Invention Info row while it's hidden.
 * @param direction Zero moves up, one moves down.
 */
void FieldMainMenuCommandWindow::move_selection(u16 direction)
{
    if (is_input_locked())
    {
        return;
    }

    if (!selector)
    {
        return;
    }

    // TODO: guessed shape; only a bool local gives the game's materialised sltu/xori test.
    bool not_ready = !selector->arrived;

    if (not_ready)
    {
        return;
    }

    selected_row = selector->get_selection();

    if (selected_row == MAIN_MENU_DICTIONARY && direction == 1 && !invention_info_mode)
    {
        field_play_menu_sound(g_menu_runtime->manager, 0);
        selector->set_selection(MAIN_MENU_CARD);
        return;
    }

    if (selected_row == MAIN_MENU_CARD && direction == 0 && !invention_info_mode)
    {
        field_play_menu_sound(g_menu_runtime->manager, 0);
        selector->set_selection(MAIN_MENU_DICTIONARY);
        return;
    }

    if (selector->move_selection(direction) == 1)
    {
        return;
    }
}

/**
 * @brief Add the extra resource display that sits beside some rows.
 * @param window Window that owns the display.
 * @param buffers Resource buffers.
 * @param allocation Shared drawing allocation.
 * @param y Row position.
 * @param line Source line of the allocation.
 */
static inline void attach_row_extra(FieldMainMenuCommandWindow* window, FieldBufferSlots* buffers, void* allocation, float y, s32 line)
{
    FieldImageResourceWidget* extra = new (line, g_ctopview_cpp_name) FieldImageResourceWidget;
    extra->image_buffer = allocation;
    extra->image_slot = 0;
    extra->init_image_display(144.0f, y, field_find_resource_record(buffers, MENU_IMAGE_SUBMENU_MARK));
    lib_container_attach_widget(window->FieldMenuWindow::window_container, extra);
}

/**
 * @brief Get the window runtime's resource buffers.
 * @return The resource buffers.
 */
static inline FieldBufferSlots* window_buffers()
{
    return g_menu_runtime->buffers;
}

/**
 * @brief Create the icon for one row, plus the extra icon beside Symbology, Tactics, Dictionary and Card.
 * @param row Row index.
 * @param x Horizontal position.
 * @param y Row position.
 * @return One after creating the display, or zero when the allocation fails.
 */
s32 FieldMainMenuCommandWindow::create_row_display(s16 row, float x, float y)
{
    FieldImageResourceWidget* display = new (554, g_ctopview_cpp_name) FieldImageResourceWidget;

    if (!display)
    {
        debug_report_error(556, g_ctopview_cpp_name, 0xEA6A, 0, 0, 0, 0);
        return 0;
    }

    // TODO: The game tests the display a second time here; I don't know why.
    if (display)
    {
        FieldBufferSlots* buffers = window_buffers();
        void* allocation = field_get_aligned_allocation(buffers, 0);
        display->image_buffer = allocation;
        display->image_slot = 0;

        switch (row)
        {
        case MAIN_MENU_SYMBOLOGY:
            display->init_image_display(x, y, field_find_resource_record(buffers, MENU_IMAGE_SYMBOLOGY));
            attach_row_extra(this, buffers, allocation, y, 567);
            break;
        case MAIN_MENU_ITEMS:
            display->init_image_display(x, y, field_find_resource_record(buffers, MENU_IMAGE_ITEMS));
            break;
        case MAIN_MENU_EQUIPMENT:
            display->init_image_display(x, y, field_find_resource_record(buffers, MENU_IMAGE_EQUIPMENT));
            break;
        case MAIN_MENU_STATUS:
            display->init_image_display(x, y, field_find_resource_record(buffers, MENU_IMAGE_STATUS));
            break;
        case MAIN_MENU_CONFIG:
            display->init_image_display(x, y, field_find_resource_record(buffers, MENU_IMAGE_CONFIG));
            break;
        case MAIN_MENU_TACTICS:
            display->init_image_display(x, y, field_find_resource_record(buffers, MENU_IMAGE_TACTICS));
            attach_row_extra(this, buffers, allocation, y, 589);
            break;
        case MAIN_MENU_DICTIONARY:
            display->init_image_display(x, y, field_find_resource_record(buffers, MENU_IMAGE_DICTIONARY));
            attach_row_extra(this, buffers, allocation, y, 599);
            break;
        case MAIN_MENU_INVENTION_INFO:
            display->init_image_display(x, y, field_find_resource_record(buffers, MENU_IMAGE_INVENTION_INFO));
            break;
        case MAIN_MENU_CARD:
            display->init_image_display(x, y, field_find_resource_record(buffers, MENU_IMAGE_CARD));
            attach_row_extra(this, buffers, allocation, y, 612);
            break;
        }

        lib_container_attach_widget(FieldMenuWindow::window_container, display);
    }

    return 1;
}

/**
 * @brief Test bits of one runtime flag byte.
 * @param values Runtime values.
 * @param index Byte index.
 * @param mask Bits to test.
 * @return True when any is set.
 */
static inline bool runtime_flags_set(const FieldRuntimeValues* values, s32 index, u8 mask)
{
    return (values->flags[index] & mask) != 0;
}

/**
 * @brief Create the panel, the nine rows with their displays, the selector and the row marker.
 * @param slot Resource slot for the text.
 * @return One after creating the displays, or zero when a row allocation fails.
 */
s32 FieldMainMenuCommandWindow::create_widgets(u32 slot)
{
    FieldRuntimeValues* values = reinterpret_cast<FieldRuntimeValues*>(resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_RUNTIME_VALUES));

    bool first = runtime_flags_set(values, 0x12, 4);
    bool shown = runtime_flags_set(values, 0x12, 8);

    if (first == true && shown == false)
    {
        unkdc = 0;
    }
    else
    {
        unkdc = 1;
    }

    FieldMenuWindow::create_container(slot, 16.0f, 72.0f, 9);
    LibPanel* panel = new (503, g_ctopview_cpp_name) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 168.0f, 312.0f, 88.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, panel);

    for (s32 i = 0; i < MAIN_MENU_ROW_COUNT; i++)
    {
        LibTextWidget* text = new (513, g_ctopview_cpp_name) LibTextWidget;

        if (!text)
        {
            debug_report_error(515, g_ctopview_cpp_name, 0xEA6A, 0, 0, 0, 0);
            return 0;
        }

        float y = 16.0f + 32.0f * i;
        text->init_resource_rectangle(56.0f, (24.0f - 24.0f * 0.9f) + y, 0.0f, 0.0f, slot, i + MAIN_MENU_TEXT_FIRST_COMMAND, 0);
        text->set_scale(0.9f, 0.9f);
        text->set_glyph_spacing(-1.0f);
        lib_container_attach_widget(FieldMenuWindow::window_container, text);
        texts.append_text(text);

        if (i == MAIN_MENU_INVENTION_INFO && this->invention_info_mode == INVENTION_INFO_HIDDEN)
        {
            text->visible = 0;
            text->enabled = 0;
            continue;
        }

        if (i == MAIN_MENU_INVENTION_INFO && this->invention_info_mode == INVENTION_INFO_NO_SIGNAL)
        {
            text->set_tint(MENU_TINT_DISABLED);
        }

        if (i == MAIN_MENU_INVENTION_INFO && invention_info_mode == INVENTION_INFO_DISABLED)
        {
            text->set_tint(MENU_TINT_DISABLED);
        }

        create_row_display(i, 12.0f, y);
    }

    selected_row = g_menu_runtime->manager->selected_command;
    selector = new (538, g_ctopview_cpp_name) FieldSelectionWidget;
    setup_column_selector(selector, MAIN_MENU_ROW_COUNT, selected_row, FieldSelectorPoint(16.0f, 28.0f),
                          FieldSelectorPoint(0.0f, 32.0f));
    lib_container_attach_widget(FieldMenuWindow::window_container, selector);
    underline = new (543, g_ctopview_cpp_name) FieldTextUnderline;
    LibTextWidget* row = static_cast<LibTextWidget*>(static_cast<FieldListNode*>(text_node_at(&texts, selected_row))->value);
    underline->init_text_underline(row, MENU_TINT_HIGHLIGHT);
    lib_container_attach_widget(FieldMenuWindow::window_container, underline);
    return 1;
}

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

FieldMainMenuCommandWindow::~FieldMainMenuCommandWindow() {}

/**
 * @brief Create the window for a menu controller.
 * @param owner Controller that owns the window.
 */
FieldMainMenuCommandWindow::FieldMainMenuCommandWindow(FieldMainMenu* owner)
{
    selected_row = -1;
    shown_row = -1;
    unkac = 0;
    unkc4 = 0;
    invention_info_mode = INVENTION_INFO_HIDDEN;

    // TODO: guessed shape; the game compares the flag's truth value against 1 and stores the controller twice.
    if ((test_script_flag(g_field_context_ref->context->script, 0x66A) != 0) == true)
    {
        invention_info_mode = INVENTION_INFO_AVAILABLE;
    }

    ResidentContext* context = g_field_context_ref->context;

    s32 map = context->loader->map_index;

    if (invention_info_mode)
    {
        // The maps inside Firewall, where the communicator has no signal.
        if (map >= 0x3FC && map <= 0x425)
        {
            invention_info_mode = INVENTION_INFO_NO_SIGNAL;
        }

        if (g_field_context_ref->context->battle_options & BATTLE_OPTION_IN_THE_DARK)
        {
            invention_info_mode = INVENTION_INFO_DISABLED;
        }
    }

    controller = 0;
    controller = owner;
    category_window = 0;
    selector = 0;
    underline = 0;
    unkdc = 0;
}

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

/**
 * @brief Set a resource display's drawing origin and mark it for redraw.
 * @param display Resource display.
 * @param x Horizontal origin.
 * @param y Vertical origin.
 */
static inline void set_display_origin(FieldImageResourceWidget* display, float x, float y)
{
    display->animation.pivot_x = x;
    display->animation.pivot_y = y;
    display->needs_redraw = 1;
}

/**
 * @brief Create the banner, scaled for the screen shape, and the three resource displays under it.
 * @param slot Resource slot for the window.
 * @return Always one.
 */
s32 FieldMainMenuBackdropWindow::create_widgets(u32 slot)
{
    FieldMenuWindow::create_container(slot, 16.0f, 16.0f, 20);
    banner = new (356, g_ctopview_cpp_name) FieldImageResourceWidget;
    banner->image_buffer = field_get_aligned_allocation(g_menu_runtime->buffers, MENU_SLOT_BANNER);
    banner->image_slot = MENU_SLOT_BANNER;
    banner->init_image_display(120.0f, 104.0f, field_find_resource_record(g_menu_runtime->buffers, MENU_IMAGE_BANNER));
    set_display_scale(banner, 1.4f);
    u8 widescreen = 0;
    void* table = resident_get_entry_table(resident_get_system());

    if (table)
    {
        LibSystemSettings* settings = reinterpret_cast<LibSystemSettings*>(resident_find_entry(table, RESIDENT_ENTRY_SYSTEM_SETTINGS));

        if (settings)
        {
            widescreen = settings->widescreen;
        }
    }

    if (banner)
    {
        set_display_origin(banner, 128.0f, 128.0f);
        banner->set_position(320.0f, 240.0f);

        if (widescreen)
        {
            set_display_scale(banner, 1.05f, 1.4f);
        }
        else
        {
            set_display_scale(banner, 1.4f, 1.4f);
        }
    }

    lib_container_attach_widget(FieldMenuWindow::window_container, banner);
    displays[0] = new (392, g_ctopview_cpp_name) FieldImageResourceWidget;
    displays[1] = new (393, g_ctopview_cpp_name) FieldImageResourceWidget;
    displays[2] = new (394, g_ctopview_cpp_name) FieldImageResourceWidget;
    void* allocation = field_get_aligned_allocation(g_menu_runtime->buffers, MENU_SLOT_STRIP);
    displays[0]->image_buffer = allocation;
    displays[1]->image_buffer = allocation;
    displays[2]->image_buffer = allocation;
    displays[0]->image_slot = MENU_SLOT_STRIP;
    displays[1]->image_slot = MENU_SLOT_STRIP;
    displays[2]->image_slot = MENU_SLOT_STRIP;
    displays[0]->init_image_display(0.0f, 0.0f, field_find_resource_record(g_menu_runtime->buffers, MENU_IMAGE_STRIP_LEFT));
    displays[1]->init_image_display(256.0f, 0.0f, field_find_resource_record(g_menu_runtime->buffers, MENU_IMAGE_STRIP_MIDDLE));
    displays[2]->init_image_display(512.0f, 0.0f, field_find_resource_record(g_menu_runtime->buffers, MENU_IMAGE_STRIP_RIGHT));
    lib_container_attach_widget(FieldMenuWindow::window_container, displays[0]);
    lib_container_attach_widget(FieldMenuWindow::window_container, displays[1]);
    lib_container_attach_widget(FieldMenuWindow::window_container, displays[2]);
    return 1;
}

FieldMainMenuBackdropWindow::~FieldMainMenuBackdropWindow()
{
}

/**
 * @brief Create the menu windows, link them to each other and add them as children.
 * @return One after creating every window, or zero when an allocation fails.
 */
s32 FieldMainMenu::init_windows()
{
    FieldMainMenuBackdropWindow* backdrop = new (186, g_ctopview_cpp_name) FieldMainMenuBackdropWindow;
    FieldMainMenuHelpWindow* header = new (187, g_ctopview_cpp_name) FieldMainMenuHelpWindow;
    command_window = new (188, g_ctopview_cpp_name) FieldMainMenuCommandWindow(this);
    info_window = new (189, g_ctopview_cpp_name) FieldMainMenuInfoWindow;
    party_window = new (190, g_ctopview_cpp_name) FieldMainMenuPartyWindow;
    skill_window = new (191, g_ctopview_cpp_name) FieldSkillChoiceWindow;
    category_window = new (193, g_ctopview_cpp_name) FieldDictionaryCategoryWindow(this);
    list_window = new (194, g_ctopview_cpp_name) FieldDictionaryListWindow(this);
    term_window = new (195, g_ctopview_cpp_name) FieldDictionaryTermWindow(this);
    notice_window = new (197, g_ctopview_cpp_name) FieldCommunicatorNoticeWindow;

    if (!backdrop || !header || !command_window || !info_window || !party_window || !notice_window)
    {
        debug_report_error(201, g_ctopview_cpp_name, 0xEA63, 0, 0, 0, 0);
        return 0;
    }

    backdrop->create_widgets(resource_slot);
    FieldMenuController::add_child(backdrop);
    info_window->create_widgets(resource_slot);
    FieldMenuController::add_child(info_window);
    party_window->create_widgets(resource_slot);
    FieldMenuController::add_child(party_window);
    party_window->help_window = header;
    skill_window->create_widgets(resource_slot);
    FieldMenuController::add_child(skill_window);
    skill_window->show_choices(0);
    header->create_widgets(resource_slot);
    FieldMenuController::add_child(header);
    FieldMenuController::help = header;
    command_window->create_widgets(resource_slot);
    FieldMenuController::add_child(command_window);
    notice_window->set_parent_window(command_window);
    notice_window->create_widgets(resource_slot);
    FieldMenuController::add_child(notice_window);
    category_window->set_parent_window(command_window);
    category_window->set_next_window(list_window);
    category_window->create_widgets(resource_slot);
    FieldMenuController::add_child(category_window);
    list_window->set_parent_window(category_window);
    list_window->set_next_window(term_window);
    list_window->create_list_widgets(resource_slot);
    FieldMenuController::add_child(list_window);
    term_window->set_parent_window(list_window);
    term_window->create_widgets(resource_slot);
    FieldMenuController::add_child(term_window);
    category_window->set_visible(0);
    term_window->show_details(0);
    backdrop->set_parent_window(0);
    header->set_parent_window(command_window);
    command_window->set_parent_window(info_window);
    info_window->set_parent_window(party_window);
    party_window->set_parent_window(command_window);
    skill_window->set_parent_window(command_window);
    skill_window->set_next_window(party_window);
    FieldMenuController::focus = command_window;
    unk1fc = 1;
    unk1fe = 2;
    windows_ready_flag = 1;
    notice_window->set_lists_visible(0, WINDOW_LIST_ALL);
    return 1;
}

/** Header of a loaded menu resource. */
struct FieldAlignedResource
{
    u8 unk00[0x40];
    s32 size;
};

/**
 * @brief Round a resource buffer up to its 128-byte aligned header.
 * @param buffer Completed resource buffer.
 * @return The aligned header.
 */
static inline FieldAlignedResource* aligned_resource(void* buffer)
{
    return reinterpret_cast<FieldAlignedResource*>(align_128(buffer));
}

/**
 * @brief Load the completed menu resource into the resident heap when it fits, then create the windows.
 * @param buffer Completed resource buffer.
 * @return Window creation result, or zero without a buffer.
 */
s32 FieldMainMenu::on_resource_loaded(void* buffer)
{
    if (buffer == 0)
    {
        return 0;
    }

    FieldAlignedResource* aligned = aligned_resource(buffer);
    s32 size = aligned->size + 0x80;
    void* previous = resident_get_allocation_heap();
    ResidentHeap* heap = g_field_context_ref->context->resident_heap;
    void* probe = heap->allocate(size, 0);

    if (probe != 0)
    {
        heap->release(probe);
        resident_exchange_allocation_heap(heap);
    }

    resource_slot = func_00460B50(g_field_runtime, aligned);
    resident_exchange_allocation_heap(previous);

    if (resource_slot == 0)
    {
        debug_report_error(163, g_ctopview_cpp_name, 0x57, 0, 0, 0, 0);
        debug_show_errors(0);
    }

    return init_windows();
}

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
    skill_window = 0;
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

inline void LibMessageWindow::on_text_restart()
{
}

/**
 * @brief Hook for a text control code with three values; the base window does nothing.
 * @param first First value.
 * @param second Second value.
 * @param third Third value.
 */
inline void LibMessageWindow::on_voice_code(s16 first, s16 second, u32 third)
{
}

/** @brief Hook for the event flagged at 0x105F; the base window does nothing. */
inline void LibMessageWindow::on_text_held()
{
}

inline void LibMessageWindow::on_close_held()
{
}

/**
 * @brief Hook for a text control code with one value; the base window does nothing.
 * @param value Control value.
 */
inline void LibMessageWindow::on_event_code(u32 value)
{
}

/**
 * @brief Hook for a second text control code with one value; the base window does nothing.
 * @param value Control value.
 */
inline void LibMessageWindow::on_event_wait_code(u32 value)
{
}

/** @brief Hook for a text control code; the base window does nothing. */
inline void LibMessageWindow::on_page_wait()
{
}

/** @brief Hook run once the window has finished closing; does nothing here. */
void FieldAttachedMessageWindow::on_closed()
{
}

/**
 * @brief Handle a press of the configured confirm button.
 * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
 * returns zero.
 */
u8 FieldMenuWindow::on_confirm()
{
    return 0;
}

/**
 * @brief Handle a press of the configured cancel button.
 * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
 * returns zero.
 */
u8 FieldMenuWindow::on_cancel()
{
    return 0;
}

/**
 * @brief Report whether window setup finished.
 * @return Setup flag.
 */
u8 FieldMainMenu::windows_ready()
{
    return windows_ready_flag;
}

/**
 * @brief Return the loaded resource slot.
 * @return Resource slot.
 */
u32 FieldMainMenu::get_resource_slot()
{
    return resource_slot;
}

/** @brief Allocate the head node and start the list empty. */
FieldGaugeList::FieldGaugeList()
{
    head = new (85, g_clist_h_name_2) FieldListNode;

    if (head == 0)
    {
        debug_report_error(87, g_clist_h_name_2, 0xEA7B, 0, 0, 0, 0);
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldGaugeList::~FieldGaugeList()
{
    clear_gauges(this);

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Append a value at the tail of a list.
 * @param value Value to append.
 */
void FieldCountedList::append_gauge(void* value)
{
    FieldListNode* node = new (116, g_clist_h_name_2) FieldListNode;

    if (node == 0)
    {
        debug_report_error(118, g_clist_h_name_2, 0xEA65, 0, 0, 0, 0);
        return;
    }

    FieldListNode* tail;
    node->value = value;
    node->next = 0;
    tail = head;

    while (tail->next != 0)
    {
        tail = tail->next;
    }

    tail->next = node;
    count++;
}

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

/** @brief Allocate the head node and start the list empty. */
FieldOwnedObjectList::FieldOwnedObjectList()
{
    head = new (85, g_clist_h_name_2) FieldListNode;

    if (head == 0)
    {
        debug_report_error(87, g_clist_h_name_2, 0xEA7B, 0, 0, 0, 0);
        throw;
    }

    head->next = 0;
    count = 0;
}

FieldOwnedObjectList::~FieldOwnedObjectList()
{
    clear_owned_objects(this);

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

/**
 * @brief Delete every node after the head node and reset the count.
 * @param object List to clear.
 */
void clear_owned_objects(void* object)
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
s32 take_owned_object(void* object, FieldListObject** item)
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

/**
 * @brief Append a value at the tail of a list.
 * @param value Value to append.
 */
void FieldCountedList::append_marker(void* value)
{
    FieldListNode* node = new (116, g_clist_h_name_2) FieldListNode;

    if (node == 0)
    {
        debug_report_error(118, g_clist_h_name_2, 0xEA65, 0, 0, 0, 0);
        return;
    }

    FieldListNode* tail;
    node->value = value;
    node->next = 0;
    tail = head;

    while (tail->next != 0)
    {
        tail = tail->next;
    }

    tail->next = node;
    count++;
}

/**
 * @brief Append a value at the tail of a list.
 * @param value Value to append.
 */
void FieldCountedList::append_stepper(void* value)
{
    FieldListNode* node = new (116, g_clist_h_name_2) FieldListNode;

    if (node == 0)
    {
        debug_report_error(118, g_clist_h_name_2, 0xEA65, 0, 0, 0, 0);
        return;
    }

    FieldListNode* tail;
    node->value = value;
    node->next = 0;
    tail = head;

    while (tail->next != 0)
    {
        tail = tail->next;
    }

    tail->next = node;
    count++;
}

/**
 * @brief Append a value at the tail of a list.
 * @param value Value to append.
 */
void FieldCountedList::append_grid(void* value)
{
    FieldListNode* node = new (116, g_clist_h_name_2) FieldListNode;

    if (node == 0)
    {
        debug_report_error(118, g_clist_h_name_2, 0xEA65, 0, 0, 0, 0);
        return;
    }

    FieldListNode* tail;
    node->value = value;
    node->next = 0;
    tail = head;

    while (tail->next != 0)
    {
        tail = tail->next;
    }

    tail->next = node;
    count++;
}

/**
 * @brief Append a value at the tail of a list.
 * @param value Value to append.
 */
void FieldCountedList::append_string_label(void* value)
{
    FieldListNode* node = new (116, g_clist_h_name_2) FieldListNode;

    if (node == 0)
    {
        debug_report_error(118, g_clist_h_name_2, 0xEA65, 0, 0, 0, 0);
        return;
    }

    FieldListNode* tail;
    node->value = value;
    node->next = 0;
    tail = head;

    while (tail->next != 0)
    {
        tail = tail->next;
    }

    tail->next = node;
    count++;
}

/**
 * @brief Append a value at the tail of a list.
 * @param value Value to append.
 */
void FieldCountedList::append_number(void* value)
{
    FieldListNode* node = new (116, g_clist_h_name_2) FieldListNode;

    if (node == 0)
    {
        debug_report_error(118, g_clist_h_name_2, 0xEA65, 0, 0, 0, 0);
        return;
    }

    FieldListNode* tail;
    node->value = value;
    node->next = 0;
    tail = head;

    while (tail->next != 0)
    {
        tail = tail->next;
    }

    tail->next = node;
    count++;
}

void* number_node_at(void* object, s32 count)
{
    void* node;
    s32 traversed;
    node = *(void**)(*(u8**)object + 4);
    traversed = 0;

    while (traversed < count)
    {
        if (node == 0)
        {
            return 0;
        }

        node = *(void**)((u8*)node + 4);
        traversed += 1;
    }

    return node;
}

/**
 * @brief Append a value at the tail of a list.
 * @param value Value to append.
 */
void FieldCountedList::append_text(void* value)
{
    FieldListNode* node = new (116, g_clist_h_name_2) FieldListNode;

    if (node == 0)
    {
        debug_report_error(118, g_clist_h_name_2, 0xEA65, 0, 0, 0, 0);
        return;
    }

    FieldListNode* tail;
    node->value = value;
    node->next = 0;
    tail = head;

    while (tail->next != 0)
    {
        tail = tail->next;
    }

    tail->next = node;
    count++;
}

void* text_node_at(void* object, s32 count)
{
    void* node;
    s32 traversed;
    node = *(void**)(*(u8**)object + 4);
    traversed = 0;

    while (traversed < count)
    {
        if (node == 0)
        {
            return 0;
        }

        node = *(void**)((u8*)node + 4);
        traversed += 1;
    }

    return node;
}

/**
 * @brief Append a value at the tail of a list.
 * @param value Value to append.
 */
void FieldCountedList::append_scissor(void* value)
{
    FieldListNode* node = new (116, g_clist_h_name_2) FieldListNode;

    if (node == 0)
    {
        debug_report_error(118, g_clist_h_name_2, 0xEA65, 0, 0, 0, 0);
        return;
    }

    FieldListNode* tail;
    node->value = value;
    node->next = 0;
    tail = head;

    while (tail->next != 0)
    {
        tail = tail->next;
    }

    tail->next = node;
    count++;
}

/**
 * @brief Append a value at the tail of a list.
 * @param value Value to append.
 */
void FieldCountedList::append_panel(void* value)
{
    FieldListNode* node = new (116, g_clist_h_name_2) FieldListNode;

    if (node == 0)
    {
        debug_report_error(118, g_clist_h_name_2, 0xEA65, 0, 0, 0, 0);
        return;
    }

    FieldListNode* tail;
    node->value = value;
    node->next = 0;
    tail = head;

    while (tail->next != 0)
    {
        tail = tail->next;
    }

    tail->next = node;
    count++;
}
