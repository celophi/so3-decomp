#ifndef SO3_OVERLAYS_1070_00_ITEM_DEBUGGER_H
#define SO3_OVERLAYS_1070_00_ITEM_DEBUGGER_H

#include "types.h"
#include "main/item_category.h"
#include "overlays/1067-00/field_list.h"
#include "overlays/1067-00/shop.h"
#include "overlays/1070-00/list_windows.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/widget_aggregate.h"

class FieldItemDebugger;
class LibMessageWindow;

enum
{
    FIELD_ITEM_TABLE_ROW_COUNT = 14,
    FIELD_ITEM_TABLE_VISIBLE_ROWS = 13,
    FIELD_ITEM_FACTOR_COUNT = 8
};

/** Orders of the item table. */
enum FieldItemTableOrder
{
    FIELD_ITEM_TABLE_BY_CODE = 0,
    FIELD_ITEM_TABLE_BY_SORT_ORDER = 1
};

/** States of the item debugger's own windows, in the order update_state runs them; idle keeps the window shut. */
enum FieldItemWindowState
{
    FIELD_ITEM_WINDOW_IDLE = 0,
    FIELD_ITEM_WINDOW_OPEN = 1,
    FIELD_ITEM_WINDOW_WAIT_OPEN = 2,
    FIELD_ITEM_WINDOW_SELECT = 3,
    FIELD_ITEM_WINDOW_CLOSE = 4,
    FIELD_ITEM_WINDOW_WAIT_CLOSE = 5
};

/** 0x30C-byte row of FieldItemTableWindow: an item's code, its name and how many are held. */
struct FieldItemTableRow
{
    /**
     * @brief Show or hide the row's widgets.
     * @param visible Nonzero to show the row.
     */
    void set_visible(u8 visible)
    {
        code.enabled = visible;
        name.enabled = visible;
        quantity.enabled = visible;
    }

    LibNumberWidget code;
    LibItemCodeWidget name;
    LibNumberWidget quantity;
};

/** 0x36F0-byte list of every item type, by code or by sort order, with vtable 0x176C10 in main data. */
class FieldItemTableWindow : public LibAggregateContainer
{
public:
    FieldItemTableWindow()
    {
    }

    virtual ~FieldItemTableWindow();

    /** @brief Run the list's open, select and close states, after applying a pending refresh. */
    virtual void update_state();

    /**
     * @brief Fill the rows with the item types from a position on.
     * @param index Position of the first row's item type.
     */
    virtual void refresh_rows(s32 index);

    /**
     * @brief Lay the rows out from a scroll offset.
     * @param value Scroll offset of the first row.
     */
    virtual void arrange_rows(float value);

    /** @brief Put the item types in the selected order and show the order's name. */
    void sort_items();

    /**
     * @brief Show or hide the rows and the list's widgets.
     * @param visible Nonzero to show them.
     */
    void set_list_visible(u8 visible);

    /**
     * @brief Set the window up.
     * @param debugger Item debugger that owns the window.
     * @return One on success, otherwise zero.
     */
    s32 init(FieldItemDebugger* debugger);

    /**
     * @brief Open the list at a position.
     * @param top First row shown.
     * @param cell Cell the cursor starts on.
     * @param order FieldItemTableOrder to show the item types in.
     */
    void open_list(s32 top, s8 cell, u8 order)
    {
        top_row = top;
        cursor_cell = cell;
        this->order = order;
        state = FIELD_ITEM_WINDOW_OPEN;
        visible = 1;
        chosen_entry = -1;
        selected_entry = -1;
        chosen_button = -1;
    }

    /** @brief Let the player choose again. */
    void select_again()
    {
        state = FIELD_ITEM_WINDOW_SELECT;
        chosen_entry = -1;
        selected_entry = -1;
        chosen_button = -1;
    }

    /** @brief Start closing the list. */
    void close_list()
    {
        state = FIELD_ITEM_WINDOW_CLOSE;
    }

    /**
     * @brief Test the list's state.
     * @param value FieldItemWindowState to compare with.
     * @return One when the list is in that state, otherwise zero.
     */
    u8 in_state(s32 value) const
    {
        return state == value;
    }

    FieldItemDebugger* debugger;
    FieldItemTableRow rows[FIELD_ITEM_TABLE_ROW_COUNT];
    LibTextWidget help;
    LibTextWidget order_name;
    u16 item_order[ITEM_TYPE_COUNT];
    u8 order;
    u8 state;
};

enum
{
    FIELD_ITEM_LABEL_COUNT = 10,
    FIELD_ITEM_COUNT_LABEL = 8
};

/** Cells of FieldItemEditWindow that the cursor stops on. */
enum FieldItemEditCell
{
    FIELD_ITEM_EDIT_MODIFICATION = 0,
    FIELD_ITEM_EDIT_FIRST_FACTOR = 1,
    FIELD_ITEM_EDIT_LAST_FACTOR = 8,
    FIELD_ITEM_EDIT_COUNT = 9,
    FIELD_ITEM_EDIT_ACCEPT = 10
};

/** 0x2050-byte window that edits an item's modification number, its factors and how many to create, with vtable 0x176B50 in main data. */
class FieldItemEditWindow : public LibContainer
{
public:
    FieldItemEditWindow()
    {
    }

    virtual ~FieldItemEditWindow();

    /** @brief Run the window's open, select and close states, after applying a pending refresh. */
    virtual void update_state();

    /** @brief Show the debugger's current item, factors and count. */
    void refresh_values();

    /**
     * @brief Show or hide the widgets, keeping the count hidden while an existing item is edited.
     * @param visible Nonzero to show them.
     */
    void set_widgets_visible(u8 visible);

    /**
     * @brief Set the window up.
     * @param debugger Item debugger that owns the window.
     * @param edits_item Nonzero to edit an existing item, zero to create new ones.
     * @return One on success, otherwise zero.
     */
    s32 init(FieldItemDebugger* debugger, s32 edits_item);

    /** @brief Open the window. */
    void open_window()
    {
        state = FIELD_ITEM_WINDOW_OPEN;
        visible = 1;
        chosen_entry = -1;
        selected_entry = -1;
    }

    /** @brief Let the player choose again. */
    void select_again()
    {
        state = FIELD_ITEM_WINDOW_SELECT;
        chosen_entry = -1;
        selected_entry = -1;
    }

    /** @brief Start closing the window. */
    void close_window()
    {
        state = FIELD_ITEM_WINDOW_CLOSE;
    }

    /**
     * @brief Test the window's state.
     * @param value FieldItemWindowState to compare with.
     * @return One when the window is in that state, otherwise zero.
     */
    u8 in_state(s32 value) const
    {
        return state == value;
    }

    FieldItemDebugger* debugger;
    LibAggregateFrame frame;
    LibSelectionBox selection_box;
    LibTextWidget labels[FIELD_ITEM_LABEL_COUNT];
    LibItemCodeWidget name;
    LibNumberWidget factor_numbers[FIELD_ITEM_FACTOR_COUNT];
    LibTextWidget factor_names[FIELD_ITEM_FACTOR_COUNT];
    LibNumberWidget count;
    LibMovingWidget cursor;
    s32 selected_entry;
    s32 chosen_entry;
    u8 cell;
    u8 state;
    u8 edits_item;
    u8 refresh_pending;
};

/** Screens of the item debugger. */
enum FieldItemDebuggerMode
{
    FIELD_ITEM_DEBUGGER_OFF = 0,
    FIELD_ITEM_DEBUGGER_MENU = 1,
    FIELD_ITEM_DEBUGGER_ITEMS = 2,
    FIELD_ITEM_DEBUGGER_SHOP = 3
};

/** 0x78-byte menu that hands out items, edits them and drives the shops ("ItemDebugger.cpp"), with vtable 0x176B30 in main data. */
class FieldItemDebugger : public FieldListObject
{
public:
    /** @brief Create the menu without any windows. */
    FieldItemDebugger();

    virtual ~FieldItemDebugger();

    /**
     * @brief Get the list kind used when registration requests the default.
     * @return Always 4.
     */
    virtual s32 get_default_list_kind();

    /** @brief Read the pad, run the current screen and play its sound. */
    virtual void update();

    /** @brief Called when the main menu has closed; does nothing here. */
    virtual void on_main_menu_closed();

    /** @brief Start showing the main menu. */
    void start()
    {
        mode = FIELD_ITEM_DEBUGGER_MENU;
        step = 0;
    }

    /**
     * @brief Report whether the menu has closed.
     * @return One when it isn't showing.
     */
    s32 is_done() const
    {
        return mode == FIELD_ITEM_DEBUGGER_OFF ? 1 : 0;
    }

    /** @brief Run the main menu: open a screen, clear the new marks, create every item or invent every item. */
    void update_menu();

    /** @brief Run the item screen: pick an item type, then create or edit items of it. */
    void update_items();

    /** @brief Run the shop screen: pick a shop, a category and the items to buy. */
    void update_shop();

    /**
     * @brief Invent an item type and put it in the shops of its category.
     * @param item_code One-based item code.
     * @return True when the item type was invented.
     */
    bool invent_item(u16 item_code);

    s32 text_source;
    FieldSelectWindow2* main_menu;
    FieldItemTableWindow* item_table;
    FieldItemSelectWindow* item_list;
    FieldItemEditWindow* editor;
    FieldFactorSelectWindow* factor_list;
    FieldSelectWindow2* shop_list;
    FieldSelectWindow2* trade_menu;
    FieldSelectWindow2* category_menu;
    FieldBuyItemWindow* buy_list;
    LibMessageWindow* message;
    ShopTransaction* transaction;
    ItemCreationAllocationRecord* item;
    s32 sound;
    u16 factors[FIELD_ITEM_FACTOR_COUNT];
    u16 held;
    u16 pressed;
    u16 repeated;
    u16 item_code;
    u16 table_row;
    u16 factor_row;
    u8 edits_item;
    u8 modification_number;
    u8 create_count;
    s8 factor_slot;
    s8 previous_slot;
    u8 shop;
    u8 trade_mode;
    u8 category;
    u8 mode;
    u8 step;
    u8 menu_cell;
    u8 table_cell;
    u8 table_order;
    u8 factor_cell;
};

#endif
