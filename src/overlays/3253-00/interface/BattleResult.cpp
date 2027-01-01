#include "overlays/3454-00/interface/BattleResult.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3253-00/interface/image_lib.h"
#include "overlays/3253-00/interface/result_widgets.h"
#include "main/input.h"

#define VISIBLE_TROPHY_COUNT 6
#define TROPHY_TEXT_BASE 0x3F4
#define TACTICAL_SKILL_TEXT_BASE 0x520
#define ITEM_TEXT_BASE 0x543
#define YES_TEXT 0xA55
#define ARROW_IMAGE 0x4E
#define CARD_SLOT_ARGUMENT 31
#define DIALOG_LAYER_OFFSET 0x10
#define DIALOG_TEXT_TINT 0x288080

/** Text number of each message. */
extern u16 g_result_messages[];

extern BattleResultNumberPlace g_win_number_places[];

extern BattleResultNumberPlace g_level_up_number_places[];

/** Message and choice window of each trophy page step, from BATTLE_TROPHY_ASK_TO_SAVE. */
extern BattleTrophyDialog g_trophy_dialogs[];

/** @brief Run the open page and its windows, and play the sound they asked for. */
void BattleResultWindow::update()
{
    if (g_field_runtime->visible != 0 && g_field_runtime->updates_enabled != 0)
    {
        if (page != BATTLE_RESULT_PAGE_NONE)
        {
            FieldRuntime* runtime = g_field_runtime;
            held_buttons = runtime->inputs[0].held;
            pressed_buttons = runtime->inputs[0].pressed;
            repeated_buttons = runtime->inputs[0].repeated;
            const u16* buttons = g_field_runtime->button_map->buttons;
            is_button_pressed = (pressed_buttons & (buttons[0] | buttons[1])) != 0;

            switch (page)
            {
            case BATTLE_RESULT_PAGE_WIN:
                update_win_page();
                break;
            case BATTLE_RESULT_PAGE_LEVEL_UP:
                update_level_up_page();
                break;
            case BATTLE_RESULT_PAGE_TROPHIES:
                update_trophy_page();
                break;
            }

            if (dialog_step != BATTLE_RESULT_DIALOG_IDLE)
            {
                update_dialogs();
            }
        }
    }
    else
    {
        repeated_buttons = 0;
        pressed_buttons = 0;
        held_buttons = 0;
    }

    if (sound >= 0)
    {
        resident_sound_play(g_sound, sound, 0, 0, 0x7F, 0x40, 0);
        sound = BATTLE_RESULT_SOUND_NONE;
    }
}

/**
 * @brief Set up the arrows above and below the trophies.
 * @param arrows Scroll arrows.
 * @param layer Draw layer.
 * @return False when out of memory.
 */
static inline bool create_arrows(BattleScrollArrows* arrows, s32 layer)
{
    lib_container_init(arrows, 0.0f, 0.0f, 0, 9, 0.0f, layer);
    arrows->set_type_id(0x7FFC);

    LibImageWidget* arrow = arrows->images;

    for (s32 i = 0; i < 2; i++, arrow++)
    {
        if (lib_image_widget_init(arrow, i + ARROW_IMAGE, 0, 0, 0, 0, 112.0f, 94.0f + 212.0f * i) == 0)
        {
            return false;
        }

        arrow->visible = 0;
        lib_container_attach_widget(arrows, arrow);
    }

    return true;
}

/** @brief Show the arrows of the directions that the list can scroll to. */
inline void BattleResultWindow::show_arrows()
{
    bool up;
    bool down;

    if (first_trophy == 0)
    {
        up = true;
        down = false;
    }
    else if (first_trophy == last_first_trophy)
    {
        up = false;
        down = true;
    }
    else
    {
        up = down = true;
    }

    BattleScrollArrows* shown = arrows;
    shown->images[0].visible = up;
    shown->images[1].visible = down;
}

/** @brief Scroll by one trophy with up and down, or go on to the offer to save. */
inline void BattleResultWindow::scroll_trophies()
{
    u16 buttons = repeated_buttons;
    bool moved = false;

    if (buttons & PAD_UP)
    {
        if (first_trophy < last_first_trophy)
        {
            first_trophy++;
            lines[0]->step = BATTLE_RESULT_LINE_SLIDE_OUT;

            for (s32 i = 0; i < VISIBLE_TROPHY_COUNT - 1; i++)
            {
                BattleResultLine* line = lines[i + 1];
                line->moves_down = 1;
                line->step = BATTLE_RESULT_LINE_MOVE;
                lines[i] = line;
            }

            BattleResultLine* line = create_trophy_line(VISIBLE_TROPHY_COUNT - 1, first_trophy + (VISIBLE_TROPHY_COUNT - 1));

            if (line == 0)
            {
                debug_report_error(783, g_battle_result_cpp_name, 0x74BAE7, 0, 0, 0, 0);
            }

            line->step = BATTLE_RESULT_LINE_RETURN;
            lines[VISIBLE_TROPHY_COUNT - 1] = line;
            moved = true;
        }
    }
    else if (buttons & PAD_DOWN)
    {
        if (first_trophy > 0)
        {
            first_trophy--;
            lines[VISIBLE_TROPHY_COUNT - 1]->step = BATTLE_RESULT_LINE_SLIDE_OUT;

            for (s32 i = VISIBLE_TROPHY_COUNT - 1; i > 0; i--)
            {
                BattleResultLine* line = lines[i - 1];
                line->moves_down = 0;
                line->step = BATTLE_RESULT_LINE_MOVE;
                lines[i] = line;
            }

            BattleResultLine* line = create_trophy_line(0, first_trophy);

            if (line == 0)
            {
                debug_report_error(802, g_battle_result_cpp_name, 0x74BAE7, 0, 0, 0, 0);
            }

            line->step = BATTLE_RESULT_LINE_RETURN;
            lines[0] = line;
            moved = true;
        }
    }

    if (moved)
    {
        sound = BATTLE_RESULT_SOUND_CURSOR;
        finished_animations = 0;
        awaited_animations = VISIBLE_TROPHY_COUNT + 1;
        step--;
    }
    else if (is_button_pressed)
    {
        if (arrows != 0)
        {
            arrows->destroy();
            arrows = 0;
        }

        sound = BATTLE_RESULT_SOUND_CONFIRM;
        is_save_prompt_open = true;
        step = -BATTLE_TROPHY_ASK_TO_SAVE;
    }
}

/** @brief Start saving when the card holds a trophy collection, or else tell what is wrong with it. */
inline void BattleResultWindow::handle_check_outcome()
{
    switch (save_task->outcome)
    {
    case LIB_SYSTEM_SAVE_OUTCOME_COLLECTION_FOUND:
    case LIB_SYSTEM_SAVE_OUTCOME_WRITTEN:
        lib_system_save_start(save_task, card_slot, LIB_SYSTEM_SAVE_OPERATION_WRITE_COLLECTION);
        step = -BATTLE_TROPHY_SAVING;
        break;
    case LIB_SYSTEM_SAVE_OUTCOME_NO_PS2_CARD:
        sound = BATTLE_RESULT_SOUND_ERROR;
        step = -BATTLE_TROPHY_NO_CARD;
        break;
    case LIB_SYSTEM_SAVE_OUTCOME_UNFORMATTED:
        sound = BATTLE_RESULT_SOUND_ERROR;
        step = -BATTLE_TROPHY_UNFORMATTED;
        break;
    case LIB_SYSTEM_SAVE_OUTCOME_NO_COLLECTION:
    case LIB_SYSTEM_SAVE_OUTCOME_NOTHING_TO_READ:
    case LIB_SYSTEM_SAVE_OUTCOME_NO_SPACE:
        sound = BATTLE_RESULT_SOUND_ERROR;
        step = -BATTLE_TROPHY_NO_COLLECTION;
        break;
    case LIB_SYSTEM_SAVE_OUTCOME_COLLECTION_LOST:
        sound = BATTLE_RESULT_SOUND_ERROR;
        step = -BATTLE_TROPHY_CANNOT_SAVE;
        break;
    case LIB_SYSTEM_SAVE_OUTCOME_BAD_TROPHY_DATA:
    // TODO: I haven't worked out what reports this one.
    case -15:
        sound = BATTLE_RESULT_SOUND_ERROR;
        step = -BATTLE_TROPHY_DATA_DIFFERS;
        break;
    default:
        sound = BATTLE_RESULT_SOUND_ERROR;
        step = -BATTLE_TROPHY_CARD_ERROR;
        break;
    }
}

/** @brief Tell whether the trophies were saved. */
inline void BattleResultWindow::handle_save_outcome()
{
    switch (save_task->outcome)
    {
    case LIB_SYSTEM_SAVE_OUTCOME_WRITTEN:
        sound = BATTLE_RESULT_SOUND_SAVED;
        was_saved = true;
        step = -BATTLE_TROPHY_SAVED;
        break;
    case LIB_SYSTEM_SAVE_OUTCOME_NO_PS2_CARD:
        sound = BATTLE_RESULT_SOUND_ERROR;
        step = -BATTLE_TROPHY_NO_CARD;
        break;
    case LIB_SYSTEM_SAVE_OUTCOME_UNFORMATTED:
        sound = BATTLE_RESULT_SOUND_ERROR;
        step = -BATTLE_TROPHY_UNFORMATTED;
        break;
    case LIB_SYSTEM_SAVE_OUTCOME_NO_COLLECTION:
    case LIB_SYSTEM_SAVE_OUTCOME_NOTHING_TO_READ:
    case LIB_SYSTEM_SAVE_OUTCOME_NO_SPACE:
        sound = BATTLE_RESULT_SOUND_ERROR;
        step = -BATTLE_TROPHY_NO_COLLECTION;
        break;
    case LIB_SYSTEM_SAVE_OUTCOME_COLLECTION_LOST:
        sound = BATTLE_RESULT_SOUND_ERROR;
        step = -BATTLE_TROPHY_CANNOT_SAVE;
        break;
    case LIB_SYSTEM_SAVE_OUTCOME_BAD_TROPHY_DATA:
    // TODO: I haven't worked out what reports this one.
    case -15:
        sound = BATTLE_RESULT_SOUND_ERROR;
        step = -BATTLE_TROPHY_DATA_DIFFERS;
        break;
    default:
        sound = BATTLE_RESULT_SOUND_ERROR;
        step = -BATTLE_TROPHY_SAVE_FAILED;
        break;
    }
}

/** @brief Run the page of the new trophies and the offer to save them. */
void BattleResultWindow::update_trophy_page()
{
    switch (step)
    {
    case BATTLE_TROPHY_SET_UP:
    {
        clear_page();
        BattleResultHeading* title = create_widget<BattleResultHeading>(690, g_battle_result_cpp_name);

        if (title == 0)
        {
            debug_report_error(692, g_battle_result_cpp_name, 0x74BAE5, 0, 0, 0, 0);
        }

        if (!init_result_heading(title, layer, BATTLE_RESULT_TITLE_TROPHIES, 0, 80.0f))
        {
            debug_report_error(695, g_battle_result_cpp_name, 0x74BAE6, 0, 0, 0, 0);
        }

        lib_queue_display_object(g_field_runtime, title);
        title->state = BATTLE_RESULT_HEADING_APPEAR;
        heading = title;
        timer = 15.0f;
        first_trophy = 0;
        s32 count = trophy_report.count;
        s32 rest;

        if (count <= VISIBLE_TROPHY_COUNT)
        {
            rest = 0;
        }
        else
        {
            rest = count - VISIBLE_TROPHY_COUNT;
            count = VISIBLE_TROPHY_COUNT;
        }

        line_count = count;
        awaited_animations = count;
        last_first_trophy = rest;

        if (rest > 0)
        {
            arrows = new (716, g_battle_result_cpp_name) BattleScrollArrows;

            if (arrows == 0)
            {
                debug_report_error(718, g_battle_result_cpp_name, 0x74BAE8, 0, 0, 0, 0);
            }

            if (!create_arrows(arrows, layer))
            {
                debug_report_error(721, g_battle_result_cpp_name, 0x74BAE9, 0, 0, 0, 0);
            }

            lib_queue_display_object(g_field_runtime, arrows);
        }

        step++;
        break;
    }
    case BATTLE_TROPHY_ADD_LINES:
        timer -= g_field_runtime->rate;

        if (timer <= 0.0f)
        {
            if (created_lines < line_count)
            {
                BattleResultLine* line = create_trophy_line(created_lines, created_lines);

                if (line == 0)
                {
                    debug_report_error(736, g_battle_result_cpp_name, 0x74BAE7, 0, 0, 0, 0);
                }

                line->step = BATTLE_RESULT_LINE_SLIDE_IN;
                lines[created_lines] = line;
                created_lines++;
            }

            timer = 2.0f;

            if (created_lines == line_count)
            {
                step++;
            }
        }

        break;
    case BATTLE_TROPHY_WAIT_FOR_LINES:
        if (finished_animations < awaited_animations)
        {
            break;
        }

        if (arrows != 0)
        {
            show_arrows();
        }

        step++;
    case BATTLE_TROPHY_SCROLL:
        scroll_trophies();
        break;
    case BATTLE_TROPHY_ASK_TO_SAVE:
        if (are_dialogs_settled())
        {
            if (yes_no_window->result == 1)
            {
                step = -BATTLE_TROPHY_CHOOSE_SLOT;
            }
            else
            {
                step = BATTLE_TROPHY_CLOSE;
            }
        }

        break;
    case BATTLE_TROPHY_CHOOSE_SLOT:
        if (are_dialogs_settled())
        {
            s32 slot = card_slot_window->result;

            if (slot > 0)
            {
                card_slot = slot - 1;
                g_field_runtime->message_arguments[CARD_SLOT_ARGUMENT] = slot;
                lib_system_save_start(save_task, card_slot, LIB_SYSTEM_SAVE_OPERATION_CHECK_COLLECTION);
                step = BATTLE_TROPHY_CHECK_CARD;
            }
            else
            {
                step = -BATTLE_TROPHY_ASK_TO_SAVE;
            }
        }

        break;
    case BATTLE_TROPHY_CHECK_CARD:
        if (save_task->finished == 1)
        {
            handle_check_outcome();
        }

        break;
    case BATTLE_TROPHY_SAVING:
        if (are_dialogs_settled() && save_task->finished == 1)
        {
            handle_save_outcome();
        }

        break;
    case BATTLE_TROPHY_SAVE_FAILED:
    case BATTLE_TROPHY_CARD_ERROR:
    case BATTLE_TROPHY_DATA_DIFFERS:
    case BATTLE_TROPHY_CANNOT_SAVE:
    case BATTLE_TROPHY_UNFORMATTED:
    case BATTLE_TROPHY_NO_COLLECTION:
    case BATTLE_TROPHY_NO_CARD:
        if (are_dialogs_settled() && is_button_pressed)
        {
            sound = BATTLE_RESULT_SOUND_CONFIRM;
            step = -BATTLE_TROPHY_CHOOSE_SLOT;
        }

        break;
    case BATTLE_TROPHY_SAVED:
        if (are_dialogs_settled() && is_button_pressed)
        {
            sound = BATTLE_RESULT_SOUND_CONFIRM;
            step = BATTLE_TROPHY_CLOSE;
        }

        break;
    case BATTLE_TROPHY_CLOSE:
        dialog_step = BATTLE_RESULT_DIALOG_CLOSE;
        close_page();
        timer = 5.0f;
        step++;
        break;
    case BATTLE_TROPHY_CLOSING:
        timer -= g_field_runtime->rate;

        if (timer <= 0.0f)
        {
            is_save_prompt_open = false;
            page = BATTLE_RESULT_PAGE_NONE;
        }

        break;
    }

    if (step < 0)
    {
        step = -step;
        const BattleTrophyDialog* dialog = &g_trophy_dialogs[step - BATTLE_TROPHY_ASK_TO_SAVE];
        request_dialogs(dialog->message, dialog->choice);
    }
}

/**
 * @brief Create the line of one trophy and queue it for display.
 * @param row Row on the page, counted from the bottom.
 * @param index Index in the list of new trophies.
 * @return The line, or null when it could not be created.
 */
BattleResultLine* BattleResultWindow::create_trophy_line(s32 row, s32 index)
{
    BattleResultLine* line = create_widget<BattleResultLine>(626, g_battle_result_cpp_name);

    if (line == 0)
    {
        return 0;
    }

    if (!init_result_line(line, layer, BATTLE_LINE_HEADING_NONE, text_slot, trophy_report.trophies[index] + TROPHY_TEXT_BASE, &finished_animations, 300.0f - 32.0f * row))
    {
        return 0;
    }

    lib_queue_display_object(g_field_runtime, line);
    return line;
}

/** @brief Close the page once a button is pressed. */
inline void BattleResultWindow::close_page_on_button()
{
    const u16* buttons = g_field_runtime->button_map->buttons;

    if (pressed_buttons & (buttons[0] | buttons[1]))
    {
        sound = BATTLE_RESULT_SOUND_CONFIRM;
        close_page();
        timer = 5.0f;
        step++;
    }
}

/** @brief Leave the page once its widgets are gone. */
inline void BattleResultWindow::wait_until_closed()
{
    timer -= g_field_runtime->rate;

    if (timer <= 0.0f)
    {
        page = BATTLE_RESULT_PAGE_NONE;
    }
}

/** @brief Run the page of a level-up. */
void BattleResultWindow::update_level_up_page()
{
    switch (step)
    {
    case BATTLE_RESULT_SET_UP:
        clear_page();
        BattleResultHeading* title = create_widget<BattleResultHeading>(515, g_battle_result_cpp_name);

        if (title == 0)
        {
            debug_report_error(517, g_battle_result_cpp_name, 0x74BADF, 0, 0, 0, 0);
        }

        if (!init_result_heading(title, layer, BATTLE_RESULT_TITLE_LEVEL_UP, level_up_report.level_gain, 80.0f))
        {
            debug_report_error(520, g_battle_result_cpp_name, 0x74BAE0, 0, 0, 0, 0);
        }

        lib_queue_display_object(g_field_runtime, title);
        title->state = BATTLE_RESULT_HEADING_APPEAR;
        heading = title;
        timer = 15.0f;
        line_count = level_up_report.skill_count;
        awaited_animations = level_up_report.skill_count + BATTLE_RESULT_NUMBER_COUNT;
        step++;
        break;
    case BATTLE_RESULT_ADD_LINES:
        timer -= g_field_runtime->rate;

        if (timer <= 0.0f)
        {
            if (created_numbers < BATTLE_RESULT_NUMBER_COUNT)
            {
                BattleResultNumber* number = create_widget<BattleResultNumber>(537, g_battle_result_cpp_name);

                if (number == 0)
                {
                    debug_report_error(539, g_battle_result_cpp_name, 0x74BAE1, 0, 0, 0, 0);
                }

                s32 index = created_numbers;
                const BattleResultNumberPlace* place = &g_level_up_number_places[index];
                s32 label = place->label;
                s32 value = index == 0 ? level_up_report.sp_gain : level_up_report.cp_gain;

                if (value >= 2)
                {
                    label++;
                }

                if (!init_result_number(number, (float)(u32)place->y, layer, label, value, &finished_animations))
                {
                    debug_report_error(547, g_battle_result_cpp_name, 0x74BAE2, 0, 0, 0, 0);
                }

                lib_queue_display_object(g_field_runtime, number);
                number->step = BATTLE_RESULT_NUMBER_SLIDE_IN;
                numbers[created_numbers] = number;
                created_numbers++;
            }

            if (created_lines < line_count)
            {
                BattleResultLine* line = create_widget<BattleResultLine>(556, g_battle_result_cpp_name);

                if (line == 0)
                {
                    debug_report_error(558, g_battle_result_cpp_name, 0x74BAE3, 0, 0, 0, 0);
                }

                s32 row = created_lines;
                s32 small_heading = get_skill_heading(row);
                s32 skill = level_up_report.skills[row];

                if (!init_result_line(line, layer, small_heading, text_slot, skill > 0 ? skill : TACTICAL_SKILL_TEXT_BASE - skill, &finished_animations,
                                      300.0f - 32.0f * row))
                {
                    debug_report_error(579, g_battle_result_cpp_name, 0x74BAE4, 0, 0, 0, 0);
                }

                lib_queue_display_object(g_field_runtime, line);
                line->step = BATTLE_RESULT_LINE_SLIDE_IN;
                lines[created_lines] = line;
                created_lines++;
            }

            timer = 2.0f;

            if (created_numbers == BATTLE_RESULT_NUMBER_COUNT && created_lines == line_count)
            {
                step++;
            }
        }

        break;
    case BATTLE_RESULT_WAIT_FOR_LINES:
        if (finished_animations == awaited_animations)
        {
            step++;
        }

        break;
    case BATTLE_RESULT_WAIT_FOR_BUTTON:
        close_page_on_button();

        break;
    case BATTLE_RESULT_CLOSING:
        wait_until_closed();

        break;
    }
}

/** @brief Run the page of the rewards. */
void BattleResultWindow::update_win_page()
{
    switch (step)
    {
    case BATTLE_RESULT_SET_UP:
        clear_page();
        BattleResultHeading* title = create_widget<BattleResultHeading>(374, g_battle_result_cpp_name);

        if (title == 0)
        {
            debug_report_error(376, g_battle_result_cpp_name, 0x74BAD3, 0, 0, 0, 0);
        }

        if (!init_result_heading(title, layer, BATTLE_RESULT_TITLE_WIN, 0, 80.0f))
        {
            debug_report_error(379, g_battle_result_cpp_name, 0x74BAD4, 0, 0, 0, 0);
        }

        lib_queue_display_object(g_field_runtime, title);
        title->state = BATTLE_RESULT_HEADING_APPEAR;
        heading = title;
        timer = 15.0f;
        created_lines = 0;
        created_numbers = 0;
        finished_animations = 0;
        line_count = win_report.item_count;
        awaited_animations = win_report.item_count + BATTLE_RESULT_NUMBER_COUNT;
        step++;
        break;
    case BATTLE_RESULT_ADD_LINES:
        timer -= g_field_runtime->rate;

        if (timer <= 0.0f)
        {
            if (created_numbers < BATTLE_RESULT_NUMBER_COUNT)
            {
                BattleResultNumber* number = create_widget<BattleResultNumber>(398, g_battle_result_cpp_name);

                if (number == 0)
                {
                    debug_report_error(400, g_battle_result_cpp_name, 0x74BAD5, 0, 0, 0, 0);
                }

                const BattleResultNumberPlace* place = &g_win_number_places[created_numbers];

                if (!init_result_number(number, (float)(u32)place->y, layer, place->label, created_numbers == 0 ? win_report.money : win_report.experience,
                                        &finished_animations))
                {
                    debug_report_error(405, g_battle_result_cpp_name, 0x74BAD6, 0, 0, 0, 0);
                }

                lib_queue_display_object(g_field_runtime, number);
                number->step = BATTLE_RESULT_NUMBER_SLIDE_IN;
                numbers[created_numbers] = number;
                created_numbers++;
            }

            if (created_lines < line_count)
            {
                BattleResultLine* line = create_widget<BattleResultLine>(414, g_battle_result_cpp_name);

                if (line == 0)
                {
                    debug_report_error(416, g_battle_result_cpp_name, 0x74BAD7, 0, 0, 0, 0);
                }

                s32 row = created_lines;
                s32 small_heading;

                if (row > 0)
                {
                    small_heading = BATTLE_LINE_HEADING_NONE;
                }
                else if (win_report.item_count >= 2)
                {
                    small_heading = BATTLE_LINE_HEADING_ITEMS;
                }
                else
                {
                    small_heading = BATTLE_LINE_HEADING_ITEM;
                }

                if (!init_result_line(line, layer, small_heading, text_slot, win_report.items[row] + ITEM_TEXT_BASE, &finished_animations, 300.0f - 32.0f * row))
                {
                    debug_report_error(428, g_battle_result_cpp_name, 0x74BAD8, 0, 0, 0, 0);
                }

                lib_queue_display_object(g_field_runtime, line);
                line->step = BATTLE_RESULT_LINE_SLIDE_IN;
                lines[created_lines] = line;
                created_lines++;
            }

            timer = 2.0f;

            if (created_numbers == BATTLE_RESULT_NUMBER_COUNT && created_lines == line_count)
            {
                step++;
            }
        }

        break;
    case BATTLE_RESULT_WAIT_FOR_LINES:
        if (finished_animations == awaited_animations)
        {
            if (win_report.experience_percent > 0)
            {
                BattleResultBonus* bonus = new (446, g_battle_result_cpp_name) BattleResultBonus;

                if (bonus == 0)
                {
                    debug_report_error(448, g_battle_result_cpp_name, 0x74BAD9, 0, 0, 0, 0);
                }

                if (!init_bonus_label(bonus, 462.0f, 230.0f, layer + 1, win_report.experience_percent))
                {
                    debug_report_error(451, g_battle_result_cpp_name, 0x74BADA, 0, 0, 0, 0);
                }

                lib_queue_display_object(g_field_runtime, bonus);
            }

            if (win_report.money_percent > 0)
            {
                BattleResultBonus* bonus = new (456, g_battle_result_cpp_name) BattleResultBonus;

                if (bonus == 0)
                {
                    debug_report_error(458, g_battle_result_cpp_name, 0x74BADB, 0, 0, 0, 0);
                }

                if (!init_bonus_label(bonus, 462.0f, 280.0f, layer + 1, win_report.money_percent))
                {
                    debug_report_error(461, g_battle_result_cpp_name, 0x74BADC, 0, 0, 0, 0);
                }

                lib_queue_display_object(g_field_runtime, bonus);
            }

            if (win_report.has_item_bonus != 0)
            {
                BattleResultBonus* bonus = new (466, g_battle_result_cpp_name) BattleResultBonus;

                if (bonus == 0)
                {
                    debug_report_error(468, g_battle_result_cpp_name, 0x74BADD, 0, 0, 0, 0);
                }

                if (!init_bonus_label(bonus, 78.0f, 280.0f, layer + 1, 0))
                {
                    debug_report_error(471, g_battle_result_cpp_name, 0x74BADE, 0, 0, 0, 0);
                }

                lib_queue_display_object(g_field_runtime, bonus);
            }

            step++;
        }

        break;
    case BATTLE_RESULT_WAIT_FOR_BUTTON:
        close_page_on_button();

        break;
    case BATTLE_RESULT_CLOSING:
        wait_until_closed();

        break;
    }
}

/** @brief Close the open message and choice windows, then open the requested ones. */
void BattleResultWindow::update_dialogs()
{
    switch (dialog_step)
    {
    case BATTLE_RESULT_DIALOG_CLOSE:
        if (message_window != 0)
        {
            message_window->release_hold();
        }

        if (yes_no_window != 0)
        {
            yes_no_window->list_state = LIB_TEXT_LINES_END_SELECTION;
        }

        if (card_slot_window != 0)
        {
            card_slot_window->step = BATTLE_CARD_SLOT_CLOSE;
        }

        dialog_step++;
    case BATTLE_RESULT_DIALOG_WAIT:
        if (message_window != 0 && is_less(message_window->state, 0))
        {
            message_window->destroy();
            message_window = 0;
        }

        if (yes_no_window != 0 && is_equal(yes_no_window->list_state, LIB_TEXT_LINES_IDLE))
        {
            yes_no_window->destroy();
            yes_no_window = 0;
        }

        if (card_slot_window != 0 && is_equal(card_slot_window->step, BATTLE_CARD_SLOT_CLOSED))
        {
            card_slot_window->destroy();
            card_slot_window = 0;
        }

        if (message_window != 0 || yes_no_window != 0 || card_slot_window != 0)
        {
            break;
        }

        dialog_step++;
    case BATTLE_RESULT_DIALOG_OPEN:
        if (requested_message != 0)
        {
            LibMessageWindow* window = open_message(requested_message);

            if (window == 0)
            {
                debug_report_error(271, g_battle_result_cpp_name, 0x74BAD0, 0, 0, 0, 0);
            }

            message_window = window;
            requested_message = 0;
        }

        if (requested_choice == BATTLE_RESULT_CHOICE_YES_NO)
        {
            LibTextLinesContainer* window = open_yes_no_window();

            if (window == 0)
            {
                debug_report_error(279, g_battle_result_cpp_name, 0x74BAD1, 0, 0, 0, 0);
            }

            yes_no_window = window;
            requested_choice = BATTLE_RESULT_CHOICE_NONE;
        }

        if (requested_choice == BATTLE_RESULT_CHOICE_CARD_SLOT)
        {
            BattleCardSlotWindow* window = open_card_slot_window();

            if (window == 0)
            {
                debug_report_error(287, g_battle_result_cpp_name, 0x74BAD2, 0, 0, 0, 0);
            }

            card_slot_window = window;
            requested_choice = BATTLE_RESULT_CHOICE_NONE;
        }

        dialog_step = BATTLE_RESULT_DIALOG_IDLE;
        break;
    }
}

/**
 * @brief Open the window that asks for a memory card slot.
 * @return The window, or null when it could not be created.
 */
BattleCardSlotWindow* BattleResultWindow::open_card_slot_window()
{
    BattleCardSlotWindow* window = create_widget<BattleCardSlotWindow>(207, g_battle_result_cpp_name);

    if (window == 0)
    {
        return 0;
    }

    if (init_card_slot_window(window, save_task, text_slot) == 0)
    {
        return 0;
    }

    window->set_codes_and_z(0, 9, 0.0f, layer + DIALOG_LAYER_OFFSET, 0);
    lib_queue_display_object(g_field_runtime, window);
    return window;
}

/**
 * @brief Open the window with the choices Yes and No.
 * @return The window, or null when it could not be created.
 */
LibTextLinesContainer* BattleResultWindow::open_yes_no_window()
{
    LibTextLinesContainer* window = create_widget<LibTextLinesContainer>(182, g_battle_result_cpp_name);

    if (window == 0)
    {
        return 0;
    }

    if (window->init(252.0f, 256.0f, 136.0f, 88.0f, 2, LIB_TEXT_LINES_KEEP_OPEN | LIB_TEXT_LINES_UNDERLINE_ONLY | LIB_TEXT_LINES_CANCELLABLE, 0) == 0)
    {
        return 0;
    }

    for (s32 i = 0; i < 2; i++)
    {
        window->add_item(text_slot, i + YES_TEXT)->set_tint(DIALOG_TEXT_TINT);
    }

    window->set_codes_and_z(0, 9, 0.0f, layer + DIALOG_LAYER_OFFSET, 0);
    window->underline.set_bright_color(DIALOG_TEXT_TINT);
    lib_queue_display_object(g_field_runtime, window);
    return window;
}

/** @brief Initialize the widget. */
inline LibPageWaitIcon::LibPageWaitIcon()
{
    kind = 8;
}

/** @brief Construct the multiline text. */
inline LibMessageWindowText::LibMessageWindowText()
{
}

/** @brief Construct the window's widgets. */
inline LibMessageWindow::LibMessageWindow()
{
}

/**
 * @brief Open a message window that fits its text.
 * @param message Message number, from 1.
 * @return The window, or null when it could not be created.
 */
LibMessageWindow* BattleResultWindow::open_message(s32 message)
{
    LibMessageWindow* window = create_widget<LibMessageWindow>(136, g_battle_result_cpp_name);

    if (window == 0)
    {
        return 0;
    }

    s32 text = g_result_messages[message - 1];
    float width;
    float height;

    {
        LibTextWidget label;

        if (lib_text_init_resource_rectangle(&label, 0.0f, 0.0f, 0.0f, 0.0f, text_slot, text, 0) == 0)
        {
            return 0;
        }

        LibTextExtent* extent = lib_text_measure_bounds(&label);
        width = 64.0f + extent->width;
        height = 34.0f + extent->height;
    }

    if (window->setup(text_slot, text, LIB_MESSAGE_WINDOW_HOLD | LIB_MESSAGE_WINDOW_NO_WAIT_ICON, (640.0f - width) / 2.0f, 128.0f, width, height, false) == 0)
    {
        return 0;
    }

    window->set_codes_and_z(0, 9, 0.0f, layer + DIALOG_LAYER_OFFSET, 0);
    window->text.base_char_delay = window->text.char_delay = 0.0f;
    lib_queue_display_object(g_field_runtime, window);
    return window;
}

/** @brief Release the drawing storage and the widget base. */
LibPageWaitIcon::~LibPageWaitIcon()
{
}

/** @brief Let the heading, the numbers and the lines of the page leave the screen. */
void BattleResultWindow::close_page()
{
    if (heading != 0)
    {
        heading->state = BATTLE_RESULT_HEADING_FADE_OUT;
    }

    for (s32 i = 0; i < BATTLE_RESULT_NUMBER_COUNT; i++)
    {
        if (numbers[i] != 0)
        {
            numbers[i]->step = BATTLE_RESULT_NUMBER_FADE_OUT;
        }
    }

    for (s32 i = 0; i < BATTLE_RESULT_MAX_LINES; i++)
    {
        if (lines[i] != 0)
        {
            lines[i]->step = BATTLE_RESULT_LINE_FADE_OUT;
        }
    }
}

/** @brief Forget the widgets of the page and reset its counters. */
void BattleResultWindow::clear_page()
{
    heading = 0;

    for (s32 i = 0; i < BATTLE_RESULT_NUMBER_COUNT; i++)
    {
        numbers[i] = 0;
    }

    for (s32 i = 0; i < BATTLE_RESULT_MAX_LINES; i++)
    {
        lines[i] = 0;
    }

    arrows = 0;
    message_window = 0;
    yes_no_window = 0;
    card_slot_window = 0;
    created_lines = 0;
    created_numbers = 0;
    finished_animations = 0;
    dialog_step = BATTLE_RESULT_DIALOG_IDLE;
    requested_choice = BATTLE_RESULT_CHOICE_NONE;
    requested_message = 0;
}
