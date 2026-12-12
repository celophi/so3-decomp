#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/text_001DD3C0.h"
#include "overlays/1067-00/text_0023B1D0.h"
#include "overlays/1067-00/text_marker.h"
#include "overlays/1067-00/grid_marker.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/lib/moving_widget_inlines.h"

extern "C" {
void func_44B210(void* object);

extern void* __vt__23ItemCreationClass172870[];
extern void* D_153170[];

FieldObject23B950* func_4C4960(FieldObject23B950* object);

void func_466E40(void* point, float x, float y, float scale);

s32 field_play_menu_sound(struct FieldMenuManager* manager, s16 sound);

void func_421170(ItemCreationClass172870* object, float x, float y, float width, float height);

void func_420D20(void* object, u32 color);
}

struct FieldTarget23B850
{
    u8 unk00[0xE8];
    float x;
    float y;
    float z;
};

struct FieldObject23B850
{
    u8 unk00[0x58];
    FieldTarget23B850* target;
};

struct FieldObject23D020
{
    u8 unk00[0xF0];
    u8 unkF0;
    u8 unkF1;
    u8 unkF2;
    u8 unkF3;
    float unkF4;
    float unkF8;
    u32 unkFC;
    u32 unk100;
    u8 unk104[8];
    s16 unk10C;
    s16 unk10E;
    s16 unk110;
    s16 unk112;
    s16 unk114;
    s16 unk116;
    u8 unk118;
    u8 unk119;
    u8 unk11A;
    u8 unk11B[9];
    s16 unk124;
    s16 unk126;
    u32 unk128;
    u32 unk12C;
};




struct FieldObject23BAB0
{
    u8 unk00[0x18];
    float x;
    float y;
    float z;
    float unk24;
    u8 unk28[0x14];
    u8 unk3C;
    u8 unk3D[0x1B];
    void* target;
    u8 unk5C[8];
    float unk64;
};

struct FieldObject23B280
{
    u8 unk00[0x3C];
    u8 flag3C;
    u8 unk3D[0x13];
    float x;
    float y;
    u8 unk58[0x1D];
    u8 flag75;
    u8 unk76[6];
    u8 width;
    u8 unk7D[3];
    float x_step;
    float y_step;
    float x_base;
    float y_base;
    u16 count;
};

struct FieldGlobal643C
{
    u8 unk00[0x10];
    struct FieldMenuManager* menu_manager;
};

extern struct FieldGlobal643C* D_001B643C;

/**
 * @brief Look up a node by index and act on it.
 * @param object Owner of the node list.
 * @param index Node index.
 * @param direct Nonzero to act on the node directly.
 * @return Zero when there is no such node.
 */
s32 func_0023B1D0(FieldObject23B1D0* object, s32 index, s32 direct)
{
    FieldNode23D310* node = func_0023D310(&object->nodes, index);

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
        func_466E40(object->point40, node->x, node->y, 0.05f);
        field_play_menu_sound(D_001B643C->menu_manager, 0);
    }

    object->selected = index;
    return 1;
}

/**
 * @brief Set the item count and place the object for it.
 * @param object Object to place.
 * @param count Item count.
 */
void func_0023B280(FieldObject23B280* object, u16 count)
{
    u16 current;
    float x;
    float y;
    object->count = count;
    current = object->count;
    y = object->y_base + (float)current * object->y_step;
    x = object->x_base + object->x_step * (float)(current % object->width);
    object->x = x;
    object->y = y;
    object->flag75 = 1;
    object->flag3C = 1;
}

/**
 * @brief Clear the item count and place the object at the first slot.
 * @param object Object to place.
 */
void func_0023B310(FieldObject23B280* object)
{
    u16 current;
    float x;
    float y;
    object->count = 0;
    current = object->count;
    y = object->y_base + (float)current * object->y_step;
    x = object->x_base + object->x_step * (float)(current % object->width);
    object->x = x;
    object->y = y;
    object->flag75 = 1;
    object->flag3C = 1;
}

/**
 * @brief Read the object's word at 0x90.
 * @param object Object to read.
 * @return The value.
 */
u16 func_0023B3A0(FieldState23B3A0* object)
{
    return object->unk90;
}

/**
 * @brief Move the selector in the requested direction.
 * @param selector Selector to move.
 * @param direction Zero or three moves backward; one or two moves forward.
 * @return Zero after moving, one while movement is incomplete, two at the lower limit, or three at the upper limit.
 */
extern "C" u8 func_0023B3B0(FieldClass153130* selector, u16 direction)
{
    u16 current;
    float px;
    float py;

    if (!selector->arrived)
    {
        return 1;
    }

    switch (direction)
    {
    case 0:
    case 3:
        if (selector->unk90 > 0)
        {
            selector->unk90--;
        }
        else if (selector->unk92)
        {
            selector->unk90 = selector->unk94;
        }
        else
        {
            return 2;
        }

        break;
    case 1:
    case 2:
        if (selector->unk90 < selector->unk94)
        {
            selector->unk90++;
        }
        else if (selector->unk92)
        {
            selector->unk90 = 0;
        }
        else
        {
            return 3;
        }

        break;
    default:
        return 1;
    }

    current = selector->unk90;
    px = selector->unk88 + selector->unk80 * (float)(current % selector->unk7c);
    py = selector->unk8c + (float)(u32)current * selector->unk84;
    func_466E40(&selector->LibMovementState::unk00, px, py, 0.05f);
    field_play_menu_sound(D_001B643C->menu_manager, 0);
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
extern "C" s32 func_0023B530(FieldClass153130* selector, u8 columns, u8 rows, u8 snap, u16 value, u8 wrap, float x, float y,
                             float x_step, float y_step)
{
    u16 current;
    float px;
    float py;
    selector->unk88 = x;
    selector->unk8c = y;
    selector->unk7c = columns;
    selector->unk7d = rows;
    selector->unk80 = x_step;
    selector->unk84 = y_step;
    selector->unk90 = value;
    selector->unk92 = wrap;
    selector->unk93 = snap;
    selector->unk94 = columns * rows - 1;
    current = selector->unk90;
    px = selector->unk88 + selector->unk80 * (float)(current % selector->unk7c);
    py = selector->unk8c + (float)(u32)current * selector->unk84;

    switch (selector->unk93)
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
FieldClass153130::~FieldClass153130()
{
}

/** @brief Start the selector with every counter and field cleared. */
FieldClass153130::FieldClass153130()
{
    unk7c = 0;
    unk7d = 0;
    unk80 = 0;
    unk84 = 0;
    unk88 = 0;
    unk8c = 0;
    unk90 = 0;
    unk92 = 0;
    unk93 = 0;
    unk94 = 0;
}

/**
 * @brief Move the marker over its target text.
 * @param marker Marker to move.
 */
static inline void follow_target(FieldClass153170* marker)
{
    LibTextWidget* text = static_cast<LibTextWidget*>(marker->unk58);

    if (text != 0)
    {
        marker->set_rect(text->unk18.unk00, text->draw_scale_y + (text->unk18.unk04 + 24.0f * text->draw_scale_y), text->extent.width, 2.2f);
    }
}

/**
 * @brief Move the marker over its target text.
 * @param object Marker to move.
 */
void func_0023B780(FieldObject23B950* object)
{
    follow_target(reinterpret_cast<FieldClass153170*>(object));
}

/**
 * @brief Set the marker's target text and move the marker over it.
 * @param object Marker to update.
 * @param target Text to follow, or null.
 */
void func_0023B7E0(FieldObject23B950* object, FieldTarget23B850* target)
{
    FieldClass153170* marker = reinterpret_cast<FieldClass153170*>(object);
    marker->unk58 = target;

    if (marker->unk58 != 0)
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
void func_0023B850(FieldObject23B850* object, FieldTarget23B850* target, u32 color)
{
    object->target = target;

    if (object->target != 0)
    {
        func_421170(reinterpret_cast<ItemCreationClass172870*>(object), target->x, target->y, target->z, 2.2f);
    }
    else
    {
        func_421170(reinterpret_cast<ItemCreationClass172870*>(object), 0.0f, 0.0f, 0.0f, 0.0f);
    }

    func_420D20(object, color);
}

/** @brief Destroy the item. */
inline ItemCreationClass172870::~ItemCreationClass172870()
{
}

/** @brief Destroy the Field target marker. */
FieldClass153170::~FieldClass153170()
{
}

/** @brief Start the item with its list kind set to 6. */
inline ItemCreationClass172870::ItemCreationClass172870()
{
    unk38 = 6;
}

/** @brief Start the marker with no target and tracking off. */
FieldClass153170::FieldClass153170()
    : unk58(0), unk5c(0)
{
}

/**
 * @brief Save the grid's column and row counts.
 * @param grid Grid to update.
 * @param columns Column count.
 * @param rows Row count.
 */
static inline void save_cells(FieldObject23CEA0* grid, s16 columns, s16 rows)
{
    grid->unk124 = columns;
    grid->unk126 = rows;
}

/**
 * @brief Save the grid's cell spacing.
 * @param grid Grid to update.
 * @param x Horizontal spacing.
 * @param y Vertical spacing.
 */
static inline void save_spacing(FieldObject23CEA0* grid, float x, float y)
{
    grid->unk128 = x;
    grid->unk12c = y;
}

/**
 * @brief Save the grid layout and move the marker over a grid entry.
 * @param object Marker holding the grid.
 * @param index Entry index; negative leaves the marker alone.
 * @param size Positive entry width.
 * @return One when moved, zero for no grid, a nonpositive size or a negative index.
 */
s32 func_0023B9B0(FieldObject23BE00* object, s16 index, float size)
{
    FieldObject23CEA0* grid;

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
    save_cells(grid, grid->width, grid->unkF1);
    FieldObject23CEA0* spacing = object->grid;
    save_spacing(spacing, spacing->unkFC, spacing->unk100);
    object->set_rect(object->origin_x + spacing->unk128 * (float)(index % grid->unk124),
                     object->vertical_scale + (object->origin_y + spacing->unk12c * (float)(index / grid->unk124) + 24.0f * object->vertical_scale),
                     object->entry_width, 2.2f);
    return 1;
}

/**
 * @brief Move the marker to a point next to its target.
 * @param object Marker to move.
 * @param x X position.
 * @param y Y position.
 * @param z Z position; zero places it without depth.
 * @return Zero when there is no target.
 */
s32 func_0023BAB0(FieldObject23BAB0* object, float x, float y, float z)
{
    if (object->target == 0)
    {
        return 0;
    }

    if (z == 0.0f)
    {
        return 0;
    }

    object->unk64 = z;
    object->x = x;
    object->y = y;
    object->z = z;
    object->unk24 = 2.2f;
    object->unk3C = 1;
    return 1;
}

#pragma push
#pragma auto_inline on
/** @brief Clear the saved layout and set the grid up at the origin. */
FieldObject23CEA0::FieldObject23CEA0()
{
    unk126 = 0;
    unk124 = 0;
    unk12c = 0;
    unk128 = 0;
    func_0023D020(reinterpret_cast<FieldObject23D020*>(this), 0.0f, 0.0f);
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
s32 func_0023BB20(FieldObject23BE00* object, FieldObject23CEB0* target, u32 color, float x, float y, float width, float scale)
{
    if (width <= 0.0f)
    {
        return 0;
    }

    if (target == 0)
    {
        object->grid = new (0) FieldObject23CEA0;
    }
    else
    {
        object->grid = reinterpret_cast<FieldObject23CEA0*>(target);
    }

    object->origin_x = x;
    object->origin_y = y;
    object->vertical_scale = scale;
    func_421170(object, object->origin_x, scale + (object->origin_y + 24.0f * scale), width, 2.2f);
    func_420D20(object, color);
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
FieldObject23BE00::~FieldObject23BE00()
{
}

// TODO: The game clears the origin and grid, then the whole rectangle again; I don't know what the original wrote.
/** @brief Construct the marker with no grid and unit vertical scale. */
FieldObject23BE00::FieldObject23BE00()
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
 * @param grid Grid to update.
 * @param value Starting value; a positive value also selects that entry.
 * @param limit One past the largest value.
 * @param x Horizontal offset from the cursor.
 * @param y Vertical offset from the cursor.
 * @return Always one.
 */
extern "C" s32 func_0023BE70(FieldClass1531D0* grid, s16 value, s8 limit, float x, float y)
{
    s32 width;
    s32 count;
    float second;
    float first;
    grid->value = value;
    grid->limit = limit - 1;
    grid->unk104 = x;
    grid->unk108 = y;
    grid->unkF4 = x + grid->position.x;
    grid->unkF8 = 16.0f + (y + grid->position.y);

    if (value > 0)
    {
        grid->index = value;
        grid->unk114 = grid->index + grid->row_count * grid->width;
    }

    width = grid->width;
    count = grid->index;
    second = grid->unkF8 + grid->unk100 * (float)(count / width);
    first = grid->unkF4 + grid->unkFC * (float)(count % width);
    grid->position.x = first;
    grid->position.y = second;
    grid->arrived = 1;
    grid->geometry_dirty = 1;
    return 1;
}

/** @brief Run the cursor owner's states. */
void FieldClass153270::update()
{
    LibSelectionCursor* current;

    switch (state)
    {
    case 0:
        break;
    case 1:
        current = cursor;

        if (current->arrived)
        {
            current->position.x = -128.0f;
            current->position.y = -128.0f;
            current->arrived = 1;
            current->geometry_dirty = 1;
            cursor->unkad = 0;
            state = 2;
        }

        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        break;
    }
}

/**
 * @brief Create the cursor.
 * @return Zero when it could not be created.
 */
s32 FieldClass153270::func_0023C360()
{
    cursor = new (0) LibSelectionCursor;

    if (cursor == 0)
    {
        return 0;
    }

    lib_queue_display_object(g_field_runtime, cursor);
    cursor->init(1, 0, 0, -128.0f, -128.0f, 0.0f);
    cursor->unkad = 0;
    state = 3;
    return 1;
}

/** @brief Destroy the cursor owner. */
FieldClass153270::~FieldClass153270()
{
}

/** @brief Start without a cursor. */
FieldClass153270::FieldClass153270()
    : cursor(0), state(0)
{
}

/**
 * @brief Select a grid entry and move the cursor onto it.
 * @param object Grid to update.
 * @param value Entry index.
 */
void func_0023C550(FieldObject23CEA0* object, u8 value)
{
    s32 index;
    s32 width;
    float y;
    float x;
    object->unk114 = value;
    object->row_count = 0;
    object->index = value;

    switch (object->unkF2)
    {
    case 0:
        index = object->index;
        y = object->unkF8 + (float)index * object->unk100;
        x = object->unkF4 + object->unkFC * (float)(index % object->width);
        object->position.x = x;
        object->position.y = y;
        object->arrived = 1;
        object->geometry_dirty = 1;
        break;
    case 1:
        width = object->width;
        index = object->index;

        if (index < width)
        {
            y = object->unkF8;
            x = object->unkF4 + (float)index * object->unkFC;
            object->position.x = x;
            object->position.y = y;
            object->arrived = 1;
            object->geometry_dirty = 1;
        }
        else
        {
            y = object->unkF8 + object->unk100;
            x = object->unkF4 + object->unkFC * (float)(index - width);
            object->position.x = x;
            object->position.y = y;
            object->arrived = 1;
            object->geometry_dirty = 1;
        }

        object->unk114 = object->index + object->row_count * object->width;
        break;
    case 2:
        width = object->width;
        index = object->index;
        y = object->unkF8 + object->unk100 * (float)(index / width);
        x = object->unkF4 + object->unkFC * (float)(index % width);
        object->position.x = x;
        object->position.y = y;
        object->arrived = 1;
        object->geometry_dirty = 1;
        object->unk114 = object->index + object->row_count * object->width;
        break;
    }
}

/**
 * @brief Select the first grid entry and move the cursor onto it.
 * @param object Grid to reset.
 */
void func_0023C710(FieldObject23CEA0* object)
{
    s32 index;
    float y;
    float x;
    object->unk114 = 0;
    object->row_count = 0;
    object->index = 0;

    switch (object->unkF2)
    {
    case 0:
        index = object->index;
        y = object->unkF8 + object->unk100 * (float)(index / object->unkF1);
        x = object->unkF4 + object->unkFC * (float)(index % object->width);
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
void func_0023C7B0(FieldObject23CEA0* object)
{
    s32 width = object->width;
    s32 index = object->index;
    func_466E40(&object->LibMovementState::unk00, object->unkF4 + object->unkFC * (float)(index % width),
                object->unkF8 + object->unk100 * (float)(index / width), 0.05f);
}

/**
 * @brief Move the grid selection one step in a direction, scrolling or wrapping at the edges.
 * @param grid Grid to update.
 * @param direction Zero up, one down, two right, three left.
 * @return The grid's scroll code: zero, two after scrolling back, three after scrolling forward.
 */
extern "C" u8 func_0023C830(FieldObject23CEA0* grid, s16 direction)
{
    s16 index = grid->index;
    s16 next = index;
    u8 width;
    s16 count;

    if (grid->unk11a)
    {
        width = grid->width;
        count = width * grid->unkF1 - width;
    }
    else
    {
        width = grid->width;
        count = width * grid->unkF1;
    }

    switch (direction)
    {
    case 0:
        if (index < width)
        {
            if (grid->unk119)
            {
                next = count - 1;
            }
            else
            {
                grid->row_count -= width;
                grid->unkF3 = 2;

                if (grid->row_count <= 0)
                {
                    grid->row_count = 0;
                }

                grid->unk114 = grid->index + grid->row_count * grid->width;
            }
        }
        else
        {
            next -= width;
        }

        break;
    case 1:
        if (index >= count - width)
        {
            if (grid->unk119)
            {
                next = 0;
            }
            else
            {
                grid->row_count += width;
                grid->unkF3 = 3;

                if (grid->row_count > grid->unk116)
                {
                    grid->row_count = grid->unk116;
                }

                grid->unk114 = grid->index + grid->row_count * grid->width;
            }
        }
        else
        {
            next += width;
        }

        break;
    case 3:
        if (index == 0)
        {
            next = width - 1;
            grid->unkF3 = 2;
        }
        else
        {
            next--;
        }

        break;
    case 2:
        if (index == count - 1)
        {
            if (grid->unk119)
            {
                next = 0;
            }
            else
            {
                next = count - width;
                grid->unkF3 = 3;
            }
        }
        else
        {
            next++;
        }

        break;
    }

    if (next != grid->index)
    {
        grid->index = next;
        width = grid->width;
        func_466E40(&grid->LibMovementState::unk00, grid->unkF4 + grid->unkFC * (float)(next % width),
                    grid->unkF8 + grid->unk100 * (float)(next / width), 0.05f);
        grid->unk114 = grid->index + grid->row_count * grid->width;
    }

    return grid->unkF3;
}

/**
 * @brief Store the grid's current cell number.
 * @param object Grid to update.
 */
void func_0023CB30(FieldObject23CB30* object)
{
    s32 row_count = object->row_count;
    s32 width = object->width;
    s32 index = object->index;
    object->unk114 = index + row_count * width;
}

/**
 * @brief Move a two-row grid selection one step, jumping between rows and wrapping or clamping at the ends.
 * @param grid Grid to update.
 * @param direction Zero or one switch rows, two moves right, three moves left.
 * @return Always zero.
 */
extern "C" u8 func_0023CB50(FieldObject23CEA0* grid, s16 direction)
{
    s16 next;
    s16 index = grid->index;
    s16 count;
    s16 last;
    u8 width;

    next = index;

    if (grid->unk11a)
    {
        width = grid->width;
        count = width * grid->unkF1 - width;
    }
    else
    {
        width = grid->width;
        count = width * grid->unkF1;
    }

    last = count - 1;

    switch (direction)
    {
    case 0:
    case 1:
        if (index < width)
        {
            next += width;
        }
        else
        {
            next -= width;
        }

        break;
    case 3:
        next--;
        break;
    case 2:
        next++;
        break;
    }

    if (grid->unk119 == 1)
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
        grid->index = next;

        if (grid->index < grid->width)
        {
            func_466E40(&grid->LibMovementState::unk00, grid->unkF4 + (float)grid->index * grid->unkFC, grid->unkF8, 0.05f);
        }
        else
        {
            func_466E40(&grid->LibMovementState::unk00, grid->unkF4 + grid->unkFC * (float)(grid->index - grid->width),
                        grid->unkF8 + grid->unk100, 0.05f);
        }

        grid->unk114 = grid->index + grid->row_count * grid->width;
    }

    return 0;
}

extern "C" u8 func_0023C830(FieldObject23CEA0* object, s16 direction);

extern "C" u8 func_0023CB50(FieldObject23CEA0* object, s16 direction);

// TODO: FieldClass1531D0 inlines this and the grid's constructor, yet both keep their out-of-line copies; a scoped
// auto_inline on the definitions is the only way I've found to get both.
#pragma push
#pragma auto_inline on
/**
 * @brief Move the grid selection once the previous move has arrived.
 * @param direction Direction to move in.
 * @return One while still moving, otherwise the step's result.
 */
s16 FieldObject23CEA0::process_direction(s16 direction)
{
    if (LibMovementState::arrived == 0)
    {
        return 1;
    }

    unkF3 = 0;

    switch (unkF2)
    {
    case 0:
    case 2:
        unkF3 = func_0023C830(this, direction);
        break;
    case 1:
        unkF3 = func_0023CB50(this, direction);
        break;
    }

    if (unkF3 != 1)
    {
        field_play_menu_sound(D_001B643C->menu_manager, 0);
    }

    return unkF3;
}
#pragma pop


/**
 * @brief Set the grid's cell spacing.
 * @param object Grid to update.
 * @param first Horizontal spacing.
 * @param second Vertical spacing.
 */
void func_0023CE60(FieldObject23CE80* object, float first, float second)
{
    object->unkFC = first;
    object->unk100 = second;
}

/**
 * @brief Set the grid's origin.
 * @param object Grid to update.
 * @param first Origin x.
 * @param second Origin y.
 */
void func_0023CE70(FieldObject23CEB0* object, float first, float second)
{
    object->unkF4 = first;
    object->unkF8 = second;
}

/**
 * @brief Set the grid's size and its last cell index.
 * @param object Grid to update.
 * @param width Column count.
 * @param height Row count.
 */
void func_0023CE80(FieldObject23CE80* object, u8 width, u8 height)
{
    object->width = width;
    object->height = height;
    object->count = object->width * object->height - 1;
}

/**
 * @brief Set the grid's byte at 0xAD.
 * @param object Grid to update.
 * @param value New value.
 */
void func_0023CEA0(FieldObject23CEA0* object, u32 value)
{
    object->unkad = value;
}

/**
 * @brief Set the grid's origin and jump to it.
 * @param object Grid to update.
 * @param first Origin x.
 * @param second Origin y.
 * @return The jump's result.
 */
s32 func_0023CEB0(FieldObject23CEB0* object, float first, float second)
{
    object->unkF4 = first;
    object->unkF8 = second;
    object->unkC0 = object->unkF4;
    object->unkC4 = second;
    object->unkE5 = 1;
    object->unkAE = 1;
    return 1;
}

/**
 * @brief Jump to the current cell's position.
 * @param object Grid to update.
 * @return The jump's result.
 */
s32 func_0023CEE0(FieldObject23CEB0* object)
{
    s32 width = object->width;
    s32 count = object->count;
    float second = object->unkF8 + object->unk100 * (float)(count / width);
    float first = object->unkF4 + object->unkFC * (float)(count % width);
    object->unkC0 = first;
    object->unkC4 = second;
    object->unkE5 = 1;
    object->unkAE = 1;
    return 1;
}

/**
 * @brief Set the movement step, select a cell and move to it.
 * @param object Grid to update.
 * @param value Cell to select.
 * @param first_delta Horizontal step.
 * @param second_delta Vertical step.
 * @return The move's result.
 */
s32 func_0023CF50(FieldObject23CEB0* object, s16 value, float first_delta, float second_delta)
{
    s32 width;
    s32 count;
    float second;
    float first;
    object->unk104 = first_delta;
    object->unk108 = second_delta;
    object->unkF4 = first_delta + object->unkC0;
    object->unkF8 = 16.0f + (second_delta + object->unkC4);

    if (value > 0)
    {
        object->count = value;
        object->unk114 = object->count + object->unk110 * object->width;
    }

    width = object->width;
    count = object->count;
    second = object->unkF8 + object->unk100 * (float)(count / width);
    first = object->unkF4 + object->unkFC * (float)(count % width);
    object->unkC0 = first;
    object->unkC4 = second;
    object->unkE5 = 1;
    object->unkAE = 1;
    return 1;
}

/**
 * @brief Reset the grid's state and positions.
 * @param object Grid to reset.
 * @param first_float First position value.
 * @param second_float Second position value.
 */
void func_0023D020(FieldObject23D020* object, float first_float, float second_float)
{
    object->unkF0 = 0;
    object->unkF1 = 0;
    object->unkF2 = 0;
    object->unkF3 = 0;
    object->unkF4 = -128.0f;
    object->unkF8 = -128.0f;
    object->unkFC = 0;
    object->unk100 = 0;
    object->unk10C = 0;
    object->unk10E = 0;
    object->unk110 = 0;
    object->unk112 = 0;
    object->unk114 = 0;
    object->unk116 = 0;
    object->unk118 = 1;
    object->unk119 = 1;
    object->unk11A = 0;
    object->unk126 = 0;
    object->unk124 = 0;
    object->unk12C = 0;
    object->unk128 = 0;
    reinterpret_cast<LibSelectionCursor*>(object)->init(1, 0, 0, first_float, second_float, 0.0f);
    lib_queue_display_object(g_field_runtime, (LibTransformOwner*)object);
}

/** @brief Destroy the value selector. */
FieldClass1531D0::~FieldClass1531D0()
{
}

#pragma push
#pragma auto_inline on
#pragma inline_depth(1)
/** @brief Destroy the grid. */
FieldObject23CEA0::~FieldObject23CEA0()
{
}
#pragma pop



/** @brief Follow the target text while tracking is enabled. */
void FieldClass153170::func_00413D20()
{
    if (unk5c)
    {
        follow_target(this);
    }
}

/** @brief Do nothing; the grid marker only moves when told to. */
void FieldObject23BE00::func_00413D20()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 4.
 */
s32 FieldClass153270::get_default_list_kind()
{
    return 4;
}

/** @brief Destroy the cursor, detach this object and add it to the resident release queue. */
void FieldClass153270::func_001DD7B0()
{
    cursor->destroy();
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Walk a node list.
 * @param object Owner of the list.
 * @param count Number of nodes to skip.
 * @return The node, or null past the end.
 */
FieldNode23D310* func_0023D310(FieldObject23D310* object, s32 count)
{
    FieldNode23D310* node = object->first->next;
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
void FieldClass1531D0::destroy()
{
    func_44B210(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Step the value in a direction, within its limit.
 * @param direction Direction to step in.
 * @return The step's result.
 */
s16 FieldClass1531D0::process_direction(s16 direction)
{
    s8 current = value;
    s16 result;

    switch (direction)
    {
    case 0:
        if (current == 0)
        {
            return 1;
        }

        break;
    case 1:
        if (limit == current)
        {
            return 1;
        }

        break;
    }

    result = FieldObject23CEA0::process_direction(direction);

    switch (result)
    {
    case 2:
        if (value > 0)
        {
            value -= step;
        }

        break;
    case 3:
        if (value <= limit)
        {
            value += step;
        }

        break;
    case 0:
        switch (direction)
        {
        case 0:
            if (value > 0)
            {
                value -= step;
            }

            break;
        case 1:
            if (value <= limit)
            {
                value += step;
            }

            break;
        }

        break;
    case 1:
        break;
    }

    return result;
}

/** @brief Start the value selector at zero. */
FieldClass1531D0::FieldClass1531D0()
{
    value = 0;
    limit = 0;
    step = 0;
}
