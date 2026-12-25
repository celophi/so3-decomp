#include "overlays/3454-00/skills/star_fall.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/skills/roger.h"
#include "overlays/3454-00/skills/tri_funnel.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle2BF720Object2;
class BattleEffect;
struct BattleIndexedData;

struct BattlePartSet;
class BattlePlayerActor;
struct IndexedRecordTableOwnertext_003C1A40;

class Battle3ACD10Object2;
struct Battle3C80E0Object2;

extern u8 D_3E0A68[];
extern u8 D_3E0A70[];

/**
 * @brief Stop what is left of Star Fall: release its two moving sounds and fade the effect out.
 * @param self Roger.
 */
void stop_roger_skill_effects(BattleRogerActor* self)
{
    void* first_sequencer = (void*)self->first_sound_sequencer;

    if (first_sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, first_sequencer, 3);
        self->first_sound_sequencer = 0;
    }

    void* second_sequencer = (void*)self->second_sound_sequencer;

    if (second_sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, second_sequencer, 3);
        self->second_sound_sequencer = 0;
    }

    Battle2BF720Object2* effect = self->star_fall_effect;

    if (effect != 0)
    {
        bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->star_fall_effect_pool, self->star_fall_effect_slot,
                                                 self->star_fall_effect_serial);

        if (is_loaded != 0)
        {
            effect->unk3a9 = 1;
            effect->unk360 = 0x3D124925;
        }

        self->star_fall_effect = 0;
        self->star_fall_effect_pool = -1;
        self->star_fall_effect_slot = -1;
        self->star_fall_effect_serial = -1;
    }
}

struct Battle2CA9D0Object8
{
    u8 unk00[0x8];
};

class Battle2CA9D0Object4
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

    u8 unk04[0x1EC];
    u8 unk1f0[896];
    u8 unk570;
    u8 unk571[0x617];
    s32 unkb88;
    u8 unkb8c[0x2C];
    s32 unkbb8;
    u8 unkbbc[0x115];
    s8 unkcd1;
    u8 unkcd2[0x8];
    s8 unkcda;
    u8 unkcdb[0x4];
    u8 unkcdf;
    u8 unkce0[0xC4];
    Battle2CA9D0Object8 unkda4[1065];
    u8 unk2eec[0x4];
    s32 unk2ef0;
    s32 unk2ef4;
    Battle2BF720Object9 unk2ef8[13];
    BattleEffect* unk2f94;
    s16 unk2f98;
    s16 unk2f9a;
    s32 unk2f9c;
};

struct Battle2CA9D0Object5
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
    Battle2CA9D0Object4* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

/**
 * @brief Update Star Fall: at frame 60 create the attack at the target with its ten hit windows, and let two sounds follow nodes of it.
 * @param self Roger.
 */
void update_star_fall_skill(Battle2CA9D0Object4* self)
{
    Battle2CA9D0Object5 settings;

    if (g_battle->status->phase >= 6)
    {
        void* first_sequencer = (void*)self->unk2ef0;

        if (first_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, first_sequencer, 3);
            self->unk2ef0 = 0;
        }

        void* second_sequencer = (void*)self->unk2ef4;

        if (second_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, second_sequencer, 3);
            self->unk2ef4 = 0;
        }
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

        for (s32 i = 0; i < 10; i++)
        {
            Battle2BF720Object2* old_effect = self->unk2ef8[i].unk00;

            if (old_effect != 0)
            {
                bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)(g_battle->app->effects), (s32)self->unk2ef8[i].unk06,
                                                         (s32)self->unk2ef8[i].unk04, self->unk2ef8[i].unk08);

                if (is_loaded)
                {
                    old_effect->unk3a9 = 1;
                    old_effect->unk360 = 0x3D124925;
                }

                self->unk2ef8[i].unk00 = 0;
                self->unk2ef8[i].unk06 = -1;
                self->unk2ef8[i].unk04 = -1;
                self->unk2ef8[i].unk08 = -1;
            }
        }

        end_tri_funnel((BattleRogerActor*)self);
        stop_roger_skill_effects((BattleRogerActor*)self);
        self->unkcd1 = 1;
        self->unkcda = 1;
        self->func_slot20(find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf) * 8 + 0xB8, 0.0f, 0, 0);
        self->unk570++;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 60.0f))
        {
            self->unk570++;
            void* current_sequencer = (void*)self->unkbb8;

            if (current_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, current_sequencer, 3);
                self->unkbb8 = 0;
            }

            void* ability_data = &self->unkda4[find_ability_slot((BattlePlayerActor*)self, (s32)self->unkcdf)];
            self->unkbb8 = (int)battle_start_sequencer(self, (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)5));
            settings.unk20 = 0;
            settings.unk1c = 0;
            settings.unk14 = 0;
            settings.unk18 = 0;
            settings.unk00 = (s32)ability_data;
            settings.unk04 = 0;
            settings.unk08 = 2;
            settings.unk0c = 1;
            settings.unk10 = self->unkb88 + 0x60;
            settings.unk20 = 8;
            settings.unk24 = self;
            settings.unk28 = self->unkb88;
            settings.unk2c = 2;
            settings.unk30 = self->unkcdf;
            settings.unk34 = 20.0f;
            BattleEffect* attack = (BattleEffect*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

            if (attack != 0)
            {
                attack->power_rate = from_sixteenths(self->func_slotC8());
                add_attack_window((Battle3C8390Object2*)attack, 4, 86.0f, 200.0f);
                add_attack_window((Battle3C8390Object2*)attack, 0x10, 114.0f, 238.0f);
                s32 third_window = add_attack_window((Battle3C8390Object2*)attack, 0x20, 213.0f, 220.0f);
                s32 fourth_window = add_attack_window((Battle3C8390Object2*)attack, 0x20, 221.0f, 256.0f);
                add_attack_window((Battle3C8390Object2*)attack, 8, 225.0f, 250.0f);
                s32 sixth_window = add_attack_window((Battle3C8390Object2*)attack, 0x20, 265.0f, 270.0f);
                s32 seventh_window = add_attack_window((Battle3C8390Object2*)attack, 0x20, 271.0f, 307.0f);
                s32 eighth_window = add_attack_window((Battle3C8390Object2*)attack, 0x40, 326.0f, 330.0f);
                s32 ninth_window = add_attack_window((Battle3C8390Object2*)attack, 0x40, 336.0f, 420.0f);
                s32 last_window = add_attack_window((Battle3C8390Object2*)attack, 0x40, 430.0f, 442.0f);
                set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, third_window, 10.0f, 30.0f);
                set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, sixth_window, 10.0f, 30.0f);
                set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, eighth_window, 10.0f, 40.0f);
                set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, 10.0f, 60.0f);
                set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, third_window, 0xFF);
                set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, fourth_window, 0xFF);
                set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, sixth_window, 0xFF);
                set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, seventh_window, 0xFF);
                set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, eighth_window, 0xFF);
                set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, ninth_window, 0xFF);
                set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, last_window, 0xFF);
                set_attack_window_power_rate((Battle3C80E0Object2*)attack, third_window, 0.7f);
                set_attack_window_power_rate((Battle3C80E0Object2*)attack, fourth_window, 0.7f);
                set_attack_window_power_rate((Battle3C80E0Object2*)attack, sixth_window, 0.7f);
                set_attack_window_power_rate((Battle3C80E0Object2*)attack, seventh_window, 0.7f);
                set_attack_window_power_rate((Battle3C80E0Object2*)attack, eighth_window, 0.7f);
                set_attack_window_power_rate((Battle3C80E0Object2*)attack, ninth_window, 0.7f);
                set_attack_window_power_rate((Battle3C80E0Object2*)attack, last_window, 0.7f);
                self->unk2f9a = settings.unk3a;
                self->unk2f98 = settings.unk38;
                self->unk2f9c = settings.unk3c;
                self->unk2ef0 = (s32)start_transform_sequencer((Battle3ACD10Object2*)(void*)func_00473940(attack->model, (const char*)D_3E0A68),
                                                               (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)6), 0);
                self->unk2ef4 = (s32)start_transform_sequencer((Battle3ACD10Object2*)(void*)func_00473940(attack->model, (const char*)D_3E0A70),
                                                               (void*)battle_get_indexed_entry((BattleIndexedData*)ability_data, (s32)7), 0);
            }

            self->unk2f94 = attack;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            void* last_sequencer = (void*)self->unkbb8;

            if (last_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, last_sequencer, 0);
                self->unkbb8 = 0;
            }

            void* finished_first_sequencer = (void*)self->unk2ef0;

            if (finished_first_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_first_sequencer, 0);
                self->unk2ef0 = 0;
            }

            void* finished_second_sequencer = (void*)self->unk2ef4;

            if (finished_second_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, finished_second_sequencer, 0);
                self->unk2ef4 = 0;
            }
        }

        break;
    }
}
