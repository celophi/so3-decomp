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
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/general_attack_object.h"
#include "overlays/3454-00/effects/general_flight_object.h"
#include "overlays/3454-00/effects/status_effect.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/mirage_blazing_cannon.h"
#include "overlays/3454-00/system/battle_setup.h"
#include "overlays/3454-00/battle_root_particle.h"

class BattleActor;
class BattleEffect;
struct BattleIndexedData;

class BattleEnemyActor;
class BattleEnemyMirageActor;
struct BattlePartSet;

class Battle2A0720Object4;
struct Battle2F6F40Object16;
struct BattleGeneralAttack;
struct Battle2F8B70Object4;
struct Battle3BCBE0Object2;
struct Battle3BCBE0Object3;
struct BattleObjectB84;

extern u8 D_3E3730[];
extern float D_3E37EC[];
extern u8 D_3E38B8[];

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
    if (action == 0x15 && g_battle->status->phase <= 5 && battle_get_part_frame(&part_set) < 120.0f && action_counter2 == 0)
    {
        BattleEffectSettings settings;
        settings.data = &effect_records;
        settings.model_entry = 45;
        settings.animation_entry = 46;

        FieldVec4A position;

        if (action_counter3 != 0)
        {
            position = ((Battle2F6DB0Object*)place)->unk00;
        }
        else
        {
            position = this->position;
            FieldVec4A direction;
            ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction);
            position.x += 60.0f * direction.x;
            position.y -= 0.6f * height;
            position.z += 60.0f * direction.z;
            action_counter3++;
        }

        settings.position = &position;
        settings.rotation = &rotation;
        settings.attacker = this;
        settings.target = this;
        create_effect_from_settings(&settings);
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

struct Battle2F6F40Object16
{
    u8 unk00[0x29];
    u8 unk29;
};

void battle_set_part_frame(BattlePartSet* object, float value);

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
    s32 blow;
    s32 blow2;
    LibTransform* joint;

    switch (action_step)
    {
    case 0:
        set_motion_hold(&part_set, 1);
        action_step++;
        BattleSequencer* sequencer = this->sequencer;

        release_sequencer(3);

        this->sequencer = (BattleSequencer*)(s32)battle_start_sequencer(this, (void*)battle_get_indexed_entry(&effect_records, (s32)0x33));
        break;
    case 1:
        if (is_motion_held(&part_set))
        {
            BattleRootParticle* memory = new (0) BattleRootParticle;

            BattleRootParticle* effect = memory;

            if (effect != 0)
            {
                bool has_failed = 1;
                u8 is_loaded = effect->load((void*)(battle_get_indexed_entry(&effect_records, (s32)0x2C)), 0, 0);

                if (is_loaded)
                {
                    BattleEffectManager* effects = g_battle->app->effects;
                    s32 slot = effects->add(effect, (s32)1, (s32)2);

                    if (slot >= 0)
                    {
                        effect->pool = 2;
                        effect->slot = slot;
                        has_failed = 0;
                        this->skill_effect.pool = 2;
                        this->skill_effect.slot = slot;
                        this->skill_effect.serial = effects->get_serial((s32)2, slot);
                    }
                }

                if (has_failed)
                {
                    effect->destroy();
                    effect = 0;
                    FlushCache(0);
                }
            }

            this->skill_effect.object = (BattleEffect*)effect;
            skip_motion_movement(&part_set);
            battle_set_part_frame(&part_set, (float)52.0f);
            set_motion_hold(&part_set, 0);
            resume_motion(&part_set);
            set_motion_repeat(&part_set, 1);
            this->rush_speed = 32.0f;
            this->turn_limit = 0.10471976f;
            rush_time = 0.0f;
            ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction3);
            vu0_scale_xyz(&velocity, &direction3, 32.0f);
            knock_back_actor((BattleActor*)this, (Battle2928D0Object3*)&velocity, (s32)0, (s32)1);
            this->last_rush_position = this->position;
            action_step++;
        }

        break;
    case 2:
        float rush_speed = this->rush_speed;
        rush_speed += 0.6f * g_frame_ticks;
        rush_speed = ee_min(rush_speed, 40.0f);
        this->rush_speed = rush_speed;
        float turn_limit = this->turn_limit;
        turn_limit += 0.0052359877f * g_frame_ticks;
        turn_limit = ee_min(turn_limit, 0.43633232f);
        this->turn_limit = turn_limit;
        ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction4);
        turn_direction_by_yaw_pitch(&this->position, (void*)((s32)this->target + 0x60), (FieldVec4A*)&direction4, turn_limit, (float)0.0f);
        clear_vector((LibVector4*)&angles);
        lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&direction4, 0.0f);
        lib_quaternion_from_euler((FieldVec4B*)&rotation, (const float*)&angles);
        vu0_scale_xyz(&velocity2, &direction4, rush_speed);
        knock_back_actor((BattleActor*)this, (Battle2928D0Object3*)&velocity2, (s32)0, (s32)1);
        BattleRootParticle* skill_effect = (BattleRootParticle*)this->skill_effect.object;

        if (skill_effect != 0)
        {
            bool is_loaded2 = this->skill_effect.is_registered();

            if (is_loaded2)
            {
                skill_effect->queue_particle_request((const FieldVec4A*)((s32) & this->position), 3);
            }
        }

        bool has_ended = 0;
        __int128 whole = *(const __int128*)&this->position;
        *(__int128*)&front_position = whole;
        *(__int128*)&position = whole;
        front_position.x += 150.0f * direction4.x;
        front_position.z += 150.0f * direction4.z;
        bool has_struck = 0;

        if (this->target->is_down() || is_out_of_battle((const BattleObjectB84*)this->target))
        {
            has_ended = 1;
        }
        else
        {
            BattleCharacterManager* characters = (BattleCharacterManager*)g_battle->app->characters;
            s32 side = battle_get_side(this->target, this) & 0xFF;
            s32 index2 = 0;

            while (index2 < 0xB)
            {
                void* actor = (void*)(int)characters->actors[index2];

                if (actor != 0 && (side & 0xFF) == (battle_get_side((BattleActor*)actor, this) & 0xFF) && !((BattleActor*)actor)->is_down() &&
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
                float time = rush_time + g_frame_ticks;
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
            knock_back_actor((BattleActor*)this, (Battle2928D0Object3*)&velocity3, (s32)0, (s32)1);
            skip_motion_movement(&part_set);
            set_motion_repeat(&part_set, 0);

            if (has_struck)
            {
                if (g_battle->status->phase <= 5)
                {
                    BattleRootParticle* skill_effect2 = (BattleRootParticle*)this->skill_effect.object;

                    if (skill_effect2 != 0)
                    {
                        bool is_loaded3 = this->skill_effect.is_registered();

                        if (is_loaded3)
                        {
                            skill_effect2->is_finished = 1;
                        }

                        this->skill_effect.clear();
                    }
                }
                else
                {
                    this->skill_effect.object = 0;
                }

                battle_set_part_frame(&part_set, (float)54.0f);
                release_sequencer(20);

                this->sequencer = (BattleSequencer*)(s32)battle_start_sequencer(this, (void*)battle_get_indexed_entry(&effect_records, (s32)0x34));
                BattleAttackSettings settings;
                settings.data = &effect_records;
                settings.model_entry = 38;
                settings.animation_entry = 40;
                settings.shape_entry = 39;
                settings.position = &this->position;
                settings.rotation = &rotation;
                settings.parent = model;
                settings.emitter_count = 5;
                settings.attacker = this;
                settings.target = struck_actor.object;
                settings.attack_kind = 1;
                settings.attack_index = action;
                settings.hit_interval = 10.0f;
                BattleGeneralAttack* attack = create_attack_from_settings(&settings);

                if (attack != 0)
                {
                    attack->shape_follows_node = 1;
                    attack->shape_node = (void*)lib_find_named_entry(attack->model, (const char*)D_3E3870);
                    s32 window = attack->add_window((s8)4, (float)16.0f, (float)21.0f);
                    s32 window2 = attack->add_window((s8)4, (float)51.0f, (float)60.0f);
                    s32 window3 = attack->add_window((s8)4, (float)94.0f, (float)102.0f);
                    s32 window4 = attack->add_window((s8)4, (float)192.0f, (float)201.0f);
                    s32 window5 = attack->add_window((s8)4, (float)233.0f, (float)251.0f);
                    attack->set_window_sound(window, 0x17E);
                    attack->set_window_sound(window2, 0x180);
                    attack->set_window_sound(window3, 0x17D);
                    attack->set_window_sound(window4, 0x17D);
                    attack->set_window_sound(window5, 0x17E);
                    attack->set_window_knockback(window, 55.0f, 0.0f);
                    attack->set_window_knockback(window2, 0.0f, 83.0f);
                    attack->set_window_knockback(window3, 0.0f, 56.0f);
                    attack->set_window_knockback(window4, 0.0f, 36.0f);
                    attack->set_window_knockback(window5, 60.0f, 25.0f);
                    attack->set_windows_down_chance(window2, window5, 0xFF);
                    this->cannon_attack.pool = settings.pool;
                    this->cannon_attack.slot = settings.slot;
                    this->cannon_attack.serial = settings.serial;
                }

                this->cannon_attack.object = attack;
            }
            else
            {
                stop_enemy_mirage_blazing_cannon();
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

        if (!(battle_get_part_frame(&part_set) < blow_data->unk00))
        {
            turn_to_actor(struck_actor.object, (float)blow_data->unk04);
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

        if (!(battle_get_part_frame(&part_set) < blow_data2->unk08))
        {
            BattleEffect* cannon_attack = this->cannon_attack.object;

            if (cannon_attack != 0)
            {
                FieldVec4A direction5;
                ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction5);
                vu0_move_against_xyz((u8*)&cannon_attack->position, &this->position, &direction5, blow_data2->unk0c);
                const FieldVec4A* direction = &rotation;
                cannon_attack->rotation = *direction;
            }

            action_step++;
            return;
        }

        break;
    case 9:
        if (!(battle_get_part_frame(&part_set) < 181.0f))
        {
            set_motion_hold(&part_set, 1);
            release_sequencer(20);

            if (g_battle->status->phase == 4)
            {
                this->sequencer = (BattleSequencer*)(s32)battle_start_sequencer(this, (void*)battle_get_indexed_entry(&effect_records, (s32)0x35));
            }

            const Battle2F6F40Object8* entry = &D_3E37D0[0];
            turn_to_actor(struck_actor.object, (float)entry->unk04);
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
            float time2 = shot_delay - g_frame_ticks;
            shot_delay = time2;

            if (time2 <= 0.0f)
            {
                BattleEffect* cannon_attack2 = this->cannon_attack.object;

                if (cannon_attack2 != 0)
                {
                    bool is_loaded4 = this->cannon_attack.is_registered();

                    if (is_loaded4)
                    {
                        const Battle2F6F40Object8* entry2 = &D_3E37D0[0];
                        FieldVec4A direction6;
                        ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction6);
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
            if (!(battle_get_part_frame(&part_set) < D_3E37EC[action_counter3]))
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
                    FieldVec4A homing;
                    homing.x = 0.017453292f;
                    homing.z = 0.017453292f;
                    FieldVec4A flight_speed;
                    flight_speed.x = 40.0f;
                    flight_speed.z = 40.0f;
                    homing.y = 0.0f;
                    homing.w = 0.0f;
                    flight_speed.y = 0.0f;
                    flight_speed.w = 0.0f;
                    ((BattleFlightState*)&effect2->unk460)->set_homing(2, &homing, 30.0f);
                    effect2->unk460 = flight_speed;
                    effect2->unk298 = 1;
                    effect2->unk29c = 500.0f;
                    effect2->unk4f5 = 1;

                    if (action_counter3 == 1)
                    {
                        joint = (LibTransform*)right_hand_joint;
                    }
                    else
                    {
                        joint = (LibTransform*)left_hand_joint;
                    }

                    if (joint->matrix_ready == 0)
                    {
                        joint->update_transform_matrix();
                    }

                    FieldVec4A node_position;
                    node_position.x = joint->transform.m[0][3];
                    node_position.y = joint->transform.m[1][3];
                    node_position.z = joint->transform.m[2][3];
                    node_position.w = 1.0f;
                    effect2->unk60 = node_position;
                    FieldVec4A direction7;
                    ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction7);
                    direction7.y = -1.1f;
                    lib_normalize_vector3((float*)&direction7);
                    effect2->unk2b0 = direction7;
                    effect2->unk3a2 = 0;
                    FieldVec4A angles2;
                    clear_vector((LibVector4*)&angles2);
                    lib_direction_angles_xz((LibVector4*)&angles2, (const LibVector4*)&direction7, 0.0f);
                    lib_quaternion_from_euler((FieldVec4B*)effect2->unk90, (const float*)&angles2);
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
                            s32 slot2 = g_battle->app->effects->add(effect2, (s32)1, (s32)2);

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
                        FlushCache(0);
                    }
                }

                action_counter3++;
            }

            break;
        }

        if (is_motion_held(&part_set) != 0)
        {
            BattleEffect* cannon_attack3 = this->cannon_attack.object;

            if (cannon_attack3 != 0)
            {
                bool is_loaded5 = this->cannon_attack.is_registered();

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
                    use_fury(cost_value);
                    battle_set_part_frame(&part_set, (float)181.0f);

                    if (cannon_attack3 != 0)
                    {
                        battle_set_part_frame((BattlePartSet*)cannon_attack3->part_set.parts, (float)127.0f);
                    }

                    const Battle2F6F40Object8* entry3 = &D_3E37D0[0];
                    turn_to_actor(struck_actor.object, (float)entry3->unk04);
                    action_counter3 = 0;
                    has_failed3 = 0;
                    shot_delay = entry3->unk08 - entry3->unk00;
                    action_counter4 = 0;
                }
            }

            if (has_failed3)
            {
                battle_set_part_frame(&part_set, (float)236.0f);

                if (cannon_attack3 != 0)
                {
                    battle_set_part_frame((BattlePartSet*)cannon_attack3->part_set.parts, (float)182.0f);
                }

                set_motion_hold(&part_set, 0);
                BattleSequencer* sequencer4 = this->sequencer;

                if (sequencer4 != 0)
                {
                    sequencer4->signals[6] = 1;
                }

                release_sequencer(20);

                if (g_battle->status->phase == 4)
                {
                    this->sequencer = (BattleSequencer*)(s32)battle_start_sequencer(this, (void*)battle_get_indexed_entry(&effect_records, (s32)0x36));
                }

                action_step++;
            }

            resume_motion(&part_set);
            return;
        }

        break;
    default:
        if (battle_part_is_finished(&part_set))
        {
            this->skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, (u8)0);
            release_sequencer(3);
        }

        break;
    }
}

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

    switch (action_step)
    {
    case 0:
    {
        set_motion_hold(&part_set, 1);
        action_step++;
        BattleSequencer* sequencer = this->sequencer;

        release_sequencer(3);

        BattleIndexedData* records = &effect_records;
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(records, (s32)0x31));
        BattleAttackSettings settings;
        settings.data = records;
        s32 last = 0x25;
        s32 first = 0x23;
        s32 position = (s32) & this->position;
        s32 middle = 0x24;
        settings.model_entry = first;
        settings.animation_entry = last;
        settings.shape_entry = middle;
        settings.position = (FieldVec4A*)position;
        settings.rotation = &rotation;
        settings.emitter_count = 9;
        settings.attacker = this;
        settings.target = this->target;
        settings.attack_kind = 1;
        settings.attack_index = action;
        settings.hit_interval = 12.0f;
        BattleGeneralAttack* attack = create_attack_from_settings(&settings);

        if (attack != 0)
        {
            attack->shape_follows_node = 1;
            attack->shape_node = (void*)lib_find_named_entry((const LibEntryManager*)attack->model, (const char*)D_3E38B8);
            s32 window = attack->add_window((s8)4, (float)20.0f, (float)26.0f);
            s32 window2 = attack->add_window((s8)4, (float)38.0f, (float)46.0f);
            s32 window3 = attack->add_window((s8)4, (float)57.0f, (float)63.0f);
            s32 window4 = attack->add_window((s8)4, (float)81.0f, (float)86.0f);
            s32 window5 = attack->add_window((s8)4, (float)96.0f, (float)103.0f);
            s32 window6 = attack->add_window((s8)4, (float)115.0f, (float)122.0f);
            s32 window7 = attack->add_window((s8)4, (float)135.0f, (float)141.0f);
            s32 window8 = attack->add_window((s8)4, (float)150.0f, (float)157.0f);
            s32 window9 = attack->add_window((s8)4, (float)187.0f, (float)209.0f);
            s32 window10 = attack->add_window((s8)4, (float)232.0f, (float)242.0f);
            attack->set_all_windows_resistance(0x20);
            attack->set_window_sound(window, 0x17D);
            attack->set_window_sound(window2, 0x17F);
            attack->set_window_sound(window3, 0x180);
            attack->set_window_sound(window4, 0x17D);
            attack->set_window_sound(window5, 0x17E);
            attack->set_window_sound(window6, 0x17F);
            attack->set_window_sound(window7, 0x17F);
            attack->set_window_sound(window8, 0x180);
            attack->set_window_sound(window9, 0x17F);
            attack->set_window_sound(window10, 0x180);
            attack->set_window_down_chance(window10, 0xFF);
            attack->set_window_knockback(window10, 40.0f, 80.0f);
            this->skill_effect.pool = settings.pool;
            this->skill_effect.slot = settings.slot;
            this->skill_effect.serial = settings.serial;
        }

        this->skill_effect.object = (BattleEffect*)attack;
        break;
    }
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
            BattleGeneralAttack* skill_effect = (BattleGeneralAttack*)this->skill_effect.object;

            if (skill_effect != 0)
            {
                skill_effect->has_hit_target = 0;
            }
        }
        else if (step == 0xD && get_motion_marker(&part_set, (float*)&marker))
        {
            resume_motion(&part_set);
            BattleGeneralAttack* skill_effect2 = (BattleGeneralAttack*)this->skill_effect.object;

            if (skill_effect2 == 0 || skill_effect2->has_hit_target == 0 || this->target->is_down() ||
                is_out_of_battle((const BattleObjectB84*)this->target))
            {
                has_failed = 0;
                action_step = 100;
                action_counter2 = 1;
                action_counter3 = 0;
                set_motion_hold(&part_set, 0);
                skip_motion_movement(&part_set);
                battle_set_part_frame(&part_set, (float)333.0f);

                if (skill_effect2 != 0)
                {
                    bool is_loaded = this->skill_effect.is_registered();

                    if (is_loaded)
                    {
                        skill_effect2->is_fading = 1;
                        skill_effect2->fade_rate = 0.1f;
                        this->skill_effect.object = 0;
                    }
                }
            }
            else
            {
                release_sequencer(3);

                this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(&effect_records, (s32)50));
            }
        }

        if (has_failed)
        {
            Battle2F8070Object3* blow = (Battle2F8070Object3*)((s32)D_3E3730 + (action_step >> 1) * 0x10);

            if (!(battle_get_part_frame(&part_set) < blow->unk00))
            {
                turn_to_actor(this->target, blow->unk04);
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

        if (!(battle_get_part_frame(&part_set) < blow2->unk08))
        {
            BattleGeneralAttack* skill_effect3 = (BattleGeneralAttack*)this->skill_effect.object;

            if (skill_effect3 != 0)
            {
                FieldVec4A direction2;
                ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction2);
                vu0_move_against_xyz(&skill_effect3->position, (u8*)&this->position, &direction2, blow2->unk0c);
                const FieldVec4A* direction = &rotation;
                skill_effect3->rotation = *direction;
            }

            action_step++;
            return;
        }

        break;
    case 100:
        switch (action_counter3)
        {
        case 0:
            if (!(battle_get_part_frame(&part_set) < 337.0f))
            {
                FieldVec4A direction3;
                ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&direction3);
                direction3.x *= 24.0f;
                direction3.z *= 24.0f;
                knock_back_actor((BattleActor*)this, (Battle2928D0Object3*)&direction3, (s32)0, (s32)1);
                action_counter3++;
                return;
            }

            break;
        case 1:
            if (!(battle_get_part_frame(&part_set) < 340.0f))
            {
                action_counter3++;
                return;
            }

            break;
        default:
            func_003BCBE0((Battle3BCBE0Object2*)g_battle->app->dust_bursts, (Battle3BCBE0Object3*)&this->position, 2, radius);

            if (!(battle_get_part_frame(&part_set) < 355.0f))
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
            if (get_motion_marker(&part_set, (float*)&marker2))
            {
                stops_early = 1;
            }
        }
        else if (battle_part_is_finished(&part_set))
        {
            stops_early = 1;
        }

        if (stops_early)
        {
            this->skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}

/** @brief Run Crescent Locus: create the attack at once and let it hit during its part of the motion. */
void BattleEnemyMirageActor::update_skill_2()
{
    s32 step = action_step;

    switch (step)
    {
    case 0:
    {
        action_step = step + 1;
        BattleSequencer* sequencer = this->sequencer;

        release_sequencer(3);

        BattleIndexedData* records = &effect_records;
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(records, 0x30));
        BattleAttackSettings settings;
        settings.model_entry = 32;
        settings.animation_entry = 34;
        settings.data = records;
        settings.shape_entry = 33;
        settings.position = &position;
        settings.rotation = &rotation;
        settings.attacker = this;
        settings.target = target;
        settings.attack_kind = 1;
        settings.attack_index = action;
        settings.hit_interval = 10.0f;
        BattleGeneralAttack* attack = create_attack_from_settings(&settings);

        if (attack != 0)
        {
            attack->add_window(4, 20.0f, 50.0f);
            skill_effect.pool = settings.pool;
            skill_effect.slot = settings.slot;
            skill_effect.serial = settings.serial;
        }

        skill_effect.object = (BattleEffect*)attack;
        break;
    }
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
        {
            skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}

/** @brief Run Sphere of Might: create the attack at once and let it hit during its part of the motion. */
void BattleEnemyMirageActor::update_skill_1()
{
    s32 step = action_step;

    switch (step)
    {
    case 0:
    {
        action_step = step + 1;
        BattleSequencer* sequencer = this->sequencer;

        release_sequencer(3);

        BattleIndexedData* records = &effect_records;
        this->sequencer = battle_start_sequencer(this, (void*)battle_get_indexed_entry(records, 0x2F));
        BattleAttackSettings settings;
        settings.model_entry = 29;
        settings.animation_entry = 31;
        settings.data = records;
        settings.shape_entry = 30;
        settings.position = &position;
        settings.rotation = &rotation;
        settings.attacker = this;
        settings.target = target;
        settings.attack_kind = 1;
        settings.attack_index = action;
        settings.hit_interval = 15.0f;
        BattleGeneralAttack* attack = create_attack_from_settings(&settings);

        if (attack != 0)
        {
            attack->add_window(4, 39.0f, 86.0f);
            skill_effect.pool = settings.pool;
            skill_effect.slot = settings.slot;
            skill_effect.serial = settings.serial;
        }

        skill_effect.object = (BattleEffect*)attack;
        break;
    }
    default:
        if (battle_part_is_finished((BattlePartSet*)((void*)((s32)this + 0x1F0))))
        {
            skill_effect.object = 0;
            battle_actor_set_state((Battle2A0720Object4*)this, 0);
            release_sequencer(3);
        }

        break;
    }
}

struct Battle2F8B70Object4
{
    u8 unk00[0x21];
    u8 unk21;
};

/**
 * @brief Go on with a follow-up attack when the target is at least 150 above the ground she stands on.
 * @return Whether a follow-up attack was started.
 */
u8 BattleEnemyMirageActor::try_enemy_mirage_follow_up_attack()
{
    FieldVec4A position;
    FieldVec4A position2;
    u32 next_action;
    bool can_follow_up = 0;

    if (has_hit_target != 0 && battle_part_is_finished(&part_set))
    {
        position = this->position;
        position2 = target->position;

        if (!(position.y - position2.y < 150.0f))
        {
            if (resident_random_fraction() <= 0.5f)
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
                clear_vector((LibVector4*)&destination);
                unkabc = 8.0f + 3.0f * resident_random_fraction();
                set_action(next_action & 0xFF);
                start_path_to_destination();
                battle_actor_set_state((Battle2A0720Object4*)this, 1);
                next_state = 5;
                return 1;
            }
        }
    }

    if (can_follow_up)
    {
        float reach = (float)(u32)((Battle2F8B70Object4*)action_data[next_action])->unk21;

        if (!(0.0625f * record->scaled_fury < reach))
        {
            action_step = 0;
            action_counter2 = 0;
            action_counter3 = 0;
            action_counter4 = 0;
            action = next_action;
            battle_actor_set_state((Battle2A0720Object4*)this, 5);
            has_attack_connected = 0;
            clear_attack_hits();
            turn_to_actor(target, 0.05f);
            set_motion(action * 8 + 40, 0.0f, 0, 0);
            next_state = 0;
            use_fury(reach);
            play_attack_voice(1);

            if (is_less(next_action, 6) == 0)
            {
                func_002709E0(1, 0);
            }
            else
            {
                func_002709E0(0, 0);
            }

            return 1;
        }
    }

    return 0;
}

/**
 * @brief Run the light follow-up attack. When the target is low she mostly falls back to the attack for the middle
 *        distance.
 */
void BattleEnemyMirageActor::update_enemy_mirage_light_follow_up()
{
    FieldVec4A position;
    FieldVec4A position2;

    switch (action_step)
    {
    case 0:
        position = this->position;
        position2 = target->position;

        if (position.y - position2.y < 150.0f && resident_random_fraction() <= 0.8f)
        {
            action = 1;
            battle_actor_set_state((Battle2A0720Object4*)this, 5);
            has_attack_connected = 0;
            clear_attack_hits();
            set_motion(action * 8 + 40, 0.0f, 0, 0);
            next_state = 0;
            func_002709E0(0, 0);
            return;
        }

        action_step++;
        break;
    case 1:
        BattleActionData* action_data = this->action_data[action];
        action_data->knockback_forward = 0xF;
        action_data->knockback_up = 0x2D;
        action_step++;
        break;
    case 2:
        if (!(battle_get_part_frame(&part_set) < 15.0f))
        {
            BattleActionData* action_data2 = this->action_data[action];
            action_data2->knockback_forward = 40;
            action_data2->knockback_up = 60;
            action_step++;
        }

        break;
    }
}

/**
 * @brief Run a light attack. When the target is high above her she switches to the follow-up attack.
 */
void BattleEnemyMirageActor::update_enemy_mirage_light_attack()
{
    if (action_step == 0)
    {
        FieldVec4A position = this->position;
        FieldVec4A position2 = target->position;

        if (!(position.y - position2.y < 150.0f))
        {
            action = 3;
            battle_actor_set_state((Battle2A0720Object4*)this, 5);
            has_attack_connected = 0;
            clear_attack_hits();
            turn_to_actor(target, 0.0f);
            set_motion(action * 8 + 40, 0.0f, 0, 0);
            next_state = 0;
            func_002709E0(0, 0);
            return;
        }

        if (action == 3)
        {
            action = 1;
            battle_actor_set_state((Battle2A0720Object4*)this, 5);
            has_attack_connected = 0;
            clear_attack_hits();
            set_motion(action * 8 + 40, 0.0f, 0, 0);
            next_state = 0;
            func_002709E0(0, 0);
        }

        action_step++;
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
        update_enemy_mirage_light_attack();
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
        update_enemy_mirage_light_follow_up();
        break;
    case 6:
        if (try_enemy_mirage_follow_up_attack() == 0)
        {
            break;
        }

        return;
    }

    this->BattleEnemyActor::update_attack();
}

/**
 * @brief Stop Blazing Cannon: release the sequence and let its effect and attack fade.
 */
void BattleEnemyMirageActor::stop_enemy_mirage_blazing_cannon()
{
    BattleSequencer* sequencer = this->sequencer;

    if (sequencer != 0)
    {
        sequencer->signals[6] = 1;
    }

    release_sequencer(3);

    if (g_battle->status->phase <= 5)
    {
        BattleEffect* skill_effect = this->skill_effect.object;

        if (skill_effect != 0)
        {
            bool is_loaded = this->skill_effect.is_registered();

            if (is_loaded != 0)
            {
                skill_effect->unk1dd = 1;
            }

            this->skill_effect.clear();
        }
    }
    else
    {
        this->skill_effect.object = 0;
    }

    if (g_battle->status->phase <= 5)
    {
        cannon_attack.release(0.035714287f);
    }
    else
    {
        cannon_attack.object = 0;
    }
}

/**
 * @brief Stop a skill: release the sequence and let the effect fade.
 */
void BattleEnemyMirageActor::stop_enemy_mirage_skill()
{
    release_sequencer(3);

    if (g_battle->status->phase <= 5)
    {
        skill_effect.release(0.035714287f);
    }
    else
    {
        skill_effect.object = 0;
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
            stop_enemy_mirage_blazing_cannon();
            break;
        default:
            stop_enemy_mirage_skill();
            break;
        }
    }

    ((BattleEnemyActor*)this)->reset_enemy_plan_on_state_change(new_state, previous_state);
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
