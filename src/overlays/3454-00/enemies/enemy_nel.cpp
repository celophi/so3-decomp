#include "overlays/3454-00/enemies/enemy_nel.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_placement.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/dash_effect.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/magic/fire_bolt_object.h"
#include "overlays/3454-00/skills/kokuyousen.h"
#include "overlays/3454-00/skills/raikouha.h"
#include "overlays/3454-00/skills/uraouka_sakkou.h"
#include "overlays/3454-00/system/battle_setup.h"

struct Battle300D80Object2;
class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;
class BattleRaikouhaEffect;
class LibTransform;

class BattleEnemyActor;
class BattleEnemyNelActor;
struct BattleIndexedDataBlock;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;

struct Battle270810Object6;
struct Battle2916B0Object4;
struct Battle2D0C20Object;
class Battle2FF560Object2;
struct Battle2FF560Object5;
class Battle2FFF90Object2;
class Battle300600Object2;
struct Battle300AE0Object3;
struct Battle300D80Object3;
class Battle300D80Object4;
struct Battle300D80Object5;
struct Battle300D80Object8;
struct Battle301A20Object;
class Battle301A20Object3;
struct Battle3024F0Object2;
struct Battle3024F0Object3;
struct Battle3024F0Object7;
struct Battle302AE0Object2;
struct CachedDescriptorF2520;
struct ObjAE500;

extern u8 D_3E3970[];

float func_004CCBE0(void* object0, void* object1);

/**
 * @brief Remember that an attack did damage, and whether it was the target that was hit.
 * @param hit_actor Actor that was hit.
 */
void BattleEnemyNelActor::record_damage_dealt(void* hit_actor, s32, s32, s32, s32, u8)
{
    has_hit = 1;

    if ((u32)hit_actor == (u32)target)
    {
        has_hit_target = 1;
    }
}

struct Battle2FF370Object
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

/**
 * @brief Stop a skill: release the sequence and let the flying blades and the lightning fade.
 * @param self Enemy that acts.
 */
void stop_enemy_nel_skill(BattleEnemyNelActor* self)
{
    void* sequencer = (void*)(s32)self->sequencer;

    if (sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
        self->sequencer = 0;
    }

    Battle2FF370Object* guillotine_flight = self->guillotine_flight;

    if (guillotine_flight != 0)
    {
        bool guillotine_flight_serial = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->guillotine_flight_pool,
                                                                self->guillotine_flight_slot, self->guillotine_flight_serial);

        if (guillotine_flight_serial != 0)
        {
            guillotine_flight->unk3a9 = 1;
            guillotine_flight->unk360 = 0x3D124925;
        }

        self->guillotine_flight = 0;
        self->guillotine_flight_pool = -1;
        self->guillotine_flight_slot = -1;
        self->guillotine_flight_serial = -1;
    }

    BattleRaikouhaEffect* lightning_flight = self->lightning_flight;

    if (lightning_flight != 0)
    {
        bool lightning_flight_serial = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->lightning_flight_pool,
                                                               self->lightning_flight_slot, self->lightning_flight_serial);

        if (lightning_flight_serial != 0)
        {
            lightning_flight->is_homing = 0;
            lightning_flight->is_finished = 1;
        }

        self->lightning_flight = 0;
        self->lightning_flight_pool = -1;
        self->lightning_flight_slot = -1;
        self->lightning_flight_serial = -1;
    }
}

/**
 * @brief Stop Divine Wrath: release the sequence and let the effect fade.
 * @param self Enemy that acts.
 */
void stop_enemy_nel_divine_wrath(BattleEnemyNelActor* self)
{
    BattleSequencer* sequencer = self->sequencer;

    if (sequencer != 0)
    {
        sequencer->signal6 = 1;
    }

    BattleSequencer* sequencer2 = self->sequencer;

    if (sequencer2 != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 3);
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

class Battle2FF560Object2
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
    void* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x88];
    s32 unk334;
    BattleEnemyNelActor* unk338;
    s32 unk33c;
    u8 unk340[0x18];
    s32 unk358;
    s32 unk35c;
    s32 unk360;
    u8 unk364[0x35];
    s8 unk399;
    u8 unk39a[0xF];
    s8 unk3a9;
    s8 unk3aa;
    u8 unk3ab[0x259];
    s32 unk604;
};

class Battle2FF560Object4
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

struct Battle2FF560Object5
{
    u8 unk00[0x78];
    s32 unk78[1];
};

struct Battle2FF560Object6
{
    float unk00;
    float unk04;
    float unk08;
};

extern Battle2FF560Object6 D_3E36D0[];

struct Battle2FF560Object8
{
    u8 unk00[0x10];
};

s32 func_00100AC0(u32 value0, s32 value1);

float func_004CE4C0(void* object0, const void* object1);

void battle_set_part_frame(BattlePartSet* object, float value);

/** @brief Run Divine Wrath: rush at the target, then strike whoever she ran into several times. */
void BattleEnemyNelActor::update_skill_4()
{
    s32 marker;
    FieldVec4A position;
    FieldVec4A rotation;
    Battle2FF560Object8 direction;
    FieldVec4A velocity;
    FieldVec4A direction2;
    FieldVec4A angles;
    FieldVec4A velocity2;
    FieldVec4A position2;
    FieldVec4A position3;
    FieldVec4A last_rush_position;
    FieldVec4A velocity3;
    bool has_failed;
    s32 window;

    if (g_battle->status->phase >= 6)
    {
        this->skill_effect.object = 0;
    }

    if (action_counter2 != 0)
    {
        float time = unk3018 - D_1B6688;
        unk3018 = time;

        if (time <= 0.0f)
        {
            Battle2FF560Object2* skill_effect = (Battle2FF560Object2*)this->skill_effect.object;

            if (skill_effect != 0)
            {
                bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)this->skill_effect.pool,
                                                         (s32)this->skill_effect.slot, this->skill_effect.serial);

                if (is_loaded)
                {
                    place_uraouka_sakkou((BattleGeneralAttack*)skill_effect, action_counter2 - 1);
                }
                else
                {
                    this->skill_effect.object = 0;
                }
            }

            action_counter2 = 0;
        }
    }

    u8 step = action_step;

    switch (step)
    {
    case 0:
        stop_enemy_nel_skill(this);
        void* records = &effect_records;
        action_step++;
        this->sequencer = (BattleSequencer*)(s32)battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x30));
        Battle2FF560Object2* effect = (Battle2FF560Object2*)new (0) BattleUraoukaSakkouEffect;
        Battle2FF560Object2* effect2 = effect;

        if (effect2 != 0)
        {
            effect2->unk334 = (s32)this->target;
            effect2->unk338 = this;
            ((Battle2FF560Object4*)&effect2->unk290)->func_slot2C();
            s32 index = action;
            effect2->unk358 = 1;
            effect2->unk35c = index;
            effect2->unk399 = 10;
            position = this->position;
            effect2->unk60 = position;
            rotation = this->rotation;
            effect2->unk90 = rotation;
            s32 entry = battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x2A);
            s32 entry_copy = battle_copy_aligned(entry, battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x2B) - entry);
            has_failed = 1;

            if (entry_copy != 0)
            {
                u8 is_loaded2 = effect2->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x29),
                                                     battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x2B), entry_copy, 1);

                if (is_loaded2)
                {
                    void* effects = g_battle->app->effects;
                    s32 slot = battle_add_effect((Battle243E90Object3*)effects, effect2, (s32)1, (s32)2);

                    if (slot >= 0)
                    {
                        effect2->unk604 = battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x31);
                        effect2->unk290 = 2;
                        has_failed = 0;
                        effect2->unk294 = slot;
                        effect2->unk3aa = 1;
                        effect2->unk33c = func_00473390(effect2->unk50, D_3E3938);
                        add_attack_window((Battle3C8390Object2*)effect2, (s8)4, (float)67.0f, (float)77.0f);
                        add_attack_window((Battle3C8390Object2*)effect2, (s8)4, (float)88.0f, (float)97.0f);
                        window = add_attack_window((Battle3C8390Object2*)effect2, (s8)4, (float)112.0f, (float)125.0f);
                        s32 window2 = add_attack_window((Battle3C8390Object2*)effect2, (s8)4, (float)146.0f, (float)170.0f);
                        s32 window3 = add_attack_window((Battle3C8390Object2*)effect2, (s8)4, (float)188.0f, (float)204.0f);
                        s32 window4 = add_attack_window((Battle3C8390Object2*)effect2, (s8)4, (float)215.0f, (float)226.0f);
                        s32 window5 = add_attack_window((Battle3C8390Object2*)effect2, (s8)4, (float)265.0f, (float)270.0f);
                        s32 window6 = add_attack_window((Battle3C8390Object2*)effect2, (s8)4, (float)300.0f, (float)350.0f);
                        set_all_attack_windows_resistance((Battle3C8150Object2*)effect2, 0x20);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)effect2, window, 40.0f, 0.0f);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)effect2, window2, 17.0f, 15.0f);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)effect2, window2, 0xFF);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)effect2, window3, 38.0f, 45.0f);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)effect2, window3, 0xFF);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)effect2, window4, 32.0f, 45.0f);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)effect2, window4, 0xFF);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)effect2, window5, 50.0f, 40.0f);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)effect2, window5, 0xFF);
                        set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)effect2, window6, 10.0f, 10.0f);
                        set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)effect2, window6, 0xFF);
                        this->skill_effect.pool = 2;
                        this->skill_effect.slot = slot;
                        this->skill_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, (s32)2, slot);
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

        this->skill_effect.object = (BattleGeneralAttack*)effect2;
        break;
    case 1:
        if (get_motion_marker((BattlePartSet*)part_set.parts, (float*)&marker))
        {
            set_motion_repeat((BattlePartSet*)part_set.parts, 1);
            unk3010 = 30.0f;
            unk3014 = 0.08726646f;
            action_step++;
            func_004CCBE0(&this->rotation, &direction);
            vu0_scale_xyz(&velocity, &direction, 30.0f);
            knock_back_actor((Battle2928D0Object2*)this, (Battle2928D0Object3*)&velocity, (s32)0, (s32)1);
            this->last_rush_position = this->position;
        }

        break;
    case 2:
        float speed = unk3010;
        speed += 0.5f * D_1B6688;
        float new_speed = speed;
        new_speed = ee_min(new_speed, 40.0f);
        unk3010 = new_speed;
        float turn_limit = unk3014;
        turn_limit += 0.004363323f * D_1B6688;
        turn_limit = ee_min(turn_limit, 0.43633232f);
        unk3014 = turn_limit;
        func_004CCBE0(&this->rotation, &direction2);
        turn_direction_by_yaw_pitch(&this->position, (void*)((s32)this->target + 0x60), (Battle3AE190Object*)&direction2, turn_limit, (float)0.0f);
        clear_vector((LibVector4*)&angles);
        func_004CEE30(&angles, &direction2, 0.0f);
        func_004CE4C0(&this->rotation, (const void*)&angles);
        vu0_scale_xyz(&velocity2, &direction2, new_speed);
        knock_back_actor((Battle2928D0Object2*)this, (Battle2928D0Object3*)&velocity2, (s32)0, (s32)1);
        func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)&this->position, 2, radius);
        Battle2FF560Object2* skill_effect2 = (Battle2FF560Object2*)this->skill_effect.object;
        bool is_loaded3 = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)this->skill_effect.pool, (s32)this->skill_effect.slot,
                                                  this->skill_effect.serial);

        if (!is_loaded3)
        {
            this->skill_effect.object = 0;
            skill_effect2 = 0;
        }

        bool has_ended = 0;
        position2 = this->position;
        position3 = position2;
        position2.x += 100.0f * direction2.x;
        position2.z += 100.0f * direction2.z;
        bool has_struck = 0;

        if (battle_actor_is_down(this->target) || is_out_of_battle((const BattleObjectB84*)this->target))
        {
            has_ended = 1;
        }
        else
        {
            Battle2FF560Object5* characters = (Battle2FF560Object5*)g_battle->app->characters;
            s32 side = battle_get_side(this->target, 0) & 0xFF;
            s32 index2 = 0;

            while (index2 < 0xB)
            {
                void* actor = (void*)characters->unk78[index2];

                if (actor != 0 && (side & 0xFF) == (battle_get_side((BattleActor*)actor, 0) & 0xFF) && !battle_actor_is_down((BattleActor*)actor) &&
                    !is_out_of_battle((const BattleObjectB84*)actor) && is_actor_in_range(&position3, (BattleActor*)((s32)actor), 200.0f) != 0)
                {
                    if (skill_effect2 != 0)
                    {
                        skill_effect2->unk334 = (s32)actor;
                    }

                    action_counter2 = 1;
                    struck_actor.object = (BattleActor*)actor;
                    battle_actor_turn_to_actor(this, (BattleActor*)actor, (float)0.05f);
                    unk3018 = 3.0f;
                    has_struck = has_ended = 1;
                    break;
                }

                index2++;
            }

            if (!has_struck)
            {
                last_rush_position = this->last_rush_position;
                this->last_rush_position = position2;

                if (vector_distance(&last_rush_position, &position2) < 15.0f)
                {
                    has_ended = 1;
                }
            }
        }

        if (has_ended)
        {
            clear_vector((LibVector4*)&velocity3);
            knock_back_actor((Battle2928D0Object2*)this, (Battle2928D0Object3*)&velocity3, (s32)0, (s32)1);
            skip_motion_movement((BattlePartSet*)part_set.parts);
            set_motion_repeat((BattlePartSet*)part_set.parts, 0);

            if (has_struck)
            {
                battle_set_part_frame((BattlePartSet*)part_set.parts, (float)61.0f);

                if (skill_effect2 != 0)
                {
                    start_uraouka_sakkou_strikes((Battle2D0C20Object*)skill_effect2);
                }
            }
            else
            {
                battle_actor_set_state((Battle2A0720Object4*)this, 0);
                BattleSequencer* sequencer = this->sequencer;

                if (sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                    this->sequencer = 0;
                }

                if (skill_effect2 != 0)
                {
                    skill_effect2->unk3a9 = 1;
                    skill_effect2->unk360 = 0x3D124925;
                    this->skill_effect.object = 0;
                }
            }

            BattleSequencer* sequencer2 = this->sequencer;

            if (sequencer2 != 0)
            {
                sequencer2->signal7 = 1;
            }

            action_step++;
            return;
        }

        break;
    case 6:
    case 5:
    case 4:
    case 3:
        s32 strike = step - 2;
        Battle2FF560Object6* row = &D_3E36D0[strike];
        float limit = row->unk00;

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < limit))
        {
            battle_actor_turn_to_actor(this, struck_actor.object, row->unk08);
            unk3018 = row->unk04;
            action_step++;
            action_counter2 = strike + 1;
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            BattleSequencer* sequencer3 = this->sequencer;

            if (sequencer3 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer3, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}

struct N57Owner2FECtext_002FFF90
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x2F98];
    u32 unk2fec;
};

struct ConditionalByteUpdate2FE0text_002FFF90
{
    u8 unk00[0xB88];
    u32 comparison;
    u8 unkB8C[0x2454];
    u8 matchFlag;
    u8 updateFlag;
};

struct Battle2FFF90Object7
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    BattleEnemyNelActor* unk20;
    BattleEnemyNelActor* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xF];
};

class Battle2FFF90Object2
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

    virtual u8 func_slot50(s32 value0, s32 value1, s32 value2);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x30];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x10];
    s32 unke8;
    u8 unkec[0x4];
    FieldVec4A unkf0;
    u8 unk100[0x74];
    s32 unk174;
    BattleEnemyNelActor* unk178;
    u8 unk17c[0x14];
    float unk190;
    u8 unk194[0x4];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x3A];
    s8 unk1da;
    u8 unk1db[0x7];
    s8 unk1e2;
    u8 unk1e3[0x3D];
    FieldVec4A unk220;
    u8 unk230[0x85];
    s8 unk2b5;
    u8 unk2b6[0xA];
    s32 unk2c0;
};

class Battle2FFF90Object3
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

class Battle2FFF90Object4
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

    u8 unk04[0x5D];
    u8 unk61;
    u8 unk62[0x3A];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle2FFF90Object8
{
    s32 unk00;
    s32 unk04;
    float unk08;
    s32 unk0c;
};

s32 func_00100AC0(u32 value0, s32 value1);

/** @brief Run Lightning Chain: create the lightning at the right frame and wait for the motion to end. */
void BattleEnemyNelActor::update_skill_3()
{
    Battle2FFF90Object7 settings;
    FieldVec4A node_position;
    FieldVec4A direction;
    FieldVec4A flight_speed;
    Battle2FFF90Object8 homing;
    void* records;

    switch (action_step)
    {
    case 0:
        stop_enemy_nel_skill(this);
        action_step++;
        unk3010 = -1.0f;
        records = &effect_records;
        this->sequencer = (BattleSequencer*)(int)battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x2E));
        settings.unk1c = 0;
        settings.unk18 = 0;
        settings.unk10 = 0;
        settings.unk14 = 0;
        settings.unk00 = (s32)records;
        settings.unk04 = 0x27;
        settings.unk08 = 40;
        settings.unk0c = (s32)&position;
        settings.unk30 = 0;
        settings.unk14 = (s32)&rotation;
        settings.unk18 = (s32)model;
        settings.unk20 = this;
        settings.unk24 = this;
        BattleGeneralAttack* effect = (BattleGeneralAttack*)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

        if (effect != 0)
        {
            effect->follows_owner_position = 1;
            effect->follows_owner_rotation = 1;
            effect->follows_owner_direction = 0;
            skill_effect.pool = settings.unk2a;
            skill_effect.slot = settings.unk28;
            skill_effect.serial = settings.unk2c;
        }

        skill_effect.object = effect;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 48.0f))
        {
            action_step++;
            skill_effect.object = 0;
            *(s32*)&unk3010 = 0;
            Battle2FFF90Object2* effect2 = (Battle2FFF90Object2*)new (0) BattleRaikouhaEffect;
            Battle2FFF90Object2* effect3 = effect2;

            if (effect3 != 0)
            {
                effect3->unk174 = (s32)this->target;
                effect3->unk178 = this;
                ((Battle2FFF90Object3*)&effect3->unkd0)->func_slot2C();
                s32 index = action;
                effect3->unk198 = 1;
                effect3->unk19c = index;
                effect3->unk2b5 = 1;
                Battle2FFF90Object4* node = (Battle2FFF90Object4*)func_00473390(model, D_3E3970);

                if (node->unk61 == 0)
                {
                    node->func_slot60();
                }

                node_position.x = node->unk9c;
                node_position.y = node->unkac;
                node_position.z = node->unkbc;
                node_position.w = 1.0f;
                func_004CCBE0(&rotation, &direction);
                node_position.x += 20.0f * direction.x;
                node_position.z += 20.0f * direction.z;
                effect3->unk60 = node_position;
                effect3->unk90 = rotation;
                effect3->unkf0 = direction;
                effect3->unk1e2 = 0;
                flight_speed.x = 50.0f;
                flight_speed.y = 0.0f;
                flight_speed.z = 50.0f;
                flight_speed.w = 0.0f;
                effect3->unk220 = flight_speed;
                homing.unk00 = 0x3F860A92;
                homing.unk04 = 0x40060A92;
                homing.unk08 = 10.0f;
                homing.unk0c = 0;
                set_flight_homing((Battle3C9A30Object*)&effect3->unk220, 3, (Battle3C9A30Object2*)&homing, 420.0f);
                void* records2 = &effect_records;
                s32 entry = battle_get_indexed_entry((BattleIndexedData*)records2, (s32)0x26);
                s32 entry_copy = battle_copy_aligned(entry, battle_get_indexed_entry((BattleIndexedData*)records2, (s32)0x27) - entry);
                bool has_failed = 1;

                if (entry_copy != 0 && effect3->func_slot50(battle_get_indexed_entry((BattleIndexedData*)records2, (s32)0x25), entry_copy, 1) & 0xFF)
                {
                    records = (void*)(s32)g_battle->app->effects;
                    s32 slot = battle_add_effect((Battle243E90Object3*)records, effect3, 1, 2);

                    if (slot >= 0)
                    {
                        effect3->unk190 = 12.0f;
                        has_failed = 0;
                        effect3->unk1da = 2;
                        effect3->unkd0 = 2;
                        effect3->unkd4 = slot;
                        start_model_effect_sequencer((BattleFireBoltEffect*)effect3, (void*)battle_get_indexed_entry((BattleIndexedData*)records2, (s32)0x2F),
                                                     0);
                        lightning_flight_pool = 2;
                        lightning_flight_slot = slot;
                        lightning_flight_serial = battle_get_effect_serial((Battle243E00Object2*)records, (s32)2, slot);
                    }
                }

                if (has_failed)
                {
                    if (effect3 != 0)
                    {
                        effect3->func_slot08(1);
                    }

                    effect3 = 0;
                    func_00121FE0(0);
                }
            }

            lightning_flight = (BattleRaikouhaEffect*)effect3;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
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

struct Battle300430Object2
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
    BattleEnemyNelActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

/** @brief Run Shadow Wave: create the attack at once and let it hit during its part of the motion. */
void BattleEnemyNelActor::update_skill_2()
{
    Battle300430Object2 settings;

    if (g_battle->status->phase >= 6)
    {
        skill_effect.object = 0;
    }

    switch (action_step)
    {
    case 0:
        stop_enemy_nel_skill(this);
        void* records = (void*)((s32)this + 0xCC0);
        action_step++;
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)records, 0x2D));
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk04 = 0x22;
        settings.unk00 = (s32)records;
        settings.unk08 = 0x24;
        settings.unk0c = 0x23;
        settings.unk10 = (s32)&position;
        settings.unk18 = (s32)&rotation;
        settings.unk24 = this;
        settings.unk28 = (s32)target;
        settings.unk2c = 1;
        settings.unk30 = action;
        settings.unk34 = 15.0f;
        void* attack = (void*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            add_attack_window((Battle3C8390Object2*)attack, 4, 38.0f, 67.0f);
            skill_effect.pool = settings.unk3a;
            skill_effect.slot = settings.unk38;
            skill_effect.serial = settings.unk3c;
        }

        skill_effect.object = (BattleGeneralAttack*)attack;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)((void*)((s32)this + 0x1F0))) < 68.0f))
        {
            skill_effect.object = 0;
            action_step++;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
        {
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

struct Battle300600Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    BattleEnemyNelActor* unk20;
    BattleActor* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xF];
};

class Battle300600Object2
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

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[512];
    s32 unk290;
    s32 unk294;
    u8 unk298[0x10];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    BattleActor* unk334;
    BattleEnemyNelActor* unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x3A];
    s8 unk39a;
    u8 unk39b[0x7];
    s8 unk3a2;
    u8 unk3a3[0xBD];
    FieldVec4A unk460;
    u8 unk470[0x85];
    s8 unk4f5;
    u8 unk4f6[0xA];
    s32 unk500;
    u8 unk504[0xC];
    s32 unk510;
};

class Battle300600Object4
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

s32 func_00100AC0(u32 value0, s32 value1);

float func_004CE4C0(void* object0, const void* object1);

/** @brief Run Flying Guillotine: throw the blades at the target at the right frame. */
void BattleEnemyNelActor::update_skill_1()
{
    Battle300600Object6 settings;
    FieldVec4A position;
    FieldVec4A direction;
    FieldVec4A position2;
    FieldVec4A angles;
    FieldVec4A flight_speed;

    if (g_battle->status->phase >= 6)
    {
        skill_effect.object = 0;
    }

    switch (action_step)
    {
    case 0:
        stop_enemy_nel_skill(this);
        set_motion_hold((BattlePartSet*)part_set.parts, (u8)1);
        void* records = &effect_records;
        action_step++;
        this->sequencer = (BattleSequencer*)(int)battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x2C));
        settings.unk1c = 0;
        settings.unk18 = 0;
        settings.unk10 = 0;
        settings.unk14 = 0;
        settings.unk00 = (s32)records;
        settings.unk04 = 0x1D;
        settings.unk08 = 30;
        settings.unk0c = (s32) & this->position;
        settings.unk30 = 0;
        settings.unk14 = (s32)&rotation;
        settings.unk18 = (s32)model;
        settings.unk20 = this;
        settings.unk24 = this->target;
        s32 effect = (s32)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

        if (effect != 0)
        {
            skill_effect.pool = settings.unk2a;
            skill_effect.slot = settings.unk28;
            skill_effect.serial = settings.unk2c;
        }

        skill_effect.object = (BattleGeneralAttack*)effect;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 32.0f))
        {
            battle_actor_turn_to_actor(this, this->target, (float)0.1f);
            action_step++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 41.0f))
        {
            Battle300600Object2* flight = (Battle300600Object2*)new (0) BattleKokuyousenEffect;
            Battle300600Object2* flight2 = flight;

            if (flight2 != 0)
            {
                BattleActor* target_actor = this->target;
                flight2->unk334 = target_actor;
                flight2->unk338 = this;
                ((Battle300600Object4*)&flight2->unk290)->func_slot2C();
                s32 index = action;
                flight2->unk358 = 1;
                flight2->unk35c = index;
                set_flight_homing((Battle3C9A30Object*)&flight2->unk460, (s32)0, (Battle3C9A30Object2*)0, (float)0.0f);
                flight2->unk4f5 = 1;
                func_004CCBE0(&rotation, &direction);
                position = this->position;
                position.x += 50.0f * direction.x;
                position.y -= 0.5f * height;
                position.z += 50.0f * direction.z;
                flight2->unk60 = position;
                position2 = target_actor->position;
                position2.y -= 0.5f * target_actor->height;
                turn_direction_by_yaw_pitch(&position, &position2, (Battle3AE190Object*)&direction, (float)0.0f, (float)0.20943952f);
                flight2->unk2b0 = direction;
                flight2->unk3a2 = 0;
                clear_vector((LibVector4*)&angles);
                func_004CEE30(&angles, &direction, 0.0f);
                func_004CE4C0((void*)flight2->unk90, (const void*)(void*)&angles);
                void* records2 = &effect_records;
                flight_speed.x = 38.87f;
                flight_speed.y = 0.0f;
                flight_speed.z = 38.87f;
                flight_speed.w = 0.0f;
                flight2->unk460 = flight_speed;
                s32 entry = battle_get_indexed_entry((BattleIndexedData*)records2, (s32)0x20);
                s32 entry_copy = battle_copy_aligned(entry, battle_get_indexed_entry((BattleIndexedData*)records2, (s32)0x21) - entry);
                bool has_failed = 1;

                if (entry_copy != 0)
                {
                    if (flight2->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records2, (s32)0x1F),
                                             battle_get_indexed_entry((BattleIndexedData*)records2, (s32)0x21), entry_copy, 1) &
                        0xFF)
                    {
                        void* effects = (void*)(s32)g_battle->app->effects;
                        s32 slot = battle_add_effect((Battle243E90Object3*)effects, flight2, 1, 2);

                        if (slot >= 0)
                        {
                            flight2->unk350 = 16.0f;
                            flight2->unk39a = 2;
                            has_failed = 0;
                            flight2->unk290 = 2;
                            flight2->unk294 = slot;
                            guillotine_flight_pool = 2;
                            guillotine_flight_slot = slot;
                            guillotine_flight_serial = battle_get_effect_serial((Battle243E00Object2*)effects, (s32)2, slot);
                        }
                    }
                }

                if (has_failed)
                {
                    flight2->func_slot10();
                    flight2 = 0;
                    func_00121FE0(0);
                    func_00121FE0(0);
                }
            }

            guillotine_flight = (Battle2FF370Object*)flight2;
            skill_effect.object = 0;
            action_step++;
            return;
        }

        break;
    default:
        if (is_motion_held((BattlePartSet*)part_set.parts) != 0)
        {
            set_motion_hold((BattlePartSet*)part_set.parts, (u8)0);
            resume_motion((BattlePartSet*)part_set.parts);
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

class Battle300AE0Object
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

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    float unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    Battle300AE0Object3* unk334;
    Battle300AE0Object3* unk338;
    u8 unk33c[0x14];
    float unk350;
    u8 unk354[0x4];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x3F];
    s8 unk39f;
    u8 unk3a0[0x1];
    s8 unk3a1;
    s8 unk3a2;
    u8 unk3a3[0xBD];
    FieldVec4A unk460;
    u8 unk470[0x5];
    s8 unk475;
    s8 unk476;
};

class Battle300AE0Object2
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

struct Battle300AE0Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x4C1];
    u8 unk561;
    u8 unk562[0x136];
    float unk698;
    u8 unk69c[0x2924];
    Battle300AE0Object* unk2fc0;
    s16 unk2fc4;
    s16 unk2fc6;
    s32 unk2fc8;
};

struct Battle300AE0Object5
{
    float unk00;
    s32 unk04;
    s32 unk08;
    float unk0c;
};

struct Battle300AE0Object4
{
    u8 unk00[0x8];
};

/**
 * @brief Create the glow that stands in for her while she dashes, and keep its handle.
 * @param self Enemy that acts.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void create_enemy_nel_dash_glow(Battle300AE0Object3* self)
{
    Battle300AE0Object4 records;
    FieldVec4A position;
    FieldVec4A glow_size;
    FieldVec4A direction;
    Battle300AE0Object5 color;
    Battle300AE0Object* effect = (Battle300AE0Object*)new (0) BattleDashEffect;
    Battle300AE0Object* effect2 = effect;

    if (effect2 != 0)
    {
        effect2->unk334 = self;
        effect2->unk338 = self;
        ((Battle300AE0Object2*)&effect2->unk290)->func_slot2C();
        s32 action = self->unk561;
        effect2->unk358 = 1;
        effect2->unk35c = action;
        effect2->unk90 = self->unk90;
        float offset = -0.5f * self->unk698;
        position = self->unk60;
        position.y += offset;
        glow_size.x = 30.0f;
        glow_size.y = 0.0f;
        glow_size.z = 30.0f;
        glow_size.w = 0.0f;
        func_004CCBE0(&self->unk90, &direction);
        effect2->unk2b0 = direction;
        effect2->unk3a2 = 0;
        effect2->unk460 = glow_size;
        effect2->unk475 = 1;
        position.x += direction.x * glow_size.x;
        position.y += glow_size.y;
        position.z += direction.z * glow_size.z;
        effect2->unk60 = position;
        set_indexed_data((CachedDescriptorF2520*)&records, (BattleIndexedDataBlock*)g_battle->status->common_file);
        bool has_failed = 1;

        if (effect2->func_slot54(battle_get_indexed_entry((BattleIndexedData*)&records, 0xB), battle_get_indexed_entry((BattleIndexedData*)&records, 0xC), 0,
                                 0) &
            0xFF)
        {
            s32 slot;
            void* effects = g_battle->app->effects;
            slot = battle_add_effect((Battle243E90Object3*)effects, effect2, 1, 2);

            if (slot >= 0)
            {
                color.unk00 = 1.0f;
                color.unk04 = 0x3E99999A;
                color.unk0c = 1.0f;
                color.unk08 = 0x3F19999A;
                battle_effect_body_set_color((Battle270810Object6*)effect2, (const FieldVec4A*)&color);
                effect2->unk39f = 1;
                effect2->unk3a1 = 1;
                effect2->unk298 = 1;
                effect2->unk29c = 2.0f;
                effect2->unk290 = 2;
                effect2->unk294 = slot;
                effect2->unk350 = 60.0f;
                has_failed = 0;
                self->unk2fc6 = 2;
                self->unk2fc4 = slot;
                self->unk2fc8 = battle_get_effect_serial((Battle243E00Object2*)effects, 2, slot);
            }
        }

        if (has_failed)
        {
            effect2->func_slot10();
            effect2 = 0;
            FlushCache(0);
        }
    }

    self->unk2fc0 = effect2;
}

class Battle300D80Object6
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

    virtual void func_slot5C(s32 value0);

    u8 unk04[0x54];
    Battle300D80Object4* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[816];
    float unk520;
    u8 unk524[0x1F];
    union
    {
    u8 unk543;
    BattleFlagBits unk543_bits;
    };
    u8 unk544[0x1B];
    s8 unk55f;
    u8 unk560[0x1];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x1E7];
    s32 unk758;
    u8 unk75c[0x2D4];
    FieldVec4A unka30;
    u8 unka40[0x144];
    LibCharacterRecord* unkb84;
    Battle300D80Object3* unkb88;
    u8 unkb8c[0x7C];
    Battle300D80Object8* unkc08;
    u8 unkc0c[0x23B4];
    Battle300D80Object2* unk2fc0;
    s16 unk2fc4;
    s16 unk2fc6;
    s32 unk2fc8;
    u8 unk2fcc[0x44];
    float unk3010;
    float unk3014;
    float unk3018;
    u8 unk301c[0x4];
    u8 unk3020;
    bool unk3021;
    s8 unk3022;
};

struct Battle300D80Object2
{
    u8 unk00[0x50];
    LibEntryManager* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    u8 unk90[544];
    FieldVec4A unk2b0;
    u8 unk2c0[0xA0];
    s32 unk360;
    u8 unk364[0x3E];
    s8 unk3a2;
    u8 unk3a3[0x6];
    s8 unk3a9;
    u8 unk3aa[0xB6];
    FieldVec4A unk460;
    u8 unk470[0x5];
    s8 unk475;
    s8 unk476;
};

struct Battle300D80Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x174];
    float unk698;
};

struct Battle300D80Object4Bits20e
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

class Battle300D80Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);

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

    u8 unk04[0x8C];
    u8 unk90[192];
    u8 unk150[190];
    union
    {
    u8 unk20e;
    Battle300D80Object4Bits20e unk20e_bits;
    };
};

struct Battle300D80Object5
{
    u8 unk00[0x78];
    Battle300D80Object3* unk78[1];
};

struct Battle300D80Object8
{
    u8 unk00[0x21];
    u8 unk21;
};

void battle_set_part_frame(BattlePartSet* object, float value);

float func_004CE4C0(void* object0, const void* object1);

/**
 * @brief Gets the height of a target.
 * @param target The target.
 * @return The height.
 */
static inline float get_height(const Battle300D80Object3* target)
{
    return target->unk698;
}

/**
 * @brief Gets the radius of a target.
 * @param target The target.
 * @return The radius.
 */
static inline float get_radius(const Battle300D80Object3* target)
{
    return target->unk520;
}

/**
 * @brief Run a heavy attack: vanish, dash past the target as a glow and appear again. After a hit she may dive at
 *        another opponent within 600.
 * @param self Enemy that acts.
 */
void update_enemy_nel_dash_attack(Battle300D80Object6* self)
{
    s32 marker;
    FieldVec4A position2;
    FieldVec4A direction;
    FieldVec4A direction2;
    FieldVec4A destination;
    FieldVec4A position3;
    FieldVec4A destination2;
    FieldVec4A direction3;
    FieldVec4A angles;
    FieldVec4A destination3;
    FieldVec4A angles2;
    FieldVec4A turn;
    FieldVec4A position4;
    FieldVec4A current_position;
    FieldVec4A velocity;
    s32 section;

    switch (self->unk570)
    {
    case 0:
        if (get_motion_marker((BattlePartSet*)self->unk1f0, (float*)&marker))
        {
            set_motion_hold((BattlePartSet*)self->unk1f0, 1);
            self->unk570++;
        }

        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 52.0f))
        {
            battle_actor_turn_to_actor((BattleActor*)self, (BattleActor*)self->unkb88, 0.2f);
            self->unk570++;
            return;
        }

        break;
    case 2:
        if (is_motion_held((BattlePartSet*)self->unk1f0))
        {
            if (g_battle->status->phase >= 5)
            {
                set_motion_hold((BattlePartSet*)self->unk1f0, 0);
                resume_motion((BattlePartSet*)self->unk1f0);
                skip_motion_movement((BattlePartSet*)self->unk1f0);
                battle_set_part_frame((BattlePartSet*)self->unk1f0, 82.0f);
                self->unk570 = 100;
                return;
            }

            set_motion_hold((BattlePartSet*)self->unk1f0, 0);
            resume_motion((BattlePartSet*)self->unk1f0);
            skip_motion_movement((BattlePartSet*)self->unk1f0);
            self->unk570++;
            self->unk3020 = 0;
            self->unk3021 = 0;

            if (self->unk561 == 6)
            {
                self->unk3010 = 16.0f;
                self->unk3014 = 22.0f;
                self->unk3018 = 38.0f;
                section = 0;
            }
            else
            {
                section = 1;
                self->unk3010 = 32.0f;
                self->unk3014 = 32.0f;
                self->unk3018 = 60.0f;
            }

            loop_motion_section((BattleActor*)self, section, 2, 2, 0);
            create_enemy_nel_dash_glow((Battle300AE0Object3*)self);
            Battle300D80Object2* dash_effect = self->unk2fc0;

            if (dash_effect != 0)
            {
                position2 = dash_effect->unk60;
                direction = dash_effect->unk2b0;
                position2.x += 30.0f * direction.x;
                position2.z += 30.0f * direction.z;
                dash_effect->unk60 = position2;
                direction.x *= 50.0f;
                direction.y *= 50.0f;
                direction.z *= 50.0f;
                dash_effect->unk460 = direction;
                dash_effect->unk475 = 1;
                lib_scene_set_hidden(dash_effect->unk50, true);
                return;
            }
        }

        break;
    case 3:
        Battle300D80Object2* dash_effect2 = self->unk2fc0;

        if (dash_effect2 != 0)
        {
            lib_scene_set_hidden(dash_effect2->unk50, false);
        }

        self->unk570++;
    case 4:
        Battle300D80Object3* target_actor = self->unkb88;
        func_004CCBE0(&self->unk90, &direction2);
        destination = self->unk60;
        position3 = target_actor->unk60;
        float radius = self->unk520 + get_radius(target_actor);
        position3.x -= direction2.x * radius;
        position3.y -= 0.65f * get_height(target_actor);
        position3.z -= direction2.z * radius;
        turn_direction_by_yaw_pitch(&destination, &position3, (Battle3AE190Object*)&direction2, 0.034906585f, 0.0f);
        float rate;
        float ratio = D_1B6688 / self->unk3010;
        float dx = position3.x - destination.x;
        float dz = position3.z - destination.z;
        float distance = dx * dx + dz * dz;
        distance = ee_sqrt(distance);
        float step = distance * ratio;
        step = ee_max(step, self->unk3014 * D_1B6688);
        step = ee_min(step, self->unk3018 * D_1B6688);
        float count = step != 0.0f ? distance / step : 0.0f;
        rate = count != 0.0f ? 1.0f / count : 0.0f;
        rate = ee_min(rate, 0.5f);

        destination2 = destination;
        destination.x += direction2.x * step;
        destination.y += rate * (position3.y - destination.y);
        destination.z += direction2.z * step;
        Battle300D80Object2* dash_effect3 = self->unk2fc0;

        if (dash_effect3 != 0)
        {
            bool dash_effect_serial = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2fc6, self->unk2fc4, self->unk2fc8);

            if (dash_effect_serial)
            {
                vu0_subtract_xyz(&direction3, &destination, &destination2);
                func_004CF5E0(&direction3);
                clear_vector((LibVector4*)&angles);
                func_004CEE30(&angles, &direction3, 0.0f);
                dash_effect3->unk2b0 = direction3;
                dash_effect3->unk3a2 = 0;
                func_004CE4C0(dash_effect3->unk90, &angles);
                direction3.x *= 50.0f;
                direction3.y *= 50.0f;
                direction3.z *= 50.0f;
                dash_effect3->unk460 = direction3;
                dash_effect3->unk475 = 1;
            }
        }

        self->unkb88 = 0;
        destination3 = self->unka30;
        self->unka30 = destination;
        self->unk758 = 0;
        u8 is_reachable = find_reachable_place((BattleActor*)self, &destination, 1);
        self->unkb88 = target_actor;
        self->unka30 = destination3;

        if (is_reachable & 0xFF)
        {
            clear_vector((LibVector4*)&angles2);
            func_004CEE30(&angles2, &direction2, 0.0f);
            func_004CE4C0(&turn, &angles2);
            self->unk60 = destination;
            self->unk90 = turn;
            Battle300D80Object4* emitter = self->unk58;
            emitter->func_slot20((s32)&destination);
            emitter->func_slot60();
            emitter->unk20e_bits.bit0 = 1;
            emitter->unk20e_bits.bit1 = 0;
            ee_transpose_matrix(emitter->unk150, emitter->unk90);

            if (self->unk3021)
            {
                direction2.x *= -5.0f;
                direction2.y = -2.5f;
                direction2.z *= -5.0f;
                knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&direction2, 0, 1);
                stop_motion_section_loop((ObjAE500*)self);
                battle_set_part_frame((BattlePartSet*)self->unk1f0, 65.0f);
                Battle300D80Object2* dash_effect4 = self->unk2fc0;

                if (dash_effect4 != 0)
                {
                    bool dash_effect_serial2 =
                        battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2fc6, self->unk2fc4, self->unk2fc8);

                    if (dash_effect_serial2)
                    {
                        dash_effect4->unk3a9 = 1;
                        dash_effect4->unk360 = 0x3D124925;
                        dash_effect4->unk476 = 1;
                    }

                    self->unk2fc0 = 0;
                    self->unk2fc6 = -1;
                    self->unk2fc4 = -1;
                    self->unk2fc8 = -1;
                }

                if (self->unk3020 != 0)
                {
                    self->unk3020 = 0;
                    self->unk570++;
                }
                else
                {
                    self->unk570 = 100;
                }

                self->unk3021 = 0;
                return;
            }
        }
        else
        {
            direction2.x *= -5.0f;
            direction2.y = -2.5f;
            direction2.z *= -5.0f;
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&direction2, 0, 1);
            stop_motion_section_loop((ObjAE500*)self);
            battle_set_part_frame((BattlePartSet*)self->unk1f0, 65.0f);
            Battle300D80Object2* dash_effect5 = self->unk2fc0;

            if (dash_effect5 != 0)
            {
                bool dash_effect_serial3 = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2fc6, self->unk2fc4, self->unk2fc8);

                if (dash_effect_serial3)
                {
                    dash_effect5->unk3a9 = 1;
                    dash_effect5->unk360 = 0x3D124925;
                    dash_effect5->unk476 = 1;
                }

                self->unk2fc0 = 0;
                self->unk2fc6 = -1;
                self->unk2fc4 = -1;
                self->unk2fc8 = -1;
            }

            self->unk570 = 100;
            return;
        }

        float time = self->unk3010 - D_1B6688;
        self->unk3010 = time;

        if (time <= 0.0f)
        {
            stop_motion_section_loop((ObjAE500*)self);
            battle_set_part_frame((BattlePartSet*)self->unk1f0, 82.0f);
            Battle300D80Object2* dash_effect6 = self->unk2fc0;

            if (dash_effect6 != 0)
            {
                bool dash_effect_serial4 = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2fc6, self->unk2fc4, self->unk2fc8);

                if (dash_effect_serial4)
                {
                    dash_effect6->unk3a9 = 1;
                    dash_effect6->unk360 = 0x3D124925;
                    dash_effect6->unk476 = 1;
                }

                self->unk2fc0 = 0;
                self->unk2fc6 = -1;
                self->unk2fc4 = -1;
                self->unk2fc8 = -1;
            }

            self->unk570 = 100;
            return;
        }

        break;
    case 5:
        if (func_0010C8E0() <= 0.35f)
        {
            Battle300D80Object3* nearest_actor = 0;
            float nearest_distance = 500000.0f;
            float radius2 = self->unk520;
            position4 = self->unk60;
            Battle300D80Object3* target_actor2 = self->unkb88;
            s32 side = battle_get_side((BattleActor*)target_actor2, 0) & 0xFF;
            Battle300D80Object5* characters = (Battle300D80Object5*)g_battle->app->characters;
            s32 index = 0;

            while (index < 0xB)
            {
                Battle300D80Object3* actor = characters->unk78[index];

                if (actor != 0 && (side & 0xFF) == (battle_get_side((BattleActor*)actor, 0) & 0xFF) && actor != target_actor2 &&
                    !battle_actor_is_down((BattleActor*)actor) && !is_out_of_battle((const BattleObjectB84*)actor))
                {
                    const FieldVec4A* position = &actor->unk60;
                    current_position = *position;
                    float distance2 = vector_distance(&position4, &current_position);
                    distance2 -= radius2 + actor->unk520;

                    if (distance2 < nearest_distance)
                    {
                        nearest_distance = distance2;
                        nearest_actor = actor;
                    }
                }

                index++;
            }

            if (nearest_actor != 0 && nearest_distance <= 600.0f)
            {
                float level = (float)(u32)self->unkc08->unk21;

                if (!(0.0625f * self->unkb84->scaled_fury < level))
                {
                    self->unkb88 = nearest_actor;
                    self->unk561 = 4;
                    battle_actor_set_state((Battle2A0720Object4*)self, 5);
                    u8 flags = self->unk543;
                    self->unk543_bits.slows_in_air = 0;
                    self->func_slot5C(flags);
                    self->func_slot20(self->unk561 * 8 + 40, 0.0f, 0, 0);
                    self->unk55f = 0;
                    func_002709E0((BattleEffectBody*)self, 0, 0);
                    clear_vector((LibVector4*)&velocity);
                    knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&velocity, 0, 1);
                    self->unk570 = 0;
                    self->unk3010 = ee_min(0.033333335f * nearest_distance, 30.0f);
                    self->unk3014 = 25.0f;
                    self->unk3018 = 35.0f;
                    self->unk3022 = 1;
                    return;
                }
            }
        }

        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->func_slot28();
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->func_slot28();
        }

        break;
    }
}

/**
 * @brief Decide whether to use the attack against a group. It takes two opponents within 350 and then an even chance.
 * @param self Enemy that acts.
 * @return Nonzero to use the group attack.
 */
s32 should_enemy_nel_attack_group(BattleEnemyNelActor* self)
{
    FieldVec4A position = self->position;
    s32 side = battle_get_side(self->target, 0) & 0xFF;
    s32 index = 0;
    s32 index2 = 0;
    BattleCharacterManager* characters = g_battle->app->characters;

    do
    {
        void* nearest = characters->actors[0];

        if (nearest != 0 && side == (battle_get_side((BattleActor*)nearest, 0) & 0xFF) && !battle_actor_is_down((BattleActor*)nearest) &&
            !is_out_of_battle((const BattleObjectB84*)nearest) && is_actor_in_range(&position, (BattleActor*)nearest, 350.0f))
        {
            index++;
        }

        index2++;
        characters = (BattleCharacterManager*)((u8*)characters + 4);
    } while (index2 < 0xB);

    if (index >= 2 && resident_random_fraction() <= 0.5f)
    {
        return 1;
    }

    return 0;
}

class Battle301A20Object5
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

    virtual void func_slot84(u8 value0);

    u8 unk04[0x4C];
    s32 unk50;
    u8 unk54[0x4];
    Battle301A20Object3* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x150];
    u8 unk1f0[816];
    float unk520;
    u8 unk524[0x3B];
    s8 unk55f;
    u8 unk560[0x10];
    u8 unk570;
    u8 unk571[0x1E7];
    float unk758;
    u8 unk75c[0x2D4];
    FieldVec4A unka30;
    u8 unka40[0x7C];
    float unkabc;
    u8 unkac0[0xC8];
    BattleActor* unkb88;
    u8 unkb8c[0x134];
    u8 unkcc0[8972];
    Battle301A20Object* unk2fcc;
    s16 unk2fd0;
    s16 unk2fd2;
    s32 unk2fd4;
    u8 unk2fd8[0x38];
    float unk3010;
    float unk3014;
    float unk3018;
    u8 unk301c[0x6];
    u8 unk3022;
};

struct Battle301A20Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    Battle301A20Object5* unk20;
    BattleActor* unk24;
    s16 unk28;
    s16 unk2a;
    s32 unk2c;
    s8 unk30;
    u8 unk31[0xF];
};

struct Battle301A20Object
{
    u8 unk00[0x1F0];
    u8 unk1f0[368];
    s32 unk360;
    u8 unk364[0x41];
    s8 unk3a5;
    s8 unk3a6;
    s8 unk3a7;
    u8 unk3a8[0x1];
    s8 unk3a9;
};

struct Battle301A20Object3Bits20e
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

class Battle301A20Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);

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

    u8 unk04[0x8C];
    u8 unk90[192];
    u8 unk150[190];
    union
    {
    u8 unk20e;
    Battle301A20Object3Bits20e unk20e_bits;
    };
};

void battle_set_part_frame(BattlePartSet* object, float value);

float func_004CE4C0(void* object0, const void* object1);

/**
 * @brief Run the dive attack: jump up and come down on the target. When it does not follow another attack she walks up
 *        first.
 * @param self Enemy that acts.
 */
void update_enemy_nel_dive_attack(Battle301A20Object5* self)
{
    s32 marker;
    s32 marker2;
    FieldVec4A position;
    FieldVec4A position2;
    Battle301A20Object6 settings;
    FieldVec4A destination;
    FieldVec4A direction;
    FieldVec4A destination2;
    FieldVec4A direction2;
    FieldVec4A destination3;
    FieldVec4A position3;
    FieldVec4A destination4;
    FieldVec4A angles;
    FieldVec4A turn;

    switch (self->unk570)
    {
    case 0:
        if (self->unk3022 == 0)
        {
            position = self->unkb88->position;
            position.y = 0.0f;
            position2 = self->unk60;
            position2.y = 0.0f;
            float radius = self->unkb88->radius;
            float own_radius = self->unk520;
            float distance = vector_distance(&position2, &position) - (radius + own_radius);
            u8 motion_kind;

            if (distance < 120.0f)
            {
                motion_kind = 0;
            }
            else if (distance < 350.0f)
            {
                motion_kind = 1;
            }
            else
            {
                motion_kind = 2;
            }

            clear_vector((LibVector4*)&self->unka30);
            self->unkabc = 8.0f + 3.0f * func_0010C8E0();
            self->func_slot84(motion_kind);
            start_path_to_destination((BattleEnemyActor*)self);
            battle_actor_set_state((Battle2A0720Object4*)self, 1);
            self->unk55f = 5;
            return;
        }

        settings.unk00 = (s32)self->unkcc0;
        settings.unk1c = 0;
        settings.unk04 = 0x18;
        settings.unk18 = 0;
        settings.unk08 = 0x19;
        settings.unk10 = 0;
        settings.unk0c = (s32)&self->unk60;
        settings.unk30 = 0;
        settings.unk14 = (s32)&self->unk90;
        settings.unk18 = self->unk50;
        settings.unk20 = self;
        settings.unk24 = self->unkb88;
        Battle301A20Object* effect = (Battle301A20Object*)create_effect_from_settings((Battle3AC3F0Object5*)&settings);

        if (effect != 0)
        {
            set_motion_hold((BattlePartSet*)effect->unk1f0, 1);
            effect->unk3a5 = 1;
            effect->unk3a6 = 1;
            effect->unk3a7 = 0;
            self->unk2fd2 = settings.unk2a;
            self->unk2fd0 = settings.unk28;
            self->unk2fd4 = settings.unk2c;
        }

        self->unk2fcc = effect;
        self->unk570++;
        break;
    case 1:
        if (get_motion_marker((BattlePartSet*)self->unk1f0, (float*)&marker))
        {
            battle_actor_turn_to_actor((BattleActor*)self, self->unkb88, 0.1f);
            self->unk570++;
        }

        break;
    case 2:
        destination = self->unk60;
        func_004CCBE0(&self->unk90, &direction);
        destination.x -= direction.x * D_1B6688;
        destination.y -= 15.0f * D_1B6688;
        destination.z -= direction.z * D_1B6688;
        BattleActor* target_actor = self->unkb88;
        self->unkb88 = 0;
        destination2 = self->unka30;
        self->unka30 = destination;
        self->unk758 = 0.0f;
        u8 is_reachable = find_reachable_place((BattleActor*)self, &destination, 1);
        self->unkb88 = target_actor;
        self->unka30 = destination2;

        if (is_reachable & 0xFF)
        {
            self->unk60 = destination;
            Battle301A20Object3* emitter = self->unk58;
            emitter->func_slot20((s32)&destination);
            emitter->func_slot60();
            emitter->unk20e_bits.bit0 = 1;
            emitter->unk20e_bits.bit1 = 0;
            ee_transpose_matrix(emitter->unk150, emitter->unk90);

            if (get_motion_marker((BattlePartSet*)self->unk1f0, (float*)&marker2))
            {
                set_motion_repeat((BattlePartSet*)self->unk1f0, 1);
                self->unk570++;
                return;
            }
        }
        else
        {
            battle_set_part_frame((BattlePartSet*)self->unk1f0, 20.0f);
            set_motion_repeat((BattlePartSet*)self->unk1f0, 1);
            self->unk570++;
            return;
        }

        break;
    case 3:
        BattleActor* target_actor2 = self->unkb88;
        func_004CCBE0(&self->unk90, &direction2);
        destination3 = self->unk60;
        position3 = target_actor2->position;
        float radius = target_actor2->radius;
        float reach = 25.0f + (self->unk520 + radius);
        position3.x -= direction2.x * reach;
        float height = target_actor2->height;
        position3.y -= 0.1f * height;
        position3.z -= direction2.z * reach;
        turn_direction_by_yaw_pitch(&destination3, &position3, (Battle3AE190Object*)&direction2, 0.03926991f, 0.0f);
        float rate = D_1B6688 / self->unk3010;
        float offset_x = position3.x - destination3.x;
        float offset_z = position3.z - destination3.z;
        float distance_squared = offset_x * offset_x + offset_z * offset_z;
        distance_squared = ee_sqrt(distance_squared);
        float inverse;
        float step = distance_squared * rate;
        step = ee_max(step, self->unk3014);
        step = ee_min(step, self->unk3018);
        step *= D_1B6688;
        inverse = 1.0f / (distance_squared / step);
        inverse = ee_min(inverse, 0.5f);
        destination3.x += direction2.x * step;
        destination3.y += inverse * (position3.y - destination3.y);
        destination3.z += direction2.z * step;
        self->unkb88 = 0;
        destination4 = self->unka30;
        self->unka30 = destination3;
        self->unk758 = 0.0f;
        u8 is_reachable2 = find_reachable_place((BattleActor*)self, &destination3, 1);
        self->unkb88 = target_actor2;
        bool motion_kind = 0;
        self->unka30 = destination4;

        if (is_reachable2 & 0xFF)
        {
            clear_vector((LibVector4*)&angles);
            func_004CEE30(&angles, &direction2, 0.0f);
            func_004CE4C0(&turn, &angles);
            self->unk60 = destination3;
            self->unk90 = turn;
            Battle301A20Object3* effect = self->unk58;
            effect->func_slot20((s32)&destination3);
            effect->func_slot60();
            effect->unk20e_bits.bit0 = 1;
            effect->unk20e_bits.bit1 = 0;
            ee_transpose_matrix(effect->unk150, effect->unk90);

            if (test_attack_hits((Battle2916B0Object4*)self))
            {
                motion_kind = 1;
            }
        }
        else
        {
            motion_kind = 1;
        }

        float distance = self->unk3010 - D_1B6688;
        self->unk3010 = distance;

        if (distance <= 0.0f)
        {
            motion_kind = 1;
        }

        if (motion_kind)
        {
            stop_motion_section_loop((ObjAE500*)self);
            set_motion_repeat((BattlePartSet*)self->unk1f0, 0);
            battle_set_part_frame((BattlePartSet*)self->unk1f0, 29.0f);
            Battle301A20Object* target_actor = self->unk2fcc;

            if (target_actor != 0)
            {
                bool dive_effect_serial = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2fd2, self->unk2fd0, self->unk2fd4);

                if (dive_effect_serial)
                {
                    set_motion_hold((BattlePartSet*)target_actor->unk1f0, 0);
                    resume_motion((BattlePartSet*)target_actor->unk1f0);
                    target_actor->unk3a9 = 1;
                    target_actor->unk360 = 0x3D124925;
                }

                self->unk2fcc = 0;
                self->unk2fd2 = -1;
                self->unk2fd0 = -1;
                self->unk2fd4 = -1;
            }

            self->unk570++;
        }

        break;
    }
}

struct Battle3021A0Object3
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
    BattleEnemyNelActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    u8 unk38[0x8];
};

/**
 * @brief Run the attack against a group: create a hit area on the ground below her hand. When there is no group she
 *        walks up for another attack instead.
 * @param self Enemy that acts.
 */
void update_enemy_nel_group_attack(BattleEnemyNelActor* self)
{
    Battle3021A0Object3 settings;
    FieldVec4A node_position;
    s32 step = self->action_step;

    switch (step)
    {
    case 0:
        if (should_enemy_nel_attack_group(self) == 0)
        {
            clear_vector((LibVector4*)&self->destination);
            self->unkabc = 8.0f + 3.0f * resident_random_fraction();
            self->set_action(1);
            start_path_to_destination(self);
            battle_actor_set_state((Battle2A0720Object4*)self, 1);
            self->next_state = 5;
            return;
        }

        self->action_step++;
        break;
    case 1:
        if (!(battle_get_part_frame(&self->part_set) < 36.0f))
        {
            self->action_step++;
        }

        break;
    case 2:
        self->action_step = step + 1;
        settings.unk20 = 0;
        s32 records = (s32)&self->effect_records;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk00 = records;
        settings.unk04 = 0x1A;
        settings.unk08 = 0x1C;
        settings.unk0c = 0x1B;
        LibTransform* joint = (LibTransform*)self->control_joint2;

        if (!joint->matrix_ready)
        {
            joint->update_transform_matrix();
        }

        node_position.x = joint->transform.m[0][3];
        node_position.y = joint->transform.m[1][3];
        node_position.z = joint->transform.m[2][3];
        node_position.w = 1.0f;
        node_position.y = get_ground_height(&node_position);
        settings.unk10 = (s32)&node_position;
        settings.unk18 = (s32)&self->rotation;
        settings.unk24 = self;
        settings.unk28 = (s32)self->target;
        settings.unk2c = 1;
        settings.unk30 = self->action;
        settings.unk34 = 20.0f;
        void* attack = (void*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            add_attack_window((Battle3C8390Object2*)attack, 4, 2.0f, 14.0f);
            resident_sound_play_at(g_sound, 440, self->sound_emitter, 0, 0, 0x7F, 0);
        }

        break;
    }
}

void battle_set_part_frame(BattlePartSet* object, float value);

/**
 * @brief Run the light attack for the far distance: slide forward and raise dust.
 * @param self Enemy that acts.
 */
void update_enemy_nel_slide_attack(BattleEnemyNelActor* self)
{
    FieldVec4A direction;
    s32 marker;

    switch (self->action_step)
    {
    case 0:
        if (!get_motion_marker(&self->part_set, (float*)&marker))
        {
            return;
        }

        self->action_step++;
        func_004CCBE0(&self->rotation, &direction);
        direction.y = 0.0f;
        direction.x *= 40.0f;
        direction.z *= 40.0f;
        knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&direction, 0, 1);
        battle_set_part_frame(&self->part_set, 26.0f);
        return;
    case 1:
        if (battle_get_part_frame(&self->part_set) <= 50.0f)
        {
            func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)&self->position, 2, self->radius);
            return;
        }

        self->action_step++;
        break;
    }
}

class Battle3024F0Object8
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

    virtual void func_slot5C(s32 value0);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[816];
    float unk520;
    u8 unk524[0x1F];
    union
    {
    u8 unk543;
    BattleFlagBits unk543_bits;
    };
    u8 unk544[0x1B];
    s8 unk55f;
    u8 unk560[0x1];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    s8 unk571;
    u8 unk572[0x612];
    LibCharacterRecord* unkb84;
    BattleActor* unkb88;
    u8 unkb8c[0x6C];
    Battle3024F0Object3* unkbf8[6];
    Battle3024F0Object7* unkc10;
    u8 unkc14[0x23FC];
    float unk3010;
    float unk3014;
    float unk3018;
    u8 unk301c[0x4];
    u8 unk3020;
    s8 unk3021;
};

struct Battle3024F0Object
{
    u8 unk00[0xBF8];
    Battle3024F0Object2* unkbf8;
};

struct Battle3024F0Object2
{
    u8 unk00[0xF];
    s8 unk0f;
    u8 unk10[0xC];
    s16 unk1c;
    s16 unk1e;
};

struct Battle3024F0Object3
{
    u8 unk00[0xF];
    u8 unk0f;
    u8 unk10[0xC];
    s16 unk1c;
    s16 unk1e;
};

struct Battle3024F0Object7
{
    u8 unk00[0x21];
    u8 unk21;
};

void battle_set_part_frame(BattlePartSet* object, float value);

/**
 * @brief Run the light attack for the close distance. She switches to the group attack when it pays, and after a hit
 *        she may dash at the next opponent.
 * @param self Enemy that acts.
 */
void update_enemy_nel_close_light_attack(Battle3024F0Object8* self)
{
    FieldVec4A position;
    FieldVec4A position2;
    FieldVec4A distance_vector;

    switch (self->unk570)
    {
    case 0:
        if (should_enemy_nel_attack_group((BattleEnemyNelActor*)((s32)self)) != 0)
        {
            self->unk561 = 3;
            battle_actor_set_state((Battle2A0720Object4*)self, 5);
            u8 flags = self->unk543;
            self->unk543_bits.slows_in_air = 0;
            self->func_slot5C(flags);
            self->func_slot20(self->unk561 * 8 + 40, 0.0f, 0, 0);
            self->unk55f = 0;
            func_002709E0((BattleEffectBody*)self, 0, 0);
            return;
        }

        self->unk3020 = 0;
        self->unk3021 = 0;
        Battle3024F0Object* action_entry = (Battle3024F0Object*)(self->unk561 * 4);
        action_entry = (Battle3024F0Object*)((s32)action_entry + (s32)self);
        Battle3024F0Object2* action_data = action_entry->unkbf8;
        action_data->unk0f = 0;
        action_data->unk1c = 0xC;
        action_data->unk1e = 0x23;
        self->unk570++;
        break;
    case 1:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 30.0f))
        {
            Battle3024F0Object3* action_data2 = self->unkbf8[self->unk561];
            action_data2->unk0f = 0xFF;
            action_data2->unk1c = 50;
            action_data2->unk1e = 20;
            self->unk570++;
        }

        break;
    case 2:
        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 50.0f))
        {
            self->unk570++;

            if (self->unk3020 != 0 && func_0010C8E0() <= 0.35f)
            {
                BattleActor* actor = 0;
                float nearest_distance = 500000.0f;
                float radius = self->unk520;
                position = self->unk60;
                BattleActor* target_actor = self->unkb88;
                s32 side = battle_get_side(target_actor, 0) & 0xFF;
                BattleCharacterManager* characters = g_battle->app->characters;
                s32 index = 0;

                while (index < 0xB)
                {
                    BattleActor* actor2 = characters->actors[index];

                    if (actor2 != 0 && (side & 0xFF) == (battle_get_side(actor2, 0) & 0xFF) && actor2 != target_actor && !battle_actor_is_down(actor2) &&
                        !is_out_of_battle((const BattleObjectB84*)actor2))
                    {
                        position2 = actor2->position;
                        vu0_distance_xyz(&position, &distance_vector, &position2);
                        float distance = distance_vector.x;
                        distance -= radius + actor2->radius;

                        if (distance < nearest_distance)
                        {
                            nearest_distance = distance;
                            actor = actor2;
                        }
                    }

                    index++;
                }

                if (nearest_distance <= 600.0f)
                {
                    Battle3024F0Object7* dash_action = self->unkc10;

                    if (!(0.0625f * self->unkb84->scaled_fury < (float)(u32)dash_action->unk21))
                    {
                        self->unk561 = 6;
                        self->unkb88 = actor;
                        battle_actor_set_state((Battle2A0720Object4*)self, 5);
                        u8 flags2 = self->unk543;
                        self->unk543_bits.slows_in_air = 0;
                        self->func_slot5C(flags2);
                        self->func_slot20(self->unk561 * 8 + 40, 0.0f, 0, 0);
                        self->unk55f = 0;
                        skip_motion_movement((BattlePartSet*)self->unk1f0);
                        battle_set_part_frame((BattlePartSet*)self->unk1f0, 31.0f);
                        func_002709E0((BattleEffectBody*)self, 1, 0);
                        self->unk3020 = 0;
                        self->unk3021 = 0;
                        set_motion_hold((BattlePartSet*)self->unk1f0, 1);
                        self->unk570 = 1;
                        self->unk571 = 0;
                        self->unk3010 = 16.0f;
                        self->unk3014 = 20.0f;
                        self->unk3018 = 35.0f;
                    }
                }
            }
        }

        break;
    }
}

class Battle302960Object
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

    virtual void func_slot5C(s32 value0);

    u8 unk04[0x53F];
    union
    {
    u8 unk543;
    BattleFlagBits unk543_bits;
    };
    u8 unk544[0x1B];
    s8 unk55f;
    u8 unk560[0x1];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
};

/** @brief Run the current attack. */
void BattleEnemyNelActor::update_attack()
{
    Battle302960Object* self = (Battle302960Object*)this;

    switch (self->unk561)
    {
    case 0:
        update_enemy_nel_close_light_attack((Battle3024F0Object8*)self);
        break;
    case 1:
        if (self->unk570 == 0)
        {
            if (should_enemy_nel_attack_group((BattleEnemyNelActor*)self) != 0 || resident_random_fraction() <= 0.15f)
            {
                self->unk561 = 3;
                battle_actor_set_state((Battle2A0720Object4*)self, 5);
                s32 flags = self->unk543;
                self->unk543_bits.slows_in_air = 0;
                self->func_slot5C(flags);
                self->func_slot20(self->unk561 * 8 + 40, 0.0f, 0, 0);
                self->unk55f = 0;
                func_002709E0((BattleEffectBody*)self, 0, 0);
            }
            else
            {
                self->unk570++;
            }
        }

        break;
    case 2:
        update_enemy_nel_slide_attack((BattleEnemyNelActor*)self);
        break;
    case 3:
        update_enemy_nel_group_attack((BattleEnemyNelActor*)self);
        break;
    case 4:
        update_enemy_nel_dive_attack((Battle301A20Object5*)self);
        break;
    case 7:
    case 6:
        update_enemy_nel_dash_attack((Battle300D80Object6*)self);
        return;
    }

    ((BattleEnemyActor*)self)->BattleEnemyActor::update_attack();
}

struct Battle302AE0Object2
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle302AE0Object3
{
    u8 unk00[0x1F0];
    u8 unk1f0[368];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

/**
 * @brief Clean up the dash glow and the running skill or attack when the state changes.
 * @param new_state State the enemy enters.
 * @param previous_state State the enemy leaves.
 */
void BattleEnemyNelActor::on_state_change(u8 new_state, u8 previous_state)
{
    Battle300D80Object2* dash_effect = this->dash_effect;

    if (dash_effect != 0)
    {
        bool dash_effect_serial =
            battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, dash_effect_pool, dash_effect_slot, this->dash_effect_serial);

        if (dash_effect_serial)
        {
            dash_effect->unk3a9 = 1;
            dash_effect->unk360 = 0x3D124925;
            dash_effect->unk476 = 1;
        }

        this->dash_effect = 0;
        dash_effect_pool = -1;
        dash_effect_slot = -1;
        this->dash_effect_serial = -1;
    }

    u8 action = this->action;
    s32 new_state2 = new_state;

    if (action >= 0x12 && (new_state2 == 6 || new_state2 == 7 || new_state2 == 0x10))
    {
        switch (action)
        {
        case 20:
            if (g_battle->status->phase <= 5 && unk3010 < 0.0f)
            {
                Battle302AE0Object2* skill_effect = (Battle302AE0Object2*)this->skill_effect.object;

                if (skill_effect != 0)
                {
                    bool is_loaded = this->skill_effect.is_registered();

                    if (is_loaded)
                    {
                        skill_effect->unk3a9 = 1;
                        skill_effect->unk360 = 0x3D124925;
                    }

                    this->skill_effect.object = 0;
                    this->skill_effect.pool = -1;
                    this->skill_effect.slot = -1;
                    this->skill_effect.serial = -1;
                }

                void* sequencer = this->sequencer;

                if (sequencer != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
                    this->sequencer = 0;
                }
            }

            break;
        case 0x15:
            stop_enemy_nel_divine_wrath(this);
            break;
        }
    }

    if (previous_state == 5)
    {
        Battle302AE0Object3* dive_effect = this->dive_effect;

        if (dive_effect != 0)
        {
            bool dive_effect_serial =
                battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, dive_effect_pool, dive_effect_slot, this->dive_effect_serial);

            if (dive_effect_serial)
            {
                set_motion_hold((BattlePartSet*)dive_effect->unk1f0, 0);
                resume_motion((BattlePartSet*)dive_effect->unk1f0);
                dive_effect->unk3a9 = 1;
                dive_effect->unk360 = 0x3D124925;
            }

            this->dive_effect = 0;
            dive_effect_pool = -1;
            dive_effect_slot = -1;
            this->dive_effect_serial = -1;
        }
    }

    is_chained_dive = 0;
    reset_enemy_plan_on_state_change(this, new_state, previous_state);
}

/** @brief Create the actor with empty effect handles. */
BattleEnemyNelActor::BattleEnemyNelActor()
{
    skill_effect.object = 0;
    skill_effect.slot = -1;
    skill_effect.pool = -1;
    skill_effect.serial = -1;
    struck_actor.object = 0;
    struck_actor.slot = -1;
    struck_actor.pool = -1;
    struck_actor.serial = -1;
    unk2fa8.object = 0;
    unk2fa8.slot = -1;
    unk2fa8.pool = -1;
    unk2fa8.serial = -1;
    unk2fb4.object = 0;
    unk2fb4.slot = -1;
    unk2fb4.pool = -1;
    unk2fb4.serial = -1;
    dash_effect = 0;
    dive_effect = 0;
    lightning_flight = 0;
    guillotine_flight = 0;
    is_chained_dive = 0;
}
