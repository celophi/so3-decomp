#ifndef SO3_OVERLAYS_3454_00_INTERFACE_BATTLERESULT_H
#define SO3_OVERLAYS_3454_00_INTERFACE_BATTLERESULT_H

#include "types.h"
#include "overlays/3454-00/battle_checks.h"
#include "overlays/3454-00/battle_widgets.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/message_window.h"
#include "overlays/lib/system_save_task.h"
#include "overlays/lib/widget_aggregate.h"

#define BATTLE_RESULT_MAX_LINES 8
#define BATTLE_RESULT_NUMBER_COUNT 2
#define BATTLE_RESULT_MAX_TROPHIES 32

/** Pages of the result window. */
enum BattleResultPage
{
    BATTLE_RESULT_PAGE_NONE = 0,
    BATTLE_RESULT_PAGE_WIN = 1,
    BATTLE_RESULT_PAGE_LEVEL_UP = 2,
    BATTLE_RESULT_PAGE_TROPHIES = 3
};

/** Steps of the win page and the level-up page. */
enum BattleResultStep
{
    BATTLE_RESULT_SET_UP = 0,
    BATTLE_RESULT_ADD_LINES = 1,
    BATTLE_RESULT_WAIT_FOR_LINES = 2,
    BATTLE_RESULT_WAIT_FOR_BUTTON = 3,
    BATTLE_RESULT_CLOSING = 4
};

/**
 * Steps of the trophy page. From ASK_TO_SAVE on they have a message or a window to show, which opens when the page sets
 * the step as a negative number.
 */
enum BattleTrophyStep
{
    BATTLE_TROPHY_SET_UP = 0,
    BATTLE_TROPHY_ADD_LINES = 1,
    BATTLE_TROPHY_WAIT_FOR_LINES = 2,
    BATTLE_TROPHY_SCROLL = 3,
    BATTLE_TROPHY_ASK_TO_SAVE = 4,
    BATTLE_TROPHY_CHOOSE_SLOT = 5,
    BATTLE_TROPHY_CHECK_CARD = 6,
    BATTLE_TROPHY_NO_CARD = 7,
    BATTLE_TROPHY_NO_COLLECTION = 8,
    BATTLE_TROPHY_UNFORMATTED = 9,
    BATTLE_TROPHY_CANNOT_SAVE = 10,
    BATTLE_TROPHY_DATA_DIFFERS = 11,
    BATTLE_TROPHY_CARD_ERROR = 12,
    BATTLE_TROPHY_SAVING = 13,
    BATTLE_TROPHY_SAVE_FAILED = 14,
    BATTLE_TROPHY_SAVED = 15,
    BATTLE_TROPHY_CLOSE = 17,
    BATTLE_TROPHY_CLOSING = 18
};

/** Windows that can open below the message. */
enum BattleResultChoice
{
    BATTLE_RESULT_CHOICE_NONE = 0,
    BATTLE_RESULT_CHOICE_YES_NO = 1,
    BATTLE_RESULT_CHOICE_CARD_SLOT = 2
};

/** Steps of replacing the open message and choice windows. */
enum BattleResultDialogStep
{
    BATTLE_RESULT_DIALOG_IDLE = 0,
    BATTLE_RESULT_DIALOG_CLOSE = 1,
    BATTLE_RESULT_DIALOG_WAIT = 2,
    BATTLE_RESULT_DIALOG_OPEN = 3
};

/** Menu sounds that the result window plays. */
enum BattleResultSound
{
    BATTLE_RESULT_SOUND_NONE = -1,
    BATTLE_RESULT_SOUND_CURSOR = 0,
    BATTLE_RESULT_SOUND_CONFIRM = 1,
    BATTLE_RESULT_SOUND_ERROR = 3,
    BATTLE_RESULT_SOUND_SAVED = 4
};

/** Message and choice window that a step of the trophy page opens. */
struct BattleTrophyDialog
{
    u8 message;
    u8 choice;
};

/** Height and label of a number on the win page or the level-up page. */
struct BattleResultNumberPlace
{
    u16 y;
    u16 label;
};

/** What the win page shows. A percentage of 0 means no bonus. */
struct BattleWinReport
{
    s32 experience;
    s32 experience_percent;
    s32 money;
    s32 money_percent;
    s32 item_count;
    u8 has_item_bonus;
    s32 items[BATTLE_RESULT_MAX_LINES];
};

/** What the level-up page shows. Tactical skills have negative numbers. */
struct BattleLevelUpReport
{
    s32 level_gain;
    s32 sp_gain;
    s32 cp_gain;
    s32 skill_count;
    s32 skills[BATTLE_RESULT_MAX_LINES];
};

/** What the trophy page shows. Trophies are numbered from 1. */
struct BattleTrophyReport
{
    s32 count;
    s32 trophies[BATTLE_RESULT_MAX_TROPHIES];
};

/**
 * Result window after a battle: the rewards, then a page per level-up, then the new trophies with the offer to save
 * them. Vtable D_15E1B0 in main data.
 */
class BattleResultWindow : public LibListObject
{
public:
    BattleResultWindow()
    {
    }

    virtual ~BattleResultWindow();

    /** @brief Report the list kind of the result window. */
    virtual s32 get_default_list_kind();

    /** @brief Run the open page and its windows, and play the sound they asked for. */
    virtual void update();

    /** @brief Run the page of the new trophies and the offer to save them. */
    void update_trophy_page();

    /** @brief Show the arrows of the directions that the list can scroll to. */
    void show_arrows();

    /** @brief Scroll by one trophy with up and down, or go on to the offer to save. */
    void scroll_trophies();

    /** @brief Start saving when the card holds a trophy collection, or else tell what is wrong with it. */
    void handle_check_outcome();

    /** @brief Tell whether the trophies were saved. */
    void handle_save_outcome();

    /**
     * @brief Create the line of one trophy and queue it for display.
     * @param row Row on the page, counted from the bottom.
     * @param index Index in the list of new trophies.
     * @return The line, or null when it could not be created.
     */
    BattleResultLine* create_trophy_line(s32 row, s32 index);

    /** @brief Run the page of a level-up. */
    void update_level_up_page();

    /** @brief Run the page of the rewards. */
    void update_win_page();

    /** @brief Close the page once a button is pressed. */
    void close_page_on_button();

    /** @brief Leave the page once its widgets are gone. */
    void wait_until_closed();

    /** @brief Close the open message and choice windows, then open the requested ones. */
    void update_dialogs();

    /**
     * @brief Open the window that asks for a memory card slot.
     * @return The window, or null when it could not be created.
     */
    BattleCardSlotWindow* open_card_slot_window();

    /**
     * @brief Open the window with the choices Yes and No.
     * @return The window, or null when it could not be created.
     */
    LibTextLinesContainer* open_yes_no_window();

    /**
     * @brief Open a message window that fits its text.
     * @param message Message number, from 1.
     * @return The window, or null when it could not be created.
     */
    LibMessageWindow* open_message(s32 message);

    /** @brief Let the heading, the numbers and the lines of the page leave the screen. */
    void close_page();

    /** @brief Forget the widgets of the page and reset its counters. */
    void clear_page();

    /**
     * @brief Open the page of the rewards.
     * @param report Rewards to show.
     */
    void show_win_page(const BattleWinReport& report)
    {
        win_report = report;
        page = BATTLE_RESULT_PAGE_WIN;
        step = BATTLE_RESULT_SET_UP;
    }

    /**
     * @brief Open the page of a level-up.
     * @param report Level-up to show.
     */
    void show_level_up_page(const BattleLevelUpReport& report)
    {
        level_up_report = report;
        page = BATTLE_RESULT_PAGE_LEVEL_UP;
        step = BATTLE_RESULT_SET_UP;
    }

    /**
     * @brief Open the page of the new trophies.
     * @param report Trophies to show.
     * @param task Save task that holds the trophies' records.
     */
    void show_trophy_page(const BattleTrophyReport& report, LibSystemSaveTask* task)
    {
        trophy_report = report;
        save_task = task;
#ifndef SO3_BATTLE_3253
        lib_system_save_set_overwrite_refused(save_task, 1);
#endif
        page = BATTLE_RESULT_PAGE_TROPHIES;
        step = BATTLE_TROPHY_SET_UP;
    }

    /**
     * @brief Ask for a message and a choice window in place of the open ones.
     * @param message Message number, or 0 for none.
     * @param choice Choice window, a BattleResultChoice.
     */
    void request_dialogs(s32 message, s32 choice)
    {
        requested_message = message;
        requested_choice = choice;
        dialog_step = BATTLE_RESULT_DIALOG_CLOSE;
    }

    /**
     * @brief Check that the message is readable and the choice is made.
     * @return True when no window is opening, closing or waiting for a choice.
     */
    bool are_dialogs_settled() const
    {
        if (dialog_step != BATTLE_RESULT_DIALOG_IDLE)
        {
            return false;
        }

        if (message_window != 0 && !is_equal(message_window->state, LIB_MESSAGE_WINDOW_STATE_WAIT))
        {
            return false;
        }

        if (yes_no_window != 0 && !is_equal(yes_no_window->list_state, LIB_TEXT_LINES_IDLE))
        {
            return false;
        }

        if (card_slot_window != 0 && !is_equal(card_slot_window->step, BATTLE_CARD_SLOT_CLOSED))
        {
            return false;
        }

        return true;
    }

    /**
     * @brief Pick the small heading above a skill line.
     * @param row Row on the page.
     * @return The heading, or none for the lines after the first.
     */
    s32 get_skill_heading(s32 row) const
    {
        if (row > 0)
        {
            return BATTLE_LINE_HEADING_NONE;
        }

        if (level_up_report.skill_count >= 2)
        {
            return BATTLE_LINE_HEADING_SKILLS;
        }

        return BATTLE_LINE_HEADING_SKILL;
    }

    u32 text_slot;
    s32 layer;
    LibSystemSaveTask* save_task;
    BattleWinReport win_report;
    BattleLevelUpReport level_up_report;
    BattleTrophyReport trophy_report;
    BattleResultHeading* heading;
    BattleResultLine* lines[BATTLE_RESULT_MAX_LINES];
    BattleResultNumber* numbers[BATTLE_RESULT_NUMBER_COUNT];
    BattleScrollArrows* arrows;
    LibMessageWindow* message_window;
    LibTextLinesContainer* yes_no_window;
    BattleCardSlotWindow* card_slot_window;
    float timer;
    s32 finished_animations;
    s32 awaited_animations;
    s32 page;
    s32 step;
    u8 unk15c[4];
    s32 created_lines;
    s32 line_count;
    s32 created_numbers;
    s32 requested_message;
    s32 requested_choice;
    s32 dialog_step;
    s32 first_trophy;
    s32 last_first_trophy;
    s32 sound;
    s32 card_slot;
    u16 held_buttons;
    u16 pressed_buttons;
    u16 repeated_buttons;
    bool is_button_pressed;
    bool is_save_prompt_open;
    bool was_saved;
};

#endif
