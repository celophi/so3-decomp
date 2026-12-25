#include "overlays/3454-00/enemies/skeleton_warrior.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_character.h"

/**
 * @brief Run the special attack: turn the model back to the actor's direction and wait for the end of the motion.
 */
void BattleSkeletonWarriorActor::update_special_attack_1()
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

/** @brief Pick the variant from the character id, then look up the joints. */
void BattleSkeletonWarriorActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x3F:
        variant = 0;
        break;
    case 390:
        variant = 1;
        break;
    case 0x187:
        variant = 2;
        break;
    case 0x188:
        variant = 3;
        break;
    case 0x189:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
