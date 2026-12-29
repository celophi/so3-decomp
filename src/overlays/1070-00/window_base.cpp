#include "include_asm.h"
#include "overlays/1067-00/list_window.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/resource_widgets.h"
#include "overlays/1067-00/text_transform.h"
#include "vu0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/menu_resources.h"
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
#include "overlays/1067-00/script_message_window.h"
#include "overlays/1067-00/script_party_commands.h"
#include "types.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/script_actor_commands.h"

extern const char g_cbasewindow_cpp_name[];

/**
 * @brief Do nothing; lists that show record rows refresh them here.
 * @param start First record index.
 */
void FieldMenuListNavigator::refresh_rows(s32 start)
{
}

/**
 * @brief Do nothing; lists that show record rows place them here.
 * @param start Base vertical coordinate.
 */
void FieldMenuListNavigator::set_scroll_position(float start)
{
}

/**
 * @brief Do nothing; list windows with their own displays show and hide them here.
 * @param value Nonzero to show them.
 * @param alternate Nonzero for a full-brightness cursor, zero for a dimmed one.
 */
void FieldMenuListWindow::set_list_visible(u32 value, u32 alternate)
{
}

/**
 * @brief Do nothing; list windows with categories show one here.
 * @param category Category to show.
 */
void FieldMenuListWindow::show_category(u8 category)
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
        this->selection_marker = new (462, g_cbasewindow_cpp_name) FieldTextUnderline;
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

/**
 * @brief Report success without creating anything; list windows with their own displays create them here.
 * @param associated Resource slot for the text.
 * @return One.
 */
s32 FieldMenuListWindow::create_list_widgets(u32 associated)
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

/**
 * @brief Store the selector coordinates and enable position updates.
 * @param selector Selector widget to update.
 * @param x Horizontal position.
 * @param y Vertical position.
 */
static inline void set_selector_position(LibMovingWidget* selector, float x, float y)
{
    selector->LibMovementState::position.x = x;
    selector->LibMovementState::position.y = y;
    selector->arrived = 1;
    selector->needs_redraw = 1;
}

/**
 * @brief Set the entry count, scroll to a row and place the cursor on a cell.
 * @param count Number of entries.
 * @param start Top row.
 * @param selected Cursor cell within the visible rows.
 */
void FieldMenuListNavigator::configure_selection(s32 count, s32 start, s32 selected)
{
    this->entry_count = count;
    this->total_rows = (this->entry_count + this->columns - 1) / this->columns;
    this->max_scroll = this->total_rows - this->visible_rows;

    if (this->max_scroll < 0)
    {
        this->max_scroll = 0;
    }

    this->top_row = start;
    this->refresh_rows(this->top_row);
    this->scroll_progress = 0.0f;
    this->scroll_offset = 0.0f;
    this->pad29[1] = 0;
    this->set_scroll_position(this->scroll_offset);
    this->cursor_cell = selected;
    set_selector_position((LibMovingWidget*)this->list_cursor,
                          this->cursor_x + (float)(this->column_width * (this->cursor_cell % this->columns)),
                          this->cursor_y + (float)(this->row_height * (this->cursor_cell / this->columns)));
    this->list_cursor->needs_redraw = 1;
    LibListIndicator* indicator = (LibListIndicator*)this->scroll_indicator;
    indicator->extent = 100.0f * (u32)this->visible_rows / (u32)this->total_rows;
    indicator->needs_redraw = 1;
    indicator = (LibListIndicator*)this->scroll_indicator;
    indicator->position = 100.0f * (this->scroll_progress + (float)(this->top_row * this->row_height)) / (float)(this->total_rows * this->row_height);
    indicator->needs_redraw = 1;
}

/**
 * @brief Set the list's grid layout and put the cursor on the first entry.
 * @param object List state.
 * @param columns Number of columns.
 * @param visible_rows Number of rows shown at once; its low byte is stored.
 * @param column_width Horizontal distance between columns.
 * @param row_height Vertical distance between rows.
 */
void configure_list_layout(FieldMenuListState* object, u8 columns, u32 visible_rows, u16 column_width, u16 row_height)
{
    object->columns = columns;
    object->visible_rows = visible_rows;
    object->column_width = column_width;
    object->row_height = row_height;
    object->cursor_x = object->cursor_origin_x;
    object->cursor_y = object->cursor_origin_y;
    object->top_row = 0;
    object->cursor_cell = 0;
    object->page_delay = 0;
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

/**
 * @brief Show or hide the window's container.
 * @param flag Visibility flag.
 */
void FieldMenuWindow::set_visible(u32 flag)
{
    if (window_container)
    {
        window_container->visible = flag;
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

/**
 * @brief Allocate the window's container and queue it for display.
 * @param window Window to give a container.
 * @return Zero when the allocation failed, otherwise one.
 */
static inline u8 create_window_container(FieldMenuWindow* window)
{
    window->window_container = new (60, g_cbasewindow_cpp_name) LibContainer;

    if (!window->window_container)
    {
        debug_report_error(62, g_cbasewindow_cpp_name, 0xEA7F, 0, 0, 0, 0);
        return 0;
    }

    lib_queue_display_object(g_field_runtime, window->window_container);
    return 1;
}

/**
 * @brief Create the window's container with the given settings and remember the resource slot.
 * @param associated Resource slot the window's widgets are created from.
 * @param first Container transform code.
 * @param second Container byte setting.
 * @param third Container word setting.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param z Depth.
 * @return One when the container exists and the slot is nonzero, otherwise zero.
 */
s32 FieldMenuWindow::create_placed_container(u32 associated, s32 first, s32 second, s32 third, float x, float y, float z)
{
    if (create_window_container(this) == 0 || !associated)
    {
        return 0;
    }

    lib_container_init(window_container, x, y, first, second, z, third);
    set_resource_slot(associated);
    container_x = x;
    container_y = y;
    return 1;
}

/**
 * @brief Create the window's container with default settings and remember the resource slot.
 * @param associated Resource slot the window's widgets are created from.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param code Container transform code.
 * @return One when the container exists and the slot is nonzero, otherwise zero.
 */
s32 FieldMenuWindow::create_container(u32 associated, float x, float y, s32 code)
{
    if (create_window_container(this) == 0 || !associated)
    {
        return 0;
    }

    lib_container_init(window_container, x, y, code, 0, 0.0f, 0);
    set_resource_slot(associated);
    container_x = x;
    container_y = y;
    return 1;
}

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
