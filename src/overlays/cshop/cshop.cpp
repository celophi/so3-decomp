#include "include_asm.h"
#include "overlays/cshop/cshop.h"
#include "overlays/lib/character.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/lib/list_indicator_inlines.h"
#include "overlays/lib/marker_widget_inlines.h"
#include "main/resident_data.h"
#include "main/item_category.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/multiline_text.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/item_allocation.h"
#include "main/system.h"
#include "overlays/1067-00/window_model.h"
#include "overlays/1067-00/record_selection.h"
#include "overlays/1067-00/resource_widgets.h"
#include "overlays/1067-00/field_runtime.h"

#define SHOP_ITEM_NAME_WIDTH 323.99997f
#define SHOP_ITEM_NAME_HEIGHT 21.599998f
#define SHOP_ITEM_NAME_SCALE 0.9f

enum ShopMessage
{
    SHOP_MSG_QUANTITY_SEPARATOR = 0x7E7,
    SHOP_MSG_TITLE = 0x2EE0,
    SHOP_MSG_BUY_HELP = 0x2EE1,
    SHOP_MSG_BUY = 0x2EE4,
    SHOP_MSG_SELL = 0x2EE5,
    SHOP_MSG_CURRENT_FOL = 0x2EE7,
    SHOP_MSG_TOTAL_FOL = 0x2EE8,
    SHOP_MSG_REMAINING_FOL = 0x2EE9,
    SHOP_MSG_MULTIPLY = 0x2EEA,
    SHOP_MSG_CONFIRM_PURCHASE = 0x2EEC,
    SHOP_MSG_PURCHASE_PROMPT = 0x2EED,
    SHOP_MSG_CONFIRM_SALE = 0x2EEE,
    SHOP_MSG_SALE_PROMPT = 0x2EEF,
    SHOP_MSG_SELL_ALL_PROMPT = 0x2EF0,
    SHOP_MSG_YES = 0x2EF1,
    SHOP_MSG_NO = 0x2EF2,
    SHOP_MSG_WEAPONS = 0x2EF6,
    SHOP_MSG_EQUIPPED = 0x2EFE,
    SHOP_MSG_STAT_INCREASE = 0x2EFF,
    SHOP_MSG_STAT_DECREASE = 0x2F00,
    SHOP_MSG_STAT_UNCHANGED = 0x2F01,
    SHOP_MSG_ATK = 0x2F02,
    SHOP_MSG_HIT = 0x2F03,
    SHOP_MSG_DEF = 0x2F04,
    SHOP_MSG_AGL = 0x2F05,
    SHOP_MSG_INT = 0x2F06,
    SHOP_MSG_PARAMETER_SEPARATOR = 0x2F07,
    SHOP_MSG_DESCRIPTION_HELP = 0x2F08,
    SHOP_MSG_SELL_ALL_HELP = 0x2F0A,
    SHOP_MSG_SELL_BACK_HELP = 0x2F0B,
    SHOP_MSG_BACK_HELP = 0x2F0C,
    SHOP_MSG_FACTOR = 0x2F0D,
    SHOP_MSG_SWITCH_HELP = 0x2F0E,
    SHOP_MSG_BASE_PARAMETERS = 0x2F0F,
    SHOP_MSG_SHOP_NAMES = 0x12924,
    SHOP_MSG_LIST_DESCRIPTIONS = 0x1294E,
    SHOP_MSG_ITEM_NAMES = 50000,
    SHOP_MSG_DETAIL_DESCRIPTIONS = 55000,
    SHOP_MSG_FACTORS = 70000
};

enum ShopMode
{
    SHOP_MODE_ACTION = 1,
    SHOP_MODE_BUY = 2,
    SHOP_MODE_SELL = 3
};

enum ShopDiscountFlag
{
    SHOP_DISCOUNT_10_PERCENT = 2,
    SHOP_DISCOUNT_20_PERCENT = 4,
    SHOP_DISCOUNT_30_PERCENT = 8
};

enum ShopItemFlag
{
    SHOP_ITEM_PLAYER_INVENTED = 0x04
};

/** Item factor identifiers omitted from the shop factor displays. */
enum ShopFactor
{
    SHOP_FACTOR_NONE = 0,
    SHOP_FACTOR_NOTHING = 700
};

/** Selection cursor opacity before the parent display alpha is applied. */
enum ShopCursorOpacity
{
    SHOP_CURSOR_FOCUSED_OPACITY = 128,
    SHOP_CURSOR_UNFOCUSED_OPACITY = 64
};

/** Partial resource header with the total block size, including the header. */
struct ShopAlignedResource
{
    u8 unk00[0x40];
    s32 byte_count;
};

/** Allocation indices linking the instances of one item type. */
struct ShopAllocationLink
{
    s16 previous;
    s16 next;
};

/** Item allocations, their list links and the inventory totals for each item type. */
struct ShopInventoryState
{
    ItemCreationAllocationRecord allocations[3000];
    ShopAllocationLink allocation_links[3000];
    ItemCreationCategoryRecord item_records[750];
};

/** Four packed panel colors copied as one aligned block. */
union ShopPanelColors
{
    unsigned __int128 packed;
    LibWidgetColors4C5590 colors;
} __attribute__((aligned(16)));
extern const ShopPanelColors D_00351FA0;
extern const ShopPanelColors D_00351FB0;
extern const ShopPanelColors D_00351FC0;

typedef struct ShopCallbacks
{
    u8 unk00[0x14];
    ShopState* shop;
} ShopCallbacks;
typedef struct ShopRuntime
{
    ResidentCheckedRecord* saved_record;
    u8 unk04[0xC];
    ShopCallbacks* callbacks;
    u8 unk14[0x8];
    void* field_camera;
    FieldBufferSlots* resource_buffers;
} ShopRuntime;
// Resident runtime interface, scoped to this overlay.
extern ShopRuntime* g_menu_runtime;
extern ResidentReleaseQueues* g_resident_release_queues;
extern float g_frame_seconds;
extern ShopInventoryState* g_game_state;

// This Field overlay interface has no recovered declaration in its owning header.

/**
 * @brief Return the saved runtime section containing the shop flags.
 * @return Runtime flag section selected by directory key 4.
 */
static inline FieldRuntimeValues* shop_runtime_flags()
{
    return reinterpret_cast<FieldRuntimeValues*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 4));
}

/**
 * @brief Read a masked runtime flag as a byte-valued truth value.
 * @param mask Flag bits to test.
 * @return One when any requested bit is set, zero otherwise.
 */
static inline u8 shop_runtime_flag(u8 mask)
{
    return (shop_runtime_flags()->flags[0x7D] & mask) != 0;
}

/**
 * @brief Clear selected bits in the runtime flag byte.
 * @param mask Flag bits to clear.
 */
static inline void clear_shop_runtime_flag(u32 mask)
{
    FieldRuntimeValues* values = shop_runtime_flags();
    values->flags[0x7D] = values->flags[0x7D] & ~mask;
}

/**
 * @brief Find the inventory item record for a one-based item code.
 * @param inventory Resident item inventory.
 * @param item_code One-based item code.
 * @return Selected record, or null when the code is out of range.
 */
static inline ItemCreationCategoryRecord* shop_item_record(ShopInventoryState* inventory, u16 item_code)
{
    u8 valid = item_code > 0 && item_code < 751;

    if (valid)
    {
        return &inventory->item_records[item_code - 1];
    }

    return 0;
}

/**
 * @brief Set the numeric widget value and mark it for redraw.
 * @param object Numeric widget.
 * @param number Value to display.
 */
static inline void set_shop_number(LibNumberWidget* object, s32 number)
{
    object->numeric_value = number;
    object->needs_redraw = 1;
}

// These Field list interfaces have no declarations in their owning header.

ShopSellAllConfirmWindow::~ShopSellAllConfirmWindow()
{
}

/**
 * @brief Lock or unlock the window's input.
 * @param value Nonzero to lock.
 */
void FieldMenuWindow::set_input_locked(u8 value)
{
    input_locked = value;
}

/**
 * @brief Return whether the window's input is locked.
 * @return Nonzero while locked (a menu switch is pending).
 */
u8 FieldMenuWindow::is_input_locked()
{
    return input_locked;
}

/**
 * @brief Store the menu to switch to.
 * @param value FieldMenuId, or zero for none.
 */
void FieldMenuWindow::set_next_menu(u8 value)
{
    next_menu = value;
}

/**
 * @brief Return the menu the window asks to switch to.
 * @return FieldMenuId, or zero for none.
 */
u8 FieldMenuWindow::get_next_menu()
{
    return next_menu;
}

/**
 * @brief Store the argument for the next menu.
 * @param value Menu argument.
 */
void FieldMenuWindow::set_menu_argument(u16 value)
{
    menu_argument = value;
}

/**
 * @brief Return the argument for the next menu.
 * @return Menu argument, or a FieldMenuArgument value.
 */
u16 FieldMenuWindow::get_menu_argument()
{
    return menu_argument;
}

/**
 * @brief Store the next window.
 * @param window Next window.
 */
void FieldMenuWindow::set_next_window(void* window)
{
    next_window = window;
}

/**
 * @brief Return the next window.
 * @return Next window, or null.
 */
void* FieldMenuWindow::get_next_window()
{
    return next_window;
}

/**
 * @brief Store the resource slot the window's widgets are created from.
 * @param value Resource slot.
 */
void FieldMenuWindow::set_resource_slot(u32 value)
{
    resource_slot = value;
}

/**
 * @brief Return the resource slot the window's widgets are created from.
 * @return Resource slot.
 */
u32 FieldMenuWindow::get_resource_slot()
{
    return resource_slot;
}

/**
 * @brief Return the window's container.
 * @return Container holding the window's widgets.
 */
LibContainer* FieldMenuWindow::get_container()
{
    return window_container;
}

/** @brief Run the window's per-frame work; the base window does nothing. */
void FieldMenuWindow::update()
{
}

/**
 * @brief Show a help line; the base window does nothing.
 * @param text_key Message key or relative index.
 */
void FieldMenuWindow::show_help(s32 text_key)
{
}

/** @brief React to a child window handing the input back; the base window does nothing. */
void FieldMenuWindow::on_focus_returned()
{
}

/** @brief Handle up on the pad, repeating while held; the base window ignores it. */
void FieldMenuWindow::on_up_repeat()
{
}

/** @brief Handle down on the pad, repeating while held; the base window ignores it. */
void FieldMenuWindow::on_down_repeat()
{
}

/** @brief Handle the configured confirm button while it is held; the base window ignores it. */
void FieldMenuWindow::on_confirm_held()
{
}

/** @brief Handle the configured cancel button while it is held; the base window ignores it. */
void FieldMenuWindow::on_cancel_held()
{
}

/** @brief Handle the button bound to triangle by default while it is held; the base window ignores it. */
void FieldMenuWindow::on_triangle_held()
{
}

/** @brief Handle the button bound to square by default while it is held; the base window ignores it. */
void FieldMenuWindow::on_square_held()
{
}

/** @brief Handle the button bound to L1 by default while it is held; the base window ignores it. */
void FieldMenuWindow::on_l1_held()
{
}

/** @brief Handle the button bound to R1 by default while it is held; the base window ignores it. */
void FieldMenuWindow::on_r1_held()
{
}

/** @brief Handle the button bound to L2 by default while it is held; the base window ignores it. */
void FieldMenuWindow::on_l2_held()
{
}

/** @brief Handle the button bound to R2 by default while it is held; the base window ignores it. */
void FieldMenuWindow::on_r2_held()
{
}

/** @brief Handle Start while it is held; the base window ignores it. */
void FieldMenuWindow::on_start_held()
{
}

/** @brief Handle Select while it is held; the base window ignores it. */
void FieldMenuWindow::on_select_held()
{
}

/** @brief Handle a single up press when the window takes direction presses; the base window ignores it. */
void FieldMenuWindow::on_up()
{
}

/** @brief Handle a single down press when the window takes direction presses; the base window ignores it. */
void FieldMenuWindow::on_down()
{
}

/** @brief Handle a single left press when the window takes direction presses; the base window ignores it. */
void FieldMenuWindow::on_left()
{
}

/** @brief Handle a single right press when the window takes direction presses; the base window ignores it. */
void FieldMenuWindow::on_right()
{
}

/**
 * @brief Handle a press of the button bound to triangle by default.
 * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
 * returns zero.
 */
u8 FieldMenuWindow::on_triangle()
{
    return 0;
}

/**
 * @brief Handle a press of the button bound to square by default.
 * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
 * returns zero.
 */
u8 FieldMenuWindow::on_square()
{
    return 0;
}

/**
 * @brief Handle a press of the button bound to L1 by default.
 * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
 * returns zero.
 */
s32 FieldMenuWindow::on_l1()
{
    return 0;
}

/**
 * @brief Handle a press of the button bound to R1 by default.
 * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
 * returns zero.
 */
s32 FieldMenuWindow::on_r1()
{
    return 0;
}

/**
 * @brief Handle a press of the button bound to L2 by default.
 * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
 * returns zero.
 */
s32 FieldMenuWindow::on_l2()
{
    return 0;
}

/**
 * @brief Handle a press of the button bound to R2 by default.
 * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
 * returns zero.
 */
s32 FieldMenuWindow::on_r2()
{
    return 0;
}

/**
 * @brief Handle the button bound to L1 by default, repeating while held.
 * @return A sound result as for a press, or zero to keep checking the other buttons; the base window returns
 * zero.
 */
s32 FieldMenuWindow::on_l1_repeat()
{
    return 0;
}

/**
 * @brief Handle the button bound to R1 by default, repeating while held.
 * @return A sound result as for a press, or zero to keep checking the other buttons; the base window returns
 * zero.
 */
s32 FieldMenuWindow::on_r1_repeat()
{
    return 0;
}

/**
 * @brief Handle the button bound to L2 by default, repeating while held.
 * @return A sound result as for a press, or zero to keep checking the other buttons; the base window returns
 * zero.
 */
s32 FieldMenuWindow::on_l2_repeat()
{
    return 0;
}

/**
 * @brief Handle the button bound to R2 by default, repeating while held.
 * @return A sound result as for a press, or zero to keep checking the other buttons; the base window returns
 * zero.
 */
s32 FieldMenuWindow::on_r2_repeat()
{
    return 0;
}

/** @brief Handle a press of Start; the base window ignores it. */
void FieldMenuWindow::on_start()
{
}

/** @brief Handle a press of Select; the base window ignores it. */
void FieldMenuWindow::on_select()
{
}

/**
 * @brief Report whether single direction presses go to the on_up to on_right handlers.
 * @return Nonzero when they do.
 */
u8 FieldMenuWindow::uses_direction_presses()
{
    return direction_presses;
}

/**
 * @brief Choose whether single direction presses go to the on_up to on_right handlers.
 * @param value Nonzero to send them there.
 */
void FieldMenuWindow::set_direction_presses(u8 value)
{
    direction_presses = value;
}

/** @brief Unused hook; no window overrides or calls it. */
void FieldMenuWindow::reserved_slot()
{
}

void ShopSellAllConfirmWindow::on_right_repeat()
{
    if (is_input_locked())
    {
        return;
    }

    if (choice->process_direction(2) == 1)
    {
        return;
    }

    if (choice->selected != 0)
    {
        yes_label->set_tint(0x808080);
        no_label->set_tint(0x288080);
    }
    else
    {
        yes_label->set_tint(0x288080);
        no_label->set_tint(0x808080);
    }
}

void ShopSellAllConfirmWindow::on_left_repeat()
{
    if (is_input_locked())
    {
        return;
    }

    if (choice->process_direction(3) == 1)
    {
        return;
    }

    if (choice->selected != 0)
    {
        yes_label->set_tint(0x808080);
        no_label->set_tint(0x288080);
    }
    else
    {
        yes_label->set_tint(0x288080);
        no_label->set_tint(0x808080);
    }
}

/**
 * @brief Remove the confirmation window and restore its parent.
 * @param receiver Confirmation window.
 * @return Zero while input is locked, or two after returning to the parent.
 */
s32 shop_cancel_sell_all_confirmation(void* receiver)
{
    FieldMenuWindow* confirmation_window = static_cast<FieldMenuWindow*>(receiver);

    if (confirmation_window->is_input_locked())
    {
        return 0;
    }

    ShopState* state = g_menu_runtime->callbacks->shop;
    state->remove_child(confirmation_window);
    state->set_focus_window(confirmation_window->get_parent_window());
    return 2;
}

void ShopState::set_focus_window(void* value)
{
    focus = value;
}

/**
 * @brief Sell all unequipped instances of the selected item and return to the list.
 * @return Zero while locked, the alternate action result, or one after applying the choice.
 */
u8 ShopSellAllConfirmWindow::on_confirm()
{
    ItemCreationAllocationRecord* unequipped_allocations[100];

    if (is_input_locked())
    {
        return 0;
    }

    if (choice != 0 && choice->selected != 0)
    {
        return on_cancel();
    }

    ShopState* state = g_menu_runtime->callbacks->shop;
    ShopTransaction* transaction = &state->transaction;
    s32 allocation_count = lib_collect_unequipped_allocations(g_game_state, unequipped_allocations, state->selected_item);

    for (s32 i = 0; i < allocation_count; i++)
    {
        shop_sell_item(transaction, lib_allocation_get_identifier(unequipped_allocations[i]));
    }

    resident_sound_play(g_sound, 6, 0, 0, 127, 64, 0);
    shop_refresh_sale_item_range(static_cast<ShopSaleItemWindow*>(get_parent_window()));
    state->remove_child(this);
    state->remove_child(get_parent_window());
    shop_set_mode(state, SHOP_MODE_SELL);
    state->selected_allocation = 0;
    return 1;
}

/**
 * @brief Create the paired-choice window and its displays.
 * @param associated Full resource source word.
 * @return One after creating the displays.
 */
s32 ShopSellAllConfirmWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 120.0f, 170.0f, 14);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 370.0f, 176.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    shop_append_panel(&panels, panel);
    panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 370.0f, 48.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    ShopPanelColors colors = D_00351FC0;
    lib_panel_set_colors(panel, &colors.colors);
    shop_append_panel(&panels, panel);
    LibTextWidget* text = new (0) LibTextWidget;
    text->init_resource_rectangle(0.0f, 12.0f, 370.0f, 24.0f, static_cast<s32>(associated), SHOP_MSG_CONFIRM_SALE, 0);
    text->set_horizontal_align(1);
    lib_container_attach_widget(window_container, text);
    text = new (0) LibTextWidget;
    text->init_resource_rectangle(0.0f, 64.0f, 370.0f, 48.0f, static_cast<s32>(associated), SHOP_MSG_SELL_ALL_PROMPT, 0);
    text->set_horizontal_align(1);
    lib_container_attach_widget(window_container, text);
    yes_label = new (0) LibTextWidget;
    no_label = new (0) LibTextWidget;
    yes_label->init_resource_rectangle(115.0f, 132.0f, 0.0f, 0.0f, static_cast<s32>(associated), SHOP_MSG_YES, 0);
    lib_container_attach_widget(window_container, yes_label);
    no_label->init_resource_rectangle(210.0f, 132.0f, 0.0f, 0.0f, static_cast<s32>(associated), SHOP_MSG_NO, 0);
    lib_container_attach_widget(window_container, no_label);
    choice = new (0) FieldGridSelector;
    choice->set_grid_dimensions(2, 1);
    choice->set_grid_spacing(93.0f, 0.0f);
    choice->layout = 0;
    choice->position_grid(1, 222.0f, 302.0f);
    shop_append_choice(&grids, choice);

    if (choice->selected != 0)
    {
        yes_label->set_tint(0x808080);
        no_label->set_tint(0x288080);
    }
    else
    {
        yes_label->set_tint(0x288080);
        no_label->set_tint(0x808080);
    }

    return 1;
}

void ShopSellConfirmWindow::on_right_repeat()
{
    if (is_input_locked())
    {
        return;
    }

    if (choice->process_direction(2) == 1)
    {
        return;
    }

    if (choice->selected != 0)
    {
        yes_label->set_tint(0x808080);
        no_label->set_tint(0x288080);
    }
    else
    {
        yes_label->set_tint(0x288080);
        no_label->set_tint(0x808080);
    }
}

void ShopSellConfirmWindow::on_left_repeat()
{
    if (is_input_locked())
    {
        return;
    }

    if (choice->process_direction(3) == 1)
    {
        return;
    }

    if (choice->selected != 0)
    {
        yes_label->set_tint(0x808080);
        no_label->set_tint(0x288080);
    }
    else
    {
        yes_label->set_tint(0x288080);
        no_label->set_tint(0x808080);
    }
}

/**
 * @brief Remove the confirmation window and restore its parent.
 * @param receiver Confirmation window.
 * @return Zero while input is locked, or two after returning to the parent.
 */
s32 shop_cancel_sell_confirmation(void* receiver)
{
    FieldMenuWindow* confirmation_window = static_cast<FieldMenuWindow*>(receiver);

    if (confirmation_window->is_input_locked())
    {
        return 0;
    }

    ShopState* state = g_menu_runtime->callbacks->shop;
    state->remove_child(confirmation_window);
    state->set_focus_window(confirmation_window->get_parent_window());
    return 2;
}

/**
 * @brief Apply the selected record and update the remaining choices.
 * @return Zero while locked, the alternate action result, or one after applying the choice.
 */
u8 ShopSellConfirmWindow::on_confirm()
{
    ItemCreationAllocationRecord* records[100];

    if (is_input_locked())
    {
        return 0;
    }

    if (choice != 0 && choice->selected != 0)
    {
        return on_cancel();
    }

    ShopState* state = g_menu_runtime->callbacks->shop;
    shop_sell_item(&state->transaction, lib_allocation_get_identifier(state->selected_allocation));
    resident_sound_play(g_sound, 6, 0, 0, 127, 64, 0);
    shop_refresh_sale_item_range(static_cast<ShopSaleItemWindow*>(get_parent_window()));
    state->remove_child(this);
    state->selected_allocation = 0;

    if (lib_collect_unequipped_allocations(g_game_state, records, state->selected_item) == 0)
    {
        state->remove_child(get_parent_window());
        shop_set_mode(state, SHOP_MODE_SELL);
    }
    else
    {
        state->set_focus_window(get_parent_window());
    }

    return 1;
}

/**
 * @brief Create the two-option choice window and its displays.
 * @param associated Full resource source word.
 * @return One after creating the displays.
 */
s32 ShopSellConfirmWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 140.0f, 170.0f, 14);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 320.0f, 176.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    shop_append_panel(&panels, panel);
    panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 320.0f, 48.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    ShopPanelColors colors = D_00351FB0;
    lib_panel_set_colors(panel, &colors.colors);
    shop_append_panel(&panels, panel);
    LibTextWidget* text = new (0) LibTextWidget;
    lib_text_init_resource_rectangle(text, static_cast<s32>(associated), SHOP_MSG_CONFIRM_SALE, 0, 0.0f, 12.0f, 320.0f, 24.0f);
    text->set_horizontal_align(1);
    lib_container_attach_widget(window_container, text);
    text = new (0) LibTextWidget;
    lib_text_init_resource_rectangle(text, static_cast<s32>(associated), SHOP_MSG_SALE_PROMPT, 0, 0.0f, 64.0f, 320.0f, 48.0f);
    text->set_horizontal_align(1);
    lib_container_attach_widget(window_container, text);
    yes_label = new (0) LibTextWidget;
    no_label = new (0) LibTextWidget;
    lib_text_init_resource_rectangle(yes_label, static_cast<s32>(associated), SHOP_MSG_YES, 0, 82.0f, 132.0f, 0.0f, 0.0f);
    lib_container_attach_widget(window_container, yes_label);
    lib_text_init_resource_rectangle(no_label, static_cast<s32>(associated), SHOP_MSG_NO, 0, 172.0f, 132.0f, 0.0f, 0.0f);
    lib_container_attach_widget(window_container, no_label);
    choice = new (0) FieldGridSelector;
    choice->set_grid_dimensions(2, 1);
    choice->set_grid_spacing(90.0f, 0.0f);
    choice->layout = 0;
    choice->position_grid(1, 212.0f, 302.0f);
    shop_append_choice(&grids, choice);

    if (choice->selected != 0)
    {
        yes_label->set_tint(0x808080);
        no_label->set_tint(0x288080);
    }
    else
    {
        yes_label->set_tint(0x288080);
        no_label->set_tint(0x808080);
    }

    return 1;
}

void ShopBuyConfirmWindow::update()
{
    ShopState* state = g_menu_runtime->callbacks->shop;
    set_grid_visible(choice, state->get_focus_window() == this);
    g_menu_runtime->callbacks->shop->get_focus_window();
}

void* ShopState::get_focus_window()
{
    return focus;
}

void ShopBuyConfirmWindow::on_right_repeat()
{
    if (is_input_locked())
    {
        return;
    }

    if (choice->process_direction(2) == 1)
    {
        return;
    }

    if (choice->selected != 0)
    {
        yes_label->set_tint(0x808080);
        no_label->set_tint(0x288080);
    }
    else
    {
        yes_label->set_tint(0x288080);
        no_label->set_tint(0x808080);
    }
}

void ShopBuyConfirmWindow::on_left_repeat()
{
    if (is_input_locked())
    {
        return;
    }

    if (choice->process_direction(3) == 1)
    {
        return;
    }

    if (choice->selected != 0)
    {
        yes_label->set_tint(0x808080);
        no_label->set_tint(0x288080);
    }
    else
    {
        yes_label->set_tint(0x288080);
        no_label->set_tint(0x808080);
    }
}

/**
 * @brief Remove the confirmation window and restore its parent.
 * @param receiver Confirmation window.
 * @return Zero while input is locked, or two after returning to the parent.
 */
s32 shop_cancel_buy_confirmation(void* receiver)
{
    FieldMenuWindow* confirmation_window = static_cast<FieldMenuWindow*>(receiver);

    if (confirmation_window->is_input_locked())
    {
        return 0;
    }

    ShopState* state = g_menu_runtime->callbacks->shop;
    state->remove_child(confirmation_window);
    state->set_focus_window(confirmation_window->get_parent_window());
    return 2;
}

/**
 * @brief Complete the purchase and refresh the buy list.
 * @return Zero while locked, the alternate action result, or one after applying the choice.
 */
u8 ShopBuyConfirmWindow::on_confirm()
{
    if (is_input_locked())
    {
        return 0;
    }

    if (choice != 0 && choice->selected != 0)
    {
        return on_cancel();
    }

    ShopState* state = g_menu_runtime->callbacks->shop;
    shop_complete_purchase(&state->transaction);
    resident_sound_play(g_sound, 6, 0, 0, 127, 64, 0);
    state->remove_child(this);
    void* window = get_parent_window();
    shop_refresh_buy_list(window, 0);
    state->set_focus_window(window);
    return 1;
}

/**
 * @brief Create the focus-sensitive choice window and its displays.
 * @param associated Full resource source word.
 * @return One after creating the displays.
 */
s32 ShopBuyConfirmWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 160.0f, 170.0f, 14);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 320.0f, 176.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    shop_append_panel(&panels, panel);
    panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 320.0f, 48.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    ShopPanelColors colors = D_00351FA0;
    lib_panel_set_colors(panel, &colors.colors);
    shop_append_panel(&panels, panel);
    LibTextWidget* text = new (0) LibTextWidget;
    lib_text_init_resource_rectangle(text, static_cast<s32>(associated), SHOP_MSG_CONFIRM_PURCHASE, 0, 0.0f, 12.0f, 320.0f, 24.0f);
    text->set_horizontal_align(1);
    lib_container_attach_widget(window_container, text);
    text = new (0) LibTextWidget;
    lib_text_init_resource_rectangle(text, static_cast<s32>(associated), SHOP_MSG_PURCHASE_PROMPT, 0, 0.0f, 64.0f, 320.0f, 48.0f);
    text->set_horizontal_align(1);
    lib_container_attach_widget(window_container, text);
    yes_label = new (0) LibTextWidget;
    no_label = new (0) LibTextWidget;
    lib_text_init_resource_rectangle(yes_label, static_cast<s32>(associated), SHOP_MSG_YES, 0, 82.0f, 132.0f, 0.0f, 0.0f);
    lib_container_attach_widget(window_container, yes_label);
    lib_text_init_resource_rectangle(no_label, static_cast<s32>(associated), SHOP_MSG_NO, 0, 172.0f, 132.0f, 0.0f, 0.0f);
    lib_container_attach_widget(window_container, no_label);
    choice = new (0) FieldGridSelector;
    choice->set_grid_dimensions(2, 1);
    choice->set_grid_spacing(80.0f, 0.0f);
    choice->layout = 0;
    choice->position_grid(0, 232.0f, 302.0f);
    choice->draws_enabled = 0;
    shop_append_choice(&grids, choice);

    if (choice->selected != 0)
    {
        yes_label->set_tint(0x808080);
        no_label->set_tint(0x288080);
    }
    else
    {
        yes_label->set_tint(0x288080);
        no_label->set_tint(0x808080);
    }

    return 1;
}

/**
 * @brief Update the first four display pairs and the optional list controls.
 * @param value Value stored in the display flags using its low byte.
 * @param selected Value tested for zero and stored in the optional control flags.
 */
void ShopSaleItemWindow::set_list_visible(u32 value, u32 selected)
{
    item_names[0]->visible = value;
    sale_prices[0]->visible = value;
    item_names[1]->visible = value;
    sale_prices[1]->visible = value;
    item_names[2]->visible = value;
    sale_prices[2]->visible = value;
    item_names[3]->visible = value;
    sale_prices[3]->visible = value;

    if (panel != 0)
    {
        panel->visible = 1;
    }

    if (FieldMenuListNavigator::list_cursor != 0)
    {
        FieldMenuListNavigator::list_cursor->visible = selected;

        if (selected != 0)
        {
            LibMovingWidget* selection_cursor = static_cast<LibMovingWidget*>(FieldMenuListNavigator::list_cursor);
            selection_cursor->LibMovementState::alpha = SHOP_CURSOR_FOCUSED_OPACITY;
            selection_cursor->needs_redraw = 1;
        }
        else
        {
            LibMovingWidget* selection_cursor = static_cast<LibMovingWidget*>(FieldMenuListNavigator::list_cursor);
            selection_cursor->LibMovementState::alpha = SHOP_CURSOR_UNFOCUSED_OPACITY;
            selection_cursor->needs_redraw = 1;
        }
    }

    if (FieldMenuListNavigator::scroll_indicator != 0)
    {
        FieldMenuListNavigator::scroll_indicator->visible = selected;
    }
}

/**
 * @brief Remove the sale-item window and return to the sell list.
 * @param object Sale-item window.
 * @return Always two.
 */
s32 shop_return_to_sell_list(void* object)
{
    ShopState* state = g_menu_runtime->callbacks->shop;
    state->remove_child(object);
    shop_set_mode(state, SHOP_MODE_SELL);
    return 2;
}

/**
 * @brief Open the sell-all confirmation when an item allocation is selected.
 * @param receiver Parent window to restore after confirmation.
 * @return Always one, including when no item allocation is selected.
 */
s32 shop_open_sell_all_confirmation(void* receiver)
{
    ShopState* state = g_menu_runtime->callbacks->shop;

    if (state->selected_allocation != 0)
    {
        ShopSellAllConfirmWindow* confirmation_window = new (0) ShopSellAllConfirmWindow;
        confirmation_window->create_widgets(state->get_resource_slot());
        confirmation_window->set_parent_window(receiver);
        state->add_child(confirmation_window);
        state->set_focus_window(confirmation_window);
    }

    return 1;
}

u32 ShopState::get_resource_slot()
{
    return resource_slot;
}

/**
 * @brief Open the sale confirmation when an item allocation is selected.
 * @param receiver Parent window to restore after confirmation.
 * @return Always one, including when no item allocation is selected.
 */
s32 shop_open_sell_confirmation(void* receiver)
{
    ShopState* state = g_menu_runtime->callbacks->shop;

    if (state->selected_allocation != 0)
    {
        ShopSellConfirmWindow* confirmation_window = new (0) ShopSellConfirmWindow;
        confirmation_window->create_widgets(state->get_resource_slot());
        confirmation_window->set_parent_window(receiver);
        state->add_child(confirmation_window);
        state->set_focus_window(confirmation_window);
    }

    return 1;
}

/**
 * @brief Set cursor opacity for focus and show the selected unequipped instance's factors.
 */
void ShopSaleItemWindow::update()
{
    ItemCreationAllocationRecord* unequipped_allocations[100];

    if (g_menu_runtime->callbacks->shop->get_focus_window() == this)
    {
        LibMovingWidget* selection_cursor = static_cast<LibMovingWidget*>(FieldMenuListNavigator::list_cursor);
        selection_cursor->LibMovementState::alpha = SHOP_CURSOR_FOCUSED_OPACITY;
        selection_cursor->needs_redraw = 1;
    }
    else
    {
        LibMovingWidget* selection_cursor = static_cast<LibMovingWidget*>(FieldMenuListNavigator::list_cursor);
        selection_cursor->LibMovementState::alpha = SHOP_CURSOR_UNFOCUSED_OPACITY;
        selection_cursor->needs_redraw = 1;
        return;
    }

    FieldMenuListWindow::update();
    ShopState* state = g_menu_runtime->callbacks->shop;
    s32 allocation_count = lib_collect_unequipped_allocations(g_game_state, unequipped_allocations, state->selected_item);
    s32 selected_allocation_index = FieldMenuListNavigator::selected_index;

    if (allocation_count != 0 && selected_allocation_index >= 0)
    {
        s32 factor_count = 0;

        for (s32 i = 0; i < 8; i++)
        {
            u16 factor_id = lib_allocation_factor(unequipped_allocations[selected_allocation_index], i);

            if (factor_id != SHOP_FACTOR_NONE && factor_id != SHOP_FACTOR_NOTHING)
            {
                LibDetailCodeWidget* factor_display = factors[factor_count];
                factor_display->unkfc = factor_id;
                factor_display->needs_redraw = 1;
                factors[factor_count]->visible = 1;
                factor_count++;
            }
        }

        for (; factor_count < 8; factor_count++)
        {
            factors[factor_count]->visible = 0;
        }

        state->selected_allocation = unequipped_allocations[selected_allocation_index];
        LibItemCodeWidget* item_name = item_names[FieldMenuListNavigator::cursor_cell];
        set_selection_marker(item_name, item_name->tint);
    }
    else
    {
        state->selected_allocation = 0;
        set_selection_marker(0, 0x808080);
    }
}

/**
 * @brief Position five item and sale-price rows and request their refresh.
 * @param scroll_offset Vertical offset added to the first row's position.
 */
void ShopSaleItemWindow::set_scroll_position(float scroll_offset)
{
    s32 row = 0;
    float row_y = scroll_offset + 16.0f;

    do
    {
        LibWidget* item_name = this->item_names[row];
        item_name->rect.y = row_y;
        item_name->needs_redraw = 1;
        LibWidget* sale_price_display = this->sale_prices[row];
        sale_price_display->rect.y = row_y;
        sale_price_display->needs_redraw = 1;
        row_y += 28.0f;
        row++;
    } while (row < 5);
}

/**
 * @brief Populate five item name and price rows from the selected item's unequipped allocations.
 * @param offset First allocation to display.
 */
void ShopSaleItemWindow::refresh_rows(s32 offset)
{
    ItemCreationAllocationRecord* unequipped_allocations[100];
    ShopState* state = g_menu_runtime->callbacks->shop;
    ShopTransaction* transaction = &state->transaction;
    s32 item_code = state->selected_item;

    for (s32 i = 99; i >= 0; i--)
    {
        unequipped_allocations[i] = 0;
    }

    this->FieldMenuListNavigator::list_entry_count = lib_collect_unequipped_allocations(g_game_state, unequipped_allocations, item_code);

    for (s32 i = 0; i < 5; i++)
    {
        if (unequipped_allocations[offset + i] == 0)
        {
            this->item_names[i]->enabled = 0;
            this->sale_prices[i]->enabled = 0;
        }
        else
        {
            u16 item_identifier = item_code;
            u8 modification_number = unequipped_allocations[offset + i]->modification_number;
            LibItemCodeWidget* item_name = this->item_names[i];
            item_name->unkfc = item_identifier;
            item_name->unkfe = modification_number;
            item_name->needs_redraw = 1;
            set_shop_number(this->sale_prices[i], shop_get_sale_price(transaction, lib_allocation_get_identifier(unequipped_allocations[offset + i])));
            this->item_names[i]->enabled = 1;
            this->sale_prices[i]->enabled = 1;
        }
    }
}

/**
 * @brief Clamp sale-list scrolling and selection to the unequipped allocations.
 * @param object Sale list window.
 */
void shop_refresh_sale_item_range(ShopSaleItemWindow* object)
{
    ItemCreationAllocationRecord* unequipped_allocations[100];
    object->FieldMenuListNavigator::list_entry_count = 0;
    ShopState* state = g_menu_runtime->callbacks->shop;
    object->FieldMenuListNavigator::list_entry_count = lib_collect_unequipped_allocations(g_game_state, unequipped_allocations, state->selected_item);
    s32 allocation_count = object->FieldMenuListNavigator::list_entry_count;
    s32 visible_rows = allocation_count;

    if (visible_rows >= 4)
    {
        visible_rows = 4;
    }

    s32 first_allocation = object->FieldMenuListNavigator::top_row;

    if (allocation_count < first_allocation + 4)
    {
        first_allocation = allocation_count - 4;
    }

    if (first_allocation < 0)
    {
        first_allocation = 0;
    }

    s32 selected_row = object->FieldMenuListNavigator::cursor_cell;

    if (selected_row >= visible_rows)
    {
        selected_row = visible_rows - 1;
    }

    if (selected_row < 0)
    {
        selected_row = 0;
    }

    configure_list_layout(&static_cast<FieldMenuListNavigator&>(*object), 1, visible_rows, 378, 28);
    object->FieldMenuListNavigator::configure_selection(object->FieldMenuListNavigator::list_entry_count, first_allocation, selected_row);
}

/**
 * @brief Enable shrinking the item name to fit its display rectangle.
 * @param object Item name display.
 * @param enabled Nonzero to shrink oversized text along either axis.
 */
static inline void set_shop_item_name_auto_fit(LibItemCodeWidget* object, u8 enabled)
{
    object->unkfa = enabled;
    object->needs_redraw = 1;
}

/**
 * @brief Set the item name glyph spacing and request a refresh.
 * @param object Item name display.
 * @param spacing Extra horizontal advance per glyph before display scaling.
 */
static inline void set_shop_item_name_spacing(LibItemCodeWidget* object, float spacing)
{
    object->unk88 = spacing;
    object->needs_redraw = 1;
}

/**
 * @brief Configure the separator's display rectangle.
 * @param object Separator widget.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Display width.
 * @param height Display height.
 * @return One on success, or zero if its storage cannot be initialized.
 */
/**
 * @brief Create the clipped sale item rows and factor displays.
 * @param associated Full resource source word.
 * @return Always one.
 */
s32 ShopSaleItemWindow::create_list_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 36.0f, 88.0f, 15);
    FieldMenuListNavigator::marker_tracks = 1;
    LibScissorWidget* clip_region = new (0) LibScissorWidget;
    LibScissorWidget* reset_clip = new (0) LibScissorWidget;
    panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 1, 0.0f, 0.0f, 568.0f, 340.0f, 88.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, panel);
    lib_scissor_init_rectangle(clip_region, 16.0f, 16.0f, 560.0f, 110.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, clip_region);

    for (s32 row = 0; row < 5; row++)
    {
        item_names[row] = new (0) LibItemCodeWidget;
        lib_item_code_init_rectangle(item_names[row], 30.0f, 16.0f + 28.0f * row, SHOP_ITEM_NAME_WIDTH, SHOP_ITEM_NAME_HEIGHT, 100, 0, 0);
        item_names[row]->set_scale(SHOP_ITEM_NAME_SCALE, SHOP_ITEM_NAME_SCALE);
        set_shop_item_name_auto_fit(item_names[row], 1);
        set_shop_item_name_spacing(item_names[row], -1.0f);
        item_names[row]->visible = 1;
        lib_container_attach_widget(FieldMenuWindow::window_container, item_names[row]);
        sale_prices[row] = new (0) LibNumberWidget;
        sale_prices[row]->init_numeric_resource_rectangle(490.0f, 12.0f + 30.0f * row, 28.0f, 24.0f, 0, 0, 1);
        lib_container_attach_widget(FieldMenuWindow::window_container, sale_prices[row]);
    }

    lib_scissor_init_reset(reset_clip, 1);
    lib_container_attach_widget(FieldMenuWindow::window_container, reset_clip);
    factor_separator = new (0) LibMarker;
    lib_marker_init_rectangle(factor_separator, 24.0f, 135.0f, 520.0f, 4.0f);
    LibMarker* separator = factor_separator;
    separator->fill_color = 0xDC6464;
    separator->needs_redraw = 1;
    lib_container_attach_widget(FieldMenuWindow::window_container, factor_separator);
    FieldRuntime* runtime = g_field_runtime;
    runtime->text_banks[1].resource_slot = static_cast<s32>(associated);
    runtime->text_banks[1].base_key = SHOP_MSG_FACTORS + 1;

    for (s32 factor_index = 0; factor_index < 8; factor_index++)
    {
        factors[factor_index] = new (0) LibDetailCodeWidget;
        lib_detail_code_init_rectangle(factors[factor_index], 0, 1, 0, 24.0f, 148 + 22 * factor_index, 0.0f, 0.0f);
        LibDetailCodeWidget* factor_display = factors[factor_index];
        factor_display->draw_scale = 0.8f;
        factor_display->draw_scale_y = 0.8f;
        factor_display->needs_redraw = 1;
        factors[factor_index]->visible = 0;
        lib_container_attach_widget(FieldMenuWindow::window_container, factors[factor_index]);
    }

    LibTextWidget* sell_all_help = new (0) LibTextWidget;
    sell_all_help->init_resource_rectangle(435.0f, 270.0f, 0.0f, 0.0f, static_cast<s32>(associated), SHOP_MSG_SELL_ALL_HELP, 0);
    lib_container_attach_widget(FieldMenuWindow::window_container, sell_all_help);
    LibTextWidget* back_help = new (0) LibTextWidget;
    back_help->init_resource_rectangle(415.0f, 300.0f, 0.0f, 0.0f, static_cast<s32>(associated), SHOP_MSG_SELL_BACK_HELP, 0);
    lib_container_attach_widget(FieldMenuWindow::window_container, back_help);
    FieldMenuListNavigator::cursor_origin_x = 28.0f;
    FieldMenuListNavigator::cursor_origin_y = 28.0f;
    LibMovingWidget* selection_cursor = new (0) LibMovingWidget;
    FieldMenuListNavigator::list_cursor = selection_cursor;
    lib_moving_widget_init_position(static_cast<LibMovingWidget*>(FieldMenuListNavigator::list_cursor), 28.0f, 28.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, FieldMenuListNavigator::list_cursor);
    FieldMenuListNavigator::list_cursor->visible = 0;
    LibListIndicator* scrollbar = new (0) LibListIndicator;
    FieldMenuListNavigator::scroll_indicator = scrollbar;
    lib_list_indicator_init(static_cast<LibListIndicator*>(FieldMenuListNavigator::scroll_indicator), 540.0f, 14.0f, 110.0f, 10.0f, 0.0f);
    FieldMenuListNavigator::scroll_indicator->visible = 0;
    lib_container_attach_widget(FieldMenuWindow::window_container, FieldMenuListNavigator::scroll_indicator);
    configure_list_layout(&static_cast<FieldMenuListNavigator&>(*this), 1, 4, 378, 28);
    FieldMenuListNavigator::enabled_directions = 3;
    FieldMenuListNavigator::input_active = 0;
    FieldMenuListNavigator::refresh_pending = 0;
    set_input_active(1);
    set_list_visible(1, 1);
    shop_refresh_sale_item_range(this);
    return 1;
}

/**
 * @brief Turn the list's input handling on or off.
 * @param value Nonzero to take input.
 */
void FieldMenuListWindow::set_input_active(u8 value)
{
    FieldMenuListNavigator::input_active = value;
}

/**
 * @brief Update the first five item and sale-price rows and the optional list controls.
 * @param value Value stored in the display flags using its low byte.
 * @param selected Value tested for zero and stored in the optional control flags.
 */
void ShopSellListWindow::set_list_visible(u32 value, u32 selected)
{
    item_names[0]->visible = value;
    item_counts[0]->visible = value;
    item_names[1]->visible = value;
    item_counts[1]->visible = value;
    item_names[2]->visible = value;
    item_counts[2]->visible = value;
    item_names[3]->visible = value;
    item_counts[3]->visible = value;
    item_names[4]->visible = value;
    item_counts[4]->visible = value;

    if (panel != 0)
    {
        panel->visible = 1;
    }

    if (FieldMenuListNavigator::list_cursor != 0)
    {
        FieldMenuListNavigator::list_cursor->visible = selected;

        if (selected != 0)
        {
            LibMovingWidget* selection_cursor = static_cast<LibMovingWidget*>(FieldMenuListNavigator::list_cursor);
            selection_cursor->LibMovementState::alpha = SHOP_CURSOR_FOCUSED_OPACITY;
            selection_cursor->needs_redraw = 1;
        }
        else
        {
            LibMovingWidget* selection_cursor = static_cast<LibMovingWidget*>(FieldMenuListNavigator::list_cursor);
            selection_cursor->LibMovementState::alpha = SHOP_CURSOR_UNFOCUSED_OPACITY;
            selection_cursor->needs_redraw = 1;
        }
    }

    if (FieldMenuListNavigator::scroll_indicator != 0)
    {
        FieldMenuListNavigator::scroll_indicator->visible = selected;
    }
}

s32 shop_next_sell_category(void* object)
{
    shop_change_category(g_menu_runtime->callbacks->shop, 1);
    shop_refresh_sell_list(object, 1);
    return 1;
}

s32 shop_previous_sell_category(void* object)
{
    shop_change_category(g_menu_runtime->callbacks->shop, -1);
    shop_refresh_sell_list(object, 1);
    return 1;
}

/**
 * @brief Toggle between the item description and base parameters.
 * @param object Callback receiver; unused.
 * @return Always one.
 */
s32 shop_toggle_sell_parameters(void* object)
{
    ShopDescriptionWindow* description_window = g_menu_runtime->callbacks->shop->description_window;
    description_window->show_parameters = !description_window->show_parameters;
    return 1;
}

/**
 * @brief Return from the sell list to the action menu.
 * @param object Callback receiver; unused.
 * @return Always two.
 */
s32 shop_cancel_sell(void* object)
{
    shop_set_mode(g_menu_runtime->callbacks->shop, SHOP_MODE_ACTION);
    return 2;
}

u8 ShopSellListWindow::on_confirm()
{
    ShopState* state = g_menu_runtime->callbacks->shop;

    if (FieldMenuListNavigator::list_entry_count != 0)
    {
        ShopSaleItemWindow* window = new (0) ShopSaleItemWindow;
        window->create_list_widgets(state->get_resource_slot());
        state->add_child(window);
        state->set_focus_window(window);
    }
    else
    {
        return 3;
    }

    return 1;
}

/** @brief Update the current catalog selection and its highlight. */
void ShopSellListWindow::update()
{
    if (g_menu_runtime->callbacks->shop->get_focus_window() == this)
    {
        LibMovingWidget* selection_cursor = static_cast<LibMovingWidget*>(FieldMenuListNavigator::list_cursor);
        selection_cursor->LibMovementState::alpha = SHOP_CURSOR_FOCUSED_OPACITY;
        selection_cursor->needs_redraw = 1;
    }
    else
    {
        LibMovingWidget* selection_cursor = static_cast<LibMovingWidget*>(FieldMenuListNavigator::list_cursor);
        selection_cursor->LibMovementState::alpha = SHOP_CURSOR_UNFOCUSED_OPACITY;
        selection_cursor->needs_redraw = 1;
        return;
    }

    FieldMenuListWindow::update();
    ShopState* state = g_menu_runtime->callbacks->shop;

    if (FieldMenuListNavigator::list_entry_count != 0)
    {
        state->selected_item = item_codes[FieldMenuListNavigator::selected_index];
        LibItemCodeWidget* item_name = item_names[FieldMenuListNavigator::cursor_cell];
        set_selection_marker(item_name, item_name->tint);
    }
    else
    {
        state->selected_item = -1;
        set_selection_marker(0, 0x808080);
    }
}

/**
 * @brief Position six item and inventory-count rows and request their refresh.
 * @param scroll_offset Vertical offset added to the first row's position.
 */
void ShopSellListWindow::set_scroll_position(float scroll_offset)
{
    s32 row = 0;
    float row_y = scroll_offset + 16.0f;

    do
    {
        LibWidget* item_name = this->item_names[row];
        item_name->rect.y = row_y;
        item_name->needs_redraw = 1;
        LibWidget* item_count_display = this->item_counts[row];
        item_count_display->rect.y = row_y;
        item_count_display->needs_redraw = 1;
        row_y += 28.0f;
        row++;
    } while (row < 6);
}

/**
 * @brief Populate six item name and inventory-count rows from the stored codes.
 * @param offset First stored code to display.
 */
void ShopSellListWindow::refresh_rows(s32 offset)
{
    for (s32 i = 0; i < 6; i++)
    {
        this->item_names[i]->enabled = 0;
        this->item_counts[i]->enabled = 0;
        s32 item_code = this->item_codes[offset + i];

        if (item_code != 0)
        {
            u16 item_identifier = item_code;
            ItemCreationCategoryRecord* item_record = shop_item_record(g_game_state, item_identifier);

            if (item_record != 0)
            {
                u8 player_invented = item_record->flags & SHOP_ITEM_PLAYER_INVENTED;
                u32 color = 0x808080;

                if (player_invented)
                {
                    color = 0x805050;
                }

                LibItemCodeWidget* item_name = this->item_names[i];
                item_name->unkfc = item_identifier;
                item_name->unkfe = 0;
                item_name->needs_redraw = 1;
                this->item_names[i]->set_tint(color);
                this->item_names[i]->enabled = 1;
                set_shop_number(this->item_counts[i], item_record->inventory_count);
                this->item_counts[i]->enabled = 1;
            }
        }
    }
}

/**
 * @brief Find the catalog definition for a runtime category record.
 * @param record Runtime category record.
 * @return Definition selected by the record's catalog index.
 */
static inline ItemCreationCategoryDefinition* shop_definition(const ItemCreationCategoryRecord* record)
{
    return &D_001B64F0[record->catalog_index];
}

/**
 * @brief Read an item definition's category.
 * @param record Catalog definition.
 * @return Item category stored in the definition.
 */
static inline u8 shop_definition_category(const ItemCreationCategoryDefinition* record)
{
    return record->category;
}

/**
 * @brief Rebuild the sellable item list and clamp its scrolling and selection.
 * @param receiver Sell list window.
 * @param reset_selection Reset scrolling and selection to the first item when nonzero.
 */
void shop_refresh_sell_list(void* receiver, u8 reset_selection)
{
    ShopSellListWindow* object = static_cast<ShopSellListWindow*>(receiver);
    object->FieldMenuListNavigator::list_entry_count = 0;
    ShopState* state = g_menu_runtime->callbacks->shop;
    s32 item_count = 0;

    for (s32 item_code = 1; item_code <= 750; item_code++)
    {
        ItemCreationCategoryRecord* item_record = shop_item_record(g_game_state, item_code);

        if (item_record == 0)
        {
            continue;
        }

        ItemCreationCategoryDefinition* definition = shop_definition(item_record);

        if (definition->unsellable || item_record->inventory_count == 0)
        {
            continue;
        }

        if (state->category == SHOP_CATEGORY_ALL)
        {
            object->item_codes[item_count++] = item_code;
        }
        else
        {
            u8 item_category = shop_definition_category(definition);

            if (item_category == state->category)
            {
                object->item_codes[item_count++] = item_code;
            }
        }
    }

    object->FieldMenuListNavigator::list_entry_count = item_count;

    for (; item_count < 750; item_count++)
    {
        object->item_codes[item_count] = 0;
    }

    item_count = object->FieldMenuListNavigator::list_entry_count;
    s32 visible_rows = item_count >= 5 ? 5 : item_count;
    s32 first_item = object->FieldMenuListNavigator::top_row;

    if (item_count < first_item + 5)
    {
        first_item = item_count - 5;
    }

    if (first_item < 0)
    {
        first_item = 0;
    }

    s32 selected_row = object->FieldMenuListNavigator::cursor_cell;

    if (selected_row >= visible_rows)
    {
        selected_row = visible_rows - 1;
    }

    if (selected_row < 0)
    {
        selected_row = 0;
    }

    if (reset_selection)
    {
        selected_row = 0;
        first_item = 0;
    }

    configure_list_layout(&static_cast<FieldMenuListNavigator&>(*object), 1, visible_rows, 378, 28);
    object->FieldMenuListNavigator::configure_selection(object->FieldMenuListNavigator::list_entry_count, first_item, selected_row);
}

/**
 * @brief Create the clipped inventory rows and scrolling controls.
 * @param associated Full resource source word.
 * @return Always one.
 */
s32 ShopSellListWindow::create_list_widgets(u32 associated)
{
    FieldMenuWindow::create_placed_container(associated, 0, 9, 1800, 16.0f, 260.0f, 0.0f);
    FieldMenuListNavigator::marker_tracks = 1;
    LibScissorWidget* clip_region = new (0) LibScissorWidget;
    LibScissorWidget* reset_clip = new (0) LibScissorWidget;
    panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 1, 0.0f, 0.0f, 608.0f, 178.0f, 88.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, panel);
    lib_scissor_init_rectangle(clip_region, 16.0f, 16.0f, 580.0f, 140.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, clip_region);

    for (s32 row = 0; row < 6; row++)
    {
        item_names[row] = new (0) LibItemCodeWidget;
        lib_item_code_init_rectangle(item_names[row], 30.0f, 16.0f + 28.0f * row, SHOP_ITEM_NAME_WIDTH, SHOP_ITEM_NAME_HEIGHT, 100, 0, 0);
        item_names[row]->set_scale(SHOP_ITEM_NAME_SCALE, SHOP_ITEM_NAME_SCALE);
        set_shop_item_name_auto_fit(item_names[row], 1);
        set_shop_item_name_spacing(item_names[row], -1.0f);
        item_names[row]->visible = 1;
        lib_container_attach_widget(FieldMenuWindow::window_container, item_names[row]);
        item_counts[row] = new (0) LibNumberWidget;
        item_counts[row]->init_numeric_resource_rectangle(544.0f, 12.0f + 30.0f * row, 28.0f, 24.0f, 0, 0, 1);
        lib_container_attach_widget(FieldMenuWindow::window_container, item_counts[row]);
    }

    lib_scissor_init_reset(reset_clip, 1);
    lib_container_attach_widget(FieldMenuWindow::window_container, reset_clip);
    FieldMenuListNavigator::cursor_origin_x = 28.0f;
    FieldMenuListNavigator::cursor_origin_y = 28.0f;
    LibMovingWidget* selection_cursor = new (0) LibMovingWidget;
    FieldMenuListNavigator::list_cursor = selection_cursor;
    lib_moving_widget_init_position(static_cast<LibMovingWidget*>(FieldMenuListNavigator::list_cursor), 28.0f, 28.0f);
    FieldMenuListNavigator::list_cursor->visible = 0;
    lib_container_attach_widget(FieldMenuWindow::window_container, FieldMenuListNavigator::list_cursor);
    LibListIndicator* scrollbar = new (0) LibListIndicator;
    FieldMenuListNavigator::scroll_indicator = scrollbar;
    lib_list_indicator_init(static_cast<LibListIndicator*>(FieldMenuListNavigator::scroll_indicator), 580.0f, 14.0f, 145.0f, 10.0f, 0.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, FieldMenuListNavigator::scroll_indicator);
    FieldMenuListNavigator::scroll_indicator->visible = 0;
    configure_list_layout(&static_cast<FieldMenuListNavigator&>(*this), 1, 5, 378, 28);
    FieldMenuListNavigator::enabled_directions = 3;
    FieldMenuListNavigator::input_active = 0;
    FieldMenuListNavigator::refresh_pending = 0;
    set_list_visible(0, 0);
    return 1;
}

void ShopItemDetailWindow::update()
{
    if (closing != 0 && item_model->is_idle())
    {
        if (item_model != 0)
        {
            item_model->release();
            item_model = 0;
        }

        field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->callbacks), this);
        shop_set_mode(g_menu_runtime->callbacks->shop, SHOP_MODE_BUY);
        closing = 0;
    }
}

/**
 * @brief Request cancellation of the attached status window when present.
 * @return Always two.
 */
u8 ShopItemDetailWindow::on_cancel()
{
    if (item_model != 0)
    {
        item_model->cancel_request();
        closing = 1;
    }

    return 2;
}

/**
 * @brief Load a text resource into the multiline text widget.
 * @param object Multiline text widget.
 * @param slot Resource slot index.
 * @param key Resource key.
 * @param mode Drawing mode mask.
 * @param flag Flag whose low byte is stored by the widget.
 * @return Setup status.
 */

/**
 * @brief Reset a temporary allocation and initialize its definition and factors.
 * @param allocation Allocation record to initialize.
 * @param item Inventory item record supplying the catalog index.
 * @param factors Eight factor codes, or null for catalog defaults.
 */
static inline void initialize_shop_item_allocation(ItemCreationAllocationRecord* allocation, const ItemCreationCategoryRecord* item, const u16* factors)
{
    allocation->reset(0);
    lib_allocation_initialize(allocation, item->catalog_index + 1, 0, factors, false, true);
}

/** Five vertical row positions; the last places the detail window footer. */
struct ShopFooterPositions
{
    float values[5];
};
extern ShopFooterPositions D_00351F80;

/** Partial saved display settings used to frame the item model preview. */
struct ShopDisplaySettings
{
    u8 unk00[0x18C];
    u8 widescreen;
};

/**
 * @brief Read the selected item code.
 * @return Item code from the shop state.
 */
static inline s32 shop_selected_item()
{
    return g_menu_runtime->callbacks->shop->selected_item;
}

/**
 * @brief Select the item name by its catalog code and request a refresh.
 * @param object Item name display.
 * @param code One-based catalog code selecting the item name.
 */
static inline void set_shop_item_name_code(LibItemCodeWidget* object, u16 code)
{
    object->unkfc = code;
    object->unkfe = 0;
    object->needs_redraw = 1;
}

/**
 * @brief Create the item description, factor list and model.
 * @param associated Resource source word.
 * @return Always one.
 */
s32 ShopItemDetailWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_placed_container(associated, 0, 9, 2200, 28.0f, 87.0f, 0.0f);
    detail_container = new (0) LibContainer;
    lib_container_init(detail_container, 5, 28.0f, 87.0f, 0, 0.0f, 0);
    lib_queue_display_object(g_field_runtime, detail_container);
    panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 1, 0.0f, 0.0f, 584.0f, 369.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    lib_panel_init_transform(panel, 1500.0f);
    s32 item_code = shop_selected_item();
    ItemCreationAllocationRecord preview_allocation __attribute__((aligned(16)));
    preview_allocation.reset(0);
    ItemCreationCategoryRecord* item_record = shop_item_record(g_game_state, item_code);
    initialize_shop_item_allocation(&preview_allocation, item_record, 0);
    category_label = new (0) LibTextWidget;
    category_label->init_resource_rectangle(16.0f, 12.0f, 0.0f, 0.0f, associated, shop_definition_category(&D_001B64F0[preview_allocation.definition_index()]) + SHOP_MSG_WEAPONS, 0);
    LibTextWidget* category_heading = category_label;
    category_heading->unk88 = -1.0f;
    category_heading->needs_redraw = 1;
    category_label->set_scale(0.8f, 0.8f);
    category_label->set_tint(0x805050);
    category_label->set_horizontal_align(0);
    lib_container_attach_widget(window_container, category_label);
    item_name = new (0) LibItemCodeWidget;
    lib_item_code_init_rectangle(item_name, 24.0f, 34.0f, 0.0f, 0.0f, associated, item_code + SHOP_MSG_ITEM_NAMES, 0);
    set_shop_item_name_spacing(item_name, -1.0f);
    item_name->set_scale(1.2f, 1.2f);
    set_shop_item_name_code(item_name, preview_allocation.definition_index() + 1);
    lib_container_attach_widget(window_container, item_name);
    factor_separator = new (0) LibMarker;
    lib_marker_init_rectangle(factor_separator, 8.0f, 66.0f, 568.0f, 3.0f);
    LibMarker* separator = factor_separator;
    separator->fill_color = 0x606060;
    separator->needs_redraw = 1;
    lib_container_attach_widget(window_container, factor_separator);
    description_text = new (0) LibTextWidget;
    description_text->init_resource_rectangle(24.0f, 78.0f, 534.0f, 66.0f, static_cast<s32>(associated), item_code + SHOP_MSG_DETAIL_DESCRIPTIONS, 0);
    description_text->set_horizontal_align(0);
    description_text->set_vertical_align(1);
    LibTextWidget* description = description_text;
    description->unk88 = -1.0f;
    description->needs_redraw = 1;
    description_text->set_scale(0.9f, 0.9f);
    lib_container_attach_widget(detail_container, description_text);
    factor_heading = new (0) LibTextWidget;
    factor_heading->init_resource_rectangle(16.0f, 150.0f, 0.0f, 0.0f, static_cast<s32>(associated), SHOP_MSG_FACTOR, 0);
    factor_heading->set_scale(0.8f, 0.8f);
    factor_heading->set_tint(0x805050);
    LibTextWidget* factor_heading_widget = factor_heading;
    factor_heading_widget->unk88 = -1.0f;
    factor_heading_widget->needs_redraw = 1;
    lib_container_attach_widget(window_container, factor_heading);
    FieldRuntime* runtime = g_field_runtime;
    runtime->text_banks[1].resource_slot = static_cast<s32>(associated);
    runtime->text_banks[1].base_key = SHOP_MSG_FACTORS + 1;

    for (s32 i = 0; i < 8; i++)
    {
        factors[i] = new (0) LibDetailCodeWidget;
        lib_detail_code_init_rectangle(factors[i], 0, 1, 0, 26.0f, 172.0f + 23 * i, 0.0f, 0.0f);
        LibDetailCodeWidget* factor_display = factors[i];
        factor_display->unk88 = -1.0f;
        factor_display->needs_redraw = 1;
        factors[i]->set_scale(0.8f, 0.8f);
        factors[i]->visible = 0;
        lib_container_attach_widget(detail_container, factors[i]);
    }

    s32 factor_count = 0;

    for (s32 i = 0; i < 8; i++)
    {
        u16 factor_id = lib_allocation_factor(&preview_allocation, i);

        if (factor_id != SHOP_FACTOR_NONE && factor_id != SHOP_FACTOR_NOTHING)
        {
            LibDetailCodeWidget* factor_display = factors[factor_count];
            factor_display->unkfc = factor_id;
            factor_display->needs_redraw = 1;
            factors[factor_count]->visible = 1;
            factor_count++;
        }
    }

    ShopFooterPositions positions = D_00351F80;
    LibTextWidget* footer = new (0) LibTextWidget;
    footer->init_resource_rectangle(12.0f, positions.values[4] - 8.0f, 560.0f, 24.0f, static_cast<s32>(associated), SHOP_MSG_BACK_HELP, 0);
    footer->set_horizontal_align(2);
    lib_container_attach_widget(detail_container, footer);
    s32 model_resource_key = static_cast<u16>(D_001B64F0[item_record->catalog_index].model_index) + 0x88;
    closing = 0;
    item_model = new (0) FieldStatusModelWindow;
    item_model->request_resource(model_resource_key);
    item_model->animating = 1;
    item_model->replace_camera(g_menu_runtime->field_camera);
    item_model->attach_display();

    if (reinterpret_cast<ShopDisplaySettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1))->widescreen != 0)
    {
        item_model->start_orbit(0.5235988f, 600.0f, 0.34906584f, 120.0f, 35.0f);
    }
    else
    {
        item_model->start_orbit(0.5235988f, 500.0f, 0.34906584f, 90.0f, 50.0f);
    }

    g_update_list->append_node(item_model, -1);
    return 1;
}

/** @brief Destroy the list receiver and its head node. */
LibListReceiver::~LibListReceiver()
{
}

void ShopItemDetailWindow::destroy_window()
{
    detail_container->destroy();
    FieldMenuWindow::destroy_window();
}

ShopItemDetailWindow::~ShopItemDetailWindow()
{
    if (panel != 0)
    {
        lib_panel_detach(panel);
    }
}

ShopItemDetailWindow::ShopItemDetailWindow()
{
    category_label = 0;
    item_name = 0;
    factor_separator = 0;
    description_text = 0;
    factor_heading = 0;
    factors[0] = 0;
    factors[1] = 0;
    factors[2] = 0;
    factors[3] = 0;
    factors[4] = 0;
    factors[5] = 0;
    factors[6] = 0;
    factors[7] = 0;
    panel = 0;
    FieldMenuWindow();
}

/**
 * @brief Update the first five rows of six display columns and the optional controls.
 * @param value Value stored in the display flags using its low byte.
 * @param selected Value tested for zero and stored in the optional control flags.
 */
void ShopBuyListWindow::set_list_visible(u32 value, u32 selected)
{
    s32 i = 0;
    value &= 0xFF;

    for (; i < 5; i++)
    {
        item_names[i]->visible = value;
        price_displays[i]->visible = value;
        multiply_labels[i]->visible = value;
        quantity_displays[i]->visible = value;
        separator_labels[i]->visible = value;
        buy_limit_displays[i]->visible = value;
    }

    if (panel != 0)
    {
        panel->visible = 1;
    }

    if (FieldMenuListNavigator::list_cursor != 0)
    {
        FieldMenuListNavigator::list_cursor->visible = selected;

        if (selected != 0)
        {
            LibMovingWidget* selection_cursor = static_cast<LibMovingWidget*>(FieldMenuListNavigator::list_cursor);
            selection_cursor->LibMovementState::alpha = SHOP_CURSOR_FOCUSED_OPACITY;
            selection_cursor->needs_redraw = 1;
        }
        else
        {
            LibMovingWidget* selection_cursor = static_cast<LibMovingWidget*>(FieldMenuListNavigator::list_cursor);
            selection_cursor->LibMovementState::alpha = SHOP_CURSOR_UNFOCUSED_OPACITY;
            selection_cursor->needs_redraw = 1;
        }
    }

    if (FieldMenuListNavigator::scroll_indicator != 0)
    {
        FieldMenuListNavigator::scroll_indicator->visible = selected;
    }
}

void ShopBuyListWindow::on_right_repeat()
{
    ShopState* state = g_menu_runtime->callbacks->shop;
    ShopTransaction* transaction = &state->transaction;

    if (shop_increase_quantity(transaction, shop_get_category_item(transaction, state->category, FieldMenuListNavigator::selected_index)))
    {
        resident_sound_play(g_sound, 0, 0, 0, 127, 64, 0);
        refresh_rows(FieldMenuListNavigator::top_row);
    }
    else if (error_sound_timer < 0)
    {
        resident_sound_play(g_sound, 3, 0, 0, 127, 64, 0);
        error_sound_timer = 30;
    }
}

void ShopBuyListWindow::on_left_repeat()
{
    ShopState* state = g_menu_runtime->callbacks->shop;
    ShopTransaction* transaction = &state->transaction;

    if (shop_decrease_quantity(transaction, shop_get_category_item(transaction, state->category, FieldMenuListNavigator::selected_index)))
    {
        resident_sound_play(g_sound, 0, 0, 0, 127, 64, 0);
        refresh_rows(FieldMenuListNavigator::top_row);
    }
    else if (error_sound_timer < 0)
    {
        resident_sound_play(g_sound, 3, 0, 0, 127, 64, 0);
        error_sound_timer = 30;
    }
}

s32 shop_next_buy_category(void* object)
{
    shop_change_category(g_menu_runtime->callbacks->shop, 1);
    shop_refresh_buy_list(object, 0);
    return 1;
}

s32 shop_previous_buy_category(void* object)
{
    shop_change_category(g_menu_runtime->callbacks->shop, -1);
    shop_refresh_buy_list(object, 0);
    return 1;
}

/**
 * @brief Toggle between the item description and base parameters.
 * @param object Callback receiver; unused.
 * @return Always one.
 */
s32 shop_toggle_parameters(void* object)
{
    ShopDescriptionWindow* description_window = g_menu_runtime->callbacks->shop->description_window;
    description_window->show_parameters = !description_window->show_parameters;
    return 1;
}

/**
 * @brief Create and activate the selected item detail window.
 * @return Always one.
 */
s32 shop_open_item_details(void)
{
    ShopState* state = g_menu_runtime->callbacks->shop;
    ShopItemDetailWindow* detail_window = new (0) ShopItemDetailWindow;
    detail_window->create_widgets(state->get_resource_slot());
    state->add_child(detail_window);
    state->set_focus_window(detail_window);
    return 1;
}

/**
 * @brief Clear the pending purchases and return to the action menu.
 * @param object Callback receiver; unused.
 * @return Always two.
 */
s32 shop_cancel_purchase(void* object)
{
    ShopState* state = g_menu_runtime->callbacks->shop;
    shop_clear_purchases(&state->transaction);
    shop_set_mode(state, SHOP_MODE_ACTION);
    return 2;
}

/**
 * @brief Open the purchase confirmation when pending quantities are nonzero.
 * @param receiver Parent window to restore after confirmation.
 * @return One when opened, or three when no quantities are pending.
 */
s32 shop_open_buy_confirmation(void* receiver)
{
    ShopState* state = g_menu_runtime->callbacks->shop;

    if ((u16)(state->transaction.pending_unsellable_count + state->transaction.pending_sellable_count))
    {
        ShopBuyConfirmWindow* confirmation_window = new (0) ShopBuyConfirmWindow;
        confirmation_window->create_widgets(state->get_resource_slot());
        confirmation_window->set_parent_window(receiver);
        state->add_child(confirmation_window);
        state->set_focus_window(confirmation_window);
    }
    else
    {
        return 3;
    }

    return 1;
}

/** @brief Update the current bucket selection, highlight, and countdown. */
void ShopBuyListWindow::update()
{
    if (g_menu_runtime->callbacks->shop->get_focus_window() == this)
    {
        LibMovingWidget* selection_cursor = static_cast<LibMovingWidget*>(FieldMenuListNavigator::list_cursor);
        selection_cursor->LibMovementState::alpha = SHOP_CURSOR_FOCUSED_OPACITY;
        selection_cursor->needs_redraw = 1;
    }
    else
    {
        LibMovingWidget* selection_cursor = static_cast<LibMovingWidget*>(FieldMenuListNavigator::list_cursor);
        selection_cursor->LibMovementState::alpha = SHOP_CURSOR_UNFOCUSED_OPACITY;
        selection_cursor->needs_redraw = 1;
        return;
    }

    FieldMenuListWindow::update();
    ShopState* state = g_menu_runtime->callbacks->shop;
    state->selected_item = shop_get_category_item(&state->transaction, state->category, FieldMenuListNavigator::selected_index);

    if (FieldMenuListNavigator::selected_index >= 0)
    {
        LibItemCodeWidget* item_name = item_names[FieldMenuListNavigator::cursor_cell];
        set_selection_marker(item_name, item_name->tint);
    }

    if (error_sound_timer >= 0)
    {
        error_sound_timer--;
    }
}

/**
 * @brief Read the number of items in a shop category.
 * @param transaction Shop transaction.
 * @param category Item category.
 * @return Entry count, or zero when the index is out of range.
 */
static inline s32 shop_category_item_count(ShopTransaction* transaction, u8 category)
{
    if (category < 8)
    {
        return transaction->category_items[category].count;
    }

    return 0;
}

/**
 * @brief Set the buy list range for the selected category and clamp its selection.
 * @param receiver Buy list window.
 * @param reset_selection Reset scrolling and selection to the first item when nonzero.
 */
void shop_refresh_buy_list(void* receiver, u8 reset_selection)
{
    ShopBuyListWindow* object = static_cast<ShopBuyListWindow*>(receiver);
    object->FieldMenuListNavigator::list_entry_count = 0;
    ShopState* state = g_menu_runtime->callbacks->shop;
    ShopTransaction* transaction = &state->transaction;
    object->FieldMenuListNavigator::list_entry_count = shop_category_item_count(transaction, state->category);
    s32 item_count = object->FieldMenuListNavigator::list_entry_count;
    s32 visible_rows = item_count >= 5 ? 5 : item_count;
    s32 first_item = object->FieldMenuListNavigator::top_row;

    if (item_count < first_item + 5)
    {
        first_item = item_count - 5;
    }

    if (first_item < 0)
    {
        first_item = 0;
    }

    s32 selected_row = object->FieldMenuListNavigator::cursor_cell;

    if (selected_row >= visible_rows)
    {
        selected_row = visible_rows - 1;
    }

    if (selected_row < 0)
    {
        selected_row = 0;
    }

    if (reset_selection)
    {
        selected_row = 0;
        first_item = 0;
    }

    configure_list_layout(&static_cast<FieldMenuListNavigator&>(*object), 1, visible_rows, 378, 28);
    object->FieldMenuListNavigator::configure_selection(object->FieldMenuListNavigator::list_entry_count, first_item, selected_row);
}

/**
 * @brief Position six purchase rows and request their refresh.
 * @param scroll_offset Vertical offset added to the first row's position.
 */
void ShopBuyListWindow::set_scroll_position(float scroll_offset)
{
    float row_y = scroll_offset + 16.0f;

    for (s32 row = 0; row < 6; row++)
    {
        LibWidget* row_widget = this->item_names[row];
        row_widget->rect.y = row_y;
        row_widget->needs_redraw = 1;
        row_widget = this->price_displays[row];
        row_widget->rect.y = row_y;
        row_widget->needs_redraw = 1;
        row_widget = this->multiply_labels[row];
        row_widget->rect.y = row_y;
        row_widget->needs_redraw = 1;
        row_widget = this->quantity_displays[row];
        row_widget->rect.y = row_y;
        row_widget->needs_redraw = 1;
        row_widget = this->separator_labels[row];
        row_widget->rect.y = row_y;
        row_widget->needs_redraw = 1;
        row_widget = this->buy_limit_displays[row];
        row_widget->rect.y = row_y;
        row_widget->needs_redraw = 1;
        row_y += 28.0f;
    }
}

/**
 * @brief Read the pending purchase quantity for an item.
 * @param transaction Shop transaction.
 * @param code One-based item code.
 * @return Purchase quantity, or zero when the code is out of range.
 */
static inline u8 shop_purchase_quantity(ShopTransaction* transaction, s32 code)
{
    u8 result;
    u8 valid = code >= 1 && code < 751;

    if (valid)
    {
        result = transaction->purchase_quantities[code - 1];
    }
    else
    {
        result = 0;
    }

    return result;
}

/**
 * @brief Refresh buy-list prices, purchase quantities and purchase limits.
 * @param offset First category entry to display.
 */
void ShopBuyListWindow::refresh_rows(s32 offset)
{
    ShopState* state = g_menu_runtime->callbacks->shop;
    ShopTransaction* transaction = &state->transaction;

    for (s32 i = 0; i < 6; i++)
    {
        this->item_names[i]->enabled = 0;
        this->price_displays[i]->enabled = 0;
        this->quantity_displays[i]->enabled = 0;
        this->multiply_labels[i]->enabled = 0;
        this->separator_labels[i]->enabled = 0;
        this->buy_limit_displays[i]->enabled = 0;

        if (offset + i < shop_category_item_count(transaction, state->category))
        {
            s32 item_code = shop_get_category_item(transaction, state->category, offset + i);
            ItemCreationCategoryRecord* item_record = shop_item_record(g_game_state, item_code);

            if (item_record != 0)
            {
                u8 player_invented = item_record->flags & SHOP_ITEM_PLAYER_INVENTED;
                u32 color = 0x808080;

                if (player_invented)
                {
                    color = 0x808050;
                }

                LibItemCodeWidget* item_name = this->item_names[i];
                item_name->unkfc = item_code;
                item_name->unkfe = 0;
                item_name->needs_redraw = 1;
                this->item_names[i]->set_tint(color);
                set_shop_number(this->price_displays[i], shop_get_buy_price(transaction, static_cast<u16>(item_code)));
                set_shop_number(this->quantity_displays[i], shop_purchase_quantity(transaction, item_code));
                set_shop_number(this->buy_limit_displays[i], shop_get_buy_limit(transaction, item_code));
                this->item_names[i]->enabled = 1;
                this->price_displays[i]->enabled = 1;
                this->quantity_displays[i]->enabled = 1;
                this->separator_labels[i]->enabled = 1;
                this->multiply_labels[i]->enabled = 1;
                this->buy_limit_displays[i]->enabled = 1;
            }
        }
    }
}

/**
 * @brief Create the clipped purchase rows and scrolling controls.
 * @param associated Full resource source word.
 * @return Always one.
 */
s32 ShopBuyListWindow::create_list_widgets(u32 associated)
{
    FieldMenuWindow::create_placed_container(associated, 0, 9, 1800, 16.0f, 260.0f, 0.0f);
    FieldMenuListNavigator::marker_tracks = 1;
    LibScissorWidget* clip_region = new (0) LibScissorWidget;
    LibScissorWidget* reset_clip = new (0) LibScissorWidget;
    panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 1, 0.0f, 0.0f, 608.0f, 168.0f, 88.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, panel);
    lib_scissor_init_rectangle(clip_region, 16.0f, 16.0f, 580.0f, 140.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, clip_region);

    for (s32 row = 0; row < 6; row++)
    {
        item_names[row] = new (0) LibItemCodeWidget;
        lib_item_code_init_rectangle(item_names[row], 30.0f, 16.0f + 28.0f * row, SHOP_ITEM_NAME_WIDTH, SHOP_ITEM_NAME_HEIGHT, 100, 0, 0);
        item_names[row]->set_scale(SHOP_ITEM_NAME_SCALE, SHOP_ITEM_NAME_SCALE);
        set_shop_item_name_auto_fit(item_names[row], 1);
        set_shop_item_name_spacing(item_names[row], -1.0f);
        item_names[row]->visible = 1;
        lib_container_attach_widget(FieldMenuWindow::window_container, item_names[row]);
        price_displays[row] = new (0) LibNumberWidget;
        float row_y = 12.0f + 30.0f * row;
        price_displays[row]->init_numeric_resource_rectangle(360.0f, row_y, 126.0f, 24.0f, 0, 0, 0);
        lib_container_attach_widget(FieldMenuWindow::window_container, price_displays[row]);
        multiply_labels[row] = new (0) LibTextWidget;
        multiply_labels[row]->init_resource_rectangle(486.0f, row_y, 0.0f, 0.0f, static_cast<s32>(associated), SHOP_MSG_MULTIPLY, 1);
        lib_container_attach_widget(FieldMenuWindow::window_container, multiply_labels[row]);
        quantity_displays[row] = new (0) LibNumberWidget;
        quantity_displays[row]->init_numeric_resource_rectangle(506.0f, row_y, 28.0f, 24.0f, 0, 0, 0);
        lib_container_attach_widget(FieldMenuWindow::window_container, quantity_displays[row]);
        separator_labels[row] = new (0) LibTextWidget;
        separator_labels[row]->init_resource_rectangle(534.0f, row_y, 0.0f, 0.0f, static_cast<s32>(associated), SHOP_MSG_QUANTITY_SEPARATOR, 1);
        lib_container_attach_widget(FieldMenuWindow::window_container, separator_labels[row]);
        buy_limit_displays[row] = new (0) LibNumberWidget;
        buy_limit_displays[row]->init_numeric_resource_rectangle(544.0f, row_y, 28.0f, 24.0f, 0, 0, 1);
        lib_container_attach_widget(FieldMenuWindow::window_container, buy_limit_displays[row]);
    }

    lib_scissor_init_reset(reset_clip, 1);
    lib_container_attach_widget(FieldMenuWindow::window_container, reset_clip);
    FieldMenuListNavigator::cursor_origin_x = 28.0f;
    FieldMenuListNavigator::cursor_origin_y = 28.0f;
    LibMovingWidget* selection_cursor = new (0) LibMovingWidget;
    FieldMenuListNavigator::list_cursor = selection_cursor;
    lib_moving_widget_init_position(static_cast<LibMovingWidget*>(FieldMenuListNavigator::list_cursor), 28.0f, 28.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, FieldMenuListNavigator::list_cursor);
    FieldMenuListNavigator::list_cursor->visible = 0;
    LibListIndicator* scrollbar = new (0) LibListIndicator;
    FieldMenuListNavigator::scroll_indicator = scrollbar;
    lib_list_indicator_init(static_cast<LibListIndicator*>(FieldMenuListNavigator::scroll_indicator), 580.0f, 14.0f, 145.0f, 10.0f, 0.0f);
    lib_container_attach_widget(FieldMenuWindow::window_container, FieldMenuListNavigator::scroll_indicator);
    FieldMenuListNavigator::scroll_indicator->visible = 0;
    configure_list_layout(&static_cast<FieldMenuListNavigator&>(*this), 1, 5, 378, 28);
    FieldMenuListNavigator::enabled_directions = 3;
    FieldMenuListNavigator::input_active = 0;
    FieldMenuListNavigator::refresh_pending = 0;
    set_list_visible(0, 0);
    return 1;
}

ShopBuyListWindow::ShopBuyListWindow()
{
    for (s32 i = 0; i < 6; i++)
    {
        item_names[i] = 0;
        price_displays[i] = 0;
        quantity_displays[i] = 0;
        buy_limit_displays[i] = 0;
    }

    error_sound_timer = 0;
    FieldMenuListWindow();
}

/**
 * @brief Show current fol and the balance after the pending purchase or selected sale.
 * @param object Fol display window.
 */
void shop_update_fol(ShopValueDisplay* object)
{
    s32 current_fol;
    ShopState* state = g_menu_runtime->callbacks->shop;
    ResidentCheckedRecord* saved_record = g_menu_runtime->saved_record;
    ShopTransaction* transaction = &state->transaction;
    ItemCreationAllocationRecord* allocation = state->selected_allocation;
    u16 checksum = saved_record->checksum;
    const u8* end = (const u8*)&saved_record->checksum;

    if (checksum != lib_compute_checksum(saved_record->checksum_seed, (u8*)saved_record + 0x26, end - ((const u8*)saved_record + 0x26)))
    {
        current_fol = 0;
    }
    else
    {
        current_fol = saved_record->encoded_fol ^ 0x7CE3C7F7;
    }

    if (allocation != 0)
    {
        s32 sale_price = shop_get_sale_price(transaction, lib_allocation_get_identifier(allocation));
        s32 remaining_fol = current_fol + sale_price;
        set_shop_number(object->transaction_total, sale_price);

        if (remaining_fol > 99999999)
        {
            remaining_fol = 99999999;
        }

        set_shop_number(object->remaining_fol, remaining_fol);
    }
    else
    {
        s32 purchase_total = transaction->purchase_total;
        s32 remaining_fol = current_fol - purchase_total;
        set_shop_number(object->transaction_total, purchase_total);

        if (remaining_fol < 0)
        {
            remaining_fol = 0;
        }

        set_shop_number(object->remaining_fol, remaining_fol);
    }

    set_shop_number(object->current_fol, current_fol);
}

s32 ShopFolWindow::create_widgets(u32 associated)
{
    if (associated == 0)
    {
        return 0;
    }

    FieldMenuWindow::create_placed_container(associated, 0, 9, 2000, 16.0f, 428.0f, 0.0f);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 608.0f, 40.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    LibTextWidget* label = new (0) LibTextWidget;
    label->init_resource_rectangle(24.0f, 8.0f, 0.0f, 0.0f, static_cast<s32>(associated), SHOP_MSG_CURRENT_FOL, 1);
    lib_container_attach_widget(window_container, label);
    label = new (0) LibTextWidget;
    label->init_resource_rectangle(204.0f, 8.0f, 0.0f, 0.0f, static_cast<s32>(associated), SHOP_MSG_TOTAL_FOL, 1);
    lib_container_attach_widget(window_container, label);
    label = new (0) LibTextWidget;
    label->init_resource_rectangle(396.0f, 8.0f, 0.0f, 0.0f, static_cast<s32>(associated), SHOP_MSG_REMAINING_FOL, 1);
    lib_container_attach_widget(window_container, label);
    current_fol = new (0) LibNumberWidget;
    transaction_total = new (0) LibNumberWidget;
    remaining_fol = new (0) LibNumberWidget;
    current_fol->init_numeric_resource_rectangle(64.0f, 8.0f, 126.0f, 24.0f, 0, 0, 0);
    lib_container_attach_widget(window_container, current_fol);
    transaction_total->init_numeric_resource_rectangle(260.0f, 8.0f, 126.0f, 24.0f, 0, 0, 0);
    lib_container_attach_widget(window_container, transaction_total);
    remaining_fol->init_numeric_resource_rectangle(464.0f, 8.0f, 126.0f, 24.0f, 0, 0, 0);
    lib_container_attach_widget(window_container, remaining_fol);
    return 1;
}

void ShopActionWindow::on_right_repeat()
{
    if (is_input_locked())
    {
        return;
    }

    if (choice->process_direction(2) == 1)
    {
        return;
    }
}

void ShopActionWindow::on_left_repeat()
{
    if (is_input_locked())
    {
        return;
    }

    if (choice->process_direction(3) == 1)
    {
        return;
    }
}

s32 shop_cancel_action(void* receiver)
{
    FieldMenuWindow* object = static_cast<FieldMenuWindow*>(receiver);

    if (object->is_input_locked())
    {
        return 0;
    }

    object->set_state(255, 128);
    return 2;
}

s32 shop_select_action(void* receiver)
{
    ShopActionWindow* object = static_cast<ShopActionWindow*>(receiver);

    if (object->is_input_locked())
    {
        return 0;
    }

    shop_set_mode(g_menu_runtime->callbacks->shop, object->choice->selected != 0 ? SHOP_MODE_SELL : SHOP_MODE_BUY);
    return 1;
}

/**
 * @brief Set the choice cursor opacity and request a drawing update.
 * @param choice Choice grid.
 * @param opacity Cursor opacity before drawing.
 */
static inline void set_shop_choice_opacity(FieldGridSelector* choice, float opacity)
{
    choice->LibMovementState::alpha = opacity;
    choice->geometry_dirty = 1;
}

/**
 * @brief Update cursor opacity, the selected action, and category text.
 */
void ShopActionWindow::update()
{
    ShopState* state = g_menu_runtime->callbacks->shop;

    if (state->get_focus_window() == this)
    {
        set_shop_choice_opacity(choice, SHOP_CURSOR_FOCUSED_OPACITY);
    }
    else
    {
        set_shop_choice_opacity(choice, SHOP_CURSOR_UNFOCUSED_OPACITY);
    }

    state->selected_action = choice->selected;

    if (choice != 0)
    {
        s16 selected_action = choice->selected;

        if (buy_label != 0)
        {
            if (selected_action == 0)
            {
                buy_label->set_tint(0x288080);
            }
            else
            {
                buy_label->set_tint(0x808080);
            }
        }

        if (sell_label != 0)
        {
            if (selected_action == 1)
            {
                sell_label->set_tint(0x288080);
            }
            else
            {
                sell_label->set_tint(0x808080);
            }
        }
    }

    lib_text_set_resource(category_label, state->get_resource_slot(), state->category + SHOP_MSG_WEAPONS, 0);
}

/**
 * @brief Create the buy and sell choices and category controls.
 * @param associated Full resource source word.
 * @return Always one.
 */
s32 ShopActionWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_placed_container(associated, 0, 9, 2000, 16.0f, 220.0f, 0.0f);
    LibPanel* action_panel = new (0) LibPanel;
    lib_panel_init_rectangle(action_panel, 0, 0.0f, 0.0f, 250.0f, 40.0f, 88.0f);
    lib_container_attach_widget(window_container, action_panel);
    buy_label = new (0) LibTextWidget;
    sell_label = new (0) LibTextWidget;
    lib_text_init_resource_rectangle(buy_label, static_cast<s32>(associated), SHOP_MSG_BUY, 1, 34.0f, 8.0f, 0.0f, 0.0f);
    lib_text_init_resource_rectangle(sell_label, static_cast<s32>(associated), SHOP_MSG_SELL, 1, 142.0f, 8.0f, 0.0f, 0.0f);
    lib_container_attach_widget(window_container, buy_label);
    lib_container_attach_widget(window_container, sell_label);
    choice = new (0) FieldGridSelector;
    choice->set_grid_dimensions(2, 1);
    choice->set_grid_spacing(108.0f, 0.0f);
    choice->layout = 0;
    choice->position_grid(0, 40.0f, 224.0f);
    choice->set_codes_and_z(0, 9, 0.0f, 2000, 0);
    shop_append_choice(&grids, choice);
    LibPanel* category_panel = new (0) LibPanel;
    lib_panel_init_rectangle(category_panel, 0, 250.0f, 0.0f, 358.0f, 40.0f, 88.0f);
    lib_container_attach_widget(window_container, category_panel);
    previous_category_icon = new (0) LibClass174C40;
    lib_indexed_resource_init(previous_category_icon, 280.0f, 3.0f, 10);
    lib_container_attach_widget(window_container, previous_category_icon);
    category_label = new (0) LibTextWidget;
    lib_text_init_resource_rectangle(category_label, static_cast<s32>(associated), SHOP_MSG_WEAPONS, 1, 274.0f, 8.0f, 310.0f, 8.0f);
    category_label->set_tint(0x508050);
    category_label->set_horizontal_align(1);
    lib_container_attach_widget(window_container, category_label);
    next_category_icon = new (0) LibClass174C40;
    lib_indexed_resource_init(next_category_icon, 554.0f, 3.0f, 11);
    lib_container_attach_widget(window_container, next_category_icon);
    return 1;
}

LibImageWidget::~LibImageWidget()
{
}

/**
 * @brief Show the selected item description or base parameters.
 */
void ShopDescriptionWindow::update()
{
    ShopState* state = g_menu_runtime->callbacks->shop;

    if (state->selected_item >= 0)
    {
        if (show_parameters != 0)
        {
            help_text->visible = 0;
            description->visible = 0;
            parameters_heading->visible = 1;
            ItemCreationAllocationRecord preview_allocation __attribute__((aligned(16)));
            preview_allocation.reset(0);
            ItemCreationCategoryRecord* item_record = shop_item_record(g_game_state, state->selected_item);
            initialize_shop_item_allocation(&preview_allocation, item_record, 0);
            set_shop_number(parameter_values[0], D_001B64F0[preview_allocation.definition_index()].attack);
            set_shop_number(parameter_values[1], D_001B64F0[preview_allocation.definition_index()].hit);
            set_shop_number(parameter_values[2], D_001B64F0[preview_allocation.definition_index()].defense);
            set_shop_number(parameter_values[3], D_001B64F0[preview_allocation.definition_index()].agility);
            set_shop_number(parameter_values[4], D_001B64F0[preview_allocation.definition_index()].intelligence);

            for (s32 parameter_index = 0; parameter_index < 5; parameter_index++)
            {
                parameter_labels[parameter_index]->visible = 1;
                parameter_separators[parameter_index]->visible = 1;
                parameter_values[parameter_index]->visible = 1;
            }
        }
        else
        {
            s32 item_description_key = state->selected_item + SHOP_MSG_LIST_DESCRIPTIONS;

            if (item_description_key != description_key)
            {
                help_text->visible = 0;
                description->visible = 1;
                lib_multiline_text_set_resource(description, get_resource_slot(), item_description_key, 8, 1);
                LibMultilineText* description_text = description;
                description_text->draw_scale = 0.8f;
                description_text->draw_scale_y = 0.8f;
                description_text->needs_redraw = 1;
            }

            for (s32 parameter_index = 0; parameter_index < 5; parameter_index++)
            {
                parameter_labels[parameter_index]->visible = 0;
                parameter_separators[parameter_index]->visible = 0;
                parameter_values[parameter_index]->visible = 0;
            }

            parameters_heading->visible = 0;
        }

        switch_hint->visible = 1;
    }
    else
    {
        help_text->visible = 1;
        description->visible = 0;
        switch_hint->visible = 0;
        parameters_heading->visible = 0;

        for (s32 parameter_index = 0; parameter_index < 5; parameter_index++)
        {
            parameter_labels[parameter_index]->visible = 0;
            parameter_separators[parameter_index]->visible = 0;
            parameter_values[parameter_index]->visible = 0;
        }
    }
}

/**
 * @brief Create the item description, base parameter, and switch-help displays.
 * @param associated Full resource source word.
 * @return One when created, or zero when the resource source is absent.
 */
s32 ShopDescriptionWindow::create_widgets(u32 associated)
{
    if (associated == 0)
    {
        return 0;
    }

    FieldMenuWindow::create_placed_container(associated, 0, 9, 1800, 220.0f, 80.0f, 0.0f);
    window_container->set_codes_and_z(0, 9, 0.0f, 1800, 100);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 404.0f, 140.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    description = new (0) LibMultilineText;
    description->init_multiline_resource_rectangle(32.0f, 13.0f, 362.0f, 140.0f, static_cast<s32>(associated), SHOP_MSG_DESCRIPTION_HELP, 8, 0);
    LibMultilineText* description_text = description;
    description_text->unk52c = 0.0f;
    description_text->unk524 = 0.0f;
    lib_container_attach_widget(window_container, description);
    description->visible = 0;
    help_text = new (0) LibTextWidget;
    help_text->init_resource_rectangle(40.0f, 13.0f, 0.0f, 0.0f, static_cast<s32>(associated), SHOP_MSG_DESCRIPTION_HELP, 0);
    lib_container_attach_widget(window_container, help_text);
    help_text->visible = 0;
    parameters_heading = new (0) LibTextWidget;
    parameters_heading->init_resource_rectangle(40.0f, 16.0f, 0.0f, 0.0f, static_cast<s32>(associated), SHOP_MSG_BASE_PARAMETERS, 0);
    parameters_heading->set_tint(0x806080);
    parameters_heading->set_scale(0.75f, 0.75f);
    lib_container_attach_widget(window_container, parameters_heading);
    parameters_heading->visible = 0;

    for (s32 parameter_index = 0; parameter_index < 5; parameter_index++)
    {
        parameter_labels[parameter_index] = new (0) LibTextWidget;
        float parameter_y = 42.0f + static_cast<float>(28 * (parameter_index / 2));
        parameter_labels[parameter_index]->init_resource_rectangle(50.0f + static_cast<float>(190 * (parameter_index % 2)), parameter_y, 0.0f, 0.0f,
                                                     static_cast<s32>(associated), SHOP_MSG_ATK + parameter_index, 0);
        parameter_labels[parameter_index]->set_tint(0x805050);
        lib_container_attach_widget(window_container, parameter_labels[parameter_index]);
        parameter_labels[parameter_index]->visible = 0;
        parameter_separators[parameter_index] = new (0) LibTextWidget;
        parameter_separators[parameter_index]->init_resource_rectangle(100.0f + static_cast<float>(190 * (parameter_index % 2)), parameter_y, 0.0f, 0.0f,
                                                     static_cast<s32>(associated), SHOP_MSG_PARAMETER_SEPARATOR, 0);
        parameter_separators[parameter_index]->set_tint(0x805050);
        lib_container_attach_widget(window_container, parameter_separators[parameter_index]);
        parameter_separators[parameter_index]->visible = 0;
        parameter_values[parameter_index] = new (0) LibNumberWidget;
        parameter_values[parameter_index]->init_numeric_resource_rectangle(90.0f + static_cast<float>(190 * (parameter_index % 2)), parameter_y, 80.0f, 30.0f, 0,
                                                    static_cast<s32>(associated), 1);
        lib_container_attach_widget(window_container, parameter_values[parameter_index]);
        parameter_values[parameter_index]->visible = 0;
    }

    switch_hint = new (0) LibTextWidget;
    switch_hint->init_resource_rectangle(285.0f, 104.0f, 0.0f, 0.0f, static_cast<s32>(associated), SHOP_MSG_SWITCH_HELP, 0);
    lib_container_attach_widget(window_container, switch_hint);
    return 1;
}

/** Character record copied before applying a prospective equipment change. */
struct ShopCharacterRecord
{
    s16 character_id;
    s16 stat_limit_type;
    s16 encoded_level;
    s16 encoded_base_level;
    s32 encoded_flags;
    s32 encoded_experience;
    s32 encoded_base_hp;
    s32 encoded_max_hp;
    s32 encoded_hp;
    s32 encoded_base_mp;
    s32 encoded_max_mp;
    s32 encoded_mp;
    float unk28;
    float scaled_max_fury;
    float scaled_fury;
    s32 encoded_base_attack;
    s32 encoded_effective_attack;
    s32 encoded_attack;
    s32 encoded_base_defense;
    s32 encoded_effective_defense;
    s32 encoded_defense;
    s32 encoded_base_agility;
    s32 encoded_effective_agility;
    s32 encoded_agility;
    s32 encoded_base_hit;
    s32 encoded_effective_hit;
    s32 encoded_hit;
    s32 encoded_base_intelligence;
    s32 encoded_effective_intelligence;
    s32 encoded_intelligence;
    s16 encoded_base_knockback_power;
    s16 encoded_effective_knockback_power;
    s16 encoded_knockback_power;
    s16 encoded_base_knockback_resistance;
    s16 encoded_effective_knockback_resistance;
    s16 encoded_knockback_resistance;
    s16 encoded_base_critical_rate;
    s16 encoded_effective_critical_rate;
    s16 encoded_critical_rate;
    s32 level_checksum;
    s32 flags_experience_checksum;
    s32 hp_checksum;
    s32 mp_checksum;
    s32 attack_checksum;
    s32 defense_checksum;
    s32 agility_checksum;
    s32 hit_checksum;
    s32 knockback_power_checksum;
    s32 checksum_salt;
    s32 critical_rate_checksum;
    s32 knockback_resistance_checksum;
    s32 unkb4[3];
    s32 unkc0;
};

/** Character equipment and skill values copied for an equipment preview. */
struct ShopCharacterEquipment
{
    s16 encoded_base_luck;
    s16 encoded_effective_luck;
    s16 encoded_luck;
    s16 encoded_base_stamina;
    s16 encoded_effective_stamina;
    s16 encoded_stamina;
    s16 encoded_equipment_slot_count;
    s16 encoded_slot_limit;
    s16 encoded_equipment_ids[4];
    s16 encoded_sp;
    s16 encoded_cp;
    u8 unk1c[4];
    char character_name[24];
    u8 battle_strategy;
    u8 previous_battle_strategy;
    u8 unk3a;
    u8 encoded_anti_attack_aura_mask;
    u8 encoded_status_skill_levels[5];
    u8 encoded_battle_skill_indices[6];
    u8 encoded_tactical_skill_states[7];
    s16 encoded_symbology_mastery[32];
    s16 encoded_battle_skill_mastery[42];
    u8 elemental_damage_responses[4];
    u8 attack_element_mask;
    u8 character_resource_variant;
    u32 luck_checksum;
    u32 stamina_checksum;
    u32 equipment_checksum;
    u32 sp_cp_checksum;
    u32 symbology_mastery_checksum;
    u32 battle_skill_mastery_checksum;
    u32 tactical_skill_states_checksum;
    u32 battle_skill_indices_checksum;
    u32 status_skill_levels_checksum;
    u32 checksum_salt;
    u32 unk110;
};

/**
 * @brief Read the checksum-protected attack value.
 * @param character Character record.
 * @return Decoded statistic, or zero when its checksum is invalid.
 */
static inline s32 shop_character_attack(const ShopCharacterRecord& character)
{
    if (character.attack_checksum != (character.checksum_salt ^ (character.encoded_attack ^ (character.encoded_base_attack + character.encoded_effective_attack))))
    {
        return 0;
    }

    return character.encoded_attack ^ 0x7DE3F7E3;
}

/**
 * @brief Read the checksum-protected defense value.
 * @param character Character record.
 * @return Decoded statistic, or zero when its checksum is invalid.
 */
static inline s32 shop_character_defense(const ShopCharacterRecord& character)
{
    if (character.defense_checksum != (character.checksum_salt ^ (character.encoded_defense ^ (character.encoded_base_defense + character.encoded_effective_defense))))
    {
        return 0;
    }

    return character.encoded_defense ^ 0x7DE3F7E3;
}

/**
 * @brief Validate the equipment allocation ID checksum.
 * @param equipment Character equipment record.
 * @return True when the checksum agrees with the allocation IDs and salt.
 */
static inline bool shop_equipment_valid(const ShopCharacterEquipment* equipment)
{
    return equipment->equipment_checksum ==
           (equipment->checksum_salt ^ ((equipment->encoded_equipment_ids[1] + equipment->encoded_equipment_ids[2]) ^
                                       (equipment->encoded_equipment_ids[3] + equipment->encoded_equipment_ids[0])));
}

/**
 * @brief Read a checksum-protected equipment allocation ID.
 * @param equipment Character equipment record.
 * @param equipment_slot Equipment slot index.
 * @return Allocation ID, or zero for an invalid check word or slot index.
 */
static inline s16 shop_equipment_allocation_id(const ShopCharacterEquipment* equipment, s32 equipment_slot)
{
    if (!shop_equipment_valid(equipment))
    {
        return 0;
    }

    if (equipment_slot < 0)
    {
        return 0;
    }

    if (equipment_slot > (equipment->encoded_slot_limit ^ 0x7E93))
    {
        return 0;
    }

    return equipment->encoded_equipment_ids[equipment_slot] ^ 0x7E93;
}

/**
 * @brief Find an allocation record in resident storage.
 * @param index One-based allocation index.
 * @return Allocation record, or null outside one through three thousand.
 */
static inline ItemCreationAllocationRecord* shop_allocation_record(s16 index)
{
    ShopInventoryState* base = g_game_state;
    u8 valid = index >= 1 && index <= 3000;

    if (valid)
    {
        return &base->allocations[index - 1];
    }

    return 0;
}

/**
 * @brief Set a character display's brightness and request a redraw.
 * @param object Character display.
 * @param value Scale for all three colour channels.
 */
static inline void set_shop_character_brightness(ItemCreationOptionResourceDisplay* object, float value)
{
    object->animation.red = value;
    object->animation.green = value;
    object->animation.blue = value;
    object->needs_redraw = 1;
}

/**
 * @brief Calculate an allocation record's checksum for a given shift.
 * @param record Allocation record.
 * @param shift Two-bit shift applied to the checksum key.
 * @return Calculated checksum.
 */
static inline u16 shop_allocation_checksum(ItemCreationAllocationRecord* record, u32 shift)
{
    return (0x83CF << shift) ^ ((record->factors_567.halves[0] + (record->definition_factors.halves[0] + record->factors_234.halves[0])) ^
                              (record->definition_factors.halves[1] + (record->factors_234.halves[1] + record->factors_567.halves[1])));
}

/**
 * @brief Clear an allocation record, choose its checksum shift and store the checksum.
 * @param record Allocation record to reset.
 * @param key Fixed shift to use instead of a random one, or null.
 */
static inline void reset_shop_allocation(ItemCreationAllocationRecord* record, const u8* key)
{
    *(unsigned __int128*)record = 0;
    record->checksum_shift = resident_next_random_word() & 3;

    if (key != 0)
    {
        record->checksum_shift = *key;
    }

    record->checksum = shop_allocation_checksum(record, record->checksum_shift);
}

/**
 * @brief Reset an allocation record and initialize it from a catalog record.
 * @param allocation Allocation record to initialize.
 * @param item Catalog record supplying the allocation value.
 */
static inline void initialize_shop_allocation(ItemCreationAllocationRecord* allocation, const ItemCreationCategoryRecord* item)
{
    reset_shop_allocation(allocation, 0);
    lib_allocation_initialize(allocation, item->catalog_index + 1, 0, 0, false, true);
}

/**
 * @brief Get the shop state's record selection.
 * @param state Shop state.
 * @return Record selection.
 */
static inline FieldRecordSelection* shop_record_selection(ShopState* state)
{
    return &state->selection;
}

/**
 * @brief Read the catalog definition index from a valid allocation.
 * @param record Allocation record.
 * @return Definition index, or zero when the checksum differs.
 */
static inline u16 shop_allocation_definition_index(const ItemCreationAllocationRecord& record)
{
    u16 definition_index = record.definition_factors.bits.definition_index;

    if (record.checksum !=
        (u16)((0x83CF << record.checksum_shift) ^ ((record.factors_567.halves[0] + (*(u16*)&record + record.factors_234.halves[0])) ^
                                               (record.definition_factors.halves[1] + (record.factors_234.halves[1] + record.factors_567.halves[1])))))
    {
        return 0;
    }

    return definition_index;
}

/**
 * @brief Highlight eligible characters and compare attack or defense with the selected equipment applied.
 */
void ShopEquipmentPreviewWindow::update()
{
    ShopState* state = g_menu_runtime->callbacks->shop;

    for (s32 i = 0; i < 8; i++)
    {
        ItemCreationOptionResourceDisplay* character_display = character_displays[i];

        if (character_display != 0)
        {
            set_shop_character_brightness(character_display, 128.0f);
        }

        comparison_labels[i]->visible = 0;
    }

    pulse_level += pulse_step;

    if (pulse_level > 18)
    {
        pulse_step = -1;
    }

    if (pulse_level < 0)
    {
        pulse_step = 1;
    }

    if (state->selected_item >= 0)
    {
        const ItemCreationCategoryRecord* item_record = shop_item_record(g_game_state, state->selected_item);

        if (shop_definition_category(shop_definition(item_record)) != SHOP_CATEGORY_WEAPONS &&
            shop_definition_category(shop_definition(item_record)) != SHOP_CATEGORY_ARMOR &&
            shop_definition_category(shop_definition(item_record)) != SHOP_CATEGORY_ACCESSORIES)
        {
            return;
        }

        ItemCreationAllocationRecord preview_allocation __attribute__((aligned(16)));
        reset_shop_allocation(&preview_allocation, 0);
        initialize_shop_allocation(&preview_allocation, item_record);

        for (s32 i = 0; i < 8; i++)
        {
            bool already_equipped;
            s32 equipment_slot;
            FieldRecordSelection* selection = shop_record_selection(state);
            FieldRecord* character_record = &selection->records[static_cast<s16>(i)];
            s8 character_slot = selection->slots[static_cast<s16>(i)];
            const ShopCharacterEquipment* equipment = &static_cast<const ShopCharacterEquipment*>(selection->equipment)[static_cast<s16>(i)];

            if (character_slot <= 0)
            {
                continue;
            }

            s32 equipment_bit = 1 << (character_slot - 1);
            u16 equipment_mask = shop_definition(item_record)->equipment_mask;

            if (equipment_mask & equipment_bit)
            {
                already_equipped = false;

                for (equipment_slot = 0; equipment_slot < 4; equipment_slot++)
                {
                    s16 allocation_id = shop_equipment_allocation_id(equipment, equipment_slot);

                    if (allocation_id > 0)
                    {
                        ItemCreationAllocationRecord* equipped_allocation = shop_allocation_record(allocation_id);

                        if (equipped_allocation != 0 &&
                            static_cast<u16>(equipped_allocation->definition_index() + 1) ==
                                static_cast<u16>(shop_allocation_definition_index(preview_allocation) + 1))
                        {
                            already_equipped = true;
                            break;
                        }
                    }
                }

                if (already_equipped)
                {
                    lib_text_set_resource(comparison_labels[i], state->get_resource_slot(), SHOP_MSG_EQUIPPED, 0);
                    comparison_labels[i]->set_tint(0xFF8028);
                    comparison_labels[i]->visible = 1;
                    continue;
                }
            }
            else
            {
                set_shop_character_brightness(character_displays[i], 50.0f);
                comparison_labels[i]->visible = 0;
                continue;
            }

            const ShopCharacterRecord* character = reinterpret_cast<const ShopCharacterRecord*>(character_record);
            ShopCharacterRecord character_copy = *character;
            ShopCharacterEquipment equipment_copy = *equipment;

            switch (shop_definition_category(shop_definition(item_record)))
            {
            case SHOP_CATEGORY_WEAPONS:
                lib_character_recalculate_stats(reinterpret_cast<LibCharacterRecord*>(&character_copy),
                                                reinterpret_cast<LibCharacterEquipment*>(&equipment_copy), &preview_allocation, 0);
                comparison_labels[i]->visible = 1;

                if (shop_character_attack(character_copy) > shop_character_attack(*character))
                {
                    lib_text_set_resource(comparison_labels[i], state->get_resource_slot(), SHOP_MSG_STAT_INCREASE, 0);
                    comparison_labels[i]->set_tint(static_cast<u64>(static_cast<u8>(static_cast<s32>(40.0f + 2.2222223f * pulse_level))) |
                                         (static_cast<u64>(static_cast<u8>(static_cast<s32>(80.0f + 2.6666667f * pulse_level))) << 8) |
                                         (static_cast<u64>(static_cast<u8>(static_cast<s32>(40.0f + 2.2222223f * pulse_level))) << 16));
                }
                else if (shop_character_attack(character_copy) == shop_character_attack(*character))
                {
                    lib_text_set_resource(comparison_labels[i], state->get_resource_slot(), SHOP_MSG_STAT_UNCHANGED, 0);
                }
                else
                {
                    lib_text_set_resource(comparison_labels[i], state->get_resource_slot(), SHOP_MSG_STAT_DECREASE, 0);
                    comparison_labels[i]->set_tint(static_cast<u64>(static_cast<u8>(static_cast<s32>(80.0f + 2.6666667f * pulse_level))) |
                                         (static_cast<u64>(static_cast<u8>(static_cast<s32>(40.0f + 2.2222223f * pulse_level))) << 8) |
                                         (static_cast<u64>(static_cast<u8>(static_cast<s32>(40.0f + 2.2222223f * pulse_level))) << 16));
                }

                break;
            case SHOP_CATEGORY_ARMOR:
                lib_character_recalculate_stats(reinterpret_cast<LibCharacterRecord*>(&character_copy),
                                                reinterpret_cast<LibCharacterEquipment*>(&equipment_copy), &preview_allocation, 1);
                comparison_labels[i]->visible = 1;

                if (shop_character_defense(character_copy) > shop_character_defense(*character))
                {
                    lib_text_set_resource(comparison_labels[i], state->get_resource_slot(), SHOP_MSG_STAT_INCREASE, 0);
                    comparison_labels[i]->set_tint(static_cast<u64>(static_cast<u8>(static_cast<s32>(40.0f + 2.2222223f * pulse_level))) |
                                         (static_cast<u64>(static_cast<u8>(static_cast<s32>(80.0f + 2.6666667f * pulse_level))) << 8) |
                                         (static_cast<u64>(static_cast<u8>(static_cast<s32>(40.0f + 2.2222223f * pulse_level))) << 16));
                }
                else if (shop_character_defense(character_copy) == shop_character_defense(*character))
                {
                    lib_text_set_resource(comparison_labels[i], state->get_resource_slot(), SHOP_MSG_STAT_UNCHANGED, 0);
                }
                else
                {
                    lib_text_set_resource(comparison_labels[i], state->get_resource_slot(), SHOP_MSG_STAT_DECREASE, 0);
                    comparison_labels[i]->set_tint(static_cast<u64>(static_cast<u8>(static_cast<s32>(80.0f + 2.6666667f * pulse_level))) |
                                         (static_cast<u64>(static_cast<u8>(static_cast<s32>(40.0f + 2.2222223f * pulse_level))) << 8) |
                                         (static_cast<u64>(static_cast<u8>(static_cast<s32>(40.0f + 2.2222223f * pulse_level))) << 16));
                }

                break;
            case SHOP_CATEGORY_ACCESSORIES:
                comparison_labels[i]->visible = 0;
                break;
            }
        }
    }
}

/**
 * @brief Create the character displays and equipment comparison labels.
 * @param associated Resource source word.
 * @return One on success, or zero when no source word is given.
 */
s32 ShopEquipmentPreviewWindow::create_widgets(u32 associated)
{
    if (associated == 0)
    {
        return 0;
    }

    pulse_level = 0;
    pulse_step = 1;
    FieldMenuWindow::create_placed_container(associated, 0, 9, 2000, 16.0f, 68.0f, 0.0f);
    window_container->LibCallbackTransform::set_codes_and_z(0, 9, 0.0f, 2000, 200);
    LibPanel* panel = new (0) LibPanel;
    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 232.0f, 152.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    ShopState* state = g_menu_runtime->callbacks->shop;
    FieldRecordSelection* selection;
    s32 character_resource_slot;
    u16 column;
    u16 row;

    for (s32 i = 0; i < 8; i++)
    {
        selection = &state->selection;
        character_resource_slot = static_cast<u16>(selection->slots[static_cast<s16>(i)]);
        // TODO: Recover the purpose of this unused record pointer.
        FieldRecord* unused_record = &selection->records[static_cast<s16>(i)];
        column = i % 4;
        row = i / 4;

        if (character_resource_slot != 0)
        {
            character_displays[i] = new (0) ItemCreationOptionResourceDisplay;
            void* character_buffer = field_get_aligned_allocation(g_menu_runtime->resource_buffers, static_cast<u8>(character_resource_slot));
            FieldResourceRecord* display_record = field_find_resource_record(g_menu_runtime->resource_buffers, 4);
            character_displays[i]->image_buffer = character_buffer;
            character_displays[i]->image_slot = character_resource_slot;
            character_displays[i]->init_image_display(20.0f + 50.0f * column, 12.0f + 68.0f * row, display_record);
            ItemCreationOptionResourceDisplay* character_display = character_displays[i];
            character_display->animation.scale_x = 0.62f;
            character_display->animation.scale_y = 0.72f;
            character_display->needs_redraw = 1;
            character_displays[i]->depth_offset = 3;
            lib_container_attach_widget(window_container, character_displays[i]);
        }
        else
        {
            character_displays[i] = 0;
        }

        comparison_labels[i] = new (0) LibTextWidget;
        comparison_labels[i]->init_resource_rectangle(20.0f + 50.0f * column, 43.0f + (12.0f + 68.0f * row), 0.0f, 0.0f,
                                           static_cast<s32>(associated), SHOP_MSG_EQUIPPED, 0);
        LibTextWidget* comparison_label = comparison_labels[i];
        comparison_label->draw_scale_y = 0.8f;
        comparison_label->draw_scale = 0.8f;
        comparison_label->needs_redraw = 1;
        comparison_labels[i]->visible = 0;
        lib_container_attach_widget(window_container, comparison_labels[i]);
    }

    return 1;
}

/**
 * @brief Select the action help message and restart its scrolling delay.
 * @param object Shop help window.
 * @param action_index Selected action before the help message base.
 */
void shop_set_help_text(ShopScrollingWindow* object, s32 action_index)
{
    object->scrolling = 0;
    object->scroll_timer = 0;
    lib_text_set_resource(object->help_text, object->get_resource_slot(), action_index + SHOP_MSG_BUY_HELP, 1);
    object->help_text_width = static_cast<s32>(lib_text_measure_bounds(object->help_text)->width) + 6;
    object->help_action = action_index;
}

/**
 * @brief Refresh the selected action help, pause, then scroll it across the clipped area.
 * @param object Shop help window.
 */
void shop_update_help_text(ShopScrollingWindow* object)
{
    ShopState* state = g_menu_runtime->callbacks->shop;
    object->help_text->enabled = 1;

    if (object->help_action != state->selected_action)
    {
        object->show_help(state->selected_action);
    }

    LibTextWidget* help_text = object->help_text;
    float text_x = help_text->rect.x;
    float text_y = help_text->rect.y;
    float display_width = help_text->rect.width;
    float display_height = help_text->rect.height;

    if (object->scrolling == 0)
    {
        help_text->rect.x = object->help_start_x;
        help_text->rect.y = text_y;
        help_text->rect.width = display_width;
        help_text->rect.height = display_height;
        help_text->needs_redraw = 1;
        object->scroll_timer++;

        if (!(static_cast<float>(object->scroll_timer) <= 120.0f))
        {
            object->scroll_timer = 0;
            object->scrolling = 1;
        }

        return;
    }

    float clip_left = object->help_clip_left;
    text_x -= 108.0f * g_frame_seconds;

    if (text_x < clip_left - static_cast<float>(object->help_text_width))
    {
        text_x = 2.0f + (clip_left + object->help_clip_width);
    }

    help_text->rect.x = text_x;
    help_text->rect.y = text_y;
    help_text->rect.width = display_width;
    help_text->rect.height = display_height;
    help_text->needs_redraw = 1;
}

/**
 * @brief Create the shop name, clipped action help, and title displays.
 * @param associated Full resource source word.
 * @return One on success, or zero if initialization fails.
 */
s32 ShopHelpWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_placed_container(associated, 0, 9, 1400, 16.0f, 16.0f, 0.0f);
    help_text = new (0) LibTextWidget;
    LibTextWidget* title_text = new (0) LibTextWidget;
    LibScissorWidget* clip_region = new (0) LibScissorWidget;
    LibScissorWidget* reset_clip = new (0) LibScissorWidget;

    if (help_text == 0 || clip_region == 0 || reset_clip == 0)
    {
        return 0;
    }

    LibTextWidget* shop_name = new (0) LibTextWidget;
    shop_name->init_resource_rectangle(16.0f, 6.0f, 0.0f, 0.0f, static_cast<s32>(associated), g_menu_runtime->callbacks->shop->shop_id + SHOP_MSG_SHOP_NAMES, 0);
    lib_container_attach_widget(window_container, shop_name);
    shop_name_width = lib_text_measure_bounds(shop_name)->width;
    help_clip_left = 18.0f + shop_name_width;
    float right_padding = 32.0f;
    help_clip_width = 640.0f - (16.0f + (help_clip_left + right_padding));
    help_start_x = 24.0f + shop_name_width;
    lib_scissor_init_rectangle(clip_region, help_clip_left, 0.0f, help_clip_width, 56.0f);
    lib_container_attach_widget(window_container, clip_region);
    shop_append_frame(&scissors, clip_region);
    lib_text_init_resource_rectangle(help_text, static_cast<s32>(associated), SHOP_MSG_BUY_HELP, 0, help_clip_left, 6.0f, 0.0f, 0.0f);
    lib_container_attach_widget(window_container, help_text);
    help_text->enabled = 0;
    shop_append_text(&texts, help_text);
    lib_scissor_init_reset(reset_clip, 1);
    lib_container_attach_widget(window_container, reset_clip);
    shop_append_frame(&scissors, reset_clip);
    lib_text_init_resource_rectangle(title_text, static_cast<s32>(associated), SHOP_MSG_TITLE, 0, 36.0f, 39.0f, 0.0f, 0.0f);
    title_text->set_scale(0.65f, 0.65f);
    lib_container_attach_widget(window_container, title_text);
    show_help(0);
    return 1;
}

/**
 * @brief Create the left, middle, and right background images from one cached buffer.
 * @param associated Full resource source word.
 * @return Always one.
 */
s32 ShopBackgroundWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_placed_container(associated, 0, 9, 1200, 16.0f, 16.0f, 0.0f);
    ItemCreationOptionResourceDisplay* left_image = new (0) ItemCreationOptionResourceDisplay;
    ItemCreationOptionResourceDisplay* middle_image = new (0) ItemCreationOptionResourceDisplay;
    ItemCreationOptionResourceDisplay* right_image = new (0) ItemCreationOptionResourceDisplay;
    void* background_buffer = field_get_aligned_allocation(g_menu_runtime->resource_buffers, 11);
    left_image->image_buffer = background_buffer;
    middle_image->image_buffer = background_buffer;
    right_image->image_buffer = background_buffer;
    left_image->image_slot = 11;
    middle_image->image_slot = 11;
    right_image->image_slot = 11;
    FieldResourceRecord* image_record = field_find_resource_record(g_menu_runtime->resource_buffers, 5);
    left_image->init_image_display(0.0f, 0.0f, image_record);
    image_record = field_find_resource_record(g_menu_runtime->resource_buffers, 6);
    middle_image->init_image_display(256.0f, 0.0f, image_record);
    image_record = field_find_resource_record(g_menu_runtime->resource_buffers, 7);
    right_image->init_image_display(512.0f, 0.0f, image_record);
    lib_container_attach_widget(window_container, left_image);
    lib_container_attach_widget(window_container, middle_image);
    lib_container_attach_widget(window_container, right_image);
    return 1;
}

/**
 * @brief Advance through item categories until a nonempty category is found.
 * @param object Shop controller.
 * @param direction Signed category step.
 */
void shop_change_category(ShopState* object, s32 direction)
{
    switch (object->mode)
    {
    case SHOP_MODE_BUY:
    {
        s32 attempts = 0;

        for (;;)
        {
            object->category += direction;

            if (object->category < 0)
            {
                object->category = SHOP_CATEGORY_ALL;
            }

            if (object->category >= 8)
            {
                object->category = 0;
            }

            if (attempts >= 9)
            {
                break;
            }

            if (shop_category_item_count(&object->transaction, object->category) != 0)
            {
                break;
            }

            attempts++;
        }

        break;
    }
    case SHOP_MODE_SELL:
    {
        s32 attempts = 0;

        for (;;)
        {
            object->category += direction;

            if (object->category < 0)
            {
                object->category = SHOP_CATEGORY_ALL;
            }

            if (object->category >= 8)
            {
                object->category = 0;
            }

            if (attempts > 8)
            {
                object->category = SHOP_CATEGORY_ALL;
                break;
            }

            s32 item_code;

            for (item_code = 1; item_code <= 750; item_code++)
            {
                ItemCreationCategoryRecord* item_record = shop_item_record(g_game_state, item_code);

                if (item_record != 0 && item_record->inventory_count != 0 &&
                    (object->category == SHOP_CATEGORY_ALL || object->category == shop_definition_category(&D_001B64F0[item_record->catalog_index])))
                {
                    break;
                }
            }

            if (item_code <= 750)
            {
                break;
            }

            attempts++;
        }

        break;
    }
    default:
        object->category = SHOP_CATEGORY_ALL;
        break;
    }
}

/**
 * @brief Switch the active shop window and refresh the corresponding item list.
 * @param object Shop controller.
 * @param mode Action, buy, or sell mode.
 */
void shop_set_mode(ShopState* object, u32 mode)
{
    s32 previous_mode = object->mode;
    object->mode = mode;

    switch (object->mode)
    {
    case SHOP_MODE_ACTION:
        object->buy_window->set_visible(0);
        object->sell_window->set_visible(0);
        object->set_focus_window(object->action_window);
        object->selected_item = -1;
        object->category = SHOP_CATEGORY_ALL;
        break;
    case SHOP_MODE_BUY:
        object->sell_window->set_visible(0);
        object->buy_window->set_visible(1);
        object->buy_window->set_input_active(1);
        object->buy_window->set_list_visible(1, 1);
        shop_refresh_buy_list(object->buy_window, previous_mode != object->mode);
        object->set_focus_window(object->buy_window);
        break;
    case SHOP_MODE_SELL:
        object->buy_window->set_visible(0);
        object->sell_window->set_visible(1);
        object->sell_window->set_input_active(1);
        object->sell_window->set_list_visible(1, 1);
        shop_refresh_sell_list(object->sell_window, previous_mode != object->mode);
        object->set_focus_window(object->sell_window);
        break;
    }
}

/**
 * @brief Select the shop and initialize purchases with the active discount.
 * @param object Shop controller.
 * @param shop_id Shop identifier.
 */
void shop_set_id(ShopState* object, u16 shop_id)
{
    object->shop_id = shop_id;
    s32 discount_percent = 0;

    if (shop_runtime_flag(SHOP_DISCOUNT_10_PERCENT))
    {
        discount_percent = 10;
    }

    if (shop_runtime_flag(SHOP_DISCOUNT_20_PERCENT))
    {
        discount_percent = 20;
    }

    if (shop_runtime_flag(SHOP_DISCOUNT_30_PERCENT))
    {
        discount_percent = 30;
    }

    if (shop_runtime_flags()->fixed.shops_free > 0)
    {
        discount_percent = 100;
    }

    shop_init_transaction(&object->transaction, object->shop_id, discount_percent);
}

/**
 * @brief Release the shop resources and controller, then clear the discount flags.
 * @param object Shop controller.
 */
void ShopState::destroy_menu()
{
    if (resource_slot != 0)
    {
        lib_release_resource_slot(g_field_runtime, resource_slot);
    }

    lib_object_detach_owner(this);
    release();
    clear_shop_runtime_flag(SHOP_DISCOUNT_10_PERCENT);
    clear_shop_runtime_flag(SHOP_DISCOUNT_20_PERCENT);
    clear_shop_runtime_flag(SHOP_DISCOUNT_30_PERCENT);
}

void ShopState::release()
{
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Create and attach the shop windows, then select action mode.
 * @param receiver Shop controller.
 * @return Always one.
 */
s32 ShopState::init_windows()
{
    ShopBackgroundWindow* background_window = new (0) ShopBackgroundWindow;
    ShopHelpWindow* help_window = new (0) ShopHelpWindow;
    equipment_window = new (0) ShopEquipmentPreviewWindow;
    description_window = new (0) ShopDescriptionWindow;
    action_window = new (0) ShopActionWindow;
    buy_window = new (0) ShopBuyListWindow;
    sell_window = new (0) ShopSellListWindow;
    fol_window = new (0) ShopFolWindow;
    background_window->create_widgets(resource_slot);
    FieldMenuController::add_child(background_window);
    help_window->create_widgets(resource_slot);
    FieldMenuController::add_child(help_window);
    help = help_window;
    help_window->set_parent_window(background_window);
    equipment_window->create_widgets(resource_slot);
    FieldMenuController::add_child(equipment_window);
    description_window->create_widgets(resource_slot);
    FieldMenuController::add_child(description_window);
    action_window->create_widgets(resource_slot);
    FieldMenuController::add_child(action_window);
    buy_window->create_list_widgets(resource_slot);
    FieldMenuController::add_child(buy_window);
    buy_window->set_visible(0);
    sell_window->create_list_widgets(resource_slot);
    FieldMenuController::add_child(sell_window);
    sell_window->set_visible(0);
    fol_window->create_widgets(resource_slot);
    FieldMenuController::add_child(fol_window);
    focus = action_window;
    windows_initialized = 1;
    shop_set_mode(this, SHOP_MODE_ACTION);
    return 1;
}

/**
 * @brief Align a packed resource buffer.
 * @param buffer Resource buffer.
 * @return Aligned resource header.
 */
static inline ShopAlignedResource* aligned_shop_resource(void* buffer)
{
    return reinterpret_cast<ShopAlignedResource*>((reinterpret_cast<u32>(buffer) + 0x7F) & ~0x7F);
}

/**
 * @brief Register the loaded resource and select its item-name bank.
 * @param receiver Shop controller.
 * @param buffer Completed resource buffer, aligned to 128 bytes before use.
 * @return Controller setup result, or zero when the buffer is null.
 */
s32 ShopState::on_resource_loaded(void* buffer)
{
    if (buffer == 0)
    {
        return 0;
    }

    ShopAlignedResource* resource = aligned_shop_resource(buffer);
    s32 allocation_size = resource->byte_count + 0x80;
    void* previous_heap = resident_get_allocation_heap();
    void* resource_heap = g_field_context_ref->context->resident_heap;
    void* heap_probe = resident_heap_allocate(resource_heap, allocation_size);

    if (heap_probe != 0)
    {
        resident_heap_release(heap_probe);
        resident_exchange_allocation_heap(resource_heap);
    }

    resource_slot = lib_load_resource_slot(g_field_runtime, resource);
    resident_exchange_allocation_heap(previous_heap);
    FieldRuntime* runtime = g_field_runtime;
    runtime->text_banks[0].resource_slot = resource_slot;
    runtime->text_banks[0].base_key = SHOP_MSG_ITEM_NAMES + 1;
    return init_windows();
}

/**
 * @brief Initialize the shop record selection from the resident tables.
 * @param object Shop controller.
 * @return One when both selection tables are present, or zero otherwise.
 */
u8 ShopState::setup()
{
    return static_cast<u8>(select_nonzero_entries(&selection)) != 0;
}

/** @brief Initialize the shop controller and its record selection. */
ShopState::ShopState()
{
    resource_slot = 0;
    windows_initialized = 0;
    equipment_window = 0;
    description_window = 0;
    action_window = 0;
    buy_window = 0;
    sell_window = 0;
    fol_window = 0;
    selected_item = -1;
    shop_id = -1;
    selected_action = 0;
    selected_allocation = 0;
    mode = 0;
    category = SHOP_CATEGORY_ALL;
}

/** @brief Default shop receiver handler. */
void ShopState::update()
{
}

void ShopState::reserved_slot_5()
{
}

/** @brief Called once the position reaches the target; the base version does nothing. */
void LibMovementState::on_arrived()
{
}

ShopSellConfirmWindow::~ShopSellConfirmWindow()
{
}

ShopBuyConfirmWindow::~ShopBuyConfirmWindow()
{
}

ShopSaleItemWindow::~ShopSaleItemWindow()
{
}

/** @brief Handle left on the pad, repeating while held; the base window ignores it. */
void FieldMenuWindow::on_left_repeat()
{
}

/** @brief Handle right on the pad, repeating while held; the base window ignores it. */
void FieldMenuWindow::on_right_repeat()
{
}

ShopSellListWindow::~ShopSellListWindow()
{
}

/**
 * @brief Handle a press of the configured confirm button.
 * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
 * returns zero.
 */
u8 FieldMenuWindow::on_confirm()
{
    return 0;
}

ShopBuyListWindow::~ShopBuyListWindow()
{
}

ShopFolWindow::~ShopFolWindow()
{
}

/**
 * @brief Handle a press of the configured cancel button.
 * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
 * returns zero.
 */
u8 FieldMenuWindow::on_cancel()
{
    return 0;
}

ShopActionWindow::~ShopActionWindow()
{
}

ShopDescriptionWindow::~ShopDescriptionWindow()
{
}

ShopEquipmentPreviewWindow::~ShopEquipmentPreviewWindow()
{
}

ShopHelpWindow::~ShopHelpWindow()
{
}

ShopBackgroundWindow::~ShopBackgroundWindow()
{
}

/** @brief Destroy the record selection and Field controller base. */
ShopState::~ShopState()
{
}

u8 ShopState::windows_ready()
{
    return windows_initialized;
}

/**
 * @brief Report this object's default list kind.
 * @return Always 4.
 */
s32 ShopState::get_default_list_kind()
{
    return 4;
}

void ShopState::set_help_window(void* value)
{
    help = value;
}

void* ShopState::get_help_window()
{
    return help;
}

void ShopState::set_menu_argument(s8 value)
{
    menu_argument = value;
}

s8 ShopState::get_menu_argument()
{
    return menu_argument;
}

s32 ShopState::get_card_task()
{
    return 0;
}

s32 ShopState::get_save_data()
{
    return 0;
}

void ShopState::unused_slot_68()
{
}

FieldRecordSelection* ShopState::selected_records()
{
    return 0;
}

void ShopState::unused_slot_70()
{
}

void ShopState::unused_slot_74()
{
}

void ShopState::unused_slot_78()
{
}

s32 ShopState::unused_slot_7c()
{
    return 0;
}

s32 ShopState::unused_slot_80()
{
    return 0;
}

s32 ShopState::unused_slot_84()
{
    return 0;
}

/**
 * @brief Append a value after the list head node.
 * @param list List containing an existing head node and element count.
 * @param value Object pointer to append.
 */
void shop_append_choice(FieldCountedList* list, void* value)
{
    FieldListNode* node = new (0) FieldListNode;

    if (node != 0)
    {
        node->value = value;
        node->next = 0;
        FieldListNode* tail = list->head;

        while (tail->next != 0)
        {
            tail = tail->next;
        }

        tail->next = node;
        list->count++;
    }
}

/**
 * @brief Append a value after the list head node.
 * @param list List containing an existing head node and element count.
 * @param value Object pointer to append.
 */
void shop_append_text(FieldCountedList* list, void* value)
{
    FieldListNode* node = new (0) FieldListNode;

    if (node != 0)
    {
        node->value = value;
        node->next = 0;
        FieldListNode* tail = list->head;

        while (tail->next != 0)
        {
            tail = tail->next;
        }

        tail->next = node;
        list->count++;
    }
}

/**
 * @brief Append a value after the list head node.
 * @param list List containing an existing head node and element count.
 * @param value Object pointer to append.
 */
void shop_append_frame(FieldCountedList* list, void* value)
{
    FieldListNode* node = new (0) FieldListNode;

    if (node != 0)
    {
        node->value = value;
        node->next = 0;
        FieldListNode* tail = list->head;

        while (tail->next != 0)
        {
            tail = tail->next;
        }

        tail->next = node;
        list->count++;
    }
}

/**
 * @brief Append a value after the list head node.
 * @param list List containing an existing head node and element count.
 * @param value Object pointer to append.
 */
void shop_append_panel(FieldCountedList* list, void* value)
{
    FieldListNode* node = new (0) FieldListNode;

    if (node != 0)
    {
        node->value = value;
        node->next = 0;
        FieldListNode* tail = list->head;

        while (tail->next != 0)
        {
            tail = tail->next;
        }

        tail->next = node;
        list->count++;
    }
}
