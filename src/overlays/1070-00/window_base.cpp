#include "include_asm.h"
#include "overlays/1070-00/text_002E55F0.h"
#include "overlays/1070-00/text_002649B0.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/1067-00/list_window.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/resource_widgets.h"
#include "overlays/1067-00/text_transform.h"
#include "vu0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/script_object.h"
#include "main/resident_data.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/camera_context.h"
#include "main/sound.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/window_base.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_windows.h"
#include "overlays/lib/color_fade.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/cequip/cequip.h"
#include "overlays/cstatus/text.h"
#include "overlays/cskill/text.h"
#include "overlays/citem/citem.h"
#include "overlays/cconfig/config_controller.h"
#include "overlays/cmc/cmc.h"
#include "overlays/ctactics/ctactics.h"
#include "overlays/cshop/cshop.h"
#include "overlays/citemcreation/item_creation_state.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/text_marker.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/path_motion.h"
#include "overlays/lib/vector.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/model_entries.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/tooltip_frame.h"
#include "gs.h"
#include "overlays/1067-00/status_damage.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/1067-00/resource_buffer_loader.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/shutdown_sequence.h"
#include "overlays/lib/depth_of_field.h"
#include "main/sound_set.h"
#include "main/utility.h"
#include "overlays/1067-00/row_containers.h"
#include "overlays/lib/widget_aggregate.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/list_indicator_inlines.h"
#include "overlays/1067-00/music_loader.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/field_sounds.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/1070-00/debug_build.h"

extern const char D_336390[];

void func_002E5630(void* object)
{
}

void func_002E5640(void* object)
{
}

void func_002E5650(void* object)
{
}

void func_002E5660(void* object)
{
}

/** @brief Count down the page delay, then move the selection and scroll the rows, or redraw the rows when asked. */
void FieldMenuListWindow::update()
{
    if (this->FieldMenuListNavigator::page_delay)
    {
        this->FieldMenuListNavigator::page_delay--;
    }

    if (this->FieldMenuListNavigator::input_active)
    {
        s32 active = static_cast<LibMovingWidget*>(this->FieldMenuListNavigator::list_cursor)->arrived != 0;
        active = active ? this->FieldMenuListNavigator::pad29[1] == 0 : active;

        if (active)
        {
            this->FieldMenuListNavigator::selected_index = this->FieldMenuListNavigator::cursor_cell + this->FieldMenuListNavigator::top_row * this->FieldMenuListNavigator::columns;
            FieldRuntime* runtime = g_field_runtime;
            FieldRuntime::ButtonMap* buttons = runtime->button_map;
            u16 pressed = runtime->inputs[0].pressed;

            if (!(pressed & buttons->buttons[0]) && (pressed & buttons->buttons[1]))
            {
                this->FieldMenuListNavigator::selected_index = -1;
            }

            (&static_cast<FieldMenuListNavigator&>(*this))->handle_navigation();
        }

        (&static_cast<FieldMenuListNavigator&>(*this))->step_scroll();
    }
    else if (this->FieldMenuListNavigator::refresh_pending)
    {
        this->refresh_rows(this->FieldMenuListNavigator::top_row);
        this->FieldMenuListNavigator::refresh_pending = 0;
    }
}

/**
 * @brief Move the selection marker under a widget, creating the marker on first use.
 * @param target Widget to underline, or null to hide the marker.
 * @param color Packed marker color.
 */
void FieldMenuListWindow::set_selection_marker(LibDrawWidget* target, u32 color)
{
    if (!this->selection_marker)
    {
        this->selection_marker = new (462, D_336390) FieldTextUnderline;
        this->selection_marker->init_text_underline(static_cast<LibTextWidget*>(target), color);
        lib_container_attach_widget(this->FieldMenuWindow::window_container, this->selection_marker);

        if (this->FieldMenuListNavigator::marker_tracks)
        {
            this->selection_marker->tracking = 1;
        }
    }

    if (target)
    {
        if (this->FieldMenuListNavigator::pad29[1] == 0 || this->FieldMenuListNavigator::marker_tracks)
        {
            this->selection_marker->visible = 1;

            if (this->FieldMenuListNavigator::marker_tracks && this->FieldMenuListNavigator::pad29[1] == 2 && (s8)this->FieldMenuListNavigator::pad29[0] > 0)
            {
                this->selection_marker->visible = 0;
            }

            this->selection_marker->set_underline_target(static_cast<LibTextWidget*>(target));
            this->selection_marker->set_bright_color(color);
            update_text_underline(this->selection_marker);
        }
    }
    else
    {
        this->selection_marker->visible = 0;
    }
}

s32 func_002E5890(void* object)
{
    return 1;
}

/** @brief Release the list window and its base display lists. */
FieldMenuListWindow::~FieldMenuListWindow()
{
}

/** @brief Initialize the list window and its display slots. */
FieldMenuListWindow::FieldMenuListWindow()
{
    FieldMenuListNavigator::list_cursor = 0;
    FieldMenuListNavigator::scroll_indicator = 0;
    selection_marker = 0;
    list_entry_count = 0;
    FieldMenuListNavigator::enabled_directions = 0;
    FieldMenuListNavigator::pad30[0] = 0;
    input_active = 0;
    refresh_pending = 0;
    FieldMenuListNavigator::list_category = 0xFF;

    for (s32 i = 0; i <= 14; i++)
    {
        row_texts[i] = 0;
    }

    FieldMenuWindow();
    FieldMenuListNavigator::marker_tracks = 0;
}

static const u16 LIST_BLOCKING_BUTTONS =
    PAD_L2 | PAD_R2 | PAD_L1 | PAD_R1 | PAD_TRIANGLE | PAD_CIRCLE | PAD_CROSS | PAD_SQUARE;

/**
 * @brief Move the list selection with the direction buttons and page with the shoulder buttons.
 * @return True when the selection, scroll or page changed (a cursor sound is played).
 */
bool FieldMenuListNavigator::handle_navigation()
{
    if (entry_count < 2)
    {
        return false;
    }

    bool changed = false;
    bool enabled = true;

    if (pad30[0])
    {
        u16 held = g_field_runtime->inputs[0].held;
        u16 pressed = g_field_runtime->inputs[0].pressed;

        if (g_field_runtime->inputs[0].repeated & LIST_BLOCKING_BUTTONS)
        {
            enabled = false;
        }

        if (held & LIST_BLOCKING_BUTTONS)
        {
            enabled = false;
        }

        if (pressed & LIST_BLOCKING_BUTTONS)
        {
            enabled = false;
        }
    }

    s32 index = cursor_cell;
    s32 scroll = 0;
    s32 page = 0;
    u16 buttons = g_field_runtime->inputs[0].repeated;

    if (buttons & PAD_UP)
    {
        if ((enabled_directions & 1) && enabled)
        {
            if (index < columns)
            {
                scroll--;
            }
            else
            {
                index -= columns;
            }
        }
    }
    else if (buttons & PAD_DOWN)
    {
        if ((enabled_directions & 2) && enabled)
        {
            if (index >= columns * (visible_rows - 1))
            {
                scroll++;
            }
            else
            {
                index += columns;
            }
        }
    }
    else if (buttons & PAD_LEFT)
    {
        if ((enabled_directions & 4) && enabled)
        {
            if (columns > 1)
            {
                if (index == 0)
                {
                    index = columns - 1;
                    scroll--;
                }
                else
                {
                    index--;
                }
            }
        }
    }
    else if (buttons & PAD_RIGHT)
    {
        if ((enabled_directions & 8) && enabled)
        {
            if (columns > 1)
            {
                if (index == columns * visible_rows - 1)
                {
                    index = columns * (visible_rows - 1);
                    scroll++;
                }
                else
                {
                    index++;
                }
            }
        }
    }
    else if ((buttons & PAD_L1) && page_delay == 0)
    {
        page_delay = 4;

        if (top_row > 0)
        {
            page--;
        }
        else
        {
            index = index % columns;
        }
    }
    else if ((buttons & PAD_R1) && page_delay == 0)
    {
        page_delay = 4;

        if (top_row < max_scroll)
        {
            page++;
        }
        else
        {
            index = index % columns + columns * (visible_rows - 1);
        }
    }

    if (index != cursor_cell)
    {
        cursor_cell = index;
        float duration = scroll ? 0.06666667f : 0.05f;
        LibMovingWidget* selector = (LibMovingWidget*)list_cursor;
        selector->set_move_target(cursor_x + (float)(column_width * (index % columns)),
                                  cursor_y + (float)(row_height * (index / columns)), duration);
        changed = true;
    }

    if ((scroll < 0 && top_row > 0) || (scroll > 0 && top_row < max_scroll))
    {
        pad29[0] = scroll;
        changed = true;
        pad29[1] = 1;
    }

    if (page != 0)
    {
        if (page < 0)
        {
            top_row -= visible_rows;

            if (top_row < 0)
            {
                top_row = 0;
            }
        }
        else
        {
            top_row += visible_rows;

            if (top_row > max_scroll)
            {
                top_row = max_scroll;
            }
        }

        refresh_rows(top_row);
        LibListIndicator* indicator = (LibListIndicator*)scroll_indicator;
        indicator->position = 100.0f * (scroll_progress + (float)(top_row * row_height)) / (float)(total_rows * row_height);
        indicator->needs_redraw = 1;
        changed = true;
    }

    if (changed)
    {
        resident_sound_play(g_sound, 0, 0, 0, 127, 64, 0);
    }

    return changed;
}

/**
 * @brief Store the selected entry and report whether confirm or cancel was pressed.
 * @param object List state.
 * @return 1 for confirm, 0xFFFF for cancel (the selected entry becomes -1), otherwise 0.
 */
u16 poll_list_choice(FieldMenuListState* object)
{
    object->selected_index = object->cursor_cell + object->top_row * object->columns;
    FieldRuntime* runtime = g_field_runtime;
    FieldRuntime::ButtonMap* buttons = runtime->button_map;
    u16 pressed = runtime->inputs[0].pressed;
    s32 result = 0;

    if (pressed & buttons->buttons[0])
    {
        result = 1;
    }
    else if (pressed & buttons->buttons[1])
    {
        result = -1;
        object->selected_index = result;
    }

    return result;
}

/**
 * @brief Step the list's row scroll and move the scroll indicator with it.
 */
void FieldMenuListNavigator::step_scroll()
{
    if (pad29[1] == 1)
    {
        scroll_progress = 0.0f;
        pad29[1] = 2;

        if ((s8)pad29[0] < 0)
        {
            refresh_rows(top_row - 1);
            scroll_offset = -row_height;
        }
    }

    if (pad29[1] == 2)
    {
        float step = (float)(u32)row_height / 4.0f * g_field_runtime->rate;

        if ((s8)pad29[0] < 0)
        {
            scroll_progress -= step;
            scroll_offset += step;

            if (scroll_offset >= 0.0f)
            {
                scroll_offset = 0.0f;
                scroll_progress = 0.0f;
                top_row--;
                pad29[1] = 0;
            }
        }
        else
        {
            scroll_progress += step;
            float position = scroll_offset - step;
            scroll_offset = position;

            if (position <= -(float)(u32)row_height)
            {
                scroll_offset = 0.0f;
                scroll_progress = 0.0f;
                top_row++;
                refresh_rows(top_row);
                pad29[1] = 0;
            }
        }

        set_scroll_position(scroll_offset);
        LibListIndicator* indicator = (LibListIndicator*)scroll_indicator;
        indicator->position = 100.0f * (scroll_progress + (float)(top_row * row_height)) / (float)(total_rows * row_height);
        indicator->needs_redraw = 1;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/window_base", func_002E60E0);

void func_002E62E0(FieldFloatResetState* object, u8 first, u8 second, u16 third, u16 fourth)
{
    object->unk26 = first;
    object->unk27 = second;
    object->unk1a = third;
    object->unk1c = fourth;
    object->unk08 = object->unk34;
    object->unk0c = object->unk38;
    object->unk22 = 0;
    object->unk28 = 0;
    object->unk2c = 0;
}

/**
 * @brief Follow the parent-window chain to its root.
 * @return Outermost parent, or this window when it has no parent.
 */
void* FieldMenuWindow::get_root_window()
{
    FieldMenuWindow* window = this;

    if (window->get_parent_window())
    {
        do
        {
            window = (FieldMenuWindow*)window->get_parent_window();
        } while (window->get_parent_window());
    }

    return window;
}

/**
 * @brief Lock the window's input and ask the menu manager to switch menus.
 * @param code Menu to switch to (a FieldMenuId).
 * @param flags Argument for the new menu, or a FieldMenuArgument value.
 */
void FieldMenuWindow::set_state(u8 code, u16 flags)
{
    set_input_locked(1);
    next_menu = code;
    menu_argument = flags;
}

void func_002E63D0(FieldByteTargetOwner10* object, u8 value)
{
    FieldByteTargetCB* target = object->unk10;

    if (target != 0)
    {
        target->unkCB = value;
    }
}

/**
 * @brief Show or hide the widgets in the selected widget lists.
 * @param flag Visibility flag; grids get the full word, the other widgets its low byte.
 * @param list_mask WINDOW_LIST_* bits selecting the lists.
 */
void FieldMenuWindow::set_lists_visible(u32 flag, u32 list_mask)
{
    if (list_mask & WINDOW_LIST_PANELS)
    {
        FieldListNode* node = panels.head->next;
        u8 value = flag;

        for (; node; node = node->next)
        {
            static_cast<LibWidget*>(node->value)->visible = value;
        }
    }

    if (list_mask & WINDOW_LIST_TEXTS)
    {
        FieldListNode* node = texts.head->next;
        u8 value = flag;

        for (; node; node = node->next)
        {
            static_cast<LibWidget*>(node->value)->visible = value;
        }
    }

    if (list_mask & WINDOW_LIST_GRIDS)
    {
        for (FieldListNode* node = grids.head->next; node; node = node->next)
        {
            set_grid_visible(static_cast<FieldGridSelector*>(node->value), flag);
        }

        FieldListNode* node = steppers.head->next;
        u8 value = flag;

        for (; node; node = node->next)
        {
            static_cast<FieldGridSelector*>(node->value)->draws_enabled = value;
        }
    }

    if (list_mask & WINDOW_LIST_NUMBERS)
    {
        FieldListNode* node = numbers.head->next;
        u8 value = flag;

        for (; node; node = node->next)
        {
            static_cast<LibWidget*>(node->value)->visible = value;
        }
    }

    if (list_mask & WINDOW_LIST_LABELS)
    {
        FieldListNode* node = string_labels.head->next;
        u8 value = flag;

        for (; node; node = node->next)
        {
            static_cast<LibWidget*>(node->value)->visible = value;
        }
    }

    if (list_mask & WINDOW_LIST_MARKERS)
    {
        FieldListNode* node = markers.head->next;
        u8 value = flag;

        for (; node; node = node->next)
        {
            static_cast<LibWidget*>(node->value)->visible = value;
        }
    }

    if (list_mask & WINDOW_LIST_IMAGES)
    {
        FieldListNode* node = images.head->next;
        u8 value = flag;

        for (; node; node = node->next)
        {
            static_cast<LibWidget*>(node->value)->visible = value;
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/window_base", func_002E6620);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/window_base", func_002E67B0);

/** @brief Destroy the window's grids, steppers and container, then queue the window for release. */
void FieldMenuWindow::destroy_window()
{
    void* grid = 0;

    while (grids.pop_grid(&grid))
    {
        ((LibListObject*)grid)->destroy();
    }

    void* stepper = 0;

    while (steppers.pop_stepper(&stepper))
    {
        ((LibListObject*)stepper)->destroy();
    }

    if (window_container)
    {
        static_cast<LibCallbackTransform&>(*window_container).destroy();
    }

    resident_enqueue_object(g_resident_release_queues, this);
}

FieldMenuWindow::~FieldMenuWindow()
{
}

FieldMenuWindow::FieldMenuWindow()
{
    resource_slot = 0;
    next_menu = 0;
    menu_argument = FIELD_MENU_KEEP_ARGUMENT;
    input_locked = 0;
    window_container = 0;
    parent_window = 0;
    next_window = 0;
    direction_presses = 0;
    container_y = 0.0f;
    container_x = 0;
}
