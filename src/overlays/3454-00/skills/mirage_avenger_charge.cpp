#include "overlays/3454-00/skills/mirage_avenger_charge.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Run Mirage's Avenger Charge: ten hit windows, turning to the target between them. She ends it early if the attack misses.
 * @param self Actor to work on.
 */
void update_mirage_avenger_charge(BattleMirageActor* self)
{
    s32 marker;
    s32 end_marker;

    switch (self->action_step)
    {
    case 0:
    {
        self->ability_active = 1;
        self->set_motion(((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_hold((BattlePartSet*)&self->part_set, (u8)1);
        self->action_step++;
        self->release_sequencer(3);

        BattleIndexedData* skill_data = &self->ability_data[((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability)];
        self->sequencer = (BattleSequencer*)((s32)battle_start_sequencer(self, (void*)battle_get_indexed_entry(skill_data, (s32)5)));
        BattleAttackSettings settings;
        settings.data = skill_data;
        settings.model_entry = 0;
        settings.animation_entry = 2;
        settings.shape_entry = 1;
        settings.position = &self->position;
        settings.rotation = &self->rotation;
        settings.emitter_count = 9;
        settings.attacker = self;
        settings.target = self->target;
        settings.attack_kind = 2;
        settings.attack_index = self->ability;
        settings.hit_interval = 12.0f;
        BattleGeneralAttack* attack = create_attack_from_settings(&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(self->get_chain_bonus());
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)lib_find_named_entry(attack->model, (const char*)D_3E0F98);
            s32 first_window = attack->add_window((s8)4, (float)20.0f, (float)26.0f);
            s32 second_window = attack->add_window((s8)4, (float)38.0f, (float)46.0f);
            s32 third_window = attack->add_window((s8)4, (float)57.0f, (float)63.0f);
            s32 fourth_window = attack->add_window((s8)4, (float)81.0f, (float)86.0f);
            s32 fifth_window = attack->add_window((s8)4, (float)96.0f, (float)103.0f);
            s32 sixth_window = attack->add_window((s8)4, (float)115.0f, (float)122.0f);
            s32 seventh_window = attack->add_window((s8)4, (float)135.0f, (float)141.0f);
            s32 eighth_window = attack->add_window((s8)4, (float)150.0f, (float)157.0f);
            s32 ninth_window = attack->add_window((s8)4, (float)187.0f, (float)209.0f);
            s32 last_window = attack->add_window((s8)4, (float)232.0f, (float)242.0f);
            attack->set_all_windows_resistance((s32)0x20);
            attack->set_window_sound(first_window, (u32)0x17D);
            attack->set_window_sound(second_window, (u32)0x17F);
            attack->set_window_sound(third_window, (u32)0x180);
            attack->set_window_sound(fourth_window, (u32)0x17D);
            attack->set_window_sound(fifth_window, (u32)0x17E);
            attack->set_window_sound(sixth_window, (u32)0x17F);
            attack->set_window_sound(seventh_window, (u32)0x17F);
            attack->set_window_sound(eighth_window, (u32)0x180);
            attack->set_window_sound(ninth_window, (u32)0x17F);
            attack->set_window_sound(last_window, (u32)0x180);
            attack->set_window_down_chance(last_window, (u32)0xFF);
            attack->set_window_knockback(last_window, (float)40.0f, (float)80.0f);
            self->skill_effect.pool = settings.pool;
            self->skill_effect.slot = settings.slot;
            self->skill_effect.serial = settings.serial;
        }

        self->skill_effect.object = attack;
        break;
    }
    case 1:
    case 3:
    case 5:
    case 7:
    case 9:
    case 0xB:
    case 0xD:
        u8 step = self->action_step;
        bool goes_on = 1;

        if (step == 0xB)
        {
            BattleGeneralAttack* reset_attack = self->skill_effect.object;

            if (reset_attack != 0)
            {
                reset_attack->has_hit_target = 0;
            }
        }
        else if (step == 0xD && get_motion_marker((BattlePartSet*)&self->part_set, (float*)&marker))
        {
            resume_motion((BattlePartSet*)&self->part_set);
            BattleGeneralAttack* checked_attack = self->skill_effect.object;

            if (checked_attack == 0 || checked_attack->has_hit_target == 0 || ((BattleActor*)self->target)->is_down() ||
                is_out_of_battle((const BattleObjectB84*)self->target))
            {
                goes_on = 0;
                self->action_step = 100;
                self->action_counter2 = 1;
                self->action_counter3 = 0;
                set_motion_hold((BattlePartSet*)&self->part_set, (u8)0);
                skip_motion_movement((BattlePartSet*)&self->part_set);
                battle_set_part_frame((BattlePartSet*)&self->part_set, (float)333.0f);

                if (checked_attack != 0)
                {
                    bool is_loaded =
                        g_battle->app->effects->is_loaded((s32)self->skill_effect.pool, (s32)self->skill_effect.slot, self->skill_effect.serial);

                    if (is_loaded)
                    {
                        checked_attack->is_fading = 1;
                        checked_attack->fade_rate = 0.1f;
                        self->skill_effect.object = 0;
                    }
                }
            }
            else
            {
                self->release_sequencer(120);

                self->sequencer = (BattleSequencer*)((s32)battle_start_sequencer(
                    self, (void*)battle_get_indexed_entry((BattleIndexedData*)(&self->ability_data[((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability)]),
                                                          (s32)6)));
            }
        }

        if (goes_on)
        {
            Battle2B7510Object* turn = (Battle2B7510Object*)((s32)D_3E0180 + (self->action_step >> 1) * 0x10);

            if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < turn->unk00))
            {
                ((BattleActor*)self)->turn_to_actor((BattleActor*)self->target, turn->unk04);
                self->action_step++;
            }
        }

        break;
    case 2:
    case 4:
    case 6:
    case 8:
    case 10:
    case 0xC:
    case 0xE:
        Battle2B17D0Object5* move = (Battle2B17D0Object5*)((s32)D_3E0180 + ((self->action_step - 1) >> 1) * 0x10);

        if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < move->unk08))
        {
            BattleGeneralAttack* moved_attack = self->skill_effect.object;

            if (moved_attack != 0)
            {
                FieldVec4A heading;
                ((FieldVec4B*)&self->rotation)->lib_quaternion_inverse_z_direction(&heading);
                vu0_move_against_xyz(&moved_attack->position, &self->position, &heading, move->unk0c);
                const FieldVec4A* direction = &self->rotation;
                moved_attack->rotation = *direction;
            }

            self->action_step++;
            return;
        }

        break;
    case 100:
        switch (self->action_counter3)
        {
        case 0:
            if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < 337.0f))
            {
                FieldVec4A velocity;
                ((FieldVec4B*)&self->rotation)->lib_quaternion_inverse_z_direction(&velocity);
                velocity.x *= 24.0f;
                velocity.z *= 24.0f;
                knock_back_actor((BattleActor*)self, (Battle2928D0Object3*)&velocity, (s32)0, (s32)1);
                self->action_counter3++;
                return;
            }

            break;
        case 1:
            if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < 340.0f))
            {
                self->action_counter3++;
                return;
            }

            break;
        default:
            func_003BCBE0((Battle3BCBE0Object2*)(g_battle->app->dust_bursts), (Battle3BCBE0Object3*)&self->position, 2, self->radius);

            if (!(battle_get_part_frame((BattlePartSet*)&self->part_set) < 355.0f))
            {
                self->action_step++;
                return;
            }

            break;
        }

        break;
    default:
        bool has_ended = 0;

        if (self->action_counter2 == 0)
        {
            if (get_motion_marker((BattlePartSet*)&self->part_set, (float*)&end_marker))
            {
                has_ended = 1;
            }
        }
        else if (battle_part_is_finished((BattlePartSet*)&self->part_set))
        {
            has_ended = 1;
        }

        if (has_ended)
        {
            self->ability_active = 0;
            self->skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            self->release_sequencer(3);
        }

        break;
    }
}
