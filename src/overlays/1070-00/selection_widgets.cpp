#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/text_marker.h"
#include "overlays/1067-00/grid_marker.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/selection_widgets.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/PhysicSimulationCharacter.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/transform_list.h"
#include "main/decode.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/field_frame.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "main/sound.h"
#include "vu0.h"
#include "overlays/lib/quaternion.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/FldScenario.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/height_map_object.h"
#include "angle.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/model.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/depth_of_field.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/MapManager.h"
#include "overlays/1067-00/HeroCharacter.h"
#include "overlays/1067-00/menu_camera.h"

inline FieldGsRegisterTransform::~FieldGsRegisterTransform()
{
}

extern u8 g_default_bounding_sphere[];

extern const char g_cselectcur_cpp_name[];

extern FieldMenuRuntime* g_menu_runtime;

static const float CURSOR_GLIDE_SECONDS = 0.05f;

static const float UNDERLINE_HEIGHT = 2.2f;

static const float GLYPH_HEIGHT = 24.0f;

void func_001EB5E0(void* object)
{
}

/**
 * @brief Select an entry and jump the selection widget onto it.
 * @param index Entry to select.
 */
void FieldSelectionWidget::set_selection(u16 index)
{
    u16 current;
    float x;
    float y;
    selected = index;
    current = selected;
    y = y_origin + (float)current * y_step;
    x = x_origin + x_step * (float)(current % columns);
    position.x = x;
    position.y = y;
    arrived = 1;
    needs_redraw = 1;
}

/**
 * @brief Select the first entry and jump onto it.
 */
void FieldSelectionWidget::reset_selection()
{
    u16 current;
    float x;
    float y;
    selected = 0;
    current = selected;
    y = y_origin + (float)current * y_step;
    x = x_origin + x_step * (float)(current % columns);
    position.x = x;
    position.y = y;
    arrived = 1;
    needs_redraw = 1;
}

/**
 * @brief Read the selection widget's selected entry.
 * @return Selected entry.
 */
u16 FieldSelectionWidget::get_selection()
{
    return selected;
}

/**
 * @brief Move the selector in the requested direction.
 * @param direction Zero or three moves backward; one or two moves forward.
 * @return Zero after moving, one while movement is incomplete, two at the lower limit, or three at the upper limit.
 */
u8 FieldSelectionWidget::move_selection(u16 direction)
{
    s32 current;
    float px;
    float py;

    if (!arrived)
    {
        return 1;
    }

    switch (direction)
    {
    case SELECTION_UP:
    case SELECTION_LEFT:
        if (selected > 0)
        {
            selected--;
        }
        else if (wrap)
        {
            selected = last_index;
        }
        else
        {
            return 2;
        }

        break;
    case SELECTION_DOWN:
    case SELECTION_RIGHT:
        if (selected < last_index)
        {
            selected++;
        }
        else if (wrap)
        {
            selected = 0;
        }
        else
        {
            return 3;
        }

        break;
    default:
        return 1;
    }

    current = selected;
    px = x_origin + x_step * (float)(current % columns);
    py = y_origin + (float)(u32)current * y_step;
    set_move_target(px, py, CURSOR_GLIDE_SECONDS);
    field_play_menu_sound(g_menu_runtime->manager, MENU_SOUND_CURSOR);
    return 0;
}

/**
 * @brief Configure the selector's grid and place it on an entry.
 * @param columns Column count.
 * @param rows Row count.
 * @param snap One to jump straight to the entry instead of gliding.
 * @param value Selected entry.
 * @param wrap Nonzero to wrap around at either end.
 * @param x Horizontal origin.
 * @param y Vertical origin.
 * @param x_step Horizontal spacing.
 * @param y_step Vertical spacing.
 * @return One when the position was set up.
 */
s32 FieldSelectionWidget::setup_selection_grid(u8 columns, u8 rows, u8 snap, u16 value, u8 wrap, float x, float y,
                                               float x_step, float y_step)
{
    float px;
    float py;
    x_origin = x;
    y_origin = y;
    this->columns = columns;
    this->rows = rows;
    this->x_step = x_step;
    this->y_step = y_step;
    selected = value;
    this->wrap = wrap;
    this->snap = snap;
    last_index = columns * rows - 1;
    u32 current = selected;
    px = x_origin + this->x_step * (float)((s32)current % this->columns);
    py = y_origin + (float)current * this->y_step;

    switch (this->snap)
    {
    case 1:
        position.x = px;
        position.y = py;
        arrived = 1;
        needs_redraw = 1;
        break;
    }

    return lib_moving_widget_init_position(this, px, py) != 0;
}

/** @brief Destroy the selector. */
FieldSelectionWidget::~FieldSelectionWidget()
{
}

/** @brief Start the selector with every counter and field cleared. */
FieldSelectionWidget::FieldSelectionWidget()
{
    columns = 0;
    rows = 0;
    x_step = 0;
    y_step = 0;
    x_origin = 0;
    y_origin = 0;
    selected = 0;
    wrap = 0;
    snap = 0;
    last_index = 0;
}

/**
 * @brief Move the marker over its target text.
 * @param marker Marker to move.
 */
static inline void follow_target(FieldTextUnderline* marker)
{
    LibTextWidget* text = static_cast<LibTextWidget*>(marker->target);

    if (text != 0)
    {
        marker->set_rect(text->rect.x, text->draw_scale_y + (text->rect.y + GLYPH_HEIGHT * text->draw_scale_y), text->extent.width, UNDERLINE_HEIGHT);
    }
}

/**
 * @brief Move the marker over its target text.
 * @param marker Marker to move.
 */
void update_text_underline(FieldTextUnderline* marker)
{
    follow_target(marker);
}

/**
 * @brief Set the marker's target text and move the marker over it.
 * @param target Text to follow, or null.
 */
void FieldTextUnderline::set_underline_target(LibTextWidget* target)
{
    this->target = target;

    if (this->target != 0)
    {
        follow_target(this);
    }
}

/**
 * @brief Attach the marker to a target text and place it there.
 * @param target Text to follow, or null to place the marker at the origin with no size.
 * @param color Packed marker color.
 */
void FieldTextUnderline::init_text_underline(LibTextWidget* target, u32 color)
{
    this->target = target;

    if (this->target != 0)
    {
        lib_marker_init_rectangle(this, target->extent.unk00, target->extent.unk04, target->extent.width, UNDERLINE_HEIGHT);
    }
    else
    {
        lib_marker_init_rectangle(this, 0.0f, 0.0f, 0.0f, 0.0f);
    }

    set_bright_color(color);
}

/** @brief Destroy the item. */
inline LibMarker::~LibMarker()
{
}

/** @brief Destroy the Field target marker. */
FieldTextUnderline::~FieldTextUnderline()
{
}

/** @brief Start the item with its list kind set to 6. */
inline LibMarker::LibMarker()
{
    kind = 6;
}

/** @brief Start the marker with no target and tracking off. */
FieldTextUnderline::FieldTextUnderline()
    : target(0), tracking(0)
{
}

/**
 * @brief Save the grid's column and row counts.
 * @param grid Grid to update.
 * @param columns Column count.
 * @param rows Row count.
 */
static inline void save_cells(FieldGridSelector* grid, s16 columns, s16 rows)
{
    grid->saved_columns = columns;
    grid->saved_rows = rows;
}

/**
 * @brief Save the grid's cell spacing.
 * @param grid Grid to update.
 * @param x Horizontal spacing.
 * @param y Vertical spacing.
 */
static inline const float* save_spacing(FieldGridSelector* grid, float x, float y)
{
    grid->saved_x_spacing = x;
    grid->saved_y_spacing = y;
    return &grid->saved_x_spacing;
}

/**
 * @brief Save the grid layout and move the marker over a grid entry.
 * @param index Entry index; negative leaves the marker alone.
 * @param size Positive entry width.
 * @return One when moved, zero for no grid, a nonpositive size or a negative index.
 */
s32 FieldGridUnderline::move_grid_underline(s16 index, float size)
{
    FieldGridSelector* cells;

    if (grid == 0)
    {
        return 0;
    }

    if (size <= 0.0f || index < 0)
    {
        return 0;
    }

    entry_width = size;
    cells = grid;
    save_cells(cells, cells->width, cells->height);
    FieldGridSelector* source = grid;
    // TODO: The cast looks redundant, but it's what gives spacing its own register here.
    const float* spacing = (const float*)save_spacing(source, source->x_spacing, source->y_spacing);
    s32 columns = cells->saved_columns;
    float y = vertical_scale + (origin_y + spacing[1] * (float)(index / columns) + GLYPH_HEIGHT * vertical_scale);
    set_rect(origin_x + spacing[0] * (float)(index % columns), y, entry_width, UNDERLINE_HEIGHT);
    return 1;
}

/**
 * @brief Place the underline at a position with a width, when it has a grid.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Underline width; zero leaves it alone.
 * @return One when placed, otherwise zero.
 */
s32 FieldGridUnderline::place_underline(float x, float y, float width)
{
    if (grid == 0)
    {
        return 0;
    }

    if (width == 0.0f)
    {
        return 0;
    }

    entry_width = width;
    set_rect(x, y, width, UNDERLINE_HEIGHT);
    return 1;
}

#pragma push
#pragma auto_inline on
/** @brief Clear the saved layout and set the grid up at the origin. */
FieldGridSelector::FieldGridSelector()
{
    saved_rows = 0;
    saved_columns = 0;
    saved_y_spacing = 0;
    saved_x_spacing = 0;
    init_grid_selector(0.0f, 0.0f);
}
#pragma pop

/**
 * @brief Set the marker's grid, origin, size and color.
 * @param target Grid to follow, or null to make a new one.
 * @param color Packed marker color.
 * @param x Horizontal origin.
 * @param y Vertical origin.
 * @param width Positive marker width.
 * @param scale Vertical scale.
 * @return Zero for a nonpositive width, otherwise one.
 */
s32 FieldGridUnderline::init_grid_underline(FieldGridSelector* target, u32 color, float x, float y, float width, float scale)
{
    if (width <= 0.0f)
    {
        return 0;
    }

    if (target == 0)
    {
        grid = new (618, g_cselectcur_cpp_name) FieldGridSelector;
    }
    else
    {
        grid = target;
    }

    origin_x = x;
    origin_y = y;
    vertical_scale = scale;
    lib_marker_init_rectangle(this, origin_x, scale + (origin_y + GLYPH_HEIGHT * scale), width, UNDERLINE_HEIGHT);
    set_bright_color(color);
    entry_width = width;
    return 1;
}

/** @brief Destroy the transform base. */
inline LibCallbackTransform::~LibCallbackTransform()
{
}

#pragma push
#pragma auto_inline on
/** @brief Destroy the cursor. */
LibSelectionCursor::~LibSelectionCursor()
{
}
#pragma pop

/** @brief Destroy the grid marker. */
FieldGridUnderline::~FieldGridUnderline()
{
}

// TODO: The game clears the origin and grid, then the whole rectangle again; I don't know what the original wrote.
/** @brief Construct the marker with no grid and unit vertical scale. */
FieldGridUnderline::FieldGridUnderline()
{
    origin_x = origin_y = 0.0f;
    grid = 0;
    origin_x = 0.0f;
    origin_y = 0.0f;
    entry_width = 0.0f;
    vertical_scale = 1.0f;
}

/**
 * @brief Set the stepped value and its limit, then move the grid to an entry.
 * @param value Starting value; a positive value also selects that entry.
 * @param limit One past the largest value.
 * @param x Horizontal offset from the cursor.
 * @param y Vertical offset from the cursor.
 * @return Always one.
 */
s32 FieldSteppedGridSelector::configure_stepper(s16 value, s8 limit, float x, float y)
{
    s32 width;
    s32 count;
    float second;
    float first;
    this->value = value;
    this->limit = limit - 1;
    offset_x = x;
    offset_y = y;
    origin_x = x + position.x;
    origin_y = 16.0f + (y + position.y);

    if (value > 0)
    {
        index = value;
        selected = index + row_count * this->width;
    }

    width = this->width;
    count = index;
    second = origin_y + y_spacing * (float)(count / width);
    first = origin_x + x_spacing * (float)(count % width);
    position.x = first;
    position.y = second;
    arrived = 1;
    geometry_dirty = 1;
    return 1;
}

/** @brief Run the cursor owner's states. */
void FieldCursorParker::update()
{
    LibSelectionCursor* current;

    switch (state)
    {
    case CURSOR_PARKER_IDLE:
        break;
    case CURSOR_PARKER_PARK:
        current = cursor;

        if (current->arrived)
        {
            current->position.x = CURSOR_PARK_POSITION;
            current->position.y = CURSOR_PARK_POSITION;
            current->arrived = 1;
            current->geometry_dirty = 1;
            cursor->draws_enabled = 0;
            state = CURSOR_PARKER_PARKED;
        }

        break;
    case CURSOR_PARKER_PARKED:
        break;
    case CURSOR_PARKER_READY:
        break;
    case 4:
        break;
    }
}

/**
 * @brief Create the cursor.
 * @return Zero when it could not be created.
 */
s32 FieldCursorParker::create_cursor()
{
    cursor = new (461, g_cselectcur_cpp_name) LibSelectionCursor;

    if (cursor == 0)
    {
        debug_report_error(463, g_cselectcur_cpp_name, 0xEA98, 0, 0, 0, 0);
        return 0;
    }

    lib_queue_display_object(g_field_runtime, cursor);
    cursor->init(1, 0, 0, CURSOR_PARK_POSITION, CURSOR_PARK_POSITION, 0.0f);
    cursor->draws_enabled = 0;
    state = CURSOR_PARKER_READY;
    return 1;
}

/** @brief Destroy the cursor owner. */
FieldCursorParker::~FieldCursorParker()
{
}

/** @brief Start without a cursor. */
FieldCursorParker::FieldCursorParker()
    : cursor(0), state(0)
{
}

/**
 * @brief Select a grid entry and move the cursor onto it.
 * @param object Grid to update.
 * @param value Entry index.
 */
void select_grid_cell(FieldGridSelector* object, u8 value)
{
    s32 index;
    s32 width;
    float y;
    float x;
    object->selected = value;
    object->row_count = 0;
    object->index = value;

    switch (object->layout)
    {
    case GRID_LAYOUT_LIST:
        index = object->index;
        y = object->origin_y + (float)index * object->y_spacing;
        x = object->origin_x + object->x_spacing * (float)(index % object->width);
        object->position.x = x;
        object->position.y = y;
        object->arrived = 1;
        object->geometry_dirty = 1;
        break;
    case GRID_LAYOUT_TWO_ROWS:
        width = object->width;
        index = object->index;

        if (index < width)
        {
            y = object->origin_y;
            x = object->origin_x + (float)index * object->x_spacing;
            object->position.x = x;
            object->position.y = y;
            object->arrived = 1;
            object->geometry_dirty = 1;
        }
        else
        {
            y = object->origin_y + object->y_spacing;
            x = object->origin_x + object->x_spacing * (float)(index - width);
            object->position.x = x;
            object->position.y = y;
            object->arrived = 1;
            object->geometry_dirty = 1;
        }

        object->selected = object->index + object->row_count * object->width;
        break;
    case GRID_LAYOUT_GRID:
        s32 columns = object->width;
        index = object->index;
        y = object->origin_y + object->y_spacing * (float)(index / columns);
        x = object->origin_x + object->x_spacing * (float)(index % columns);
        object->position.x = x;
        object->position.y = y;
        object->arrived = 1;
        object->geometry_dirty = 1;
        object->selected = object->index + object->row_count * object->width;
        break;
    }
}

/**
 * @brief Select the first grid entry and move the cursor onto it.
 * @param object Grid to reset.
 */
void reset_grid_selection(FieldGridSelector* object)
{
    s32 index;
    float y;
    float x;
    object->selected = 0;
    object->row_count = 0;
    object->index = 0;

    switch (object->layout)
    {
    case GRID_LAYOUT_LIST:
        index = object->index;
        y = object->origin_y + object->y_spacing * (float)(index / object->height);
        x = object->origin_x + object->x_spacing * (float)(index % object->width);
        object->position.x = x;
        object->position.y = y;
        object->arrived = 1;
        object->geometry_dirty = 1;
        break;
    }
}

/**
 * @brief Glide the cursor to the selected grid entry.
 * @param object Grid to update.
 */
void glide_to_grid_cell(FieldGridSelector* object)
{
    s32 width = object->width;
    s32 index = object->index;
    object->set_move_target(object->origin_x + object->x_spacing * (float)(index % width),
                object->origin_y + object->y_spacing * (float)(index / width), CURSOR_GLIDE_SECONDS);
}

/**
 * @brief Store a grid's current cell number.
 * @param grid Grid to update.
 */
static inline void store_selection(FieldGridSelector* grid)
{
    s32 row_count = grid->row_count;
    s32 width = grid->width;
    s32 index = grid->index;
    grid->selected = index + row_count * width;
}

/**
 * @brief Move the grid selection one step in a direction, scrolling or wrapping at the edges.
 * @param direction Zero up, one down, two right, three left.
 * @return The grid's scroll code: zero, two after scrolling back, three after scrolling forward.
 */
u8 FieldGridSelector::move_selection(s16 direction)
{
    s16 next = index;
    u8 width;
    s16 count;

    if (short_last_row)
    {
        width = this->width;
        count = width * this->height - width;
    }
    else
    {
        width = this->width;
        count = width * height;
    }

    switch (direction)
    {
    case SELECTION_UP:
        if (next < width)
        {
            if (wrap)
            {
                next = count - 1;
            }
            else
            {
                row_count -= width;
                move_result = GRID_MOVE_SCROLLED_BACK;

                if (row_count <= 0)
                {
                    row_count = 0;
                }

                store_selection(this);
            }
        }
        else
        {
            next -= width;
        }

        break;
    case SELECTION_DOWN:
        if (next >= count - width)
        {
            if (wrap)
            {
                next = 0;
            }
            else
            {
                row_count += width;
                move_result = GRID_MOVE_SCROLLED_FORWARD;

                if (row_count > max_scroll)
                {
                    row_count = max_scroll;
                }

                store_selection(this);
            }
        }
        else
        {
            next += width;
        }

        break;
    case SELECTION_LEFT:
        if (next == 0)
        {
            next = width - 1;
            move_result = GRID_MOVE_SCROLLED_BACK;
        }
        else
        {
            next--;
        }

        break;
    case SELECTION_RIGHT:
        if (next == count - 1)
        {
            if (wrap)
            {
                next = 0;
            }
            else
            {
                next = count - width;
                move_result = GRID_MOVE_SCROLLED_FORWARD;
            }
        }
        else
        {
            next++;
        }

        break;
    default:
        if (0 > direction || direction > SELECTION_RIGHT)
        {
            debug_report_error(291, g_cselectcur_cpp_name, 0x57, 0, 0, 0, 0);
            debug_show_errors(0);
        }

        break;
    }

    if (next != index)
    {
        index = next;
        s32 cells = this->width;
        set_move_target(origin_x + x_spacing * (float)(next % cells),
                    origin_y + y_spacing * (float)(next / cells), CURSOR_GLIDE_SECONDS);
        store_selection(this);
    }

    return move_result;
}

/**
 * @brief Store the grid's current cell number.
 * @param object Grid to update.
 */
void sync_grid_selection(FieldGridSelector* object)
{
    s32 row_count = object->row_count;
    s32 width = object->width;
    s32 index = object->index;
    object->selected = index + row_count * width;
}

/**
 * @brief Move a two-row grid selection one step, jumping between rows and wrapping or clamping at the ends.
 * @param direction Zero or one switch rows, two moves right, three moves left.
 * @return Always zero.
 */
u8 FieldGridSelector::move_two_row_selection(s16 direction)
{
    s16 next = this->index;
    s16 count;
    s16 last;
    u8 width;

    if (short_last_row)
    {
        width = this->width;
        count = width * this->height - width;
    }
    else
    {
        width = this->width;
        count = width * height;
    }

    last = count - 1;

    switch (direction)
    {
    case SELECTION_UP:
    case SELECTION_DOWN:
        if (next < width)
        {
            next += width;
        }
        else
        {
            next -= width;
        }

        break;
    case SELECTION_LEFT:
        next--;
        break;
    case SELECTION_RIGHT:
        next++;
        break;
    default:
        if (0 > direction || direction > SELECTION_RIGHT)
        {
            debug_report_error(202, g_cselectcur_cpp_name, 0x57, 0, 0, 0, 0);
            debug_show_errors(0);
        }

        break;
    }

    if (wrap == 1)
    {
        if (next > last)
        {
            next = 0;
        }

        if (next < 0)
        {
            next = last;
        }
    }
    else
    {
        if (next > last)
        {
            next = last;
        }

        if (next < 0)
        {
            next = 0;
        }
    }

    if (next != this->index)
    {
        this->index = next;

        if (this->index < this->width)
        {
            set_move_target(origin_x + (float)this->index * x_spacing, origin_y, CURSOR_GLIDE_SECONDS);
        }
        else
        {
            set_move_target(origin_x + x_spacing * (float)(this->index - this->width),
                        origin_y + y_spacing, CURSOR_GLIDE_SECONDS);
        }

        store_selection(this);
    }

    return 0;
}

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma auto_inline on
/**
 * @brief Move the grid selection once the previous move has arrived.
 * @param direction Direction to move in.
 * @return One while still moving, otherwise the step's result.
 */
s16 FieldGridSelector::process_direction(s16 direction)
{
    if (LibMovementState::arrived == 0)
    {
        return 1;
    }

    move_result = GRID_MOVE_DONE;

    switch (layout)
    {
    case GRID_LAYOUT_LIST:
    case GRID_LAYOUT_GRID:
        move_result = move_selection(direction);
        break;
    case GRID_LAYOUT_TWO_ROWS:
        move_result = move_two_row_selection(direction);
        break;
    }

    if (move_result != 1)
    {
        field_play_menu_sound(g_menu_runtime->manager, MENU_SOUND_CURSOR);
    }

    return move_result;
}
#pragma pop

/**
 * @brief Set the grid's cell spacing.
 * @param x Horizontal spacing.
 * @param y Vertical spacing.
 */
void FieldGridSelector::set_grid_spacing(float x, float y)
{
    x_spacing = x;
    y_spacing = y;
}

/**
 * @brief Set the grid's origin.
 * @param x Origin x.
 * @param y Origin y.
 */
void FieldGridSelector::set_grid_origin(float x, float y)
{
    origin_x = x;
    origin_y = y;
}

/**
 * @brief Set the grid's size and its last cell index.
 * @param width Column count.
 * @param height Row count.
 */
void FieldGridSelector::set_grid_dimensions(u8 width, u8 height)
{
    this->width = width;
    this->height = height;
    last_index = this->width * this->height - 1;
}

/**
 * @brief Show or hide the grid's cursor.
 * @param object Grid to update.
 * @param visible Nonzero to show it.
 */
void set_grid_visible(FieldGridSelector* object, u32 visible)
{
    object->draws_enabled = visible;
}

/**
 * @brief Set the grid's origin and jump to it.
 * @param x Horizontal origin.
 * @param y Vertical origin.
 * @return Always 1.
 */
s32 FieldGridSelector::snap_grid_to(float x, float y)
{
    origin_x = x;
    origin_y = y;
    position.x = origin_x;
    position.y = y;
    arrived = 1;
    geometry_dirty = 1;
    return 1;
}

/**
 * @brief Jump to the current cell's position.
 * @return Always 1.
 */
s32 FieldGridSelector::snap_grid_to_cell()
{
    s32 columns = width;
    s32 count = index;
    float second = origin_y + y_spacing * (float)(count / columns);
    float first = origin_x + x_spacing * (float)(count % columns);
    position.x = first;
    position.y = second;
    arrived = 1;
    geometry_dirty = 1;
    return 1;
}

/**
 * @brief Place the grid's origin at an offset from the cursor, select a cell when positive, and jump to it.
 * @param index Cell to select; zero or less keeps the current one.
 * @param offset_x Horizontal offset from the cursor.
 * @param offset_y Vertical offset from the cursor.
 * @return Always 1.
 */
s32 FieldGridSelector::position_grid(s16 index, float offset_x, float offset_y)
{
    s32 columns;
    s32 count;
    float second;
    float first;
    this->offset_x = offset_x;
    this->offset_y = offset_y;
    origin_x = offset_x + position.x;
    origin_y = 16.0f + (offset_y + position.y);

    if (index > 0)
    {
        this->index = index;
        selected = this->index + row_count * width;
    }

    columns = width;
    count = this->index;
    second = origin_y + y_spacing * (float)(count / columns);
    first = origin_x + x_spacing * (float)(count % columns);
    position.x = first;
    position.y = second;
    arrived = 1;
    geometry_dirty = 1;
    return 1;
}

/**
 * @brief Clear the grid layout, start the cursor at a position and queue it for display.
 * @param x Cursor's horizontal position.
 * @param y Cursor's vertical position.
 */
void FieldGridSelector::init_grid_selector(float x, float y)
{
    width = 0;
    height = 0;
    layout = GRID_LAYOUT_LIST;
    move_result = GRID_MOVE_DONE;
    origin_x = CURSOR_PARK_POSITION;
    origin_y = CURSOR_PARK_POSITION;
    x_spacing = 0;
    y_spacing = 0;
    last_index = 0;
    unk10e = 0;
    row_count = 0;
    index = 0;
    selected = 0;
    max_scroll = 0;
    unk118 = 1;
    wrap = 1;
    short_last_row = 0;
    saved_rows = 0;
    saved_columns = 0;
    saved_y_spacing = 0;
    saved_x_spacing = 0;
    init(1, 0, 0, x, y, 0.0f);
    lib_queue_display_object(g_field_runtime, this);
}

/**
 * @brief Draw in the main list (bucket zero).
 * @param owner Owner to update.
 */
void transform_owner_set_default_draw_bucket(LibTransformOwner* owner)
{
    owner->draw_bucket = 0;
}

/**
 * @brief Draw the owner; the base draws nothing.
 * @param owner Owner; unused.
 */
void transform_owner_render(LibTransformOwner* owner)
{
}

/**
 * @brief Give the centre for Lib's oriented-box visibility test; the base has none.
 * @param owner Owner; unused.
 * @param output Receives the centre; unused.
 * @return Zero, so the test is skipped.
 */
s32 transform_owner_get_box_cull_center(LibTransformOwner* owner, void* output)
{
    return 0;
}

/**
 * @brief Fade the owner as it nears the camera; the base doesn't fade.
 * @param owner Owner; unused.
 * @param value Camera-space depth.
 * @return Whether the depth is negative.
 */
bool transform_owner_set_fade_alpha(LibTransformOwner* owner, float value)
{
    return value < 0.0f;
}

/**
 * @brief Return the bounding sphere Lib culls against; the base has Lib's shared default.
 * @return Bounding sphere.
 */
const LibVector4* transform_owner_get_bounding_sphere()
{
    return reinterpret_cast<const LibVector4*>(g_default_bounding_sphere);
}

/**
 * @brief Default matrix handler; does nothing.
 * @param owner Owner; unused.
 */
void transform_owner_build_packet(LibTransformOwner* owner)
{
}

/**
 * @brief Make a linked copy of the owner; the base can't be copied.
 * @param owner Owner; unused.
 * @return Null.
 */
LibTransformOwner* transform_owner_clone(LibTransformOwner* owner)
{
    return 0;
}

/**
 * @brief Unlink a copy and queue it for release; the base never has copies.
 * @param owner Owner; unused.
 */
void transform_owner_release_clone(LibTransformOwner* owner)
{
}

void func_001EDA90(void* object)
{
}

#pragma push
#pragma auto_inline on
/** @brief Destroy the grid. */
FieldGridSelector::~FieldGridSelector()
{
}
#pragma pop

#pragma push
#pragma auto_inline on
/** @brief Destroy the value selector. */
FieldSteppedGridSelector::~FieldSteppedGridSelector()
{
}
#pragma pop

/** @brief Follow the target text while tracking is enabled. */
void FieldTextUnderline::update_widget()
{
    if (tracking)
    {
        follow_target(this);
    }
}

/** @brief Do nothing; the grid marker only moves when told to. */
void FieldGridUnderline::update_widget()
{
}

/**
 * @brief Draw the transform in its default bucket.
 * @param transform Transform to update.
 */
void callback_transform_set_default_draw_bucket(LibCallbackTransform* transform)
{
    transform->draw_bucket = transform->default_draw_bucket;
}

/**
 * @brief Report this object's default list kind.
 * @return Always 4.
 */
s32 FieldCursorParker::get_default_list_kind()
{
    return 4;
}

/** @brief Destroy the cursor, detach this object and add it to the resident release queue. */
void FieldCursorParker::release()
{
    cursor->destroy();
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Release the selector's packet and add it to the resident release queue. */
void FieldSteppedGridSelector::destroy()
{
    lib_callback_transform_detach(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Move the grid selection, then step the value down on an up move or a scroll back, and up on a down move or a
 * scroll forward, within its limit.
 * @param direction FieldSelectionDirection to move in.
 * @return The grid's FieldGridMoveResult, or GRID_MOVE_BLOCKED when the value is already at its limit.
 */
s16 FieldSteppedGridSelector::process_direction(s16 direction)
{
    s8 current = value;
    s16 result;

    switch (direction)
    {
    case SELECTION_UP:
        if (current == 0)
        {
            return GRID_MOVE_BLOCKED;
        }

        break;
    case SELECTION_DOWN:
        if (limit == current)
        {
            return GRID_MOVE_BLOCKED;
        }

        break;
    }

    result = FieldGridSelector::process_direction(direction);

    switch (result)
    {
    case GRID_MOVE_SCROLLED_BACK:
        if (value > 0)
        {
            value -= step;
        }

        break;
    case GRID_MOVE_SCROLLED_FORWARD:
        if (value <= limit)
        {
            value += step;
        }

        break;
    case GRID_MOVE_DONE:
        switch (direction)
        {
        case SELECTION_UP:
            if (value > 0)
            {
                value -= step;
            }

            break;
        case SELECTION_DOWN:
            if (value <= limit)
            {
                value += step;
            }

            break;
        }

        break;
    case GRID_MOVE_BLOCKED:
        break;
    }

    return result;
}

/** @brief Start the value selector at zero. */
FieldSteppedGridSelector::FieldSteppedGridSelector()
{
    value = 0;
    limit = 0;
    step = 0;
}
