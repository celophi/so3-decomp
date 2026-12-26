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
    void* unk4c;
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

    void* unkf0;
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
    u8 unk258[4];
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

    void* unkf0;
    BattleResultFrame frame;
    BattleImageLabel heading;
    LibTextWidget text;
    float x;
    float y;
    float unk308;
    u8 unk30c[0x4];
    float unk310;
    float unk314;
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

    void* unkf0;
    BattleResultFrame frame;
    BattleImageLabel label;
    BattleImageNumber number;
    u8 unk25c[0x4];
    float unk260;
    float unk264;
    float unk268;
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
    u8 unk1d0[0x10];
    s32 step;
};

/** Aggregate container with vtable D_15D970 in main data. */
class BattleMenuList : public LibAggregateContainer
{
public:
    /** @brief Construct the container. */
    inline BattleMenuList();

    virtual ~BattleMenuList();

    s32 parent_list;
    float unk414;
    float unk418;
    u8 unk41c;
    u8 unk41d;
    u8 unk41e[0x2];
};

struct BattleMenuWindows;

/** Three images of a BattleCommandList entry. */
struct BattleCommandEntry
{
    /** @brief Construct the images. */
    BattleCommandEntry()
    {
        offset_x = offset_y = 0;
    }

    LibImageAnimation image;
    LibImageAnimation label;
    LibImageAnimation blocked_mark;
    s32 offset_x;
    s32 offset_y;
    s32 finished_count;
    u8 unk138[0x4];
    float unk13c;
    s32 unk140;
    s32 unk144;
    s32 unk148;
    float unk14c;
    s32 state;
    s32 unk154;
    s32 unk158;
    s32 unk15c;
    s32 unk160;
    s32 unk164;
    s8 command;
    s8 is_visible;
    s8 is_blocked;
    u8 unk16b;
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

    LibStorageBlock0C storage;
    u8 unkbc[4];
    BattleCommandEntry entries[6];
    float entry_delay;
    float opacity;
    s32 state;
    s32 state_step;
    s32 selected_command;
    s32 finished_count;
    u8 pad960[0x20];
    s32 unk980;
    s32 unk984;
    u8 unk988[0x18];
};

/** Text with a number behind it and the width of the text. */
struct BattleTextNumber
{
    LibClass178720 text;
    LibNumberWidget number;
    float width;
    s32 text_id;
};

/** Text with one word behind it. */
struct BattleTextEntry
{
#ifdef SO3_BATTLE_3253
    LibClass178720 text;
#else
    LibTextWidget text;
#endif
    s32 width;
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
    LibImageWidget unk1624[2];
    s32 unk17bc;
    s32 unk17c0;
    s32 unk17c4;
#ifndef SO3_BATTLE_3253
    float unk17c8;
#endif
    s8 step;
    s8 shows_cost_labels;
    u8 unk17ce;
    u8 unk17cf[0x1];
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
    s32 init_tactical_window(void* windows);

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
    float unk15c4;
    s32 unk15c8;
    s32 unk15cc;
    s32 selected_row;
    s32 unk15d4;
    s32 unk15d8;
    s32 unk15dc;
    s32 unk15e0;
    s32 unk15e4;
    s8 skill_states[23];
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
    u8 unkda0;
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
    u8 unk101c[9];
    s8 step;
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

struct Battle226F00Object8;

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
    s32 init_factor_tooltip(void* windows);

    /**
     * @brief Show the tooltip with up to eight texts, once the cursor has rested long enough.
     * @param texts Text numbers, zero after the last one.
     * @param x Horizontal position.
     * @param y Vertical position.
     * @param delay Ticks to wait.
     */
    void show_factor_tooltip(Battle226F00Object8* texts, float x, float y, float delay);

    BattleMenuWindows* windows;
    BattleFactorTooltipFrame frame;
    LibTextWidget factor_texts[8];
    float position_x;
    float position_y;
    float position_z;
    u16 factor_ids[8];
    u8 state;
};

class BattleCampItemList;
class BattleCommandList;
class BattleEquipmentList;
class BattleFactorTooltip;
class BattleTacticalSkillWindow;
class BattleTextList;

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

    u8 unk14[0x1320];
    void* remembered_positions;
    BattleCommandList* commands;
    BattleTextList* text_list;
    BattleTacticalSkillWindow* tactical_window;
    BattleEquipmentList* equipment_list;
    BattleCampItemList* item_list;
    BattleFactorTooltip* factor_tooltip;
    LibCharacterRecord* character;
    LibCharacterEquipment* unk1354;
    s32 page_kind;
    s32 step;
    s32 page_step;
    s32 pending_sound;
    u8 chosen_command[0xC];
    s32 unk1374;
    s32 text_slot;
    u8 chosen_item[0xA];
    s16 unk1386[1];
    u8 unk1388[0xC];
    u16 unk1394;
    u16 unk1396;
    s8 has_toggled_training;
    s8 unk1399;
    s8 unk139a;
    u8 blocked_for_all[6];
    u8 is_closed;
    u8 unk13a2[0x1];
    u8 unk13a3;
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
