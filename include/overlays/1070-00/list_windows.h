#ifndef SO3_OVERLAYS_1070_00_LIST_WINDOWS_H
#define SO3_OVERLAYS_1070_00_LIST_WINDOWS_H

#include "types.h"
#include "main/item_category.h"
#include "overlays/1067-00/shop.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/widget_aggregate.h"

/**
 * @brief Open a list at a position.
 * @param list List window.
 * @param top First row shown.
 * @param cell Cell the cursor starts on.
 */
static inline void open_list(LibRowContainer* list, s32 top, s8 cell)
{
    list->top_row = top;
    list->cursor_cell = cell;
    list->list_state = 1;
    list->visible = 1;
    list->chosen_entry = -1;
    list->selected_entry = -1;
    list->chosen_button = -1;
}

/**
 * @brief Let the player choose from an open list again.
 * @param list List window.
 */
static inline void select_again(LibRowContainer* list)
{
    list->list_state = 3;
    list->chosen_entry = -1;
    list->selected_entry = -1;
    list->chosen_button = -1;
}

/**
 * @brief Start closing a list.
 * @param list List window.
 */
static inline void close_list(LibRowContainer* list)
{
    list->list_state = 4;
}

/**
 * @brief Test a list's state.
 * @param list List window.
 * @param state State to compare with; zero means the list has stopped.
 * @return One when the list is in that state, otherwise zero.
 */
static inline u8 in_list_state(const LibRowContainer* list, s32 state)
{
    return list->list_state == state;
}

/** 0x11C-byte row of FieldSelectWindow2: one text. */
class FieldSelectRow2 : public LibAggregateRow
{
public:
    /**
     * @brief Show or hide the text.
     * @param owner List that owns the row.
     * @param visible Nonzero to show the row.
     */
    virtual void set_visible(LibRowContainer* owner, u8 visible);

    /**
     * @brief Show an entry's text, narrowed to fit the list.
     * @param owner List that owns the row.
     * @param index Entry index.
     */
    virtual void refresh_row(LibRowContainer* owner, s32 index);

    /**
     * @brief Move the text.
     * @param owner List that owns the row.
     * @param x Horizontal position.
     * @param y Vertical position.
     */
    virtual void position_row(LibRowContainer* owner, float x, float y);

    LibTextWidget text;
};

/** 0x4D8-byte list of consecutive texts of a text bank, with vtable 0x1768F0 in main data. */
class FieldSelectWindow2 : public LibRowContainer
{
public:
    virtual ~FieldSelectWindow2();

    /**
     * @brief Create a row and its text.
     * @param index Row index; unused.
     * @return The new row, or null when it couldn't be set up.
     */
    virtual void* create_row(s32 index);

    /**
     * @brief Set the list up for a run of texts.
     * @param source Text bank.
     * @param first_key Key of the first entry's text.
     * @param count Number of entries.
     * @param shown_rows Rows to make room for, or zero for all of them.
     * @param x Horizontal position.
     * @param y Vertical position.
     * @param width List width.
     * @return One on success, otherwise zero.
     */
    s32 init_list(s32 source, s32 first_key, s32 count, s32 shown_rows, float x, float y, float width);

    s32 text_source;
    s32 first_key;
};

/** 0x220-byte row of FieldFactorSelectWindow: a factor's number and name. */
class FieldFactorSelectRow : public LibAggregateRow
{
public:
    /**
     * @brief Show or hide the number and the name.
     * @param owner List that owns the row.
     * @param visible Nonzero to show the row.
     */
    virtual void set_visible(LibRowContainer* owner, u8 visible);

    /**
     * @brief Show a factor's number and name, in another colour when the factor is marked dropped.
     * @param owner List that owns the row.
     * @param index Factor ID, or zero for none.
     */
    virtual void refresh_row(LibRowContainer* owner, s32 index);

    /**
     * @brief Move the number and the name.
     * @param owner List that owns the row.
     * @param x Horizontal position.
     * @param y Vertical position.
     */
    virtual void position_row(LibRowContainer* owner, float x, float y);

    LibNumberWidget number;
    LibTextWidget name;
};

/** 0x4D4-byte list of every item factor, with vtable 0x176A20 in main data. */
class FieldFactorSelectWindow : public LibRowContainer
{
public:
    virtual ~FieldFactorSelectWindow();

    /**
     * @brief Create a row with its number and its name.
     * @param index Row index; unused.
     * @return The new row, or null when it couldn't be set up.
     */
    virtual void* create_row(s32 index);

    /**
     * @brief Set the list up.
     * @param source Text bank with the factor names.
     * @return One on success, otherwise zero.
     */
    s32 init_list(s32 source);

    /**
     * @brief Scroll the list to a factor and restart the selection there.
     * @param index Factor ID.
     */
    void select_factor(u16 index);

    s32 text_source;
};

#define FIELD_ITEM_SELECT_COUNT 100

/** 0x108-byte row of FieldItemSelectWindow: an item's name. */
class FieldItemSelectRow : public LibAggregateRow
{
public:
    /**
     * @brief Show or hide the name.
     * @param owner List that owns the row.
     * @param visible Nonzero to show the row.
     */
    virtual void set_visible(LibRowContainer* owner, u8 visible);

    /**
     * @brief Show an item's name, in another colour when it's marked new.
     * @param owner List that owns the row.
     * @param index Entry index.
     */
    virtual void refresh_row(LibRowContainer* owner, s32 index);

    /**
     * @brief Move the name.
     * @param owner List that owns the row.
     * @param x Horizontal position.
     * @param y Vertical position.
     */
    virtual void position_row(LibRowContainer* owner, float x, float y);

    LibItemCodeWidget name;
};

/** 0x660-byte list of an item type's unequipped items, with vtable 0x177010 in main data. */
class FieldItemSelectWindow : public LibRowContainer
{
public:
    virtual ~FieldItemSelectWindow();

    /**
     * @brief Create a row and its name.
     * @param index Row index; unused.
     * @return The new row, or null when it couldn't be set up.
     */
    virtual void* create_row(s32 index);

    /**
     * @brief Collect an item type's unequipped items, order them by modification number and set the list up.
     * @param item_code One-based item code.
     * @return One on success, or zero when there are no items or the setup fails.
     */
    s32 init_list(u16 item_code);

    ItemCreationAllocationRecord* items[FIELD_ITEM_SELECT_COUNT];
};

/** One category of a shop's inventory. */
struct FieldShopCategoryItems
{
    /**
     * @brief Select a category.
     * @param shop Shop transaction.
     * @param category Shop category.
     */
    void set(ShopTransaction* shop, u8 category)
    {
        this->shop = shop;
        this->category = category;
    }

    /**
     * @brief Get the number of items in the category.
     * @return The number of items, or zero for an invalid category.
     */
    s32 count() const
    {
        const ShopTransaction* shop = this->shop;
        u8 index = category;

        if (index < SHOP_CATEGORY_COUNT)
        {
            return shop->category_items[index].count;
        }

        return 0;
    }

    /**
     * @brief Get an item of the category.
     * @param index Position in the category.
     * @return One-based item code.
     */
    u16 item_code(u16 index) const
    {
        return shop_get_category_item(shop, category, index);
    }

    /**
     * @brief Get how many of an item type are being bought.
     * @param code One-based item code.
     * @return The quantity, or zero for an invalid code.
     */
    u8 purchase_quantity(u16 code) const
    {
        const ShopTransaction* shop = this->shop;
        u8 valid = code >= 1 && code <= ITEM_TYPE_COUNT;

        if (valid)
        {
            return shop->purchase_quantities[code - 1];
        }

        return 0;
    }

    ShopTransaction* shop;
    s32 category;
};

/** 0x324-byte row of FieldBuyItemWindow: an item's code, its name and how many are being bought. */
class FieldBuyItemRow : public LibAggregateRow
{
public:
    /**
     * @brief Show or hide the row's widgets.
     * @param owner List that owns the row.
     * @param visible Nonzero to show the row.
     */
    virtual void set_visible(LibRowContainer* owner, u8 visible);

    /**
     * @brief Show an item's code, name and quantity, in a colour that depends on its stock.
     * @param owner List that owns the row.
     * @param index Entry index.
     */
    virtual void refresh_row(LibRowContainer* owner, s32 index);

    /**
     * @brief Move the row's widgets.
     * @param owner List that owns the row.
     * @param x Horizontal position.
     * @param y Vertical position.
     */
    virtual void position_row(LibRowContainer* owner, float x, float y);

    LibNumberWidget code;
    LibTextWidget name;
    LibNumberWidget quantity;
};

/** 0x4DC-byte list of a shop category's items, with vtable 0x176CF0 in main data. */
class FieldBuyItemWindow : public LibRowContainer
{
public:
    virtual ~FieldBuyItemWindow();

    /**
     * @brief Create a row and its widgets.
     * @param index Row index; unused.
     * @return The new row, or null when it couldn't be set up.
     */
    virtual void* create_row(s32 index);

    /**
     * @brief Set the list up for a shop category.
     * @param shown_rows Rows to make room for.
     * @param source Text bank with the item names.
     * @param shop Shop transaction.
     * @param category Shop category.
     * @param x Horizontal position.
     * @param y Vertical position.
     * @param width List width.
     * @return One on success, otherwise zero.
     */
    s32 init_list(s32 shown_rows, s32 source, ShopTransaction* shop, u8 category, float x, float y, float width);

    s32 text_source;
    FieldShopCategoryItems items;
};

#endif
