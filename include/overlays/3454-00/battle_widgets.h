#ifndef SO3_OVERLAYS_3454_00_BATTLE_WIDGETS_H
#define SO3_OVERLAYS_3454_00_BATTLE_WIDGETS_H

#include "types.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/image_animation.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/quad_widget.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/tooltip_frame.h"
#include "overlays/lib/widget_aggregate.h"
#include "overlays/lib/clip_region.h"

struct LibCharacterEquipment;
struct LibCharacterRecord;
struct LibSystemSaveTask;

/** Titles of a result heading. */
enum BattleResultTitle
{
    BATTLE_RESULT_TITLE_WIN = 0,
    BATTLE_RESULT_TITLE_LEVEL_UP = 1,
    BATTLE_RESULT_TITLE_TROPHIES = 2
};

/** Small headings above the first result line. */
enum BattleLineHeading
{
    BATTLE_LINE_HEADING_NONE = 0,
    BATTLE_LINE_HEADING_ITEM = 1,
    BATTLE_LINE_HEADING_ITEMS = 2,
    BATTLE_LINE_HEADING_SKILL = 3,
    BATTLE_LINE_HEADING_SKILLS = 4
};

/** States of a result heading that other code sets; the ones between run by themselves. */
enum BattleResultHeadingState
{
    BATTLE_RESULT_HEADING_IDLE = 0,
    BATTLE_RESULT_HEADING_APPEAR = 1,
    BATTLE_RESULT_HEADING_FADE_OUT = 6
};

/** Steps of a result line that other code sets. */
enum BattleResultLineStep
{
    BATTLE_RESULT_LINE_IDLE = 0,
    BATTLE_RESULT_LINE_SLIDE_IN = 1,
    BATTLE_RESULT_LINE_RETURN = 3,
    BATTLE_RESULT_LINE_SLIDE_OUT = 5,
    BATTLE_RESULT_LINE_MOVE = 6,
    BATTLE_RESULT_LINE_FADE_OUT = 8
};

/** Steps of a result number that other code sets. */
enum BattleResultNumberStep
{
    BATTLE_RESULT_NUMBER_IDLE = 0,
    BATTLE_RESULT_NUMBER_SLIDE_IN = 1,
    BATTLE_RESULT_NUMBER_FADE_OUT = 3
};

/** Steps of the memory card slot window that other code sets or waits for. */
enum BattleCardSlotStep
{
    BATTLE_CARD_SLOT_CLOSED = 0,
    BATTLE_CARD_SLOT_OPEN = 1,
    BATTLE_CARD_SLOT_CLOSE = 4
};

/** Widget that steps an array of image animations, with vtable D_15E230 in main data. */
class BattleAnimatedWidget : public LibWidget
{
public:
    /** @brief Start without animations. */
    BattleAnimatedWidget()
    {
        animations = 0;
    }

    /** @brief Free the animations. */
    virtual ~BattleAnimatedWidget()
    {
        if (animations != 0)
        {
            delete[] animations;
            animations = 0;
        }
    }

    virtual void update_widget();

    virtual void draw();

    LibStorageBlock0C unk40;
    u8 unk4c[4];
    LibImageAnimation* animations;
    s32 animation_count;
    float red;
    float green;
    float blue;
    float scale;
    s8 blend_index;
    u8 needs_rebuild;
    s32 content;
};

/** Animated widget with vtable D_15E1D0 in main data. */
class BattleImageLabel : public BattleAnimatedWidget
{
public:
    BattleImageLabel()
    {
    }

    virtual ~BattleImageLabel()
    {
    }

    virtual void update_widget();
};

/** Animated widget with vtable D_15E200 in main data. */
class BattleImageNumber : public BattleAnimatedWidget
{
public:
    BattleImageNumber()
    {
    }

    virtual ~BattleImageNumber()
    {
    }

    virtual void update_widget();

    s32 digit_count;
};

/** Quad widget that grows in and then settles, with a color for each end and vtable D_15E320 in main data. */
class BattleResultFrame : public LibWidget
{
public:
    BattleResultFrame()
    {
    }

    virtual ~BattleResultFrame()
    {
    }

    virtual void update_widget();

    virtual void draw();

    LibStorageBlock0C storage;
    u8 unk4c[4];
    LibQuadCorner corners[4];
    u32 edge_color;
    u32 color;
    float scale_x;
    float scale_y;
    float speed;
    s32 state;
};

/** Container of two images, with vtable D_15D7A0 in main data. */
class BattleScrollArrows : public LibContainer
{
public:
    BattleScrollArrows()
    {
    }

    virtual ~BattleScrollArrows();

    virtual void update_state();

    LibImageWidget images[2];
};

/** Container with a moving widget, a panel, a marker and two texts, with vtable D_15DEB0 in main data. */
class BattleCardSlotWindow : public LibContainer
{
public:
    BattleCardSlotWindow()
    {
    }

    virtual ~BattleCardSlotWindow();

    virtual void update_state();

    LibSystemSaveTask* save_task;
    LibMovingWidget cursor;
    LibAggregateFrame panel;
    LibMarker marker;
    LibTextWidget texts[2];
    s32 selected_slot;
    s32 result;
    s32 step;
    s8 is_first_usable;
    s8 is_second_usable;
};

/** Label that grows in, shows its two images and fades out, with vtable D_15DF70 in main data. */
class BattleResultHeading : public LibContainer
{
public:
    BattleResultHeading()
    {
    }

    virtual ~BattleResultHeading();

    virtual void update_state();

    BattleResultFrame frame;
    BattleImageLabel label;
    BattleImageNumber number;
    float timer;
    s32 state;
};

/** Container with vtable D_15E030 in main data. */
class BattleResultLine : public LibContainer
{
public:
    BattleResultLine()
    {
    }

    virtual ~BattleResultLine();

    virtual void update_state();

    s32* finished_count;
    BattleResultFrame frame;
    BattleImageLabel heading;
    LibTextWidget text;
    float x;
    float y;
    float speed;
    u8 unk30c[4];
    float goal_x;
    float goal_y;
    s8 moves_down;
    s8 step;
};

/** Container with vtable D_15E0F0 in main data. */
class BattleResultNumber : public LibContainer
{
public:
    BattleResultNumber()
    {
    }

    virtual ~BattleResultNumber();

    virtual void update_state();

    s32* finished_count;
    BattleResultFrame frame;
    BattleImageLabel label;
    BattleImageNumber number;
    float x;
    float goal_x;
    float speed;
    s32 step;
};

/** Container with vtable D_15E260 in main data. */
class BattleResultBonus : public LibContainer
{
public:
    BattleResultBonus()
    {
    }

    virtual ~BattleResultBonus();

    virtual void update_state();

    BattleImageLabel label;
    BattleImageNumber number;
    u8 unk1d4[0xC];
    s32 step;
};

/** Point on the screen. */
struct BattleScreenPoint
{
    /** @brief Set the point to zero. */
    BattleScreenPoint();

    float x;
    float y;
};

/** Aggregate container with vtable D_15D970 in main data. */
class BattleMenuList : public LibAggregateContainer
{
public:
    /** @brief Construct the container. */
    inline BattleMenuList();

    virtual ~BattleMenuList();

    /** @brief Forget the last choice. */
    void clear_choice()
    {
        chosen_entry = -1;
        selected_entry = -1;
        chosen_button = -1;
    }

    /**
     * @brief Once the cursor is back at the list that opened this one, hide it and light up the other's cursor.
     * @return Whether the cursor has arrived.
     */
    bool return_to_parent()
    {
        bool has_returned = false;

        if (list_cursor.arrived != 0)
        {
            if (parent_list != 0)
            {
                list_cursor.enabled = 0;
                BattleMenuList* parent = parent_list;
                parent->list_cursor.alpha = 128.0f;
                parent->list_cursor.needs_redraw = 1;
            }

            has_returned = true;
        }

        return has_returned;
    }

    BattleMenuList* parent_list;
    float parent_cursor_x;
    float parent_cursor_y;
    u8 starts_at_parent;
    u8 returns_to_parent;
    u8 unk41e[0x2];
};

struct BattleMenuWindows;

/** Animations of one command of the menu. */
enum BattleCommandState
{
    COMMAND_IDLE = 0,
    COMMAND_FADING_IN = 1,
    COMMAND_FADING_OUT = 2,
    COMMAND_SLIDING_IN = 3,
    COMMAND_SLIDING_OUT = 4,
    COMMAND_TURNING = 5,
    COMMAND_CHANGING_MEMBER = 6,
    COMMAND_SHOWN = 7
};

/** Images of the battle menu; each hint shows the buttons of a page. */
enum BattleMenuImage
{
#ifdef SO3_BATTLE_3253
    MENU_IMAGE_BLOCKED_MARK = 33,
    MENU_IMAGE_COMMAND_ICONS = 36,
    MENU_IMAGE_COMMAND_LABELS = 42,
    MENU_IMAGE_SYMBOLOGY_HINT = 48,
    MENU_IMAGE_ITEM_HINT = 49,
    MENU_IMAGE_EQUIPMENT_HINT = 50,
    MENU_IMAGE_TACTICAL_SKILL_HINT = 51,
    MENU_IMAGE_STRATEGY_HINT = 52,
    MENU_IMAGE_COST_LABEL = 53,
    MENU_IMAGE_OPTION_ARROW = 54
#else
    MENU_IMAGE_COMMAND_LABELS = 0,
    MENU_IMAGE_SYMBOLOGY_HINT = 6,
    MENU_IMAGE_ITEM_HINT = 7,
    MENU_IMAGE_EQUIPMENT_HINT = 8,
    MENU_IMAGE_TACTICAL_SKILL_HINT = 9,
    MENU_IMAGE_STRATEGY_HINT = 10,
    MENU_IMAGE_COST_LABEL = 11,
    MENU_IMAGE_COMMAND_ICONS = 69,
    MENU_IMAGE_BLOCKED_MARK = 75,
    MENU_IMAGE_OPTION_ARROW = 76
#endif
};

/** Texts of the equipment page. */
enum BattleEquipmentText
{
#ifdef SO3_BATTLE_3253
    EQUIPMENT_TEXT_ITEM_NAMES = 2635,
    EQUIPMENT_TEXT_NOTHING = 2639,
    EQUIPMENT_TEXT_SLOT_LABELS = 2640
#else
    EQUIPMENT_TEXT_ITEM_NAMES = 2641,
    EQUIPMENT_TEXT_NOTHING = 2645,
    EQUIPMENT_TEXT_SLOT_LABELS = 2646
#endif
};

/** Three images of a BattleCommandList entry. */
struct BattleCommandEntry
{
    /** @brief Construct the images. */
    BattleCommandEntry()
    {
        offset_x = offset_y = 0;
    }

    /**
     * @brief Start one of the animations of the command from its beginning.
     * @param new_state Animation, a BattleCommandState.
     */
    void set_state(s32 new_state)
    {
        state = new_state;
        state_step = 0;
        brightness = 0.0f;
        pulse_angle = 0.0f;

        for (s32 i = 0; i < 2; i++)
        {
            state_work[i] = 0.0f;
            state_values[i] = 0;
        }
    }

    /**
     * @brief Start one of the animations of the command with a value.
     * @param new_state Animation, a BattleCommandState.
     * @param value Value the animation works with.
     */
    void set_state(s32 new_state, s32 value)
    {
        set_state(new_state);
        state_values[0] = value;
    }

    LibImageAnimation image;
    LibImageAnimation label;
    LibImageAnimation blocked_mark;
    float offset_x;
    float offset_y;
    s32* finished_count;
    float speed;
    float opacity;
    float brightness;
    float pulse_angle;
    s32 row;
    float drawn_row;
    s32 state;
    s32 state_step;
    float state_work[2];
    s32 state_values[2];
    u8 command;
    u8 is_visible;
    u8 is_blocked;
    u8 unk16b;
};

/** Animations of the command list. */
enum BattleCommandListState
{
    COMMAND_LIST_IDLE = 0,
    COMMAND_LIST_OPENING = 1,
    COMMAND_LIST_CLOSING = 2,
    COMMAND_LIST_TURNING = 3,
    COMMAND_LIST_RETURNING = 4,
    COMMAND_LIST_LEAVING = 5,
    COMMAND_LIST_CHANGING_MEMBER = 6
};

/** Transform with six entries of three images, with vtable D_15DB90 in main data. */
class BattleCommandList : public LibCallbackTransform
{
public:
    BattleCommandList()
    {
    }

    virtual ~BattleCommandList();

    /** @brief Mark the packet active and queue it. */
    virtual void render();

    /**
     * @brief Update the entries, then draw them.
     * @param first Whether to do anything.
     * @param second Whether to update.
     * @param third Whether to draw.
     */
    virtual void update_and_draw(bool first, bool second, bool third);

    /**
     * @brief Finish the packet.
     * @param value Notification value; unused.
     */
    virtual void on_packet_complete(u32 value);

    virtual void set_default_draw_bucket();

    /** @brief Turn the command list to a new selection. */
    void turn_command_list();

    /**
     * @brief Start one of the animations of the list from its beginning.
     * @param new_state Animation, a BattleCommandListState.
     */
    void set_state(s32 new_state)
    {
        state = new_state;
        state_step = 0;
        finished_count = 0;
        entry_delay = 0.0f;

        for (s32 i = 0; i < 8; i++)
        {
            state_work[i] = 0;
            state_values[i] = 0;
        }
    }

    /**
     * @brief Slide the commands in.
     * @param command Selected command.
     */
    void open(s32 command)
    {
        set_state(COMMAND_LIST_OPENING);
        selected_command = command;
    }

    /**
     * @brief Turn the list to a command.
     * @param command Command to select.
     */
    void select(s32 command)
    {
        set_state(COMMAND_LIST_TURNING);
        state_values[0] = command;
    }

    /**
     * @brief Fold the commands and unfold them again for another party member.
     * @param blocked_commands Commands the member can't use, one bit each.
     */
    void change_member(s32 blocked_commands)
    {
        set_state(COMMAND_LIST_CHANGING_MEMBER);
        state_values[0] = blocked_commands;
    }

    /**
     * @brief Mark the commands that can't be used.
     * @param blocked_commands One bit for each command.
     */
    void set_blocked_commands(u8 blocked_commands)
    {
        BattleCommandEntry* entry = entries;

        for (s32 i = 0; i < 6; i++, entry++)
        {
            entry->is_blocked = blocked_commands & 1;
            blocked_commands >>= 1;
        }
    }

    LibStorageBlock0C storage;
    u8 unkbc[4];
    BattleCommandEntry entries[6];
    float entry_delay;
    float opacity;
    s32 state;
    s32 state_step;
    s32 selected_command;
    s32 finished_count;
    s32 state_work[8];
    s32 state_values[8];
};

/** Text with a number behind it and the width of the text. */
struct BattleTextNumber
{
    LibClass178720 text;
    LibNumberWidget number;
    float width;
    u16 text_id;
    u8 is_current;
    u8 is_usable;
};

/** Text with one word behind it. */
struct BattleTextEntry
{
#ifdef SO3_BATTLE_3253
    LibClass178720 text;
#else
    LibTextWidget text;
#endif
    float width;
};

/** Text of type LibClass178720 with its width behind it. */
struct BattleText178720Entry
{
    LibClass178720 text;
    float width;
};

/** Item name with its width behind it. */
struct BattleItemCodeEntry
{
    LibItemCodeWidget code;
    float width;
};

/** Steps of the lists of the battle menu. */
enum BattleListStep
{
    LIST_IDLE = 0,
    LIST_OPENING = 1,
    LIST_CHOOSING = 3,
    LIST_CLOSING = 4
};

/** Length of a list and where its cursor is. */
struct BattleListPosition
{
    s32 entry_count;
    s32 first_row;
    s32 cell;
};

/** Container with eight texts and numbers, with vtable D_15DD10 in main data. */
class BattleTextList : public BattleMenuList
{
public:
    virtual ~BattleTextList();

    /** @brief Run the step the container is in. */
    virtual void update_state();

    /**
     * @brief Fill the visible rows with the entries from a row on.
     * @param index First entry row shown.
     */
    virtual void refresh_rows(s32 index);

    /**
     * @brief Lay the rows out from a scroll offset.
     * @param value Scroll offset of the first row.
     */
    virtual void arrange_rows(float value);

    /**
     * @brief Read the width of the selected text.
     * @return Width.
     */
    virtual float get_selected_width();

    BattleMenuWindows* windows;
    BattleTextNumber rows[8];
    LibSelectionBox current_box;
    LibImageWidget hint_image;
    LibImageWidget cost_labels[2];
    BattleListPosition opened_position;
#ifndef SO3_BATTLE_3253
    float max_text_width;
#endif
    u8 step;
    u8 shows_cost_labels;
    u8 opens_idle;
    u8 unk17cf[0x1];
};

/** Steps of the tactical skill window. */
enum BattleTacticalSkillWindowStep
{
    SKILL_WINDOW_IDLE = 0,
    SKILL_WINDOW_OPENING = 1,
    SKILL_WINDOW_CHOOSING = 3,
    SKILL_WINDOW_CLOSING = 4,
    SKILL_WINDOW_WAITING_FOR_FRAME = 5,
    SKILL_WINDOW_OPENING_OPTIONS = 6,
    SKILL_WINDOW_CHOOSING_OPTION = 8,
    SKILL_WINDOW_CLOSING_OPTIONS = 9
};

/** Container with two panels of seven texts each, with vtable D_15DDF0 in main data. */
class BattleTacticalSkillWindow : public LibContainer
{
public:
    virtual ~BattleTacticalSkillWindow();

    /** @brief Run the step the container is in. */
    virtual void update_state();

    /**
     * @brief Set the tactical skill window up with the skills on the left and the options on the right, all hidden.
     * @param windows Menu windows that own it.
     * @return One on success, else zero.
     */
    s32 init_tactical_window(BattleMenuWindows* windows);

    BattleMenuWindows* windows;
    BattleTextEntry skill_rows[7];
    LibAggregateFrame skill_frame;
    LibImageWidget hint_image;
    LibImageWidget option_arrows[2];
    LibMovingWidget skill_cursor;
    LibMarker skill_underline;
    BattleTextEntry option_rows[7];
    LibAggregateFrame option_frame;
    LibSelectionBox option_box;
    LibMovingWidget option_cursor;
    LibMarker option_underline;
    float option_top;
    s32 step;
    s32 row_count;
    s32 selected_row;
    s32 chosen_skill;
    s32 option_count;
    s32 option_help_text;
    s32 selected_option;
    s32 chosen_option;
    s8 skill_states[7];
    u8 row_skills[7];
    u8 option_values[7];
    u8 learned_auras;
    s8 previous_training;
    u8 has_toggled_training;
};

/** Container with two groups of four texts, with vtable D_15E350 in main data. */
class BattleEquipmentList : public BattleMenuList
{
public:
    virtual ~BattleEquipmentList();

    /** @brief Run the step the container is in. */
    virtual void update_state();

    /**
     * @brief Fill the visible rows with the entries from a row on.
     * @param index First entry row shown.
     */
    virtual void refresh_rows(s32 index);

    /**
     * @brief Read the width of the selected text.
     * @return Width.
     */
    virtual float get_selected_width();

    /**
     * @brief Show or hide the equipment list with all of its labels, names and images.
     * @param is_visible Nonzero to show the list.
     */
    void set_equipment_list_visible(s8 is_visible);

    BattleMenuWindows* windows;
    LibTextWidget slot_labels[4];
    BattleText178720Entry item_names[4];
    LibImageWidget image;
    u8 step;
    u8 unkda1[0xF];
};

/** Container with eleven item names, with vtable D_15DAB0 in main data. */
class BattleCampItemList : public BattleMenuList
{
public:
    virtual ~BattleCampItemList();

    /** @brief Run the step the container is in. */
    virtual void update_state();

    /**
     * @brief Fill the visible rows with the entries from a row on.
     * @param index First entry row shown.
     */
    virtual void refresh_rows(s32 index);

    /**
     * @brief Lay the rows out from a scroll offset.
     * @param value Scroll offset of the first row.
     */
    virtual void arrange_rows(float value);

    /**
     * @brief Read the width of the selected text.
     * @return Width.
     */
    virtual float get_selected_width();

    BattleMenuWindows* windows;
    BattleItemCodeEntry rows[11];
    LibImageWidget hint_image;
    u8 unk101c[0x8];
    s8 is_for_equipment;
    u8 step;
    u8 unk1026[0xA];
};

/** Frame drawn behind the factor tooltip, with vtable D_15DC20 in main data. */
class BattleFactorTooltipFrame : public LibWidget
{
public:
    virtual ~BattleFactorTooltipFrame();

    virtual void draw();

    LibStorageBlock0C storage;
    u8 unk4c[4];
};

/** Tooltip that lists up to eight factor texts in a frame. */
class BattleFactorTooltip : public LibContainer
{
public:
    virtual ~BattleFactorTooltip();

    /** @brief Update the tooltip text animation. */
    virtual void update_state();

    /**
     * @brief Set the tooltip up with its frame and eight empty texts.
     * @param windows Menu windows that own the tooltip.
     * @return One on success, else zero.
     */
    s32 init_factor_tooltip(BattleMenuWindows* windows);

    /**
     * @brief Show the tooltip with up to eight texts, once the cursor has rested long enough.
     * @param texts Text numbers, zero after the last one.
     * @param x Horizontal position.
     * @param y Vertical position.
     * @param delay Ticks to wait.
     */
    void show_factor_tooltip(const u16* texts, float x, float y, float delay);

    /**
     * @brief Show the tooltip with one text, once the cursor has rested long enough.
     * @param text Text number.
     * @param x Horizontal position.
     * @param y Vertical position.
     * @param delay Ticks to wait.
     */
    void show_text(s32 text, float x, float y, float delay)
    {
        u16 shown_texts[8];
        shown_texts[0] = text;
        shown_texts[1] = shown_texts[2] = shown_texts[3] = shown_texts[4] = shown_texts[5] = shown_texts[6] = shown_texts[7] = 0;
        show_factor_tooltip(shown_texts, x, y, delay);
    }

    /** @brief Hide the tooltip until the cursor has rested again. */
    void hide()
    {
        rest_time = 0.0f;
        visible = 0;
    }

    BattleMenuWindows* windows;
    BattleFactorTooltipFrame frame;
    LibTextWidget factor_texts[8];
    float position_x;
    float position_y;
    float rest_time;
    u16 texts[8];
    u8 state;
};

class BattleCampItemList;
class BattleCommandList;
class BattleEquipmentList;
class BattleFactorTooltip;
class BattleTacticalSkillWindow;
class BattleTextList;

/** Item type in the list of a battle menu page. */
struct BattleMenuItemType
{
    u16 item_type;
    u16 sort_order;
    u8 count;
    u8 unk05;
};

/** Where each character left the lists of the battle menu. */
struct BattleMenuPositions
{
    u16 item_rows[10];
    u16 item_cells[10];
    u8 symbology_rows[10];
    u8 symbology_cells[10];
    u8 strategy_rows[10];
    u8 strategy_cells[10];
    u8 tactical_rows[10];
    u8 command;
    u8 unk5b;
};

/** Pages of the battle menu that show a list. */
enum BattleMenuPage
{
    MENU_PAGE_SYMBOLOGY = 1,
    MENU_PAGE_TACTICAL_SKILLS = 2,
    MENU_PAGE_STRATEGY = 3,
    MENU_PAGE_ITEMS = 4,
    MENU_PAGE_EQUIPMENT = 5
};

/** Steps of the battle menu. */
enum BattleMenuStep
{
    MENU_CLOSED = 0,
    MENU_OPENING = 1,
    MENU_CLOSING = 2,
    MENU_COMMANDS = 3,
    MENU_TARGET_VIEW = 4,
    MENU_SYMBOLOGY = 5,
    MENU_TACTICAL_SKILLS = 6,
    MENU_STRATEGY = 7,
    MENU_ITEMS = 8,
    MENU_EQUIPMENT = 9
};

/** Commands of the battle menu, in the order of the list. */
enum BattleMenuCommand
{
    MENU_COMMAND_SYMBOLOGY = 0,
    MENU_COMMAND_ITEMS = 1,
    MENU_COMMAND_EQUIPMENT = 2,
    MENU_COMMAND_TACTICAL_SKILLS = 3,
    MENU_COMMAND_STRATEGY = 4,
    MENU_COMMAND_CLOSE = 5
};

/** What a row of the text list shows. */
struct BattleListRow
{
    s32 text;
    s32 number;
    s32 color;
    u8 is_current;
    u8 is_usable;
};

/** Windows of the battle menu, with vtable D_15DA90 in main data. */
class BattleMenuWindows : public LibListObject
{
public:
    virtual ~BattleMenuWindows();

    /** Report the list kind of the camp menu object. */
    virtual s32 get_default_list_kind();

    /** Read the first controller and run the page of the battle menu that is open. */
    virtual void update();

    /**
     * @brief Create the six windows of the battle menu, place them one behind the other and queue them for display.
     * @param text_slot Resource slot of the battle texts.
     * @param base Depth of the first window.
     * @param clear Nonzero to forget the remembered cursor positions.
     * @return One on success, or zero when the memory for the positions or a window is missing.
     */
    s32 init_menu_windows(s32 text_slot, u32 base, s32 clear);

    BattleMenuItemType item_types[750];
    ItemCreationAllocationRecord* item_records[99];
    BattleMenuPositions* remembered_positions;
    BattleCommandList* commands;
    BattleTextList* text_list;
    BattleTacticalSkillWindow* tactical_window;
    BattleEquipmentList* equipment_list;
    BattleCampItemList* item_list;
    BattleFactorTooltip* factor_tooltip;
    LibCharacterRecord* character;
    LibCharacterEquipment* equipment;
    s32 page_kind;
    s32 step;
    s32 page_step;
    s32 pending_sound;
    s32 chosen_command;
    s32 chosen_row;
    s32 item_type_count;
    s32 item_record_count;
    s32 text_slot;
    s16 chosen_item;
    s16 previous_equipment[4];
    s16 new_equipment[4];
    u16 used_item_type;
    u16 worn_item_type;
    u16 held_buttons;
    u16 pressed_buttons;
    u16 repeated_buttons;
    u8 has_toggled_training[3];
    u8 blocked_for_all;
    u8 member;
    u8 blocked_for_member;
    u8 blocked_commands;
    u8 equipment_slot;
    u8 has_changed_equipment;
    u8 is_closed;
    s8 has_chosen_command;
    u8 is_page_interrupted;
};

/**
 * @brief Allocate and construct a widget.
 * @return The widget, or null when out of memory.
 */
template<class T> inline T* allocate_widget()
{
    return new (0) T;
}

/**
 * @brief Create a widget.
 * @return The widget, or null when out of memory.
 */
template<class T> inline T* construct_widget()
{
    return allocate_widget<T>();
}

/**
 * @brief Create a widget.
 * @return The widget, or null when out of memory.
 */
// TODO: the callers only match with the new three calls deep; I haven't worked out what the original did.
template<class T> inline T* create_widget()
{
    return construct_widget<T>();
}

#endif
