#include "overlays/3454-00/enemies/enemy_roger.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/cannon_shield_object.h"
#include "overlays/3454-00/skills/stream_attack_object.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleEffect;
struct BattleIndexedData;

class BattleEnemyActor;
class BattleEnemyRogerActor;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;
struct Obj27E060;

struct Battle2A1390Object4;
struct Battle2C74B0Object3;
struct Battle2C7520Object;
struct Battle2C7F70Object;
class Battle2FD460Object;
class Battle2FDB80Object;
struct Battle2FDB80Object5;
struct Battle2FE010Object14;
class Battle2FE010Object2;
class Battle3ACD10Object2;
struct Battle3ADD30Object;

extern u8 D_3E38D8[];
extern u8 D_3E38E8[];
extern u8 D_3E38F8[];
extern u8 D_3E3900[];

void* func_002C7F70(Battle2C7F70Object* self);

float func_004CCBE0(void* object0, void* object1);

s32 func_00473940(void* object0, const char* name);

/** @brief Find the joints and the two axes in the new model. */
void BattleEnemyRogerActor::on_model_created()
{
    find_model_joints((Battle2A1390Object4*)this);
    axe_nodes[0] = (void*)func_00473940(model, (const char*)D_3E38D8);
    axe_nodes[1] = (void*)func_00473940(model, (const char*)D_3E38E8);
}

/**
 * @brief Remember that an attack did damage, and whether it was the target that was hit.
 * @param hit_actor Actor that was hit.
 */
void BattleEnemyRogerActor::record_damage_dealt(void* hit_actor, s32, s32, s32, s32, u8)
{
    has_hit = 1;

    if ((u32)hit_actor == (u32)target)
    {
        has_hit_target = 1;
    }
}

/**
 * @brief Stop Star Fall: release the sequences of the falling things and let the attack fade.
 * @param self Enemy that acts.
 */
void stop_enemy_roger_star_fall(BattleEnemyRogerActor* self)
{
    void* moai_sequencer = (void*)self->moai_sequencer;

    if (moai_sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, moai_sequencer, 3);
        self->moai_sequencer = 0;
    }

    void* ufo_sequencer = (void*)self->ufo_sequencer;

    if (ufo_sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, ufo_sequencer, 3);
        self->ufo_sequencer = 0;
    }

    self->star_fall_attack.release(0.035714287f);
}

/**
 * @brief Stop Shield Cannon: release the sequence and end the cannon effect.
 * @param self Enemy that acts.
 */
void stop_enemy_roger_shield_cannon(BattleEnemyRogerActor* self)
{
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        void* skill_effect = self->skill_effect.object;

        if (skill_effect != 0)
        {
            bool is_loaded = self->skill_effect.is_registered();

            if (is_loaded != 0)
            {
                cancel_cannon_shield((Battle2C74B0Object3*)skill_effect);
            }

            self->skill_effect.clear();
        }
    }
    else
    {
        self->skill_effect.object = 0;
    }
}

/**
 * @brief Stop Raging Helmet: release the sequence and let the effect fade.
 * @param self Enemy that acts.
 */
void stop_enemy_roger_raging_helmet(BattleEnemyRogerActor* self)
{
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        self->skill_effect.release(0.035714287f);
    }
    else
    {
        self->skill_effect.object = 0;
    }
}

class Battle2FD460Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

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

    virtual void func_slot84(s32 value0);

    virtual void func_slot88();

    virtual void func_slot8C();

    u8 unk04[0x56C];
    FieldVec4A unk570;
};

/**
 * @brief Stop Fiery Fury: show the axes again, release the sequence and let the effect fade.
 * @param self Enemy that acts.
 */
void stop_enemy_roger_fiery_fury(BattleEnemyRogerActor* self)
{
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    for (s32 i = 0; i < 2; i++)
    {
        Battle2FD460Object* axe_node = (Battle2FD460Object*)self->axe_nodes[i];

        if (axe_node != 0)
        {
            axe_node->func_slot84(0);
            FieldVec4A step = axe_node->unk570;
            step.w = 128.0f;
            axe_node->unk570 = step;
            axe_node->func_slot8C();
        }
    }

    if (g_battle->status->phase <= 5)
    {
        self->skill_effect.release(0.035714287f);
    }
    else
    {
        self->skill_effect.object = 0;
    }
}

struct Battle2FD5A0Object4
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
    BattleEnemyRogerActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

s32 func_00473940(void* object0, const char* name);

/**
 * @brief Run Star Fall: create the attack over the target and start the sequences of the stone head and the flying
 *        saucer in it.
 */
void BattleEnemyRogerActor::update_skill_4()
{
    Battle2FD5A0Object4 settings;
    s32 slot;

    if (g_battle->status->phase >= 6)
    {
        void* moai_sequencer = (void*)this->moai_sequencer;

        if (moai_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, moai_sequencer, 3);
            this->moai_sequencer = 0;
        }

        void* ufo_sequencer = (void*)this->ufo_sequencer;

        if (ufo_sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, ufo_sequencer, 3);
            this->ufo_sequencer = 0;
        }
    }

    switch (action_step)
    {
    case 0:
        stop_enemy_roger_star_fall(this);
        action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 60.0f))
        {
            action_step++;

            if (brief_invincibility_timer < 230.0f)
            {
                brief_invincibility_timer = 230.0f;
                unk546_bits.overrides_silent_hit = 0;
            }

            void* records = &effect_records;
            this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x34));
            settings.unk20 = 0;
            settings.unk1c = 0;
            settings.unk14 = 0;
            settings.unk18 = 0;
            settings.unk04 = 0x2D;
            settings.unk08 = 0x2F;
            settings.unk0c = 0x2E;
            settings.unk00 = (s32)records;
            settings.unk10 = (s32)this->target + 0x60;
            settings.unk20 = 8;
            settings.unk24 = this;
            settings.unk28 = (s32)this->target;
            settings.unk2c = 1;
            settings.unk30 = action;
            settings.unk34 = 20.0f;
            BattleEffect* attack = (BattleEffect*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

            if (attack != 0)
            {
                add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)86.0f, (float)200.0f);
                add_attack_window((Battle3C8390Object2*)attack, (s8)0x10, (float)114.0f, (float)238.0f);
                s32 window = add_attack_window((Battle3C8390Object2*)attack, (s8)0x20, (float)213.0f, (float)220.0f);
                s32 window2 = add_attack_window((Battle3C8390Object2*)attack, (s8)0x20, (float)221.0f, (float)256.0f);
                add_attack_window((Battle3C8390Object2*)attack, (s8)8, (float)225.0f, (float)250.0f);
                s32 window3 = add_attack_window((Battle3C8390Object2*)attack, (s8)0x20, (float)265.0f, (float)270.0f);
                s32 window4 = add_attack_window((Battle3C8390Object2*)attack, (s8)0x20, (float)271.0f, (float)307.0f);
                s32 window5 = add_attack_window((Battle3C8390Object2*)attack, (s8)0x40, (float)326.0f, (float)330.0f);
                s32 window6 = add_attack_window((Battle3C8390Object2*)attack, (s8)0x40, (float)336.0f, (float)420.0f);
                slot = window6;
                s32 window7 = add_attack_window((Battle3C8390Object2*)attack, (s8)0x40, (float)430.0f, (float)442.0f);
                set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window, 10.0f, 30.0f);
                set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window3, 10.0f, 30.0f);
                set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window5, 10.0f, 40.0f);
                set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window7, 10.0f, 60.0f);
                set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, window, 0xFF);
                set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, window2, 0xFF);
                set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, window3, 0xFF);
                set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, window4, 0xFF);
                set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, window5, 0xFF);
                set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, slot, 0xFF);
                set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, window7, 0xFF);
                set_attack_window_power_rate((Battle3C80E0Object2*)attack, window, (float)0.7f);
                set_attack_window_power_rate((Battle3C80E0Object2*)attack, window2, (float)0.7f);
                set_attack_window_power_rate((Battle3C80E0Object2*)attack, window3, (float)0.7f);
                set_attack_window_power_rate((Battle3C80E0Object2*)attack, window4, (float)0.7f);
                set_attack_window_power_rate((Battle3C80E0Object2*)attack, window5, (float)0.7f);
                set_attack_window_power_rate((Battle3C80E0Object2*)attack, slot, (float)0.7f);
                set_attack_window_power_rate((Battle3C80E0Object2*)attack, window7, (float)0.7f);
                star_fall_attack.pool = settings.unk3a;
                star_fall_attack.slot = settings.unk38;
                star_fall_attack.serial = settings.unk3c;
                this->moai_sequencer = (s32)start_transform_sequencer((Battle3ACD10Object2*)((void*)func_00473940(attack->model, (const char*)D_3E38F8)),
                                                                      (void*)battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x35), 0);
                this->ufo_sequencer = (s32)start_transform_sequencer((Battle3ACD10Object2*)((void*)func_00473940(attack->model, (const char*)D_3E3900)),
                                                                     (void*)battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x36), 0);
            }

            star_fall_attack.object = attack;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* sequencer = this->sequencer;

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 0);
                this->sequencer = 0;
            }

            void* moai_sequencer2 = (void*)this->moai_sequencer;

            if (moai_sequencer2 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, moai_sequencer2, 0);
                this->moai_sequencer = 0;
            }

            void* ufo_sequencer2 = (void*)this->ufo_sequencer;

            if (ufo_sequencer2 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, ufo_sequencer2, 0);
                this->ufo_sequencer = 0;
            }
        }

        break;
    }
}

class Battle2FDB80Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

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

    virtual u8 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    u8 unk04[0x4C];
    Battle2FDB80Object5* unk50;
    u8 unk54[0x23C];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x9C];
    s32 unk334;
    BattleEnemyRogerActor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0xF8];
    s8 unk458;
    u8 unk459[0x7];
    BattleEnemyRogerActor* unk460;
    s32 unk464;
    s32 unk468;
    s32 unk46c;
    s32 unk470;
    s32 unk474;
    s32 unk478;
    s32 unk47c;
    s32 unk480;
    s32 unk484;
    s32 unk488;
};

class Battle2FDB80Object2
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();
};

struct Battle2FDB80Object5
{
    u8 unk00[0x7C];
    s32 unk7c;
};

s32 func_00100AC0(u32 value0, s32 value1);

/** @brief Run Shield Cannon: create the cannon effect with all its files and wait for the motion to end. */
void BattleEnemyRogerActor::update_skill_3()
{

    switch (action_step)
    {
    case 0:
        stop_enemy_roger_star_fall(this);
        void* records = &effect_records;
        action_step++;
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x33));
        Battle2FDB80Object* effect = (Battle2FDB80Object*)func_00100AC0(0x4C0, 0);

        if (effect != 0)
        {
            effect = (Battle2FDB80Object*)(s32)func_002C7F70((Battle2C7F70Object*)effect);
        }

        if (effect != 0)
        {
            effect->unk334 = (s32)this->target;
            effect->unk338 = this;
            ((Battle2FDB80Object2*)&effect->unk290)->func_slot2C();
            s32 index = action;
            bool has_failed = 1;
            effect->unk358 = 1;
            effect->unk35c = index;
            effect->unk458 = 0;
            effect->unk50->unk7c = (s32)model;
            effect->unk460 = this;
            s32 entry = battle_get_indexed_entry((BattleIndexedData*)records, 0x24);

            if (effect->func_slot54(entry, battle_get_indexed_entry((BattleIndexedData*)records, 0x25), 0, 0) & 0xFF)
            {
                entry = (s32)g_battle->app->effects;
                s32 slot = battle_add_effect((Battle243E90Object3*)((void*)entry), effect, 1, 4);

                if (slot >= 0)
                {
                    set_cannon_shield_level((Battle2C7520Object*)effect, 10);
                    s32 entry2 = battle_get_indexed_entry((BattleIndexedData*)records, 40);
                    s32 entry_size = battle_get_indexed_entry((BattleIndexedData*)records, 0x29) - entry2;
                    s32 entry3 = battle_get_indexed_entry((BattleIndexedData*)records, 0x26);
                    s32 entry4 = battle_get_indexed_entry((BattleIndexedData*)records, 0x27);
                    s32 entry5 = battle_get_indexed_entry((BattleIndexedData*)records, 40);
                    s32 entry6 = battle_get_indexed_entry((BattleIndexedData*)records, 0x20);
                    s32 entry7 = battle_get_indexed_entry((BattleIndexedData*)records, 0x29);
                    s32 entry8 = battle_get_indexed_entry((BattleIndexedData*)records, 0x2A);
                    s32 entry9 = battle_get_indexed_entry((BattleIndexedData*)records, 0x2C);
                    s32 entry10 = battle_get_indexed_entry((BattleIndexedData*)records, 0x2B);
                    s32 entry11 = battle_get_indexed_entry((BattleIndexedData*)records, 0x2C);
                    effect->unk464 = entry3;
                    effect->unk468 = entry4;
                    effect->unk46c = entry5;
                    effect->unk470 = entry_size;
                    effect->unk474 = entry6;
                    effect->unk478 = entry7;
                    effect->unk47c = entry8;
                    effect->unk480 = entry9;
                    effect->unk484 = entry10;
                    effect->unk488 = entry11 - entry10;
                    effect->unk290 = 4;
                    effect->unk294 = slot;
                    allocate_sound_slots((Battle3B5AC0Object2*)&effect->unk290, 9);
                    skill_effect.pool = 4;
                    has_failed = 0;
                    skill_effect.slot = slot;
                    skill_effect.serial = battle_get_effect_serial((Battle243E00Object2*)((void*)entry), 4, slot);
                }
            }

            if (has_failed)
            {
                effect->func_slot10();
                effect = 0;
                func_00121FE0(0);
            }
        }

        skill_effect.object = (BattleEffect*)effect;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* sequencer = this->sequencer;

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}

struct Battle2FDEA0Object2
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
    BattleEnemyRogerActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

/** @brief Run Raging Helmet: create the attack at once and let it hit during its part of the motion. */
void BattleEnemyRogerActor::update_skill_2()
{
    Battle2FDEA0Object2 settings;

    switch (action_step)
    {
    case 0:
        stop_enemy_roger_star_fall(this);
        BattleIndexedData* records = &effect_records;
        action_step++;
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(records, 50));
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk00 = (s32)records;
        settings.unk04 = 0x21;
        settings.unk08 = 0x23;
        settings.unk0c = 0x22;
        settings.unk10 = (s32)&position;
        settings.unk18 = (s32)&rotation;
        settings.unk1c = (s32)model;
        settings.unk24 = this;
        settings.unk28 = (s32)target;
        settings.unk2c = 1;
        settings.unk30 = action;
        settings.unk34 = 12.0f;
        void* attack = (void*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            add_attack_window((Battle3C8390Object2*)attack, 4, 120.0f, 180.0f);
            skill_effect.pool = settings.unk3a;
            skill_effect.slot = settings.unk38;
            skill_effect.serial = settings.unk3c;
        }

        skill_effect.object = (BattleEffect*)attack;
        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
        {
            skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* sequencer = this->sequencer;

            if (sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}

class Battle2FE010Object2
{
public:
    virtual void func_slot08(s32 value0);

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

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

    virtual u8 func_slot54(s32 value0, s32 value1, s32 value2, s32 value3);

    u8 unk04[0x4C];
    Battle2FE010Object14* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[160];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    s32 unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x88];
    BattleActor* unk334;
    BattleEnemyRogerActor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    s32 unk360;
    u8 unk364[0x3B];
    s8 unk39f;
    u8 unk3a0[0x1];
    s8 unk3a1;
    u8 unk3a2[0x3];
    s8 unk3a5;
    s8 unk3a6;
    s8 unk3a7;
    u8 unk3a8[0x1];
    s8 unk3a9;
    u8 unk3aa[0xAE];
    s8 unk458;
    u8 unk459[0x7];
    s32 unk460;
    s32 unk464;
    s32 unk468;
    s32 unk46c;
    s32 unk470;
};

class Battle2FE010Object3
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();
};

struct Battle2FE010Object14
{
    u8 unk00[0x7C];
    s32 unk7c;
};

struct Battle2FE010Object11
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    BattleEnemyRogerActor* unk20;
    BattleEnemyRogerActor* unk24;
    u8 unk28[0x8];
    s8 unk30;
    u8 unk31[0xF];
};

struct Battle2FE010Object10
{
    u8 unk00[0x10];
};

s32 func_00100AC0(u32 value0, s32 value1);

void turn_direction_toward(void* self, void* object, Battle3ADD30Object* object2, float amount, s32 value);

float func_004CE4C0(void* object0, const void* object1);

void battle_set_part_frame(BattlePartSet* object, float value);

/**
 * @brief Run Fiery Fury: fade the axes out, run at the target in random curves inside the fire, then fade the axes in
 *        again.
 */
void BattleEnemyRogerActor::update_skill_1()
{
    s32 marker;
    FieldVec4A position3;
    FieldVec4A rotation;
    Battle2FE010Object10 direction;
    FieldVec4A random_direction;
    FieldVec4A axis;
    FieldVec4A angles;
    FieldVec4A velocity;
    FieldVec4A direction2;
    FieldVec4A angles2;
    FieldVec4A velocity2;
    FieldVec4A position2;
    FieldVec4A last_rush_position;
    FieldVec4A position4;
    FieldVec4A velocity3;
    FieldVec4A center;
    Battle2FE010Object11 settings;
    FieldVec4A step;
    FieldVec4A step2;

    if (g_battle->status->phase >= 6)
    {
        u8 step3 = action_step;

        if (step3 >= 6 && step3 <= 7)
        {
            axe_fade_time = 0.0f;
            action_step = 8;
        }
        else
        {
            action_step = 9;
        }
    }

    u8 step4 = action_step;

    switch (step4)
    {
    case 0:
        stop_enemy_roger_star_fall(this);
        void* records = &effect_records;
        action_step++;
        unk3012 = 0;
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x30));
        Battle2FE010Object2* effect = (Battle2FE010Object2*)new (0) BattleStreamAttackEffect;
        Battle2FE010Object2* effect2 = effect;

        if (effect2 != 0)
        {
            effect2->unk334 = this->target;
            effect2->unk338 = this;
            ((Battle2FE010Object3*)&effect2->unk290)->func_slot2C();
            s32 index;
            s32 owner;
            Battle2FE010Object14* handle;
            index = action;
            effect2->unk358 = 1;
            effect2->unk35c = index;
            owner = (s32)model;
            handle = effect2->unk50;
            handle->unk7c = owner;
            effect2->unk3a5 = 1;
            effect2->unk3a6 = 1;
            effect2->unk3a7 = 0;
            effect2->unk458 = 0;
            effect2->unk460 = battle_get_indexed_entry((BattleIndexedData*)records, 0x1F);
            effect2->unk470 = battle_get_indexed_entry((BattleIndexedData*)records, 0x20);
            s32 entry = battle_get_indexed_entry((BattleIndexedData*)records, 30);
            s32 entry_size = battle_get_indexed_entry((BattleIndexedData*)records, 0x1F) - entry;
            effect2->unk464 = battle_get_indexed_entry((BattleIndexedData*)records, 0x1D);
            effect2->unk468 = entry;
            effect2->unk46c = entry_size;
            position3 = this->position;
            effect2->unk60 = position3;
            rotation = this->rotation;
            effect2->unk90 = rotation;
            s32 entry2 = battle_get_indexed_entry((BattleIndexedData*)records, 0x19);
            s32 entry_copy = battle_copy_aligned(entry2, battle_get_indexed_entry((BattleIndexedData*)records, 0x1A) - entry2);
            bool has_failed = 1;

            if (entry_copy != 0)
            {
                u8 is_loaded = effect2->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records, 0x18),
                                                    battle_get_indexed_entry((BattleIndexedData*)records, 0x1A), entry_copy, 1);

                if (is_loaded)
                {
                    void* effects = g_battle->app->effects;
                    s32 slot = battle_add_effect((Battle243E90Object3*)effects, effect2, 1, 4);

                    if (slot >= 0)
                    {
                        effect2->unk39f = 1;
                        effect2->unk3a1 = 1;
                        effect2->unk298 = 3;
                        has_failed = 0;
                        effect2->unk29c = 0;
                        effect2->unk290 = 4;
                        effect2->unk294 = slot;
                        this->skill_effect.pool = 4;
                        this->skill_effect.slot = slot;
                        this->skill_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, 4, slot);
                    }
                }
            }

            if (has_failed)
            {
                if (effect2 != 0)
                {
                    effect2->func_slot08(1);
                }

                effect2 = 0;
                func_00121FE0(0);
            }
        }

        this->skill_effect.object = (BattleEffect*)effect2;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 33.0f))
        {
            battle_actor_turn_to_actor(this, this->target, 0.083333336f);
            action_step++;
        }

        break;
    case 2:
        if (get_motion_marker((BattlePartSet*)part_set.parts, (float*)&marker))
        {
            set_motion_hold((BattlePartSet*)part_set.parts, 1);
            this->rush_speed = 15.0f;
            this->turn_limit = 0.05235988f;
            rush_time = 0.0f;
            action_step++;
            func_004CCBE0(&this->rotation, &direction);
            clear_vector((LibVector4*)&random_direction);
            clear_vector((LibVector4*)&axis);
            random_direction.x = 1.0f - 2.0f * battle_random_fraction();
            random_direction.z = 1.0f - 2.0f * battle_random_fraction();
            turn_direction_toward(&axis, &random_direction, (Battle3ADD30Object*)&direction, 1.0471976f, 0);
            clear_vector((LibVector4*)&angles);
            func_004CEE30(&angles, &direction, 0.0f);
            func_004CE4C0(&this->rotation, (const void*)&angles);
            vu0_scale_xyz(&velocity, &direction, 15.0f);
            knock_back_actor((Battle2928D0Object2*)this, (Battle2928D0Object3*)&velocity, 0, 1);
            this->last_rush_position = this->position;
            return;
        }

        break;
    case 3:
        if (battle_actor_is_down(this->target) || is_out_of_battle((const BattleObjectB84*)this->target))
        {
            stop_enemy_roger_fiery_fury(this);
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            return;
        }

        float rush_speed = this->rush_speed;
        rush_speed += 0.4f * D_1B6688;
        float rush_speed2 = rush_speed;
        rush_speed2 = ee_min(rush_speed2, 30.0f);
        this->rush_speed = rush_speed2;
        float turn_limit = this->turn_limit;
        turn_limit += 0.0034906585f * D_1B6688;
        turn_limit = ee_min(turn_limit, 0.43633232f);
        this->turn_limit = turn_limit;
        func_004CCBE0(&this->rotation, &direction2);
        turn_direction_by_yaw_pitch(&this->position, &this->target->position, (Battle3AE190Object*)&direction2, turn_limit, 0.0f);
        clear_vector((LibVector4*)&angles2);
        func_004CEE30(&angles2, &direction2, 0.0f);
        func_004CE4C0(&this->rotation, (const void*)&angles2);
        vu0_scale_xyz(&velocity2, &direction2, rush_speed2);
        knock_back_actor((Battle2928D0Object2*)this, (Battle2928D0Object3*)&velocity2, 0, 1);
        Battle2FE010Object2* skill_effect = (Battle2FE010Object2*)this->skill_effect.object;
        bool is_loaded2 =
            battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, this->skill_effect.pool, this->skill_effect.slot, this->skill_effect.serial);

        if (!is_loaded2)
        {
            this->skill_effect.object = 0;
            skill_effect = 0;
        }

        if (is_motion_held((BattlePartSet*)part_set.parts) != 0)
        {
            battle_set_part_frame((BattlePartSet*)part_set.parts, 55.0f);

            if (skill_effect != 0)
            {
                battle_set_part_frame((BattlePartSet*)skill_effect->unk1f0, 55.0f);
            }

            resume_motion((BattlePartSet*)part_set.parts);
        }

        bool is_blocked = 0;
        float time = rush_time + D_1B6688;
        rush_time = time;

        if (!(time < 100.0f))
        {
            is_blocked = 1;
        }

        bool has_ended = 0;

        if (battle_actor_is_down(this->target) || is_out_of_battle((const BattleObjectB84*)this->target))
        {
            has_ended = 1;
        }
        else
        {
            const FieldVec4A* position = &this->position;
            position2 = *position;
            last_rush_position = this->last_rush_position;
            this->last_rush_position = position2;
            position4 = this->target->position;
            position4.y = position2.y;

            if (vector_distance(&position2, &last_rush_position) < 5.0f || vector_distance(&position2, &position4) < 50.0f || is_blocked)
            {
                clear_vector((LibVector4*)&velocity3);
                knock_back_actor((Battle2928D0Object2*)this, (Battle2928D0Object3*)&velocity3, 0, 1);
                center = position2;
                position2.x += 80.0f * direction2.x;
                position2.z += 80.0f * direction2.z;
                BattleCharacterManager* characters = g_battle->app->characters;
                bool are_axes_hidden = 0;
                s32 side = battle_get_side(this->target, 0) & 0xFF;
                s32 index2 = 0;

                while (index2 < 0xB)
                {
                    BattleActor* actor = characters->actors[index2];

                    if (actor != 0 && (side & 0xFF) == (battle_get_side(actor, 0) & 0xFF) && !battle_actor_is_down(actor) &&
                        !is_out_of_battle((const BattleObjectB84*)actor) && is_actor_in_range(&center, (BattleActor*)((s32)actor), 160.0f) != 0)
                    {
                        if (skill_effect != 0)
                        {
                            skill_effect->unk334 = actor;
                        }

                        battle_actor_turn_to_actor(this, actor, 0.05f);
                        are_axes_hidden = 1;
                        break;
                    }

                    index2++;
                }

                skip_motion_movement((BattlePartSet*)part_set.parts);
                set_motion_hold((BattlePartSet*)part_set.parts, 0);

                if (are_axes_hidden)
                {
                    battle_set_part_frame((BattlePartSet*)part_set.parts, 80.0f);

                    if (skill_effect != 0)
                    {
                        battle_set_part_frame((BattlePartSet*)skill_effect->unk1f0, 80.0f);
                    }

                    void* sequencer = this->sequencer;

                    if (sequencer != 0)
                    {
                        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 20);
                        this->sequencer = 0;
                    }

                    this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(&effect_records, 0x31));
                    resume_motion((BattlePartSet*)part_set.parts);
                    action_step++;
                }
                else
                {
                    has_ended = 1;
                }
            }
        }

        if (has_ended)
        {
            if (skill_effect != 0)
            {
                skill_effect->unk3a9 = 1;
                skill_effect->unk360 = 0x3EAAAAAB;
                this->skill_effect.object = 0;
            }

            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* sequencer2 = this->sequencer;

            if (sequencer2 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 3);
                this->sequencer = 0;
            }

            resume_motion((BattlePartSet*)part_set.parts);
            return;
        }

        break;
    case 4:
        if (g_battle->status->phase <= 4)
        {
            settings.unk00 = (s32)&effect_records;
            settings.unk1c = 0;
            settings.unk04 = 0x1B;
            settings.unk18 = 0;
            settings.unk08 = 0x1C;
            settings.unk10 = 0;
            settings.unk0c = (s32) & this->position;
            settings.unk30 = 0;
            settings.unk14 = (s32) & this->rotation;
            settings.unk20 = this;
            settings.unk24 = this;
            (s32) create_effect_from_settings((Battle3AC3F0Object5*)&settings);
        }

        action_step++;
        break;
    case 5:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 107.0f))
        {
            Battle2FD460Object* axe_node = (Battle2FD460Object*)axe_nodes[0];

            if (axe_node != 0)
            {
                axe_node->func_slot84(2);
            }

            Battle2FD460Object* axe_node2 = (Battle2FD460Object*)axe_nodes[1];

            if (axe_node2 != 0)
            {
                axe_node2->func_slot84(2);
            }

            axe_fade_time = 0.0f;
            action_step++;
            return;
        }

        break;
    case 6:
        float time2 = axe_fade_time + D_1B6688;

        if (!(time2 < 5.0f))
        {
            time2 = 5.0f;
            action_step = step4 + 1;
        }

        s32 index3 = 0;
        axe_fade_time = time2;

        while (index3 < 2)
        {
            Battle2FD460Object* axe_node3 = (Battle2FD460Object*)axe_nodes[index3];

            if (axe_node3 != 0)
            {
                step = axe_node3->unk570;
                step.w = 128.0f - 25.6f * time2;
                axe_node3->unk570 = step;
                axe_node3->func_slot8C();
            }

            index3++;
        }

        break;
    case 7:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 174.0f))
        {
            axe_fade_time = 0.0f;
            action_step++;
            return;
        }

        break;
    case 8:
        float time3 = axe_fade_time + D_1B6688;
        bool are_axes_shown = 0;

        if (!(time3 < 4.0f))
        {
            are_axes_shown = 1;
            time3 = 4.0f;
            action_step = step4 + 1;
        }

        s32 index4 = 0;
        axe_fade_time = time3;

        while (index4 < 2)
        {
            Battle2FD460Object* axe_node4 = (Battle2FD460Object*)axe_nodes[index4];

            if (axe_node4 != 0)
            {
                step2 = axe_node4->unk570;
                step2.w = 25.6f * time3;
                axe_node4->unk570 = step2;
                axe_node4->func_slot8C();

                if (are_axes_shown)
                {
                    axe_node4->func_slot84(0);
                }
            }

            index4++;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            s32 delay = 60;

            switch (unk3012)
            {
            case 0:
                delay = 0;
                break;
            }

            void* sequencer3 = this->sequencer;

            if (sequencer3 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer3, delay);
                this->sequencer = 0;
            }
        }

        break;
    }
}

void turn_direction_toward(void* self, void* object, Battle3ADD30Object* object2, float amount, s32 value);

/**
 * @brief Run the heavy attack for the far distance: turn to the target and leap at it.
 * @param receiver Enemy that acts.
 */
void update_enemy_roger_far_heavy_attack(void* receiver)
{
    FieldVec4A position;
    FieldVec4A position2;
    FieldVec4A direction;
    FieldVec4A angles;
    FieldVec4A velocity;
    FieldVec4A velocity2;
    BattleEnemyRogerActor* self = (BattleEnemyRogerActor*)receiver;

    switch (self->action_step)
    {
    case 0:
        if (!(battle_get_part_frame(&self->part_set) < 110.0f))
        {
            battle_actor_turn_to_actor(self, self->target, 0.2f);
            self->action_step++;
        }

        break;
    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 122.0f))
        {
            self->rush_speed = 8.0f;
            self->action_step++;
            return;
        }

        break;
    case 2:
        position = self->position;
        position2 = self->target->position;
        position2.y = 0.0f;
        position.y = 0.0f;
        func_004CCBE0(&self->rotation, &direction);
        turn_direction_toward(&position, &position2, (Battle3ADD30Object*)&direction, 0.08726646f, 0);
        clear_vector((LibVector4*)&angles);
        angles.w = 1.0f;
        func_004CEE30(&angles, &direction, 0.0f);
        lib_quaternion_from_euler((FieldVec4B*)&self->rotation, (float*)&angles);
        float distance = vector_distance(&position, &position2);
        distance /= self->rush_speed;
        distance = ee_min(distance, 50.0f);
        vu0_scale_xyz(&velocity, &direction, distance);
        knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&velocity, 0, 1);
        float time = self->rush_speed - g_frame_ticks;
        self->rush_speed = time;

        if (time <= 0.0f)
        {
            self->action_step++;
            return;
        }

        break;
    case 3:
        clear_vector((LibVector4*)&velocity2);
        knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&velocity2, 0, 1);
        self->action_step++;
        break;
    }
}

struct Battle2FEF80Object2
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    BattleEnemyRogerActor* unk20;
    BattleEnemyRogerActor* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xF];
};

/**
 * @brief Run the light attack for the close distance. After a hit he starts over in 40 percent of the cases.
 * @param self Enemy that acts.
 * @return 1 when the attack was started again, 0 otherwise.
 */
s32 update_enemy_roger_close_light_attack(BattleEnemyRogerActor* self)
{
    Battle2FEF80Object2 settings;

    if (self->action == 0)
    {
        u8 step = self->action_step;

        if (step == 0)
        {
            self->action_step = step + 1;
            settings.unk1c = 0;
            settings.unk18 = 0;
            settings.unk10 = 0;
            settings.unk14 = 0;
            settings.unk00 = (s32)&self->effect_records;
            settings.unk04 = 0x16;
            settings.unk08 = 0x17;
            settings.unk0c = (s32)&self->position;
            settings.unk30 = 0;
            settings.unk14 = (s32)&self->rotation;
            settings.unk20 = self;
            settings.unk24 = self;
            s32 effect = (s32)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

            if (effect != 0)
            {
                self->attack_effect.pool = settings.unk2a;
                self->attack_effect.slot = settings.unk28;
                self->attack_effect.serial = settings.unk2c;
            }

            self->attack_effect.object = (BattleEffect*)effect;
        }
    }

    if (self->has_hit_target != 0 && resident_random_fraction() <= 0.4f)
    {
        clear_vector((LibVector4*)&self->destination);
        self->unkabc = 8.0f + 3.0f * resident_random_fraction();
        self->set_action(0);
        start_path_to_destination(self);
        battle_actor_set_state((Battle2A0720Object4*)self, 1);
        self->next_state = 5;
        return 1;
    }

    return 0;
}

/** @brief Run the current attack. */
void BattleEnemyRogerActor::update_attack()
{
    switch (action)
    {
    case 0:
        if (update_enemy_roger_close_light_attack(this) != 0)
        {
            return;
        }
    default:
        break;
    case 8:
        update_enemy_roger_far_heavy_attack(this);
        break;
    }

    this->BattleEnemyActor::update_attack();
}

/**
 * @brief Clean up the running skill or attack when the state changes.
 * @param new_state State the enemy enters.
 * @param previous_state State the enemy leaves.
 */
void BattleEnemyRogerActor::on_state_change(u8 new_state, u8 previous_state)
{
    has_hit_target = 0;
    has_hit = 0;
    u8 action = this->action;

    if (action >= 0x12)
    {
        s32 new_state2 = new_state;

        if (new_state2 == 6 || new_state2 == 7 || new_state2 == 0x10)
        {
            switch (action)
            {
            case 0x12:
                stop_enemy_roger_fiery_fury(this);
                break;
            case 0x13:
                stop_enemy_roger_raging_helmet(this);
                break;
            case 20:
                stop_enemy_roger_shield_cannon(this);
                break;
            default:
                void* sequencer = this->sequencer;

                if (sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                    this->sequencer = 0;
                }

                break;
            }
        }
    }

    if (previous_state == 5)
    {
        attack_effect.release(0.035714287f);
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Create the actor with empty effect handles. */
BattleEnemyRogerActor::BattleEnemyRogerActor()
{
    skill_effect.object = 0;
    skill_effect.slot = -1;
    skill_effect.pool = -1;
    skill_effect.serial = -1;
    unk2f9c.object = 0;
    unk2f9c.slot = -1;
    unk2f9c.pool = -1;
    unk2f9c.serial = -1;
    unk2fa8.object = 0;
    unk2fa8.slot = -1;
    unk2fa8.pool = -1;
    unk2fa8.serial = -1;
    unk2fb4.object = 0;
    unk2fb4.slot = -1;
    unk2fb4.pool = -1;
    unk2fb4.serial = -1;
    moai_sequencer = 0;
    ufo_sequencer = 0;
    attack_effect.object = 0;
    star_fall_attack.object = 0;
    has_hit_target = 0;
    has_hit = 0;
}
