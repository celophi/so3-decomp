#include "overlays/1070-00/debug_build.h"
#include "overlays/1070-00/list_windows.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/panel.h"

extern const char g_item_sel_win_cpp_name[];

/**
 * @brief Read an item's modification number.
 * @param record Item.
 * @return The modification number.
 */
static inline u8 item_modification(const ItemCreationAllocationRecord* record)
{
    return record->modification_number;
}

/**
 * @brief Swap two list entries.
 * @param first First entry.
 * @param second Second entry.
 */
static inline void swap_items(ItemCreationAllocationRecord*& first, ItemCreationAllocationRecord*& second)
{
    ItemCreationAllocationRecord* value = first;
    first = second;
    second = value;
}

/** @brief Destroy the list. */
FieldItemSelectWindow::~FieldItemSelectWindow()
{
}

/**
 * @brief Create a row and its name.
 * @param index Row index; unused.
 * @return The new row, or null when it couldn't be set up.
 */
void* FieldItemSelectWindow::create_row(s32 index)
{
    FieldItemSelectRow* row = new (124, g_item_sel_win_cpp_name) FieldItemSelectRow;

    if (row == 0)
    {
        return 0;
    }

    LibItemCodeWidget* name = &row->name;

    if (!lib_item_code_init_rectangle(name, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0))
    {
        return 0;
    }

    name->rect.width = 384.0f;
    name->unkfa = 1;
    name->needs_redraw = 1;
    lib_container_attach_widget(this, name);
    return row;
}

/**
 * @brief Collect an item type's unequipped items, order them by modification number and set the list up.
 * @param item_code One-based item code.
 * @return One on success, or zero when there are no items or the setup fails.
 */
s32 FieldItemSelectWindow::init_list(u16 item_code)
{
    s32 count = lib_collect_unequipped_allocations(g_game_state, items, item_code);

    if (count == 0)
    {
        return 0;
    }

    if (count >= 2)
    {
        for (s32 first = 0; first <= count - 2; first++)
        {
            for (s32 last = count - 1; last >= first + 1; last--)
            {
                ItemCreationAllocationRecord** item = &items[last];
                ItemCreationAllocationRecord** previous = item - 1;

                if (item_modification(*previous) < item_modification(*item))
                {
                    swap_items(*item, *previous);
                }
            }
        }
    }

    if (!init(count, 2, 95.0f, 21.0f, 450.0f, 437.0f, 27.0f, 3.0f))
    {
        return 0;
    }

    choice_buttons = 7;
    return 1;
}

/**
 * @brief Move the name.
 * @param owner List that owns the row.
 * @param x Horizontal position.
 * @param y Vertical position.
 */
void FieldItemSelectRow::position_row(LibRowContainer* owner, float x, float y)
{
    name.set_position(x, y);
}

/**
 * @brief Show an item's name, in another colour when it's marked new.
 * @param owner List that owns the row.
 * @param index Entry index.
 */
void FieldItemSelectRow::refresh_row(LibRowContainer* owner, s32 index)
{
    ItemCreationAllocationRecord* record = static_cast<FieldItemSelectWindow*>(owner)->items[index];
    name.set_item(record->definition_index() + 1, record->modification_number);
    name.set_tint(record->new_item ? 0x508050L : 0x808080L);
}

/**
 * @brief Show or hide the name.
 * @param owner List that owns the row.
 * @param visible Nonzero to show the row.
 */
void FieldItemSelectRow::set_visible(LibRowContainer* owner, u8 visible)
{
    name.enabled = visible;
}
