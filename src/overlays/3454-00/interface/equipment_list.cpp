#include "overlays/3454-00/interface/equipment_list.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/interface/battle_camp.h"

/** @brief Run the list of equipped items: move the selection, show the factors of the selected item and report a choice or a cancel. */
void BattleEquipmentList::update_state()
{
    if (refresh_pending != 0)
    {
        refresh_rows(top_row);
        refresh_pending = 0;
    }

    if (step == LIST_IDLE)
    {
        return;
    }

    switch (step)
    {
    case LIST_OPENING:
        windows->factor_tooltip->hide();
        list_frame.transition_state = 1;
        step++;
        break;
    case 2:
        if (is_equal(list_frame.transition_state, 0))
        {
            set_equipment_list_visible(1);
            start_selection(0, 0, entry_count);
            step++;
        }

        break;
    case LIST_CHOOSING:
        if (ready_for_input())
        {
            s32 choice = poll_choice();

            if (choice > 0)
            {
                windows->pending_sound = 1;
                step = LIST_IDLE;
            }
            else if (choice < 0)
            {
                windows->pending_sound = 2;
                step = LIST_IDLE;
            }

            if (choice != 0)
            {
                step = LIST_IDLE;
                return;
            }

            if (!handle_list_input())
            {
                u16 factor_texts[8];
                get_equipped_factor_texts(windows, factor_texts, selected_entry - 1);
                windows->factor_tooltip->show_factor_tooltip(factor_texts, 36.0f, 179.0f + 41.0f * cursor_cell, 18.0f);
            }
            else
            {
                windows->factor_tooltip->hide();
            }
        }

        update_scroll();
        break;
    case LIST_CLOSING:
        set_equipment_list_visible(0);
        windows->factor_tooltip->hide();
        list_frame.transition_state = 5;
        step++;
        break;
    case 5:
        if (is_equal(list_frame.transition_state, 0))
        {
            step = LIST_IDLE;
            visible = 0;
        }

        break;
    }
}

/**
 * @brief Read the width of the selected item's name.
 * @return Width.
 */
float BattleEquipmentList::get_selected_width()
{
    return item_names[cursor_cell].width;
}

/**
 * @brief Set a number that messages can refer to.
 * @param runtime Runtime that holds the message numbers.
 * @param index Index of the number.
 * @param value New value.
 */
static inline void set_message_number(FieldRuntime* runtime, u32 index, s16 value)
{
    runtime->message_arguments[index] = value;
}

/**
 * @brief Write the names of the four equipped items and narrow the long ones.
 * @param index First row shown.
 */
void BattleEquipmentList::refresh_rows(s32 index)
{
    s32 texts = windows->text_slot;
    BattleText178720Entry* name = item_names;

    for (s32 i = 0; i < 4; i++, index++, name++)
    {
        s32 item = windows->new_equipment[index];
        s32 text;

        if (item != 0)
        {
            set_message_number(g_field_runtime, i + 0x1C, item);
            text = EQUIPMENT_TEXT_ITEM_NAMES + i;
        }
        else
        {
            text = EQUIPMENT_TEXT_NOTHING;
        }

        name->text.func_004C67C0(texts, text);
        float scale = name->text.extent.width;

        if (!(scale <= 304.0f))
        {
            name->text.draw_scale = 304.0f / scale;
            scale = 304.0f;
            name->text.needs_redraw = 1;
        }

        name->width = scale;
    }
}

/**
 * @brief Show or hide the equipment list with all of its labels, names and images.
 * @param is_visible Nonzero to show the list.
 */
void BattleEquipmentList::set_equipment_list_visible(s8 is_visible)
{
    image.enabled = is_visible;
    item_names[0].text.enabled = is_visible;
    item_names[1].text.enabled = is_visible;
    item_names[2].text.enabled = is_visible;
    item_names[3].text.enabled = is_visible;
    selection_underline.enabled = is_visible;
    slot_labels[0].enabled = is_visible;
    slot_labels[1].enabled = is_visible;
    slot_labels[2].enabled = is_visible;
    slot_labels[3].enabled = is_visible;
    list_cursor.enabled = is_visible;
}

/**
 * @brief Set up the list of the four equipment slots with a label and an item name for each.
 * @param self Equipment list.
 * @param owner Owner of the menu windows.
 * @return Nonzero on success.
 */
s32 init_equipment_list(BattleEquipmentList* self, BattleMenuWindows* owner)
{
    self->windows = owner;
    lib_container_init(self, 8.0f, 124.0f, 5, 0, 0.0f, 0);
    self->type_id = 0x7FF5;

    if (!self->list_frame.init_frame(348.0f, 192.0f))
    {
        return 0;
    }

    lib_container_attach_widget(self, &self->list_frame);

    if (lib_image_widget_init(&self->image, MENU_IMAGE_EQUIPMENT_HINT, 0, 0, 0, 0, 220.0f, 180.0f) == 0)
    {
        return 0;
    }

    lib_container_attach_widget(self, &self->image);
    BattleText178720Entry* name = self->item_names;

    for (s32 i = 0; i < 4; i++, name++)
    {
        if (name->text.func_004C6910(0x1C) == 0)
        {
            return 0;
        }

        name->text.rect.x = 28.0f;
        name->text.rect.y = 25.0f + 41.0f * i;
        name->text.rect.width = 304.0f;
        name->text.rect.height = 24.0f;
        name->text.needs_redraw = 1;
        lib_container_attach_widget(self, &name->text);
    }

    if (lib_marker_init_rectangle(&self->selection_underline, 28.0f, 49.0f, 0.0f, 2.25f) == 0)
    {
        return 0;
    }

    lib_container_attach_widget(self, &self->selection_underline);
    s32 texts = self->windows->text_slot;
    LibTextWidget* label = self->slot_labels;

    for (s32 i = 0; i < 4; i++, label++)
    {
        if (lib_text_init_resource_rectangle(label, 28.0f, 12.0f + 41.0f * i, 0.0f, 0.0f, texts, EQUIPMENT_TEXT_SLOT_LABELS + i, 1) == 0)
        {
            return 0;
        }

        label->draw_scale = 0.8f;
        label->draw_scale_y = 0.5f;
        label->needs_redraw = 1;
        label->tint = 0x505080;
        label->needs_redraw = 1;
        lib_container_attach_widget(self, label);
    }

    if (lib_moving_widget_init_position(&self->list_cursor, 28.0f, 39.0f) == 0)
    {
        return 0;
    }

    lib_container_attach_widget(self, &self->list_cursor);
    self->set_equipment_list_visible(0);
    self->configure_layout(4, 1, 4, 316.0f, 41.0f, 3.0f);
    self->step = LIST_IDLE;
    self->visible = 0;
    return 1;
}
