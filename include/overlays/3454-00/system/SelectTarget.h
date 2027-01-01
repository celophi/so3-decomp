#ifndef SO3_OVERLAYS_3454_00_SYSTEM_SELECTTARGET_H
#define SO3_OVERLAYS_3454_00_SYSTEM_SELECTTARGET_H

#include "types.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/3454-00/battle_packets.h"

class BattleRangeDisplay;

/** How a target selection ended. */
enum BattleTargetResult
{
    TARGET_RESULT_CANCELED = 0,
    TARGET_RESULT_CHOSEN = 1,
    TARGET_RESULT_CHOSEN_SECOND_BUTTON = 2,
    TARGET_RESULT_MENU_OPENED = 3,
    TARGET_RESULT_NONE = 0xFF
};

/** Lets the player choose the target of an attack, a skill or an item, with vtable D_15C7E0 in main data. */
class BattleTargetSelector : public BattleScreenCallbackPass
{
    public:
        /** What the player chooses between, in the order the shoulder buttons go through. */
        enum Mode
        {
            MODE_PARTY_MEMBER = 0,
            MODE_WHOLE_PARTY = 1,
            MODE_ENEMY = 2,
            MODE_ALL_ENEMIES = 3,
            MODE_ANYONE = 4,
            MODE_EVERYONE = 5,
            MODE_COUNT = 6
        };

        /** Side of the selection; the first two are what battle_get_side returns. */
        enum Side
        {
            SIDE_PARTY = 0,
            SIDE_ENEMIES = 1,
            SIDE_BOTH = 0xFF
        };

        enum
        {
            CURSOR_COLOR_COUNT = 4
        };

#ifdef SO3_BATTLE_3253
        /** @brief Create the packets, the texts and the marker on the ground, and start without targets. */
        BattleTargetSelector();
#else
        /**
         * @brief Create the packets, the texts and the marker on the ground, and start without targets.
         * @param player Player of a versus battle, or a negative number for the normal battle, which also shows the texts.
         */
        BattleTargetSelector(s32 player);
#endif

        /** @brief Delete both texts. */
        virtual ~BattleTargetSelector();

        /** @brief Read the pad to move, confirm or cancel the selection or to change its mode, then animate and draw it. */
        virtual void update();

        /** @brief Draw in bucket 9. */
        virtual void set_default_draw_bucket();

        /**
         * @brief Draw the bar behind the name of the target. Color and icon show the side of the target.
         * @param buffer Packet to write to.
         */
        void draw_target_name_bar(ResidentPacket* buffer);

        /**
         * @brief Draw an image and an arrow with moving colors over every target on the screen.
         * @param buffer Packet to write to.
         */
        void draw_target_cursors(ResidentPacket* buffer);

        /** @brief Find the screen places of the targets, draw their cursors and the name bar, and move the texts along. */
        void draw_target_selector();

        /**
         * @brief Multiply all colors of an actor's model by one factor.
         * @param actor Actor to change.
         * @param brightness Factor, one for the normal colors.
         */
        void set_target_brightness(BattleActor* actor, float brightness);

        /** @brief Give all actors that could be chosen their normal colors back. */
        void reset_target_brightness();

        /**
         * @brief Move the selection to the nearest actor in the direction of the pressed button, or to the nearest other
         *        actor when the selected one is down.
         */
        void move_target_selection();

        /** @brief Close the selector once a result is there: store the chosen targets and clear every highlight. */
        void finish_target_selection();

        /** @brief List the actors that the current mode allows, select the first target and highlight it. */
        void list_selectable_targets();

        /** @brief Go to the next or previous allowed mode: one or all targets of the party, the enemies or both. */
        void step_target_mode();

        /**
         * @brief Prepare a new selection: store what may be chosen, pick the first mode and list its targets.
         * @param kind What the target is for, a BattleTargetSelection; it decides which buttons confirm and cancel.
         * @param allowed BattleTargetFlags of everything that may be chosen.
         * @param first BattleTargetFlags of the first mode, or zero to take the first allowed one.
         * @param is_fixed Nonzero when the player may not change the mode.
         * @param min_radius Smallest radius of the marker on the ground.
         */
        void start_target_selection(s32 kind, s32 allowed, s32 first, u8 is_fixed, float min_radius);

        u8 is_active;
        u8 cursor_step;
        s8 unke2;
        s8 unke3;
        u8 unke4[0x4];
        s64 shaded_quad_tag[2];
        s64 flat_quad_tag[2];
        s64 sprite_tag[2];
        s32 color_steps[CURSOR_COLOR_COUNT];
        u8 is_color_returning[CURSOR_COLOR_COUNT];
        BattleCharacterManager* characters;
        BattleActor* selectable_targets[BattleCharacterManager::ACTOR_COUNT];
        BattleActor* self_target;
        LibTextWidget* name_text;
        LibTextWidget* hint_text;
        BattleRangeDisplay* range_marker;
        BattleActor* chosen_targets[BattleCharacterManager::ACTOR_COUNT];
        s32 chosen_count;
        s32 mode_flags;
        s32 allowed_flags;
        s32 mode_index;
        s32 mode_count;
        s32 target_count;
        s32 selected_index;
        s32 cursor_count;
        float name_width;
        float name_slide_x;
        float unk1c0;
        float marker_radius;
        float hint_slide_x;
        float min_marker_radius;
        float brightness_phase;
        float brightness;
        u16 confirm_buttons;
        u16 cancel_buttons;
        u16 extra_buttons;
#ifndef SO3_BATTLE_3253
        s8 player;
        u8 pad_index;
#endif
        u8 result;
        u8 selection_kind;
        u8 selected_side;
        u8 needs_new_target;
        u8 selects_all;
        u8 is_mode_fixed;
        u8 steps_forward;
        u8 skips_single_side;
        u8 selects_self;
        u8 has_no_target;
#ifdef SO3_BATTLE_3253
        u8 unk1e8[0x8];
#else
        u8 unk1ea[0x6];
#endif
        FieldVec4A cursor_offset;
        FieldVec4A cursor_speed;
        FieldVec4A followed_positions[2];
        FieldVec4A screen_positions[BattleCharacterManager::ACTOR_COUNT];
#ifdef SO3_BATTLE_3253
        s32 menu_state;
        s32 menu_line;
        s32 menu_sets_status;
        u8 unk2ec[0x4];
#endif
};

#endif
