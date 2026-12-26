#include "overlays/3253-00/enemies/common_soldier.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_character.h"

/**
 * @brief Run the special attack: turn the model back to the actor's direction and wait for the end of the motion.
 */
void BattleCommonSoldierActor::update_special_attack_1()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        store_model_direction(this);
        action_step++;
        break;
    }

    battle_enemy_update_action(this);
}

/** @brief Run a normal attack. Variant 1 plays a sound when the hit window of attack 6 closes. */
void BattleCommonSoldierActor::update_attack()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    u8 action = this->action;

    if (action == 6 && variant == 1)
    {
        switch (action_step)
        {
        case 0:
            BattleActionTiming* timing = &action_data[action]->timings[0];
            float frame = battle_get_part_frame(&part_set);
            u16 end_frame = timing->end_frame;
            float end_time = (float)(u32)end_frame;

            if (!(frame < end_time))
            {
                resident_sound_play_at(g_sound, 0x15E, sound_emitter, 0, 0, 0x7F, -0x5DC);
                action_step++;
            }

            break;
        }
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Handle a state change: when a special attack ends, set the two flags that end an attack, then clear the plan.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleCommonSoldierActor::on_state_change(u8 new_state, u8 previous_state)
{
    if (previous_state == 0xD)
    {
        unk545_2 = 1;
        aligns_to_model = 1;
    }

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}

/** @brief Pick the variant from the character id and look up the joints. */
void BattleCommonSoldierActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x23E:
        variant = 1;
        break;
    default:
        variant = 0;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
