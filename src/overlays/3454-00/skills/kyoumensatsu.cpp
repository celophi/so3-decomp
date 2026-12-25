#include "overlays/3454-00/skills/kyoumensatsu.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/nel.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;
struct IndexedRecordTableOwnertext_003C1A40;

struct Battle2CB4B0Object2;
struct Battle3C8150Object2;

extern u8 D_3E0490[];

float func_004CCBE0(void* object0, void* object1);

struct Battle2CB4B0Object9
{
    u8 unk00[0x8];
};

class Battle2CB4B0Object5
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
    u8 unk90[352];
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
    Battle2CB4B0Object9 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2CB4B0Object2* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
};

struct Battle2CB4B0Object6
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
    Battle2CB4B0Object5* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

struct Battle2CB4B0Object2
{
    u8 unk00[0x60];
    u8 unk60[48];
    FieldVec4A unk90;
    u8 unka0[0x2B0];
    float unk350;
    u8 unk354[0x40];
    float unk394;
};

/**
 * @brief Update Kyoumensatsu: create an attack with seven hit windows. Three times Nel turns to the target and the attack is moved to her new position.
 * @param self Nel.
 */
void update_kyoumensatsu_skill(Battle2CB4B0Object5* self)
{
    Battle2CB4B0Object6 settings;
    FieldVec4A facing;

    if (g_battle->status->phase >= 6)
    {
        self->unk2ec0 = 0;
    }

    u8 step = self->unk570;

    switch (step)
    {
    case 0:
        stop_nel_skill_effects((BattleNelActor*)self);
        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        self->unk570++;
        void* old_sequencer = (void*)self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        void* ability_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
        self->unkbb8 = (int)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)5));
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk00 = (s32)ability_data;
        settings.unk04 = 0;
        settings.unk0c = 1;
        settings.unk08 = 2;
        settings.unk10 = (s32)self->unk60;
        settings.unk18 = (s32)self->unk90;
        s32 model = self->unk50;
        settings.unk1c = model;
        settings.unk20 = 0xB;
        settings.unk24 = self;
        settings.unk28 = (s32)self->unkb88;
        settings.unk2c = 2;
        settings.unk30 = self->unkcdf;
        settings.unk34 = 15.0f;
        Battle2CB4B0Object2* attack = (Battle2CB4B0Object2*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->unk394 = from_sixteenths(self->func_slotC8());
            add_attack_window((Battle3C8390Object2*)attack, (s32)4, (float)33.0f, (float)41.0f);
            add_attack_window((Battle3C8390Object2*)attack, (s32)4, (float)50.0f, (float)58.0f);
            s32 third_window = add_attack_window((Battle3C8390Object2*)attack, (s32)4, (float)75.0f, (float)83.0f);
            s32 fourth_window = add_attack_window((Battle3C8390Object2*)attack, (s32)4, (float)94.0f, (float)106.0f);
            s32 fifth_window = add_attack_window((Battle3C8390Object2*)attack, (s32)8, (float)140.0f, (float)155.0f);
            s32 sixth_window = add_attack_window((Battle3C8390Object2*)attack, (s32)8, (float)160.0f, (float)162.0f);
            s32 seventh_window = add_attack_window((Battle3C8390Object2*)attack, (s32)8, (float)209.0f, (float)215.0f);
            set_all_attack_windows_resistance((Battle3C8150Object2*)attack, 0x20);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, third_window, 22.0f, 28.0f);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, third_window, 0xFF);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, fourth_window, 28.0f, 52.0f);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, fourth_window, 0xFF);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, fourth_window, 0x18D);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, fifth_window, 6.0f, 20.0f);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, fifth_window, 0xFF);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, fifth_window, 0x18E);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, sixth_window, 20.0f, 54.0f);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, sixth_window, 0xFF);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, sixth_window, 0x18E);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, seventh_window, 20.0f, 60.0f);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, seventh_window, 0xFF);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, seventh_window, 0x18D);
            self->unk2ec6 = settings.unk3a;
            self->unk2ec4 = settings.unk38;
            self->unk2ec8 = settings.unk3c;
        }

        self->unk2ec0 = attack;
        break;
    case 5:
    case 3:
    case 1:
        Battle2B2050Object2* turn_entry = (Battle2B2050Object2*)((s32)D_3E0490 + (step >> 1) * 0x10);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < turn_entry->unk00))
        {
            battle_actor_turn_to_actor((BattleActor*)self, self->unkb88, turn_entry->unk04);
            self->unk570++;
        }

        break;
    case 6:
    case 4:
    case 2:
        s32 strike = (step - 1) >> 1;
        Battle2B2050Object2* move_entry = &((Battle2B2050Object2*)D_3E0490)[strike];

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < move_entry->unk08))
        {
            Battle2CB4B0Object2* current_attack = self->unk2ec0;

            if (current_attack != 0)
            {
                func_004CCBE0(self->unk90, &facing);
                vu0_move_against_xyz(current_attack->unk60, self->unk60, &facing, move_entry->unk0c);
                const FieldVec4A* direction = (const FieldVec4A*)self->unk90;
                current_attack->unk90 = *direction;

                if (strike == 1)
                {
                    current_attack->unk350 = 5.0f;
                }
                else if (strike == 2)
                {
                    current_attack->unk350 = 15.0f;
                }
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
            void* last_sequencer = (void*)self->unkbb8;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 3);
                self->unkbb8 = 0;
            }
        }

        break;
    }
}
