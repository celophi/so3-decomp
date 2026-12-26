#include "overlays/3253-00/skills/mugen_kuhazan.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/player_actions.h"
#include "overlays/3253-00/characters/player_character.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/interface/effect_manager.h"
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

struct PointBattle2E71A0Object2
{
    float unk00[4];

    PointBattle2E71A0Object2()
    {
    }
};

/**
 * @brief Run Albel's Mugen Kuhazan. He throws blades of air for as long as the player chains it.
 */
void BattleAlbelActor::update_albel_mugen_kuhazan()
{
    switch (action_step)
    {
    case 0:
    {
        prepare_albel_skill(this);
        ability_active = 1;
        set_motion(find_ability_slot(ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        action_counter2 = 0;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            sequencer = 0;
        }

        sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(&ability_data[find_ability_slot(ability)], 6));

        if (sequencer == 0)
        {
            battle_show_debug_text(new (85, D_3E47F0) BattleDebugText, D_3E4810);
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
            if (!(get_motion_channel(&part_set, 8) <= 0.0f))
            {
                Battle2B2050Object* hand_node = (Battle2B2050Object*)control_joint2;
                check_joint(hand_node, 108, D_3E47F0);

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
                BattleEffect* smoke = new (122, D_3E47F0) BattleEffect;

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
                        s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, smoke, 1, 2);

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
                    battle_show_debug_text(new (148, D_3E47F0) BattleDebugText, D_3E4830);
                }

                BattleKuhazanEffect* wave = new (151, D_3E47F0) BattleKuhazanEffect;

                if (wave != 0)
                {
                    set_effect_actors(*wave, target, this);
                    set_effect_attack(*wave, 2, ability);
                    wave->position = position;
                    wave->rotation = rotation;
                    s32 shape_source = battle_get_indexed_entry(data, 1);
                    s32 shape_data = battle_copy_aligned(shape_source, battle_get_indexed_entry(data, 2) - shape_source);
                    bool has_failed = 1;

                    if (shape_data != 0 && wave->load((void*)battle_get_indexed_entry(data, 0), shape_data, 1) & 0xFF)
                    {
                        s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, wave, 1, 2);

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
                    battle_show_debug_text(new (183, D_3E47F0) BattleDebugText, D_3E4850);
                }

                action_counter3 = 1;
            }
        }
        else
        {
            float marker;
            get_motion_marker(&part_set, &marker);

            if (section < (u8)marker)
            {
                switch (section)
                {
                case 0:
                    action_counter2 = 1;
                    action_counter3 = 0;
                    battle_set_part_frame(&part_set, D_3E1CB4[0]);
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

                    battle_set_part_frame(&part_set, D_3E1CB0[next_section]);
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
                        set_motion_hold(&part_set, 1);
                    }

                    battle_set_part_frame(&part_set, D_3E1CB0[next_section]);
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
            if (is_motion_held(&part_set) != 0)
            {
                has_ended = 1;
                set_motion_hold(&part_set, 0);
                resume_motion(&part_set);
            }
        }
        else if (battle_part_is_finished(&part_set))
        {
            has_ended = 1;
        }

        if (has_ended)
        {
            ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                sequencer = 0;
            }
        }

        break;
    }
    }
}
