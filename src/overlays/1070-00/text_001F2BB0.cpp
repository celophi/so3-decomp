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

/** Sizes of the party window. */
enum FieldPartyLimit
{
    PARTY_RECORD_COUNT = LIB_CHARACTER_RECORD_COUNT,
    PARTY_STATUS_ICON_COUNT = 3 * LIB_CHARACTER_RECORD_COUNT
};

/**
 * @brief Copy a FieldVec4B into a FieldVec4A.
 * @param destination Vector receiving the copy.
 * @param source Vector to copy.
 */
static inline void field_store_vector(FieldVec4A& destination, const FieldVec4B& source)
{
    destination = reinterpret_cast<const FieldVec4A&>(source);
}

/**
 * @brief Add a point's first three components to an offset.
 * @param offset Offset, whose fourth component the sum keeps.
 * @param point Point to add.
 * @return The sum.
 */
static inline FieldVec4B field_offset_point(const FieldVec4A& offset, const FieldVec4B& point)
{
    FieldVec4B result(offset);
    result.x += point.x;
    result.y += point.y;
    result.z += point.z;
    return result;
}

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_001F57A0);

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

static const float MENU_ALPHA_DIM = 64.0f;

static const float MENU_ALPHA_FULL = 128.0f;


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

/** @brief Destroy the command and detach its inherited node. */
FieldZoomCurveCommand::~FieldZoomCurveCommand()
{
}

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

/** @brief Destroy the command node. */
FieldSetNearFogCommand::~FieldSetNearFogCommand()
{
}

/** @brief Destroy the command node. */
FieldSetZoomCommand::~FieldSetZoomCommand()
{
}

/** @brief Destroy the command node. */
FieldSetOffsetLengthCommand::~FieldSetOffsetLengthCommand()
{
}

/** @brief Destroy the command node. */
FieldWaitMotionCommand::~FieldWaitMotionCommand()
{
}

/** @brief Destroy the command node. */
FieldSetDistanceCommand::~FieldSetDistanceCommand()
{
}

/** @brief Destroy the command node. */
FieldSetHeightCommand::~FieldSetHeightCommand()
{
}

/** @brief Destroy the command node. */
FieldSetRollCommand::~FieldSetRollCommand()
{
}

/** @brief Destroy the command and detach its inherited node. */
FieldTurnYawCommand::~FieldTurnYawCommand()
{
}

/** @brief Destroy the timer command and its inherited node. */
FieldEventDelayCommand::~FieldEventDelayCommand()
{
}

/** @brief Destroy the command and its inherited node. */
FieldStartMotionTrackCommand::~FieldStartMotionTrackCommand()
{
}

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

/**
 * @brief Start the object's link lists and run them ahead by the stored ticks at 30 or 60 frames a second, then
 * release the request; while the object's activation delay is still positive, wait.
 */
void FieldLinkFastForwardRequest::update()
{
    FieldObject* object = reinterpret_cast<FieldObject*>(
        g_field_context_ref->context->object_manager->find_object_by_id(object_id, -1));

    if (object)
    {
        if (!(object->activation_delay <= 0.0f))
        {
            return;
        }

        LibEntryManager* manager = object->scene;

        if (manager)
        {
            s32 count = manager->header->count;
            float frame_seconds = g_frame_seconds;

            if (flags & FAST_FORWARD_AT_60_FPS)
            {
                g_frame_seconds = 1.0f / 60.0f;
            }
            else
            {
                g_frame_seconds = 1.0f / 30.0f;
            }

            for (s32 i = 0; i < count; i++)
            {
                LibManagedEntry* entries = manager->entries;

                if (entries[i].metadata->kind == LIB_SCENE_ENTRY_LINK_LIST)
                {
                    FieldListObject* entry = static_cast<FieldListObject*>(entries[i].handle);
                    static_cast<FieldDelayedLinkList*>(entries[i].handle)->delay = 0.0f;

                    for (float remaining = ticks; remaining > 0.0f; remaining -= 60.0f * g_frame_seconds)
                    {
                        entry->update();
                    }
                }
            }

            g_frame_seconds = frame_seconds;
        }
    }

    lib_object_detach_owner(this);
    release();
}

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


/** @brief Reload the owner when it is still listed and the field allows it, then release the request. */
void FieldReloadRequest::update()
{
    bool found;
    FieldListLinks* head;
    ResidentContext* context = g_field_context_ref->context;
    ResidentContextStateFlags* flags = &context->state_flags;
    u8 battle_starting = flags->battle_starting;
    FieldListLinks* node;

    if (!battle_starting)
    {
        head = context->object_manager->list_head();
        node = head;
        found = false;

        for (;;)
        {
            node = node->next;

            if (head == node)
            {
                break;
            }

            if (node == target)
            {
                found = true;
                break;
            }
        }

        if (found)
        {
            if (target->is_unloaded)
            {
                if (!battle_starting && !flags->menu_open && context->loader->map_ready)
                {
                    if (!target->reload())
                    {
                        return;
                    }

                    resident_drain_release_queues(g_resident_release_queues);
                }
                else
                {
                    return;
                }
            }

            FieldObject* owner = target;
            owner->is_unloaded = false;
            owner->unload_pending = false;
        }
    }

    lib_object_detach_owner(this);
    release();
}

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

/** @brief Reset the base motion, then the scale and the motion flags. */
void FieldCameraMotion::reset_motion()
{
    FieldTransformMotion::reset_motion();
    motion_flags = 0;
    swaying = 0;
    zoom = 1.0f;
    zoom_goal = 1.0f;
    saved_zoom = 1.0f;
}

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

/**
 * @brief Start the camera motion's screen offset, or with a zero x stop it and clear the offsets and velocities.
 * @param motion Camera motion to update.
 * @param x Horizontal offset; zero stops the offset.
 * @param y Vertical offset.
 */
void start_screen_offset(FieldCameraMotion* motion, float x, float y)
{
    if (x == 0.0f)
    {
        motion->swaying = 0;
        motion->sway_offset = FieldVec4A(0.0f);
        FieldCamera* camera = g_field_context_ref->context->camera;
        camera->focus.sway_offset = FieldVec4A(0.0f);
        motion->sway_target = FieldVec4A(0.0f);
        motion->sway_velocity = FieldVec4A(0.0f);
    }
    else
    {
        motion->swaying = 1;
        motion->sway_amplitude = x;
        motion->sway_speed = y;
        motion->sway_timer = 0.0f;
    }
}

/**
 * @brief Ease the camera's range to a target, or set it at once.
 * @param target Range to reach, or zero for the camera's distance to the field camera's centre.
 * @param duration Time the change takes; zero sets the range at once.
 */
void FieldCameraMotion::set_range_target(float target, float duration)
{
    if (target == 0.0f)
    {
        FieldVec4A measured;
        FieldVec4A delta;
        FieldVec4A length;
        const FieldVec4A& center = g_field_context_ref->context->camera->focus.current_position;
        delta = current_position;
        delta.x -= center.x;
        delta.y -= center.y;
        delta.z -= center.z;
        measured = delta;
        vu0_length_xyz(&length, &measured);
        range_target = length.x;
    }
    else
    {
        range_target = target;
    }

    if (duration == 0.0f)
    {
        range = range_target;
    }
    else
    {
        range_time = duration;
        range_rate = (range_target - range) / range_time;
        motion_flags |= CAMERA_RANGE_EASING;
    }
}

/**
 * @brief Restore the saved scale, view offsets and field of view, return to the followed offset, clear the motion flags, turn back to the
 * saved yaw and place the camera at the field camera's position plus its rotated offset.
 */
void FieldCameraMotion::restore_saved_view()
{
    zoom_goal = zoom = saved_zoom;
    roll_goal = roll = saved_roll;
    fov_goal = fov = saved_fov;
    offset.set(follow_offset);
    motion_flags &= ~(CAMERA_TURN_EASING | CAMERA_ROLL_EASING | CAMERA_HEIGHT_EASING | CAMERA_DISTANCE_EASING |
               CAMERA_ZOOM_EASING | CAMERA_FOV_EASING);
    turn_yaw(this, saved_rotation.y - rotation.y, 0.0f);

    FieldVec4B quaternion;
    FieldVec4B point;
    FieldVec4B axis(0.0f, 1.0f, 0.0f, rotation.y);
    lib_quaternion_from_axis_angle(&quaternion, reinterpret_cast<LibVector4*>(&axis));
    orientation = reinterpret_cast<FieldVec4A&>(quaternion);
    yaw_matrix = lib_quaternion_to_matrix(quaternion);
    const FieldFollowMotion& camera = g_field_context_ref->context->camera->focus;
    offset.w = 1.0f;
    lib_transform_vector(&yaw_matrix, &offset, &point);
    const FieldVec4A& origin = camera.current_position;
    point += origin;
    attached_transform->set_translation_vector(reinterpret_cast<LibVector4*>(&point));
    current_position = reinterpret_cast<FieldVec4A&>(point);
    target_position = reinterpret_cast<FieldVec4A&>(point);
}

void func_001FEA80(void* receiver)
{
    FieldFloatTransitionCopyState* object = (FieldFloatTransitionCopyState*)receiver;
    object->destinationB8 = object->sourceB0;
    object->destination9c = object->source94;
    object->destinationD0 = object->sourceC8;
    object->destination100 = object->sourceF0;
    object->destination140 = object->source130;
}

#pragma push
#pragma inline_depth(5)
#pragma opt_rebuildconditionals off
/**
 * @brief Report whether the motion is busy.
 * @return True while interpolating or while the yaw, roll, height or distance is easing.
 */
bool FieldCameraMotion::is_busy() const
{
    if (FieldTransformMotion::is_busy()) return true;
    return (motion_flags & (CAMERA_TURN_EASING | CAMERA_ROLL_EASING | CAMERA_HEIGHT_EASING | CAMERA_DISTANCE_EASING))
           != 0;
}
#pragma pop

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

/**
 * @brief Store a rotation, turn its yaw by the turn rate wrapped to one revolution, and rebuild the yaw quaternion.
 * @param rotation Rotation to store; its y component is the yaw.
 */
void FieldCameraMotion::set_rotation(FieldVec4A rotation)
{
    this->rotation = rotation;
    this->rotation.y += heading;

    if (this->rotation.y < 0.0f)
    {
        this->rotation.y += TWO_PI;
    }

    if (this->rotation.y >= TWO_PI)
    {
        this->rotation.y -= TWO_PI;
    }

    float angle = this->rotation.y;
    LibVector4 axis;
    axis.x = 0.0f;
    axis.y = 1.0f;
    axis.w = angle;
    axis.z = 0.0f;
    lib_quaternion_from_axis_angle(reinterpret_cast<FieldVec4B*>(&turn_start), &axis);
}

/**
 * @brief Rebuild the yaw quaternion and matrix from the stored yaw, then place the object at the camera origin plus its rotated offset.
 */
void FieldCameraMotion::update_placement()
{
    FieldVec4B quaternion;
    FieldVec4B origin;
    LibVector4 axis;
    float angle = rotation.y;
    axis.x = 0.0f;
    axis.y = 1.0f;
    axis.w = angle;
    axis.z = 0.0f;
    lib_quaternion_from_axis_angle(&quaternion, &axis);
    turn_start = reinterpret_cast<FieldVec4A&>(quaternion);
    yaw_matrix = lib_quaternion_to_matrix(quaternion);
    turn_progress = 1.0f;
    motion_flags &= ~CAMERA_TURN_EASING;
    orientation = reinterpret_cast<FieldVec4A&>(quaternion);
    FieldCamera* camera = g_field_context_ref->context->camera;
    reinterpret_cast<FieldVec4A&>(origin) = camera->focus.target_position;
    camera->focus.current_position = reinterpret_cast<FieldVec4A&>(origin);
    this->offset.w = 1.0f;
    const FieldVec4A& offset = reinterpret_cast<const FieldVec4A&>(this->offset);
    field_store_vector(current_position, origin = field_offset_point(lib_multiply_matrix_vector(yaw_matrix, offset), origin));
    target_position = reinterpret_cast<FieldVec4A&>(origin);
}

/**
 * @brief Re-aim the camera from a source, then ease the offset height and distance, the field of view and the turn
 * from their old values to the new ones.
 * @param source Source passed to the controller's aim handler.
 * @param duration Time the changes take.
 */
void FieldCameraMotion::aim_controller(void* source, float duration)
{
    LibCamera* camera = static_cast<LibCamera*>(attached_transform);
    float fov = camera->horizontal_fov;
    float turn = heading;
    FieldVec4B offset = this->offset;
    follow_transform(source, 0);
    this->offset.set(offset);
    offset = reinterpret_cast<const FieldVec4B&>(follow_offset) - offset;
    height_rate = offset.y / duration;
    height_end = follow_offset.y;
    height_time = duration;
    motion_flags |= CAMERA_HEIGHT_EASING;
    distance_rate = offset.z / duration;
    distance_end = follow_offset.z;
    distance_time = duration;
    motion_flags |= CAMERA_DISTANCE_EASING;
    this->fov = fov;
    fov_end = static_cast<LibCamera*>(attached_transform)->horizontal_fov;
    fov_rate = (fov_end - fov) / duration;
    fov_time = duration;
    motion_flags |= CAMERA_FOV_EASING;
    static_cast<LibCamera*>(attached_transform)->horizontal_fov = fov;
    turn_yaw(this, heading - turn, duration);
    motion_flags |= CAMERA_AIM_TURN;
}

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

/**
 * @brief Set the camera motion's yaw, wrapped to [0, 2pi): over a duration, or at once by rebuilding the matrix and
 * placing the camera at the field origin plus its rotated offset.
 * @param angle New yaw.
 * @param duration Time the turn takes; zero or less applies it at once.
 */
void FieldCameraMotion::set_yaw(float angle, float duration)
{
    turn_progress = 0.0f;
    turn_start = orientation;
    rotation.y = angle;

    if (rotation.y >= TWO_PI)
    {
        rotation.y -= TWO_PI;
    }

    if (rotation.y < 0.0f)
    {
        rotation.y += TWO_PI;
    }

    if (duration > 0.0f)
    {
        turn_duration = duration;
        motion_flags |= CAMERA_TURN_EASING;
        return;
    }

    FieldVec4B quaternion;
    FieldVec4B point;
    FieldVec4B axis(0.0f, 1.0f, 0.0f, rotation.y);
    lib_quaternion_from_axis_angle(&quaternion, reinterpret_cast<LibVector4*>(&axis));
    yaw_matrix = lib_quaternion_to_matrix(quaternion);
    offset.w = 1.0f;
    lib_transform_vector(&yaw_matrix, &offset, &point);
    const FieldVec4A& origin = g_field_context_ref->context->camera->focus.target_position;
    field_store_vector(target_position, point += origin);
    current_position = reinterpret_cast<FieldVec4A&>(point);
}


/**
 * @brief Turn the camera motion's yaw by an angle, wrapped to [0, 2pi): over a duration, or at once by rebuilding the
 * matrix and placing the camera at the field origin plus its rotated offset.
 * @param object Camera motion.
 * @param angle Angle to add to the yaw.
 * @param duration Time the turn takes; zero or less applies it at once.
 */
void turn_yaw(FieldCameraMotion* object, float angle, float duration)
{
    object->turn_progress = 0.0f;
    object->turn_start = object->orientation;
    object->rotation.y += angle;

    if (object->rotation.y >= TWO_PI)
    {
        object->rotation.y -= TWO_PI;
    }

    if (object->rotation.y < 0.0f)
    {
        object->rotation.y += TWO_PI;
    }

    if (duration > 0.0f)
    {
        object->turn_duration = duration;
        object->motion_flags |= CAMERA_TURN_EASING;
        return;
    }

    FieldVec4B quaternion;
    FieldVec4B point;
    FieldVec4B axis(0.0f, 1.0f, 0.0f, object->rotation.y);
    lib_quaternion_from_axis_angle(&quaternion, reinterpret_cast<LibVector4*>(&axis));
    object->yaw_matrix = lib_quaternion_to_matrix(quaternion);
    object->offset.w = 1.0f;
    lib_transform_vector(&object->yaw_matrix, &object->offset, &point);
    const FieldVec4A& origin = g_field_context_ref->context->camera->focus.target_position;
    field_store_vector(object->target_position, point += origin);
    object->current_position = reinterpret_cast<FieldVec4A&>(point);
}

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

bool FieldMapObject::is_active()
{
    ResidentContext* context = g_field_context_ref->context;

    if (!context->loader->map_ready || context->state_flags.menu_active || context->is_suspended)
    {
        return false;
    }

    return FieldObject::is_active();
}

/** @brief Delete the zoom curve, then destroy the base motion. */
FieldCameraMotion::~FieldCameraMotion()
{
    delete zoom_curve;
    zoom_curve = 0;
}

/** @brief Start with no roll, unit zoom, the default offset behind and above the focus, and no turn or sway. */
FieldCameraMotion::FieldCameraMotion()
{
    kind = 0;
    roll = 0.0f;
    zoom = 1.0f;
    saved_roll = roll_goal = roll;
    saved_zoom = zoom_goal = zoom;
    turn_duration = 10.0f;
    zoom_curve = 0;
    offset = FieldVec4A(0.0f, -320.0f, 160.0f, 1.0f);
    heading = 0;
    rotation = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    turn_start = FieldVec4A(0.0f, 1.0f, 0.0f, 0.0f);
    orientation = FieldVec4A(0.0f, 1.0f, 0.0f, 0.0f);
    sway_target = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    sway_velocity = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    turn_progress = 1.0f;
    script_flag = 1;
    swaying = 0;
    unk12C = 0;
    lean_mode = 0;
    zoom_curve = 0;
    yaw_matrix.set_identity();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_00200FE0);

void func_002010C0(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_001F2BB0", func_002010D0);

void func_00201180(void* object)
{
    func_43ACC0((u8*)object + 0x20);
}

/** @brief Destroy the window, then tell the receiver it closed. */
void FieldNotifyingMessageWindow::on_closed()
{
    destroy();

    if (receiver)
    {
        receiver->on_notify((void*)2);
    }
}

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

/**
 * @brief Set the window up below its resting place, play its opening sound and load its text.
 * @param receiver Receiver told when the window closes.
 * @param source Resource source word.
 * @param key Text resource key.
 * @param play_sound Nonzero to play an opening sound.
 * @param sound_type Opening sound: 0 and 1 are plain chimes, 2 and 0x7F are kept until the window closes.
 * @param hold Nonzero to take the field's message hold flag while the window is open.
 */
void FieldRisingMessageWindow::init(FieldCallback* receiver, u32 source, s32 key, u32 play_sound, s8 sound_type, u32 hold)
{
    holds_event = hold;

    if (holds_event)
    {
        FieldDisplayScript* object = g_field_context_ref->context->script;

        if (!message_hold_taken(object))
        {
            object->event_active = 1;
        }
        else
        {
            holds_event = 0;
        }
    }

    if (play_sound)
    {
        this->sound_type = sound_type;

        switch (sound_type)
        {
        case 0:
            resident_sound_play(g_sound, 6, 0, 0, 0x7F, 0x40, 0);
            break;
        case 1:
            resident_sound_play(g_sound, 7, 0, 0, 0x7F, 0x40, 0);
            break;
        case 2:
            sound = resident_sound_play(g_sound, 0x232, 0, 0, 0x7F, 0x40, 0);
            pauses_music = 1;
            break;
        case 0x7F:
            sound = resident_sound_play(g_sound, 0x22F, 0, 0, 0x7F, 0x40, 0);
            pauses_music = 1;
            break;
        default:
            resident_sound_play(g_sound, 6, 0, 0, 0x7F, 0x40, 0);
            break;
        }
    }

    this->receiver = receiver;

    if (pauses_music)
    {
        FieldSoundList* music = g_field_context_ref->context->sounds;

        if (music->music >= 0)
        {
            resident_sound_flush_command_18(g_sound);
        }

        music->pending_music = music->music;
        switch_music_track(g_field_context_ref->context->sounds, -1, 0, 0);
    }

    y = 296.0f;
    rise = 16.0f;
    text.base_char_delay = text.char_delay = 0.001f;
    text.pad_index = 0;
    setup(source, key, 0, 48.0f, 296.0f, 544.0f, 60.0f, false);
}

/** @brief Destroy the window, tell the receiver how it closed and stop its sounds. */
void FieldRisingMessageWindow::on_closed()
{
    if (holds_event)
    {
        g_field_context_ref->context->script->event_active = 0;
    }

    destroy();

    if (receiver)
    {
        receiver->on_notify((void*)cut_requested);
    }

    if (sound >= 0)
    {
        resident_sound_stop(g_sound, sound, 0);
    }

    if (pauses_music)
    {
        FieldSoundList* music = g_field_context_ref->context->sounds;

        if (music->pending_music >= 0)
        {
            music->music_stopped = 0;
            music->fade_queued = 1;
            music->music_start_value = 60;
        }
        else
        {
            switch_music_track(music, -1, 60, 0);
        }
    }
}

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

#pragma push
#pragma optimization_level 4
#pragma inline_depth(6)
/**
 * @brief Move the chest on: check the reward after its message, finish when the message was cut short, or close the
 *        lid after the notice.
 * @param arg 0 for a message that closed normally, 1 for one cut short, 2 for the notice window.
 */
void FieldChestMessageCallback::on_notify(void* arg)
{
    switch ((s32)arg)
    {
    case 0:
        owner->state = CHEST_STATE_CHECK_REWARD;
        break;
    case 1:
        owner->state = CHEST_STATE_FINISHED;
        break;
    case 2:
        owner->state = CHEST_STATE_CLOSE_LID;
        break;
    }
}
#pragma pop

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
