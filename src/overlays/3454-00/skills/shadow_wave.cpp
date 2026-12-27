#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/nel.h"
#include "overlays/3454-00/skills/raikouha.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleGeneralAttack;
struct BattleIndexedData;

extern const char g_weapon02_text[];

/**
 * @brief Update Shadow Wave: create an attack that can hit from frame 38 to 67. From frame 68 on it goes on without Nel.
 */
void BattleNelActor::update_shadow_wave_skill()
{
    if (g_battle->status->phase >= 6)
    {
        ability_effect.object = 0;
    }

    switch (action_step)
    {
    case 0:
    {
        stop_nel_skill_effects();
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        release_sequencer(3);

        BattleIndexedData* ability_data = &this->ability_data[find_ability_slot(ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(ability_data, 5));
        BattleAttackSettings settings;
        settings.model_entry = 0;
        settings.data = ability_data;
        settings.animation_entry = 2;
        settings.shape_entry = 1;
        settings.position = &position;
        settings.rotation = &rotation;
        settings.attacker = this;
        settings.target = target;
        settings.attack_kind = 2;
        settings.attack_index = ability;
        settings.hit_interval = 15.0f;
        BattleGeneralAttack* attack = create_attack_from_settings(&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(get_chain_bonus());
            attack->add_window(4, 38.0f, 67.0f);
            ability_effect.pool = settings.pool;
            ability_effect.slot = settings.slot;
            ability_effect.serial = settings.serial;
        }

        ability_effect.object = attack;
        break;
    }
    case 1:
        if (!(motion_player.get_frame() < 68.0f))
        {
            ability_effect.object = 0;
            action_step++;
        }

        break;
    default:
        if (motion_player.is_finished())
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}
