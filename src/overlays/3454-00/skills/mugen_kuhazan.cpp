#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/magic/fire_bolt_object.h"
#include "overlays/3454-00/skills/kuhazan.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleGeneralAttack;
struct BattleIndexedData;

extern float D_3E0300[];
extern float D_3E0304[];

struct PointBattle2E71A0Object2
{
    float unk00[4];

    PointBattle2E71A0Object2()
    {
    }
};

/** @brief Run Albel's Mugen Kuhazan. He throws blades of air for as long as the player chains it. */
void BattleAlbelActor::update_albel_mugen_kuhazan()
{
    BattleIndexedData* skill_data;
    s32 unused;
    s32 unused2;
    s32 shape_start;
    u8 section;
    s32 next_section_right;
    s32 next_section_left;
    bool has_failed;
    s32 slot;
    LibTransform* hand_node;
    bool has_ended;
    bool is_loaded;
    s32 ability;
    float marker;
    FieldVec4A position;
    FieldVec4A rotation;

    switch (action_step)
    {
    case 0:
        prepare_skill();

        ability_active = 1;
        set_motion(find_ability_slot(this->ability) * 8 + 0xB8, 0.0f, 0, 0);
        action_step++;
        action_counter2 = 0;
        release_sequencer(3);

        sequencer = (BattleSequencer*)((s32)battle_start_sequencer(
            this, (void*)battle_get_indexed_entry((BattleIndexedData*)(&ability_data[find_ability_slot(this->ability)]), (s32)6)));
        break;
    case 1:
        if (action_counter4 == 0 && check_chain_input((s32)0x1B, (s32)0, (u32)-1) != 0)
        {
            action_counter4 = 1;
        }

        section = action_counter2;

        if (action_counter3 == 0 && (section == 1 || section == 2))
        {
            if (!(get_motion_channel(&part_set, 8) <= 0.0f))
            {
                hand_node = (LibTransform*)control_joint2;

                if (hand_node->matrix_ready == 0)
                {
                    hand_node->update_transform_matrix();
                }

                position.x = hand_node->transform.m[0][3];
                position.y = hand_node->transform.m[1][3];
                position.z = hand_node->transform.m[2][3];
                position.w = 1.0f;
                rotation = this->rotation;
                skill_data = &ability_data[find_ability_slot(this->ability)];
                BattleEffectSettings settings;
                settings.model_entry = 2;
                settings.animation_entry = 3;
                settings.position = &position;
                settings.data = skill_data;
                settings.rotation = &rotation;
                settings.attacker = this;
                settings.target = this;
                BattleEffect* effect = create_effect_from_settings(&settings);

                if (effect != 0)
                {
                    ((BattleGeneralAttack*)effect)->start_effect_sequencer((void*)battle_get_indexed_entry(skill_data, (s32)7), 0);
                }

                BattleKuhazanEffect* wave = new (0) BattleKuhazanEffect;

                if (wave != 0)
                {
                    wave->set_actors(target, this);
                    ability = this->ability;
                    wave->set_attack(2, ability);
                    wave->position = position;
                    wave->rotation = rotation;
                    shape_start = battle_get_indexed_entry(skill_data, (s32)1);
                    s32 shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry(skill_data, (s32)2) - shape_start);
                    has_failed = 1;

                    if (shape_data != 0 && wave->load((void*)(battle_get_indexed_entry(skill_data, (s32)0)), shape_data, 1) & 0xFF)
                    {
                        slot = g_battle->app->effects->add(wave, (s32)1, (s32)2);

                        if (slot >= 0)
                        {
                            wave->power_rate = from_sixteenths(get_chain_bonus());
                            ((BattleFireBoltEffect*)wave)->start_model_effect_sequencer((void*)battle_get_indexed_entry(skill_data, (s32)8),
                                                         0);
                            has_failed = 0;
                            wave->pool = 2;
                            wave->slot = slot;
                        }
                    }

                    if (has_failed)
                    {
                        wave->destroy();
                        FlushCache(0);
                    }
                }

                action_counter3 = 1;
            }
        }
        else
        {
            get_motion_marker(&part_set, &marker);

            if (section < (u8)marker)
            {
                switch (section)
                {
                case 0:
                    action_counter2 = 1;
                    action_counter3 = 0;
                    battle_set_part_frame(&part_set, D_3E0304[0]);
                    break;
                case 1:
                    if (action_counter4 != 0 && pay_skill_step_fury(0x1B, 0, 1) != 0)
                    {
                        next_section_left = 2;
                        action_counter2 = next_section_left;
                        action_counter3 = 0;
                        action_counter4 = 0;
                        turn_to_actor(target, (float)0.15f);
                    }
                    else
                    {
                        next_section_left = 4;
                        action_step++;
                        action_counter2 = next_section_left;
                    }

                    battle_set_part_frame(&part_set, D_3E0300[next_section_left]);
                    break;
                case 2:
                    if (action_counter4 != 0 && pay_skill_step_fury(0x1B, 0, 1) != 0)
                    {
                        next_section_right = 1;
                        action_counter2 = next_section_right;
                        action_counter3 = 0;
                        action_counter4 = 0;
                        turn_to_actor(target, (float)0.15f);
                    }
                    else
                    {
                        next_section_right = 3;
                        action_step++;
                        action_counter2 = next_section_right;
                        set_motion_hold(&part_set, (u8)1);
                    }

                    battle_set_part_frame(&part_set, D_3E0300[next_section_right]);
                    break;
                }
            }
        }

        break;
    default:
        has_ended = 0;

        if (action_counter2 == 3)
        {
            if (is_motion_held(&part_set) != 0)
            {
                has_ended = 1;
                set_motion_hold(&part_set, (u8)0);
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
            release_sequencer(3);
        }

        break;
    }
}
