#include "overlays/3454-00/interface/tactical_skill_window.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/interface/battle_camp.h"

/**
 * @brief Set a widget's position.
 * @param widget Widget.
 * @param x Horizontal position.
 * @param y Vertical position.
 */
static inline void set_widget_position(LibWidget* widget, float x, float y)
{
    widget->rect.x = x;
    widget->rect.y = y;
}

/**
 * @brief Underline the selected skill.
 * @param self Tactical skill window.
 */
static inline void underline_skill(BattleTacticalSkillWindow* self)
{
    set_widget_position(&self->skill_underline, 40.0f, self->selected_row * 27 + 48);
    self->skill_underline.rect.width = self->skill_rows[self->selected_row].width;
    self->skill_underline.needs_redraw = 1;
}

/**
 * @brief Underline the selected option.
 * @param self Tactical skill window.
 */
static inline void underline_option(BattleTacticalSkillWindow* self)
{
    set_widget_position(&self->option_underline, 344.0f, 40.0f + (self->option_top + self->selected_option * 27));
    self->option_underline.rect.width = self->option_rows[self->selected_option].width;
    self->option_underline.needs_redraw = 1;
}

/**
 * @brief Move a list selection by the pad.
 * @param buttons Pressed buttons.
 * @param index Selected row.
 * @param count Number of rows.
 * @return New row.
 */
static inline s32 moved_row(s32 buttons, s32 index, const s32& count)
{
    s32 next = index;

    if (buttons & 0x10)
    {
        if (index > 0)
        {
            next = index - 1;
        }
    }
    else if ((buttons & 0x40) && index < count - 1)
    {
        next = index + 1;
    }

    return next;
}

/**
 * @brief Open the window, let the player turn tactical skills on and off or choose an aura or what to preserve, then
 *        close it.
 */
void BattleTacticalSkillWindow::update_state()
{
    switch (step)
    {
    case SKILL_WINDOW_OPENING:
        load_tactical_skills(windows);
        fill_tactical_skills(this);
        skill_frame.transition_state = 1;
        step++;
        break;
    case 2:
        if (is_equal(skill_frame.transition_state, 0))
        {
            set_tactical_skills_shown(this, 1);
            skill_cursor.snap_to(36.0f, selected_row * 27 + 38);
            underline_skill(this);
            previous_training = skill_states[3];
            windows->factor_tooltip->hide();
            step++;
        }

        break;
    case SKILL_WINDOW_CHOOSING:
        if (skill_cursor.arrived != 0)
        {
            underline_skill(this);
            chosen_skill = row_skills[selected_row];
            BattleMenuWindows* menu = windows;

            if (menu->is_page_interrupted != 0)
            {
                chosen_skill = -1;
                step = SKILL_WINDOW_CLOSING;
                return;
            }

            s32 pressed = menu->pressed_buttons;
            const u16* buttons = g_field_runtime->button_map->buttons;

            if (pressed & buttons[3])
            {
                s32 choice = chosen_skill;

                if (choice < 2)
                {
                    return;
                }

                if (choice == 3 && has_toggled_training != 0)
                {
                    menu->pending_sound = 3;
                    return;
                }

                s8* setting = &skill_states[choice];
                s8 value = -*setting;
                *setting = value;
                BattleTextEntry* row = &skill_rows[selected_row];
                row->text.tint = value > 0 ? 0x808080L : 0x505050L;
                row->text.needs_redraw = 1;
                windows->pending_sound = 0;
                return;
            }

            if (pressed & buttons[0])
            {
                s32 choice = chosen_skill;

                if (choice < 2)
                {
                    menu->pending_sound = 1;
                    step = SKILL_WINDOW_CLOSING;
                    return;
                }

                if (choice == 4 || choice == 5)
                {
                    menu->pending_sound = 1;
                    step = SKILL_WINDOW_OPENING_OPTIONS;
                    return;
                }
            }
            else if (pressed & buttons[1])
            {
                menu->pending_sound = 2;
                chosen_skill = -1;
                step = SKILL_WINDOW_CLOSING;
                return;
            }

            s32 index = selected_row;
            s32 next = moved_row(menu->repeated_buttons, selected_row, row_count);

            if (next != index)
            {
                selected_row = next;
                skill_cursor.set_move_target(36.0f, (float)(next * 27 + 38), 0.05f);
                windows->pending_sound = 0;
                windows->factor_tooltip->hide();
            }
            else
            {
                menu->factor_tooltip->show_text(chosen_skill + 0x528, 40.0f, next * 27 + 53, 18.0f);
            }
        }

        break;
    case SKILL_WINDOW_CLOSING:
        if (previous_training != skill_states[3])
        {
            has_toggled_training = 1;
        }

        windows->factor_tooltip->hide();
        set_tactical_skills_shown(this, 0);
        store_tactical_skills(windows);
        skill_frame.transition_state = 5;
        step++;
        break;
    case SKILL_WINDOW_WAITING_FOR_FRAME:
        if (is_equal(skill_frame.transition_state, 0))
        {
            step = SKILL_WINDOW_IDLE;
            visible = 0;
        }

        break;
    case SKILL_WINDOW_OPENING_OPTIONS:
        windows->factor_tooltip->hide();
        fill_skill_options(this);
        skill_cursor.alpha = 64.0f;
        skill_cursor.needs_redraw = 1;
        option_cursor.enabled = 1;
        option_cursor.place_at(skill_cursor.position.x, skill_cursor.position.y);
        option_cursor.arrived = 1;
        option_cursor.set_move_target(340.0f, 30.0f + (option_top + selected_option * 27), 0.16f);
        option_frame.transition_state = 1;
        step++;
        break;
    case 7:
        if (is_equal(option_frame.transition_state, 0) && option_cursor.arrived != 0)
        {
            BattleTextEntry* row = option_rows;

            for (s32 i = 0; i < option_count; i++, row++)
            {
                row->text.enabled = 1;
            }

            option_box.enabled = 1;
            option_underline.enabled = 1;
            underline_option(this);
            step++;
        }

        break;
    case SKILL_WINDOW_CHOOSING_OPTION:
        if (option_cursor.arrived != 0)
        {
            underline_option(this);
            chosen_option = option_values[selected_option];
            BattleMenuWindows* menu = windows;

            if (menu->is_page_interrupted != 0)
            {
                chosen_option = -1;
                step++;
                return;
            }

            s32 pressed = menu->pressed_buttons;
            const u16* buttons = g_field_runtime->button_map->buttons;

            if (pressed & buttons[0])
            {
                menu->pending_sound = 1;
                s8 value = chosen_option + 1;
                s8* setting = &skill_states[chosen_skill];

                if (*setting < 0)
                {
                    value = -value;
                }

                *setting = value;
                step++;
                return;
            }

            if (pressed & buttons[1])
            {
                menu->pending_sound = 2;
                chosen_option = -1;
                step++;
                return;
            }

            s32 index = selected_option;
            s32 next = moved_row(menu->repeated_buttons, index, option_count);

            if (next != index)
            {
                selected_option = next;
                option_cursor.set_move_target(340.0f, 30.0f + (option_top + selected_option * 27), 0.05f);
                windows->pending_sound = 0;
                windows->factor_tooltip->hide();
            }
            else
            {
                menu->factor_tooltip->show_text(chosen_option + option_help_text, 344.0f, 45.0f + (option_top + next * 27), 18.0f);
            }
        }

        break;
    case SKILL_WINDOW_CLOSING_OPTIONS:
    {
        windows->factor_tooltip->hide();
        BattleTextEntry* row = option_rows;

        for (s32 i = 0; i < option_count; i++, row++)
        {
            row->text.enabled = 0;
        }

        option_box.enabled = 0;
        option_underline.enabled = 0;
        option_cursor.set_move_target(skill_cursor.position.x, skill_cursor.position.y, 0.16f);
        option_frame.transition_state = 5;
        step++;
        break;
    }
    case 10:
        if (is_equal(option_frame.transition_state, 0) && option_cursor.arrived != 0)
        {
            option_cursor.enabled = 0;
            skill_cursor.alpha = 128.0f;
            skill_cursor.needs_redraw = 1;
            step = SKILL_WINDOW_CHOOSING;
        }

        break;
    }
}

/**
 * @brief Fill the right side of the tactical skill window: the learned auras, or whether to preserve HP or MP.
 * @param self Tactical skill window.
 */
void fill_skill_options(BattleTacticalSkillWindow* self)
{
    self->option_top = self->selected_row * 27 + 24;
    self->option_frame.rect.y = self->option_top;
    s32 skill = self->chosen_skill;
    s32 current = self->skill_states[skill];

    if (current < 0)
    {
        current = -current;
    }

    if (skill == 4)
    {
        s32 count = 0;
        float frame_width = 0.0f;
        BattleTextEntry* row = self->option_rows;
        u8* value = self->option_values;
        s32 text_slot = self->windows->text_slot;
        u8 learned_auras = self->learned_auras;
        float y = 16.0f + self->option_top;

        for (s32 aura = 0; aura < 7; aura++, learned_auras >>= 1)
        {
            if (learned_auras & 1)
            {
                lib_text_set_resource(&row->text, text_slot, aura + 0x52F, 0);
                row->text.rect.x = 344.0f;
                row->text.rect.y = y;
                float width = lib_text_measure_bounds(&row->text)->width;
                row->width = width;

                if (!(width <= frame_width))
                {
                    frame_width = width;
                }

                if (aura == current - 1)
                {
                    self->selected_option = count;
                    self->option_box.rect.width = width;
                    self->option_box.rect.y = y;
                }

                *value = aura;
                row++;
                value++;
                y += 27.0f;
                count++;
            }
        }

        self->option_frame.rect.width = 20.0f + (32.0f + frame_width);
        self->option_frame.rect.height = count * 27 + 32;
        self->option_count = count;
        self->option_help_text = 0x536;
        return;
    }

    s32 count = 0;
    s32 text_slot = self->windows->text_slot;
    BattleTextEntry* row = self->option_rows;
    u8* value = self->option_values;
    float frame_width = 0.0f;
    float y = 16.0f + self->option_top;

    for (s32 i = 0; i < 2; i++)
    {
        lib_text_set_resource(&row->text, text_slot, i + 0x53D, 0);
        row->text.rect.x = 344.0f;
        row->text.rect.y = y;
        float width = lib_text_measure_bounds(&row->text)->width;
        row->width = width;

        if (!(width <= frame_width))
        {
            frame_width = width;
        }

        if (i == current - 1)
        {
            self->selected_option = count;
            self->option_box.rect.width = width;
            self->option_box.rect.y = y;
        }

        *value = i;
        row++;
        y += 27.0f;
        value++;
        count++;
    }

    self->option_frame.rect.width = 20.0f + (32.0f + frame_width);
    self->option_frame.rect.height = 86.0f;
    self->option_count = 2;
    self->option_help_text = 0x53F;
}

/**
 * @brief Fill the left side of the tactical skill window with the skills the member has. Skills that are off are
 *        gray.
 * @param self Tactical skill window.
 */
void fill_tactical_skills(BattleTacticalSkillWindow* self)
{
    s32 count = 0;
    BattleTextEntry* text = self->skill_rows;
    u8* shown = self->row_skills;
    s32 i;
    s32 y;
    self->option_arrows[0].visible = 0;
    self->option_arrows[1].visible = 0;
    s8* state = self->skill_states;
    i = 0;
    y = 0x18;
    s32 resource = self->windows->text_slot;

    for (; i < 7; i++)
    {
        s32 setting = *state++;

        if (setting != 0)
        {
            lib_text_set_resource(&text->text, resource, i + 0x521, 0);
            text->text.rect.x = 40.0f;
            text->text.rect.y = y;
            text->text.tint = setting > 0 ? 0x808080L : 0x505050L;
            text->width = lib_text_measure_bounds(&text->text)->width;

            if (i == 4 || i == 5)
            {
                LibImageWidget* arrow = &self->option_arrows[i - 4];
                arrow->rect.y = y;
                arrow->needs_redraw = 1;
                arrow->visible = 1;
            }

            *shown = i;
            text++;
            shown++;
            y += 0x1B;
            count++;
        }
    }

    self->row_count = count;
    float scale = count * 0x1B + 0x20;
    self->skill_frame.rect.height = scale;
    self->hint_image.rect.y = -4.0f + scale;
    self->hint_image.needs_redraw = 1;
}

/**
 * @brief Show or hide the left side of the tactical skill window.
 * @param self Tactical skill window.
 * @param is_shown One to show it.
 */
void set_tactical_skills_shown(BattleTacticalSkillWindow* self, u8 is_shown)
{
    BattleTextEntry* row = self->skill_rows;

    for (s32 i = 0; i < self->row_count; i++, row++)
    {
        row->text.enabled = is_shown;
    }

    self->option_arrows[0].enabled = is_shown;
    self->option_arrows[1].enabled = is_shown;
    self->hint_image.enabled = is_shown;
    self->skill_cursor.enabled = is_shown;
    self->skill_underline.enabled = is_shown;
}

/**
 * @brief Set the tactical skill window up with the skills on the left and the options on the right, all hidden.
 * @param windows Menu windows that own it.
 * @return One on success, else zero.
 */
s32 BattleTacticalSkillWindow::init_tactical_window(BattleMenuWindows* windows)
{
    bool is_skill_frame_ready;
    bool is_option_frame_ready;
    this->windows = windows;
    lib_container_init(this, 0, 0, 5, 0.0f, 0.0f, 0.0f);
    type_id = 0x7FF3;

    if (lib_panel_init_rectangle(&skill_frame, 0, 8.0f, 8.0f, 312.0f, 0.0f, 88.0f) == 0)
    {
        is_skill_frame_ready = 0;
    }
    else
    {
        skill_frame.draws_itself = 0;
        is_skill_frame_ready = 1;
    }

    if (!is_skill_frame_ready)
    {
        return 0;
    }

    lib_container_attach_widget(this, &skill_frame);

    if (lib_image_widget_init(&hint_image, MENU_IMAGE_TACTICAL_SKILL_HINT, 0, 0, 0, 0, 155.0f, 0.0f) == 0)
    {
        return 0;
    }

    hint_image.enabled = 0;
    lib_container_attach_widget(this, &hint_image);
    BattleTextEntry* skill_row = skill_rows;

    for (s32 i = 0; i < 7; i++, skill_row++)
    {
        if (lib_text_init_resource_rectangle(&skill_row->text, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0) == 0)
        {
            return 0;
        }

        skill_row->text.enabled = 0;
        lib_container_attach_widget(this, &skill_row->text);
    }

    LibImageWidget* arrow = option_arrows;

    for (s32 i = 0; i < 2; i++, arrow++)
    {
        if (lib_image_widget_init(arrow, MENU_IMAGE_OPTION_ARROW, 0, 0, 0, 0, 296.0f, 0.0f) == 0)
        {
            return 0;
        }

        arrow->enabled = 0;
        lib_container_attach_widget(this, arrow);
    }

    if (lib_moving_widget_init_position(&skill_cursor, 0.0f, 0.0f) == 0)
    {
        return 0;
    }

    skill_cursor.enabled = 0;
    lib_container_attach_widget(this, &skill_cursor);

    if (lib_marker_init_rectangle(&skill_underline, 0.0f, 0.0f, 0.0f, 2.25f) == 0)
    {
        return 0;
    }

    skill_underline.enabled = 0;
    lib_container_attach_widget(this, &skill_underline);

    if (lib_panel_init_rectangle(&option_frame, 0, 312.0f, 0.0f, 0.0f, 0.0f, 88.0f) == 0)
    {
        is_option_frame_ready = 0;
    }
    else
    {
        option_frame.draws_itself = 0;
        is_option_frame_ready = 1;
    }

    if (!is_option_frame_ready)
    {
        return 0;
    }

    lib_container_attach_widget(this, &option_frame);

    if (lib_selection_box_init(&option_box, 344.0f, 0.0f, 0.0f, 27.0f) == 0)
    {
        return 0;
    }

    option_box.enabled = 0;
    lib_container_attach_widget(this, &option_box);
    BattleTextEntry* option_row = option_rows;

    for (s32 i = 0; i < 7; i++, option_row++)
    {
        if (lib_text_init_resource_rectangle(&option_row->text, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0) == 0)
        {
            return 0;
        }

        option_row->text.enabled = 0;
        lib_container_attach_widget(this, &option_row->text);
    }

    if (lib_moving_widget_init_position(&option_cursor, 0.0f, 0.0f) == 0)
    {
        return 0;
    }

    option_cursor.enabled = 0;
    lib_container_attach_widget(this, &option_cursor);

    if (lib_marker_init_rectangle(&option_underline, 0.0f, 0.0f, 0.0f, 2.25f) == 0)
    {
        return 0;
    }

    option_underline.enabled = 0;
    lib_container_attach_widget(this, &option_underline);
    visible = 0;
    return 1;
}
