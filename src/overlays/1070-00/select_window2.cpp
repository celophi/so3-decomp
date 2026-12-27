#include "overlays/1070-00/debug_build.h"
#include "overlays/1070-00/list_windows.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/panel.h"

extern const char g_select_window2_cpp_name[];

/** @brief Destroy the list. */
FieldSelectWindow2::~FieldSelectWindow2()
{
}

/**
 * @brief Create a row and its text.
 * @param index Row index; unused.
 * @return The new row, or null when it couldn't be set up.
 */
void* FieldSelectWindow2::create_row(s32 index)
{
    FieldSelectRow2* row = new (99, g_select_window2_cpp_name) FieldSelectRow2;

    if (row == 0)
    {
        return 0;
    }

    if (!row->text.init_resource_rectangle(0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0))
    {
        return 0;
    }

    lib_container_attach_widget(this, &row->text);
    return row;
}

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
s32 FieldSelectWindow2::init_list(s32 source, s32 first_key, s32 count, s32 shown_rows, float x, float y, float width)
{
    text_source = source;
    this->first_key = first_key;

    s32 rows = shown_rows == 0 ? count : shown_rows;
    return init(count, 0x1A, x, y, width, rows * 27 + 32, 27.0f, 3.0f);
}

/**
 * @brief Move the text.
 * @param owner List that owns the row.
 * @param x Horizontal position.
 * @param y Vertical position.
 */
void FieldSelectRow2::position_row(LibRowContainer* owner, float x, float y)
{
    text.set_position(x, y);
}

/**
 * @brief Show an entry's text, narrowed to fit the list.
 * @param owner List that owns the row.
 * @param index Entry index.
 */
void FieldSelectRow2::refresh_row(LibRowContainer* owner, s32 index)
{
    FieldSelectWindow2* list = static_cast<FieldSelectWindow2*>(owner);
    text.func_004C67C0(list->text_source, list->first_key + index, 1);
    LibTextExtent* extent = lib_text_measure_bounds(&text);

    if (extent->width > list->column_width)
    {
        text.set_scale(list->column_width / extent->width);
    }
}

/**
 * @brief Show or hide the text.
 * @param owner List that owns the row.
 * @param visible Nonzero to show the row.
 */
void FieldSelectRow2::set_visible(LibRowContainer* owner, u8 visible)
{
    text.enabled = visible;
}
