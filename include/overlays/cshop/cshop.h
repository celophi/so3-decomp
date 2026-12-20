#ifndef SO3_OVERLAYS_CSHOP_CSHOP_H
#define SO3_OVERLAYS_CSHOP_CSHOP_H

#include "types.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/color_fade.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/light_glare.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/multiline_text.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/list_window.h"
#include "overlays/1067-00/shop.h"

struct ItemCreationAllocationRecord;
class FieldStatusModelWindow;
class LibMarker;
class ItemCreationOptionResourceDisplay;

/** Owned instances of the selected item, with sale prices and factors. */
struct ShopSaleItemWindow : public FieldMenuListWindow
{
    LibItemCodeWidget* item_names[5];
    LibNumberWidget* sale_prices[5];
    LibDetailCodeWidget* factors[8];
    LibMarker* factor_separator;
    LibPanel* panel;

    /** @brief Initialize the sale item window. */
    ShopSaleItemWindow()
    {
        for (s32 i = 0; i < 5; i++)
        {
            item_names[i] = 0;
            sale_prices[i] = 0;
        }

        FieldMenuListWindow();
    }

    virtual ~ShopSaleItemWindow();

    /** @brief Show the selected item instance and its factors. */
    virtual void update();

    /**
     * @brief Open confirmation for selling the selected instance.
     * @return Action result.
     */
    virtual u8 on_confirm();

    /**
     * @brief Return to the sell list.
     * @return Transition result.
     */
    virtual u8 on_cancel();

    /**
     * @brief Open confirmation for selling all instances.
     * @return Action result.
     */
    virtual u8 on_square();

    /**
     * @brief Refresh the visible record displays.
     * @param start First record index.
     */
    virtual void refresh_rows(s32 start);

    /**
     * @brief Position the visible record displays.
     * @param start Base vertical coordinate.
     */
    virtual void set_scroll_position(float start);

    /**
     * @brief Create the list displays.
     * @param associated Full resource source word.
     * @return Creation result.
     */
    virtual s32 create_list_widgets(u32 associated);

    /**
     * @brief Set row and selection visibility.
     * @param visible Row display flag.
     * @param selected Selection display flag.
     */
    virtual void set_list_visible(u32 visible, u32 selected);
};

/** Sellable items grouped by category. */
struct ShopSellListWindow : public FieldMenuListWindow
{
    /** @brief Initialize the sell list window. */
    ShopSellListWindow()
    {
        for (s32 i = 0; i < 6; i++)
        {
            item_names[i] = 0;
            item_counts[i] = 0;
        }

        FieldMenuListWindow();
    }

    LibItemCodeWidget* item_names[6];
    LibNumberWidget* item_counts[6];
    LibPanel* panel;
    u16 item_codes[750];

    virtual ~ShopSellListWindow();

    /** @brief Update the current catalog selection and its highlight. */
    virtual void update();

    /**
     * @brief Open the selected item's instances.
     * @return Action result.
     */
    virtual u8 on_confirm();

    /**
     * @brief Return to the action window.
     * @return Transition result.
     */
    virtual u8 on_cancel();

    /**
     * @brief Toggle the description and base-parameter views.
     * @return Always one.
     */
    virtual u8 on_square();

    /**
     * @brief Select the previous item category.
     * @return Always one.
     */
    virtual s32 on_l2();

    /**
     * @brief Select the next item category.
     * @return Always one.
     */
    virtual s32 on_r2();

    /**
     * @brief Refresh the visible records.
     * @param start First record index.
     */
    virtual void refresh_rows(s32 start);

    /**
     * @brief Position the visible records.
     * @param start Base vertical coordinate.
     */
    virtual void set_scroll_position(float start);

    /**
     * @brief Create the list displays.
     * @param associated Full resource source word.
     * @return Creation result.
     */
    virtual s32 create_list_widgets(u32 associated);

    /**
     * @brief Set row and selection visibility.
     * @param visible Row display flag.
     * @param selected Selection display flag.
     */
    virtual void set_list_visible(u32 visible, u32 selected);
};
/** Shop inventory with prices and purchase quantities. */
struct ShopBuyListWindow : public FieldMenuListWindow
{
    LibItemCodeWidget* item_names[6];
    LibNumberWidget* price_displays[6];
    LibTextWidget* multiply_labels[6];
    LibNumberWidget* quantity_displays[6];
    LibTextWidget* separator_labels[6];
    LibNumberWidget* buy_limit_displays[6];
    LibPanel* panel;
    s32 error_sound_timer;

    /** @brief Initialize the buy list window. */
    ShopBuyListWindow();

    virtual ~ShopBuyListWindow();

    /** @brief Update the selected item, row highlight and error sound timer. */
    virtual void update();

    /** @brief Decrease the selected purchase quantity and refresh its row. */
    virtual void on_left_repeat();

    /** @brief Increase the selected purchase quantity and refresh its row. */
    virtual void on_right_repeat();

    /**
     * @brief Open purchase confirmation.
     * @return Action result.
     */
    virtual u8 on_confirm();

    /**
     * @brief Clear purchase quantities and return to the action window.
     * @return Always two.
     */
    virtual u8 on_cancel();

    /**
     * @brief Open details for the selected item.
     * @return Always one.
     */
    virtual u8 on_triangle();

    /**
     * @brief Toggle the description and base-parameter views.
     * @return Always one.
     */
    virtual u8 on_square();

    /**
     * @brief Select the previous item category.
     * @return Always one.
     */
    virtual s32 on_l2();

    /**
     * @brief Select the next item category.
     * @return Always one.
     */
    virtual s32 on_r2();

    /**
     * @brief Refresh the visible records.
     * @param start First record index.
     */
    virtual void refresh_rows(s32 start);

    /**
     * @brief Position the visible records.
     * @param start Base vertical coordinate.
     */
    virtual void set_scroll_position(float start);

    /**
     * @brief Create the list displays.
     * @param associated Full resource source word.
     * @return Creation result.
     */
    virtual s32 create_list_widgets(u32 associated);

    /**
     * @brief Set row and selection visibility.
     * @param visible Row display flag.
     * @param selected Selection display flag.
     */
    virtual void set_list_visible(u32 visible, u32 selected);
};

/** Item category, description, factors and model. */
struct ShopItemDetailWindow : public FieldMenuWindow
{
    /** @brief Destroy the Field window base. */
    virtual ~ShopItemDetailWindow();

    /** @brief Refresh the detail container and base window. */
    virtual void destroy_window();

    /** @brief Close the detail window after its item model finishes closing. */
    virtual void update();

    /**
     * @brief Request cancellation of the attached status window when present.
     * @return Always two.
     */
    virtual u8 on_cancel();

    /**
     * @brief Create the window displays.
     * @param associated Full resource source word.
     * @return Creation result.
     */
    virtual s32 create_widgets(u32 associated);

    /** @brief Initialize the item detail window. */
    ShopItemDetailWindow();

    LibTextWidget* category_label;
    LibItemCodeWidget* item_name;
    LibMarker* factor_separator;
    LibTextWidget* description_text;
    LibTextWidget* factor_heading;
    LibDetailCodeWidget* factors[8];
    LibPanel* panel;
    LibContainer* detail_container;
    FieldStatusModelWindow* item_model;
    u8 closing;
};

/** Current fol, transaction total and remaining fol. */
struct ShopFolWindow : public FieldMenuWindow
{
    /** @brief Clear the three numeric display pointers. */
    ShopFolWindow() : current_fol(0), transaction_total(0), remaining_fol(0)
    {
    }

    virtual ~ShopFolWindow();

    /** @brief Update current fol, transaction total and remaining fol. */
    virtual void update();

    /**
     * @brief Create the window displays.
     * @param associated Full resource source word.
     * @return Creation result.
     */
    virtual s32 create_widgets(u32 associated);

    LibNumberWidget* current_fol;
    LibNumberWidget* transaction_total;
    LibNumberWidget* remaining_fol;
};

/** Buy and sell actions with the current item category. */
struct ShopActionWindow : public FieldMenuWindow
{
    /** @brief Clear the choice display pointer. */
    ShopActionWindow() : choice(0)
    {
    }

    virtual ~ShopActionWindow();

    /** @brief Highlight the selected action and show the item category. */
    virtual void update();

    /** @brief Move the choice grid in direction 3 unless the window state byte is set. */
    virtual void on_left_repeat();

    /** @brief Move the choice grid in direction 2 unless the window state byte is set. */
    virtual void on_right_repeat();

    /**
     * @brief Enter the selected buy or sell mode.
     * @return Zero while locked, otherwise one.
     */
    virtual u8 on_confirm();

    /**
     * @brief Request the shop window transition.
     * @return Zero while locked, otherwise two.
     */
    virtual u8 on_cancel();

    /**
     * @brief Create the window displays.
     * @param associated Full resource source word.
     * @return Creation result.
     */
    virtual s32 create_widgets(u32 associated);

    FieldGridSelector* choice;
    LibTextWidget* category_label;
    LibTextWidget* buy_label;
    LibTextWidget* sell_label;
    LibClass174C40* previous_category_icon;
    LibClass174C40* next_category_icon;
};

/** Item description and base parameters. */
struct ShopDescriptionWindow : public FieldMenuWindow
{
    LibMultilineText* description;
    LibTextWidget* help_text;
    LibTextWidget* switch_hint;
    LibTextWidget* parameters_heading;
    LibTextWidget* parameter_labels[5];
    LibTextWidget* parameter_separators[5];
    LibNumberWidget* parameter_values[5];
    u32 description_key;
    u8 show_parameters;

    /** @brief Clear the description pointers and toggle state. */
    ShopDescriptionWindow() : description(0), help_text(0), description_key(0), show_parameters(0)
    {
    }

    virtual ~ShopDescriptionWindow();

    /** @brief Show the selected category's five catalog values, or its description text when the value view is off. */
    virtual void update();

    /**
     * @brief Create the description displays and five paired value rows.
     * @param associated Full resource source word.
     * @return One after creating the displays, or zero for a missing resource slot.
     */
    virtual s32 create_widgets(u32 associated);
};

/** Party equipment compatibility and parameter comparisons. */
struct ShopEquipmentPreviewWindow : public FieldMenuWindow
{
    void* unka8;
    ItemCreationOptionResourceDisplay* character_displays[8];
    LibTextWidget* comparison_labels[8];
    s32 pulse_level;
    s32 pulse_step;

    /** @brief Clear the window display pointer. */
    ShopEquipmentPreviewWindow() : unka8(0)
    {
    }

    virtual ~ShopEquipmentPreviewWindow();

    /** @brief Preview the selected item's equipment compatibility and parameter changes. */
    virtual void update();

    /**
     * @brief Create the window displays.
     * @param associated Full resource source word.
     * @return Creation result.
     */
    virtual s32 create_widgets(u32 associated);
};

/** Shop name and scrolling help for the selected action. */
struct ShopHelpWindow : public FieldMenuWindow
{
    /** @brief Clear the message display and scroll state. */
    ShopHelpWindow()
    {
        help_text = 0;
        help_text_width = 0;
        scroll_timer = 0;
        help_action = 0;
        scrolling = 0;
        shop_name_width = 0;
        help_start_x = 0;
        help_clip_left = 0;
        help_clip_width = 0;
    }

    virtual ~ShopHelpWindow();

    /** @brief Update and scroll the selected action's help text. */
    virtual void update();

    /**
     * @brief Set the window text.
     * @param text_key Help message index before the resource offset.
     */
    virtual void show_help(s32 text_key);

    /**
     * @brief Create the window displays.
     * @param associated Full resource source word.
     * @return Creation result.
     */
    virtual s32 create_widgets(u32 associated);

    LibTextWidget* help_text;
    s32 help_text_width;
    s16 scroll_timer;
    u8 scrolling;
    u8 unkb3;
    s32 help_action;
    float shop_name_width;
    float help_start_x;
    float help_clip_left;
    float help_clip_width;
};

/** Background assembled from three resource images. */
struct ShopBackgroundWindow : public FieldMenuWindow
{
    virtual ~ShopBackgroundWindow();

    /**
     * @brief Create the window displays.
     * @param associated Full resource source word.
     * @return Creation result.
     */
    virtual s32 create_widgets(u32 associated);
};

/** Confirmation for selling all instances of the selected item. */
struct ShopSellAllConfirmWindow : public FieldMenuWindow
{
    /** @brief Clear the choice and paired display pointers. */
    ShopSellAllConfirmWindow()
    {
        choice = 0;
        yes_label = 0;
        no_label = 0;
    }

    virtual ~ShopSellAllConfirmWindow();

    /** @brief Update the choice with action code three. */
    virtual void on_left_repeat();

    /** @brief Update the choice with action code two. */
    virtual void on_right_repeat();

    /**
     * @brief Run the selected action.
     * @return Action result.
     */
    virtual u8 on_confirm();

    /**
     * @brief Return to the associated window.
     * @return Transition result.
     */
    virtual u8 on_cancel();

    /**
     * @brief Create the choice display.
     * @param associated Full resource source word.
     * @return Creation result.
     */
    virtual s32 create_widgets(u32 associated);

    FieldGridSelector* choice;
    LibTextWidget* yes_label;
    LibTextWidget* no_label;
};

/** Confirmation for purchasing the selected items. */
struct ShopBuyConfirmWindow : public FieldMenuWindow
{
    /** @brief Clear the choice and paired display pointers. */
    ShopBuyConfirmWindow()
    {
        choice = 0;
        yes_label = 0;
        no_label = 0;
    }

    virtual ~ShopBuyConfirmWindow();

    /** @brief Refresh the choice focus flag. */
    virtual void update();

    /** @brief Update the choice with action code three. */
    virtual void on_left_repeat();

    /** @brief Update the choice with action code two. */
    virtual void on_right_repeat();

    /**
     * @brief Run the selected action.
     * @return Action result.
     */
    virtual u8 on_confirm();

    /**
     * @brief Return to the associated window.
     * @return Transition result.
     */
    virtual u8 on_cancel();

    /**
     * @brief Create the choice display.
     * @param associated Full resource source word.
     * @return Creation result.
     */
    virtual s32 create_widgets(u32 associated);

    FieldGridSelector* choice;
    LibTextWidget* yes_label;
    LibTextWidget* no_label;
};

/** Confirmation for selling the selected item instance. */
struct ShopSellConfirmWindow : public FieldMenuWindow
{
    /** @brief Clear the choice and paired display pointers. */
    ShopSellConfirmWindow()
    {
        choice = 0;
        yes_label = 0;
        no_label = 0;
    }

    virtual ~ShopSellConfirmWindow();

    /** @brief Update the choice with action code three. */
    virtual void on_left_repeat();

    /** @brief Update the choice with action code two. */
    virtual void on_right_repeat();

    /**
     * @brief Run the selected action.
     * @return Action result.
     */
    virtual u8 on_confirm();

    /**
     * @brief Return to the associated window.
     * @return Transition result.
     */
    virtual u8 on_cancel();

    /**
     * @brief Create the choice display.
     * @param associated Full resource source word.
     * @return Creation result.
     */
    virtual s32 create_widgets(u32 associated);

    FieldGridSelector* choice;
    LibTextWidget* yes_label;
    LibTextWidget* no_label;
};

/** Shop copy of the shared movement storage receiver. */
typedef LibMovementState ShopClass187B90;

/** Shop copy of the shared intrusive-link root. */
typedef LibLink ShopClass187B68;
/** Shop copy of the shared intrusive-list sentinel. */
typedef LibListSentinel ShopClass187B78;

/** Shop resources, windows, selected items and transaction state. */
struct ShopState : FieldMenuController
{
    /** @brief Initialize the shop controller and its record selection. */
    ShopState();

    virtual ~ShopState();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /** @brief Queue the shop receiver for resident processing. */
    virtual void release();

    /** @brief Default shop receiver handler. */
    virtual void update();

    /** @brief Default shop receiver handler. */
    virtual void reserved_slot_5();

    /**
     * @brief Initialize the selected records.
     * @return Nonzero when selection links are present.
     */
    virtual u8 setup();

    /** @brief Store the active window at offset 0x20. */
    virtual void set_focus_window(void* value);

    /** @brief Return the active window at offset 0x20. */
    virtual void* get_focus_window();

    /** @brief Store the help window at offset 0x24. */
    virtual void set_help_window(void* value);

    /** @brief Return the help window at offset 0x24. */
    virtual void* get_help_window();

    /** @brief Store the byte at offset 0x28. */
    virtual void set_menu_argument(s8 value);

    /** @brief Return the signed byte at offset 0x28. */
    virtual s8 get_menu_argument();

    /** @brief Return the item-name resource slot. */
    virtual u32 get_resource_slot();

    /** @brief Return the shop window initialization flag. */
    virtual u8 windows_ready();

    /** @brief Register the completed resource buffer and initialize the shop. */
    virtual s32 on_resource_loaded(void* buffer);

    /** @brief Create and attach the shop windows. */
    virtual s32 init_windows();

    /** @brief Release shop resources and clear the discount flags. */
    virtual void destroy_menu();

    /** @brief Default shop receiver hook; returns zero. */
    virtual s32 get_card_task();

    /** @brief Default shop receiver hook; returns zero. */
    virtual s32 get_save_data();

    /** @brief Default shop receiver hook. */
    virtual void unused_slot_68();

    /** @brief Return the shop record selection. */
    virtual FieldRecordSelection* selected_records();

    /** @brief Default shop receiver hook. */
    virtual void unused_slot_70();

    /** @brief Default shop receiver hook. */
    virtual void unused_slot_74();

    /** @brief Default shop receiver hook. */
    virtual void unused_slot_78();

    /** @brief Default shop receiver hook; returns zero. */
    virtual s32 unused_slot_7c();

    /** @brief Default shop receiver hook; returns zero. */
    virtual s32 unused_slot_80();

    /** @brief Default shop receiver hook; returns zero. */
    virtual s32 unused_slot_84();

    s32 resource_slot;
    u8 windows_initialized;
    u8 unk39[3];
    ShopEquipmentPreviewWindow* equipment_window;
    ShopDescriptionWindow* description_window;
    ShopActionWindow* action_window;
    ShopBuyListWindow* buy_window;
    ShopSellListWindow* sell_window;
    ShopFolWindow* fol_window;
    FieldRecordSelection selection;
    ShopTransaction transaction;
    s32 selected_item;
    s32 category;
    s32 shop_id;
    s32 selected_action;
    ItemCreationAllocationRecord* selected_allocation;
    u8 mode;
};

    typedef struct ShopState ShopState;
    typedef struct ShopHelpWindow ShopScrollingWindow;
    typedef struct ShopFolWindow ShopValueDisplay;

    /**
     * @brief Open confirmation for selling all instances of the selected item.
     * @param receiver Window associated with the new choice window.
     * @return Always one.
     */
    s32 shop_open_sell_all_confirmation(void* receiver);

    /**
     * @brief Open purchase confirmation when items are selected.
     * @param receiver Window associated with the new choice window.
     * @return One after opening, or three when the count is zero.
     */
    s32 shop_open_buy_confirmation(void* receiver);

    /**
     * @brief Open confirmation for selling the selected item instance.
     * @param receiver Window associated with the new choice window.
     * @return Always one.
     */
    s32 shop_open_sell_confirmation(void* receiver);

    /**
     * @brief Set the text key and reset its scrolling timer.
     * @param object Scrolling text window.
     * @param key Shop text key before the resource key offset.
     */
    void shop_set_help_text(ShopScrollingWindow* object, s32 key);

    /**
     * @brief Refresh the current text and advance its horizontal scrolling.
     * @param object Scrolling text window.
     */
    void shop_update_help_text(ShopScrollingWindow* object);

    /**
     * @brief Cancel the shop action window when its control byte is clear.
     * @param receiver Window callback receiver.
     * @return Zero while the control byte is set, otherwise two.
     */
    s32 shop_cancel_action(void* receiver);

    /**
     * @brief Enter buy or sell mode for the selected action.
     * @param receiver Window containing the choice control.
     * @return Zero while the control byte is set, otherwise one.
     */
    s32 shop_select_action(void* receiver);

    /**
     * @brief Return the current window to its associated state when its control byte is clear.
     * @param receiver Window callback receiver.
     * @return Zero while the control byte is set, otherwise two.
     */
    s32 shop_cancel_sell_all_confirmation(void* receiver);

    /**
     * @brief Return the current window to its associated state when its control byte is clear.
     * @param receiver Window callback receiver.
     * @return Zero while the control byte is set, otherwise two.
     */
    s32 shop_cancel_sell_confirmation(void* receiver);

    /**
     * @brief Return the current window to its associated state when its control byte is clear.
     * @param receiver Window callback receiver.
     * @return Zero while the control byte is set, otherwise two.
     */
    s32 shop_cancel_buy_confirmation(void* receiver);

    /**
     * @brief Close the supplied window and return to the sell list.
     * @param object Supplied window or callback object.
     * @return Always two.
     */
    s32 shop_return_to_sell_list(void* object);

    /**
     * @brief Refresh the checked value and the totals for the current allocation.
     * @param object Numeric display containing the three values.
     */
    void shop_update_fol(ShopValueDisplay* object);

    /**
     * @brief Select the next item category and refresh the sell list.
     * @param object Receiver to refresh.
     * @return Always 1.
     */
    s32 shop_next_sell_category(void* object);

    /**
     * @brief Select the previous item category and refresh the sell list.
     * @param object Receiver to refresh.
     * @return Always 1.
     */
    s32 shop_previous_sell_category(void* object);

    /**
     * @brief Select the next item category and refresh the buy list.
     * @param object Receiver to refresh.
     * @return Always 1.
     */
    s32 shop_next_buy_category(void* object);

    /**
     * @brief Select the previous item category and refresh the buy list.
     * @param object Receiver to refresh.
     * @return Always 1.
     */
    s32 shop_previous_buy_category(void* object);

    /**
     * @brief Toggle the description and base-parameter views.
     * @param object Callback receiver; unused.
     * @return Always 1.
     */
    s32 shop_toggle_sell_parameters(void* object);

    /**
     * @brief Toggle the description and base-parameter views.
     * @param object Callback receiver; unused.
     * @return Always 1.
     */
    s32 shop_toggle_parameters(void* object);

    /**
     * @brief Create and select the shop message window.
     * @return One after attaching the window.
     */
    s32 shop_open_item_details(void);

    /**
     * @brief Return from the sell list to the shop action menu.
     * @param object Callback receiver; unused.
     * @return Always 2.
     */
    s32 shop_cancel_sell(void* object);

    /**
     * @brief Move to the next nonempty item category.
     * @param object Current shop state.
     * @param direction Signed selection step.
     */
    void shop_change_category(ShopState* object, s32 direction);

    /**
     * @brief Change the current shop mode.
     * @param object Current shop state.
     * @param mode New mode, using its low byte.
     */
    void shop_set_mode(ShopState* object, u32 mode);

    /**
     * @brief Rebuild the catalog code list for the current mode and clamp its scroll and cursor.
     * @param object Catalog list window.
     * @param reset Nonzero to move the scroll offset and cursor back to the first row.
     */
    void shop_refresh_sell_list(void* object, u8 reset);

    /**
     * @brief Size the bucket list to the current bucket's entry count and clamp its scroll and cursor.
     * @param object Bucket list window.
     * @param reset Nonzero to move the scroll offset and cursor back to the first row.
     */
    void shop_refresh_buy_list(void* object, u8 reset);

    /**
     * @brief Append a value after the list's sentinel node.
     * @param list List containing an existing sentinel and element count.
     * @param value Object pointer to append.
     */
    void shop_append_choice(FieldCountedList* list, void* value);

    /**
     * @brief Append a value after the list's sentinel node.
     * @param list List containing an existing sentinel and element count.
     * @param value Object pointer to append.
     */
    void shop_append_text(FieldCountedList* list, void* value);

    /**
     * @brief Append a value after the list's sentinel node.
     * @param list List containing an existing sentinel and element count.
     * @param value Object pointer to append.
     */
    void shop_append_frame(FieldCountedList* list, void* value);

    /**
     * @brief Append a value after the list's sentinel node.
     * @param list List containing an existing sentinel and element count.
     * @param value Object pointer to append.
     */
    void shop_append_panel(FieldCountedList* list, void* value);

    /**
     * @brief Clear pending purchases and return to the action window.
     * @param object Callback receiver; unused.
     * @return Always 2.
     */
    s32 shop_cancel_purchase(void* object);

    /**
     * @brief Set the shop identifier and its runtime-dependent price adjustment.
     * @param object Current shop state.
     * @param shop_id Shop identifier.
     */
    void shop_set_id(ShopState* object, u16 shop_id);

    /**
     * @brief Clamp a four-row list's range and selection to the current category's record count.
     * @param object Display containing list parameters and record count.
     */
    void shop_refresh_sale_item_range(ShopSaleItemWindow* object);

#endif
