#ifndef SO3_OVERLAYS_1067_00_LIST_WINDOW_H
#define SO3_OVERLAYS_1067_00_LIST_WINDOW_H

#include "types.h"
#include "overlays/1067-00/window_base.h"

struct LibDrawWidget;

/** Scrolling grid list: layout, cursor cell, scroll state and the scroll indicator. */
typedef struct FieldMenuListState
{
    struct LibWidget* scroll_indicator;
    struct LibWidget* list_cursor;
    float cursor_x;
    float cursor_y;
    float scroll_offset;
    float scroll_progress;
    u16 entry_count;
    u16 column_width;
    u16 row_height;
    u16 total_rows;
    s16 max_scroll;
    s16 top_row;
    s16 selected_index;
    u8 columns;
    u8 visible_rows;
    u8 cursor_cell;
    u8 pad29[2];
    u8 enabled_directions;
    u32 page_delay;
    u8 pad30[4];
    float cursor_origin_x;
    float cursor_origin_y;
    u8 marker_tracks;
    u8 unk3d[3];
} FieldMenuListState;

/**
 * @brief Set the list's grid layout and put the cursor on the first entry.
 * @param object List state.
 * @param columns Number of columns.
 * @param visible_rows Number of rows shown at once; its low byte is stored.
 * @param column_width Horizontal distance between columns.
 * @param row_height Vertical distance between rows.
 */
void configure_list_layout(FieldMenuListState* object, u8 columns, u32 visible_rows, u16 column_width, u16 row_height);

/**
 * @brief Store the selected entry and report whether confirm or cancel was pressed.
 * @param object List state.
 * @return 1 for confirm, 0xFFFF for cancel (the selected entry becomes -1), otherwise 0.
 */
u16 poll_list_choice(FieldMenuListState* object);

class FieldMenuListNavigator : public FieldMenuListState
{
public:
    /**
     * @brief Refresh the visible record rows.
     * @param start First record index.
     */
    virtual void refresh_rows(s32 start);

    /**
     * @brief Position the row displays.
     * @param start Base vertical coordinate.
     */
    virtual void set_scroll_position(float start);

    /**
     * @brief Set the entry count, scroll to a row and place the cursor on a cell.
     * @param count Number of entries; stored as a halfword.
     * @param start Top row; stored as a signed halfword.
     * @param selected Cursor cell within the visible rows; stored as a byte.
     */
    void configure_selection(s32 count, s32 start, s32 selected);

    /**
     * @brief Move the list selection with the direction buttons and page with the shoulder buttons.
     * @return True when the selection, scroll or page changed (a cursor sound is played).
     */
    bool handle_navigation();

    /**
     * @brief Step the list's row scroll and move the scroll indicator with it.
     */
    void step_scroll();

    FieldTextUnderline* selection_marker;
    LibWidget* row_texts[15];
    u8 input_active;
    u8 refresh_pending;
    u8 unk86[2];
    s32 list_entry_count;
    u8 list_category;
    u8 unk8d[3];
};

/** Menu window holding a scrolling list (the list part starts at offset 0xA8). */
class FieldMenuListWindow : public FieldMenuWindow, public FieldMenuListNavigator
{
public:
    /** @brief Initialize list state and all fifteen display slots. */
    FieldMenuListWindow();

    virtual ~FieldMenuListWindow();

    /** @brief Count down the page delay, then move the selection and scroll the rows, or redraw the rows when asked. */
    virtual void update();

    /**
     * @brief Move the selection marker under a widget, creating the marker on first use.
     * @param target Widget to underline, or null to hide the marker.
     * @param color Packed marker color.
     */
    void set_selection_marker(LibDrawWidget* target, u32 color);

    /**
     * @brief Create the list's panel, rows, cursor and scroll indicator.
     * @param associated Resource slot for the text.
     * @return One after creating them, or zero when an allocation fails.
     */
    virtual s32 create_list_widgets(u32 associated);

    /**
     * @brief Show a category's entries.
     * @param category Category to show.
     */
    virtual void show_category(u8 category);

    /**
     * @brief Show or hide the panel, the rows, the selection marker, the cursor and the scroll indicator.
     * @param value Nonzero to show them.
     * @param alternate Nonzero for a full-brightness cursor, zero for a dimmed one.
     */
    virtual void set_list_visible(u32 value, u32 alternate);

    /**
     * @brief Turn the list's input handling on or off.
     * @param value Nonzero to take input.
     */
    virtual void set_input_active(u8 value);
};

#endif
