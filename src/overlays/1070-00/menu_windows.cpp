#include "include_asm.h"
#include "overlays/1070-00/text_001E2B40.h"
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
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/track_actor.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/1067-00/field_light.h"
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
#include "main/decode_stream.h"
#include "overlays/1067-00/field_archive.h"
#include "main/heap.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1070-00/text_001F2BB0.h"
#include "overlays/1070-00/text_00284BF0.h"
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

extern const char D_3344B0[];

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


/** Sizes of the dictionary's lists. */
enum FieldDictionaryLimit
{
    NEW_TERM_SLOTS = 20,
    DICTIONARY_VISIBLE_ROWS = 13,
    DICTIONARY_LIST_ROWS = 15
};

extern FieldMenuRuntime* g_menu_runtime;

void func_494D80(void* object);

extern u8 D_179B40[];

void func_001F1380(void* object, s32 value);

/** Minimal observed prefix containing the unsigned byte. */
struct FieldUnsignedByteAccess0C
{
    u8 unk00[0x0C];
    u8 unk0C;
};

/** Minimal observed prefix containing the unsigned byte. */
struct FieldUnsignedByteAccess08
{
    u8 unk00[0x08];
    u8 unk08;
};

/** Minimal observed prefix containing the unsigned halfword. */
struct FieldUnsignedHalfwordAccess0A
{
    u8 unk00[0x0A];
    u16 unk0A;
};

/** Minimal observed prefix containing the accessed word. */
struct FieldWordAccess98
{
    u8 unk00[0x98];
    u32 unk98;
};

/** Minimal observed prefix containing the accessed word. */
struct FieldWordAccess9C
{
    u8 unk00[0x9C];
    u32 unk9C;
};

/** Minimal observed prefix containing the accessed word. */
struct FieldWordAccess04
{
    u8 unk00[0x04];
    u32 unk04;
};

/** Minimal observed prefix containing the accessed word. */
struct FieldWordRead10
{
    u8 unk00[0x10];
    u32 unk10;
};

/** Minimal observed prefix containing the unsigned byte. */
struct FieldUnsignedByteAccess0D
{
    u8 unk00[0x0D];
    u8 unk0D;
};

/** Minimal observed prefix containing the unsigned byte. */
struct FieldByteStore12C
{
    u8 unk00[0x12C];
    u8 unk12C;
};

/** @brief Destroy the list receiver. */
LibListReceiver::~LibListReceiver()
{
}

void func_001EED50(void* object, u32 value)
{
    FieldUnsignedByteAccess0C* state = (FieldUnsignedByteAccess0C*)object;

    state->unk0C = value;
}

u32 func_001EED60(const void* object)
{
    const FieldUnsignedByteAccess0C* state = (const FieldUnsignedByteAccess0C*)object;

    return state->unk0C;
}

void func_001EED70(void* object, u32 value)
{
    FieldUnsignedByteAccess08* state = (FieldUnsignedByteAccess08*)object;

    state->unk08 = value;
}

u32 func_001EED80(const void* object)
{
    const FieldUnsignedByteAccess08* state = (const FieldUnsignedByteAccess08*)object;

    return state->unk08;
}

void func_001EED90(void* object, u32 value)
{
    FieldUnsignedHalfwordAccess0A* state = (FieldUnsignedHalfwordAccess0A*)object;

    state->unk0A = value;
}

u32 func_001EEDA0(const void* object)
{
    const FieldUnsignedHalfwordAccess0A* state = (const FieldUnsignedHalfwordAccess0A*)object;

    return state->unk0A;
}

void func_001EEDB0(void* object, u32 value)
{
    FieldWordAccess98* state = (FieldWordAccess98*)object;

    state->unk98 = value;
}

u32 func_001EEDC0(const void* object)
{
    const FieldWordAccess98* state = (const FieldWordAccess98*)object;

    return state->unk98;
}

void func_001EEDD0(void* object, u32 value)
{
    FieldWordAccess9C* state = (FieldWordAccess9C*)object;

    state->unk9C = value;
}

u32 func_001EEDE0(const void* object)
{
    const FieldWordAccess9C* state = (const FieldWordAccess9C*)object;

    return state->unk9C;
}

void func_001EEDF0(void* object, u32 value)
{
    FieldWordAccess04* state = (FieldWordAccess04*)object;

    state->unk04 = value;
}

u32 func_001EEE00(const void* object)
{
    const FieldWordAccess04* state = (const FieldWordAccess04*)object;

    return state->unk04;
}

u32 func_001EEE10(const void* object)
{
    const FieldWordRead10* state = (const FieldWordRead10*)object;

    return state->unk10;
}

void func_001EEE20(void* object)
{
}

void func_001EEE30(void* object)
{
}

void func_001EEE40(void* object)
{
}

void func_001EEE50(void* object)
{
}

void func_001EEE60(void* object)
{
}

void func_001EEE70(void* object)
{
}

void func_001EEE80(void* object)
{
}

void func_001EEE90(void* object)
{
}

void func_001EEEA0(void* object)
{
}

void func_001EEEB0(void* object)
{
}

void func_001EEEC0(void* object)
{
}

void func_001EEED0(void* object)
{
}

void func_001EEEE0(void* object)
{
}

void func_001EEEF0(void* object)
{
}

void func_001EEF00(void* object)
{
}

void func_001EEF10(void* object)
{
}

void func_001EEF20(void* object)
{
}

void func_001EEF30(void* object)
{
}

void func_001EEF40(void* object)
{
}

void func_001EEF50(void* object)
{
}

s32 func_001EEF60(void* object)
{
    return 0;
}

s32 func_001EEF70(void* object)
{
    return 0;
}

s32 func_001EEF80(void* object)
{
    return 0;
}

s32 func_001EEF90(void* object)
{
    return 0;
}

s32 func_001EEFA0(void* object)
{
    return 0;
}

s32 func_001EEFB0(void* object)
{
    return 0;
}

s32 func_001EEFC0(void* object)
{
    return 0;
}

s32 func_001EEFD0(void* object)
{
    return 0;
}

s32 func_001EEFE0(void* object)
{
    return 0;
}

s32 func_001EEFF0(void* object)
{
    return 0;
}

void func_001EF000(void* object)
{
}

void func_001EF010(void* object)
{
}

u32 func_001EF020(const void* object)
{
    const FieldUnsignedByteAccess0D* state = (const FieldUnsignedByteAccess0D*)object;

    return state->unk0D;
}

void func_001EF030(void* object, u32 value)
{
    FieldUnsignedByteAccess0D* state = (FieldUnsignedByteAccess0D*)object;

    state->unk0D = value;
}

void func_001EF040(void* object)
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001EF170);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", __dt__27FieldNotifyingMessageWindowFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001EF4F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001EF580);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001EF5F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001EF660);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001EF6C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001EF770);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001EF8E0);

void* func_001EF980(void* object)
{
    func_494D80(object);
    *(void**)object = D_179B40;
    *(u32*)((u8*)object + 0x44) = 0;
    *((u8*)object + 0x3C) = 4;
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001EF9C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001EFA40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001EFAB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", unlock_linked_terms__25FieldDictionaryTermWindowFv);

/** @brief Check whether this window is the controller's current one; nothing else is done. */
void FieldDictionaryTermWindow::update()
{
    if (g_menu_runtime->manager->controller->get_focus_window() != this)
    {
        return;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001EFD70);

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

void func_001F00D0(void* object, u32 value)
{
    FieldByteStore12C* state = (FieldByteStore12C*)object;

    state->unk12C = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F00E0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F0540);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", on_cancel__25FieldDictionaryListWindowFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F0930);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F0CC0);

/** @brief Destroy the list window. */
FieldDictionaryListWindow::~FieldDictionaryListWindow()
{
}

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

void func_001F1500(void* object)
{
    func_001F1380(object, 1);
}

void func_001F1520(void* object)
{
    func_001F1380(object, 0);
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F16F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F19D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F1E10);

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

FieldCardChoiceWindow::~FieldCardChoiceWindow()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F1EE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F1FC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F20A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F2180);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F22F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F2440);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F25B0);

FieldDictionaryCategoryWindow::~FieldDictionaryCategoryWindow()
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

/** Sizes of the party window. */
enum FieldPartyLimit
{
    PARTY_RECORD_COUNT = LIB_CHARACTER_RECORD_COUNT,
    PARTY_STATUS_ICON_COUNT = 3 * LIB_CHARACTER_RECORD_COUNT
};

void func_002E63F0(void* first, void* second, s32 value);

void func_001F8420(void* object, s32 value);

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

/**
 * @brief Create the three resource displays down the window's left edge.
 * @return One after creating them, or zero when an allocation fails.
 */
s32 FieldTacticsChoiceWindow::create_resource_displays()
{
    for (s32 i = 0; i < 3; i++)
    {
        FieldImageResourceWidget* display = new (2165, D_3344B0) FieldImageResourceWidget;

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F2EB0);

FieldTacticsChoiceWindow::~FieldTacticsChoiceWindow()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F3410);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F3710);

/**
 * @brief Create the four resource displays of the choice window.
 * @return One after creating them, or zero when an allocation fails.
 */
s32 FieldCardChoiceWindow::create_resource_displays()
{
    for (s32 i = 0; i < 4; i++)
    {
        FieldImageResourceWidget* display = new (1975, D_3344B0) FieldImageResourceWidget;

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F3970);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F3DD0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F3FB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F40B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F4130);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F4860);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F4BC0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F57A0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F5CD0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F7680);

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
    // TODO: this older build has one row fewer before Items; that it is a single Symbology row is a guess.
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
 * @brief Call the receiver's callback with 0xFF and 0x80, then return two.
 * @param object Receiver with the callback dispatch table at offset zero.
 * @return Two after the callback.
 */
s32 func_001F7980(void* object)
{
    ((FieldCallbackDispatch1C*)object)->callback(0xFF, 0x80);
    return 2;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F79B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F7EB0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F8540);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F8AC0);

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

    if (invention_info_mode && (context->battle_options & 1))
    {
        invention_info_mode = INVENTION_INFO_DISABLED;
    }

    controller = 0;
    controller = owner;
    category_window = 0;
    selector = 0;
    underline = 0;
    unkdc = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F8F90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F9080);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F94F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F9AA0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001F9F00);

FieldGaugeList::~FieldGaugeList()
{
    clear_gauges(this);

    if (head != 0)
    {
        ::operator delete(head);
        head = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001FA020);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001FA1D0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001FA3E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001FA4A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001FA560);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001FA620);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001FA6E0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001FA7E0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001FA8E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001FA9A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001FAB00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001FAB10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001FAB20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001FAB30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001FAB40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_windows", func_001FAB50);
