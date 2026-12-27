#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/skills/nel.h"
#include "overlays/3253-00/skills/raikouha.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/skills/skill_inlines.h"

/**
 * @brief Update Shadow Wave: create an attack that can hit from frame 38 to 67. From frame 68 on it goes on without Nel.
 */
void BattleNelActor::update_shadow_wave_skill()
{
    FieldVec4A start_position;
    FieldVec4A start_rotation;

    if (g_battle->status->phase >= 6)
    {
        ability_effect.object = 0;
    }

    switch (action_step)
    {
    case 0:
        stop_nel_skill_effects();
        ability_active = 1;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        release_sequencer(3);

        BattleIndexedData* ability_data = &this->ability_data[find_ability_slot(this->ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(ability_data, 5));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (63, g_kageharai_cpp_name) BattleDebugText, g_kageharai_sequencer_text);
        }

        BattleGeneralAttack* attack = new (66, g_kageharai_cpp_name) BattleGeneralAttack;

        if (attack != 0)
        {
            attack->set_actors(target, this);
            s32 ability = this->ability;
            attack->set_attack(2, ability);
            start_position = position;
            attack->position = start_position;
            start_rotation = rotation;
            attack->rotation = start_rotation;
            s32 shape = battle_get_indexed_entry(ability_data, 1);
            shape = battle_copy_aligned(shape, battle_get_indexed_entry(ability_data, 2) - shape);
            bool has_failed = 1;

            if (shape != 0)
            {
                if (attack->load((void*)battle_get_indexed_entry(ability_data, 0), battle_get_indexed_entry(ability_data, 2), shape, 1) & 0xFF)
                {
                    BattleEffectManager* effects = get_effect_manager();
                    s32 slot = effects->add(attack, 1, 2);

                    if (slot >= 0)
                    {
                        attack->pool = 2;
                        attack->slot = slot;
                        attack->hit_interval = 12.0f;
                        has_failed = 0;
                        attack->add_window(4, 38.0f, 77.0f);
                        ability_effect.pool = 2;
                        ability_effect.slot = slot;
                        ability_effect.serial = effects->get_serial(2, slot);
                    }
                }
            }

            if (has_failed)
            {
                attack->destroy();
                attack = 0;
                FlushCache(0);
            }
        }

        if (attack == 0)
        {
            battle_show_debug_text(new (112, g_kageharai_cpp_name) BattleDebugText, g_kageharai_object_text);
        }

        ability_effect.object = attack;
        break;
    case 1:
        if (!(motion_player.get_frame() < 77.0f))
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
