#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/text_marker.h"
#include "overlays/1067-00/grid_marker.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/selection_widgets.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/label_widgets.h"

void func_466E40(void* point, float x, float y, float scale);

s32 field_play_menu_sound(struct FieldMenuManager* manager, s16 sound);

void func_421170(ItemCreationClass172870* object, float x, float y, float width, float height);

static const float CURSOR_GLIDE_SECONDS = 0.05f;

static const float UNDERLINE_HEIGHT = 2.2f;

static const float GLYPH_HEIGHT = 24.0f;

struct FieldTextBoundsView
{
    u8 unk00[0xE8];
    float x;
    float y;
    float z;
};

struct FieldUnderlineInitView
{
    u8 unk00[0x58];
    FieldTextBoundsView* target;
};

struct FieldGridLayoutView
{
    u8 unk00[0xF0];
    u8 width;
    u8 height;
    u8 layout;
    u8 move_result;
    float origin_x;
    float origin_y;
    u32 x_spacing;
    u32 y_spacing;
    u8 unk104[8];
    s16 last_index;
    s16 unk10E;
    s16 row_count;
    s16 index;
    s16 selected;
    s16 max_scroll;
    u8 unk118;
    u8 wrap;
    u8 short_last_row;
    u8 unk11B[9];
    s16 saved_columns;
    s16 saved_rows;
    u32 saved_x_spacing;
    u32 saved_y_spacing;
};

struct FieldUnderlineRectView
{
    u8 unk00[0x18];
    float x;
    float y;
    float width;
    float height;
    u8 unk28[0x14];
    u8 needs_redraw;
    u8 unk3D[0x1B];
    void* target;
    u8 unk5C[8];
    float unk64;
};

struct FieldSelectionWidgetView
{
    /**
     * @brief Clear the item selected and place the object at the first slot.
     */
    void reset_selection();

    u8 unk00[0x3C];
    u8 needs_redraw;
    u8 unk3D[0x13];
    float x;
    float y;
    u8 unk58[0x1D];
    u8 arrived;
    u8 unk76[6];
    u8 columns;
    u8 unk7D[3];
    float x_step;
    float y_step;
    float x_origin;
    float y_origin;
    u16 selected;
};

struct FieldMenuRuntimeView
{
    u8 unk00[0x10];
    struct FieldMenuManager* menu_manager;
};

extern struct FieldMenuRuntimeView* D_001B643C;

/**
 * @brief Select a coordinate node: jump to it, or glide to it with the menu sound.
 * @param object Owner of the node list.
 * @param index Node index.
 * @param direct Nonzero to jump straight to the node's position.
 * @return One when the node exists, otherwise zero.
 */
s32 select_coordinate_node(FieldCoordinateSelection* object, s32 index, s32 direct)
{
    FieldCoordinateNode* node = object->nodes.node_at(index);

    if (node == 0)
    {
        return 0;
    }

    if (direct != 0)
    {
        float y = node->y;
        float x = node->x;
        object->x = x;
        object->y = y;
        object->flag75 = 1;
        object->flag3C = 1;
    }
    else
    {
        func_466E40(object->point40, node->x, node->y, CURSOR_GLIDE_SECONDS);
        field_play_menu_sound(D_001B643C->menu_manager, MENU_SOUND_CURSOR);
    }

    object->selected = index;
    return 1;
}

/**
 * @brief Select an entry and jump the selection widget onto it.
 * @param object Selection widget.
 * @param index Entry to select.
 */
void set_selection(FieldSelectionWidgetView* object, u16 index)
{
    u16 current;
    float x;
    float y;
    object->selected = index;
    current = object->selected;
    y = object->y_origin + (float)current * object->y_step;
    x = object->x_origin + object->x_step * (float)(current % object->columns);
    object->x = x;
    object->y = y;
    object->arrived = 1;
    object->needs_redraw = 1;
}

/**
 * @brief Select the first entry and jump onto it.
 */
void FieldSelectionWidgetView::reset_selection()
{
    u16 current;
    float x;
    float y;
    selected = 0;
    current = selected;
    y = y_origin + (float)current * y_step;
    x = x_origin + x_step * (float)(current % columns);
    this->x = x;
    this->y = y;
    arrived = 1;
    needs_redraw = 1;
}

/**
 * @brief Read the selection widget's selected entry.
 * @param object Selection widget.
 * @return Selected entry.
 */
u16 get_selection(FieldSelectionIndexView* object)
{
    return object->selected;
}

/**
 * @brief Move the selector in the requested direction.
 * @param direction Zero or three moves backward; one or two moves forward.
 * @return Zero after moving, one while movement is incomplete, two at the lower limit, or three at the upper limit.
 */
u8 FieldSelectionWidget::move_selection(u16 direction)
{
    u16 current;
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
    func_466E40(&this->LibMovementState::unk00, px, py, CURSOR_GLIDE_SECONDS);
    field_play_menu_sound(D_001B643C->menu_manager, MENU_SOUND_CURSOR);
    return 0;
}

/**
 * @brief Configure the selector's grid and place it on an entry.
 * @param selector Selector to configure.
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
s32 setup_selection_grid(FieldSelectionWidget* selector, u8 columns, u8 rows, u8 snap, u16 value, u8 wrap, float x, float y,
                             float x_step, float y_step)
{
    u16 current;
    float px;
    float py;
    selector->x_origin = x;
    selector->y_origin = y;
    selector->columns = columns;
    selector->rows = rows;
    selector->x_step = x_step;
    selector->y_step = y_step;
    selector->selected = value;
    selector->wrap = wrap;
    selector->snap = snap;
    selector->last_index = columns * rows - 1;
    current = selector->selected;
    px = selector->x_origin + selector->x_step * (float)(current % selector->columns);
    py = selector->y_origin + (float)(u32)current * selector->y_step;

    switch (selector->snap)
    {
    case 1:
        selector->position.x = px;
        selector->position.y = py;
        selector->arrived = 1;
        selector->needs_redraw = 1;
        break;
    }

    return lib_moving_widget_init_position(selector, px, py) != 0;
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
        marker->set_rect(text->unk18.unk00, text->draw_scale_y + (text->unk18.unk04 + GLYPH_HEIGHT * text->draw_scale_y), text->extent.width, UNDERLINE_HEIGHT);
    }
}

/**
 * @brief Move the marker over its target text.
 * @param object Marker to move.
 */
void update_text_underline(FieldTextUnderlineView* object)
{
    follow_target(reinterpret_cast<FieldTextUnderline*>(object));
}

/**
 * @brief Set the marker's target text and move the marker over it.
 * @param object Marker to update.
 * @param target Text to follow, or null.
 */
void set_underline_target(FieldTextUnderlineView* object, FieldTextBoundsView* target)
{
    FieldTextUnderline* marker = reinterpret_cast<FieldTextUnderline*>(object);
    marker->target = target;

    if (marker->target != 0)
    {
        follow_target(marker);
    }
}

/**
 * @brief Attach the marker to a target and place it there.
 * @param object Marker to attach.
 * @param target Target to follow, or null.
 * @param color Unused colour value.
 */
void init_text_underline(FieldUnderlineInitView* object, FieldTextBoundsView* target, u32 color)
{
    object->target = target;

    if (object->target != 0)
    {
        func_421170(reinterpret_cast<ItemCreationClass172870*>(object), target->x, target->y, target->z, UNDERLINE_HEIGHT);
    }
    else
    {
        func_421170(reinterpret_cast<ItemCreationClass172870*>(object), 0.0f, 0.0f, 0.0f, 0.0f);
    }

    reinterpret_cast<ItemCreationClass172870*>(object)->set_bright_color(color);
}

/** @brief Destroy the item. */
inline ItemCreationClass172870::~ItemCreationClass172870()
{
}

/** @brief Destroy the Field target marker. */
FieldTextUnderline::~FieldTextUnderline()
{
}

/** @brief Start the item with its list kind set to 6. */
inline ItemCreationClass172870::ItemCreationClass172870()
{
    unk38 = 6;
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
static inline void save_spacing(FieldGridSelector* grid, float x, float y)
{
    grid->saved_x_spacing = x;
    grid->saved_y_spacing = y;
}

/**
 * @brief Save the grid layout and move the marker over a grid entry.
 * @param object Marker holding the grid.
 * @param index Entry index; negative leaves the marker alone.
 * @param size Positive entry width.
 * @return One when moved, zero for no grid, a nonpositive size or a negative index.
 */
s32 move_grid_underline(FieldGridUnderline* object, s16 index, float size)
{
    FieldGridSelector* grid;

    if (object->grid == 0)
    {
        return 0;
    }

    if (size <= 0.0f || index < 0)
    {
        return 0;
    }

    object->entry_width = size;
    grid = object->grid;
    save_cells(grid, grid->width, grid->height);
    FieldGridSelector* spacing = object->grid;
    save_spacing(spacing, spacing->x_spacing, spacing->y_spacing);
    object->set_rect(object->origin_x + spacing->saved_x_spacing * (float)(index % grid->saved_columns),
                     object->vertical_scale + (object->origin_y + spacing->saved_y_spacing * (float)(index / grid->saved_columns) + GLYPH_HEIGHT * object->vertical_scale),
                     object->entry_width, UNDERLINE_HEIGHT);
    return 1;
}

/**
 * @brief Place the underline at a position with a width, when it has a target.
 * @param object Underline to place.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Underline width; zero leaves it alone.
 * @return One when placed, otherwise zero.
 */
s32 place_underline(FieldUnderlineRectView* object, float x, float y, float width)
{
    if (object->target == 0)
    {
        return 0;
    }

    if (width == 0.0f)
    {
        return 0;
    }

    object->unk64 = width;
    object->x = x;
    object->y = y;
    object->width = width;
    object->height = UNDERLINE_HEIGHT;
    object->needs_redraw = 1;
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
    init_grid_selector(reinterpret_cast<FieldGridLayoutView*>(this), 0.0f, 0.0f);
}
#pragma pop

/**
 * @brief Set the marker's grid, origin, size and color.
 * @param object Marker to configure.
 * @param target Grid to follow, or null to make a new one.
 * @param color Packed marker color.
 * @param x Horizontal origin.
 * @param y Vertical origin.
 * @param width Positive marker width.
 * @param scale Vertical scale.
 * @return Zero for a nonpositive width, otherwise one.
 */
s32 init_grid_underline(FieldGridUnderline* object, FieldGridSelectorView* target, u32 color, float x, float y, float width, float scale)
{
    if (width <= 0.0f)
    {
        return 0;
    }

    if (target == 0)
    {
        object->grid = new (0) FieldGridSelector;
    }
    else
    {
        object->grid = reinterpret_cast<FieldGridSelector*>(target);
    }

    object->origin_x = x;
    object->origin_y = y;
    object->vertical_scale = scale;
    func_421170(object, object->origin_x, scale + (object->origin_y + GLYPH_HEIGHT * scale), width, UNDERLINE_HEIGHT);
    static_cast<ItemCreationClass172870*>(object)->set_bright_color(color);
    object->entry_width = width;
    return 1;
}

// TODO: This unit keeps its own copy of the cursor's destructor, which inlines its bases' destructors but calls
// LibClass172000's; the grid's destructor inlines it and calls the bases'. Both only come out with the copy as a
// real function here, LibCallbackTransform's destructor inline in this unit, and the depth held to one level.
/** @brief Destroy the transform base. */
inline LibCallbackTransform::~LibCallbackTransform()
{
}

#pragma push
#pragma auto_inline on
#pragma inline_depth(1)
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
            cursor->unkad = 0;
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
    cursor = new (0) LibSelectionCursor;

    if (cursor == 0)
    {
        return 0;
    }

    lib_queue_display_object(g_field_runtime, cursor);
    cursor->init(1, 0, 0, CURSOR_PARK_POSITION, CURSOR_PARK_POSITION, 0.0f);
    cursor->unkad = 0;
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
        width = object->width;
        index = object->index;
        y = object->origin_y + object->y_spacing * (float)(index / width);
        x = object->origin_x + object->x_spacing * (float)(index % width);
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
    func_466E40(&object->LibMovementState::unk00, object->origin_x + object->x_spacing * (float)(index % width),
                object->origin_y + object->y_spacing * (float)(index / width), CURSOR_GLIDE_SECONDS);
}

/**
 * @brief Move the grid selection one step in a direction, scrolling or wrapping at the edges.
 * @param direction Zero up, one down, two right, three left.
 * @return The grid's scroll code: zero, two after scrolling back, three after scrolling forward.
 */
u8 FieldGridSelector::move_selection(s16 direction)
{
    s16 index = this->index;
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
        if (index < width)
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

                selected = this->index + row_count * this->width;
            }
        }
        else
        {
            next -= width;
        }

        break;
    case SELECTION_DOWN:
        if (index >= count - width)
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

                selected = this->index + row_count * this->width;
            }
        }
        else
        {
            next += width;
        }

        break;
    case SELECTION_LEFT:
        if (index == 0)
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
        if (index == count - 1)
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
    }

    if (next != this->index)
    {
        this->index = next;
        width = this->width;
        func_466E40(&this->LibMovementState::unk00, origin_x + x_spacing * (float)(next % width),
                    origin_y + y_spacing * (float)(next / width), CURSOR_GLIDE_SECONDS);
        selected = this->index + row_count * this->width;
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
    s16 next;
    s16 index = this->index;
    s16 count;
    s16 last;
    u8 width;

    next = index;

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
        if (index < width)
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

    if (next != index)
    {
        this->index = next;

        if (this->index < this->width)
        {
            func_466E40(&this->LibMovementState::unk00, origin_x + (float)this->index * x_spacing, origin_y, CURSOR_GLIDE_SECONDS);
        }
        else
        {
            func_466E40(&this->LibMovementState::unk00, origin_x + x_spacing * (float)(this->index - this->width),
                        origin_y + y_spacing, CURSOR_GLIDE_SECONDS);
        }

        selected = this->index + row_count * this->width;
    }

    return 0;
}

// TODO: FieldSteppedGridSelector inlines this and the grid's constructor, yet both keep their out-of-line copies; a scoped
// auto_inline on the definitions is the only way I've found to get both.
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
        field_play_menu_sound(D_001B643C->menu_manager, MENU_SOUND_CURSOR);
    }

    return move_result;
}
#pragma pop

/**
 * @brief Set the grid's cell spacing.
 * @param object Grid to update.
 * @param x Horizontal spacing.
 * @param y Vertical spacing.
 */
void set_grid_spacing(FieldGridSizeView* object, float x, float y)
{
    object->x_spacing = x;
    object->y_spacing = y;
}

/**
 * @brief Set the grid's origin.
 * @param object Grid to update.
 * @param x Origin x.
 * @param y Origin y.
 */
void set_grid_origin(FieldGridSelectorView* object, float x, float y)
{
    object->origin_x = x;
    object->origin_y = y;
}

/**
 * @brief Set the grid's size and its last cell index.
 * @param object Grid to update.
 * @param width Column count.
 * @param height Row count.
 */
void set_grid_dimensions(FieldGridSizeView* object, u8 width, u8 height)
{
    object->width = width;
    object->height = height;
    object->last_index = object->width * object->height - 1;
}

/**
 * @brief Show or hide the grid's cursor.
 * @param object Grid to update.
 * @param visible Nonzero to show it.
 */
void set_grid_visible(FieldGridSelector* object, u32 visible)
{
    object->unkad = visible;
}

/**
 * @brief Set the grid's origin and jump to it.
 * @param object Grid to update.
 * @param x Horizontal origin.
 * @param y Vertical origin.
 * @return Always 1.
 */
s32 snap_grid_to(FieldGridSelectorView* object, float x, float y)
{
    object->origin_x = x;
    object->origin_y = y;
    object->cursor_x = object->origin_x;
    object->cursor_y = y;
    object->unkE5 = 1;
    object->unkAE = 1;
    return 1;
}

/**
 * @brief Jump to the current cell's position.
 * @param object Grid to update.
 * @return Always 1.
 */
s32 snap_grid_to_cell(FieldGridSelectorView* object)
{
    s32 width = object->width;
    s32 count = object->index;
    float second = object->origin_y + object->y_spacing * (float)(count / width);
    float first = object->origin_x + object->x_spacing * (float)(count % width);
    object->cursor_x = first;
    object->cursor_y = second;
    object->unkE5 = 1;
    object->unkAE = 1;
    return 1;
}

/**
 * @brief Place the grid's origin at an offset from the cursor, select a cell when positive, and jump to it.
 * @param object Grid to update.
 * @param index Cell to select; zero or less keeps the current one.
 * @param offset_x Horizontal offset from the cursor.
 * @param offset_y Vertical offset from the cursor.
 * @return Always 1.
 */
s32 position_grid(FieldGridSelectorView* object, s16 index, float offset_x, float offset_y)
{
    s32 width;
    s32 count;
    float second;
    float first;
    object->offset_x = offset_x;
    object->offset_y = offset_y;
    object->origin_x = offset_x + object->cursor_x;
    object->origin_y = 16.0f + (offset_y + object->cursor_y);

    if (index > 0)
    {
        object->index = index;
        object->selected = object->index + object->row_count * object->width;
    }

    width = object->width;
    count = object->index;
    second = object->origin_y + object->y_spacing * (float)(count / width);
    first = object->origin_x + object->x_spacing * (float)(count % width);
    object->cursor_x = first;
    object->cursor_y = second;
    object->unkE5 = 1;
    object->unkAE = 1;
    return 1;
}

/**
 * @brief Clear the grid layout, start the cursor at a position and queue it for display.
 * @param object Grid to initialize.
 * @param x Cursor's horizontal position.
 * @param y Cursor's vertical position.
 */
void init_grid_selector(FieldGridLayoutView* object, float x, float y)
{
    object->width = 0;
    object->height = 0;
    object->layout = GRID_LAYOUT_LIST;
    object->move_result = GRID_MOVE_DONE;
    object->origin_x = CURSOR_PARK_POSITION;
    object->origin_y = CURSOR_PARK_POSITION;
    object->x_spacing = 0;
    object->y_spacing = 0;
    object->last_index = 0;
    object->unk10E = 0;
    object->row_count = 0;
    object->index = 0;
    object->selected = 0;
    object->max_scroll = 0;
    object->unk118 = 1;
    object->wrap = 1;
    object->short_last_row = 0;
    object->saved_rows = 0;
    object->saved_columns = 0;
    object->saved_y_spacing = 0;
    object->saved_x_spacing = 0;
    reinterpret_cast<LibSelectionCursor*>(object)->init(1, 0, 0, x, y, 0.0f);
    lib_queue_display_object(g_field_runtime, (LibTransformOwner*)object);
}

/** @brief Destroy the value selector. */
FieldSteppedGridSelector::~FieldSteppedGridSelector()
{
}

#pragma push
#pragma auto_inline on
#pragma inline_depth(1)
/** @brief Destroy the grid. */
FieldGridSelector::~FieldGridSelector()
{
}
#pragma pop

/** @brief Follow the target text while tracking is enabled. */
void FieldTextUnderline::func_00413D20()
{
    if (tracking)
    {
        follow_target(this);
    }
}

/** @brief Do nothing; the grid marker only moves when told to. */
void FieldGridUnderline::func_00413D20()
{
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

/**
 * @brief Walk a node list.
 * @param count Number of nodes to skip.
 * @return The node, or null past the end.
 */
FieldCoordinateNode* FieldCoordinateNodes::node_at(s32 count)
{
    FieldCoordinateNode* node = first->next;
    s32 i;

    for (i = 0; i < count; i++)
    {
        if (node == 0)
        {
            return 0;
        }

        node = node->next;
    }

    return node;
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
