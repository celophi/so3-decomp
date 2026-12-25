#include "overlays/3454-00/skills/goumashou.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;
struct IndexedRecordTableOwnertext_003C1A40;

struct Battle2E2480Object3;

extern Battle2B2050Object2 D_3E0320[];

float func_004CCBE0(void* object0, void* object1);

struct Battle2E2480Object9
{
    u8 unk00[0x8];
};

class Battle2E2480Object2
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

    u8 unk04[0x4C];
    s32 unk50;
    u8 unk54[0xC];
    u8 unk60[48];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571[0x617];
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
    Battle2E2480Object9 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2E2480Object3* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
    u8 unk2ecc[0x30];
    s32 unk2efc;
    s16 unk2f00;
    s16 unk2f02;
    s32 unk2f04;
};

struct Battle2E2480Object6
{
    void* unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    Battle2E2480Object2* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

struct Battle2E2480Object3
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0xC];
    u8 unk60[48];
    FieldVec4A unk90;
    u8 unka0[0x29C];
    s32 unk33c;
    u8 unk340[0x10];
    float unk350;
    u8 unk354[0x40];
    float unk394;
    u8 unk398[0x12];
    s8 unk3aa;
};

/**
 * @brief Run Albel's Goumashou: one attack with four hit windows, turning to the target twice.
 * @param self Actor to work on.
 */
void update_albel_goumashou(Battle2E2480Object2* self)
{
    Battle2E2480Object6 settings;
    FieldVec4A heading;

    if (g_battle->status->phase >= 6)
    {
        self->unk2ec0 = 0;
    }

    switch (self->unk570)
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
            bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->unk2f02, (s32)self->unk2f00, self->unk2f04);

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
        self->unk570++;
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
        settings.unk00 = skill_data;
        settings.unk04 = 0;
        settings.unk08 = 2;
        settings.unk0c = 1;
        settings.unk10 = (s32)self->unk60;
        settings.unk18 = (s32)&self->unk90;
        settings.unk1c = self->unk50;
        settings.unk24 = self;
        settings.unk28 = (s32)self->unkb88;
        settings.unk2c = 2;
        settings.unk30 = self->unkcdf;
        settings.unk34 = 15.0f;
        Battle2E2480Object3* attack = (Battle2E2480Object3*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->unk394 = from_sixteenths(self->func_slotC8());
            attack->unk3aa = 1;
            attack->unk33c = func_00473390(attack->unk50, D_3E06E0);
            s32 first_window = add_attack_window((Battle3C8390Object2*)attack, 4, 52.0f, 58.0f);
            s32 second_window = add_attack_window((Battle3C8390Object2*)attack, 4, 69.0f, 75.0f);
            s32 third_window = add_attack_window((Battle3C8390Object2*)attack, 8, 92.0f, 101.0f);
            s32 last_window = add_attack_window((Battle3C8390Object2*)attack, 8, 114.0f, 124.0f);
            set_all_attack_windows_resistance((Battle3C8150Object2*)attack, (s32)0x20);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, first_window, (float)60.0f, (float)0.0f);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, second_window, (float)60.0f, (float)0.0f);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, third_window, (float)46.0f, (float)20.0f);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, third_window, (u32)0xFF);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, (float)60.0f, (float)25.0f);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, (u32)0xFF);
            self->unk2ec6 = settings.unk3a;
            self->unk2ec4 = settings.unk38;
            self->unk2ec8 = settings.unk3c;
        }

        self->unk2ec0 = attack;
        break;
    case 1:
    case 3:
        Battle2B7510Object* turn = (Battle2B7510Object*)&D_3E0320[self->unk570 >> 1];

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < turn->unk00))
        {
            battle_actor_turn_to_actor((BattleActor*)self, self->unkb88, turn->unk04);
            self->unk570++;
        }

        break;
    case 2:
    case 4:
        s32 index = (self->unk570 - 1) >> 1;
        Battle2B2050Object2* move = &D_3E0320[index];

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < move->unk08))
        {
            Battle2E2480Object3* running_attack = self->unk2ec0;

            if (running_attack != 0)
            {
                func_004CCBE0(&self->unk90, &heading);
                vu0_move_against_xyz(running_attack->unk60, self->unk60, &heading, move->unk0c);
                const FieldVec4A* direction = &self->unk90;
                running_attack->unk90 = *direction;

                if (index == 0)
                {
                    running_attack->unk350 = 4.0f;
                }
                else
                {
                    running_attack->unk350 = 15.0f;
                }
            }

            self->unk570++;

            if (self->unk570 >= 5)
            {
                self->unk2ec0 = 0;
                return;
            }
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* finished_sequencer = (void*)self->unkbb8;

            if (finished_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_sequencer, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}
