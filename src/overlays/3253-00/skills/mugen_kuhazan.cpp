#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_actions.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/magic/fire_bolt_object.h"
#include "overlays/3253-00/skills/albel.h"
#include "overlays/3253-00/skills/kuhazan.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/system/battle_setup.h"

class Battle2B2050Object;
class BattleGeneralAttack;
struct BattleIndexedData;

extern float D_3E1CB0[];
extern float D_3E1CB4[];

/**
 * @brief Run Albel's Mugen Kuhazan. He throws blades of air for as long as the player chains it.
 */
void BattleAlbelActor::update_albel_mugen_kuhazan()
{
    switch (action_step)
    {
    case 0:
    {
        prepare_skill();
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        action_counter2 = 0;

        release_sequencer(3);

        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(&ability_data[find_ability_slot(ability)], 6));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (85, g_mugen_kuhazan_cpp_name) BattleDebugText, g_mugen_kuhazan_sequencer_text);
        }

        break;
    }
    case 1:
    {
        if (action_counter4 == 0 && check_chain_input(0x1B, 0, -1) != 0)
        {
            action_counter4 = 1;
        }

        u8 section = action_counter2;

        if (action_counter3 == 0 && (section == 1 || section == 2))
        {
            if (!(motion_player.get_track_value(8) <= 0.0f))
            {
                Battle2B2050Object* hand_node = (Battle2B2050Object*)control_joint2;
                check_joint(hand_node, 108, g_mugen_kuhazan_cpp_name);

                if (hand_node->unk61 == 0)
                {
                    hand_node->func_slot60();
                }

                FieldVec4A position;
                position.x = hand_node->unk9c;
                position.y = hand_node->unkac;
                position.z = hand_node->unkbc;
                position.w = 1.0f;
                FieldVec4A rotation = this->rotation;
                BattleIndexedData* data = &ability_data[find_ability_slot(ability)];
                BattleEffect* smoke = new (122, g_mugen_kuhazan_cpp_name) BattleEffect;

                if (smoke != 0)
                {
                    smoke->position = position;
                    smoke->rotation = rotation;
                    smoke->unk458[0] = 0;
                    smoke->ends_itself = 1;
                    smoke->waits_for_particles = 1;
                    bool has_failed = 1;

                    if (smoke->load((void*)battle_get_indexed_entry(data, 2), battle_get_indexed_entry(data, 3), 0, 0) & 0xFF)
                    {
                        s32 slot = g_battle->app->effects->add(smoke, 1, 2);

                        if (slot >= 0)
                        {
                            ((BattleGeneralAttack*)smoke)->start_effect_sequencer((void*)battle_get_indexed_entry(data, 7), 0);
                            smoke->set_range(3, 0);
                            smoke->pool = 2;
                            smoke->slot = slot;
                            has_failed = 0;
                        }
                    }

                    if (has_failed)
                    {
                        delete smoke;
                        smoke = 0;
                        FlushCache(0);
                    }
                }

                if (smoke == 0)
                {
                    battle_show_debug_text(new (148, g_mugen_kuhazan_cpp_name) BattleDebugText, g_mugen_kuhazan_smoke_text);
                }

                BattleKuhazanEffect* wave = new (151, g_mugen_kuhazan_cpp_name) BattleKuhazanEffect;

                if (wave != 0)
                {
                    wave->set_actors(target, this);
                    wave->set_attack(2, ability);
                    wave->position = position;
                    wave->rotation = rotation;
                    s32 shape_source = battle_get_indexed_entry(data, 1);
                    s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 2) - shape_source);
                    bool has_failed = 1;

                    if (shape_data != 0 && wave->load((void*)battle_get_indexed_entry(data, 0), shape_data, 1) & 0xFF)
                    {
                        s32 slot = g_battle->app->effects->add(wave, 1, 2);

                        if (slot >= 0)
                        {
                            ((BattleFireBoltEffect*)wave)->start_model_effect_sequencer((void*)battle_get_indexed_entry(data, 8), 0);
                            has_failed = 0;
                            wave->pool = 2;
                            wave->slot = slot;
                        }
                    }

                    if (has_failed)
                    {
                        wave->destroy();
                        wave = 0;
                        FlushCache(0);
                    }
                }

                if (wave == 0)
                {
                    battle_show_debug_text(new (183, g_mugen_kuhazan_cpp_name) BattleDebugText, g_mugen_kuhazan_object_text);
                }

                action_counter3 = 1;
            }
        }
        else
        {
            float marker;
            motion_player.get_marker(&marker);

            if (section < (u8)marker)
            {
                switch (section)
                {
                case 0:
                    action_counter2 = 1;
                    action_counter3 = 0;
                    motion_player.set_frame(D_3E1CB4[0]);
                    break;
                case 1:
                {
                    s32 next_section;

                    if (action_counter4 != 0 && pay_skill_step_fury(0x1B, 0, 1) != 0)
                    {
                        next_section = 2;
                        action_counter2 = next_section;
                        action_counter3 = 0;
                        action_counter4 = 0;
                        turn_to_actor(target, 0.15f);
                    }
                    else
                    {
                        next_section = 4;
                        action_step++;
                        action_counter2 = next_section;
                    }

                    motion_player.set_frame(D_3E1CB0[next_section]);
                    break;
                }
                case 2:
                {
                    s32 next_section;

                    if (action_counter4 != 0 && pay_skill_step_fury(0x1B, 0, 1) != 0)
                    {
                        next_section = 1;
                        action_counter2 = next_section;
                        action_counter3 = 0;
                        action_counter4 = 0;
                        turn_to_actor(target, 0.15f);
                    }
                    else
                    {
                        next_section = 3;
                        action_step++;
                        action_counter2 = next_section;
                        motion_player.set_hold(1);
                    }

                    motion_player.set_frame(D_3E1CB0[next_section]);
                    break;
                }
                }
            }
        }

        break;
    }
    default:
    {
        bool has_ended = 0;

        if (action_counter2 == 3)
        {
            if (motion_player.is_held() != 0)
            {
                has_ended = 1;
                motion_player.set_hold(0);
                motion_player.resume();
            }
        }
        else if (motion_player.is_finished())
        {
            has_ended = 1;
        }

        if (has_ended)
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);

            release_sequencer(3);
        }

        break;
    }
    }
}
