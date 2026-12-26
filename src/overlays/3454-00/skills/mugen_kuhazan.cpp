#include "overlays/3454-00/skills/mugen_kuhazan.h"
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
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/magic/fire_bolt_object.h"
#include "overlays/3454-00/skills/kuhazan.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;

extern float D_3E0300[];
extern float D_3E0304[];

struct Battle2E71A0Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    BattleAlbelActor* unk20;
    BattleAlbelActor* unk24;
    u8 unk28[0x8];
    s8 unk30;
    u8 unk31[0xF];
};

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
    void* skill_data;
    s32 unused;
    s32 data_offset;
    s32 unused2;
    s32 shape_start;
    u8 section;
    s32 next_section_right;
    s32 aura_wall;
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
    Battle2E71A0Object6 settings;

    switch (self->action_step)
    {
    case 0:
        self->ability_active = 0;
        self->has_placed_object = 0;
        void* old_sequencer = (void*)(s32)self->sequencer;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->sequencer = 0;
        }

        aura_wall = self->aura_wall;

        if (aura_wall != 0)
        {
            is_loaded = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->aura_wall_pool, (s32)self->aura_wall_slot, self->aura_wall_serial);

            if (is_loaded)
            {
                battle_set_part_frame((BattlePartSet*)((void*)(aura_wall + 0x1F0)), (float)300.0f);
            }

            self->aura_wall = 0;
            self->aura_wall_pool = -1;
            self->aura_wall_slot = -1;
            self->aura_wall_serial = -1;
        }

        self->ability_active = 1;
        self->set_motion(((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        self->action_step++;
        self->action_counter2 = 0;
        void* running_sequencer = (void*)(s32)self->sequencer;

        if (running_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, running_sequencer, 3);
            self->sequencer = 0;
        }

        self->sequencer = (BattleSequencer*)((s32)battle_start_sequencer(
            self, (void*)battle_get_indexed_entry((BattleIndexedData*)(&self->ability_data[((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability)]), (s32)6)));
        break;
    case 1:
        if (self->action_counter4 == 0 && ((BattlePlayerActor*)self)->check_chain_input((s32)0x1B, (s32)0, (u32)-1) != 0)
        {
            self->action_counter4 = 1;
        }

        section = self->action_counter2;

        if (self->action_counter3 == 0 && (section == 1 || section == 2))
        {
            if (!(get_motion_channel((BattlePartSet*)&self->part_set, 8) <= 0.0f))
            {
                hand_node = (LibTransform*)self->control_joint2;

                if (hand_node->matrix_ready == 0)
                {
                    hand_node->update_transform_matrix();
                }

                position.x = hand_node->transform.m[0][3];
                position.y = hand_node->transform.m[1][3];
                position.z = hand_node->transform.m[2][3];
                position.w = 1.0f;
                rotation = self->rotation;
                data_offset = ((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability) * 8;
                settings.unk1c = 0;
                settings.unk18 = 0;
                skill_data = (void*)((s32)self + data_offset + 0xDA4);
                settings.unk10 = 0;
                settings.unk14 = 0;
                settings.unk04 = 2;
                settings.unk08 = 3;
                settings.unk0c = (s32)&position;
                settings.unk30 = 0;
                settings.unk00 = (s32)skill_data;
                settings.unk14 = (s32)&rotation;
                settings.unk20 = self;
                settings.unk24 = self;
                void* effect = (void*)(s32)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

                if (effect != 0)
                {
                    ((BattleGeneralAttack*)effect)->start_effect_sequencer((void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)7), 0);
                }

                BattleKuhazanEffect* wave = (BattleKuhazanEffect*)new (0) BattleKuhazanEffect;

                if (wave != 0)
                {
                    wave->target = (void*)((s32)self->target);
                    wave->attacker = (void*)self;
                    ((Battle2B2F50Object2*)&wave->pool)->func_slot2C();
                    ability = self->ability;
                    wave->attack_kind = 2;
                    wave->attack_index = ability;
                    wave->position = position;
                    wave->rotation = rotation;
                    shape_start = battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)1);
                    s32 shape_data = battle_copy_aligned(shape_start, battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)2) - shape_start);
                    has_failed = 1;

                    if (shape_data != 0 && wave->load((void*)(battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)0)), shape_data, 1) & 0xFF)
                    {
                        slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), wave, (s32)1, (s32)2);

                        if (slot >= 0)
                        {
                            wave->power_rate = from_sixteenths(self->get_chain_bonus());
                            ((BattleFireBoltEffect*)wave)->start_model_effect_sequencer((void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)8),
                                                         0);
                            has_failed = 0;
                            wave->pool = 2;
                            wave->slot = slot;
                        }
                    }

                    if (has_failed)
                    {
                        wave->destroy();
                        func_00121FE0(0);
                    }
                }

                self->action_counter3 = 1;
            }
        }
        else
        {
            get_motion_marker((BattlePartSet*)&self->part_set, &marker);

            if (section < (u8)marker)
            {
                switch (section)
                {
                case 0:
                    self->action_counter2 = 1;
                    self->action_counter3 = 0;
                    battle_set_part_frame((BattlePartSet*)&self->part_set, D_3E0304[0]);
                    break;
                case 1:
                    if (self->action_counter4 != 0 && ((BattlePlayerActor*)self)->pay_skill_step_fury(0x1B, 0, 1) != 0)
                    {
                        next_section_left = 2;
                        self->action_counter2 = next_section_left;
                        self->action_counter3 = 0;
                        self->action_counter4 = 0;
                        ((BattleActor*)self)->turn_to_actor(self->target, (float)0.15f);
                    }
                    else
                    {
                        next_section_left = 4;
                        self->action_step++;
                        self->action_counter2 = next_section_left;
                    }

                    battle_set_part_frame((BattlePartSet*)&self->part_set, D_3E0300[next_section_left]);
                    break;
                case 2:
                    if (self->action_counter4 != 0 && ((BattlePlayerActor*)self)->pay_skill_step_fury(0x1B, 0, 1) != 0)
                    {
                        next_section_right = 1;
                        self->action_counter2 = next_section_right;
                        self->action_counter3 = 0;
                        self->action_counter4 = 0;
                        ((BattleActor*)self)->turn_to_actor(self->target, (float)0.15f);
                    }
                    else
                    {
                        next_section_right = 3;
                        self->action_step++;
                        self->action_counter2 = next_section_right;
                        set_motion_hold((BattlePartSet*)&self->part_set, (u8)1);
                    }

                    battle_set_part_frame((BattlePartSet*)&self->part_set, D_3E0300[next_section_right]);
                    break;
                }
            }
        }

        break;
    default:
        has_ended = 0;

        if (self->action_counter2 == 3)
        {
            if (is_motion_held((BattlePartSet*)&self->part_set) != 0)
            {
                has_ended = 1;
                set_motion_hold((BattlePartSet*)&self->part_set, (u8)0);
                resume_motion((BattlePartSet*)&self->part_set);
            }
        }
        else if (battle_part_is_finished((BattlePartSet*)&self->part_set))
        {
            has_ended = 1;
        }

        if (has_ended)
        {
            self->ability_active = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* finished_sequencer = (void*)(s32)self->sequencer;

            if (finished_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_sequencer, 3);
                self->sequencer = 0;
            }
        }

        break;
    }
}
