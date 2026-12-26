#include "overlays/3454-00/skills/mirage_current_knuckle.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2ECF30Object5
{
    u8 unk00[0x8];
};

class Battle2ECF30Object3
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
    u8 unkcd2[0xD];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2ECF30Object5 unkda4[1059];
    u8 unk2ebc[0x4];
    BattleEffect* unk2ec0;
    s16 unk2ec4;
    s16 unk2ec6;
    s32 unk2ec8;
};

struct Battle2ECF30Object4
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
    Battle2ECF30Object3* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

/**
 * @brief Run Mirage's Current Knuckle: three punches, turning to the target before the second and the third.
 * @param self Actor to work on.
 */
void update_mirage_current_knuckle(Battle2ECF30Object3* self)
{
    Battle2ECF30Object4 settings;
    FieldVec4A first_position;
    FieldVec4A first_direction;
    FieldVec4A second_position;
    FieldVec4A second_direction;

    switch (self->unk570)
    {
    case 0:
        self->unkcd1 = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        self->unk570++;
        self->unk2ec0 = 0;
        void* old_sequencer = (void*)self->unkbb8;

        if (old_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
            self->unkbb8 = 0;
        }

        self->unkbb8 = (int)battle_start_sequencer(
            self, (void*)battle_get_indexed_entry((BattleIndexedData*)(void*)(&self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)]),
                                                  (s32)5));
        break;
    case 1:
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        s32 skill_data = (s32)&self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
        settings.unk04 = 0;
        settings.unk08 = 1;
        settings.unk0c = 2;
        settings.unk00 = skill_data;
        settings.unk10 = (s32)self->unk60;
        settings.unk18 = (s32)&self->unk90;
        s32 owner_model = self->unk50;
        settings.unk1c = owner_model;
        settings.unk20 = 7;
        settings.unk24 = self;
        settings.unk28 = (s32)self->unkb88;
        settings.unk2c = 2;
        settings.unk30 = self->unkcdf;
        settings.unk34 = 15.0f;
        BattleEffect* attack = (BattleEffect*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->power_rate = from_sixteenths(self->func_slotC8());
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)func_00473390(attack->model, D_3E0CE0);
            s32 first_window = add_attack_window((Battle3C8390Object2*)attack, 4, 19.0f, 30.0f);
            s32 second_window = add_attack_window((Battle3C8390Object2*)attack, 4, 44.0f, 52.0f);
            s32 last_window = add_attack_window((Battle3C8390Object2*)attack, 4, 77.0f, 85.0f);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, first_window, (u32)0x20);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, second_window, (u32)0x20);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, (float)60.0f, (float)25.0f);
            set_attack_window_knockback_resistance((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, (u32)0x20);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, (u32)0xFF);
            self->unk2ec6 = settings.unk3a;
            self->unk2ec4 = settings.unk38;
            self->unk2ec8 = settings.unk3c;
        }

        self->unk2ec0 = attack;
        self->unk570++;
        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 33.0f))
        {
            battle_actor_turn_to_actor((BattleActor*)self, self->unkb88, (float)0.050000004f);
            self->unk570++;
        }

        break;
    case 3:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 36.0f))
        {
            self->unk570++;
            BattleEffect* running_attack = self->unk2ec0;

            if (running_attack != 0)
            {
                bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

                if (is_loaded)
                {
                    func_004CCBE0(&self->unk90, &first_direction);
                    vu0_move_against_xyz(&first_position, self->unk60, &first_direction, 229.761f);
                    const FieldVec4A* direction = &self->unk90;
                    running_attack->position = first_position;
                    running_attack->rotation = *direction;
                    return;
                }

                self->unk2ec0 = 0;
                return;
            }
        }

        break;
    case 4:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 68.0f))
        {
            battle_actor_turn_to_actor((BattleActor*)self, self->unkb88, (float)0.083333336f);
            self->unk570++;
            return;
        }

        break;
    case 5:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 73.0f))
        {
            self->unk570++;
            BattleEffect* turned_attack = self->unk2ec0;

            if (turned_attack != 0)
            {
                bool is_still_loaded =
                    battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->unk2ec6, (s32)self->unk2ec4, self->unk2ec8);

                if (is_still_loaded)
                {
                    func_004CCBE0(&self->unk90, &second_direction);
                    vu0_move_against_xyz(&second_position, self->unk60, &second_direction, 295.834f);
                    const FieldVec4A* direction2 = &self->unk90;
                    turned_attack->position = second_position;

                    turned_attack->rotation = *direction2;
                    return;
                }

                self->unk2ec0 = 0;
                return;
            }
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
