#include "overlays/3253-00/enemies/skeleton_warrior.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_character.h"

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
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Handle a state change: when a special attack ends, set the two flags that end an attack, then clear the plan.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattleSkeletonWarriorActor::on_state_change(u8 new_state, u8 previous_state)
{
    if (previous_state == 0xD)
    {
        unk545_2 = 1;
        aligns_to_model = 1;
    }

    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}

/** @brief Pick the variant from the character id, then look up the joints. */
void BattleSkeletonWarriorActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x3F:
        variant = 0;
        break;
    case 0x186:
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
