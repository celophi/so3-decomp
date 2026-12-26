#ifndef SO3_OVERLAYS_LIB_WIDGET_AGGREGATE_H
#define SO3_OVERLAYS_LIB_WIDGET_AGGREGATE_H

#include "types.h"
#include "main/item_category.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/moving_widget.h"

class LibRowContainer;
class LibWidgetAggregate;

/** One row of a LibRowContainer list; each menu supplies its own row class. */
class LibAggregateRow
{
public:
#ifdef SO3_FIELD_1070
    virtual ~LibAggregateRow()
    {
    }
#else
    virtual ~LibAggregateRow();
#endif

    /**
     * @brief Show or hide the row's widgets.
     * @param owner List that owns the row.
     * @param visible Nonzero to show the row.
     */
    virtual void set_visible(LibRowContainer* owner, u8 visible) = 0;

    /**
     * @brief Fill the row for an entry.
     * @param owner List that owns the row.
     * @param index Entry index.
     */
    virtual void refresh_row(LibRowContainer* owner, s32 index) = 0;

    /**
     * @brief Move the row.
     * @param owner List that owns the row.
     * @param x Horizontal position.
     * @param y Vertical position.
     */
    virtual void position_row(LibRowContainer* owner, float x, float y) = 0;

    /**
     * @brief Read the row's float setting.
     * @param owner List that owns the row.
     * @return The setting.
     */
#ifdef SO3_FIELD_1070
    virtual float get_setting(LibRowContainer* owner)
    {
        return 0.0f;
    }
#else
    virtual float get_setting(LibRowContainer* owner) = 0;
#endif
};

/** Panel with vtable D_1722E0 in main data; the frame of a widget aggregate. */
class LibAggregateFrame : public LibPanel
{
public:
    /** @brief Initialize the panel. */
    LibAggregateFrame();

    virtual ~LibAggregateFrame();

    /**
     * @brief Set the frame up at the origin.
     * @param width Frame width.
     * @param height Frame height.
     * @return True on success.
     */
    bool init_frame(float width, float height)
    {
        if (!lib_panel_init_rectangle(this, 0, 0.0f, 0.0f, width, height, 88.0f))
        {
            return false;
        }

        draws_itself = 0;
        return true;
    }
};

/** Widget aggregate with grid settings and selection callbacks, with vtable D_1723F0 in main data after its data. */
class LibWidgetAggregate
{
public:
    LibAggregateFrame list_frame;
    LibScissorWidget row_scissor;
    LibScissorWidget scissor_reset;
    LibListIndicator scroll_indicator;
    LibMovingWidget list_cursor;
    LibSelectionBox selection_box;
    LibMarker selection_underline;
    float page_repeat_delay[2];
    float column_width;
    float row_height;
    float scroll_frames;
    float cursor_origin_x;
    float cursor_origin_y;
    float box_origin_x;
    float box_origin_y;
    float box_width;
    float underline_origin_x;
    float underline_origin_y;
    float underline_width;
    float scroll_offset;
    float scroll_progress;
    s32 choice_buttons;
    s32 entry_count;
    s32 total_rows;
    s32 max_scroll;
    s32 top_row;
    s32 selected_entry;
    s32 chosen_entry;
    s8 columns;
    s8 visible_rows;
    s8 cursor_cell;
    s8 scroll_step;
    s8 scroll_state;
    s8 pad_port;
    s8 chosen_button;
    u8 rows_shown;
    u8 refresh_pending;
    u8 unk319[3];

    ~LibWidgetAggregate()
    {
    }

    /**
     * @brief Fill the visible rows with the entries from a scroll row on; the base has no rows.
     * @param index First entry row shown.
     */
    virtual void refresh_rows(s32 index);

    /**
     * @brief Lay the rows out from a scroll offset; the base has no rows.
     * @param value Scroll offset of the first row.
     */
    virtual void arrange_rows(float value);

    /**
     * @brief Report the width the selection markers take when they have none of their own.
     * @return Zero in the base.
     */
    virtual float get_selected_width();

    /**
     * @brief Apply pad input to the selection, scrolling and paging, and count down the page repeat delays.
     * @return True when the selection or scroll position changed.
     */
    virtual bool handle_list_input();

    /**
     * @brief Read the result of a running selection from the pad and record the chosen entry.
     * @return Positive when an entry was chosen, negative when the selection was cancelled, otherwise zero.
     */
    s32 poll_choice();

    void poll_choice_buttons(s32& result);

    /**
     * @brief Test whether the aggregate takes input this frame, and place the markers when it does.
     * @return One when the cursor has arrived and no scroll is running, otherwise zero.
     */
    u8 ready_for_input();

    /** @brief Run a pending row scroll and update the scroll indicator. */
    void update_scroll();

    /**
     * @brief Start a selection: set the entry count and position, refresh the rows and place the cursor and markers.
     * @param first First row shown.
     * @param selected Cell the cursor starts on.
     * @param count Number of entries.
     */
    void start_selection(s32 first, s32 selected, s32 count);

    /**
     * @brief Point the aggregate's list indicator at its scroll position, as a percentage.
     */
    void update_indicator();

    /**
     * @brief Set the aggregate's entry count, grid shape and cell size, and take the widgets' current places as origins.
     * @param count Number of entries.
     * @param columns Cells per row.
     * @param visible_rows Rows shown at once.
     * @param column_width Distance between columns.
     * @param row_height Distance between rows.
     * @param scroll_frames Frames a one-row scroll takes.
     */
    void configure_layout(s32 count, s32 columns, s32 visible_rows, float column_width, float row_height,
                          float scroll_frames);
};

/** Widget container with a selection aggregate, with vtable D_172320 in main data. */
class LibAggregateContainer : public LibContainer, public LibWidgetAggregate
{
public:
    LibAggregateContainer();

    virtual ~LibAggregateContainer();
};

/** Container owning up to 32 interface rows, with MAIN vtable at 0x1721F0. */
class LibRowContainer : public LibAggregateContainer
{
public:
    /** @brief Initialize the container and set its transform type. */
    LibRowContainer();

    virtual ~LibRowContainer();

    /** @brief Run the container state hook. */
    virtual void update_state();

    /**
     * @brief Create the row for an index.
     * @param index Row index.
     * @return The new row.
     */
    virtual void* create_row(s32 index) = 0;

    /**
     * @brief Called when the selected index changes.
     * @param index Selected index.
     */
    virtual void notify_index(s32 index);

    /** @brief Called when the selection is cancelled. */
    virtual void notify_cancel();

    /**
     * @brief Fill the visible rows with the entries from a scroll row on, hiding rows past the last entry.
     * @param index First entry row shown.
     */
    virtual void refresh_rows(s32 index);

    /**
     * @brief Arrange the rows downwards from a height, one row spacing apart.
     * @param value Height of the first row before the 16-unit margin.
     */
    virtual void arrange_rows(float value);

    /**
     * @brief Report the selected row's width, which markers without one of their own take.
     * @return The selected row's setting.
     */
    virtual float get_selected_width();

    /**
     * @brief Show or hide every row and the six aggregate widgets.
     * @param visible Nonzero to show them.
     */
    void set_rows_visible(u8 visible);

    /**
     * @brief Set the list up: its frame, scissors, markers, indicator, cursor and rows.
     * @param count Number of entries.
     * @param flags Bit 0 starts the list open without its transition (otherwise it starts hidden), bits 1 and 2 show
     *              the two markers, bits 3 and 4 mute the confirm and cancel sounds.
     * @param x Horizontal position.
     * @param y Vertical position.
     * @param width List width.
     * @param height List height.
     * @param row_height Height of one row.
     * @param timing Scroll timing passed to the aggregate.
     * @return One on success, or zero when a widget or row couldn't be set up.
     */
    s32 init(s32 count, s32 flags, float x, float y, float width, float height, float row_height, float timing);

    void* rows[32];
    float list_x;
    float list_y;
    float list_width;
    float list_height;
    s32 row_count;
    s32 list_state;
    u8 mute_confirm;
    u8 mute_cancel;
    u8 start_open;
    u8 unk4ab[5];
};

/** LibTextLinesContainer::init flags. */
enum LibTextLinesFlag
{
    LIB_TEXT_LINES_CANCELLABLE = 0x1,
    LIB_TEXT_LINES_UNDERLINE_ONLY = 0x2,
    LIB_TEXT_LINES_NO_CURSOR = 0x4,
    LIB_TEXT_LINES_NO_MARKERS = 0x8,
    LIB_TEXT_LINES_KEEP_OPEN = 0x10,
    LIB_TEXT_LINES_START_CLOSED = 0x20,
    LIB_TEXT_LINES_NO_FRAME = 0x10000,
    LIB_TEXT_LINES_DESTROY_ON_CLOSE = 0x80000000
};

/** LibTextLinesContainer list states, in the order update_state runs them; idle stops the list. */
enum LibTextLinesState
{
    LIB_TEXT_LINES_IDLE = 0,
    LIB_TEXT_LINES_OPEN_FRAME = 1,
    LIB_TEXT_LINES_WAIT_FRAME_OPEN = 2,
    LIB_TEXT_LINES_SHOW_ITEMS = 3,
    LIB_TEXT_LINES_FADE_IN = 4,
    LIB_TEXT_LINES_START_SELECTION = 5,
    LIB_TEXT_LINES_SELECT = 6,
    LIB_TEXT_LINES_END_SELECTION = 7,
    LIB_TEXT_LINES_FADE_OUT = 8,
    LIB_TEXT_LINES_HIDE_ITEMS = 9,
    LIB_TEXT_LINES_WAIT_FRAME_CLOSE = 10,
    LIB_TEXT_LINES_CLOSE = 11
};

/**
 * Container showing up to sixteen lines of text over a frame, with a cursor and markers to pick one; vtable D_174F70
 * in main data.
 */
class LibTextLinesContainer : public LibContainer
{
public:
    /** @brief Initialize the lines, the frame widgets and the container. */
    LibTextLinesContainer()
    {
        // The older Field build (1070-00) gives it no type ID.
#ifndef SO3_FIELD_1070
        set_type_id(0x6FF3);
#endif
    }

    /** @brief Run the container state hook. */
    virtual void update_state();

    virtual ~LibTextLinesContainer();

    /**
     * @brief Called by the state hook when the list closes; the base does nothing.
     * @param result Chosen item number, or zero when cancelled.
     */
    virtual void on_list_closed(s32 result);

    /**
     * @brief Add a line of text from a resource slot.
     * @param slot Resource slot index.
     * @param key Key of the text in the slot.
     * @return The line's widget, or null when the lines are used up or the text can't be measured.
     */
    LibTextWidget* add_item(s32 slot, u32 key);

    /**
     * @brief Set the list up for up to 16 items: frame, cursor, markers and item text widgets, attached by the flags.
     * @param x Horizontal position.
     * @param y Vertical position.
     * @param width Frame width.
     * @param height Frame height.
     * @param capacity Number of items, at most 16.
     * @param flags LibTextLinesFlag bits: no frame, cursor or markers, the underline alone, cancellable, staying open
     *        on a choice, starting closed and hidden, destroying the list once it closes.
     * @param text_flag Flag passed to each item's text setup.
     * @return 1 on success, 0 when a part can't be set up or the capacity is too large.
     */
    s32 init(float x, float y, float width, float height, s32 capacity, u32 flags, u8 text_flag);

    LibMovingWidget cursor;
    LibAggregateFrame frame;
    LibSelectionBox selection_box;
    LibMarker underline;
    LibTextWidget items[16];
    s32 item_capacity;
    s32 item_count;
    s32 selected_item;
    s32 result;
    s32 list_state;
    u8 pad_port;
    u8 text_flag;
    u8 can_cancel;
    u8 keep_open;
    u8 show_frame;
    u8 show_cursor;
    u8 show_marker;
    u8 show_markers;
    u8 destroy_on_close;
};

#endif
