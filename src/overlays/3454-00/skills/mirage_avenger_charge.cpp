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

struct Battle2EC680Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    BattleMirageActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
    u8 unk40[0x8];
};

/**
 * @brief Run Mirage's Avenger Charge: ten hit windows, turning to the target between them. She ends it early if the attack misses.
 * @param self Actor to work on.
 */
void update_mirage_avenger_charge(BattleMirageActor* self)
{
    s32 marker;
    s32 end_marker;
    Battle2EC680Object6 settings;
    FieldVec4A heading;
    FieldVec4A velocity;

    switch (self->action_step)
    {
    case 0:
        self->ability_active = 1;
        self->set_motion(((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_hold((BattlePartSet*)&self->part_set, (u8)1);
        self->action_step++;
        void* sequencer = (void*)(s32)self->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->sequencer = 0;
        }

        void* skill_data = &self->ability_data[((BattlePlayerActor*)self)->find_ability_slot((s32)self->ability)];
        self->sequencer = (BattleSequencer*)((s32)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)5)));
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk00 = (s32)skill_data;
        settings.unk04 = 0;
        settings.unk08 = 2;
        settings.unk0c = 1;
        settings.unk10 = (s32)&self->position;
        settings.unk18 = (s32)&self->rotation;
        settings.unk20 = 9;
        settings.unk24 = self;
        settings.unk28 = (s32)self->target;
        settings.unk2c = 2;
        settings.unk30 = self->ability;
        settings.unk34 = 12.0f;
        BattleGeneralAttack* attack = (BattleGeneralAttack*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(self->get_chain_bonus());
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)func_00473390(attack->model, D_3E0F98);
            s32 first_window = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)20.0f, (float)26.0f);
            s32 second_window = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)38.0f, (float)46.0f);
            s32 third_window = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)57.0f, (float)63.0f);
            s32 fourth_window = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)81.0f, (float)86.0f);
            s32 fifth_window = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)96.0f, (float)103.0f);
            s32 sixth_window = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)115.0f, (float)122.0f);
            s32 seventh_window = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)135.0f, (float)141.0f);
            s32 eighth_window = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)150.0f, (float)157.0f);
            s32 ninth_window = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)187.0f, (float)209.0f);
            s32 last_window = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)232.0f, (float)242.0f);
            set_all_attack_windows_resistance((BattleGeneralAttack*)attack, (s32)0x20);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, first_window, (u32)0x17D);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, second_window, (u32)0x17F);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, third_window, (u32)0x180);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, fourth_window, (u32)0x17D);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, fifth_window, (u32)0x17E);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, sixth_window, (u32)0x17F);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, seventh_window, (u32)0x17F);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, eighth_window, (u32)0x180);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, ninth_window, (u32)0x17F);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, (u32)0x180);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, (u32)0xFF);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, (float)40.0f, (float)80.0f);
            self->skill_effect.pool = settings.unk3a;
            self->skill_effect.slot = settings.unk38;
            self->skill_effect.serial = settings.unk3c;
        }

        self->skill_effect.object = attack;
        break;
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
                reset_attack->unk5f7 = 0;
            }
        }
        else if (step == 0xD && get_motion_marker((BattlePartSet*)&self->part_set, (float*)&marker))
        {
            resume_motion((BattlePartSet*)&self->part_set);
            BattleGeneralAttack* checked_attack = self->skill_effect.object;

            if (checked_attack == 0 || checked_attack->unk5f7 == 0 || ((BattleActor*)self->target)->is_down() ||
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
                        battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->skill_effect.pool, (s32)self->skill_effect.slot, self->skill_effect.serial);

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
                void* combo_sequencer = (void*)(s32)self->sequencer;

                if (combo_sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, combo_sequencer, 120);
                    self->sequencer = 0;
                }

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
                func_004CCBE0(&self->rotation, &heading);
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
                func_004CCBE0(&self->rotation, &velocity);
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
