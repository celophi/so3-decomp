#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_actions.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/skills/albel.h"
#include "overlays/3253-00/skills/makousen_object.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

struct BattleIndexedData;

/**
 * @brief Run Albel's Makousen. Each time the player chains it, he goes on draining.
 */
void BattleAlbelActor::update_albel_makousen()
{
    s32 marker;

    switch (action_step)
    {
    case 0:
    {
        prepare_skill();
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);

        release_sequencer(3);

        BattleIndexedData* data = &ability_data[find_ability_slot(ability)];
        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(data, 4));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (60, g_makousen_cpp_name) BattleDebugText, g_makousen_sequencer_text);
        }

        BattleMakousenEffect* effect = new (63, g_makousen_cpp_name) BattleMakousenEffect;

        if (effect != 0)
        {
            effect->set_actors(target, this);
            bool has_failed = 1;
            effect->set_attack(2, ability);
            effect->model->linked = model;
            effect->unk458[0] = 0;
            FieldVec4A position = this->position;
            effect->position = position;
            FieldVec4A rotation = this->rotation;
            effect->rotation = rotation;

            if (effect->load((void*)battle_get_indexed_entry(data, 0), battle_get_indexed_entry(data, 1), 0, 0) & 0xFF)
            {
                BattleEffectManager* manager = g_battle->app->effects;
                s32 slot = manager->add(effect, 1, 4);

                if (slot >= 0)
                {
                    has_failed = 0;
                    effect->pool = 4;
                    effect->slot = slot;
                    skill_effect.pool = 4;
                    skill_effect.slot = slot;
                    skill_effect.serial = manager->get_serial(4, slot);
                }
            }

            if (has_failed)
            {
                effect->destroy();
                effect = 0;
                FlushCache(0);
            }
        }

        if (effect == 0)
        {
            battle_show_debug_text(new (102, g_makousen_cpp_name) BattleDebugText, g_makousen_object_text);
        }

        skill_effect.object = (BattleGeneralAttack*)effect;
        action_step++;
        break;
    }
    case 1:
        if (motion_player.get_marker((float*)&marker))
        {
            action_step++;
            motion_player.set_hold(1);
        }

        break;
    case 2:
        if (action_counter2 == 0 && check_chain_input(0x19, 0, -100) != 0)
        {
            action_counter2 = 1;
        }

        if (g_battle->status->phase <= 5)
        {
            if (motion_player.is_held() != 0)
            {
                if (action_counter2 != 0 && pay_skill_step_fury(0x19, 0, 1) != 0)
                {
                    motion_player.set_frame(64.0f);
                    BattleGeneralAttack* effect = skill_effect.object;

                    if (effect != 0)
                    {
                        bool is_loaded = skill_effect.is_registered();

                        if (is_loaded)
                        {
                            effect->motion_player.set_frame(64.0f);
                        }
                        else
                        {
                            skill_effect.object = 0;
                        }
                    }

                    action_counter2 = 0;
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
            skill_effect.object = 0;
            action_step++;
        }

        break;
    default:
    {
        if (motion_player.is_finished())
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);

            release_sequencer(3);
        }

        break;
    }
    }
}
