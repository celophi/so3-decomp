#include "overlays/3454-00/enemies/flying_knight.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"

/** @brief Run skill 1: attack and hold the motion at one frame for a while. */
void BattleFlyingKnightActor::update_skill_1()
{
    float marker;

    if (g_battle->status->phase >= 5)
    {
        BattleGeneralAttack* attack = this->attack.get();

        if (is_other_object(attack, 0) != 0)
        {
            attack->is_fading = 1;
            attack->fade_rate = 0.035714287f;
            this->attack.object = 0;
        }

        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattleActionTiming* timing = &action_data[action]->timings[1];

        if (!(motion_player.get_frame() < (float)(u32)timing->start_frame))
        {
            action_counter2 = timing->end_frame;
            this->attack.object =
                (BattleGeneralAttack*)enemy_create_attack((Battle27BF90Object6*)D_3E2BF0, 4, (Battle27BF90Object7*)&position,
                                                                 (Battle27BF90Object8*)&rotation, (s32)model, (Battle27BF90Object9*)&this->attack.slot, 20.0f);
            resident_sound_play_at(g_sound, 0x206, body_joint, 0, 0, 0x7F, 0);
            resident_sound_play_at(g_sound, 0x20D, body_joint, 0, 0, 0x7F, 0);
            action_step++;
        }

        break;
    case 1:
        motion_player.get_marker(&marker);

        if (!(marker < 1.0f))
        {
            action_step++;
            motion_player.set_hold(1);
        }

        break;
    case 2:
        if (g_battle->status->phase < 5)
        {
            if (motion_player.is_held() != 0)
            {
                action_counter2--;

                if (action_counter2 > 0)
                {
                    motion_player.set_frame(61.0f);
                }
                else
                {
                    motion_player.set_hold(0);
                    action_step++;
                }

                motion_player.resume();
            }
        }
        else
        {
            motion_player.set_hold(0);
            motion_player.resume();
            action_step++;
        }

        break;
    default:
        if (motion_player.is_finished())
        {
            this->attack.object = 0;
        }

        break;
    }

    enemy_update_action();
}

/** @brief Run the special attack and take over the direction of the model at its end. */
void BattleFlyingKnightActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        store_model_direction();
        action_step++;
        break;
    default:
        if (motion_player.is_finished())
        {
            unk545_2 = 1;
            aligns_to_model = 1;
        }

        break;
    }

    enemy_update_action();
}

/**
 * @brief Fade out the attack.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleFlyingKnightActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleGeneralAttack* target = attack.get();

    if (is_other_object(target, 0) != 0)
    {
        target->is_fading = 1;
        target->fade_rate = 0.035714287f;
        attack.object = 0;
    }

    ((BattleEnemyActor*)this)->reset_enemy_plan_on_state_change(new_state, previous_state);
}

/** @brief Pick the variant from the character number. */
void BattleFlyingKnightActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x65:
        variant = 0;
        break;
    case 0x152:
        variant = 1;
        break;
    case 0x153:
        variant = 2;
        break;
    case 340:
        variant = 3;
        break;
    case 0x155:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
