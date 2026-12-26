#ifndef SO3_OVERLAYS_LIB_CODE_WIDGETS_H
#define SO3_OVERLAYS_LIB_CODE_WIDGETS_H

#include "types.h"
#include "main/item_category.h"
#include "overlays/lib/draw_widget.h"

struct LibItemCodeWidget;
struct LibDetailCodeWidget;

/** Price and properties of an item factor, listed at g_factor_records by factor ID minus one. */
typedef struct LibFactorRecord
{
    u32 price : 20;
    u32 unk14 : 5;
    u32 battle_usable : 1;
    u32 affects_wearer : 1;
    u32 always_shown : 1;
    u32 dropped : 1;
    u32 unk1d : 3;
} LibFactorRecord;

/**
 * @brief Get the shop ID of a dynamic shop.
 * @param shop One-based dynamic shop number, 1 to 11.
 * @return The shop ID, or zero for an invalid number.
 */
s32 lib_dynamic_shop_id(s32 shop);

/**
 * @brief Calculate an item type's catalog price: its base price plus the price of each of its factors.
 * @param record Item type's category record.
 * @return The price, at most 99999999.
 */
u32 lib_item_catalog_price(const ItemCreationCategoryRecord* record);

/**
 * @brief Initialize the item code widget's rectangle and drawing storage.
 * @param object Item code widget.
 * @param x Rectangle origin x.
 * @param y Rectangle origin y.
 * @param width Rectangle width.
 * @param height Rectangle height.
 * @param code Initial item code.
 * @param variation Code variation.
 * @param flag Drawing state flag.
 * @return One on successful initialization, otherwise zero.
 */
s32 lib_item_code_init_rectangle(LibItemCodeWidget* object, float x, float y, float width, float height, u16 code, u8 variation, u8 flag);

/**
 * @brief Initialize the detail code widget's rectangle and drawing storage.
 * @param object Detail code widget.
 * @param code Initial detail code.
 * @param variation Code variation.
 * @param flag Drawing state flag.
 * @param x Rectangle origin x.
 * @param y Rectangle origin y.
 * @param width Rectangle width.
 * @param height Rectangle height.
 * @return One on successful initialization, otherwise zero.
 */
s32 lib_detail_code_init_rectangle(LibDetailCodeWidget* object, u16 code, u8 variation, u8 flag, float x, float y, float width, float height);

extern const LibFactorRecord g_factor_records[];
struct LibTextExtent;

/** Item code widget with MAIN vtable at 0x172410. */
struct LibItemCodeWidget : public LibDrawWidget
{
    /** @brief Initialize the item code widget and select kind 15. */
    LibItemCodeWidget()
    {
        kind = 15;
    }

#ifdef SO3_FIELD_1070
    virtual ~LibItemCodeWidget()
    {
    }
#else
    virtual ~LibItemCodeWidget();
#endif

    /** @brief Draw the code widget. */
    virtual void draw();

    /**
     * @brief Lay the item code widget's text out off screen and measure it.
     * @return Extent of the laid-out text.
     */
    LibTextExtent* func_00413D30();

    /**
     * @brief Show an item's name and mark the widget for redraw.
     * @param code One-based item code.
     * @param variation Code variation.
     */
    void set_item(u16 code, u8 variation)
    {
        unkfc = code;
        unkfe = variation;
        needs_redraw = 1;
    }

    u16 unkfc;
    u8 unkfe;
    u8 unkff;
};
/** Detail code widget with MAIN vtable at 0x172440. */
struct LibDetailCodeWidget : public LibDrawWidget
{
    /** @brief Initialize the detail code widget and select kind 16. */
    LibDetailCodeWidget()
    {
        kind = 16;
    }

    virtual ~LibDetailCodeWidget();

    /** @brief Draw the code widget. */
    virtual void draw();

    u16 unkfc;
    u8 unkfe;
    u8 unkff;
};

#endif
