#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/albel.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Run Albel's Aura Wall. The wall stays after the motion is over, and a new battle skill ends it.
 */
void BattleAlbelActor::update_albel_aura_wall()
{
    BattleGeneralAttack* old_wall;

    switch (action_step)
    {
    case 0:
    {
        prepare_skill();
        ability_active = 1;
        has_placed_object = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        release_sequencer(3);

        BattleIndexedData* skill_data = &ability_data[find_ability_slot(ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(skill_data, 5));
        BattleAttackSettings settings;
        settings.data = skill_data;
        settings.model_entry = 0;
        settings.animation_entry = 1;
        settings.shape_entry = 2;
        settings.position = &position;
        settings.rotation = &rotation;
        settings.attacker = this;
        settings.target = target;
        settings.attack_kind = 2;
        settings.attack_index = ability;
        settings.hit_interval = 10.0f;
        BattleGeneralAttack* wall = create_attack_from_settings(&settings);

        if (wall != 0)
        {
            wall->power_rate = from_sixteenths(get_chain_bonus());
            wall->add_window(4, 30.0f, 300.0f);
            aura_wall.pool = settings.pool;
            aura_wall.slot = settings.slot;
            aura_wall.serial = settings.serial;
        }

        aura_wall.object = wall;
        action_step++;
        break;
    }
    case 1:
        if (battle_part_is_finished(&part_set))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            action_step++;
        }

        break;
    }
}
