#include "overlays/3454-00/enemies/common_soldier.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_character.h"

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
    default:
        if (battle_part_is_finished(&part_set))
        {
            unk545_bits.silent_hit = 1;
            unk545_bits.has_experience_bonus = 1;
        }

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
                resident_sound_play_at(g_sound, 0x198, sound_emitter, 0, 0, 0x7F, -0x5DC);
                action_step++;
            }

            break;
        }
    }

    battle_enemy_update_action(this);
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
