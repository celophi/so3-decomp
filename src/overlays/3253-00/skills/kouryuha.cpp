#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/skills/albel.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

class BattleGeneralAttack;
struct BattleIndexedData;

/**
 * @brief Run Albel's Kouryuha: one attack with nine hit windows that overlap.
 */
void BattleAlbelActor::update_albel_kouryuha()
{
    if (g_battle->status->phase >= 6)
    {
        skill_effect.object = 0;
    }

    switch (action_step)
    {
    case 0:
    {
        prepare_skill();
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        loop_motion_section(6, 3, 3, 0);

        release_sequencer(3);

        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(&ability_data[find_ability_slot(ability)], 5));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (74, g_kouryuha_cpp_name) BattleDebugText, g_kouryuha_sequencer_text);
        }

        BattleGeneralAttack* attack = new (78, g_kouryuha_cpp_name) BattleGeneralAttack;

        if (attack != 0)
        {
            attack->set_actors(target, this);
            attack->set_attack(2, ability);
            FieldVec4A position = this->position;
            attack->position = position;
            FieldVec4A rotation = this->rotation;
            attack->rotation = rotation;
            BattleIndexedData* data = &ability_data[find_ability_slot(ability)];
            s32 shape_source = battle_get_indexed_entry(data, 1);
            void* shape_or_effects = (void*)battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 2) - shape_source);
            bool has_failed = 1;

            if (shape_or_effects != 0 && attack->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 2), (s32)shape_or_effects, 1) & 0xFF)
            {
                s32 slot;
                BattleEffectManager* effects = g_battle->app->effects;
                slot = effects->add(attack, 1, 2);

                if (slot >= 0)
                {
                    attack->pool = 2;
                    attack->slot = slot;
                    attack->hit_interval = 8.0f;
                    has_failed = 0;
                    attack->add_window(8, 115.0f, 149.0f);
                    attack->add_window(16, 136.0f, 163.0f);
                    attack->add_window(8, 163.0f, 192.0f);
                    attack->add_window(16, 176.0f, 207.0f);
                    attack->add_window(8, 203.0f, 231.0f);
                    attack->add_window(16, 215.0f, 244.0f);
                    attack->add_window(4, 145.0f, 175.0f);
                    attack->add_window(4, 185.0f, 220.0f);
                    attack->add_window(4, 226.0f, 260.0f);
                    attack->set_all_windows_resistance(0x20);
                    skill_effect.pool = 2;
                    skill_effect.slot = slot;
                    skill_effect.serial = effects->get_serial(2, slot);
                }
            }

            if (has_failed)
            {
                attack->destroy();
                attack = 0;
                FlushCache(0);
            }
        }

        skill_effect.object = attack;

        if (attack == 0)
        {
            battle_show_debug_text(new (138, g_kouryuha_cpp_name) BattleDebugText, g_kouryuha_effect_text);
        }

        break;
    }
    case 1:
        if (!(motion_player.get_frame() < 93.0f))
        {
            turn_to_actor(target, 0.16666667f);
            action_step++;
        }

        break;
    case 2:
        if (!(motion_player.get_frame() < 105.0f))
        {
            BattleGeneralAttack* attack = skill_effect.object;

            if (attack != 0)
            {
                attack->rotation = this->rotation;
            }

            action_step++;
        }

        break;
    default:
    {
        if (motion_player.is_finished())
        {
            ability_active = 0;
            skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);

            release_sequencer(3);
        }

        break;
    }
    }
}
