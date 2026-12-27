#include "overlays/1070-00/debug_build.h"
#include "overlays/1070-00/list_windows.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/panel.h"

extern const char g_factor_sel_win_cpp_name[];

/** @brief Destroy the list. */
FieldFactorSelectWindow::~FieldFactorSelectWindow()
{
}

/**
 * @brief Scroll the list to a factor and restart the selection there.
 * @param index Factor ID.
 */
void FieldFactorSelectWindow::select_factor(u16 index)
{
    s32 cell = 7;
    s32 top = index - 7;
    s32 limit = max_scroll;

    if (top < 0)
    {
        cell += top;
        top = 0;
    }
    else if (top > limit)
    {
        cell += top - limit;
        top = limit;
    }

    top_row = top;
    cursor_cell = cell;
    list_state = 1;
    visible = 1;
    chosen_entry = -1;
    selected_entry = -1;
    chosen_button = -1;
}

/**
 * @brief Create a row with its number and its name.
 * @param index Row index; unused.
 * @return The new row, or null when it couldn't be set up.
 */
void* FieldFactorSelectWindow::create_row(s32 index)
{
    FieldFactorSelectRow* row = new (124, g_factor_sel_win_cpp_name) FieldFactorSelectRow;

    if (row == 0)
    {
        return 0;
    }

    if (!row->number.init_numeric_resource_rectangle(0.0f, 0.0f, 0.0f, 0.0f, 0x7FFFFFFF, 0, 0))
    {
        return 0;
    }

    lib_container_attach_widget(this, &row->number);

    if (!row->name.init_resource_rectangle(0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0))
    {
        return 0;
    }

    lib_container_attach_widget(this, &row->name);
    return row;
}

/**
 * @brief Set the list up.
 * @param source Text bank with the factor names.
 * @return One on success, otherwise zero.
 */
s32 FieldFactorSelectWindow::init_list(s32 source)
{
    text_source = source;
    return init(0x2C0, 0x1A, 69.0f, 21.0f, 502.0f, 437.0f, 27.0f, 3.0f);
}

/**
 * @brief Move the number and the name.
 * @param owner List that owns the row.
 * @param x Horizontal position.
 * @param y Vertical position.
 */
void FieldFactorSelectRow::position_row(LibRowContainer* owner, float x, float y)
{
    number.set_rect(x, y, 40.0f, 0.0f);
    name.set_position(52.0f + x, y);
}

/**
 * @brief Show a factor's number and name, in another colour when the factor is marked dropped.
 * @param owner List that owns the row.
 * @param index Factor ID, or zero for none.
 */
void FieldFactorSelectRow::refresh_row(LibRowContainer* owner, s32 index)
{
    u16 factor = index;
    number.set_value(factor);
    s32 source = static_cast<FieldFactorSelectWindow*>(owner)->text_source;
    name.func_004C67C0(source, factor == 0 ? 0x5E9 : factor + 0x2EE, 1);
    LibTextExtent* extent = lib_text_measure_bounds(&name);

    if (extent->width > 384.0f)
    {
        name.set_scale(384.0f / extent->width);
    }

    u32 color = 0x808080;

    if (factor != 0 && g_factor_records[factor - 1].dropped)
    {
        color = 0x505080;
    }

    number.set_tint(color);
    name.set_tint(color);
}

/**
 * @brief Show or hide the number and the name.
 * @param owner List that owns the row.
 * @param visible Nonzero to show the row.
 */
void FieldFactorSelectRow::set_visible(LibRowContainer* owner, u8 visible)
{
    number.enabled = visible;
    name.enabled = visible;
}
