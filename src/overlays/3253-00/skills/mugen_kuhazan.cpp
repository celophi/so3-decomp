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
 * @param self Actor to work on.
 */
void update_albel_mugen_kuhazan(BattleAlbelActor* self)
{
    switch (self->action_step)
    {
    case 0:
    {
        prepare_albel_skill(self);
        self->ability_active = 1;
        self->set_motion(find_ability_slot(self, self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        self->action_counter2 = 0;

        if (self->sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
            self->sequencer = 0;
        }

        self->sequencer = battle_start_sequencer(self, (void*)battle_get_indexed_entry(&self->ability_data[find_ability_slot(self, self->ability)], 6));

        if (self->sequencer == 0)
        {
            battle_show_debug_text(new (85, D_3E47F0) BattleDebugText, D_3E4810);
        }

        break;
    }
    case 1:
    {
        if (self->action_counter4 == 0 && check_chain_input(self, 0x1B, 0, -1) != 0)
        {
            self->action_counter4 = 1;
        }

        u8 section = self->action_counter2;

        if (self->action_counter3 == 0 && (section == 1 || section == 2))
        {
            if (!(get_motion_channel(&self->part_set, 8) <= 0.0f))
            {
                Battle2B2050Object* hand_node = (Battle2B2050Object*)self->control_joint2;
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
                FieldVec4A rotation = self->rotation;
                BattleIndexedData* data = &self->ability_data[find_ability_slot(self, self->ability)];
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
                            start_effect_sequencer((BattleGeneralAttack*)smoke, (void*)battle_get_indexed_entry(data, 7), 0);
                            smoke->set_range(3, 0);
                            smoke->unk290 = 2;
                            smoke->unk294 = slot;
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
                    set_effect_actors(*wave, self->target, self);
                    set_effect_attack(*wave, 2, self->ability);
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
                            start_model_effect_sequencer((BattleFireBoltEffect*)wave, (void*)battle_get_indexed_entry(data, 8), 0);
                            has_failed = 0;
                            wave->unk290 = 2;
                            wave->unk294 = slot;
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

                self->action_counter3 = 1;
            }
        }
        else
        {
            float marker;
            get_motion_marker(&self->part_set, &marker);

            if (section < (u8)marker)
            {
                switch (section)
                {
                case 0:
                    self->action_counter2 = 1;
                    self->action_counter3 = 0;
                    battle_set_part_frame(&self->part_set, D_3E1CB4[0]);
                    break;
                case 1:
                {
                    s32 next_section;

                    if (self->action_counter4 != 0 && pay_skill_step_fury(self, 0x1B, 0, 1) != 0)
                    {
                        next_section = 2;
                        self->action_counter2 = next_section;
                        self->action_counter3 = 0;
                        self->action_counter4 = 0;
                        battle_actor_turn_to_actor(self, self->target, 0.15f);
                    }
                    else
                    {
                        next_section = 4;
                        self->action_step++;
                        self->action_counter2 = next_section;
                    }

                    battle_set_part_frame(&self->part_set, D_3E1CB0[next_section]);
                    break;
                }
                case 2:
                {
                    s32 next_section;

                    if (self->action_counter4 != 0 && pay_skill_step_fury(self, 0x1B, 0, 1) != 0)
                    {
                        next_section = 1;
                        self->action_counter2 = next_section;
                        self->action_counter3 = 0;
                        self->action_counter4 = 0;
                        battle_actor_turn_to_actor(self, self->target, 0.15f);
                    }
                    else
                    {
                        next_section = 3;
                        self->action_step++;
                        self->action_counter2 = next_section;
                        set_motion_hold(&self->part_set, 1);
                    }

                    battle_set_part_frame(&self->part_set, D_3E1CB0[next_section]);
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

        if (self->action_counter2 == 3)
        {
            if (is_motion_held(&self->part_set) != 0)
            {
                has_ended = 1;
                set_motion_hold(&self->part_set, 0);
                resume_motion(&self->part_set);
            }
        }
        else if (battle_part_is_finished(&self->part_set))
        {
            has_ended = 1;
        }

        if (has_ended)
        {
            self->ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);

            if (self->sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
    }
}
