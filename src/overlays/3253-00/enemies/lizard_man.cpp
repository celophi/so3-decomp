#include "overlays/3253-00/enemies/lizard_man.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_behavior.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/breath_object.h"
#include "overlays/3253-00/system/battle_setup.h"

struct BattleIndexedData;

class BattleEnemyActor;
struct Obj27E060;

extern const char D_3E7C10[];
extern const char D_3E7BF8[];

struct Battle354F00Object5
{
    u8 unk00[0xB8];
    s32 unkb8;
    u8 unkbc[0x68];
    BattleLizardManActor* unk124;
    s32 unk128;
    s32 unk12c;
    u8 unk130[0x30];
};

/** @brief Run skill 1: breathe on the characters while the hit window is open. */
void BattleLizardManActor::update_skill_1()
{
    Battle354F00Object5 settings;

    if (g_battle->status->phase >= 5)
    {
        BattleBreathObject* target = this->breath;

        if (target != 0)
        {
            target->stop();
            this->breath = 0;
        }

        action_step = 100;
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[0];
        float frame = battle_get_part_frame(&part_set);
        u16 start_frame = timing->start_frame;
        float start_time = (float)(u32)start_frame;

        if (!(frame < start_time))
        {
            action_step++;
            s32 node = (s32)control_joint3;
            BattleIndexedData* records = &effect_records;

            if (node == 0)
            {
                func_115C20(161, D_3E7BF8, 0x18A89, 0, 0, 0, 0);
            }

            if (node != 0)
            {
                memcpy(&settings, (void*)battle_get_indexed_entry(records, 20), 0x160);
                settings.unkb8 = battle_get_indexed_entry(records, 0x13);
                settings.unk124 = this;
                settings.unk128 = 1;
                settings.unk12c = action;
                this->breath = battle_create_breath(this, &settings, node, 2, 0, 300.0f);

                if (this->breath != 0)
                {
                    start_breath_sequencer((BattleBreathObject*)this->breath, (void*)battle_get_indexed_entry(records, 0x17));
                }

                if (this->breath == 0)
                {
                    battle_show_debug_text(new (179, D_3E7BF8) BattleDebugText, D_3E7C10);
                }
            }
        }

        break;
    case 1:
        BattleActionTiming* timing2 = &action_data[action]->timings[0];
        float frame2 = battle_get_part_frame(&part_set);
        u16 end_frame = timing2->end_frame;
        float end_time = (float)(u32)end_frame;

        if (!(frame2 < end_time))
        {
            BattleBreathObject* breath = this->breath;

            if (breath != 0)
            {
                breath->stop();
                this->breath = 0;
            }

            action_step++;
        }

        break;
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Run the special attack: turn the model back to the actor's direction and wait for the end of the motion.
 */
void BattleLizardManActor::update_special_attack_1()
{
    switch (action_step)
    {
    case 0:
        store_model_direction(this);
        action_step++;
        break;
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Play a motion. The standing motion is replaced by an idle gesture in 30 percent of the cases, never twice in a row.
 * @param self Enemy to animate.
 * @param motion Motion number.
 * @param is_looping Nonzero to repeat the motion.
 * @param keeps_time Nonzero to go on at the same point of the motion.
 * @param blend_frames Frames to blend from the old motion.
 */
void set_lizard_man_motion(BattleLizardManActor* self, s32 motion, bool is_looping, s32 keeps_time, float blend_frames)
{
    is_looping = is_looping;
    motion = motion;

    if (motion == 0 && resident_random_fraction() <= 0.3f)
    {
        motion = 0x12;
        is_looping = 0;

    }

    set_actor_motion(self, motion, blend_frames, is_looping, keeps_time);

}

/**
 * @brief Handle a state change: stop the breath and forget the idle gesture.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleLizardManActor::on_state_change(u8 new_state, u8 previous_state)
{
    if ((previous_state & 0xFF) == 0xC)
    {
        BattleBreathObject* breath = this->breath;

        if (breath != 0)
        {
            breath->stop();
            this->breath = 0;
        }
    }

    if (previous_state == 0xD)
    {
        unk545_2 = 1;
        aligns_to_model = 1;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Pick the variant from the character id, then look up the joints. */
void BattleLizardManActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0xE:
        variant = 0;
        break;
    case 0x9A:
        variant = 1;
        break;
    case 0x9B:
        variant = 2;
        break;
    case 0x9C:
        variant = 3;
        break;
    case 0x9D:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
