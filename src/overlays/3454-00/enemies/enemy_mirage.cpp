#include "overlays/3454-00/enemies/enemy_mirage.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/effects/root_particle_object.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/mirage_blazing_cannon.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleEffect;
struct BattleIndexedData;

class BattleEnemyActor;
class BattleEnemyMirageActor;
struct BattlePartSet;
struct IndexedRecordTableOwnertext_003C1A40;
struct Obj27E060;

struct Battle243E00Object2;
struct Battle243E90Object3;
class Battle2A0720Object4;
class Battle2F6F40Object14;
struct Battle2F6F40Object16;
class Battle2F6F40Object3;
struct Battle2F6F40Object4;
struct Battle2F8070Object2;
struct Battle2F8B70Object4;
struct Battle39DE90Object;
struct Battle3AC3F0Object5;
struct Battle3AC5F0Object5;
struct Battle3BCBE0Object2;
struct Battle3BCBE0Object3;
struct Battle3C8150Object2;
struct Battle3C9A30Object;
struct Battle3C9A30Object2;
struct BattleObjectB84;

extern u8 D_3E3730[];
extern float D_3E37EC[];
extern u8 D_3E38B8[];

float func_004CCBE0(void* object0, void* object1);

struct Battle2F6DB0Object2
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    BattleEnemyMirageActor* unk20;
    BattleEnemyMirageActor* unk24;
    u8 unk28[0x8];
    s8 unk30;
    u8 unk31[0xF];
};

struct Battle2F6DB0Object
{
    FieldVec4A unk00;
};

/**
 * @brief Show the burst of Blazing Cannon at a place, once per use of the skill. Without a hit so far the place is 60
 *        in front of her feet.
 * @param place Position of the burst.
 */
void BattleEnemyMirageActor::func_slot30(void* place)
{
    Battle2F6DB0Object2 settings;
    FieldVec4A position;
    FieldVec4A direction;

    if (action == 0x15 && g_battle->status->phase <= 5 && battle_get_part_frame((BattlePartSet*)part_set.parts) < 120.0f && action_counter2 == 0)
    {
        settings.unk1c = 0;
        settings.unk18 = 0;
        settings.unk10 = 0;
        settings.unk14 = 0;
        settings.unk00 = (s32)this + 0xCC0;
        settings.unk04 = 0x2D;
        settings.unk08 = 0x2E;
        settings.unk30 = 0;

        if (action_counter3 != 0)
        {
            position = ((Battle2F6DB0Object*)place)->unk00;
        }
        else
        {
            position = this->position;
            func_004CCBE0(&rotation, &direction);
            position.x += 60.0f * direction.x;
            position.y -= 0.6f * height;
            position.z += 60.0f * direction.z;
            action_counter3++;
        }

        settings.unk0c = (s32)&position;
        settings.unk14 = (s32)&rotation;
        settings.unk20 = this;
        settings.unk24 = this;
        create_effect_from_settings((Battle3AC3F0Object5*)&settings);
        action_counter2 = 1;
    }
}

/**
 * @brief Remember that an attack did damage, and whether it was the target that was hit.
 * @param hit_actor Actor that was hit.
 */
void BattleEnemyMirageActor::record_damage_dealt(void* hit_actor, s32, s32, s32, s32, u8)
{
    has_hit = 1;

    if ((u32)hit_actor == (u32)target)
    {
        has_hit_target = 1;
    }
}

class Battle2F6F40Object3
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

    virtual u8 func_slot50(s32 value0, s32 value1, s32 value2);

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C(s32 value0, s32 value1);

    u8 unk04[0xCC];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x105];
    s8 unk1dd;
};

struct Battle2F6F40Object4
{
    u8 unk00[0x78];
    s32 unk78[1];
};

struct Battle2F6F40Object12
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
    BattleEnemyMirageActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

struct Battle2F6F40Object8
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
};

extern Battle2F6F40Object8 D_3E37A0[];

extern Battle2F6F40Object8 D_3E37D0[];

class Battle2F6F40Object9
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
    u8 unk90[352];
    u8 unk1f0[160];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    float unk29c;
    u8 unk2a0[0x8];
    s32 unk2a8;
    u8 unk2ac[0x4];
    FieldVec4A unk2b0;
    u8 unk2c0[0x74];
    s32 unk334;
    BattleEnemyMirageActor* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x18];
    s32 unk378;
    float unk37c;
    s32 unk380;
    u8 unk384[0x8];
    s32 unk38c;
    u8 unk390[0x8];
    u8 unk398;
    u8 unk399[0x1];
    s8 unk39a;
    u8 unk39b[0x7];
    s8 unk3a2;
    u8 unk3a3[0xBD];
    FieldVec4A unk460;
    u8 unk470[0x85];
    s8 unk4f5;
    s8 unk4f6;
    u8 unk4f7[0x9];
    s32 unk500;
};

class Battle2F6F40Object10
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

struct Battle2F6F40Object13
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
};

class Battle2F6F40Object14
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

struct Battle2F6F40Object16
{
    u8 unk00[0x29];
    u8 unk29;
};

s32 func_00100AC0(u32 value0, s32 value1);

void battle_set_part_frame(BattlePartSet* object, float value);

float func_004CE4C0(void* object0, const void* object1);

/**
 * @brief Run Blazing Cannon: rush at the target, strike what stands in the way several times, then shoot from both
 *        hands. The shots repeat while they hit and the fury lasts.
 */
void BattleEnemyMirageActor::update_skill_4()
{
    FieldVec4A direction3;
    FieldVec4A velocity;
    FieldVec4A direction4;
    FieldVec4A angles;
    FieldVec4A velocity2;
    FieldVec4A position;
    FieldVec4A front_position;
    FieldVec4A last_rush_position;
    FieldVec4A velocity3;
    Battle2F6F40Object12 settings;
    FieldVec4A direction5;
    FieldVec4A direction6;
    Battle2F6F40Object13 homing;
    FieldVec4A flight_speed;
    FieldVec4A node_position;
    FieldVec4A direction7;
    FieldVec4A angles2;
    s32 blow;
    s32 blow2;
    Battle2F6F40Object14* joint;

    switch (action_step)
    {
    case 0:
        set_motion_hold((BattlePartSet*)part_set.parts, 1);
        action_step++;
        BattleSequencer* sequencer = this->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            this->sequencer = 0;
        }

        this->sequencer = (BattleSequencer*)(s32)battle_start_sequencer(this, (void*)battle_get_indexed_entry(&effect_records, (s32)0x33));
        break;
    case 1:
        if (is_motion_held((BattlePartSet*)part_set.parts))
        {
            Battle2F6F40Object3* memory = (Battle2F6F40Object3*)func_00100AC0(0x240, 0);

            if (memory != 0)
            {
                memory = (Battle2F6F40Object3*)(s32)func_0039DE90((Battle39DE90Object*)memory);
            }

            Battle2F6F40Object3* effect = memory;

            if (effect != 0)
            {
                bool has_failed = 1;
                u8 is_loaded = effect->func_slot50(battle_get_indexed_entry(&effect_records, (s32)0x2C), 0, 0);

                if (is_loaded)
                {
                    void* effects = g_battle->app->effects;
                    s32 slot = battle_add_effect((Battle243E90Object3*)effects, effect, (s32)1, (s32)2);

                    if (slot >= 0)
                    {
                        effect->unkd0 = 2;
                        effect->unkd4 = slot;
                        has_failed = 0;
                        this->skill_effect.pool = 2;
                        this->skill_effect.slot = slot;
                        this->skill_effect.serial = battle_get_effect_serial((Battle243E00Object2*)effects, (s32)2, slot);
                    }
                }

                if (has_failed)
                {
                    effect->func_slot10();
                    effect = 0;
                    func_00121FE0(0);
                }
            }

            this->skill_effect.object = (BattleEffect*)effect;
            skip_motion_movement((BattlePartSet*)part_set.parts);
            battle_set_part_frame((BattlePartSet*)part_set.parts, (float)52.0f);
            set_motion_hold((BattlePartSet*)part_set.parts, 0);
            resume_motion((BattlePartSet*)part_set.parts);
            set_motion_repeat((BattlePartSet*)part_set.parts, 1);
            this->rush_speed = 32.0f;
            this->turn_limit = 0.10471976f;
            rush_time = 0.0f;
            func_004CCBE0(&rotation, &direction3);
            vu0_scale_xyz(&velocity, &direction3, 32.0f);
            knock_back_actor((Battle2928D0Object2*)this, (Battle2928D0Object3*)&velocity, (s32)0, (s32)1);
            this->last_rush_position = this->position;
            action_step++;
        }

        break;
    case 2:
        float rush_speed = this->rush_speed;
        rush_speed += 0.6f * D_1B6688;
        rush_speed = ee_min(rush_speed, 40.0f);
        this->rush_speed = rush_speed;
        float turn_limit = this->turn_limit;
        turn_limit += 0.0052359877f * D_1B6688;
        turn_limit = ee_min(turn_limit, 0.43633232f);
        this->turn_limit = turn_limit;
        func_004CCBE0(&rotation, &direction4);
        turn_direction_by_yaw_pitch(&this->position, (void*)((s32)this->target + 0x60), (Battle3AE190Object*)&direction4, turn_limit, (float)0.0f);
        clear_vector((LibVector4*)&angles);
        func_004CEE30(&angles, &direction4, 0.0f);
        func_004CE4C0(&rotation, (const void*)&angles);
        vu0_scale_xyz(&velocity2, &direction4, rush_speed);
        knock_back_actor((Battle2928D0Object2*)this, (Battle2928D0Object3*)&velocity2, (s32)0, (s32)1);
        Battle2F6F40Object3* skill_effect = (Battle2F6F40Object3*)this->skill_effect.object;

        if (skill_effect != 0)
        {
            bool is_loaded2 = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)this->skill_effect.pool, (s32)this->skill_effect.slot,
                                                      this->skill_effect.serial);

            if (is_loaded2)
            {
                skill_effect->func_slot5C((s32) & this->position, 3);
            }
        }

        bool has_ended = 0;
        __int128 whole = *(const __int128*)&this->position;
        *(__int128*)&front_position = whole;
        *(__int128*)&position = whole;
        front_position.x += 150.0f * direction4.x;
        front_position.z += 150.0f * direction4.z;
        bool has_struck = 0;

        if (battle_actor_is_down(this->target) || is_out_of_battle((const BattleObjectB84*)this->target))
        {
            has_ended = 1;
        }
        else
        {
            Battle2F6F40Object4* characters = (Battle2F6F40Object4*)g_battle->app->characters;
            s32 side = battle_get_side(this->target, this) & 0xFF;
            s32 index2 = 0;

            while (index2 < 0xB)
            {
                void* actor = (void*)characters->unk78[index2];

                if (actor != 0 && (side & 0xFF) == (battle_get_side((BattleActor*)actor, this) & 0xFF) && !battle_actor_is_down((BattleActor*)actor) &&
                    !is_out_of_battle((const BattleObjectB84*)actor) && is_actor_in_range(&front_position, (BattleActor*)((s32)actor), 120.0f) != 0)
                {
                    has_ended = 1;
                    struck_actor.object = (BattleActor*)actor;
                    has_struck = 1;
                    break;
                }

                index2++;
            }

            if (!has_ended)
            {
                last_rush_position = this->last_rush_position;
                position.x += direction4.x * rush_speed;
                position.z += direction4.z * rush_speed;
                this->last_rush_position = position;

                if (vector_distance(&last_rush_position, &position) < 15.0f)
                {
                    has_ended = 1;
                }
            }

            if (!has_ended)
            {
                float time = rush_time + D_1B6688;
                rush_time = time;

                if (!(time < 150.0f))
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
                if (g_battle->status->phase <= 5)
                {
                    Battle2F6F40Object3* skill_effect2 = (Battle2F6F40Object3*)this->skill_effect.object;

                    if (skill_effect2 != 0)
                    {
                        bool is_loaded3 = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)this->skill_effect.pool,
                                                                  (s32)this->skill_effect.slot, this->skill_effect.serial);

                        if (is_loaded3)
                        {
                            skill_effect2->unk1dd = 1;
                        }

                        this->skill_effect.object = 0;
                        this->skill_effect.pool = -1;
                        this->skill_effect.slot = -1;
                        this->skill_effect.serial = -1;
                    }
                }
                else
                {
                    this->skill_effect.object = 0;
                }

                battle_set_part_frame((BattlePartSet*)part_set.parts, (float)54.0f);
                BattleSequencer* sequencer2 = this->sequencer;

                if (sequencer2 != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 20);
                    this->sequencer = 0;
                }

                this->sequencer = (BattleSequencer*)(s32)battle_start_sequencer(this, (void*)battle_get_indexed_entry(&effect_records, (s32)0x34));
                settings.unk20 = 0;
                settings.unk00 = (s32)&effect_records;
                settings.unk1c = 0;
                settings.unk04 = 0x26;
                settings.unk14 = 0;
                settings.unk08 = 40;
                settings.unk0c = 0x27;
                settings.unk10 = (s32) & this->position;
                settings.unk18 = (s32)&rotation;
                settings.unk1c = (s32)model;
                settings.unk20 = 5;
                settings.unk24 = this;
                settings.unk28 = (s32)struck_actor.object;
                settings.unk2c = 1;
                settings.unk30 = action;
                settings.unk34 = 10.0f;
                BattleEffect* attack = (BattleEffect*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

                if (attack != 0)
                {
                    attack->shape_follows_node = 1;
                    attack->shape_node = (void*)func_00473390(attack->model, D_3E3870);
                    s32 window = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)16.0f, (float)21.0f);
                    s32 window2 = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)51.0f, (float)60.0f);
                    s32 window3 = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)94.0f, (float)102.0f);
                    s32 window4 = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)192.0f, (float)201.0f);
                    s32 window5 = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)233.0f, (float)251.0f);
                    set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window, 0x17E);
                    set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window2, 0x180);
                    set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window3, 0x17D);
                    set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window4, 0x17D);
                    set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window5, 0x17E);
                    set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window, 55.0f, 0.0f);
                    set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window2, 0.0f, 83.0f);
                    set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window3, 0.0f, 56.0f);
                    set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window4, 0.0f, 36.0f);
                    set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window5, 60.0f, 25.0f);
                    set_attack_windows_down_chance((s32)attack, window2, window5, 0xFF);
                    this->cannon_attack.pool = settings.unk3a;
                    this->cannon_attack.slot = settings.unk38;
                    this->cannon_attack.serial = settings.unk3c;
                }

                this->cannon_attack.object = attack;
            }
            else
            {
                stop_enemy_mirage_blazing_cannon(this);
                battle_actor_set_state((Battle2A0720Object4*)this, (u8)0);
            }

            action_step++;
            action_counter2 = 0;
            action_counter3 = 0;
            return;
        }

        break;
    case 0xB:
    case 7:
    case 5:
    case 3:
        action_counter2 = 0;
        u8 step = action_step;

        if (step <= 7)
        {
            blow = (step - 3) >> 1;
        }
        else
        {
            blow = 4;
        }

        const Battle2F6F40Object8* blow_data = &D_3E37A0[blow];

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < blow_data->unk00))
        {
            battle_actor_turn_to_actor(this, struck_actor.object, (float)blow_data->unk04);
            action_step++;
            return;
        }

        break;
    case 0xC:
    case 8:
    case 6:
    case 4:
        action_counter2 = 0;
        u8 step2 = action_step;

        if (step2 <= 8)
        {
            blow2 = (step2 - 4) >> 1;
        }
        else
        {
            blow2 = 4;
        }

        const Battle2F6F40Object8* blow_data2 = &D_3E37A0[blow2];

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < blow_data2->unk08))
        {
            BattleEffect* cannon_attack = this->cannon_attack.object;

            if (cannon_attack != 0)
            {
                func_004CCBE0(&rotation, &direction5);
                vu0_move_against_xyz((u8*)&cannon_attack->position, &this->position, &direction5, blow_data2->unk0c);
                const FieldVec4A* direction = &rotation;
                cannon_attack->rotation = *direction;
            }

            action_step++;
            return;
        }

        break;
    case 9:
        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 181.0f))
        {
            set_motion_hold((BattlePartSet*)part_set.parts, 1);
            BattleSequencer* sequencer3 = this->sequencer;

            if (sequencer3 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer3, 20);
                this->sequencer = 0;
            }

            if (g_battle->status->phase == 4)
            {
                this->sequencer = (BattleSequencer*)(s32)battle_start_sequencer(this, (void*)battle_get_indexed_entry(&effect_records, (s32)0x35));
            }

            const Battle2F6F40Object8* entry = &D_3E37D0[0];
            battle_actor_turn_to_actor(this, struck_actor.object, (float)entry->unk04);
            action_counter3 = 0;
            shot_delay = entry->unk08 - entry->unk00;
            action_counter4 = 0;
            action_step++;
            return;
        }

        break;
    case 10:
        switch (action_counter3)
        {
        case 0:
            float time2 = shot_delay - D_1B6688;
            shot_delay = time2;

            if (time2 <= 0.0f)
            {
                BattleEffect* cannon_attack2 = this->cannon_attack.object;

                if (cannon_attack2 != 0)
                {
                    bool is_loaded4 = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)this->cannon_attack.pool,
                                                              (s32)this->cannon_attack.slot, this->cannon_attack.serial);

                    if (is_loaded4)
                    {
                        const Battle2F6F40Object8* entry2 = &D_3E37D0[0];
                        func_004CCBE0(&rotation, &direction6);
                        vu0_move_against_xyz((u8*)&cannon_attack2->position, &this->position, &direction6, entry2->unk0c);
                        const FieldVec4A* direction2 = &rotation;
                        cannon_attack2->rotation = *direction2;
                    }
                }

                has_hit_target = 0;
                action_counter3++;
            }

            break;
        case 1:
        case 2:
            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < D_3E37EC[action_counter3]))
            {
                Battle2F6F40Object9* effect2 = (Battle2F6F40Object9*)new (0) BattleBlazingCannonShot;

                if (effect2 != 0)
                {
                    effect2->unk334 = (s32)struck_actor.object;
                    effect2->unk338 = this;
                    ((Battle2F6F40Object10*)&effect2->unk290)->func_slot2C();
                    s32 index = action;
                    effect2->unk358 = 1;
                    effect2->unk35c = index;
                    homing.unk00 = 0x3C8EFA35;
                    homing.unk08 = 0x3C8EFA35;
                    flight_speed.x = 40.0f;
                    flight_speed.z = 40.0f;
                    homing.unk04 = 0;
                    homing.unk0c = 0;
                    flight_speed.y = 0.0f;
                    flight_speed.w = 0.0f;
                    set_flight_homing((Battle3C9A30Object*)&effect2->unk460, (s32)2, (Battle3C9A30Object2*)&homing, (float)30.0f);
                    effect2->unk460 = flight_speed;
                    effect2->unk298 = 1;
                    effect2->unk29c = 500.0f;
                    effect2->unk4f5 = 1;

                    if (action_counter3 == 1)
                    {
                        joint = (Battle2F6F40Object14*)right_hand_joint;
                    }
                    else
                    {
                        joint = (Battle2F6F40Object14*)left_hand_joint;
                    }

                    if (joint->unk61 == 0)
                    {
                        joint->func_slot60();
                    }

                    node_position.x = joint->unk9c;
                    node_position.y = joint->unkac;
                    node_position.z = joint->unkbc;
                    node_position.w = 1.0f;
                    effect2->unk60 = node_position;
                    func_004CCBE0(&rotation, &direction7);
                    direction7.y = -1.1f;
                    func_004CF5E0(&direction7);
                    effect2->unk2b0 = direction7;
                    effect2->unk3a2 = 0;
                    clear_vector((LibVector4*)&angles2);
                    func_004CEE30(&angles2, &direction7, 0.0f);
                    func_004CE4C0(effect2->unk90, (const void*)&angles2);
                    void* records = &effect_records;
                    s32 entry4 = battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x2A);
                    entry4 = battle_copy_aligned(entry4, battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x2B) - entry4);
                    bool has_failed2 = 1;

                    if (entry4 != 0)
                    {
                        if (effect2->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x29),
                                                 battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x2B), entry4, 1) &
                            0xFF)
                        {
                            s32 slot2 = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, effect2, (s32)1, (s32)2);

                            if (slot2 >= 0)
                            {
                                effect2->unk39a = 1;
                                effect2->unk290 = 2;
                                effect2->unk294 = slot2;
                                set_motion_repeat((BattlePartSet*)effect2->unk1f0, 1);
                                effect2->unk4f6 = 0;
                                effect2->unk380 = 0x17D;
                                has_failed2 = 0;
                                effect2->unk398 |= 2;
                                effect2->unk378 = 0;
                                effect2->unk37c = 36.0f;
                                effect2->unk398 |= 1;
                                effect2->unk38c = 0xFF;
                                effect2->unk398 |= 0x10;
                            }
                        }
                    }

                    if (has_failed2)
                    {
                        effect2->func_slot10();
                        func_00121FE0(0);
                    }
                }

                action_counter3++;
            }

            break;
        }

        if (is_motion_held((BattlePartSet*)part_set.parts) != 0)
        {
            BattleEffect* cannon_attack3 = this->cannon_attack.object;

            if (cannon_attack3 != 0)
            {
                bool is_loaded5 = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)this->cannon_attack.pool,
                                                          (s32)this->cannon_attack.slot, this->cannon_attack.serial);

                if (!is_loaded5)
                {
                    this->cannon_attack.object = 0;
                    cannon_attack3 = 0;
                }
            }

            bool has_failed3 = 1;

            if (g_battle->status->phase <= 5 && has_hit_target != 0)
            {
                Battle2F6F40Object16* record = (Battle2F6F40Object16*)action_data[21];
                float strength = 0.0625f * this->record->scaled_fury;
                u8 cost = record->unk29;
                float cost_value = (float)(u32)cost;

                if (!(strength < cost_value))
                {
                    battle_actor_use_fury(this, cost_value);
                    battle_set_part_frame((BattlePartSet*)part_set.parts, (float)181.0f);

                    if (cannon_attack3 != 0)
                    {
                        battle_set_part_frame((BattlePartSet*)cannon_attack3->part_set.parts, (float)127.0f);
                    }

                    const Battle2F6F40Object8* entry3 = &D_3E37D0[0];
                    battle_actor_turn_to_actor(this, struck_actor.object, (float)entry3->unk04);
                    action_counter3 = 0;
                    has_failed3 = 0;
                    shot_delay = entry3->unk08 - entry3->unk00;
                    action_counter4 = 0;
                }
            }

            if (has_failed3)
            {
                battle_set_part_frame((BattlePartSet*)part_set.parts, (float)236.0f);

                if (cannon_attack3 != 0)
                {
                    battle_set_part_frame((BattlePartSet*)cannon_attack3->part_set.parts, (float)182.0f);
                }

                set_motion_hold((BattlePartSet*)part_set.parts, 0);
                BattleSequencer* sequencer4 = this->sequencer;

                if (sequencer4 != 0)
                {
                    sequencer4->signal6 = 1;
                }

                BattleSequencer* sequencer5 = this->sequencer;

                if (sequencer5 != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, sequencer5, 20);
                    this->sequencer = 0;
                }

                if (g_battle->status->phase == 4)
                {
                    this->sequencer = (BattleSequencer*)(s32)battle_start_sequencer(this, (void*)battle_get_indexed_entry(&effect_records, (s32)0x36));
                }

                action_step++;
            }

            resume_motion((BattlePartSet*)part_set.parts);
            return;
        }

        break;
    default:
        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            this->skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, (u8)0);
            BattleSequencer* sequencer6 = this->sequencer;

            if (sequencer6 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer6, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}

struct Battle2F8070Object6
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
    BattleEnemyMirageActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
    u8 unk40[0x8];
};

struct Battle2F8070Object2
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
    u8 unk364[0x45];
    s8 unk3a9;
    s8 unk3aa;
    u8 unk3ab[0x24C];
    u8 unk5f7;
};

struct Battle2F8070Object3
{
    float unk00;
    float unk04;
};

struct Battle2F8070Object4
{
    u8 unk00[0x8];
    float unk08;
    float unk0c;
};

void battle_set_part_frame(BattlePartSet* object, float value);

/**
 * @brief Run Avenger Charge: a series of blows, each with a turn to the target first. The series ends early when a
 *        blow misses.
 */
void BattleEnemyMirageActor::update_skill_3()
{
    s32 marker;
    s32 marker2;
    Battle2F8070Object6 settings;
    FieldVec4A direction2;
    FieldVec4A direction3;

    switch (action_step)
    {
    case 0:
        set_motion_hold((BattlePartSet*)part_set.parts, 1);
        action_step++;
        void* sequencer = this->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            this->sequencer = 0;
        }

        void* records = &effect_records;
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry((BattleIndexedData*)records, (s32)0x31));
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk00 = (s32)records;
        s32 last = 0x25;
        s32 first = 0x23;
        s32 position = (s32) & this->position;
        s32 middle = 0x24;
        settings.unk04 = first;
        settings.unk08 = last;
        settings.unk0c = middle;
        settings.unk10 = position;
        settings.unk18 = (s32)&rotation;
        settings.unk20 = 9;
        settings.unk24 = this;
        settings.unk28 = (s32)this->target;
        settings.unk2c = 1;
        settings.unk30 = action;
        settings.unk34 = 12.0f;
        Battle2F8070Object2* attack = (Battle2F8070Object2*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            attack->unk3aa = 1;
            attack->unk33c = func_00473390(attack->unk50, D_3E38B8);
            s32 window = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)20.0f, (float)26.0f);
            s32 window2 = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)38.0f, (float)46.0f);
            s32 window3 = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)57.0f, (float)63.0f);
            s32 window4 = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)81.0f, (float)86.0f);
            s32 window5 = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)96.0f, (float)103.0f);
            s32 window6 = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)115.0f, (float)122.0f);
            s32 window7 = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)135.0f, (float)141.0f);
            s32 window8 = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)150.0f, (float)157.0f);
            s32 window9 = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)187.0f, (float)209.0f);
            s32 window10 = add_attack_window((Battle3C8390Object2*)attack, (s8)4, (float)232.0f, (float)242.0f);
            set_all_attack_windows_resistance((Battle3C8150Object2*)attack, 0x20);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window, 0x17D);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window2, 0x17F);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window3, 0x180);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window4, 0x17D);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window5, 0x17E);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window6, 0x17F);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window7, 0x17F);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window8, 0x180);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window9, 0x17F);
            set_attack_window_sound((IndexedRecordTableOwnertext_003C1A40*)attack, window10, 0x180);
            set_attack_window_down_chance((IndexedRecordTableOwnertext_003C1A40*)attack, window10, 0xFF);
            set_attack_window_knockback((IndexedRecordTableOwnertext_003C1A40*)attack, window10, 40.0f, 80.0f);
            this->skill_effect.pool = settings.unk3a;
            this->skill_effect.slot = settings.unk38;
            this->skill_effect.serial = settings.unk3c;
        }

        this->skill_effect.object = (BattleEffect*)attack;
        break;
    case 1:
    case 3:
    case 5:
    case 7:
    case 9:
    case 0xB:
    case 0xD:
        s32 step = action_step;
        bool has_failed = 1;

        if (step == 0xB)
        {
            Battle2F8070Object2* skill_effect = (Battle2F8070Object2*)this->skill_effect.object;

            if (skill_effect != 0)
            {
                skill_effect->unk5f7 = 0;
            }
        }
        else if (step == 0xD && get_motion_marker((BattlePartSet*)part_set.parts, (float*)&marker))
        {
            resume_motion((BattlePartSet*)part_set.parts);
            Battle2F8070Object2* skill_effect2 = (Battle2F8070Object2*)this->skill_effect.object;

            if (skill_effect2 == 0 || skill_effect2->unk5f7 == 0 || battle_actor_is_down(this->target) ||
                is_out_of_battle((const BattleObjectB84*)this->target))
            {
                has_failed = 0;
                action_step = 100;
                action_counter2 = 1;
                action_counter3 = 0;
                set_motion_hold((BattlePartSet*)part_set.parts, 0);
                skip_motion_movement((BattlePartSet*)part_set.parts);
                battle_set_part_frame((BattlePartSet*)part_set.parts, (float)333.0f);

                if (skill_effect2 != 0)
                {
                    bool is_loaded = battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, (s32)this->skill_effect.pool,
                                                             (s32)this->skill_effect.slot, this->skill_effect.serial);

                    if (is_loaded)
                    {
                        skill_effect2->unk3a9 = 1;
                        skill_effect2->unk360 = 0x3DCCCCCD;
                        this->skill_effect.object = 0;
                    }
                }
            }
            else
            {
                void* sequencer2 = this->sequencer;

                if (sequencer2 != 0)
                {
                    schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 3);
                    this->sequencer = 0;
                }

                this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(&effect_records, (s32)50));
            }
        }

        if (has_failed)
        {
            Battle2F8070Object3* blow = (Battle2F8070Object3*)((s32)D_3E3730 + (action_step >> 1) * 0x10);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < blow->unk00))
            {
                battle_actor_turn_to_actor(this, this->target, blow->unk04);
                action_step++;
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
        Battle2F8070Object4* blow2 = (Battle2F8070Object4*)((s32)D_3E3730 + ((action_step - 1) >> 1) * 0x10);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < blow2->unk08))
        {
            Battle2F8070Object2* skill_effect3 = (Battle2F8070Object2*)this->skill_effect.object;

            if (skill_effect3 != 0)
            {
                func_004CCBE0(&rotation, &direction2);
                vu0_move_against_xyz(skill_effect3->unk60, (u8*)&this->position, &direction2, blow2->unk0c);
                const FieldVec4A* direction = &rotation;
                skill_effect3->unk90 = *direction;
            }

            action_step++;
            return;
        }

        break;
    case 100:
        switch (action_counter3)
        {
        case 0:
            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 337.0f))
            {
                func_004CCBE0(&rotation, &direction3);
                direction3.x *= 24.0f;
                direction3.z *= 24.0f;
                knock_back_actor((Battle2928D0Object2*)this, (Battle2928D0Object3*)&direction3, (s32)0, (s32)1);
                action_counter3++;
                return;
            }

            break;
        case 1:
            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 340.0f))
            {
                action_counter3++;
                return;
            }

            break;
        default:
            func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->unkf0, (Battle3BCBE0Object3*)&this->position, 2, radius);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < 355.0f))
            {
                action_step++;
                return;
            }

            break;
        }

        break;
    default:
        bool stops_early = 0;

        if (action_counter2 == 0)
        {
            if (get_motion_marker((BattlePartSet*)part_set.parts, (float*)&marker2))
            {
                stops_early = 1;
            }
        }
        else if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            stops_early = 1;
        }

        if (stops_early)
        {
            this->skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            void* sequencer3 = this->sequencer;

            if (sequencer3 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer3, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}

struct Battle2F8870Object2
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
    BattleEnemyMirageActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

/** @brief Run Crescent Locus: create the attack at once and let it hit during its part of the motion. */
void BattleEnemyMirageActor::update_skill_2()
{
    Battle2F8870Object2 settings;
    s32 step = action_step;

    switch (step)
    {
    case 0:
        action_step = step + 1;
        void* sequencer = this->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            this->sequencer = 0;
        }

        BattleIndexedData* records = &effect_records;
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(records, 0x30));
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk04 = 0x20;
        settings.unk08 = 0x22;
        settings.unk00 = (s32)records;
        settings.unk0c = 0x21;
        settings.unk10 = (s32)&position;
        settings.unk18 = (s32)&rotation;
        settings.unk24 = this;
        settings.unk28 = (s32)target;
        settings.unk2c = 1;
        settings.unk30 = action;
        settings.unk34 = 10.0f;
        void* attack = (void*)create_attack_from_settings((Battle3AC5F0Object5*)&settings);

        if (attack != 0)
        {
            add_attack_window((Battle3C8390Object2*)attack, 4, 20.0f, 50.0f);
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
            void* sequencer2 = this->sequencer;

            if (sequencer2 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}

struct Battle2F89F0Object2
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
    BattleEnemyMirageActor* unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    float unk34;
    s16 unk38;
    s16 unk3a;
    s32 unk3c;
};

/** @brief Run Sphere of Might: create the attack at once and let it hit during its part of the motion. */
void BattleEnemyMirageActor::update_skill_1()
{
    Battle2F89F0Object2 settings;
    s32 step = action_step;

    switch (step)
    {
    case 0:
        action_step = step + 1;
        void* sequencer = this->sequencer;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 3);
            this->sequencer = 0;
        }

        BattleIndexedData* records = &effect_records;
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(records, 0x2F));
        settings.unk20 = 0;
        settings.unk1c = 0;
        settings.unk14 = 0;
        settings.unk18 = 0;
        settings.unk04 = 0x1D;
        settings.unk08 = 0x1F;
        settings.unk00 = (s32)records;
        settings.unk0c = 30;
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
            add_attack_window((Battle3C8390Object2*)attack, 4, 39.0f, 86.0f);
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
            void* sequencer2 = this->sequencer;

            if (sequencer2 != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, sequencer2, 3);
                this->sequencer = 0;
            }
        }

        break;
    }
}

class Battle2F8B70Object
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

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[851];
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
    s8 unk570;
    s8 unk571;
    s8 unk572;
    s8 unk573;
    u8 unk574[0x4BC];
    FieldVec4A unka30;
    u8 unka40[0x7C];
    float unkabc;
    u8 unkac0[0xC4];
    LibCharacterRecord* unkb84;
    BattleActor* unkb88;
    u8 unkb8c[0x6C];
    Battle2F8B70Object4* unkbf8[2298];
    u8 unk2fe0;
};

struct Battle2F8B70Object4
{
    u8 unk00[0x21];
    u8 unk21;
};

/**
 * @brief Go on with a follow-up attack when the target is at least 150 above the ground she stands on.
 * @param self Enemy that acts.
 * @return Whether a follow-up attack was started.
 */
u8 try_enemy_mirage_follow_up_attack(Battle2F8B70Object* self)
{
    FieldVec4A position;
    FieldVec4A position2;
    u32 next_action;
    bool can_follow_up = 0;

    if (self->unk2fe0 != 0 && battle_part_is_finished((BattlePartSet*)self->unk1f0))
    {
        position = self->unk60;
        position2 = self->unkb88->position;

        if (!(position.y - position2.y < 150.0f))
        {
            if (func_0010C8E0() <= 0.5f)
            {
                next_action = 3;
            }
            else
            {
                next_action = 9;
            }

            can_follow_up = 1;

            if (next_action == 3)
            {
                clear_vector((LibVector4*)&self->unka30);
                self->unkabc = 8.0f + 3.0f * func_0010C8E0();
                self->func_slot84(next_action & 0xFF);
                start_path_to_destination((BattleEnemyActor*)self);
                battle_actor_set_state((Battle2A0720Object4*)self, 1);
                self->unk55f = 5;
                return 1;
            }
        }
    }

    if (can_follow_up)
    {
        float reach = (float)(u32)self->unkbf8[next_action]->unk21;

        if (!(0.0625f * self->unkb84->scaled_fury < reach))
        {
            self->unk570 = 0;
            self->unk571 = 0;
            self->unk572 = 0;
            self->unk573 = 0;
            self->unk561 = next_action;
            battle_actor_set_state((Battle2A0720Object4*)self, 5);
            u8 flags = self->unk543;
            self->unk543_bits.slows_in_air = 0;
            self->func_slot5C(flags);
            battle_actor_turn_to_actor((BattleActor*)self, self->unkb88, 0.05f);
            self->func_slot20(self->unk561 * 8 + 40, 0.0f, 0, 0);
            self->unk55f = 0;
            battle_actor_use_fury((BattleActor*)self, reach);
            play_attack_voice((BattleActor*)self, 1);

            if (is_less(next_action, 6) == 0)
            {
                func_002709E0((BattleEffectBody*)self, 1, 0);
            }
            else
            {
                func_002709E0((BattleEffectBody*)self, 0, 0);
            }

            return 1;
        }
    }

    return 0;
}

/**
 * @brief Run the light follow-up attack. When the target is low she mostly falls back to the attack for the middle
 *        distance.
 * @param self Enemy that acts.
 */
void update_enemy_mirage_light_follow_up(BattleEnemyMirageActor* self)
{
    FieldVec4A position;
    FieldVec4A position2;

    switch (self->action_step)
    {
    case 0:
        position = self->position;
        position2 = self->target->position;

        if (position.y - position2.y < 150.0f && resident_random_fraction() <= 0.8f)
        {
            self->action = 1;
            battle_actor_set_state((Battle2A0720Object4*)self, 5);
            s32 flags = self->unk543;
            self->unk543_bits.slows_in_air = 0;
            self->clear_attack_hits();
            self->set_motion(self->action * 8 + 40, 0.0f, 0, 0);
            self->next_state = 0;
            func_002709E0(self, 0, 0);
            return;
        }

        self->action_step++;
        break;
    case 1:
        BattleActionData* action_data = self->action_data[self->action];
        action_data->knockback_forward = 0xF;
        action_data->knockback_up = 0x2D;
        self->action_step++;
        break;
    case 2:
        if (!(battle_get_part_frame(&self->part_set) < 15.0f))
        {
            BattleActionData* action_data2 = self->action_data[self->action];
            action_data2->knockback_forward = 40;
            action_data2->knockback_up = 60;
            self->action_step++;
        }

        break;
    }
}

/**
 * @brief Run a light attack. When the target is high above her she switches to the follow-up attack.
 * @param self Enemy that acts.
 */
void update_enemy_mirage_light_attack(BattleEnemyMirageActor* self)
{
    if (self->action_step == 0)
    {
        FieldVec4A position = self->position;
        FieldVec4A position2 = self->target->position;

        if (!(position.y - position2.y < 150.0f))
        {
            self->action = 3;
            battle_actor_set_state((Battle2A0720Object4*)self, 5);
            u8 flags = self->unk543;
            self->unk543_bits.slows_in_air = 0;
            self->clear_attack_hits();
            battle_actor_turn_to_actor(self, self->target, 0.0f);
            self->set_motion(self->action * 8 + 40, 0.0f, 0, 0);
            self->next_state = 0;
            func_002709E0(self, 0, 0);
            return;
        }

        if (self->action == 3)
        {
            self->action = 1;
            battle_actor_set_state((Battle2A0720Object4*)self, 5);
            u8 flags2 = self->unk543;
            self->unk543_bits.slows_in_air = 0;
            self->clear_attack_hits();
            self->set_motion(self->action * 8 + 40, 0.0f, 0, 0);
            self->next_state = 0;
            func_002709E0(self, 0, 0);
        }

        self->action_step++;
    }
}

/** @brief Run the current attack. */
void BattleEnemyMirageActor::update_attack()
{
    u8 action = this->action;

    switch (action)
    {
    case 0:
    case 1:
        update_enemy_mirage_light_attack(this);
        break;
    case 2:
        switch (action_step)
        {
        case 0:
            BattleActionData* action_data = this->action_data[action];
            action_data->knockback_forward = 20;
            action_data->knockback_up = 0x23;
            action_step++;
            break;
        case 1:
            if (!(battle_get_part_frame(&part_set) < 20.0f))
            {
                BattleActionData* action_data2 = this->action_data[this->action];
                action_data2->knockback_forward = 40;
                action_data2->knockback_up = 0xF;
                action_step++;
            }

            break;
        }

        break;
    case 3:
        update_enemy_mirage_light_follow_up(this);
        break;
    case 6:
        if (try_enemy_mirage_follow_up_attack((Battle2F8B70Object*)this) == 0)
        {
            break;
        }

        return;
    }

    this->BattleEnemyActor::update_attack();
}

/**
 * @brief Stop Blazing Cannon: release the sequence and let its effect and attack fade.
 * @param self Enemy that acts.
 */
void stop_enemy_mirage_blazing_cannon(BattleEnemyMirageActor* self)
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
        BattleEffect* skill_effect = self->skill_effect.object;

        if (skill_effect != 0)
        {
            bool is_loaded = self->skill_effect.is_registered();

            if (is_loaded != 0)
            {
                skill_effect->unk1dd = 1;
            }

            self->skill_effect.clear();
        }
    }
    else
    {
        self->skill_effect.object = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        self->cannon_attack.release(0.035714287f);
    }
    else
    {
        self->cannon_attack.object = 0;
    }
}

/**
 * @brief Stop a skill: release the sequence and let the effect fade.
 * @param self Enemy that acts.
 */
void stop_enemy_mirage_skill(BattleEnemyMirageActor* self)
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

/**
 * @brief Clean up the running skill when the state changes.
 * @param new_state State the enemy enters.
 * @param previous_state State the enemy leaves.
 */
void BattleEnemyMirageActor::on_state_change(u8 new_state, u8 previous_state)
{
    u8 action = this->action;

    if (action >= 0x12 && ((u32)(new_state - 6) <= 1 || new_state == 0x10))
    {
        switch (action)
        {
        case 0x15:
            stop_enemy_mirage_blazing_cannon(this);
            break;
        default:
            stop_enemy_mirage_skill(this);
            break;
        }
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Create the actor with empty effect handles. */
BattleEnemyMirageActor::BattleEnemyMirageActor()
{
    skill_effect.object = 0;
    skill_effect.slot = -1;
    skill_effect.pool = -1;
    skill_effect.serial = -1;
    struck_actor.object = 0;
    struck_actor.slot = -1;
    struck_actor.pool = -1;
    struck_actor.serial = -1;
    cannon_attack.object = 0;
    cannon_attack.slot = -1;
    cannon_attack.pool = -1;
    cannon_attack.serial = -1;
    unk2fb4.object = 0;
    unk2fb4.slot = -1;
    unk2fb4.pool = -1;
    unk2fb4.serial = -1;
}
