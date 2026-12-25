#include "overlays/3454-00/skills/infinity_arts.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/cliff.h"
#include "overlays/3454-00/system/battle_setup.h"

/**
 * @brief Stop Infinity Arts early and fade out its attack.
 * @param self Actor to work on.
 */
void stop_cliff_infinity_arts(BattleCliffActor* self)
{
    self->ability_active = 0;
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        Battle2BF720Object2* effect = (Battle2BF720Object2*)self->skill_effect.object;

        if (effect != 0)
        {
            bool is_loaded = self->skill_effect.is_registered();

            if (is_loaded != 0)
            {
                effect->unk3a9 = 1;
                effect->unk360 = 0x3D124925;
            }

            self->skill_effect.object = 0;
            self->skill_effect.pool = -1;
            self->skill_effect.slot = -1;
            self->skill_effect.serial = -1;
        }
    }
    else
    {
        self->skill_effect.object = 0;
    }
}

class BattleActor;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;
struct IndexedRecordTableOwnertext_003C1A40;

struct Battle2E1EB0Object2;

extern Battle2B2050Object2 D_3E0340[];

float func_004CCBE0(void* object0, void* object1);

struct Battle2E1EB0Object7
{
    u8 unk00[0x8];
};

class Battle2E1EB0Object5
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
    u8 unk571[0x617];
    BattleActor* unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2E1EB0Object7 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2E1EB0Object2* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
};

struct Battle2E1EB0Object6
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
    Battle2E1EB0Object5* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

struct Battle2E1EB0Object2
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0xC];
    u8 unk60[48];
    FieldVec4A unk90;
    u8 unka0[0x29C];
    s32 unk33c;
    u8 unk340[0x54];
    float unk394;
    u8 unk398[0x12];
    s8 unk3aa;
};

/**
 * @brief Run Cliff's Infinity Arts: ten hits, turning to the target and moving the attack along between them.
 * @param self Actor to work on.
 */
void update_cliff_infinity_arts(Battle2E1EB0Object5* self)
{
    Battle2E1EB0Object6 settings;
    FieldVec4A heading;
    u8 step = self->unk570;

    switch (step)
    {
    case 0:
        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        self->unk570++;
        void* old_sequencer = (void*)self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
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
        settings.unk20 = 10;
        settings.unk24 = self;
        settings.unk28 = (s32)self->unkb88;
        settings.unk2c = 2;
        settings.unk30 = self->unkcdf;
        settings.unk34 = 12.0f;
        Battle2E1EB0Object2* attack = (Battle2E1EB0Object2*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->unk394 = from_sixteenths(self->func_slotC8());
            attack->unk3aa = 1;
            attack->unk33c = func_00473390(attack->unk50, D_3E0CE0);
            add_attack_window((Battle3C8390Object2*)attack, 4, 21.0f, 28.0f);
            s32 second_window = add_attack_window((Battle3C8390Object2*)attack, 4, 54.0f, 70.0f);
            s32 third_window = add_attack_window((Battle3C8390Object2*)attack, 4, 94.0f, 100.0f);
            s32 fourth_window = add_attack_window((Battle3C8390Object2*)attack, 4, 114.0f, 118.0f);
            s32 fifth_window = add_attack_window((Battle3C8390Object2*)attack, 4, 131.0f, 134.0f);
            s32 sixth_window = add_attack_window((Battle3C8390Object2*)attack, 4, 158.0f, 162.0f);
            s32 seventh_window = add_attack_window((Battle3C8390Object2*)attack, 4, 175.0f, 180.0f);
            s32 eighth_window = add_attack_window((Battle3C8390Object2*)attack, 4, 204.0f, 213.0f);
            s32 ninth_window = add_attack_window((Battle3C8390Object2*)attack, 4, 234.0f, 242.0f);
            s32 last_window = add_attack_window((Battle3C8390Object2*)attack, 4, 264.0f, 270.0f);
            set_all_attack_windows_resistance((Battle3C8150Object2*)attack, (s32)0x20);
            set_attack_windows_down_chance((s32)attack, third_window, last_window, 0xFF);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, second_window, (float)30.0f, (float)0.0f);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, third_window, (float)24.0f, (float)38.0f);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, third_window, (u32)0x169);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, fourth_window, (float)22.0f, (float)30.0f);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, fifth_window, (float)26.0f, (float)32.0f);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, sixth_window, (float)26.0f, (float)25.0f);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, seventh_window, (float)26.0f, (float)35.0f);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, eighth_window, (float)35.0f, (float)45.0f);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, eighth_window, (u32)0x169);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, ninth_window, (float)35.0f, (float)12.0f);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, (float)20.0f, (float)90.0f);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, (u32)0x169);
            self->unk2ec6 = settings.unk3a;
            self->unk2ec4 = settings.unk38;
            self->unk2ec8 = settings.unk3c;
        }

        self->unk2ec0 = attack;
        break;
    case 0xD:
    case 0xB:
    case 9:
    case 7:
    case 5:
    case 3:
    case 1:
        Battle2B7510Object* turn = (Battle2B7510Object*)&D_3E0340[step >> 1];

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < turn->unk00))
        {
            battle_actor_turn_to_actor((BattleActor*)self, self->unkb88, turn->unk04);
            self->unk570++;
        }

        break;
    case 0xE:
    case 0xC:
    case 10:
    case 8:
    case 6:
    case 4:
    case 2:
        Battle2B2050Object2* move = &D_3E0340[(step - 1) >> 1];

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < move->unk08))
        {
            Battle2E1EB0Object2* running_attack = self->unk2ec0;

            if (running_attack != 0)
            {
                func_004CCBE0(&self->unk90, &heading);
                vu0_move_against_xyz(running_attack->unk60, self->unk60, &heading, move->unk0c);
                const FieldVec4A* direction = &self->unk90;
                running_attack->unk90 = *direction;
            }

            self->unk570++;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unkcd1 = 0;
            self->unk2ec0 = 0;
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
