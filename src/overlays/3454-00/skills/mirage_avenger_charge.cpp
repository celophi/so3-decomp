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

struct Battle2EC680Object7
{
    u8 unk00[0x8];
};

class Battle2EC680Object5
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
    u8 unk1f0[816];
    float unk520;
    u8 unk524[0x4C];
    u8 unk570;
    u8 unk571;
    u8 unk572;
    u8 unk573[0x615];
    void* unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2EC680Object7 unkda4[1059];
    u8 unk2ebc[0x4];
    Battle2EC680Object2* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
};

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
    Battle2EC680Object5* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
    u8 unk40[0x8];
};

struct Battle2EC680Object2
{
    u8 unk00[0x50];
    void* unk50;
    u8 unk54[0xC];
    u8 unk60[48];
    FieldVec4A unk90;
    u8 unka0[0x29C];
    s32 unk33c;
    u8 unk340[0x20];
    s32 unk360;
    u8 unk364[0x30];
    float unk394;
    u8 unk398[0x11];
    s8 unk3a9;
    s8 unk3aa;
    u8 unk3ab[0x24C];
    u8 unk5f7;
};

/**
 * @brief Run Mirage's Avenger Charge: ten hit windows, turning to the target between them. She ends it early if the attack misses.
 * @param self Actor to work on.
 */
void update_mirage_avenger_charge(Battle2EC680Object5* self)
{
    s32 marker;
    s32 end_marker;
    Battle2EC680Object6 settings;
    FieldVec4A heading;
    FieldVec4A velocity;

    switch (self->unk570)
    {
    case 0:
        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        set_motion_hold((BattlePartSet*)self->unk1f0, (u8)1);
        self->unk570++;
        void* sequencer = (void*)self->unkbb8;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            self->unkbb8 = 0;
        }

        void* skill_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
        self->unkbb8 = (s32)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)skill_data, (s32)5));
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
        settings.unk20 = 9;
        settings.unk24 = self;
        settings.unk28 = (s32)self->unkb88;
        settings.unk2c = 2;
        settings.unk30 = self->unkcdf;
        settings.unk34 = 12.0f;
        Battle2EC680Object2* attack = (Battle2EC680Object2*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->unk394 = from_sixteenths(self->func_slotC8());
            attack->unk3aa = 1;
            attack->unk33c = func_00473390(attack->unk50, D_3E0F98);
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
            self->unk2ec6 = settings.unk3a;
            self->unk2ec4 = settings.unk38;
            self->unk2ec8 = settings.unk3c;
        }

        self->unk2ec0 = attack;
        break;
    case 1:
    case 3:
    case 5:
    case 7:
    case 9:
    case 0xB:
    case 0xD:
        u8 step = self->unk570;
        bool goes_on = 1;

        if (step == 0xB)
        {
            Battle2EC680Object2* reset_attack = self->unk2ec0;

            if (reset_attack != 0)
            {
                reset_attack->unk5f7 = 0;
            }
        }
        else if (step == 0xD && get_motion_marker((BattlePartSet*)self->unk1f0, (float*)&marker))
        {
            resume_motion((BattlePartSet*)self->unk1f0);
            Battle2EC680Object2* checked_attack = self->unk2ec0;

            if (checked_attack == 0 || checked_attack->unk5f7 == 0 || battle_actor_is_down((BattleActor*)self->unkb88) ||
                is_out_of_battle((const BattleObjectB84*)self->unkb88))
            {
                goes_on = 0;
                self->unk570 = 100;
                self->unk571 = 1;
                self->unk572 = 0;
                set_motion_hold((BattlePartSet*)self->unk1f0, (u8)0);
                skip_motion_movement((BattlePartSet*)self->unk1f0);
                battle_set_part_frame((BattlePartSet*)self->unk1f0, (float)333.0f);

                if (checked_attack != 0)
                {
                    bool is_loaded =
                        battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

                    if (is_loaded)
                    {
                        checked_attack->unk3a9 = 1;
                        checked_attack->unk360 = 0x3DCCCCCD;
                        self->unk2ec0 = 0;
                    }
                }
            }
            else
            {
                void* combo_sequencer = (void*)self->unkbb8;

                if (combo_sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, combo_sequencer, 120);
                    self->unkbb8 = 0;
                }

                self->unkbb8 = (s32)battle_start_sequencer(
                    self, (void*)battle_get_indexed_entry((BattleIndexedData*)(&self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)]),
                                                          (s32)6));
            }
        }

        if (goes_on)
        {
            Battle2B7510Object* turn = (Battle2B7510Object*)((s32)D_3E0180 + (self->unk570 >> 1) * 0x10);

            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < turn->unk00))
            {
                battle_actor_turn_to_actor((BattleActor*)self, (BattleActor*)self->unkb88, turn->unk04);
                self->unk570++;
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
        Battle2B17D0Object5* move = (Battle2B17D0Object5*)((s32)D_3E0180 + ((self->unk570 - 1) >> 1) * 0x10);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < move->unk08))
        {
            Battle2EC680Object2* moved_attack = self->unk2ec0;

            if (moved_attack != 0)
            {
                func_004CCBE0(&self->unk90, &heading);
                vu0_move_against_xyz(moved_attack->unk60, self->unk60, &heading, move->unk0c);
                const FieldVec4A* direction = &self->unk90;
                moved_attack->unk90 = *direction;
            }

            self->unk570++;
            return;
        }

        break;
    case 100:
        switch (self->unk572)
        {
        case 0:
            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 337.0f))
            {
                func_004CCBE0(&self->unk90, &velocity);
                velocity.x *= 24.0f;
                velocity.z *= 24.0f;
                knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&velocity, (s32)0, (s32)1);
                self->unk572++;
                return;
            }

            break;
        case 1:
            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 340.0f))
            {
                self->unk572++;
                return;
            }

            break;
        default:
            func_003BCBE0((Battle3BCBE0Object2*)(g_battle->app->dust_bursts), (Battle3BCBE0Object3*)self->unk60, 2, self->unk520);

            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 355.0f))
            {
                self->unk570++;
                return;
            }

            break;
        }

        break;
    default:
        bool has_ended = 0;

        if (self->unk571 == 0)
        {
            if (get_motion_marker((BattlePartSet*)self->unk1f0, (float*)&end_marker))
            {
                has_ended = 1;
            }
        }
        else if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            has_ended = 1;
        }

        if (has_ended)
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
