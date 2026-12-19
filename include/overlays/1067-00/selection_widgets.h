#ifndef SO3_OVERLAYS_1067_00_SELECTION_WIDGETS_H
#define SO3_OVERLAYS_1067_00_SELECTION_WIDGETS_H

#include "types.h"
#include "overlays/lib/selection_cursor.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/text_marker.h"

class FieldShapeEntry;
class FieldTextUnderline;
class FieldSteppedGridSelector;
struct FieldMenuManager;
struct FieldCoordinateNode;
struct FieldCoordinateSelection;
struct FieldSelectionWidgetView;
struct FieldUnderlineRectView;
struct FieldGridUnderline;
struct FieldGridSizeView;
struct FieldGridSelector;
struct FieldGridSelectorView;
struct FieldGridLayoutView;
struct FieldCoordinateNodes;
struct FieldSelectionIndexView;
class LibTransformOwner;

static const float CURSOR_PARK_POSITION = -128.0f;

/** Slots of the menu manager's sounds; slot 0 is the cursor move. */
enum FieldMenuSound
{
    MENU_SOUND_CURSOR = 0,
    MENU_SOUND_COUNT = 8
};

/** Direction codes the selection widgets and grids move in. */
enum FieldSelectionDirection
{
    SELECTION_UP = 0,
    SELECTION_DOWN = 1,
    SELECTION_RIGHT = 2,
    SELECTION_LEFT = 3
};

/** FieldGridSelector::layout: how cell indices map to positions. */
enum FieldGridLayout
{
    GRID_LAYOUT_LIST = 0,
    GRID_LAYOUT_TWO_ROWS = 1,
    GRID_LAYOUT_GRID = 2
};

/** FieldGridSelector::move_result: what the last move did. */
enum FieldGridMoveResult
{
    GRID_MOVE_DONE = 0,
    GRID_MOVE_BLOCKED = 1,
    GRID_MOVE_SCROLLED_BACK = 2,
    GRID_MOVE_SCROLLED_FORWARD = 3
};

/** FieldCursorParker::state: park the cursor once it arrives, then report it parked until the manager acknowledges. */
enum FieldCursorParkerState
{
    CURSOR_PARKER_IDLE = 0,
    CURSOR_PARKER_PARK = 1,
    CURSOR_PARKER_PARKED = 2,
    CURSOR_PARKER_READY = 3
};

/**
 * @brief Copy the shape entry name and look up its transform.
 * @param entry Entry to update.
 * @param name Seventeen name bytes.
 * @return Located transform, or null.
 */
struct LibTransformOwner* bind_entry_transform(struct FieldShapeEntry* entry, const char* name);

/**
 * @brief Select a coordinate node: jump to it, or glide to it with the menu sound.
 * @param object Selection with the node list.
 * @param index Node index, stored as the selection on success.
 * @param direct Nonzero to jump straight to the node's position.
 * @return One when the node exists, otherwise zero.
 */
s32 select_coordinate_node(FieldCoordinateSelection* object, s32 index, s32 direct);

/**
 * @brief Select an entry and jump the selection widget onto it.
 * @param object Selection widget.
 * @param index Entry to select.
 */
void set_selection(FieldSelectionWidgetView* object, u16 index);

/**
 * @brief Move the underline under its target text.
 * @param object Underline to move.
 */
void update_text_underline(FieldTextUnderlineView* object);

/**
 * @brief Clear the grid layout, start the cursor at a position and queue it for display.
 * @param object Grid to initialize.
 * @param x Cursor's horizontal position.
 * @param y Cursor's vertical position.
 */
void init_grid_selector(FieldGridLayoutView* object, float x, float y);

/**
 * @brief Place the underline at a position with a width, when it has a target.
 * @param object Underline to place.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Underline width; zero leaves it alone.
 * @return One when placed, otherwise zero.
 */
s32 place_underline(FieldUnderlineRectView* object, float x, float y, float width);

/**
 * @brief Recompute the selected entry from the cursor index and the scroll.
 * @param object Grid to update.
 */
void sync_grid_selection(FieldGridSelector* object);

/**
 * @brief Reset the grid selection and update its displayed position.
 * @param object Grid to reset.
 */
void reset_grid_selection(FieldGridSelector* object);

/**
 * @brief Glide the cursor to the current grid cell.
 * @param object Grid to update.
 */
void glide_to_grid_cell(FieldGridSelector* object);

/**
 * @brief Set the grid selection index and update its coordinates.
 * @param object Grid marker.
 * @param index Selection index.
 */
void select_grid_cell(FieldGridSelector* object, u8 index);

/**
 * @brief Set the grid's cell spacing.
 * @param object Grid to update.
 * @param x Horizontal spacing.
 * @param y Vertical spacing.
 */
void set_grid_spacing(FieldGridSizeView* object, float x, float y);

/**
 * @brief Set the grid's origin.
 * @param object Grid to update.
 * @param x Horizontal origin.
 * @param y Vertical origin.
 */
void set_grid_origin(FieldGridSelectorView* object, float x, float y);

/**
 * @brief Jump the cursor to the current grid cell.
 * @param object Grid to update.
 * @return Always 1.
 */
s32 snap_grid_to_cell(FieldGridSelectorView* object);

/**
 * @brief Place the grid's origin at an offset from the cursor, select a cell when positive, and jump to it.
 * @param object Grid to update.
 * @param index Cell to select; zero or less keeps the current one.
 * @param offset_x Horizontal offset from the cursor.
 * @param offset_y Vertical offset from the cursor.
 * @return Always 1.
 */
s32 position_grid(FieldGridSelectorView* object, s16 index, float offset_x, float offset_y);

/**
 * @brief Show or hide the grid's cursor.
 * @param object Grid to update.
 * @param visible Nonzero to show it.
 */
void set_grid_visible(FieldGridSelector* object, u32 visible);

/**
 * @brief Set the grid's columns and rows and its last cell index.
 * @param object Grid to update.
 * @param width Column count.
 * @param height Row count.
 */
void set_grid_dimensions(FieldGridSizeView* object, u8 width, u8 height);

/**
 * @brief Set the grid's origin and jump the cursor there.
 * @param object Grid to update.
 * @param x Horizontal origin.
 * @param y Vertical origin.
 * @return Always 1.
 */
s32 snap_grid_to(FieldGridSelectorView* object, float x, float y);

/**
 * @brief Read the selection widget's selected entry.
 * @param object Selection widget.
 * @return Selected entry.
 */
u16 get_selection(FieldSelectionIndexView* object);

/**
 * @brief Start one of the menu's eight sounds.
 * @param manager Menu manager.
 * @param sound Sound slot, below MENU_SOUND_COUNT.
 * @return One when the sound was started; zero for a slot out of range.
 */
s32 field_play_menu_sound(FieldMenuManager* manager, s16 sound);

/** Coordinate selector node containing two scalar positions and its next link. */
struct FieldCoordinateNode
{
    float x;
    float y;
    FieldCoordinateNode* next;
};

/** Partial view of a FieldSelectionWidget for reading its selected entry. */
struct FieldSelectionIndexView
{
    u8 unk00[0x75];
    u8 unk75;
    u8 unk76[0x1A];
    u16 selected;
};

/** Partial view of a FieldGridSelector for setting its size and spacing. */
struct FieldGridSizeView
{
    u8 unk00[0xAE];
    u8 unkAE;
    u8 unkAF[0x31];
    float unkE0;
    u8 unkE4[0xC];
    u8 width;
    u8 height;
    u8 unkF2[0xA];
    float x_spacing;
    float y_spacing;
    u8 unk104[8];
    s16 last_index;
};
/** Field selection widget with primary vtable at 0x153130. */
class FieldSelectionWidget : public ItemCreationClass175030
{
public:
    /** @brief Initialize the Field selection widget. */
    FieldSelectionWidget();

    virtual ~FieldSelectionWidget();

    /**
     * @brief Select an entry and jump onto it.
     * @param index Entry to select.
     */
    void set_selection(u16 index);

    /** @brief Reset the selection index and refresh its displayed position. */
    void reset_selection();

    /**
     * @brief Read the current selection index.
     * @return Current zero-based index.
     */
    u16 get_selection();

    /**
     * @brief Move the selector in the requested direction.
     * @param direction Zero or three moves backward; one or two moves forward.
     * @return Zero after moving, one while movement is incomplete, two at the lower limit, or three at the upper limit.
     */
    u8 move_selection(u16 direction);

    /**
     * @brief Set up the selection grid and place the widget on an entry.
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
    s32 setup_selection_grid(u8 columns, u8 rows, u8 snap, u16 value, u8 wrap,
                     float x, float y, float x_step, float y_step);

    u8 columns;
    u8 rows;
    float x_step;
    float y_step;
    float x_origin;
    float y_origin;
    u16 selected;
    u8 wrap;
    u8 snap;
    u16 last_index;
};

/** Partial field grid interface using MAIN table 0x153290. */
struct FieldGridSelector : public LibSelectionCursor
{
    /** @brief Initialize the grid and its field transform bases. */
    FieldGridSelector();

    virtual ~FieldGridSelector();

    /**
     * @brief Store the grid dimensions.
     * @param width Column count.
     * @param height Row count.
     */
    void set_grid_dimensions(u8 width, u8 height);

    /**
     * @brief Set the grid's cell spacing.
     * @param x Horizontal spacing.
     * @param y Vertical spacing.
     */
    void set_grid_spacing(float x, float y);

    /**
     * @brief Place the grid's origin at an offset from the cursor, select a cell when positive, and jump to it.
     * @param index Cell to select; zero or less keeps the current one.
     * @param offset_x Horizontal offset from the cursor.
     * @param offset_y Vertical offset from the cursor.
     * @return Always one.
     */
    s32 position_grid(s16 index, float offset_x, float offset_y);

    /**
     * @brief Dispatch a direction to the grid selection handler.
     * @param direction FieldSelectionDirection to move in.
     * @return The FieldGridMoveResult of the move.
     */
    virtual s16 process_direction(s16 direction);

    /**
     * @brief Move the grid selection one step in a direction, scrolling or wrapping at the edges.
     * @param direction FieldSelectionDirection to move in.
     * @return GRID_MOVE_DONE, or GRID_MOVE_SCROLLED_BACK / GRID_MOVE_SCROLLED_FORWARD after scrolling.
     */
    u8 move_selection(s16 direction);

    /**
     * @brief Move a two-row grid selection one step, jumping between rows and wrapping or clamping at the ends.
     * @param direction FieldSelectionDirection; up and down switch rows.
     * @return Always GRID_MOVE_DONE.
     */
    u8 move_two_row_selection(s16 direction);

    u8 width;
    u8 height;
    u8 layout;
    u8 move_result;
    float origin_x;
    float origin_y;
    float x_spacing;
    float y_spacing;
    float offset_x;
    float offset_y;
    u8 unk10c[4];
    s16 row_count;
    s16 index;
    s16 selected;
    s16 max_scroll;
    u8 unk118;
    u8 wrap;
    u8 short_last_row;
    u8 unk11b[9];
    s16 saved_columns;
    s16 saved_rows;
    float saved_x_spacing;
    float saved_y_spacing;
};

/** Field grid that also steps a signed value up and down within a limit; vtable 0x1531D0. */
class FieldSteppedGridSelector : public FieldGridSelector
{
public:
    /** @brief Initialize the grid and clear the stepped value. */
    FieldSteppedGridSelector();

    virtual ~FieldSteppedGridSelector();

    /** @brief Detach the grid and queue it for release. */
    virtual void destroy();

    /**
     * @brief Move the grid selection, then step the value when the move is blocked or sideways.
     * @param direction FieldSelectionDirection to move in.
     * @return The grid's FieldGridMoveResult, or GRID_MOVE_BLOCKED when the value is already at its limit.
     */
    virtual s16 process_direction(s16 direction);

    /**
     * @brief Set the stepped value and its limit, then move the grid to an entry.
     * @param value Starting value; a positive value also selects that entry.
     * @param limit One past the largest value.
     * @param x Horizontal offset from the cursor.
     * @param y Vertical offset from the cursor.
     * @return Always one.
     */
    s32 configure_stepper(s16 value, s8 limit, float x, float y);

    s8 value;
    s8 limit;
    s8 step;
};

/** Linked nodes used by the field coordinate selector. */
struct FieldCoordinateNodes
{
    /**
     * @brief Advance through a receiver's linked nodes.
     * @param count Additional next links to follow from the first node's next pointer.
     * @return The reached node, or null if the list ends early.
     */
    FieldCoordinateNode* node_at(s32 count);

    FieldCoordinateNode* first;
};

/** Coordinate selection state and its currently selected node index. */
struct FieldCoordinateSelection
{
    u8 unk00[0x3C];
    u8 flag3C;
    u8 unk3D[3];
    u8 point40[0x10];
    float x;
    float y;
    u8 unk58[0x1D];
    u8 flag75;
    u8 unk76[6];
    FieldCoordinateNodes nodes;
    u8 unk80[8];
    s32 selected;
};

/** Partial FieldListObject subclass with vtable D_153270 in main data; its byte at 0x18 is a step code. */
class FieldCursorParker : public FieldListObject
{
public:
    /** @brief Start without a cursor. */
    FieldCursorParker();

    virtual ~FieldCursorParker();

    /**
     * @brief Report this object's default list kind.
     * @return Always 4.
     */
    virtual s32 get_default_list_kind();

    /** @brief Destroy the cursor, then detach this object and queue it for release. */
    virtual void release();

    /** @brief Park the cursor off screen once it has arrived. */
    virtual void update();

    /**
     * @brief Create the selection cursor off screen and queue it for display.
     * @return One on success, or zero when the cursor can't be allocated.
     */
    s32 create_cursor();

    LibSelectionCursor* cursor;
    u8 state;
};

#endif
