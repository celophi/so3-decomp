#include "overlays/3454-00/skills/mugen_souhazan.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;
struct IndexedRecordTableOwnertext_003C1A40;

struct Battle2E78D0Object2;

extern u8 D_3E02C0[];

float func_004CCBE0(void* object0, void* object1);

struct Battle2E78D0Object9
{
    u8 unk00[0x8];
};

class Battle2E78D0Object5
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8C();

    virtual void func_slot90();

    virtual void func_slot94();

    virtual void func_slot98();

    virtual void func_slot9C();

    virtual void func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual u8 func_slotC8();

    u8 unk04[0x5C];
    u8 unk60[48];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571;
    u8 unk572[0x616];
    BattleActor* unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0x8];
    s8 unkcda;
    u8 unkcdb[0x4];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2E78D0Object9 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2E78D0Object2* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    u8 unk2ecc[0x30];
    s32 unk2efc;
    s16 unk2f00;
    s16 unk2f02;
    s32 unk2f04;
};

struct Battle2E78D0Object6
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
    Battle2E78D0Object5* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
    u8 unk40[0xC];
};

struct Battle2E78D0Object10
{
    s8 unk00;
    u8 unk01[0x27];
};

struct Battle2E78D0Object2
{
    u8 unk00[0x60];
    u8 unk60[48];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[420];
    float unk394;
    u8 unk398[0xEE];
    Battle2E78D0Object10 unk486[1];
    s8 unk4ae;
    u8 unk4af[0x27];
    s8 unk4d6;
    u8 unk4d7[0x27];
    s8 unk4fe;
};

/**
 * @brief Run Albel's Mugen Souhazan. Two pairs of slashes follow each other for as long as the player chains it.
 * @param self Actor to work on.
 */
void update_albel_mugen_souhazan(Battle2E78D0Object5* self)
{
    s32 marker;
    Battle2E78D0Object6 settings;
    FieldVec4A heading;
    FieldVec4A move_direction;

    if (g_battle->status->phase >= 6)
    {
        self->unk2ec0 = 0;
    }

    u8 step = self->unk570;

    switch (step)
    {
    case 0:
        self->unkcd1 = 0;
        self->unkcda = 0;
        void* old_sequencer = (void*)self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        s32 aura_wall = self->unk2efc;

        if (aura_wall != 0)
        {
            bool is_loaded =
                battle_is_effect_loaded((Battle243D50Object*)((void*)(g_battle->app->effects)), (s32)self->unk2f02, (s32)self->unk2f00, self->unk2f04);

            if (is_loaded)
            {
                battle_set_part_frame((BattlePartSet*)((void*)(aura_wall + 0x1F0)), (float)300.0f);
            }

            self->unk2efc = 0;
            self->unk2f02 = -1;
            self->unk2f00 = -1;
            self->unk2f04 = -1;
        }

        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        self->unk570 = 1;
        void* running_sequencer = (void*)self->unkbb8;

        if (running_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, running_sequencer, 3);
            self->unkbb8 = 0;
        }

        void* skill_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
        self->unkbb8 = (int)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)5));
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk00 = (s32)skill_data;
        settings.unk04 = 0;
        settings.unk08 = 2;
        settings.unk0c = 1;
        settings.unk10 = (s32)self->unk60;
        settings.unk18 = (s32)&self->unk90;
        settings.unk24 = self;
        settings.unk28 = (s32)self->unkb88;
        settings.unk2c = 2;
        settings.unk30 = self->unkcdf;
        settings.unk34 = 12.0f;
        Battle2E78D0Object2* attack = (Battle2E78D0Object2*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->unk394 = from_sixteenths(self->func_slotC8());
            add_attack_window((Battle3C8390Object2*)attack, 4, 63.0f, 73.0f);
            s32 second_window = add_attack_window((Battle3C8390Object2*)attack, 8, 83.0f, 90.0f);
            s32 third_window = add_attack_window((Battle3C8390Object2*)attack, 0x10, 109.0f, 116.0f);
            s32 last_window = add_attack_window((Battle3C8390Object2*)attack, 0x20, 129.0f, 135.0f);
            s32 last_window_index = last_window;
            attack->unk486[third_window].unk00 = 0;
            attack->unk486[last_window].unk00 = 0;
            set_all_attack_windows_resistance((Battle3C8150Object2*)attack, (s32)0x20);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, second_window, (u32)0x16E);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, second_window, (float)35.0f, (float)16.0f);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, last_window_index, (u32)0x16E);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, last_window_index, (float)35.0f, (float)16.0f);
            self->unk2ec6 = settings.unk3a;
            self->unk2ec4 = settings.unk38;
            self->unk2ec8 = settings.unk3c;
        }

        self->unk2ec0 = attack;
        break;
    case 1:
        if (self->unk571 == 0 && check_chain_input((BattlePlayerActor*)((void*)self), (s32)0x1A, (s32)0, -1) != 0)
        {
            self->unk571 = 1;
        }

        if (get_motion_marker((BattlePartSet*)((void*)self->unk1f0), (float*)((void*)&marker)))
        {
            self->unk570 = 6;
            set_motion_hold((BattlePartSet*)((void*)self->unk1f0), (u8)1);
            void* section_sequencer = (void*)self->unkbb8;

            if (section_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, section_sequencer, 20);
                self->unkbb8 = 0;
            }

            self->unkbb8 = (int)battle_start_sequencer(
                self, (void*)battle_get_indexed_entry(
                          (BattleIndexedData*)(void*)(&self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)]), (s32)6));
            return;
        }
    default:
        break;
    case 2:
        if (self->unk571 == 0 && check_chain_input((BattlePlayerActor*)((void*)self), (s32)0x1A, (s32)0, -1) != 0)
        {
            self->unk571 = 1;
        }

        if (is_motion_held((BattlePartSet*)((void*)self->unk1f0)) != 0)
        {
            Battle2E78D0Object2* first_attack = self->unk2ec0;

            if (first_attack != 0)
            {
                bool is_first_attack_loaded =
                    battle_is_effect_loaded((Battle243D50Object*)((void*)(g_battle->app->effects)), (s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

                if (!is_first_attack_loaded)
                {
                    self->unk2ec0 = 0;
                    first_attack = 0;
                }
            }

            bool ends_first = 1;

            if (g_battle->status->phase < 6 && self->unk571 != 0 && pay_skill_step_fury((BattlePlayerActor*)((void*)self), (s32)0x1A, (s32)0, (s32)1) != 0)
            {
                battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)93.0f);

                if (first_attack != 0)
                {
                    battle_set_part_frame((BattlePartSet*)first_attack->unk1f0, (float)93.0f);
                    first_attack->unk4d6 = 1;
                    first_attack->unk4fe = 1;
                }

                self->unk570 = 8;
                self->unk571 = 0;
                void* chain_sequencer = (void*)self->unkbb8;
                ends_first = 0;

                if (chain_sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, chain_sequencer, 20);
                    self->unkbb8 = 0;
                }

                self->unkbb8 = (int)battle_start_sequencer(
                    self, (void*)battle_get_indexed_entry(
                              (BattleIndexedData*)(void*)(&self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)]), (s32)7));
            }

            if (ends_first)
            {
                battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)190.0f);

                if (first_attack != 0)
                {
                    battle_set_part_frame((BattlePartSet*)first_attack->unk1f0, (float)190.0f);
                }

                self->unk2ec0 = 0;
                self->unk570 = 5;
            }

            resume_motion((BattlePartSet*)((void*)self->unk1f0));
            return;
        }

        break;
    case 3:
        if (self->unk571 == 0 && check_chain_input((BattlePlayerActor*)((void*)self), (s32)0x1A, (s32)0, -1) != 0)
        {
            self->unk571 = 1;
        }

        if (is_motion_held((BattlePartSet*)((void*)self->unk1f0)) != 0)
        {
            Battle2E78D0Object2* second_attack = self->unk2ec0;

            if (second_attack != 0)
            {
                bool is_second_attack_loaded =
                    battle_is_effect_loaded((Battle243D50Object*)((void*)(g_battle->app->effects)), (s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

                if (!is_second_attack_loaded)
                {
                    self->unk2ec0 = 0;
                    second_attack = 0;
                }
            }

            bool ends_second = 1;

            if (g_battle->status->phase < 6 && self->unk571 != 0 && pay_skill_step_fury((BattlePlayerActor*)((void*)self), (s32)0x1A, (s32)0, (s32)1) != 0)
            {
                skip_motion_movement((BattlePartSet*)((void*)self->unk1f0));
                battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)55.0f);

                if (second_attack != 0)
                {
                    battle_set_part_frame((BattlePartSet*)second_attack->unk1f0, (float)55.0f);
                    second_attack->unk486[0].unk00 = 1;
                    second_attack->unk4ae = 1;
                    func_004CCBE0(&self->unk90, &heading);
                    vu0_move_against_xyz(second_attack->unk60, self->unk60, &heading, 38.701f);
                    const FieldVec4A* direction = &self->unk90;
                    second_attack->unk90 = *direction;
                }

                self->unk570 = 6;
                self->unk571 = 0;
                void* second_chain_sequencer = (void*)self->unkbb8;
                ends_second = 0;

                if (second_chain_sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, second_chain_sequencer, 20);
                    self->unkbb8 = 0;
                }

                self->unkbb8 = (int)battle_start_sequencer(
                    self, (void*)battle_get_indexed_entry(
                              (BattleIndexedData*)(void*)(&self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)]), (s32)6));
            }

            if (ends_second)
            {
                battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)142.0f);

                if (second_attack != 0)
                {
                    battle_set_part_frame((BattlePartSet*)second_attack->unk1f0, (float)190.0f);
                }

                self->unk2ec0 = 0;
                self->unk570 = 4;
            }

            resume_motion((BattlePartSet*)((void*)self->unk1f0));
            return;
        }

        break;
    case 4:
        if (is_motion_held((BattlePartSet*)((void*)self->unk1f0)) != 0)
        {
            self->unkcd1 = 0;
            set_motion_hold((BattlePartSet*)((void*)self->unk1f0), (u8)0);
            resume_motion((BattlePartSet*)((void*)self->unk1f0));
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* held_sequencer = (void*)self->unkbb8;

            if (held_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, held_sequencer, 3);
                self->unkbb8 = 0;
                return;
            }
        }

        break;
    case 5:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            set_motion_hold((BattlePartSet*)((void*)self->unk1f0), (u8)0);
            resume_motion((BattlePartSet*)((void*)self->unk1f0));
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* finished_sequencer = (void*)self->unkbb8;

            if (finished_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_sequencer, 3);
                self->unkbb8 = 0;
                return;
            }
        }

        break;
    case 9:
    case 8:
    case 7:
    case 6:
        Battle2B7510Object* turn = (Battle2B7510Object*)((s32)D_3E02C0 + (step - 6) * 0x10);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < turn->unk00))
        {
            battle_actor_turn_to_actor((BattleActor*)self, self->unkb88, turn->unk04);
            self->unk570 += 4;
            return;
        }

        break;
    case 0xD:
    case 0xC:
    case 0xB:
    case 10:
        Battle2B17D0Object5* move = (Battle2B17D0Object5*)((s32)D_3E02C0 + (step - 10) * 0x10);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < move->unk08))
        {
            Battle2E78D0Object2* running_attack = self->unk2ec0;

            if (running_attack != 0)
            {
                func_004CCBE0(&self->unk90, &move_direction);
                vu0_move_against_xyz(running_attack->unk60, self->unk60, &move_direction, move->unk0c);
                const FieldVec4A* direction = &self->unk90;
                running_attack->unk90 = *direction;
            }

            u8 next_step = self->unk570;

            if (next_step == 0xB)
            {
                self->unk570 = 2;
                return;
            }

            if (next_step == 0xD)
            {
                self->unk570 = 3;
                return;
            }

            self->unk570 = next_step - 3;
        }

        break;
    }
}
