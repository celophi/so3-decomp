#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/roger.h"
#include "overlays/3454-00/skills/tri_funnel.h"
#include "overlays/3454-00/system/Init.h"

/**
 * @brief Stop Piercing Claw: release its sounds and fade the hit effect out.
 */
void BattleRogerActor::stop_piercing_claw()
{
    ability_active = 0;
    release_sequencer(3);

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* effect = ability_effect.object;

        if (effect != 0)
        {
            bool is_loaded = ability_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.035714287f;
            }

            ability_effect.clear();
        }
    }
    else
    {
        ability_effect.object = 0;
    }
}

/** @brief Update Piercing Claw: create an attack that follows Roger and can hit from frame 57 to 115. */
void BattleRogerActor::update_piercing_claw_skill()
{
    switch (action_step)
    {
    case 0:
    {
        ability_active = 0;
        has_placed_object = 0;
        release_sequencer(3);

        for (s32 i = 0; i < 10; i++)
        {
            mines[i].release(0.035714287f);
        }

        end_tri_funnel();
        stop_roger_skill_effects();
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        release_sequencer(3);

        BattleIndexedData* ability_data = &this->ability_data[find_ability_slot(ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(ability_data, 5));
        BattleAttackSettings settings;
        settings.data = ability_data;
        settings.animation_entry = 1;
        settings.model_entry = 0;
        settings.shape_entry = 2;
        settings.position = &position;
        settings.rotation = &rotation;
        settings.parent = model;
        settings.attacker = this;
        settings.target = target;
        settings.attack_kind = 2;
        settings.attack_index = ability;
        settings.hit_interval = 25.0f;
        BattleGeneralAttack* attack = create_attack_from_settings(&settings);

        if (attack != 0)
        {
            attack->follows_owner_position = 1;
            attack->follows_owner_rotation = 1;
            attack->follows_owner_direction = 0;
            attack->power_rate = from_sixteenths(get_chain_bonus());
            attack->shape_follows_node = 1;
            attack->shape_node = (LibTransform*)lib_find_named_entry((LibEntryManager*)attack->model, g_adummy04_text);
            attack->add_window(4, 57.0f, 115.0f);
            ability_effect.pool = settings.pool;
            ability_effect.slot = settings.slot;
            ability_effect.serial = settings.serial;
        }

        ability_effect.object = attack;
        break;
    }
    default:
        if (motion_player.is_finished())
        {
            ability_active = 0;
            ability_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}
