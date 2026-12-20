#include "include_asm.h"
#include "overlays/cmc/cmc.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "overlays/1067-00/field_duration.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/color_fade.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/widget_aggregate.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/status_camera.h"

/** Partial aligned resource storage consumed by the runtime slot binder. */
struct CmcResourceBuffer
{
    u8 unk00[0x40];
    u32 byte_count;
};

/**
 * @brief Return the field object that owns the screen effects.
 * @return Field display object.
 */
static inline FieldDisplayScript* field_display()
{
    return g_field_context_ref->context->script;
}

extern FieldWindowRuntime* g_menu_runtime;

extern LibVector4 g_default_bounding_sphere;

extern const char g_cmc_row_placeholder_text[];
extern const char g_cmc_field_camera_name[];

void func_420D20(LibMarker* object, u32 color);

CmcRowRecord* get_save_header(FieldSaveData* object, s16 index);

void set_save_number(FieldSaveData* object, s16 value, u8 flag);

s32 set_owner(FieldSaveData* object, void* value);

void is_header_valid(FieldSaveData* object, FieldSaveHeader* record);

void add_save_header(FieldSaveData* object, FieldSaveHeader* record);


extern LibUpdateList* g_update_list;

u8 func_4135D0(LibWidgetAggregate* aggregate);

s32 func_413460(LibWidgetAggregate* aggregate);

void func_413750(LibWidgetAggregate* aggregate);

void func_413C00(LibWidgetAggregate* object, s32 count, s32 columns, s32 rows, float width, float row_height, float timing);

void func_4138E0(LibWidgetAggregate* object, s32 first, s32 second, s32 count);

/**
 * @brief Find the save entry for a slot number among the card's entries.
 * @param slot Slot number, counting from zero.
 * @return The entry, or null when no entry has that slot.
 */
CmcRowRecord* CardFileList::func_0034BB50(u16 slot)
{
    s32 wanted = slot;
    u8 matched = 0;
    found = 0;

    for (s32 index = 0; index < unk4c0; index++)
    {
        found = get_save_header(card->unk18, index);

        if (found != 0)
        {
            if (found->unk4c != 0x65)
            {
                if (found->slot > 0 && found->slot < 0x2E)
                {
                    found = 0;
                }
            }
            else if (wanted == found->slot - 1)
            {
                matched = 1;
                break;
            }
        }
    }

    if (matched == 1)
    {
        return found;
    }

    return 0;
}

/** @brief While a selection runs, finish it with the chosen index or a cancel, otherwise apply a pending index. */
void CardFileList::update_state()
{
    if (unk4a4 != 0)
    {
        if (func_4135D0(&static_cast<LibWidgetAggregate&>(*this)))
        {
            s32 result = func_413460(&static_cast<LibWidgetAggregate&>(*this));

            if (result > 0)
            {
                notify_index(chosen_entry);
            }
            else if (result < 0)
            {
                resident_sound_play(g_sound, 2, 0, 0, 127, 64, 0);
                notify_cancel();
            }

            if (result != 0)
            {
                unk4a4 = 0;
                return;
            }

            handle_list_input();
            unk5d5 = 1;
        }
        else
        {
            unk5d5 = 0;
        }

        func_413750(&static_cast<LibWidgetAggregate&>(*this));
        return;
    }

    if (unk318 != 0)
    {
        refresh_rows(top_row);
        unk318 = 0;
    }
}

/**
 * @brief Set a row's display state from the slot list's card state for that index.
 * @param list Slot list.
 * @param row Row to update.
 * @param index Slot index the row shows.
 */
static inline void cmc_set_row_state(CardFileList* list, CardListRow* row, s32 index)
{
    if (list->unk4c0 != 0)
    {
        u8 state = list->unk4c6[index];

        if (state == 3)
        {
            row->unk04 = 3;
        }
        else if (state == 5)
        {
            row->unk04 = 5;
        }
        else if (state == 6)
        {
            row->unk04 = 6;
        }
        else if (state == 2)
        {
            row->unk04 = 2;
        }
    }
    else if (index >= list->unk4c4)
    {
        row->unk04 = 6;
    }
    else
    {
        row->unk04 = 2;
    }
}

/** @brief Called when the selection is cancelled; does nothing here. */
void CardFileList::notify_cancel()
{
}

/**
 * @brief Called when the selected index changes; does nothing here.
 * @param index Selected index.
 */
void CardFileList::notify_index(s32 index)
{
}

/**
 * @brief Move every row to x zero, 64 apart vertically starting at the given y.
 * @param value Vertical position of the first row.
 */
void CardFileList::arrange_rows(float value)
{
    for (s32 index = 0; index < unk4a0; index++)
    {
        static_cast<CardListRow*>(rows[index])->position_row(this, 0.0f, value);
        value += 64.0f;
    }
}

/**
 * @brief Refresh the visible rows for the slots starting at an index.
 * @param index Slot shown in the first row.
 */
void CardFileList::refresh_rows(s32 index)
{
    for (s32 row_index = 0; row_index < unk4a0; index++, row_index++)
    {
        CardListRow* row = static_cast<CardListRow*>(rows[row_index]);

        if (index < entry_count)
        {
            if (unk4c2 != 0)
            {
                row->unk05 = 1;
                cmc_set_row_state(this, row, index);
            }
            else
            {
                row->unk05 = 0;
                cmc_set_row_state(this, row, index);
            }

            row->refresh_row(this, index);
        }
        else
        {
            row->func_0034D880(this, 0);
        }
    }
}

/**
 * @brief Create a save slot row and its panel, texts, name, play-time digits and separators.
 * @param index Row index, unused here.
 * @return The new row, or null when it or one of its widgets couldn't be set up.
 */
void* CardFileList::create_row(s32 index)
{
    s32 digit;
    s32 separator;
    CardFileRow* row = new (0) CardFileRow;

    if (row == 0)
    {
        return 0;
    }

    lib_panel_init_rectangle(&row->panel, 1, 0.0f, 0.0f, 560.0f, 64.0f, 88.0f);
    lib_container_attach_widget(this, &row->panel);

    if (!row->first_text.init_resource_rectangle(22.0f, 0.0f, 0.0f, 0.0f, resource_source, 0xAF0, 0))
    {
        return 0;
    }

    lib_container_attach_widget(this, &row->first_text);

    if (!row->string_widget.init_text_rectangle(160.0f, 8.0f, 0.0f, 0.0f, g_cmc_row_placeholder_text, 0))
    {
        return 0;
    }

    lib_container_attach_widget(this, &row->string_widget);

    for (digit = 0; digit < 5; digit++)
    {
        switch (digit)
        {
        case 0:
            row->numbers[0].init_numeric_resource_rectangle(382.0f, 32.0f, 72.0f, 24.0f, 8, resource_source, 0);
            break;
        case 1:
            row->numbers[1].init_numeric_resource_rectangle(454.0f, 32.0f, 24.0f, 24.0f, 6, resource_source, 0);
            break;
        case 2:
            row->numbers[2].init_numeric_resource_rectangle(466.0f, 32.0f, 24.0f, 24.0f, 4, resource_source, 0);
            break;
        case 3:
            row->numbers[3].init_numeric_resource_rectangle(490.0f, 32.0f, 24.0f, 24.0f, 2, resource_source, 0);
            break;
        case 4:
            row->numbers[4].init_numeric_resource_rectangle(502.0f, 32.0f, 24.0f, 24.0f, 0, resource_source, 0);
            break;
        }

        lib_container_attach_widget(this, &row->numbers[digit]);
    }

    for (separator = 0; separator < 2; separator++)
    {
        switch (separator)
        {
        case 0:
            row->array_text[0].init_resource_rectangle(458.0f, 30.0f, 0.0f, 0.0f, resource_source, 0x7E4, 0);
            break;
        case 1:
            row->array_text[1].init_resource_rectangle(495.0f, 30.0f, 0.0f, 0.0f, resource_source, 0x7E4, 0);
            break;
        }

        lib_container_attach_widget(this, &row->array_text[separator]);
    }

    if (!row->second_text.init_resource_rectangle(160.0f, 32.0f, 0.0f, 0.0f, resource_source, 0x2340, 0))
    {
        return 0;
    }

    lib_container_attach_widget(this, &row->second_text);

    if (!row->fourth_text.init_resource_rectangle(140.0f, 8.0f, 0.0f, 0.0f, resource_source, 0x233D, 0))
    {
        return 0;
    }

    row->fourth_text.set_glyph_spacing(-1.0f);
    lib_container_attach_widget(this, &row->fourth_text);

    if (!row->third_text.init_resource_rectangle(472.0f, 8.0f, 0.0f, 0.0f, resource_source, 0x234C, 0))
    {
        return 0;
    }

    lib_container_attach_widget(this, &row->third_text);
    return row;
}

/**
 * @brief Rebuild the slot states from the card's save entries and refresh the rows.
 * @return One.
 */
s32 CardFileList::func_0034C460()
{
    unk4c0 = controller->unk48;

    for (s32 index = 0; index < unk4c0; index++)
    {
        found = get_save_header(card->unk18, index);

        if (found != 0)
        {
            if (found->unk4c != 0x65)
            {
                s32 slot = found->slot;

                if (slot > 0 && slot < 0x2E)
                {
                    unk4c6[slot - 1] = 5;
                    entries[slot - 1] = 0;
                    unk5a8[index] = slot;
                }
            }
            else
            {
                s32 slot = found->slot;
                unk4c6[slot - 1] = 3;
                entries[slot - 1] = found;
                unk5a8[index] = slot;
            }
        }
    }

    s32 remaining = unk4c4 - unk4c0;

    for (s32 index = 0; index < 45; index++)
    {
        u8* state = &unk4c6[index];

        if (*state != 3 && *state != 5)
        {
            if (remaining > 0)
            {
                *state = 2;
                remaining--;
            }
            else
            {
                *state = 6;
            }
        }
    }

    refresh_rows(top_row);
    return 1;
}

/**
 * @brief Set the list up under the runtime's controller, create its rows and widgets and select the card's slot.
 * @param associated Full resource source word.
 * @param count Number of slots.
 * @param unused Unused.
 * @return One on success, or zero when something is missing or fails.
 */
s32 CardFileList::func_0034C5D0(u32 associated, s32 count, s32 unused)
{
    controller = static_cast<CardMenuController*>(g_menu_runtime->unk10->unk14);

    if (controller == 0)
    {
        return 0;
    }

    if (card == 0)
    {
        return 0;
    }

    resource_source = associated;
    lib_container_init(this, 0x12, 40.0f, 140.0f, 0, 0.0f, 0);
    type_id = 0x6FF6;
    unk490 = 40.0f;
    unk494 = 140.0f;
    unk498 = 574.0f;
    unk49c = 256.0f;
    s32 visible_rows = unk49c / 64.0f;
    unk4a0 = visible_rows + 2;

    if (unk4a0 <= 0 || unk4a0 > 0x2D)
    {
        return 0;
    }

    if (!lib_scissor_init_rectangle(&row_scissor, 0.0f, 0.0f, 574.0f, 256.0f))
    {
        return 0;
    }

    lib_container_attach_widget(this, &row_scissor);

    for (s32 index = 0; index < 32; index++)
    {
        rows[index] = 0;
    }

    for (s32 index = 0; index < unk4a0; index++)
    {
        void* row = create_row(index);

        if (!row)
        {
            return 0;
        }

        rows[index] = row;
    }

    if (!lib_scissor_init_reset(&scissor_reset, 1))
    {
        return 0;
    }

    lib_container_attach_widget(this, &scissor_reset);

    if (!lib_list_indicator_init(&scroll_indicator, 560.0f, 0.0f, 256.0f, 100.0f, 0.0f))
    {
        return 0;
    }

    lib_container_attach_widget(this, &scroll_indicator);

    if (!lib_moving_widget_init_position(&list_cursor, 24.0f, 20.0f))
    {
        return 0;
    }

    lib_container_attach_widget(this, &list_cursor);
    func_413C00(&static_cast<LibWidgetAggregate&>(*this), count, 1, visible_rows, 560.0f, 64.0f, 3.0f);

    if (card != 0)
    {
        u16 selected = card->unk54;

        if (selected == 0)
        {
            func_4138E0(&static_cast<LibWidgetAggregate&>(*this), 0, 0, entry_count);
        }
        else if (0 < selected && selected < 5)
        {
            func_4138E0(&static_cast<LibWidgetAggregate&>(*this), 0, selected - 1, entry_count);
        }
        else if (4 < selected && selected < 0x2A)
        {
            func_4138E0(&static_cast<LibWidgetAggregate&>(*this), selected - 2, 1, entry_count);
        }
        else
        {
            func_4138E0(&static_cast<LibWidgetAggregate&>(*this), 0x29, selected - 0x2A, entry_count);
        }
    }
    else
    {
        func_4138E0(&static_cast<LibWidgetAggregate&>(*this), 0, 0, entry_count);
    }

    unk4a4 = 3;
    func_0034C460();
    return 1;
}

/** @brief Clear the list state and the 45 slot entries. */
void CardFileList::func_0034C970()
{
    resource_source = 0;
    controller = 0;
    card = 0;
    found = 0;
    unk4c0 = 0;
    unk4c2 = 0;
    unk4c4 = 0;

    for (s32 index = 0; index < 45; index++)
    {
        unk4c6[index] = 6;
        entries[index] = 0;
        unk5a8[index] = -1;
    }

    unk5d5 = 0;
    unk5d6 = 0;
}

/** @brief Destroy the slot list. */
CardFileList::~CardFileList()
{
}

/** @brief Initialize the container and set its transform type. */
inline LibRowContainer::LibRowContainer()
{
    // TODO: defined further down, so this call stays out of line like the game's
    set_type_id(0x6FF6);
}

/**
 * @brief Create the slot list for a memory card handler.
 * @param card Memory card handler the list shows.
 */
CardFileList::CardFileList(CardTask* card)
{
    func_0034C970();
    this->card = card;
}

/** @brief Destroy the aggregate and the container. */
LibAggregateContainer::~LibAggregateContainer()
{
}

/** @brief Destroy the panel. */
LibAggregateFrame::~LibAggregateFrame()
{
}

/** @brief Release the widget storage and destroy its base. */
LibScissorWidget::~LibScissorWidget()
{
}

/** @brief Release the widget storage and destroy its base. */
LibListIndicator::~LibListIndicator()
{
}

/** @brief Release the movement storage and destroy the widget base. */
LibMovingWidget::~LibMovingWidget()
{
}

/** @brief Release the widget storage and destroy its base. */
LibSelectionBox::~LibSelectionBox()
{
}

/** @brief Release the widget storage and destroy its base. */
LibMarker::~LibMarker()
{
}

/**
 * @brief Set the object's type ID.
 * @param value Type ID.
 */
inline void LibTransformOwner::set_type_id(u16 value)
{
    type_id = value;
}

/** @brief Initialize the container and the widget aggregate. */
LibAggregateContainer::LibAggregateContainer()
{
}

/** @brief Destroy the list head node and list receiver. */
LibListReceiver::~LibListReceiver()
{
}

#include "overlays/lib/marker_widget_inlines.h"
#include "overlays/lib/selection_box_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/lib/list_indicator_inlines.h"
#include "overlays/lib/resource_widget_inlines.h"

/** @brief Initialize the panel. */
LibAggregateFrame::LibAggregateFrame()
{
    kind = 2;
}

/**
 * @brief Position the row panel, text widgets, and numeric widgets.
 * @param owner Unused containing list owner.
 * @param x Horizontal row origin.
 * @param y Vertical row origin.
 */
void CardFileRow::position_row(void* owner, float x, float y)
{
    float number_y;
    float first_number_x;
    float second_number_x;
    float third_number_x;
    float fourth_number_x;
    float fifth_number_x;
    float first_array_x;
    float array_y;
    float second_array_x;
    float value_x;
    float text_y;

    panel.rect.x = x;
    panel.rect.y = y;
    panel.rect.width = 560.0f;
    panel.rect.height = 64.0f;
    panel.needs_redraw = 1;
    first_text.rect.x = 22.0f + x;
    text_y = 8.0f + y;
    first_text.rect.y = text_y;
    first_text.needs_redraw = 1;
    value_x = 160.0f + x;
    string_widget.rect.x = value_x;
    string_widget.rect.y = text_y;
    string_widget.needs_redraw = 1;
    number_y = 32.0f + y;
    first_number_x = 382.0f + x;
    second_number_x = 454.0f + x;
    third_number_x = 466.0f + x;
    fourth_number_x = 490.0f + x;
    fifth_number_x = 502.0f + x;

    for (s32 i = 0; i < 5; i++)
    {
        switch (i)
        {
        case 0:
            numbers[0].rect.x = first_number_x;
            numbers[0].rect.y = number_y;
            numbers[0].needs_redraw = 1;
            break;
        case 1:
            numbers[1].rect.x = second_number_x;
            numbers[1].rect.y = number_y;
            numbers[1].needs_redraw = 1;
            break;
        case 2:
            numbers[2].rect.x = third_number_x;
            numbers[2].rect.y = number_y;
            numbers[2].needs_redraw = 1;
            break;
        case 3:
            numbers[3].rect.x = fourth_number_x;
            numbers[3].rect.y = number_y;
            numbers[3].needs_redraw = 1;
            break;
        case 4:
            numbers[4].rect.x = fifth_number_x;
            numbers[4].rect.y = number_y;
            numbers[4].needs_redraw = 1;
            break;
        }
    }

    s32 array_index = 0;
    first_array_x = 458.0f + x;
    array_y = 30.0f + y;
    second_array_x = 495.0f + x;

    do
    {
        switch (array_index)
        {
        case 0:
            array_text[0].rect.x = first_array_x;
            array_text[0].rect.y = array_y;
            array_text[0].needs_redraw = 1;
            break;
        case 1:
            array_text[1].rect.x = second_array_x;
            array_text[1].rect.y = array_y;
            array_text[1].needs_redraw = 1;
            break;
        }

        array_index++;
    } while (array_index < 2);

    second_text.rect.x = value_x;
    second_text.rect.y = number_y;
    second_text.needs_redraw = 1;
    fourth_text.rect.x = 140.0f + x;
    fourth_text.rect.y = text_y;
    fourth_text.needs_redraw = 1;
    third_text.rect.x = 472.0f + x;
    third_text.rect.y = text_y;
    third_text.needs_redraw = 1;
}

/**
 * @brief Refresh the row text, duration digits, colors, and visibility flags.
 * @param owner Containing row list.
 * @param index Signed row index.
 */
void CardFileRow::refresh_row(void* owner, s32 index)
{
    FieldDuration duration;
    CardFileList* list = static_cast<CardFileList*>(owner);
    CmcRowRecord* record;
    u32 source = list->resource_source;
    lib_text_set_resource(&first_text, source, index + 2801, 0);
    record = list->func_0034BB50(static_cast<u16>(index));

    if (unk04 == 3)
    {
        string_widget.text = &record->display_text;
        string_widget.needs_redraw = 1;
        duration.set_seconds(record->elapsed_seconds);
        numbers[0].numeric_value = duration.hour_digit(0);
        numbers[0].needs_redraw = 1;
        numbers[1].numeric_value = duration.minute_digit(2);
        numbers[1].needs_redraw = 1;
        numbers[2].numeric_value = duration.minute_digit(1);
        numbers[2].needs_redraw = 1;
        numbers[3].numeric_value = duration.second_digit(2);
        numbers[3].needs_redraw = 1;
        numbers[4].numeric_value = duration.second_digit(1);
        numbers[4].needs_redraw = 1;
        lib_text_set_resource(&second_text, source, record->text_resource_key + 1, 0);

        if (record->sealed_flag == 1)
        {
            third_text.enabled = 1;
        }
    }
    else if (unk04 == 5)
    {
        lib_text_set_resource(&fourth_text, source, 9021, 0);
        fourth_text.tint = 0x505050;
        fourth_text.needs_redraw = 1;
    }
    else if (unk04 == 6)
    {
        lib_text_set_resource(&fourth_text, source, 9022, 0);
        fourth_text.tint = 0x505050;
        fourth_text.needs_redraw = 1;
    }
    else if (unk04 == 2)
    {
        lib_text_set_resource(&fourth_text, source, 9023, 0);

        if (unk05)
        {
            fourth_text.tint = 0x808080;
            fourth_text.needs_redraw = 1;
        }
        else
        {
            fourth_text.tint = 0x505050;
            fourth_text.needs_redraw = 1;
        }
    }

    first_text.enabled = 1;

    if (unk04 == 3)
    {
        string_widget.enabled = 1;
        numbers[0].enabled = 1;
        numbers[1].enabled = 1;
        numbers[2].enabled = 1;
        numbers[3].enabled = 1;
        numbers[4].enabled = 1;
        array_text[0].enabled = 1;
        array_text[1].enabled = 1;
        second_text.enabled = 1;

        if (record->sealed_flag == 1)
        {
            third_text.enabled = 1;
        }
        else
        {
            third_text.enabled = 0;
        }

        fourth_text.enabled = 0;
    }
    else
    {
        string_widget.enabled = 0;
        numbers[0].enabled = 0;
        numbers[1].enabled = 0;
        numbers[2].enabled = 0;
        numbers[3].enabled = 0;
        numbers[4].enabled = 0;
        array_text[0].enabled = 0;
        array_text[1].enabled = 0;
        second_text.enabled = 0;
        third_text.enabled = 0;
        fourth_text.enabled = 1;
    }
}

/**
 * @brief Set the flag byte at offset 0x3D on every widget of the row.
 * @param unused Owning list; unused.
 * @param value Flag value.
 */
void CardFileRow::func_0034D880(void* unused, u8 value)
{
    panel.enabled = value;
    first_text.enabled = value;
    string_widget.enabled = value;
    numbers[0].enabled = value;
    numbers[1].enabled = value;
    numbers[2].enabled = value;
    numbers[3].enabled = value;
    numbers[4].enabled = value;
    array_text[0].enabled = value;
    array_text[1].enabled = value;
    second_text.enabled = value;
    fourth_text.enabled = value;
    third_text.enabled = value;
}

/** @brief Construct the panel, text widgets, and numeric widgets for this row. */
CardFileRow::CardFileRow()
{
    unk04 = 6;
    unk05 = 0;
}

/** @brief Destroy the string widget and its drawing-widget base. */
inline LibStringLabel::~LibStringLabel()
{
}

/** @brief Destroy the numeric widget and its drawing-widget base. */
inline LibNumberWidget::~LibNumberWidget()
{
}

/**
 * @brief Run the window action and return status one.
 * @return One.
 */
u8 CardSlotEmptyWindow::on_cancel()
{
    on_confirm();
    return 1;
}

/**
 * @brief Restore the parent window, queue this window, and set the alternate window text key.
 * @return One.
 */
u8 CardSlotEmptyWindow::on_confirm()
{
    FieldMenuWindow::set_lists_visible(0, 0x7F);
    FieldMenuController* callbacks = g_menu_runtime->unk10->unk14;
    callbacks->set_focus_window(get_parent_window());
    static_cast<FieldMenuWindow*>(get_parent_window())->set_lists_visible(1, 0x7F);
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
    static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(9001);
    return 1;
}

/**
 * @brief Create the window frame, its panel, and its resource text.
 * @param associated Full resource source word.
 * @return Zero when either widget couldn't be allocated, otherwise one.
 */
s32 CardSlotEmptyWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 60.0f, 216.0f, 5);
    LibPanel* panel = new (0) LibPanel;
    unkac = new (0) LibTextWidget;

    if (panel == 0 || unkac == 0)
    {
        return 0;
    }

    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 552.0f, 112.0f, 88.0f);
    panels.append(panel);
    lib_container_attach_widget(window_container, panel);
    lib_text_init_resource_rectangle(unkac, static_cast<s32>(associated), 0x535, 0, 20.0f, 20.0f, 0.0f, 0.0f);
    lib_container_attach_widget(window_container, unkac);
    texts.append(unkac);
    return 1;
}

/** @brief Destroy the window. */
CardSlotEmptyWindow::~CardSlotEmptyWindow()
{
}

/**
 * @brief Run the window action and return status one.
 * @return One.
 */
u8 CardErrorWindow::on_cancel()
{
    on_confirm();
    return 1;
}

/**
 * @brief Restore the parent window, queue this window, and set the alternate window text key.
 * @return One.
 */
u8 CardErrorWindow::on_confirm()
{
    set_lists_visible(0, 0x7F);
    FieldMenuController* callbacks = g_menu_runtime->unk10->unk14;
    callbacks->set_focus_window(get_parent_window());
    static_cast<FieldMenuWindow*>(get_parent_window())->set_lists_visible(1, 0x7F);
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
    static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(9001);
    return 1;
}

/**
 * @brief Create the window frame, its panel, and its resource text.
 * @param associated Full resource source word.
 * @return Zero when either widget couldn't be allocated, otherwise one.
 */
s32 CardErrorWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 56.0f, 220.0f, 16);
    LibPanel* panel = new (0) LibPanel;
    LibTextWidget* text = new (0) LibTextWidget;

    if (panel == 0 || text == 0)
    {
        return 0;
    }

    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 528.0f, 144.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    panels.append(panel);
    lib_text_init_resource_rectangle(text, static_cast<s32>(associated), 0x50F, 0, 20.0f, 20.0f, 0.0f, 0.0f);
    lib_container_attach_widget(window_container, text);
    texts.append(text);
    return 1;
}

/** @brief Destroy the window. */
CardErrorWindow::~CardErrorWindow()
{
}

/** @brief Open the save window for the selected slot and restart the card handler with the slot and card kind. */
void CardVerifyWindow::func_0034E230()
{
    CardSavingWindow* window = new (0) CardSavingWindow;

    if (window == 0)
    {
        return;
    }

    window->create_widgets(get_resource_slot());
    window->set_parent_window(get_parent_window());
    g_menu_runtime->unk10->unk14->add_child(window);
    g_menu_runtime->unk10->unk14->set_focus_window(window);
    static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x232C);

    if (unka8 != 0)
    {
        unka8->unk18->save_packed = 0;
        set_save_number(unka8->unk18, slot, kind);
        unka8->unk48 = unkd0;
        unka8->func_0035AF60(0x40);
        unka8->func_0035ADA0(0, 1);
    }
}

/**
 * @brief Open the result window for the selected card slot, close the slot list for card kinds two to four and close this window.
 * @return Zero when the result window couldn't be allocated, otherwise one.
 */
s32 CardVerifyWindow::func_0034E3B0()
{
    CardSlotEmptyWindow* window = new (0) CardSlotEmptyWindow;

    if (window == 0)
    {
        return 0;
    }

    s16 selected = unka8->selected;
    window->create_widgets(get_resource_slot());
    window->unka8 = selected;

    if (window->unkac != 0)
    {
        switch (window->unka8)
        {
        case 0:
            lib_text_set_resource(window->unkac, window->get_resource_slot(), 0x535, 0);
            break;
        case 1:
            lib_text_set_resource(window->unkac, window->get_resource_slot(), 0x536, 0);
            break;
        }

        static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x232E);
    }

    window->set_parent_window(static_cast<FieldMenuWindow*>(get_parent_window())->get_parent_window());
    g_menu_runtime->unk10->unk14->set_focus_window(window);
    g_menu_runtime->unk10->unk14->add_child(window);
    static_cast<FieldMenuWindow*>(get_parent_window())->set_lists_visible(0, 0x7F);

    switch (kind)
    {
    case 2:
    case 3:
    {
        // TODO: the parent could be CardLoadListWindow as well; both keep their slot list at 0xB0.
        CardSaveListWindow* parent = static_cast<CardSaveListWindow*>(get_parent_window());

        if (parent->list != 0)
        {
            parent->list->visible = 0;
            static_cast<LibCallbackTransform&>(*parent->list).destroy();
            parent->list = 0;
        }

        break;
    }
    case 4:
    {
        CardSaveListWindow* parent = static_cast<CardSaveListWindow*>(get_parent_window());

        if (parent->list != 0)
        {
            parent->list->visible = 0;
            static_cast<LibCallbackTransform&>(*parent->list).destroy();
            parent->list = 0;
        }

        break;
    }
    }

    FieldMenuManager* manager = reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10);
    field_queue_window_removal(manager, static_cast<FieldMenuWindow*>(get_parent_window()));
    CardMenuController* controller = static_cast<CardMenuController*>(g_menu_runtime->unk10->unk14);

    if (controller != 0)
    {
        controller->unk44->set_visible(0);
    }

    set_lists_visible(0, 0x7F);
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
    return 1;
}

/** @brief Once this is the focused window, recolour the choices for the grid's cursor and finish when the card handler is done. */
void CardVerifyWindow::update()
{
    if (g_menu_runtime->unk10->unk14->get_focus_window() != this)
    {
        return;
    }

    if (unka8 == 0)
    {
        return;
    }

    switch (grid->selected)
    {
    case 0:
        first_text->set_tint(0x288080);
        second_text->set_tint(0x808080);

        if (marker != 0)
        {
            marker->set_underline_target(first_text);
        }

        break;
    case 1:
        first_text->set_tint(0x808080);
        second_text->set_tint(0x288080);

        if (marker != 0)
        {
            marker->set_underline_target(second_text);
        }

        break;
    default:
        first_text->set_tint(0x808080);
        second_text->set_tint(0x808080);
        break;
    }

    if (unka8->unk38 == 1)
    {
        unkdc = 1;
        func_0034E3B0();
    }
}

/** @brief Move the grid in direction two. */
void CardVerifyWindow::on_right_repeat()
{
    if (grid->process_direction(2) != 1)
    {
        return;
    }
}

/** @brief Move the grid in direction three. */
void CardVerifyWindow::on_left_repeat()
{
    if (grid->process_direction(3) != 1)
    {
        return;
    }
}

/**
 * @brief Close the window, restore its parent and set the alternate window's text unless input is locked.
 * @return Zero while locked, otherwise two.
 */
u8 CardVerifyWindow::on_cancel()
{
    if (unkdc == 1)
    {
        return 0;
    }

    set_lists_visible(0, 0x7F);
    FieldMenuController* callbacks = g_menu_runtime->unk10->unk14;
    callbacks->set_focus_window(get_parent_window());
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
    static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x232B);
    unka8->func_0035ADA0(0, 1);
    return 2;
}

/** @brief Start with no card handler and the runtime's controller. */
inline CardLoadingWindow::CardLoadingWindow() : unka8(0), unkac(0)
{
    unkac = static_cast<CardMenuController*>(g_menu_runtime->unk10->unk14);
}

/**
 * @brief On the first choice act for the window's mode and restart the card handler, otherwise act like func_slotb4.
 * @return Zero without a handler or while locked, two when func_slotb4 handled it, otherwise one.
 */
u8 CardVerifyWindow::on_confirm()
{
    if (unka8 == 0)
    {
        return 0;
    }

    if (unkdc == 1)
    {
        return 0;
    }

    s32 result = 0;

    if (grid->selected == 0)
    {
        switch (mode)
        {
        case 0:
            func_0034E230();
            break;
        case 1:
        {
            CardLoadingWindow* window = new (0) CardLoadingWindow;

            if (window == 0)
            {
                break;
            }

            window->create_widgets(get_resource_slot());
            window->set_parent_window(get_parent_window());
            g_menu_runtime->unk10->unk14->add_child(window);
            g_menu_runtime->unk10->unk14->set_focus_window(window);
            static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x232D);

            if (unka8 != 0)
            {
                select_within_limit(unka8->unk18, slot);
                unka8->unk18->load_requested = 0;
                unka8->func_0035AF60(0x30);
                unka8->func_0035ADA0(0, 1);
            }

            break;
        }
        }

        set_lists_visible(0, 0x7F);
        field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
    }
    else
    {
        result = on_cancel();
    }

    unka8->func_0035ADA0(0, 1);
    u8 status;

    if (static_cast<u8>(result) == 0)
    {
        status = 1;
    }
    else
    {
        status = 2;
    }

    return status;
}

/**
 * @brief Create the panels, texts and the choice grid.
 * @param associated Full resource source word.
 * @return One on success.
 */
s32 CardVerifyWindow::func_slotf8(u32 associated)
{
    unka8 = reinterpret_cast<CardTask*>(g_menu_runtime->unk10->unk14->get_card_task());

    if (mode == 5 || kind == 5 || unka8 == 0)
    {
        return 0;
    }

    FieldMenuWindow::create_container(associated, 160.0f, 160.0f, 15);
    LibPanel* header = new (0) LibPanel;
    LibPanel* panel = new (0) LibPanel;
    LibTextWidget* title = new (0) LibTextWidget;
    LibTextWidget* message = new (0) LibTextWidget;
    first_text = new (0) LibTextWidget;
    second_text = new (0) LibTextWidget;
    grid = new (0) FieldGridSelector;

    if (header == 0 || panel == 0 || title == 0 || message == 0 || first_text == 0 || second_text == 0 || grid == 0)
    {
        return 0;
    }

    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 320.0f, 216.0f, 88.0f);
    panels.append(panel);
    lib_container_attach_widget(window_container, panel);
    lib_panel_init_rectangle(header, 0, 0.0f, 0.0f, 320.0f, 56.0f, 88.0f);
    lib_panel_set_colors(header, &colors);
    panels.append(header);
    lib_container_attach_widget(window_container, header);

    switch (mode)
    {
    case 0:
        title->init_resource_rectangle(0.0f, 16.0f, 320.0f, 24.0f, associated, 0x52D, 1);
        title->set_horizontal_align(1);
        break;
    case 1:
        title->init_resource_rectangle(0.0f, 16.0f, 320.0f, 24.0f, associated, 0x52E, 1);
        title->set_horizontal_align(1);
        break;
    }

    lib_container_attach_widget(window_container, title);
    texts.append(title);
    unkd0 = 0;

    switch (kind)
    {
    case 2:
        message->init_resource_rectangle(0.0f, 80.0f, 320.0f, 24.0f, associated, 0x52A, 0);
        message->set_horizontal_align(1);
        unkd0 = 1;
        break;
    case 3:
        message->init_resource_rectangle(80.0f, 72.0f, 0.0f, 0.0f, associated, 0x52B, 0);
        break;
    case 4:
        message->init_resource_rectangle(0.0f, 80.0f, 320.0f, 24.0f, associated, 0x52C, 0);
        message->set_horizontal_align(1);
        break;
    }

    lib_container_attach_widget(window_container, message);
    texts.append(message);
    first_text->init_resource_rectangle(84.0f, 168.0f, 0.0f, 0.0f, associated, 0x52F, 0);
    second_text->init_resource_rectangle(196.0f, 168.0f, 0.0f, 0.0f, associated, 0x530, 0);
    lib_container_attach_widget(window_container, first_text);
    texts.append(first_text);
    first_text->set_tint(0x808080);
    lib_container_attach_widget(window_container, second_text);
    texts.append(second_text);
    // TODO: the game tints first_text a second time here; second_text was probably meant
    first_text->set_tint(0x808080);
    grid->set_grid_dimensions(2, 1);
    grid->set_grid_spacing(112.0f, 0.0f);
    grid->layout = 0;
    grid->position_grid(1, 244.0f, 328.0f);
    grids.append(grid);
    marker = new (0) FieldTextUnderline;
    marker->init_text_underline(second_text, 0x288080);
    lib_container_attach_widget(window_container, marker);
    static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x2337);
    return 1;
}

/**
 * @brief Check whether a kind value is one of the card kinds two to four.
 * @param kind Kind value.
 * @return One for kinds two to four, otherwise zero.
 */
static inline u8 cmc_is_card_kind(s8 kind)
{
    switch (kind)
    {
    case 2:
    case 3:
    case 4:
        return 1;
    }

    return 0;
}

/**
 * @brief Store the mode and card kind, then create the window.
 * @param associated Full resource source word.
 * @param mode Window mode.
 * @param kind Card kind; anything outside two to four becomes five.
 * @return func_slotf8's result.
 */
s32 CardVerifyWindow::create_widgets(u32 associated, u8 mode, s8 kind)
{
    this->mode = mode;

    if (cmc_is_card_kind(kind) == 1)
    {
        this->kind = kind;
    }
    else
    {
        this->kind = 5;
    }

    return func_slotf8(associated);
}

/** @brief Clear the window's state and set its default mode, card kind and colours. */
void CardVerifyWindow::func_0034F310()
{
    unka8 = 0;
    grid = 0;
    mode = 1;
    unkb2 = -1;
    slot = -1;
    kind = 5;
    first_text = 0;
    second_text = 0;
    colors.values[0] = 0x101080;
    colors.values[1] = 0x101080;
    colors.values[2] = 0x101080;
    colors.values[3] = 0x101080;
    unkd0 = 0;
    unkd4 = 0;
    marker = 0;
    unkdc = 0;
}

/** @brief Destroy the window. */
CardVerifyWindow::~CardVerifyWindow()
{
}

/**
 * @brief Release nested window displays and unregister the window.
 */
void CmcClass189C20::destroy_window()
{
    FieldMenuWindow::destroy_window();
}

/**
 * @brief Hide the eight displays, then show one per nonzero code in a save entry's code list.
 * @param codes Eight resource codes; zero entries are skipped.
 * @param show Zero to only hide the displays.
 * @return Zero when showing without a code list, otherwise one.
 */
s32 CmcClass189C20::func_0034F3F0(const u8* codes, u8 show)
{
    for (s32 index = 0; index < 8; index++)
    {
        if (displays[index] != 0)
        {
            displays[index]->visible = 0;
        }
    }

    if (show == 0)
    {
        return 1;
    }

    if (codes == 0)
    {
        return 0;
    }

    s32 code_index;
    s32 shown;

    for (code_index = 0, shown = 0; shown < 8; code_index++)
    {
        if (code_index == 8)
        {
            break;
        }

        s32 code = codes[code_index];

        if (code != 0)
        {
            void* allocation;

            if (code < 0x10)
            {
                allocation = field_get_aligned_allocation(g_menu_runtime->slots, code);
            }
            else
            {
                code = static_cast<u8>(code + 0x20);
                allocation = field_get_aligned_allocation(g_menu_runtime->slots, code);
            }

            FieldResourceRecord* record = static_cast<FieldResourceRecord*>(field_get_builtin_resource_data(g_menu_runtime->slots, static_cast<u8>(code)));
            displays[shown]->replace_image(allocation, record, code);
            displays[shown]->visible = 1;
            shown++;
        }
    }

    return 1;
}

/**
 * @brief Create the eight option resource displays in a row and the resource text below them.
 * @param associated Full resource source word.
 * @return One.
 */
s32 CmcClass189C20::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 40.0f, 76.0f, 17);
    void* allocation = field_get_aligned_allocation(g_menu_runtime->slots, 1);
    FieldResourceRecord* record = static_cast<FieldResourceRecord*>(field_get_builtin_resource_data(g_menu_runtime->slots, 1));

    for (s32 index = 0; index < 8; index++)
    {
        displays[index] = new (0) ItemCreationOptionResourceDisplay;
        displays[index]->image_buffer = allocation;
        displays[index]->image_slot = 1;
        displays[index]->init_image_display(72.0f * index - 8.0f, 326.0f, record);
        displays[index]->visible = 0;
        lib_container_attach_widget(window_container, displays[index]);
    }

    unkc8 = new (0) LibTextWidget;
    lib_text_init_resource_rectangle(unkc8, static_cast<s32>(associated), 0x510, 0, 128.0f, 480.0f, 0.0f, 0.0f);
    lib_container_attach_widget(window_container, unkc8);
    unkc8->visible = 0;
    return 1;
}

/** @brief Release the widget storage and destroy its base. */
LibImageWidget::~LibImageWidget()
{
}

/** @brief Destroy the window. */
CmcClass189C20::~CmcClass189C20()
{
}

/** @brief Close the slot list and this window and open the result window for the selected card slot. */
void CardSaveListWindow::func_0034F830()
{
    if (list != 0)
    {
        list->visible = 0;
        static_cast<LibCallbackTransform&>(*list).destroy();
        list = 0;
    }

    set_lists_visible(0, 0x7F);
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
    static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x232E);
    CardSlotEmptyWindow* window = new (0) CardSlotEmptyWindow;

    if (window == 0)
    {
        return;
    }

    window->create_widgets(get_resource_slot());
    window->set_parent_window(get_parent_window());
    window->unka8 = unkac->selected;

    if (window->unkac != 0)
    {
        switch (window->unka8)
        {
        case 0:
            lib_text_set_resource(window->unkac, window->get_resource_slot(), 0x535, 0);
            break;
        case 1:
            lib_text_set_resource(window->unkac, window->get_resource_slot(), 0x536, 0);
            break;
        }

        static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x232E);
    }

    g_menu_runtime->unk10->unk14->set_focus_window(window);
    g_menu_runtime->unk10->unk14->add_child(window);

    if (unka8 != 0 && unka8->unk44 != 0)
    {
        unka8->unk44->set_visible(0);
    }

    unkb6 = 3;
    unkc0 = 1;
}

/** @brief Once this is the focused window, follow the memory card handler's progress. */
void CardSaveListWindow::update()
{
    if (g_menu_runtime->unk10->unk14->get_focus_window() != this)
    {
        return;
    }

    if (unkb6 == 3)
    {
        return;
    }

    if (unkc1 != 0)
    {
        if (list != 0)
        {
            list->cancel();
        }

        unkc1 = 0;
    }

    if (unkac->unk38 == 1 && unkc0 == 0)
    {
        func_0034F830();
        return;
    }

    switch (unkb6)
    {
    case 0:
        break;
    case 1:
    {
        if (list == 0)
        {
            unkb6 = 3;
            break;
        }

        u8 state;
        s32 position = list->cursor();
        s32 index = position - 1;

        if (unkbc != index && list->unk5d5 != 0)
        {
            CmcClass189C20* codes = static_cast<CmcClass189C20*>(unkb8);

            if (codes != 0 && list != 0)
            {
                CmcRowRecord* record = list->entry(static_cast<u16>(index));

                if (record != 0)
                {
                    codes->func_0034F3F0(record->codes, 1);
                }
                else
                {
                    codes->func_0034F3F0(0, 0);
                }
            }

            unkbc = index;
        }

        bool idle = list->in_state(0);

        if (idle)
        {
            if (list->chosen_entry > 0)
            {
                CardListRow* row = static_cast<CardListRow*>(list->rows[static_cast<u16>(static_cast<u16>(index) - static_cast<u16>(list->top_row))]);
                state = 6;

                if (row != 0)
                {
                    state = row->unk04;
                }

                switch (state)
                {
                case 5:
                case 6:
                    resident_sound_play(g_sound, 3, 0, 0, 0x7F, 0x40, 0);
                    list->cancel();
                    break;
                case 3:
                case 2:
                {
                    resident_sound_play(g_sound, 1, 0, 0, 0x7F, 0x40, 0);
                    unkc1 = 1;

                    if (unkac->func_0035AF80() == 0)
                    {
                        CardFormatPromptWindow* window = new (0) CardFormatPromptWindow;

                        if (window == 0)
                        {
                            break;
                        }

                        window->unkb8 = position;
                        window->create_widgets(get_resource_slot());
                        window->set_parent_window(this);
                        g_menu_runtime->unk10->unk14->set_focus_window(window);
                        g_menu_runtime->unk10->unk14->add_child(window);
                        static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x2337);
                        unkac->func_0035ADA0(0, 1);
                        break;
                    }

                    CardVerifyWindow* window = new (0) CardVerifyWindow;
                    u8 created;

                    // TODO: the cast stops the compare reusing the switch's value
                    if (static_cast<u8>(state) == 2)
                    {
                        created = window->create_widgets(get_resource_slot(), 0, 2);
                        window->slot = position;
                    }
                    else
                    {
                        created = window->create_widgets(get_resource_slot(), 0, 3);
                        window->slot = position;
                    }

                    if (window != 0 && created != 0)
                    {
                        window->set_parent_window(this);
                        g_menu_runtime->unk10->unk14->add_child(window);
                        g_menu_runtime->unk10->unk14->set_focus_window(window);
                    }

                    break;
                }
                }
            }
            else
            {
                list->visible = 0;
                static_cast<LibCallbackTransform&>(*list).destroy();
                list = 0;
                unkb6 = 2;
            }
        }

        break;
    }
    case 2:
        if (unkb8 != 0)
        {
            unkb8->set_visible(0);
        }

        unka8->unk4c->unkD5 = 0;
        static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x2329);
        static_cast<FieldMenuWindow*>(get_parent_window())->set_lists_visible(1, 0x7F);
        FieldMenuController* callbacks = g_menu_runtime->unk10->unk14;
        callbacks->set_focus_window(get_parent_window());
        field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
        unkb6 = 3;
        break;
    case 3:
        break;
    }
}

/**
 * @brief Create the save slot list for the card handler, show the controller's slot window and open the frame.
 * @param associated Full resource source word.
 * @return Zero when something is missing or the list already exists, otherwise one.
 */
s32 CardSaveListWindow::create_widgets(u32 associated)
{
    unka8 = static_cast<CardMenuController*>(g_menu_runtime->unk10->unk14);

    if (unka8 == 0)
    {
        return 0;
    }

    unkac = reinterpret_cast<CardTask*>(g_menu_runtime->unk10->unk14->get_card_task());

    if (unkac == 0)
    {
        return 0;
    }

    if (unkb4 < 0)
    {
        return 0;
    }

    unkb8 = unka8->unk44;

    if (unkb8 != 0)
    {
        unkb8->set_visible(1);
    }

    if (unkb6 == 0 && list == 0)
    {
        list = new (0) CardFileList(unkac);
        list->unk4c2 = 1;
        list->set_slot_limit(unkb4, unkc2);
        list->func_0034C5D0(associated, 0x2D, 0);
        lib_queue_display_object(g_field_runtime, list);
        unkb6 = 1;
    }
    else
    {
        return 0;
    }

    FieldMenuWindow::create_container(associated, 64.0f, 64.0f, 20);
    return 1;
}

/** @brief Destroy the window. */
CardSaveListWindow::~CardSaveListWindow()
{
}

/** @brief Close the slot list and this window and open the result window for the selected card slot. */
void CardLoadListWindow::func_00350260()
{
    if (list != 0)
    {
        list->visible = 0;
        static_cast<LibCallbackTransform&>(*list).destroy();
        list = 0;
    }

    set_visible(0);
    set_lists_visible(0, 0x7F);
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
    static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x232E);

    if (unka8 != 0 && unka8->unk44 != 0)
    {
        unka8->unk44->set_visible(0);
    }

    CardSlotEmptyWindow* window = new (0) CardSlotEmptyWindow;

    if (window == 0)
    {
        return;
    }

    s16 selected = unkac->selected;
    window->create_widgets(get_resource_slot());
    window->unka8 = selected;

    if (window->unkac != 0)
    {
        switch (window->unka8)
        {
        case 0:
            lib_text_set_resource(window->unkac, window->get_resource_slot(), 0x535, 0);
            break;
        case 1:
            lib_text_set_resource(window->unkac, window->get_resource_slot(), 0x536, 0);
            break;
        }

        static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x232E);
    }

    window->set_parent_window(get_parent_window());
    g_menu_runtime->unk10->unk14->set_focus_window(window);
    g_menu_runtime->unk10->unk14->add_child(window);
    unkb6 = 3;
    unkc0 = 1;
}

/** @brief Once this is the focused window, follow the memory card handler's progress. */
void CardLoadListWindow::update()
{
    if (g_menu_runtime->unk10->unk14->get_focus_window() != this)
    {
        return;
    }

    if (unkb6 == 3)
    {
        return;
    }

    if (unkc1 != 0 && unkb6 == 1)
    {
        if (list != 0)
        {
            list->cancel();
        }

        unkc1 = 0;
    }

    if (unkac->unk38 == 1 && unkc0 == 0)
    {
        func_00350260();
        return;
    }

    switch (unkb6)
    {
    case 0:
        break;
    case 1:
    {
        if (list == 0)
        {
            unkb6 = 3;
            break;
        }

        s16 found;
        u8 state;
        s32 position = list->cursor();
        s32 index = position - 1;

        if (unkbc != index && list->unk5d5 != 0)
        {
            CmcClass189C20* codes = static_cast<CmcClass189C20*>(unkb8);

            if (codes != 0 && list != 0)
            {
                CmcRowRecord* record = list->entry(static_cast<u16>(index));

                if (record != 0)
                {
                    codes->func_0034F3F0(record->codes, 1);
                }
                else
                {
                    codes->func_0034F3F0(0, 0);
                }
            }

            unkbc = index;
        }

        bool idle = list->in_state(0);

        if (idle)
        {
            if (list->chosen_entry > 0)
            {
                CardListRow* row = static_cast<CardListRow*>(list->rows[static_cast<u16>(static_cast<u16>(index) - static_cast<u16>(list->top_row))]);
                state = 6;

                if (row != 0)
                {
                    state = row->unk04;
                }

                switch (state)
                {
                case 5:
                case 6:
                case 2:
                    resident_sound_play(g_sound, 3, 0, 0, 0x7F, 0x40, 0);
                    list->cancel();
                    break;
                case 3:
                {
                    resident_sound_play(g_sound, 1, 0, 0, 0x7F, 0x40, 0);
                    unkc1 = 1;
                    index = 0;
                    CardFileList* slots = list;
                    s32 wanted = static_cast<u16>(position);
                    s32 result = -1;

                    for (; index < 0x2D; index++)
                    {
                        if (slots->unk5a8[index] == wanted)
                        {
                            result = index;
                            break;
                        }
                    }

                    found = static_cast<s8>(result);

                    if (static_cast<u8>(state) == 3 && found != -1)
                    {
                        CardVerifyWindow* window = new (0) CardVerifyWindow;
                        u8 created = window->create_widgets(get_resource_slot(), 1, 4);

                        if (window != 0 && created != 0)
                        {
                            window->set_parent_window(this);
                            window->slot = found;
                            g_menu_runtime->unk10->unk14->add_child(window);
                            g_menu_runtime->unk10->unk14->set_focus_window(window);
                        }
                    }

                    break;
                }
                }
            }
            else
            {
                list->visible = 0;
                static_cast<LibCallbackTransform&>(*list).destroy();
                list = 0;
                unkb6 = 2;
            }
        }

        break;
    }
    case 2:
        if (unkb8 != 0)
        {
            unkb8->set_visible(0);
        }

        unka8->unk4c->unkD5 = 0;
        static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x2329);
        static_cast<FieldMenuWindow*>(get_parent_window())->set_lists_visible(1, 0x7F);
        FieldMenuController* callbacks = g_menu_runtime->unk10->unk14;
        callbacks->set_focus_window(get_parent_window());
        field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
        unkb6 = 3;
        break;
    case 3:
        break;
    }
}

/**
 * @brief Create the save slot list for the card handler, show the controller's slot window and open the frame.
 * @param associated Full resource source word.
 * @return Zero when something is missing or the list already exists, otherwise one.
 */
s32 CardLoadListWindow::create_widgets(u32 associated)
{
    unka8 = static_cast<CardMenuController*>(g_menu_runtime->unk10->unk14);

    if (unka8 == 0)
    {
        return 0;
    }

    unkac = reinterpret_cast<CardTask*>(g_menu_runtime->unk10->unk14->get_card_task());

    if (unkac == 0)
    {
        return 0;
    }

    if (unkb4 < 0)
    {
        return 0;
    }

    unkb8 = unka8->unk44;

    if (unkb8 != 0)
    {
        unkb8->set_visible(1);
    }

    if (unkb6 == 0 && list == 0)
    {
        list = new (0) CardFileList(unkac);
        list->unk4c2 = 0;
        list->set_slot_limit(unkb4, unkc2);
        list->func_0034C5D0(associated, 0x2D, 0);
        lib_queue_display_object(g_field_runtime, list);
        unkb6 = 1;
    }
    else
    {
        return 0;
    }

    FieldMenuWindow::create_container(associated, 64.0f, 64.0f, 20);
    return 1;
}

/** @brief Destroy the window. */
CardLoadListWindow::~CardLoadListWindow()
{
}

/**
 * @brief Run the window action and return status one.
 * @return One.
 */
u8 CardNoDataWindow::on_cancel()
{
    on_confirm();
    return 1;
}

/**
 * @brief Restore the parent window, queue this window, and set the alternate window text key.
 * @return One.
 */
u8 CardNoDataWindow::on_confirm()
{
    static_cast<FieldMenuWindow*>(get_parent_window())->set_lists_visible(1, 0x7F);
    FieldMenuController* callbacks = g_menu_runtime->unk10->unk14;
    callbacks->set_focus_window(get_parent_window());
    FieldMenuWindow::set_lists_visible(0, 0x7F);
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
    static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(9001);
    return 1;
}

/**
 * @brief Create the window frame, its panel, and its resource text.
 * @param associated Full resource source word.
 * @return Zero when either widget couldn't be allocated, otherwise one.
 */
s32 CardNoDataWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 48.0f, 200.0f, 16);
    LibPanel* panel = new (0) LibPanel;
    LibTextWidget* text = new (0) LibTextWidget;

    if (panel == 0 || text == 0)
    {
        return 0;
    }

    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 532.0f, 102.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    lib_text_init_resource_rectangle(text, static_cast<s32>(associated), 0x527, 0, 16.0f, 18.0f, 0.0f, 0.0f);
    lib_container_attach_widget(window_container, text);
    return 1;
}

/** @brief Destroy the window. */
CardNoDataWindow::~CardNoDataWindow()
{
}

/**
 * @brief Run the window action and return status one.
 * @return One.
 */
u8 CardLoadFailedWindow::on_cancel()
{
    on_confirm();
    return 1;
}

/**
 * @brief Restore the parent window, queue this window, and set the alternate window text key.
 * @return One.
 */
u8 CardLoadFailedWindow::on_confirm()
{
    static_cast<FieldMenuWindow*>(get_parent_window())->set_lists_visible(1, 0x7F);
    FieldMenuController* callbacks = g_menu_runtime->unk10->unk14;
    callbacks->set_focus_window(get_parent_window());
    FieldMenuWindow::set_lists_visible(0, 0x7F);
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
    static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(9001);
    return 1;
}

/**
 * @brief Create the window frame, its panel, and its resource text.
 * @param associated Full resource source word.
 * @return Zero when either widget couldn't be allocated, otherwise one.
 */
s32 CardLoadFailedWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 60.0f, 216.0f, 16);
    LibPanel* panel = new (0) LibPanel;
    LibTextWidget* text = new (0) LibTextWidget;

    if (panel == 0 || text == 0)
    {
        return 0;
    }

    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 520.0f, 120.0f, 88.0f);
    panels.append(panel);
    lib_container_attach_widget(window_container, panel);
    lib_text_init_resource_rectangle(text, static_cast<s32>(associated), 0x511, 0, 24.0f, 24.0f, 0.0f, 0.0f);
    lib_container_attach_widget(window_container, text);
    texts.append(text);
    return 1;
}

/** @brief Destroy the window. */
CardLoadFailedWindow::~CardLoadFailedWindow()
{
}

/**
 * @brief Run the window action and return status one.
 * @return One.
 */
u8 CardLoadedWindow::on_cancel()
{
    on_confirm();
    return 1;
}

/**
 * @brief Close this window, then either finish the card menu or reopen the slot window's request after closing the parent's slot list.
 * @return One.
 */
u8 CardLoadedWindow::on_confirm()
{
    FieldMenuWindow::set_lists_visible(0, 0x7F);
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
    static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x2335);

    if (unka8->unk54 == 0)
    {
        // TODO: the parent could be CardLoadListWindow as well; both keep their slot list at 0xB0.
        CardSaveListWindow* parent = static_cast<CardSaveListWindow*>(get_parent_window());

        if (parent->list != 0)
        {
            parent->list->visible = 0;
            static_cast<LibCallbackTransform&>(*parent->list).destroy();
            parent->list = 0;
        }

        parent->set_input_locked(1);
        parent->set_state(0xFF, 0x40);
        parent->set_visible(0);
        parent->unkb6 = 3;
        g_menu_runtime->unk10->unk14->set_focus_window(parent);
        CardMenuController* controller = unka8;

        if (controller != 0)
        {
            if (controller->unk50 == 0)
            {
                controller->func_003583B0();
            }
            else
            {
                start_screen_transition(field_display(), 0, 0, 0x80000000, 0, 0, 0, 10.0f, 0.0f, 0.0f);
                FieldColorTransition* transition;
                (transition = field_display()->effects.transition)->depth = g_screen_overlay_depth;
                transition->draw_bucket_default = 10;
                CmcMenuState* menu = g_menu_runtime->unk0c;
                menu->unk9d = 0;
                menu->unk9e = 1;
            }
        }
    }
    else
    {
        // TODO: the parent could be CardLoadListWindow as well; both keep their slot list at 0xB0.
        CardSaveListWindow* parent = static_cast<CardSaveListWindow*>(get_parent_window());

        if (parent->list != 0)
        {
            parent->list->visible = 0;
            static_cast<LibCallbackTransform&>(*parent->list).destroy();
            parent->list = 0;
        }

        parent->set_visible(0);
        parent->unkb6 = 3;
        static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x2332);
        unka8->dispatch_window_request();
    }

    if (unka8 != 0 && unka8->unk4c != 0)
    {
        CardMessageWindow* display = unka8->unk4c;

        if (display->unkAc != 0)
        {
            display->unkAc->visible = 0;
        }

        if (display->unkB0 != 0)
        {
            display->unkB0->visible = 0;
        }

        if (display->unkD0 != 0)
        {
            display->unkD0->visible = 0;
        }
    }

    return 1;
}

/**
 * @brief Create the window frame, its panel, and its resource text.
 * @param associated Full resource source word.
 * @return Zero when a required object is missing, otherwise one.
 */
s32 CardLoadedWindow::create_widgets(u32 associated)
{
    unka8 = static_cast<CardMenuController*>(g_menu_runtime->unk10->unk14);
    unkac = reinterpret_cast<void*>(g_menu_runtime->unk10->unk14->get_save_data());

    if (unkac == 0 || unka8 == 0)
    {
        return 0;
    }

    FieldMenuWindow::create_container(associated, 168.0f, 236.0f, 16);
    LibPanel* panel = new (0) LibPanel;
    LibTextWidget* text = new (0) LibTextWidget;

    if (panel == 0 || text == 0)
    {
        return 0;
    }

    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 304.0f, 76.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    panels.append(panel);
    lib_text_init_resource_rectangle(text, static_cast<s32>(associated), 0x2341, 0, 0.0f, 24.0f, 304.0f, 24.0f);
    text->set_horizontal_align(1);
    lib_container_attach_widget(window_container, text);
    texts.append(text);
    return 1;
}

/** @brief Destroy the window and its Field parent. */
CardLoadedWindow::~CardLoadedWindow()
{
}

/**
 * @brief Run the window action and return status one.
 * @return One.
 */
u8 CardSaveFailedWindow::on_cancel()
{
    on_confirm();
    return 1;
}

/**
 * @brief Restore the parent window, queue this window, and set the alternate window text key.
 * @return One.
 */
u8 CardSaveFailedWindow::on_confirm()
{
    static_cast<FieldMenuWindow*>(get_parent_window())->set_lists_visible(1, 0x7F);
    FieldMenuController* callbacks = g_menu_runtime->unk10->unk14;
    callbacks->set_focus_window(get_parent_window());
    FieldMenuWindow::set_lists_visible(0, 0x7F);
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
    static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(9001);
    return 1;
}

/**
 * @brief Create the window frame, its panel, and its resource text.
 * @param associated Full resource source word.
 * @return Zero when either widget couldn't be allocated, otherwise one.
 */
s32 CardSaveFailedWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 60.0f, 216.0f, 16);
    LibPanel* panel = new (0) LibPanel;
    LibTextWidget* text = new (0) LibTextWidget;

    if (panel == 0 || text == 0)
    {
        return 0;
    }

    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 520.0f, 120.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    panels.append(panel);
    lib_text_init_resource_rectangle(text, static_cast<s32>(associated), 0x510, 0, 24.0f, 24.0f, 0.0f, 0.0f);
    lib_container_attach_widget(window_container, text);
    texts.append(text);
    return 1;
}

/** @brief Destroy the window. */
CardSaveFailedWindow::~CardSaveFailedWindow()
{
}

/** @brief Open the result window for the selected card slot, then close the slot list and its window and this window. */
void CardSavedWindow::func_003519B0()
{
    FieldMenuController* callbacks = g_menu_runtime->unk10->unk14;

    if (callbacks != 0)
    {
        CardSlotEmptyWindow* window = new (0) CardSlotEmptyWindow;

        if (window != 0)
        {
            window->create_widgets(get_resource_slot());
            window->unka8 = reinterpret_cast<CardTask*>(callbacks->get_card_task())->selected;

            if (window->unkac != 0)
            {
                switch (window->unka8)
                {
                case 0:
                    lib_text_set_resource(window->unkac, window->get_resource_slot(), 0x535, 0);
                    break;
                case 1:
                    lib_text_set_resource(window->unkac, window->get_resource_slot(), 0x536, 0);
                    break;
                }

                static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x232E);
            }

            window->set_parent_window(static_cast<FieldMenuWindow*>(get_parent_window())->get_parent_window());
            g_menu_runtime->unk10->unk14->add_child(window);
            static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x232E);
            g_menu_runtime->unk10->unk14->set_focus_window(window);
        }
    }

    // TODO: the parent could be CardLoadListWindow as well; both keep their slot list at 0xB0.
    CardSaveListWindow* parent = static_cast<CardSaveListWindow*>(get_parent_window());

    if (parent->unkb8 != 0)
    {
        parent->unkb8->set_visible(0);
    }

    if (parent->list != 0)
    {
        parent->list->visible = 0;
        static_cast<LibCallbackTransform&>(*parent->list).destroy();
        parent->list = 0;
    }

    static_cast<FieldMenuWindow*>(get_parent_window())->set_lists_visible(0, 0x7F);
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), parent);
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
}

/** @brief Once this is the focused window and the card handler finished, lock the window and finish it. */
void CardSavedWindow::update()
{
    if (g_menu_runtime->unk10->unk14->get_focus_window() != this)
    {
        return;
    }

    if (reinterpret_cast<CardTask*>(g_menu_runtime->unk10->unk14->get_card_task())->unk38 == 1)
    {
        unkac = 1;
        func_003519B0();
        return;
    }
}

/**
 * @brief Run the window action when its guard byte is clear.
 * @return Zero when guarded, otherwise one after running the action.
 */
u8 CardSavedWindow::on_cancel()
{
    if (unkac != 0)
    {
        return 0;
    }

    on_confirm();
    return 1;
}

/**
 * @brief Unless locked, store the card's record back into the Field object, refresh the slot list, restore the parent, and close the parent too when the controller asks for it.
 * @return Zero while locked, otherwise one.
 */
u8 CardSavedWindow::on_confirm()
{
    if (unkac != 0)
    {
        return 0;
    }

    CardTask* card = reinterpret_cast<CardTask*>(g_menu_runtime->unk10->unk14->get_card_task());
    FieldSaveData* field = 0;

    if (card != 0)
    {
        field = card->unk18;
        card->func_0035ADA0(0, 1);
    }

    if (field != 0)
    {
        FieldSaveHeader* copy;
        FieldSaveHeader* record = field->file_header;

        if (record != 0)
        {
            is_header_valid(field, record);
            copy = new (0) FieldSaveHeader;
            memset_guess(copy, 0, 0x80);
            memcpy_guess(copy, record, 0x80);
            add_save_header(field, copy);
            field->clear_file_header();
            unka8->unk48 = get_header_count(field);
            // TODO: the parent could be CardLoadListWindow as well; both keep their slot list at 0xB0.
            static_cast<CardSaveListWindow*>(get_parent_window())->list->func_0034C460();
        }
    }

    FieldMenuController* callbacks = g_menu_runtime->unk10->unk14;
    callbacks->set_focus_window(get_parent_window());
    u8 closed = 0;

    if (unka8 != 0 && unka8->unk80 == 1)
    {
        // TODO: the parent could be CardLoadListWindow as well; both keep their slot list at 0xB0.
        CardSaveListWindow* parent = static_cast<CardSaveListWindow*>(get_parent_window());

        if (parent->list != 0)
        {
            parent->list->visible = 0;
            static_cast<LibCallbackTransform&>(*parent->list).destroy();
            parent->list = 0;
        }

        if (parent->unkb8 != 0)
        {
            parent->unkb8->set_visible(0);
        }

        parent->unka8->unk4c->unkD5 = 0;
        static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x2329);
        static_cast<FieldMenuWindow*>(parent->get_parent_window())->set_lists_visible(1, 0x7F);
        FieldMenuController* parent_callbacks = g_menu_runtime->unk10->unk14;
        parent_callbacks->set_focus_window(parent->get_parent_window());
        field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), parent);
        parent->unkb6 = 3;
        closed = 1;
    }

    FieldMenuWindow::set_lists_visible(0, 0x7F);
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);

    if (closed == 0)
    {
        static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x232B);
    }

    return 1;
}

/**
 * @brief Create the window frame, its panel, and its resource text.
 * @param associated Full resource source word.
 * @return Zero when a required object is missing, otherwise one.
 */
s32 CardSavedWindow::create_widgets(u32 associated)
{
    unka8 = static_cast<CardMenuController*>(g_menu_runtime->unk10->unk14);

    if (unka8 == 0)
    {
        return 0;
    }

    FieldMenuWindow::create_container(associated, 160.0f, 240.0f, 16);
    LibPanel* panel = new (0) LibPanel;
    LibTextWidget* text = new (0) LibTextWidget;

    if (panel == 0 || text == 0)
    {
        return 0;
    }

    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 320.0f, 72.0f, 88.0f);
    panels.append(panel);
    lib_container_attach_widget(window_container, panel);
    lib_text_init_resource_rectangle(text, static_cast<s32>(associated), 0x517, 0, 0.0f, 24.0f, 320.0f, 24.0f);
    text->set_horizontal_align(1);
    lib_container_attach_widget(window_container, text);
    texts.append(text);
    return 1;
}

/** @brief Destroy the window and its Field parent. */
CardSavedWindow::~CardSavedWindow()
{
}

/**
 * @brief Open the save result window, optionally closing the parent's slot list, and close this window.
 * @param close_parent One to close the parent window and its slot list and attach to the controller's slot window.
 * @return One.
 */
s32 CardLoadingWindow::func_00352230(u8 close_parent)
{
    CardLoadFailedWindow* window = new (0) CardLoadFailedWindow;
    CardMenuController* controller = static_cast<CardMenuController*>(g_menu_runtime->unk10->unk14);

    if (close_parent == 1)
    {
        // TODO: the parent could be CardLoadListWindow as well; both keep their slot list at 0xB0.
        CardSaveListWindow* parent = static_cast<CardSaveListWindow*>(get_parent_window());

        if (parent != 0)
        {
            if (parent->list != 0)
            {
                parent->list->visible = 0;
                static_cast<LibCallbackTransform&>(*parent->list).destroy();
                parent->list = 0;
            }

            parent->set_visible(0);
            parent->unkb6 = 3;
            field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), parent);
        }

        if (controller != 0)
        {
            window->set_parent_window(controller->unk7c);
        }
    }
    else
    {
        window->set_parent_window(get_parent_window());
    }

    FieldMenuWindow::set_lists_visible(0, 0x7F);
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
    window->create_widgets(get_resource_slot());
    g_menu_runtime->unk10->unk14->add_child(window);
    g_menu_runtime->unk10->unk14->set_focus_window(window);
    static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x2336);

    if (controller != 0)
    {
        controller->unk44->set_visible(0);
    }

    return 1;
}

/** @brief Once this is the focused window, act on the memory card handler's result. */
void CardLoadingWindow::update()
{
    if (g_menu_runtime->unk10->unk14->get_focus_window() != this)
    {
        return;
    }

    if (unka8 == 0)
    {
        return;
    }

    CardTask* card;
    s32 code;
    s32 result;
    s32 first;
    s32 second;
    u8 closing = unkac->get_unk50();

    if (unka8->unk38 == 1)
    {
        s32 first_result = unka8->unk58;
        s32 second_result = unka8->unk5c;

        if (first_result == -1)
        {
            func_00352230(1);
            return;
        }

        if (second_result == -1)
        {
            CardLoadedWindow* window = new (0) CardLoadedWindow;

            if (window != 0)
            {
                window->create_widgets(get_resource_slot());
                window->set_parent_window(get_parent_window());
                static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x2336);
                g_menu_runtime->unk10->unk14->add_child(window);
                g_menu_runtime->unk10->unk14->set_focus_window(window);
                FieldMenuWindow::set_lists_visible(0, 0x7F);
                field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
                CardMenuController* controller = static_cast<CardMenuController*>(g_menu_runtime->unk10->unk14);

                if (controller != 0)
                {
                    controller->unk44->set_visible(0);
                }
            }

            if (closing == 0)
            {
                unkac->unk54 = 0x75;
            }

            return;
        }
    }

    card = unka8;

    if (card->unk34 == 0)
    {
        return;
    }

    code = card->unk4c;
    result = card->unk30;
    first = card->unk58;
    second = card->get_unk5c();

    if (result == 0)
    {
        if (first == -1)
        {
            func_00352230(0);
            return;
        }

        CardLoadedWindow* window = new (0) CardLoadedWindow;

        if (window != 0)
        {
            window->create_widgets(get_resource_slot());
            window->set_parent_window(get_parent_window());
            static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x2336);
            g_menu_runtime->unk10->unk14->add_child(window);
            g_menu_runtime->unk10->unk14->set_focus_window(window);
            FieldMenuWindow::set_lists_visible(0, 0x7F);
            field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
            CardMenuController* controller = static_cast<CardMenuController*>(g_menu_runtime->unk10->unk14);

            if (controller != 0)
            {
                controller->unk44->set_visible(0);
            }
        }

        if (closing == 0)
        {
            request_error_window(code);
        }
    }
    else
    {
        if (first == -1)
        {
            func_00352230(1);
            return;
        }

            CardLoadedWindow* window = new (0) CardLoadedWindow;

            if (window != 0)
            {
                window->create_widgets(get_resource_slot());
                window->set_parent_window(get_parent_window());
                static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x2336);
                g_menu_runtime->unk10->unk14->add_child(window);
                g_menu_runtime->unk10->unk14->set_focus_window(window);
                FieldMenuWindow::set_lists_visible(0, 0x7F);
                field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
                CardMenuController* controller = static_cast<CardMenuController*>(g_menu_runtime->unk10->unk14);

                if (controller != 0)
                {
                    controller->unk44->set_visible(0);
                }
            }

        if (second == -1)
        {
            if (closing == 0)
            {
                unkac->unk54 = 0x75;
            }

            return;
        }

        if (closing == 0)
        {
            request_error_window(code);
        }

        return;
    }
}

/**
 * @brief Take the card handler, then create the frame, its panel and two resource texts.
 * @param associated Full resource source word.
 * @return Zero when the handler or a widget is missing, otherwise one.
 */
s32 CardLoadingWindow::create_widgets(u32 associated)
{
    unka8 = reinterpret_cast<CardTask*>(g_menu_runtime->unk10->unk14->get_card_task());

    if (unka8 == 0)
    {
        return 0;
    }

    FieldMenuWindow::create_container(associated, 60.0f, 188.0f, 16);
    LibPanel* panel = new (0) LibPanel;
    LibTextWidget* first = new (0) LibTextWidget;
    LibTextWidget* second = new (0) LibTextWidget;

    if (panel == 0 || first == 0 || second == 0)
    {
        return 0;
    }

    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 532.0f, 164.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    first->init_resource_rectangle(16.0f, 16.0f, 0.0f, 0.0f, static_cast<s32>(associated), 0x532, 0);
    second->init_resource_rectangle(16.0f, 42.0f, 0.0f, 0.0f, static_cast<s32>(associated), 0x545, 0);
    lib_container_attach_widget(window_container, first);
    lib_container_attach_widget(window_container, second);
    texts.append(first);
    texts.append(second);
    return 1;
}

/** @brief Destroy the window. */
CardLoadingWindow::~CardLoadingWindow()
{
}

/** @brief Open the save confirmation window under the controller's slot window, close the parent's slot list and this window. */
void CardSavingWindow::func_00352D40()
{
    CardSaveFailedWindow* window = new (0) CardSaveFailedWindow;
    window->create_widgets(get_resource_slot());
    CardMenuController* controller = static_cast<CardMenuController*>(g_menu_runtime->unk10->unk14);
    FieldMenuWindow* slots = 0;

    if (controller != 0)
    {
        slots = controller->unk7c;
        controller->unk44->set_visible(0);
    }

    window->set_parent_window(slots);
    g_menu_runtime->unk10->unk14->add_child(window);
    g_menu_runtime->unk10->unk14->set_focus_window(window);
    // TODO: the parent could be CardLoadListWindow as well; both keep their slot list at 0xB0.
    CardSaveListWindow* parent = static_cast<CardSaveListWindow*>(get_parent_window());

    if (parent != 0)
    {
        if (parent->list != 0)
        {
            parent->list->visible = 0;
            static_cast<LibCallbackTransform&>(*parent->list).destroy();
            parent->list = 0;
        }

        field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), parent);
    }

    lib_panel_detach(unkac);

    if (unkb0 != 0)
    {
        lib_object_detach_owner(unkb0);
        unkb0->destroy();
        unkb0 = 0;
    }

    FieldMenuWindow::set_lists_visible(0, 0x7F);
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
    static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x2336);
}

/** @brief Once this is the focused window, follow the memory card handler's progress. */
void CardSavingWindow::update()
{
    if (g_menu_runtime->unk10->unk14->get_focus_window() != this)
    {
        return;
    }

    if (unka8 == 0)
    {
        return;
    }

    s32 size = unka8->func_00359C20();

    if (size != 0 && unkc0 == 0)
    {
        unkbc = 150.0f + static_cast<float>(60.0 * (3.75 * (size / 512.0f) / 100.0));
        unkc0 = 1;
    }

    unkb4 += g_frame_ticks;

    if (!(unkb4 <= unkbc))
    {
        unkb4 = unkbc;
    }

    if (unka8->func_00359C10() == 0)
    {
        unkb0->func_00348520(static_cast<s32>(unkb4), static_cast<s32>(unkbc));
    }
    else
    {
        unkb0->func_00348520(static_cast<s32>(unkbc), static_cast<s32>(unkbc));
    }

    if (unka8->unk38 == 1)
    {
        func_00352D40();
        return;
    }

    if (unka8->unk34 == 0)
    {
        return;
    }

    if (unka8->unk30 == 0)
    {
        if (!(unkb4 <= unkbc))
        {
            unkb4 = unkbc;
        }

        unkb0->func_00348520(static_cast<s32>(unkbc), static_cast<s32>(unkbc));
        CardSavedWindow* window = new (0) CardSavedWindow;

        if (window == 0)
        {
            return;
        }

        window->create_widgets(get_resource_slot());
        window->set_parent_window(get_parent_window());
        g_menu_runtime->unk10->unk14->add_child(window);
        g_menu_runtime->unk10->unk14->set_focus_window(window);
        unka8->func_0035ADA0(0, 1);
        lib_panel_detach(unkac);

        if (unkb0 != 0)
        {
            lib_object_detach_owner(unkb0);
            unkb0->destroy();
            unkb0 = 0;
        }

        FieldMenuWindow::set_lists_visible(0, 0x7F);
        field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
        static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x2336);
    }
    else if (unka8->unk30 < 0)
    {
        func_00352D40();
    }
    else
    {
        CardSaveFailedWindow* window = new (0) CardSaveFailedWindow;

        if (window == 0)
        {
            return;
        }

        window->create_widgets(get_resource_slot());
        window->set_parent_window(get_parent_window());
        g_menu_runtime->unk10->unk14->add_child(window);
        g_menu_runtime->unk10->unk14->set_focus_window(window);
        lib_panel_detach(unkac);

        if (unkb0 != 0)
        {
            lib_object_detach_owner(unkb0);
            unkb0->destroy();
            unkb0 = 0;
        }

        FieldMenuWindow::set_lists_visible(0, 0x7F);
        field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
        static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x2336);
    }
}

/**
 * @brief Create the window's panel, its two texts and the progress bar.
 * @param associated Full resource source word.
 * @return Zero when the card handler or a widget is missing, otherwise one.
 */
s32 CardSavingWindow::create_widgets(u32 associated)
{
    unka8 = reinterpret_cast<CardTask*>(g_menu_runtime->unk10->unk14->get_card_task());

    if (unka8 == 0)
    {
        return 0;
    }

    FieldMenuWindow::create_container(associated, 60.0f, 164.0f, 16);
    LibPanel* panel = new (0) LibPanel;
    LibTextWidget* title = new (0) LibTextWidget;
    LibTextWidget* message = new (0) LibTextWidget;

    if (panel == 0 || title == 0 || message == 0)
    {
        return 0;
    }

    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 532.0f, 204.0f, 88.0f);
    lib_panel_init_transform(panel, 16700000.0f);
    unkac = panel;
    lib_container_attach_widget(window_container, panel);
    title->init_resource_rectangle(16.0f, 16.0f, 0.0f, 0.0f, associated, 0x531, 0);
    message->init_resource_rectangle(16.0f, 42.0f, 0.0f, 0.0f, associated, 0x545, 0);
    lib_container_attach_widget(window_container, title);
    lib_container_attach_widget(window_container, message);
    texts.append(title);
    texts.append(message);

    if (unkb0 != 0)
    {
        lib_object_detach_owner(unkb0);
        unkb0->destroy();
        unkb0 = 0;
    }

    unkb0 = new (0) CardProgressBar;
    unkb0->func_003492E0(0x100, 0x18, 0x80FFFFFF, 0);
    unkb0->model->set_translation(-130.0f, 80.0f, 0.0f);
    unkb4 = 0;
    return 1;
}

void LibOrientedTransform::set_translation(float x, float y, float z)
{
    transform_dirty = 1;
    translation.x = x;
    translation.y = y;
    translation.z = z;
    translation.w = 1.0f;
}

/** @brief Release the window's list object and destroy the window. */
CardSavingWindow::~CardSavingWindow()
{
    if (unkb0 != 0)
    {
        lib_object_detach_owner(unkb0);
        unkb0->destroy();
        unkb0 = 0;
    }
}

/** @brief Check whether this is the focused window; nothing else happens either way. */
void CardFormatFailedWindow::update()
{
    if (g_menu_runtime->unk10->unk14->get_focus_window() != this)
    {
        return;
    }
}

/**
 * @brief Run the window action and return status one.
 * @return One.
 */
u8 CardFormatFailedWindow::on_cancel()
{
    on_confirm();
    return 1;
}

/**
 * @brief Restore the controller's slot window, close the parent's slot list and both windows.
 * @return One.
 */
u8 CardFormatFailedWindow::on_confirm()
{
    CardMenuController* controller = static_cast<CardMenuController*>(g_menu_runtime->unk10->unk14);

    if (controller != 0)
    {
        FieldMenuWindow* window = controller->unk7c;

        if (window != 0)
        {
            window->set_lists_visible(1, 0x7F);
            g_menu_runtime->unk10->unk14->set_focus_window(window);
            static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x2329);
        }
    }

    // TODO: the parent could be CardLoadListWindow as well; both keep their slot list at 0xB0.
    CardSaveListWindow* parent = static_cast<CardSaveListWindow*>(get_parent_window());

    if (parent->unkb8 != 0)
    {
        parent->unkb8->set_visible(0);
    }

    if (parent->list != 0)
    {
        parent->list->visible = 0;
        static_cast<LibCallbackTransform&>(*parent->list).destroy();
        parent->list = 0;
    }

    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), parent);
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
    return 1;
}

/**
 * @brief Create the window frame, its panel, and its resource text.
 * @param associated Full resource source word.
 * @return Zero when either widget couldn't be allocated, otherwise one.
 */
s32 CardFormatFailedWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 40.0f, 216.0f, 16);
    LibPanel* panel = new (0) LibPanel;
    LibTextWidget* text = new (0) LibTextWidget;

    if (panel == 0 || text == 0)
    {
        return 0;
    }

    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 560.0f, 120.0f, 88.0f);
    panels.append(panel);
    lib_container_attach_widget(window_container, panel);
    lib_text_init_resource_rectangle(text, static_cast<s32>(associated), 0x523, 0, 24.0f, 24.0f, 0.0f, 0.0f);
    lib_container_attach_widget(window_container, text);
    texts.append(text);
    return 1;
}

/** @brief Destroy the window and its Field parent. */
CardFormatFailedWindow::~CardFormatFailedWindow()
{
}

/** @brief Open the save window for the selected slot and restart the card handler. */
void CardFormattingWindow::func_00353B60()
{
    CardSavingWindow* window = new (0) CardSavingWindow;

    if (window == 0)
    {
        return;
    }

    window->create_widgets(get_resource_slot());
    window->set_parent_window(get_parent_window());
    g_menu_runtime->unk10->unk14->add_child(window);
    g_menu_runtime->unk10->unk14->set_focus_window(window);
    static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x232C);

    if (unka8 != 0)
    {
        unka8->unk18->save_packed = 0;
        set_save_number(unka8->unk18, unkac, 2);
        unka8->unk48 = 1;
        unka8->func_0035AF60(0x40);
    }

    set_lists_visible(0, 0x7F);
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
}

/** @brief Once this is the focused window, act on the memory card handler's result. */
void CardFormattingWindow::update()
{
    if (g_menu_runtime->unk10->unk14->get_focus_window() != this)
    {
        return;
    }

    s16 state = unka8->func_0035AFC0();

    if (state == 0)
    {
        return;
    }

    if (state == 1)
    {
        func_00353B60();
        return;
    }

    CardFormatFailedWindow* window = new (0) CardFormatFailedWindow;

    if (window == 0)
    {
        return;
    }

    window->create_widgets(get_resource_slot());
    window->set_parent_window(get_parent_window());
    g_menu_runtime->unk10->unk14->add_child(window);
    g_menu_runtime->unk10->unk14->set_focus_window(window);
    static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x2336);
    // TODO: the parent could be CardLoadListWindow as well; both keep their slot list at 0xB0.
    CardSaveListWindow* parent = static_cast<CardSaveListWindow*>(get_parent_window());
    CardFileList* list = parent->list;
    parent->set_lists_visible(0, 0x7F);
    list->visible = 0;
    set_lists_visible(0, 0x7F);
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
}

/**
 * @brief Create the window frame, its panel, and its resource text.
 * @param associated Full resource source word.
 * @return Zero when a required object is missing, otherwise one.
 */
s32 CardFormattingWindow::create_widgets(u32 associated)
{
    unka8 = reinterpret_cast<CardTask*>(g_menu_runtime->unk10->unk14->get_card_task());

    if (unka8 == 0)
    {
        return 0;
    }

    FieldMenuWindow::create_container(associated, 52.0f, 176.0f, 16);
    LibPanel* panel = new (0) LibPanel;
    LibTextWidget* text = new (0) LibTextWidget;

    if (panel == 0 || text == 0)
    {
        return 0;
    }

    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 536.0f, 192.0f, 88.0f);
    panels.append(panel);
    lib_container_attach_widget(window_container, panel);
    lib_text_init_resource_rectangle(text, static_cast<s32>(associated), 0x515, 0, 16.0f, 16.0f, 0.0f, 0.0f);
    lib_container_attach_widget(window_container, text);
    texts.append(text);
    return 1;
}

/** @brief Destroy the window. */
CardFormattingWindow::~CardFormattingWindow()
{
}

/** @brief Perform no work. */
void CardNoSpaceWindow::update()
{
}

/**
 * @brief Run the window action and return status one.
 * @return One.
 */
u8 CardNoSpaceWindow::on_cancel()
{
    on_confirm();
    return 1;
}

/**
 * @brief Restore the parent window, clear the main window's byte 0xD5, set the alternate text for the window's key and close it.
 * @return One.
 */
u8 CardNoSpaceWindow::on_confirm()
{
    static_cast<FieldMenuWindow*>(get_parent_window())->set_lists_visible(1, 0x7F);
    FieldMenuController* callbacks = g_menu_runtime->unk10->unk14;
    callbacks->set_focus_window(get_parent_window());
    CardMenuController* controller = static_cast<CardMenuController*>(g_menu_runtime->unk10->unk14);

    if (controller != 0)
    {
        controller->unk4c->unkD5 = 0;
    }

    switch (text_key)
    {
    case 0x2329:
        static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x2329);
        break;
    case 0x232A:
        static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x232A);
        break;
    case 0x232B:
        static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x232B);
        break;
    }

    FieldMenuWindow::set_lists_visible(0, 0x7F);
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
    return 1;
}

/**
 * @brief Take the card handler, then create the frame, its panel and its resource text.
 * @param associated Full resource source word.
 * @return Zero when the handler or a widget is missing, otherwise one.
 */
s32 CardNoSpaceWindow::create_widgets(u32 associated)
{
    unka8 = reinterpret_cast<CardTask*>(g_menu_runtime->unk10->unk14->get_card_task());

    if (unka8 == 0)
    {
        return 0;
    }

    FieldMenuWindow::create_container(associated, 80.0f, 152.0f, 16);
    LibPanel* panel = new (0) LibPanel;
    LibTextWidget* first = new (0) LibTextWidget;
    LibTextWidget* second = new (0) LibTextWidget;
    LibTextWidget* third = new (0) LibTextWidget;
    LibNumberWidget* number = new (0) LibNumberWidget;

    if (panel == 0 || first == 0 || second == 0 || third == 0 || number == 0)
    {
        return 0;
    }

    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 496.0f, 232.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    first->init_resource_rectangle(16.0f, 16.0f, 0.0f, 0.0f, static_cast<s32>(associated), 0x50E, 0);
    lib_container_attach_widget(window_container, first);
    return 1;
}

/** @brief Destroy the window and its Field parent. */
CardNoSpaceWindow::~CardNoSpaceWindow()
{
}

/** @brief Close the slot list and its window, dim the top window's choices and open the follow-up window. */
void CardFormatPromptWindow::func_003545C0()
{
    static_cast<FieldMenuWindow*>(static_cast<FieldMenuWindow*>(get_parent_window())->get_parent_window())->set_lists_visible(1, 3);
    CardSlotSelectWindow* top = static_cast<CardSlotSelectWindow*>(static_cast<FieldMenuWindow*>(get_parent_window())->get_parent_window());
    top->unkb0->set_tint(0x505050);
    top->unkb4->set_tint(0x505050);
    // TODO: the parent could be CardLoadListWindow as well; both keep their slot list at 0xB0.
    CardSaveListWindow* parent = static_cast<CardSaveListWindow*>(get_parent_window());

    if (parent->list != 0)
    {
        parent->list->visible = 0;
        static_cast<LibCallbackTransform&>(*parent->list).destroy();
        parent->list = 0;
    }

    CardNoCardWindow* window = new (0) CardNoCardWindow;

    if (window == 0)
    {
        return;
    }

    window->create_widgets(get_resource_slot());
    window->set_parent_window(static_cast<FieldMenuWindow*>(get_parent_window())->get_parent_window());
    g_menu_runtime->unk10->unk14->add_child(window);
    g_menu_runtime->unk10->unk14->set_focus_window(window);
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
    FieldMenuManager* manager = reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10);
    field_queue_window_removal(manager, static_cast<FieldMenuWindow*>(get_parent_window()));
    static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x232E);
}

/** @brief Once this is the focused window, lock it when the card handler finished, otherwise recolour the choices for the grid's cursor. */
void CardFormatPromptWindow::update()
{
    if (g_menu_runtime->unk10->unk14->get_focus_window() != this)
    {
        return;
    }

    if (unka8->unk38 == 1)
    {
        locked = 1;
        func_003545C0();
        return;
    }

    if (grid->selected == 0)
    {
        first_text->set_tint(0x288080);
        second_text->set_tint(0x808080);

        if (marker != 0)
        {
            marker->set_underline_target(first_text);
        }
    }
    else
    {
        first_text->set_tint(0x808080);
        second_text->set_tint(0x288080);

        if (marker != 0)
        {
            marker->set_underline_target(second_text);
        }
    }
}

/** @brief Move the grid in direction two. */
void CardFormatPromptWindow::on_right_repeat()
{
    if (grid->process_direction(2) != 1)
    {
        return;
    }
}

/** @brief Move the grid in direction three. */
void CardFormatPromptWindow::on_left_repeat()
{
    if (grid->process_direction(3) != 1)
    {
        return;
    }
}

/**
 * @brief Restore the parent window, close this one and set the alternate window's text unless it's locked.
 * @return Zero while locked, otherwise two.
 */
u8 CardFormatPromptWindow::on_cancel()
{
    if (locked != 0)
    {
        return 0;
    }

    FieldMenuWindow::set_lists_visible(0, 0x7F);
    FieldMenuController* callbacks = g_menu_runtime->unk10->unk14;
    callbacks->set_focus_window(get_parent_window());
    static_cast<FieldMenuWindow*>(get_parent_window())->set_lists_visible(1, 0x7F);
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
    static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x232B);
    return 2;
}

/**
 * @brief On the first choice open the result window for the card handler, otherwise act like func_slotb4.
 * @return Zero while locked or without a handler, two when func_slotb4 handled it, otherwise one.
 */
u8 CardFormatPromptWindow::on_confirm()
{
    s32 result = 0;

    if (unka8 == 0)
    {
        return 0;
    }

    if (locked == 1)
    {
        return 0;
    }

    if (grid->selected == 0)
    {
        if (unka8 != 0)
        {
            unka8->func_0035AF60(0x20);
        }

        CardFormattingWindow* window = new (0) CardFormattingWindow;

        if (window == 0)
        {
            return 0;
        }

        window->unkac = unkb8;
        window->create_widgets(get_resource_slot());
        window->set_parent_window(get_parent_window());
        g_menu_runtime->unk10->unk14->add_child(window);
        g_menu_runtime->unk10->unk14->set_focus_window(window);
        static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x2330);
        set_lists_visible(0, 0x7F);
        field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
    }
    else
    {
        result = on_cancel();
    }

    u8 status;

    if (static_cast<u8>(result) == 0)
    {
        status = 1;
    }
    else
    {
        status = 2;
    }

    return status;
}

/**
 * @brief Create the window's panels, texts, grid and marker.
 * @param associated Full resource source word.
 * @return One on success.
 */
s32 CardFormatPromptWindow::create_widgets(u32 associated)
{
    unka8 = reinterpret_cast<CardTask*>(g_menu_runtime->unk10->unk14->get_card_task());

    if (unka8 == 0)
    {
        return 0;
    }

    FieldMenuWindow::create_container(associated, 56.0f, 184.0f, 16);
    LibPanel* panel = new (0) LibPanel;
    LibTextWidget* text = new (0) LibTextWidget;
    first_text = new (0) LibTextWidget;
    second_text = new (0) LibTextWidget;
    grid = new (0) FieldGridSelector;

    if (panel == 0 || text == 0 || first_text == 0 || second_text == 0 || grid == 0)
    {
        return 0;
    }

    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 528.0f, 176.0f, 88.0f);
    panels.append(panel);
    lib_container_attach_widget(window_container, panel);
    text->init_resource_rectangle(32.0f, 16.0f, 0.0f, 0.0f, associated, 0x50D, 0);
    lib_container_attach_widget(window_container, text);
    texts.append(text);
    first_text->init_resource_rectangle(144.0f, 128.0f, 0.0f, 0.0f, associated, 0x521, 0);
    first_text->set_tint(0x808080);
    lib_container_attach_widget(window_container, first_text);
    texts.append(first_text);
    second_text->init_resource_rectangle(328.0f, 128.0f, 0.0f, 0.0f, associated, 0x522, 0);
    second_text->set_tint(0x288080);
    lib_container_attach_widget(window_container, second_text);
    texts.append(second_text);
    grid->set_grid_dimensions(2, 1);
    grid->set_grid_spacing(184.0f, 0.0f);
    grid->layout = 0;
    grid->position_grid(1, 200.0f, 312.0f);
    grids.append(grid);
    marker = new (0) FieldTextUnderline;
    marker->init_text_underline(second_text, 0x288080);
    lib_container_attach_widget(window_container, marker);
    return 1;
}

/** @brief Destroy the window. */
CardFormatPromptWindow::~CardFormatPromptWindow()
{
}

/**
 * @brief Open the save slot list window for the card handler and close this window.
 * @param count Number of slots shown as available, used when it's a valid slot count.
 * @param flag Slot list flag stored with the count.
 */
void CardCheckingWindow::func_00355080(s32 count, u8 flag)
{
    CardLoadListWindow* window = new (0) CardLoadListWindow;

    if (window == 0)
    {
        return;
    }

    if (count >= 0 && count < 0x2E)
    {
        window->unkb4 = count;
        window->unkc2 = flag;
    }

    window->create_widgets(get_resource_slot());
    window->set_parent_window(get_parent_window());
    static_cast<FieldMenuWindow*>(get_parent_window())->set_lists_visible(0, 0x7F);
    static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x232B);
    g_menu_runtime->unk10->unk14->add_child(window);
    g_menu_runtime->unk10->unk14->set_focus_window(window);
    FieldMenuWindow::set_lists_visible(0, 0x7F);
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
    unka8->func_0035ADA0(0, 1);
}

/**
 * @brief Open the card progress window for the card handler and close this window.
 * @param count Number of slots shown as available, used when it's a valid slot count.
 * @param flag Slot list flag stored with the count.
 */
void CardCheckingWindow::func_00355240(s32 count, u8 flag)
{
    CardSaveListWindow* window = new (0) CardSaveListWindow;

    if (window == 0)
    {
        return;
    }

    if (count >= 0 && count < 0x2E)
    {
        window->unkb4 = count;
        window->unkc2 = flag;
    }

    u8 created = window->create_widgets(get_resource_slot());

    if (created == 0)
    {
        return;
    }

    g_menu_runtime->unk10->unk14->add_child(window);
    g_menu_runtime->unk10->unk14->set_focus_window(window);
    window->set_parent_window(get_parent_window());
    static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x232B);
    static_cast<FieldMenuWindow*>(get_parent_window())->set_lists_visible(0, 0x7F);
    FieldMenuWindow::set_lists_visible(0, 0x7F);
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
    unka8->func_0035ADA0(0, 1);
}

/** @brief Once this is the focused window, act on the memory card handler's result and open the window that follows it. */
void CardCheckingWindow::update()
{
    if (g_menu_runtime->unk10->unk14->get_focus_window() != this)
    {
        return;
    }

    if (unka8->unk38 == 1)
    {
        FieldMenuController* callbacks = g_menu_runtime->unk10->unk14;

        if (callbacks != 0)
        {
            CardSlotEmptyWindow* window = new (0) CardSlotEmptyWindow;

            if (window != 0)
            {
                window->create_widgets(get_resource_slot());
                window->unka8 = reinterpret_cast<CardTask*>(callbacks->get_card_task())->selected;

                if (window->unkac != 0)
                {
                    switch (window->unka8)
                    {
                    case 0:
                        lib_text_set_resource(window->unkac, window->get_resource_slot(), 0x535, 0);
                        break;
                    case 1:
                        lib_text_set_resource(window->unkac, window->get_resource_slot(), 0x536, 0);
                        break;
                    }

                    static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x232E);
                }

                window->set_parent_window(get_parent_window());
                g_menu_runtime->unk10->unk14->add_child(window);
                static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x232E);
                g_menu_runtime->unk10->unk14->set_focus_window(window);
            }
        }

        field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
        return;
    }

    if (unka8->unk34 == 0)
    {
        return;
    }

    s16 slot = unka8->func_0035AFC0();

    if (slot < 0)
    {
        if (unka8->unk30 < -10)
        {
            FieldMenuController* callbacks = g_menu_runtime->unk10->unk14;

            if (callbacks != 0)
            {
                CardSlotEmptyWindow* window = new (0) CardSlotEmptyWindow;

                if (window != 0)
                {
                    window->create_widgets(get_resource_slot());
                    window->unka8 = reinterpret_cast<CardTask*>(callbacks->get_card_task())->selected;

                    if (window->unkac != 0)
                    {
                        switch (window->unka8)
                        {
                        case 0:
                            lib_text_set_resource(window->unkac, window->get_resource_slot(), 0x535, 0);
                            break;
                        case 1:
                            lib_text_set_resource(window->unkac, window->get_resource_slot(), 0x536, 0);
                            break;
                        }

                        static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x232E);
                    }

                    window->set_parent_window(get_parent_window());
                    g_menu_runtime->unk10->unk14->add_child(window);
                    static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x232E);
                    g_menu_runtime->unk10->unk14->set_focus_window(window);
                }
            }

            field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
            return;
        }
        else
        {
            CardErrorWindow* window = new (0) CardErrorWindow;

            if (window != 0)
            {
                window->create_widgets(get_resource_slot());
                window->set_parent_window(get_parent_window());
                g_menu_runtime->unk10->unk14->set_focus_window(window);
                g_menu_runtime->unk10->unk14->add_child(window);
                FieldMenuWindow::set_lists_visible(0, 3);
                static_cast<FieldMenuWindow*>(get_parent_window())->set_lists_visible(0, 0x7F);
                field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
            }
        }

        return;
    }

    if (unkb0 == 1)
    {
        return;
    }

    s32 used = unka8->func_0035AFA0();
    s32 count;
    u8 busy = unka8->unk40;
    s32 slots_used = used / 175;
    u8 full = 1;

    if (used < 175)
    {
        full = 0;
    }

    count = slot + slots_used;
    CardMenuController* controller = static_cast<CardMenuController*>(g_menu_runtime->unk10->unk14);
    controller->unk48 = slot;

    if (0x2D < count)
    {
        count = 0x2D;
    }

    controller->unk80 = 0;

    if (unkac == 1)
    {
        controller->unk80 = 1;
    }

    switch (unkac)
    {
    case 1:
        if (slot == 0)
        {
            if (unka8->func_0035AF80() == 0)
            {
                func_00355240(0x2D, 1);
                unkb0 = 1;
                return;
            }

            if (used < 175 && busy == 0)
            {
                CardNoSpaceWindow* window = new (0) CardNoSpaceWindow;

                if (window == 0)
                {
                    break;
                }

                window->create_widgets(get_resource_slot());
                window->set_parent_window(get_parent_window());
                window->text_key = 0x2329;
                g_menu_runtime->unk10->unk14->set_focus_window(window);
                g_menu_runtime->unk10->unk14->add_child(window);
                static_cast<FieldMenuWindow*>(get_parent_window())->set_lists_visible(0, 0x7F);
                FieldMenuWindow::set_lists_visible(0, 3);
                field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
                static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x2336);
                unka8->func_0035ADA0(0, 1);
                break;
            }

            func_00355240(count, 1);
        }
        else
        {
            func_00355240(count, full);
        }

        break;
    case 2:
    {
        if (slot == 0)
        {
            CardNoDataWindow* window = new (0) CardNoDataWindow;

            if (window != 0)
            {
                window->create_widgets(get_resource_slot());
                window->set_parent_window(get_parent_window());
                g_menu_runtime->unk10->unk14->add_child(window);
                g_menu_runtime->unk10->unk14->set_focus_window(window);
                static_cast<FieldMenuWindow*>(get_parent_window())->set_lists_visible(0, 0x7F);
                FieldMenuWindow::set_lists_visible(0, 0x7F);
                field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
                static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x2336);
            }

            unkb0 = 1;
            return;
        }
        else
        {
            func_00355080(count, full);
        }

        break;
    }
    }

    unkb0 = 1;
}

/**
 * @brief Set display flags on the selected window lists.
 * @param flag Flag word forwarded to grids; its low byte updates other displays.
 * @param list_mask List groups selected by bits 0 through 6.
 */
void CardCheckingWindow::set_lists_visible(u32 flag, u32 list_mask)
{
    FieldMenuWindow::set_lists_visible(flag, list_mask);
}

/**
 * @brief Create the window frame, its panel, and its resource text.
 * @param associated Full resource source word.
 * @return Zero when a required object is missing, otherwise one.
 */
s32 CardCheckingWindow::create_widgets(u32 associated)
{
    unka8 = reinterpret_cast<CardTask*>(g_menu_runtime->unk10->unk14->get_card_task());

    if (unka8 == 0)
    {
        return 0;
    }

    FieldMenuWindow::create_container(associated, 48.0f, 180.0f, 14);
    LibPanel* panel = new (0) LibPanel;
    LibTextWidget* text = new (0) LibTextWidget;

    if (panel == 0 || text == 0)
    {
        return 0;
    }

    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 544.0f, 172.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    panels.append(panel);
    lib_text_init_resource_rectangle(text, static_cast<s32>(associated), 0x51A, 0, 24.0f, 24.0f, 0.0f, 0.0f);
    lib_container_attach_widget(window_container, text);
    texts.append(text);
    unkac = g_menu_runtime->unk10->unk1a;

    if (unkac & 1)
    {
        unkac = 1;
    }

    if (unkac & 2)
    {
        unkac = 2;
    }

    return 1;
}

/** @brief Destroy the window and its Field parent. */
CardCheckingWindow::~CardCheckingWindow()
{
}

/**
 * @brief Set display flags on the selected window lists.
 * @param flag Flag word forwarded to grids; its low byte updates other displays.
 * @param list_mask List groups selected by bits 0 through 6.
 */
void CardNoCardWindow::set_lists_visible(u32 flag, u32 list_mask)
{
    FieldMenuWindow::set_lists_visible(flag, list_mask);
}

/**
 * @brief Restore the parent window, dim its two choices, close this window and set the alternate text.
 * @return Two.
 */
u8 CardNoCardWindow::on_cancel()
{
    FieldMenuWindow::set_lists_visible(0, 3);
    CardSlotSelectWindow* parent = static_cast<CardSlotSelectWindow*>(get_parent_window());
    g_menu_runtime->unk10->unk14->set_focus_window(parent);
    parent->set_lists_visible(1, 0x7F);
    parent->unkb0->set_tint(0x505050);
    parent->unkb4->set_tint(0x505050);
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
    static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x2329);
    return 2;
}

/**
 * @brief Restore the parent window, dim its two choices, close this window and set the alternate text.
 * @return One.
 */
u8 CardNoCardWindow::on_confirm()
{
    FieldMenuWindow::set_lists_visible(0, 3);
    CardSlotSelectWindow* parent = static_cast<CardSlotSelectWindow*>(get_parent_window());
    g_menu_runtime->unk10->unk14->set_focus_window(parent);
    parent->set_lists_visible(1, 0x7F);
    parent->unkb0->set_tint(0x505050);
    parent->unkb4->set_tint(0x505050);
    field_queue_window_removal(reinterpret_cast<FieldMenuManager*>(g_menu_runtime->unk10), this);
    static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x2329);
    return 1;
}

/**
 * @brief Create the window frame, its panel, and its resource text.
 * @param associated Full resource source word.
 * @return Zero when a required object is missing, otherwise one.
 */
s32 CardNoCardWindow::create_widgets(u32 associated)
{
    unka8 = static_cast<CardMenuController*>(g_menu_runtime->unk10->unk14);

    if (unka8 == 0)
    {
        return 0;
    }

    FieldMenuWindow::create_container(associated, 52.0f, 208.0f, 14);
    LibPanel* panel = new (0) LibPanel;
    LibTextWidget* text = new (0) LibTextWidget;

    if (panel == 0 || text == 0)
    {
        return 0;
    }

    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 536.0f, 120.0f, 88.0f);
    panels.append(panel);
    lib_container_attach_widget(window_container, panel);
    lib_text_init_resource_rectangle(text, static_cast<s32>(associated), 0x519, 0, 24.0f, 24.0f, 0.0f, 0.0f);
    lib_container_attach_widget(window_container, text);
    texts.append(text);
    return 1;
}

/** @brief Destroy the window and its Field parent. */
CardNoCardWindow::~CardNoCardWindow()
{
}

/**
 * @brief Find the final window in the associated-window chain.
 * @return Last window, including the input window when it has no association.
 */
void* CardSlotSelectWindow::get_root_window()
{
    return FieldMenuWindow::get_root_window();
}

/** @brief Move the grid in direction one while the window is unlocked and the grid is enabled. */
void CardSlotSelectWindow::on_down_repeat()
{
    if (is_input_locked())
    {
        return;
    }

    if (unkb8 == 0)
    {
        return;
    }

    if (grid->process_direction(1) != 1)
    {
        return;
    }
}

/** @brief Move the grid in direction zero while the window is unlocked and the grid is enabled. */
void CardSlotSelectWindow::on_up_repeat()
{
    if (is_input_locked())
    {
        return;
    }

    if (unkb8 == 0)
    {
        return;
    }

    if (grid->process_direction(0) != 1)
    {
        return;
    }
}

/** @brief While this is the focused window, colour both card slots by readiness, move the marker, and close the menu once confirmed. */
void CardSlotSelectWindow::update()
{
    if (g_menu_runtime->unk10->unk14->get_focus_window() != this)
    {
        return;
    }

    CardMessageWindow* parent = static_cast<CardMessageWindow*>(get_parent_window());

    if (parent != 0)
    {
        if (parent->unkAc != 0)
        {
            parent->unkAc->visible = 0;
        }

        if (parent->unkB0 != 0)
        {
            parent->unkB0->visible = 0;
        }

        if (parent->unkD0 != 0)
        {
            parent->unkD0->visible = 0;
        }
    }

    if (unkb8 == 0)
    {
        unkb0->set_tint(0x505050);
        unkb4->set_tint(0x505050);
    }
    else
    {
        if (unka8->func_0035AFD0(0) == 2)
        {
            unkb0->set_tint(0x288080);
            unkb9[0] = 1;
        }
        else
        {
            unkb0->set_tint(0x505050);
            unkb9[0] = 0;
        }

        if (unka8->func_0035AFD0(1) == 2)
        {
            unkb4->set_tint(0x288080);
            unkb9[1] = 1;
        }
        else
        {
            unkb4->set_tint(0x505050);
            unkb9[1] = 0;
        }
    }

    if (marker != 0 && grid != 0 && grid->is_moving() == false)
    {
        if (grid->selected == 0)
        {
            marker->set_underline_target(unkb0);

            if (unkb9[0] != 0)
            {
                func_420D20(marker, 0x288080);
            }
            else
            {
                func_420D20(marker, 0x505050);
            }
        }
        else if (grid->selected == 1)
        {
            marker->set_underline_target(unkb4);

            if (unkb9[1] != 0)
            {
                func_420D20(marker, 0x288080);
            }
            else
            {
                func_420D20(marker, 0x505050);
            }
        }
    }

    if (!is_input_locked())
    {
        return;
    }

    if (grid->is_moving() != false)
    {
        return;
    }

    CmcMenuState* menu = g_menu_runtime->unk0c;

    if (menu == 0)
    {
        return;
    }

    if (menu->is_closing() == true)
    {
        set_state(1, 0x80);
        return;
    }

    if (static_cast<CardMenuController*>(g_menu_runtime->unk10->unk14)->unk50 != 0)
    {
        set_state(0xFF, 0x80);
        start_screen_transition(field_display(), 0, 0, 0x80000000, 0, 0, 0, 10.0f, 0.0f, 0.0f);
        FieldColorTransition* transition;
        (transition = field_display()->effects.transition)->depth = g_screen_overlay_depth;
        transition->draw_bucket_default = 10;
        CmcMenuState* closing = g_menu_runtime->unk0c;
        closing->unk9d = 1;
        closing->unk9e = 1;
    }
    else
    {
        set_state(0xFF, 0x80);
        g_menu_runtime->unk0c->unk9c = 1;
    }
}

/**
 * @brief Set the window control byte to one and return status two.
 * @return Two.
 */
u8 CardSlotSelectWindow::on_cancel()
{
    set_input_locked(1);
    return 2;
}

/**
 * @brief Set list flags and the target display byte flag when the low flag byte is one.
 * @param flag Display flag word.
 * @param list_mask List groups selected by bits 0 through 6.
 */
void CardSlotSelectWindow::set_lists_visible(u32 flag, u32 list_mask)
{
    FieldMenuWindow::set_lists_visible(flag, list_mask);

    if (marker != 0 && (u8)flag == 1)
    {
        marker->visible = 1;
    }
}

/**
 * @brief Select a card slot and open the slot window under this one.
 * @param slot Card slot.
 */
void CardSlotSelectWindow::func_003568C0(s16 slot)
{
    unka8->func_0035ADD0(slot, 0);
    CardCheckingWindow* window = new (0) CardCheckingWindow;

    if (window == 0)
    {
        return;
    }

    set_lists_visible(0, 0x7F);
    window->create_widgets(get_resource_slot());
    window->set_parent_window(this);
    g_menu_runtime->unk10->unk14->add_child(window);
    g_menu_runtime->unk10->unk14->set_focus_window(window);
    static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x232A);
    CardMessageWindow* parent = static_cast<CardMessageWindow*>(get_parent_window());
    parent->unkB8 = slot;
    parent->unkB9 = 1;

    if (marker != 0)
    {
        marker->visible = 0;
    }

    unka8->unk60 = 1;
    unka8->func_0035ADA0(0, 1);
}

/**
 * @brief Confirm the grid's card slot: open the slot window when it's ready, otherwise the card error window.
 * @return Zero while locked or disabled, three after opening the error window, otherwise one.
 */
u8 CardSlotSelectWindow::on_confirm()
{
    if (is_input_locked())
    {
        return 0;
    }

    if (unkb8 == 0)
    {
        return 0;
    }

    grid->draws_enabled = 0;
    s16 slot = grid->selected;

    if (slot == 0 || slot == 1)
    {
        g_field_runtime->message_arguments[1] = slot + 1;

        if (unka8->func_0035AFD0(slot) == 2 && unkb9[slot] == 1)
        {
            func_003568C0(slot);
        }
        else
        {
            CardNoCardWindow* window = new (0) CardNoCardWindow;

            if (window != 0)
            {
                window->create_widgets(get_resource_slot());
                window->set_parent_window(this);
                g_menu_runtime->unk10->unk14->add_child(window);
                g_menu_runtime->unk10->unk14->set_focus_window(window);
                static_cast<FieldMenuWindow*>(g_menu_runtime->unk10->unk14->get_help_window())->show_help(0x232E);
            }

            return 3;
        }
    }

    return 1;
}

/**
 * @brief Create the card slot window's panel, both slot texts, the grid and its marker.
 * @param associated Full resource source word.
 * @return Zero when the card handler or a widget is missing, otherwise one.
 */
s32 CardSlotSelectWindow::create_widgets(u32 associated)
{
    unka8 = reinterpret_cast<CardTask*>(g_menu_runtime->unk10->unk14->get_card_task());

    if (unka8 == 0)
    {
        return 0;
    }

    FieldMenuWindow::create_container(associated, 140.0f, 212.0f, 16);
    LibPanel* panel = new (0) LibPanel;
    unkb0 = new (0) LibTextWidget;
    unkb4 = new (0) LibTextWidget;
    grid = new (0) FieldGridSelector;

    if (panel == 0 || unkb0 == 0 || unkb4 == 0 || grid == 0)
    {
        return 0;
    }

    lib_panel_init_rectangle(panel, 0, 0.0f, 0.0f, 360.0f, 112.0f, 88.0f);
    lib_container_attach_widget(window_container, panel);
    panels.append(panel);
    unkb0->init_resource_rectangle(70.0f, 24.0f, 0.0f, 0.0f, associated, 0x513, 0);
    unkb4->init_resource_rectangle(70.0f, 64.0f, 0.0f, 0.0f, associated, 0x514, 0);
    lib_container_attach_widget(window_container, unkb0);
    lib_container_attach_widget(window_container, unkb4);
    texts.append(unkb0);
    texts.append(unkb4);
    unkb0->set_tint(0x505050);
    unkb4->set_tint(0x505050);
    grid->set_grid_dimensions(1, 2);
    grid->set_grid_spacing(0.0f, 40.0f);
    grid->layout = 0;
    grid->position_grid(0, 210.0f, 236.0f);
    grids.append(grid);
    marker = new (0) FieldTextUnderline;
    marker->init_text_underline(unkb0, 0x288080);
    lib_container_attach_widget(window_container, marker);

    if (g_menu_runtime->unk10->unk1a & 8)
    {
        unkb8 = 0;
    }

    return 1;
}

/** @brief Destroy the window and its Field parent. */
CardSlotSelectWindow::~CardSlotSelectWindow()
{
}

/** @brief Update widget state and advance the text rectangle animation. */
void CardMessageWindow::update()
{
    if (g_menu_runtime->unk10->unk1a & 8)
    {
        show_help(0x232F);
    }

    if (unkB9 == 1)
    {
        switch (unkB8)
        {
        case 0:
            unkAc->visible = 1;
            unkD0->visible = 1;
            break;
        case 1:
            unkB0->visible = 1;
            unkD0->visible = 1;
            break;
        default:
            unkAc->visible = 0;
            unkB0->visible = 0;
            unkD0->visible = 0;
            break;
        }

        unkB9 = 0;
    }

    LibTextWidget* widget = unkA8;
    LibUiRect* rectangle = &widget->rect;
    float x;
    float y;
    float width;
    float height;
    x = rectangle->x;

    if (unkD4)
    {
        y = 1.0f;
    }
    else
    {
        y = 6.0f;
    }

    width = rectangle->width;
    height = rectangle->height;

    if (unkBa == 0)
    {
        widget->rect.x = unkC4;
        widget->rect.y = y;
        widget->rect.width = width;
        widget->rect.height = height;
        widget->needs_redraw = 1;
        ++unkBc;

        if (!(static_cast<float>(unkBc) <= 120.0f))
        {
            unkBc = 0;
            unkBa = 1;
        }

        return;
    }

    x -= 108.0f * g_frame_seconds;

    if (x < unkC8 - static_cast<float>(unkB4))
    {
        x = (unkC8 + unkCc) + 2.0f;
    }

    widget->rect.x = x;
    widget->rect.y = y;
    widget->rect.width = width;
    widget->rect.height = height;
    widget->needs_redraw = 1;
}

/**
 * @brief Set the window message.
 * @param text_key Message key.
 */
void CardMessageWindow::show_help(s32 text_key)
{
    if (text_key < 0x2329)
    {
        return;
    }

    if (0x2338 < text_key)
    {
        return;
    }

    unkBa = 0;
    unkBc = 0;

    if (text_key == 0x2329 && (unkBe & 0x10))
    {
        text_key = 0x2331;
    }

    if (text_key == 0x2335)
    {
        unkA8->set_rect(unkC4, 6.0f, unkA8->rect.width, unkA8->rect.height);
    }

    lib_text_set_resource(unkA8, get_resource_slot(), text_key, 1);
    unkB4 = static_cast<s32>(lib_text_measure_bounds(unkA8)->width) + 6;

    if (text_key == 0x232E || text_key == 0x2334)
    {
        // TODO: both arms store zero, but the 0x2334 compare only survives when this value isn't a plain constant
        unkD4 = text_key - text_key;
    }
    else
    {
        unkD4 = 0;
    }

    if (text_key == 0x232E)
    {
        unkD5 = 0;
    }

    if (text_key == 0x2334)
    {
        unkD5 = 0;
    }

    switch (text_key)
    {
    case 0x2329:
    case 0x232E:
    case 0x2332:
    case 0x2334:
        if (unkD5 == 0)
        {
            unkB8 = -1;
            unkB9 = 1;
        }

        break;
    }

    if (unkD5 == 1)
    {
        unkD5 = 0;
    }
}

/**
 * @brief Return a coordinate shifted by an offset.
 * @param origin Coordinate to shift.
 * @param offset Horizontal offset.
 * @return Shifted coordinate.
 */
static inline float shifted_position(const float& origin, float offset)
{
    return origin + offset;
}

/**
 * @brief Create the window's panel, message text and option displays.
 * @param associated Full resource source word.
 * @return One on success.
 */
s32 CardMessageWindow::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 16.0f, 16.0f, 19);
    unkA8 = new (0) LibTextWidget;
    unkAc = new (0) LibTextWidget;
    unkB0 = new (0) LibTextWidget;
    LibScissorWidget* clip = new (0) LibScissorWidget;
    LibScissorWidget* reset = new (0) LibScissorWidget;

    if (unkA8 == 0 || clip == 0 || reset == 0 || unkAc == 0 || unkB0 == 0)
    {
        return 0;
    }

    u16 flags = g_menu_runtime->unk10->unk1a;

    if (flags & 1)
    {
        unkBe = 1;
    }
    else if (flags & 2)
    {
        unkBe = 2;
    }
    else
    {
        unkBe = -1;
    }

    if (flags & 0x10)
    {
        unkBe = 0x10;
    }

    LibTextWidget* label = new (0) LibTextWidget;
    LibTextWidget* caption = new (0) LibTextWidget;

    switch (unkBe)
    {
    case 1:
        label->init_resource_rectangle(16.0f, 6.0f, 0.0f, 0.0f, associated, 0x2339, 0);
        caption->init_resource_rectangle(36.0f, 40.0f, 0.0f, 0.0f, associated, 0x539, 0);
        break;
    case 0x10:
        label->init_resource_rectangle(16.0f, 6.0f, 0.0f, 0.0f, associated, 0x233B, 0);
        caption->init_resource_rectangle(36.0f, 40.0f, 0.0f, 0.0f, associated, 0x53A, 0);
        break;
    case 2:
        label->init_resource_rectangle(16.0f, 6.0f, 0.0f, 0.0f, associated, 0x233A, 0);
        caption->init_resource_rectangle(36.0f, 40.0f, 0.0f, 0.0f, associated, 0x53A, 0);
        break;
    default:
        label->init_resource_rectangle(16.0f, 6.0f, 0.0f, 0.0f, associated, 0x2328, 0);
        break;
    }

    lib_container_attach_widget(window_container, label);
    label->set_glyph_spacing(-1.0f);
    caption->set_scale(0.65f, 0.65f);
    lib_container_attach_widget(window_container, caption);
    unkC0 = lib_text_measure_bounds(label)->width;
    // TODO: the game adds 0.0f to these positions; the const-reference helper keeps the adds and their order
    unkC8 = shifted_position(18.0f + (16.0f + unkC0), 0.0f);
    unkCc = 636.0f - (16.0f + shifted_position(unkC8, 32.0f));
    unkC4 = 24.0f + shifted_position(16.0f + unkC0, 0.0f);
    unkAc->init_resource_rectangle(202.0f, 76.0f, 0.0f, 0.0f, associated, 0x513, 0);
    unkB0->init_resource_rectangle(202.0f, 76.0f, 0.0f, 0.0f, associated, 0x514, 0);
    lib_container_attach_widget(window_container, unkAc);
    lib_container_attach_widget(window_container, unkB0);
    unkAc->set_glyph_spacing(-1.0f);
    unkB0->set_glyph_spacing(-1.0f);
    unkAc->visible = 0;
    unkB0->visible = 0;
    lib_scissor_init_rectangle(clip, unkC8, 0.0f, unkCc, 56.0f);
    lib_container_attach_widget(window_container, clip);
    unkA8->init_resource_rectangle(unkC4, 6.0f, 0.0f, 0.0f, associated, 0x2329, 0);
    lib_container_attach_widget(window_container, unkA8);
    lib_scissor_init_reset(reset, 1);
    lib_container_attach_widget(window_container, reset);
    LibMarker* top = new (0) LibMarker;
    LibMarker* bottom = new (0) LibMarker;
    // TODO: -16.0f is negated at run time in the game, which a plain literal doesn't do
    float margin = 16.0f;
    lib_marker_init_rectangle(top, -margin, 56.0f, 640.0f, 2.25f);
    lib_marker_init_rectangle(bottom, -margin, 381.0f, 640.0f, 2.25f);
    top->fill_color = 0x886644;
    top->needs_redraw = 1;
    bottom->fill_color = 0x886644;
    bottom->needs_redraw = 1;
    lib_container_attach_widget(window_container, top);
    lib_container_attach_widget(window_container, bottom);
    LibMarker* middle = new (0) LibMarker;
    lib_marker_init_rectangle(middle, -margin, 120.0f, 640.0f, 2.25f);
    middle->fill_color = 0x886644;
    middle->needs_redraw = 1;
    lib_container_attach_widget(window_container, middle);
    float width = lib_text_measure_bounds(unkB0)->width;
    unkD0 = new (0) LibMarker;
    lib_marker_init_rectangle(unkD0, 202.0f, 102.0f, width, 4.0f);
    LibMarker* underline = unkD0;
    underline->fill_color = 0x666666;
    underline->needs_redraw = 1;
    unkD0->visible = 0;
    lib_container_attach_widget(window_container, unkD0);

    if (unkBe & 0x10)
    {
        show_help(0x2331);
    }
    else
    {
        show_help(0x2329);
    }

    return 1;
}

/** @brief Destroy the window and its Field parent. */
CardMessageWindow::~CardMessageWindow()
{
}

/** @brief Initialize the window, retained widgets, and animation state. */
CardMessageWindow::CardMessageWindow()
{
    unkA8 = 0;
    unkAc = 0;
    unkB0 = 0;
    unkB4 = 0;
    unkB8 = -1;
    unkB9 = 0;
    unkBa = 0;
    unkBc = 0;
    unkBe = -1;
    unkC0 = 0.0f;
    unkC4 = 0.0f;
    unkC8 = 0.0f;
    unkCc = 0.0f;
    unkD0 = 0;
    unkD4 = 0;
}

/**
 * @brief Create the three option resource displays and pick the mode from the runtime's window flags.
 * @param associated Full resource source word.
 * @return One.
 */
s32 CmcClass18AE20::create_widgets(u32 associated)
{
    FieldMenuWindow::create_container(associated, 16.0f, 16.0f, 20);
    unkac = new (0) ItemCreationOptionResourceDisplay;
    unkb0 = new (0) ItemCreationOptionResourceDisplay;
    unkb4 = new (0) ItemCreationOptionResourceDisplay;
    void* allocation = field_get_aligned_allocation(g_menu_runtime->slots, 11);
    unkac->image_buffer = allocation;
    unkb0->image_buffer = allocation;
    unkb4->image_buffer = allocation;
    unkac->image_slot = 11;
    unkb0->image_slot = 11;
    unkb4->image_slot = 11;
    unkac->init_image_display(0.0f, 0.0f, field_find_resource_record(g_menu_runtime->slots, 5));
    unkb0->init_image_display(256.0f, 0.0f, field_find_resource_record(g_menu_runtime->slots, 6));
    unkb4->init_image_display(512.0f, 0.0f, field_find_resource_record(g_menu_runtime->slots, 7));
    lib_container_attach_widget(window_container, unkac);
    lib_container_attach_widget(window_container, unkb0);
    lib_container_attach_widget(window_container, unkb4);
    u16 flags = g_menu_runtime->unk10->unk1a;

    if (flags & 1)
    {
        unka8 = 1;
    }
    else if (flags & 2)
    {
        unka8 = 2;
    }
    else if (flags & 0x10)
    {
        unka8 = 0x10;
    }
    else
    {
        unka8 = -1;
    }

    return 1;
}

/** @brief Destroy the window. */
CmcClass18AE20::~CmcClass18AE20()
{
}

/** @brief Show the window for the pending request and set the alternate window's text for it. */
void CardMenuController::dispatch_window_request()
{
    switch (unk54)
    {
    case 0x6C:
    {
        TrophyNoCardWindow* window = unk70;
        lib_text_set_resource(window->unkac, window->get_resource_slot(), 0x519, 0);
        unk4c->show_help(0x232E);
        g_menu_runtime->unk10->unk14->set_focus_window(unk70);
        unk70->set_visible(1);
        break;
    }
    case 0x73:
        unk4c->show_help(0x2338);
        g_menu_runtime->unk10->unk14->set_focus_window(unk58);
        unk58->set_visible(1);
        break;
    case 0x74:
        unk4c->show_help(0x2336);
        g_menu_runtime->unk10->unk14->set_focus_window(unk5c);
        unk5c->set_visible(1);
        break;
    case 0x75:
        unk4c->show_help(0x2336);
        g_menu_runtime->unk10->unk14->set_focus_window(unk60);
        unk60->set_visible(1);
        break;
    case 0x76:
        unk4c->show_help(0x2332);
        g_menu_runtime->unk10->unk14->set_focus_window(unk64);
        unk64->set_visible(1);
        break;
    case 0x78:
        unk4c->show_help(0x2336);
        g_menu_runtime->unk10->unk14->set_focus_window(unk68);
        unk68->set_visible(1);
        break;
    case 0x79:
        unk4c->show_help(0x2334);
        g_menu_runtime->unk10->unk14->set_focus_window(unk6c);
        unk6c->set_visible(1);
        break;
    case 0x7A:
    {
        unk4c->show_help(0x2332);
        g_menu_runtime->unk10->unk14->set_focus_window(unk74);
        TrophySkipConfirmWindow* dialog = unk74;
        dialog->set_visible(1);
        dialog->unkb4->set_tint(0x288080);
        dialog->marker->set_underline_target(dialog->unkb4);
        dialog->marker->tracking = 1;
        break;
    }
    case 0x7B:
    {
        unk4c->show_help(0x2336);
        g_menu_runtime->unk10->unk14->set_focus_window(unk78);
        TrophyNoDataWindow* window = unk78;

        if (window->unkac != 0)
        {
            lib_text_set_resource(window->unkac, window->get_resource_slot(), 0x234A, 0);
        }

        window->set_visible(1);
        break;
    }
    }
}

/** @brief With no window request pending, fade the screen out and hand the field back to a camera facing the field object's heading. */
void CardMenuController::func_003583B0()
{
    if (unk54 != 0)
    {
        return;
    }

    start_screen_transition(field_display(), 0, 0, 0x80000000, 0, 0, 0, 10.0f, 0.0f, 0.0f);
    FieldColorTransition* transition;
    (transition = field_display()->effects.transition)->depth = g_screen_overlay_depth;
    transition->draw_bucket_default = 10;
    FieldSaveData* field = unk3c;
    float angle = 360.0f * field->loaded_camera_angle / 2.0f / 3.1415927f;

    if (angle < 0.0f)
    {
        angle += 360.0f;
    }

    FieldVec4A* position = &field->loaded_position;
    float height = field->loaded_heading;
    FieldDiscChangeScreen* camera = new (0) FieldDiscChangeScreen;

    if (camera == 0)
    {
        return;
    }

    field = unk3c;
    s32 value = field->loaded_map_flags;
    camera->map_index = field->loaded_map_index;
    camera->start_position = *position;
    camera->heading = angle;
    camera->scene_value = height;
    camera->map_mode = value;
    strcpy_guess(camera->camera_name, g_cmc_field_camera_name);
    camera->after_movie = 1;
    camera->disc_index = reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1))->map_mode;
    static_cast<LibUpdateList*>(g_renderer)->append_node(camera, -1);
    g_menu_runtime->unk0c->unk9b = 1;
    LibProtectedValues* values = reinterpret_cast<LibProtectedValues*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 7));

    if (values != 0)
    {
        values->reset();
    }
}

/** @brief Default update handler that performs no work. */
void FieldListObject::update()
{
}

/** @brief Release the retained resource slot, detach the controller, and queue it. */
void CardMenuController::destroy_menu()
{
    if (resource_slot)
    {
        lib_release_resource_slot(g_field_runtime, resource_slot);
    }

    lib_object_detach_owner(this);
    release();
}

/** @brief Add this object to the resident queue. */
void CardMenuController::release()
{
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Create the card menu's windows, set each up and register it with the controller.
 * @return One.
 */
s32 CardMenuController::init_windows()
{
    CmcClass18AE20* options = new (0) CmcClass18AE20;
    CardMessageWindow* message = new (0) CardMessageWindow;
    unk7c = new (0) CardSlotSelectWindow;
    unk44 = new (0) CmcClass189C20;
    unk70 = new (0) TrophyNoCardWindow(this);
    unk64 = new (0) TrophyNoDataConfirmWindow(this);
    unk58 = new (0) TrophyCheckingWindow(this);
    unk5c = new (0) TrophyLoadedWindow(this);
    unk60 = new (0) TrophyLoadFailedWindow(this);
    unk68 = new (0) TrophyCorruptWindow(this);
    unk6c = new (0) TrophySlotSelectWindow(this);
    unk74 = new (0) TrophySkipConfirmWindow(this);
    unk78 = new (0) TrophyNoDataWindow(this);
    options->create_widgets(resource_slot);
    FieldMenuController::add_child(options);
    options->set_parent_window(0);
    unk4c = message;
    message->create_widgets(resource_slot);
    message->set_parent_window(options);
    FieldMenuController::add_child(message);
    help = message;
    unk7c->create_widgets(resource_slot);
    unk7c->set_parent_window(message);
    FieldMenuController::add_child(unk7c);
    unk44->create_widgets(resource_slot);
    FieldMenuController::add_child(unk44);
    g_menu_runtime->unk10->unk14->set_focus_window(unk7c);
    unk70->create_widgets(resource_slot);
    unk70->set_visible(0);
    FieldMenuController::add_child(unk70);
    unk64->create_widgets(resource_slot);
    unk64->set_visible(0);
    FieldMenuController::add_child(unk64);
    unk58->create_widgets(resource_slot);
    unk58->set_visible(0);
    FieldMenuController::add_child(unk58);
    unk5c->create_widgets(resource_slot);
    unk5c->set_visible(0);
    FieldMenuController::add_child(unk5c);
    unk60->create_widgets(resource_slot);
    unk60->set_visible(0);
    FieldMenuController::add_child(unk60);
    unk68->create_widgets(resource_slot);
    unk68->set_visible(0);
    FieldMenuController::add_child(unk68);
    unk6c->create_widgets(resource_slot);
    unk6c->set_visible(0);
    FieldMenuController::add_child(unk6c);
    unk74->create_widgets(resource_slot);
    TrophySkipConfirmWindow* dialog = unk74;
    dialog->set_visible(0);
    dialog->selector->set_selection(1);
    dialog->unkb0->set_tint(0x808080);
    dialog->unkb4->set_tint(0x288080);
    dialog->marker->set_underline_target(dialog->unkb4);
    FieldMenuController::add_child(unk74);
    unk78->create_widgets(resource_slot);
    unk78->set_visible(0);
    FieldMenuController::add_child(unk78);
    unk40 = 1;
    return 1;
}

/**
 * @brief Bind a completed resource buffer and finish controller setup.
 * @param buffer Completed buffer, aligned to 128 bytes before use.
 * @return Setup result, or zero when the buffer is null.
 */
s32 CardMenuController::on_resource_loaded(void* buffer)
{
    CmcResourceBuffer* resource = static_cast<CmcResourceBuffer*>(buffer);

    if (!resource)
    {
        return 0;
    }

    resource = reinterpret_cast<CmcResourceBuffer*>((reinterpret_cast<u32>(resource) + 0x7F) & ~0x7F);
    s32 allocation_size = resource->byte_count + 0x80;
    void* previous_heap = resident_get_allocation_heap();
    void* resource_heap = g_field_context_ref->context->resident_heap;
    void* allocation = resident_heap_allocate(resource_heap, allocation_size);

    if (allocation)
    {
        resident_heap_release(allocation);
        resident_exchange_allocation_heap(resource_heap);
    }

    resource_slot = lib_load_resource_slot(g_field_runtime, resource);
    resident_exchange_allocation_heap(previous_heap);
    return init_windows();
}

/**
 * @brief Create the memory card handler, add it to the update list and link its Field object to the controller.
 * @return One on success, or zero when the handler or its Field object couldn't be set up.
 */
u8 CardMenuController::setup()
{
    g_field_runtime->message_arguments[0] = 0xAF;
    unk50 = 0;

    if (g_menu_runtime->unk10->unk1a & 0x10)
    {
        unk50 = 1;
    }

    linked_object = new (0) CardTask;

    if (linked_object == 0)
    {
        return 0;
    }

    if (linked_object->func_0035AFF0() == 0)
    {
        return 0;
    }

    g_update_list->append_node(linked_object, LibUpdateList::DEFAULT_NODE_KIND);
    linked_object->unk49 = unk50;
    unk3c = linked_object->unk18;

    if (unk3c == 0)
    {
        return 0;
    }

    unk3c->record_only = unk50;
    set_owner(unk3c, this);
    return 1;
}

/** @brief Detach and release the linked object, then destroy the Field parent. */
CardMenuController::~CardMenuController()
{
    if (linked_object != 0)
    {
        lib_object_detach_owner(linked_object);
        linked_object->destroy();
    }
}

/** @brief Initialize the callback controller and its retained object pointers. */
CardMenuController::CardMenuController()
{
    resource_slot = 0;
    linked_object = 0;
    unk3c = 0;
    unk40 = 0;
    unk44 = 0;
    unk48 = 0;
    unk4c = 0;
    unk50 = 0;
    unk52 = 0;
    unk54 = 0;
    unk58 = 0;
    unk5c = 0;
    unk60 = 0;
    unk64 = 0;
    unk68 = 0;
    unk6c = 0;
    unk70 = 0;
    unk74 = 0;
    unk78 = 0;
    unk7c = 0;
    unk80 = 0;
}

/**
 * @brief Return zero as a floating-point value.
 * @return Zero.
 */
float CardListRow::func_00358F80()
{
    return 0.0f;
}

/** @brief Delete the object through its virtual destructor. */
void LibListObject::destroy()
{
    delete this;
}

void LibOrientedTransform::copy_translation(const LibVector4* value)
{
    transform_dirty = 1;
    copy_vector(&translation, value);
}

void LibOrientedTransform::set_orientation_components(float x, float y, float z, float w)
{
    transform_dirty = 1;
    orientation.x = x;
    orientation.y = y;
    orientation.z = z;
    orientation.w = w;
}

void LibOrientedTransform::copy_orientation(const LibVector4* value)
{
    transform_dirty = 1;
    copy_vector(&orientation, value);
}

void LibOrientedTransform::set_orientation(const LibVector4* value)
{
    transform_dirty = 1;
    copy_vector(&orientation, value);
}

/**
 * @brief Update the transform components and mark the transform dirty.
 * @param value Source vector.
 */
void LibOrientedTransform::convert_rotation(const LibVector4* value)
{
    transform_dirty = 1;
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&orientation), &value->x);
}

/**
 * @brief Update the transform components and mark the transform dirty.
 * @param value Source vector.
 */
void LibOrientedTransform::set_rotation_vector(const LibVector4* value)
{
    transform_dirty = 1;
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&orientation), &value->x);
}

/**
 * @brief Update the transform components and mark the transform dirty.
 * @param x Component value.
 * @param y Component value.
 * @param z Component value.
 */
void LibOrientedTransform::set_rotation(float x, float y, float z)
{
    float value[4];
    transform_dirty = 1;
    value[0] = x;
    value[1] = y;
    value[2] = z;
    value[3] = 1.0f;
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&orientation), value);
}

void LibOrientedTransform::copy_scale(const LibVector4* value)
{
    transform_dirty = 1;
    copy_vector(&scale, value);
}

void LibOrientedTransform::set_scale_vector(const LibVector4* value)
{
    transform_dirty = 1;
    copy_vector(&scale, value);
}

void LibOrientedTransform::set_scale(float x, float y, float z)
{
    transform_dirty = 1;
    scale.x = x;
    scale.y = y;
    scale.z = z;
}

s32 LibTransformOwner::get_box_cull_center(void* output)
{
    return 0;
}

s32 LibTransformOwner::set_fade_alpha(float value, float mode)
{
    s32 result = 1;

    if (!(value < 0.0f))
    {
        result = 0;
    }

    return result;
}

const LibVector4* LibTransformOwner::get_bounding_sphere()
{
    return &g_default_bounding_sphere;
}

LibTransformOwner* LibTransformOwner::clone()
{
    return 0;
}

void LibTransformOwner::release_clone()
{
}

/** @brief Called once the position reaches the target; the base version does nothing. */
void LibMovementState::on_arrived()
{
}

void LibWidgetAggregate::refresh_rows(s32 index)
{
}

void LibWidgetAggregate::arrange_rows(float value)
{
}

float LibWidgetAggregate::get_selected_width()
{
    return 0.0f;
}

void LibContainer::update_state()
{
}

void LibCallbackTransform::set_default_draw_bucket()
{
    draw_bucket = default_draw_bucket;
}

void LibDmaCallbacks::on_packet_notify(u32 value)
{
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

/** @brief Handle left on the pad, repeating while held; the base window ignores it. */
void FieldMenuWindow::on_left_repeat()
{
}

/** @brief Handle right on the pad, repeating while held; the base window ignores it. */
void FieldMenuWindow::on_right_repeat()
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
 * @brief Handle a press of the configured cancel button.
 * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
 * returns zero.
 */
u8 FieldMenuWindow::on_cancel()
{
    return 0;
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

/**
 * @brief Handle a press of the configured confirm button.
 * @return One to three to play that menu sound, four for the cursor sound, or zero for none; the base window
 * returns zero.
 */
u8 FieldMenuWindow::on_confirm()
{
    return 0;
}

/** @brief Destroy the embedded widgets in reverse construction order. */
CardFileRow::~CardFileRow()
{
}

/**
 * @brief Return the menu resource slot.
 * @return Resource slot.
 */
u32 CardMenuController::get_resource_slot()
{
    return resource_slot;
}

/**
 * @brief Report whether the windows are ready.
 * @return Ready flag.
 */
u8 CardMenuController::windows_ready()
{
    return unk40;
}

/**
 * @brief Return the Field save-data object.
 * @return Object pointer as a word.
 */
s32 CardMenuController::get_save_data()
{
    return reinterpret_cast<s32>(unk3c);
}

/**
 * @brief Report the controller's default list kind.
 * @return Always 4.
 */
s32 CardMenuController::get_default_list_kind()
{
    return 4;
}

/**
 * @brief Register the window that shows help lines.
 * @param value Help window.
 */
void FieldMenuController::set_help_window(void* value)
{
    help = value;
}

/**
 * @brief Store the argument the menu was opened with.
 * @param value Menu argument.
 */
void FieldMenuController::set_menu_argument(s8 value)
{
    menu_argument = value;
}

/**
 * @brief Return the argument the menu was opened with.
 * @return Menu argument, -128 when none was given.
 */
s8 FieldMenuController::get_menu_argument()
{
    return menu_argument;
}

/** @brief Default receiver hook. */
void FieldMenuController::unused_slot_68()
{
}

/**
 * @brief Return the receiver's selection object.
 * @return Null in the base implementation.
 */
FieldRecordSelection* FieldMenuController::selected_records()
{
    return 0;
}

/** @brief Default receiver hook. */
void FieldMenuController::unused_slot_70()
{
}

/** @brief Default receiver hook. */
void FieldMenuController::unused_slot_74()
{
}

/** @brief Default receiver hook. */
void FieldMenuController::unused_slot_78()
{
}

/**
 * @brief Default receiver hook.
 * @return Zero.
 */
s32 FieldMenuController::unused_slot_7c()
{
    return 0;
}

/**
 * @brief Default receiver hook.
 * @return Zero.
 */
s32 FieldMenuController::unused_slot_80()
{
    return 0;
}

/**
 * @brief Default receiver hook.
 * @return Zero.
 */
s32 FieldMenuController::unused_slot_84()
{
    return 0;
}

/**
 * @brief Add a node holding `value` to the end of the list.
 * @param value Pointer stored in the node. The caller owns it.
 */
void FieldWindowGridList::append(void* value)
{
    FieldListNode* node = new (0) FieldListNode;

    if (node != 0)
    {
        FieldListNode* tail;
        node->value = value;
        node->next = 0;
        tail = head;

        while (tail->next != 0)
        {
            tail = tail->next;
        }

        tail->next = node;
        count++;
    }
}

/**
 * @brief Add a node holding `value` to the end of the list.
 * @param value Pointer stored in the node. The caller owns it.
 */
void FieldWindowTextList::append(void* value)
{
    FieldListNode* node = new (0) FieldListNode;

    if (node != 0)
    {
        FieldListNode* tail;
        node->value = value;
        node->next = 0;
        tail = head;

        while (tail->next != 0)
        {
            tail = tail->next;
        }

        tail->next = node;
        count++;
    }
}

/**
 * @brief Return the node at `index`. Index zero is the first node after the sentinel.
 * @param index Zero-based index among the value nodes.
 * @return The node at that index, or null if the list ends first.
 */
FieldListNode* FieldWindowTextList::at(s32 index)
{
    FieldListNode* node = head->next;
    s32 step;

    for (step = 0; step < index; step++)
    {
        if (node == 0)
        {
            return 0;
        }

        node = node->next;
    }

    return node;
}

/**
 * @brief Add a node holding `value` to the end of the list.
 * @param value Pointer stored in the node. The caller owns it.
 */
void FieldWindowPanelList::append(void* value)
{
    FieldListNode* node = new (0) FieldListNode;

    if (node != 0)
    {
        FieldListNode* tail;
        node->value = value;
        node->next = 0;
        tail = head;

        while (tail->next != 0)
        {
            tail = tail->next;
        }

        tail->next = node;
        count++;
    }
}
