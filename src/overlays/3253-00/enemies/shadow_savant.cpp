#include "overlays/3253-00/enemies/shadow_savant.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_vectors.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/character_voice.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/system/battle_setup.h"

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;
struct ResidentSoundEmitter;

class BattleEnemyActor;
struct BattlePartSet;
struct Obj27E060;

struct Battle270480Object4;
struct Battle321C90Object7;
struct Battle321F10Object2;
struct Battle321F10Object5;
struct Battle322150Target;
class Battle322D90Object12;
struct Battle322D90Object2;
class Battle322D90Object4;
struct Battle322D90Object5;
struct Battle322D90Object6;

extern u8 D_3E67D0[];
extern u8 D_3E67F0[];
extern u8 D_3E6808[];
extern u8 D_3E6818[];
extern u8 D_3E6830[];
extern u8 D_3E6840[];

class Battle321C90Object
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
    Battle321C90Object7* unk50;
    u8 unk54[0xC];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x1F0];
    s32 unk290;
    s32 unk294;
    s32 unk298;
    float unk29c;
    u8 unk2a0[0x94];
    s32 unk334;
    BattleShadowSavantActor* unk338;
    u8 unk33c[0x51];
    s8 unk399;
    u8 unk39a[0x5];
    s8 unk39f;
    s8 unk3a0;
    s8 unk3a1;
    u8 unk3a2[0xB2];
    s8 unk458;
};

struct Battle321C90Object2Base
{
    u8 unk00[0x18];
};

class Battle321C90Object2 : public Battle321C90Object2Base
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
};

struct Battle321C90Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
};

struct Battle321C90Object7
{
    u8 unk00[0x7C];
    s32 unk7c;
};

struct Battle321C90Object4
{
    FieldVec4A unk00;
};

struct Battle321C90Object5
{
    FieldVec4A unk00;
};

struct Battle321C90Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    Battle321C90Object* unk0c;
};

/**
 * @brief Create an effect from the enemy's records.
 * @param self Enemy.
 * @param files Record numbers of the model and the shape, and flags.
 * @param position Position, or null.
 * @param rotation Rotation, or null.
 * @param parent Model to follow, or zero.
 * @param handle Receives slot and serial of the effect, or null.
 * @param duration Life time in ticks. Zero and negative values select other end rules.
 * @return The effect, or null if it could not be made.
 */
void* create_shadow_savant_effect(BattleShadowSavantActor* self, Battle321C90Object3* files, Battle321C90Object4* position, Battle321C90Object5* rotation,
                                  s32 parent, Battle321C90Object6* handle, float duration)
{
    s32 serial;
    bool has_failed;
    Battle321C90Object* effect;
    s32 slot;
    s32 pool;
    bool owns_shape_data;
    s32 shape_index;
    void* records;
    s32 shape_data;
    void* effects;
    effect = (Battle321C90Object*)operator new(0x450, 630, D_3E73E0);

    if (effect != 0)
    {
        effect = (Battle321C90Object*)func_003AE200(effect);
    }

    slot = -1;
    serial = -1;
    pool = -1;

    if (effect != 0)
    {
        has_failed = 1;
        effect->unk334 = (s32)self->target;
        effect->unk338 = self;
        ((Battle321C90Object2*)&effect->unk290)->func_slot2C();
        effect->unk399 = files->unk08;

        if (parent == 0)
        {
            pool = 2;
        }
        else
        {
            pool = 4;
            effect->unk50->unk7c = parent;
        }

        if (duration < 0.0f)
        {
            owns_shape_data = 1;
        }
        else if (duration == 0.0f)
        {
            owns_shape_data = 0;
            effect->unk298 = 3;
            effect->unk29c = 0.0f;
        }
        else
        {
            effect->unk298 = 1;
            owns_shape_data = 1;
            effect->unk29c = duration;
        }

        effect->unk458 = owns_shape_data;
        effect->unk39f = 1;
        effect->unk3a1 = 1;
        effect->unk3a0 = 1;

        if (position != 0)
        {
            effect->unk60 = position->unk00;
        }

        if (rotation != 0)
        {
            effect->unk90 = rotation->unk00;
        }

        shape_index = files->unk04;
        records = &self->effect_records;
        shape_data = shape_index >= 0 ? battle_get_indexed_entry((BattleIndexedData*)records, shape_index) : 0;

        if (effect->func_slot54(battle_get_indexed_entry((BattleIndexedData*)records, files->unk00), shape_data, 0, 0) & 0xFF)
        {
            effects = g_battle->app->effects;
            slot = battle_add_effect((Battle243E90Object3*)effects, effect, 1, pool);

            if (slot >= 0)
            {
                effect->unk290 = pool;
                effect->unk294 = slot;
                serial = battle_get_effect_serial((Battle243E00Object2*)effects, pool, slot);
                has_failed = 0;
            }
        }

        if (has_failed)
        {
            if (effect != 0)
            {
                effect->func_slot08(1);
            }

            effect = 0;
            FlushCache(0);
        }
    }

    if (handle != 0)
    {
        handle->unk00 = slot;
        handle->unk04 = serial;
        handle->unk08 = pool;
        handle->unk0c = effect;
    }

    return effect;
}

struct Battle321F10Object5
{
    u8 unk00[0x50];
    u16 unk50;
};

struct Battle321F10Object2
{
    u8 unk00[0x78];
    BattleActor* unk78[11];
};

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Hit every opponent near the enemy.
 *
 * Each one can be hit again only after a delay.
 *
 * @param self Enemy.
 */
void hit_actors_near_shadow_savant(BattleShadowSavantActor* self)
{
    FieldVec4A position = self->position;
    position.y -= 0.5f * self->height;
    float hit_delay = (float)(s32)((Battle321F10Object5*)self->action_data[self->action])->unk50;

    if (hit_delay <= 0.001f)
    {
        hit_delay = 3.4028235e38f;
    }

    Battle321F10Object2* characters = (Battle321F10Object2*)g_battle->app->characters;

    for (s32 i = 0; i < 11; i++)
    {
        BattleActor* member = characters->unk78[i];

        if (member != 0 && member->is_enemy == 0)
        {
            if (self->hit_delays[i] <= 0.0f)
            {
                if (!battle_actor_is_down(member) && !is_out_of_battle((const BattleObjectB84*)member) &&
                    battle_point_near_actor((Battle3ACC50Object*)&position, (Battle3ACC50Object2*)member, 150.0f))
                {
                    FieldVec4A direction;
                    FieldVec4A other_position = member->position;
                    other_position.y -= 0.5f * member->height;
                    direction = other_position;
                    subtract_xyz(&direction, &position, &direction);
                    func_004EA000(&direction);
                    scale_vector(direction, member->radius);
                    direction.x += other_position.x;
                    direction.y += other_position.y;
                    direction.z += other_position.z;
                    direction.w = other_position.w;
                    battle_apply_attack_hit(self, member, &direction, 1, self->action, 0, 0x100, 0, 0);
                    self->hit_delays[i] = hit_delay;
                }
            }
            else
            {
                self->hit_delays[i] -= D_1B66B4;
            }
        }
    }
}

struct Battle322150Target
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x2F0];
    s32 unk360;
    u8 unk364[0x38];
    s8 unk3a9;
    u8 unk39d_old[0x13];
};

struct Battle322150Object15
{
    float unk00;
    u8 unk04[0x24];
    float unk28;
    u8 unk2c[0x14];
};

struct Battle322150Offset
{
    float x;
    float y;
    float z;
};

extern Battle322150Offset D_3E6850[];

/**
 * @brief Set the first three components of a vector, leaving w alone.
 * @param out Vector to write.
 * @param x X component.
 * @param y Y component.
 * @param z Z component.
 */
static inline void set_xyz(FieldVec4A* out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

/** @brief Run skill 2: send three attacks out in a growing circle. */
void BattleShadowSavantActor::update_skill_2()
{
    if (g_battle->status->phase >= 5)
    {
        action_step = 100;

        for (s32 i = 0; i < 3; i++)
        {
            if (battle_is_effect_loaded((Battle243D50Object*)(void*)g_battle->app->effects, orbit_attacks[i].pool, orbit_attacks[i].slot,
                                        orbit_attacks[i].serial) == 0)
            {
                orbit_attacks[i].slot = -1;
                orbit_attacks[i].serial = -1;
                orbit_attacks[i].pool = -1;
                orbit_attacks[i].object = 0;
            }

            Battle322150Target* orbit_attack = (Battle322150Target*)orbit_attacks[i].object;

            if (is_other_object(orbit_attack, 0) != 0)
            {
                orbit_attack->unk3a9 = 1;
                orbit_attack->unk360 = 0x3D124925;
                orbit_attacks[i].object = 0;
            }
        }
    }

    switch (action_step)
    {
    case 0:
        unk3030 = (s32)start_actor_sequencer(this, (void*)battle_get_indexed_entry(&effect_records, (s32)0x24));
        is_orbiting = 1;
        action_step++;
        break;
    case 1:
    {
        BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 0x28);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
        {
            action_step++;

            for (s32 i = 0; i < 3; i++)
            {
                FieldVec4A vector;
                FieldVec4A position;
                const Battle322150Offset* offset = &D_3E6850[i];
                set_xyz(&vector, offset->x, offset->y, offset->z);
                vector.w = 1.0f;
                vu0_dot_matrix_rows((void*)((s32)sound_emitter + 0x90), &vector, &position);
                u8* rotation = (u8*)get_rotation();
                float delay = 20.0f;
                orbit_attacks[i].object = (BattleGeneralAttack*)(Battle322150Target*)battle_enemy_create_attack(
                    this, (Battle27BF90Object6*)D_3E6840, 4, (Battle27BF90Object7*)&position, (Battle27BF90Object8*)rotation, (s32)model,
                    (Battle27BF90Object9*)&orbit_attacks[i], delay);
            }

            orbit_angle = 0.0f;
            orbit_scale = 1.0f;
        }

        break;
    }
    case 2:
    {
        FieldVec4A orbit_matrix[4];
        Battle322150Object15 scale_matrix;
        FieldVec4A forward;
        orbit_angle += 0.0418879f;
        func_004CFEE0(&orbit_matrix, orbit_angle);
        func_004EA970(&scale_matrix);
        orbit_scale += 1.6f;
        scale_matrix.unk00 = orbit_scale;
        scale_matrix.unk28 = orbit_scale;
        void* operand3241_0 = &orbit_matrix;
        vu0_multiply_matrix(operand3241_0, &orbit_matrix, &scale_matrix);

        for (s32 i = 0; i < 3; i++)
        {
            clear_vector((LibVector4*)&forward);
            const Battle322150Offset* offset = &D_3E6850[i];
            set_xyz(&forward, offset->x, offset->y, offset->z);
            vu0_dot_matrix_rows(&orbit_matrix, &forward, &forward);
            const FieldVec4A* origin = &this->position;
            forward.x += origin->x;
            forward.y += origin->y;
            forward.z += origin->z;
            forward.w = origin->w;

            if (battle_is_effect_loaded((Battle243D50Object*)(void*)g_battle->app->effects, orbit_attacks[i].pool, orbit_attacks[i].slot,
                                        orbit_attacks[i].serial) == 0)
            {
                orbit_attacks[i].slot = -1;
                orbit_attacks[i].serial = -1;
                orbit_attacks[i].pool = -1;
                orbit_attacks[i].object = 0;
            }

            Battle322150Target* orbit_attack = (Battle322150Target*)orbit_attacks[i].object;

            if (is_other_object(orbit_attack, 0) != 0)
            {
                orbit_attack->unk60 = forward;
            }
        }

        if (battle_part_is_finished((BattlePartSet*)part_set.parts))
        {
            for (s32 i = 0; i < 3; i++)
            {
                orbit_attacks[i].object = 0;
            }

            is_orbiting = 0;
        }

        break;
    }
    }

    battle_enemy_update_action(this);
}

/** @brief Run skill 1: play an effect that follows a joint, with sound. */
void BattleShadowSavantActor::update_skill_1()
{
    FieldVec4A joint_position;
    FieldVec4A joint_position2;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
        BattleModelEffect* effect = skill_effect.get();

        if (is_other_object(effect, 0) != 0)
        {
            effect->release();
            skill_effect.object = 0;
        }
    }

    switch (action_step)
    {
    case 0:
        battle_enemy_play_voice(this, 0x11B7);
        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = &action_data[action]->timings[1];

        if (!(battle_get_part_frame(&part_set) < (float)(u32)timing->start_frame))
        {
            action_step++;
            LibTransform* joint = (LibTransform*)control_joint2;

            if (joint == 0)
            {
                func_115C20(454, D_3E73E0, 0x18A9A, 0, 0, 0, 0);
            }

            if (!joint->matrix_ready)
            {
                joint->update_transform_matrix();
            }

            joint_position.x = joint->transform.m[0][3];
            joint_position.y = joint->transform.m[1][3];
            joint_position.z = joint->transform.m[2][3];
            joint_position.w = 1.0f;
            s32 parent = (s32)model;
            FieldVec4A size(1.0f, 1.0f, 1.0f, 1.0f);
            skill_effect.object =
                (BattleModelEffect*)create_enemy_effect(this, 0x1C, (Battle27C2A0Object4*)&joint_position, (Battle27C2A0Object5*)&rotation,
                                                        (Battle27C2A0Object6*)&size, parent, (Battle27C2A0Object7*)&skill_effect.slot);
            BattleModelEffect* effect2 = skill_effect.get();

            if (is_other_object(effect2, 0) != 0)
            {
                sound_handle = resident_sound_play_at(g_sound, 0x1B4, (ResidentSoundEmitter*)(s32)effect2->sound_emitter, 0, 0, 90, 0x5DC);
            }
        }

        break;
    case 2:
        if (is_other_object(skill_effect.get(), 0) != 0)
        {
            LibTransform* joint2 = (LibTransform*)control_joint2;

            if (joint2 == 0)
            {
                func_115C20(475, D_3E73E0, 0x18A9A, 0, 0, 0, 0);
            }

            if (!joint2->matrix_ready)
            {
                joint2->update_transform_matrix();
            }

            joint_position2.x = joint2->transform.m[0][3];
            joint_position2.y = joint2->transform.m[1][3];
            joint_position2.z = joint2->transform.m[2][3];
            joint_position2.w = 1.0f;
            skill_effect.object->position = joint_position2;
        }

        break;
    }

    battle_enemy_update_action(this);
}

void set_model_render_mode(Battle270480Object4* self, u8 value);

/** @brief Run the special attack: fade out, hit everyone nearby and fade in again. */
void BattleShadowSavantActor::update_special_attack_1()
{
    float marker;
    float marker2;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        get_motion_marker(&part_set, &marker);

        if (!(marker < 1.0f))
        {
            action_step++;
            model_effect.object =
                (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E6818, (Battle27BD10Object4*)&position, (Battle27BD10Object5*)&rotation,
                                                         (s32)model, (Battle27BD10Object6*)&model_effect.slot, 0.0f);
            BattleEffect* glow = model_effect.get();

            if (is_other_object(glow, 0) != 0)
            {
                loop_motion_section((BattleActor*)glow, 2, 0, 0, 0);
            }

            skill_effect.object = (BattleModelEffect*)create_enemy_effect(this, 0x1B, (Battle27C2A0Object4*)&position, (Battle27C2A0Object5*)&rotation,
                                                                          (Battle27C2A0Object6*)D_3E6830, (s32)model, (Battle27C2A0Object7*)&skill_effect.slot);
            BattleModelEffect* effect = skill_effect.get();

            if (is_other_object(effect, 0) != 0)
            {
                sound_handle = resident_sound_play_at(g_sound, 0x1B4, (ResidentSoundEmitter*)(s32)effect->sound_emitter, 0, 0, 90, 0x5DC);
            }

            set_motion_hold(&part_set, 1);
            memset(hit_delays, 0, 0x2C);
            action_timer = 1.0f;
            set_model_render_mode((Battle270480Object4*)this, 2);
        }

        break;
    case 1:
        if (invincibility_timer < 20.0f)
        {
            invincibility_timer = 20.0f;
        }

        if (!(action_timer < 0.0f))
        {
            float brightness = action_timer;
            brightness -= 0.05f * D_1B66B4;

            if (brightness < 0.0f)
            {
                brightness = 0.0f;
            }

            battle_effect_body_set_color((Battle270810Object6*)this, &FieldVec4A(brightness, brightness, brightness, brightness));
            action_timer = brightness;
        }

        hit_actors_near_shadow_savant(this);
        marker2 = 1.0f;
        BattleEffect* glow2 = model_effect.get();

        if (is_other_object(glow2, 0) != 0)
        {
            get_motion_marker(&glow2->part_set, &marker2);
        }

        if (!(marker2 < 1.0f))
        {
            action_step++;
            set_motion_hold(&part_set, 0);
            resume_motion(&part_set);
        }

        break;
    case 2:
        if (action_timer < 1.0f)
        {
            float brightness2 = action_timer;
            brightness2 += 0.05f * D_1B66B4;

            if (!(brightness2 <= 1.0f))
            {
                brightness2 = 1.0f;
            }

            battle_effect_body_set_color((Battle270810Object6*)this, &FieldVec4A(brightness2, brightness2, brightness2, brightness2));
            action_timer = brightness2;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle322D90Object8
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x8];
    s32 unk58;
    u8 unk5c[0x30];
    u8 unk90[352];

    u8* get_unk90()
    {
        return unk90;
    }

    u8 unk1f0[48];
    Battle322D90Object4* unk220;
    u8 unk224[0x346];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x106];
    float unk678;
    u8 unk67c[0x574];
    s32 unkbf8[2281];
    u8 unk2f9c_old[0x10];
    s32 unk2f9c;
    s32 unk2fa0;
    s32 unk2fa4;
    Battle322D90Object2* unk2fa8;
    u8 unk2fac[0x4C];
    s32 unk2ff8;
    s32 unk2ffc;
    s32 unk3000;
    Battle322D90Object5* unk3004;
    s32 unk3008;
    s32 unk300c;
    s32 unk3010;
    Battle322D90Object6* unk3014;
    u8 unk3018[0x10];
    s32 unk3028;
};

struct Battle322D90Object2
{
    u8 unk00[0x5C];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x300];
    s32 unk360;
    u8 unk364[0x38];
    s8 unk3a9;
};

struct Battle322D90Object3
{
    u8 unk00[0x2];
    u16 unk02;
};

class Battle322D90Object4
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

struct Battle322D90Object5
{
    u8 unk00[0x5C];
    Battle322D90Object12* unk58;
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x210];
    u8 unk290[0xFE];
    s8 unk39a;

    void set_unk39a(s8 value)
    {
        unk39a = value;
    }

    u8 unk39b[0xC1];
    FieldVec4A unk460;
};

class Battle322D90Object12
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

    virtual void func_slot44(s32 value0);
};

struct Battle322D90Object6
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x325];
    s8 unk3a1;
    u8 unk396_old[0x1A];
};

struct Battle322D90Object7
{
    u8 unk00[0x2];
    u16 unk02;
};

/** @brief Run the attacks: a blast in front of the enemy, or a ball that grows in the hand and is thrown. */
void BattleShadowSavantActor::update_attack()
{
    Battle322D90Object8* self = (Battle322D90Object8*)this;
    FieldVec4A forward;
    FieldVec4A joint_position;
    FieldVec4A rotation;
    FieldVec4A no_scale;
    FieldVec4A joint_position2;

    if (g_battle->status->phase >= 5)
    {
        self->unk570 = 100;

        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2fa4, self->unk2f9c, self->unk2fa0) == 0)
        {
            self->unk2f9c = -1;
            self->unk2fa0 = -1;
            self->unk2fa4 = -1;
            self->unk2fa8 = 0;
        }

        Battle322D90Object2* target = self->unk2fa8;

        if (is_other_object(target, 0) != 0)
        {
            target->unk3a9 = 1;
            target->unk360 = 0x3D124925;
            self->unk2fa8 = 0;
        }
    }

    u8 action = self->unk561;

    if (action == 1)
    {
        switch (self->unk570)
        {
        case 0:
            forward.x = 0.0f;
            forward.y = 0.0f;
            forward.z = 200.0f;
            forward.w = 1.0f;
            vu0_dot_matrix_rows((void*)(self->unk58 + 0x90), &forward, &forward);
            self->unk2fa8 = (Battle322D90Object2*)battle_enemy_create_attack((BattleEnemyActor*)self, (Battle27BF90Object6*)D_3E67D0, 4,
                                                                             (Battle27BF90Object7*)&forward, (Battle27BF90Object8*)self->get_unk90(),
                                                                             self->unk50, (Battle27BF90Object9*)&self->unk2f9c, 30.0f);
            self->unk570++;
            break;
        case 1:
            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 35.0f))
            {
                self->unk570++;

                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk2fa4, self->unk2f9c, self->unk2fa0) == 0)
                {
                    self->unk2f9c = -1;
                    self->unk2fa0 = -1;
                    self->unk2fa4 = -1;
                    self->unk2fa8 = 0;
                }

                Battle322D90Object2* orbit_attacks = self->unk2fa8;

                if (is_other_object(orbit_attacks, 0) != 0)
                {
                    self->unk3028 = resident_sound_play_at(g_sound, 0x1C1, orbit_attacks->unk58, 0, 0, 0x7F, 0);
                    self->unk2fa8 = 0;
                }
            }

            break;
        }
    }
    else if (action == 6)
    {
        switch (self->unk570)
        {
        case 0:
            Battle322D90Object3* target7 = (Battle322D90Object3*)(self->unkbf8[action] + 0x20);

            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)target7->unk02))
            {
                self->unk570++;
                Battle322D90Object4* left_finger_joint = self->unk220;

                if (left_finger_joint == 0)
                {
                    func_115C20(228, D_3E73E0, 0x18A9A, 0, 0, 0, 0);
                }

                if (left_finger_joint->unk61 == 0)
                {
                    left_finger_joint->func_slot60();
                }

                joint_position.x = left_finger_joint->unk9c;
                joint_position.y = left_finger_joint->unkac;
                joint_position.z = left_finger_joint->unkbc;
                joint_position.w = 1.0f;
                func_004E64E0(&rotation, (void*)(self->unk58 + 0x90));
                self->unk3004 = (Battle322D90Object5*)battle_enemy_create_flight((Battle27B490Object5*)self, (Battle27B490Object6*)D_3E67F0, 700.0f,
                                                                                 (Battle27B490Object7*)&joint_position, (Battle27B490Object8*)&rotation,
                                                                                 &FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f), (Battle27B490Object9*)&self->unk2ff8);

                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk3000, self->unk2ff8, self->unk2ffc) == 0)
                {
                    self->unk2ff8 = -1;
                    self->unk2ffc = -1;
                    self->unk3000 = -1;
                    self->unk3004 = 0;
                }

                Battle322D90Object5* flight = self->unk3004;

                if (is_other_object(flight, 0) != 0)
                {
                    flight->unk39a = 0;
                    set_hit_flash((Battle3B4160Object*)self->unk3004->unk290, 6, 0);
                    no_scale.x = 0.0f;
                    no_scale.y = 0.0f;
                    no_scale.z = 0.0f;
                    no_scale.w = 0.0f;
                    self->unk3004->unk58->func_slot44((s32)&no_scale);
                    self->unk3004->unk70 = no_scale;
                }

                joint_position.x = left_finger_joint->unk9c;
                joint_position.y = left_finger_joint->unkac;
                float z = left_finger_joint->unkbc;
                clear_vector((LibVector4*)&rotation);
                joint_position.z = z;
                joint_position.w = 1.0f;
                rotation.w = 1.0f;
                self->unk3014 = (Battle322D90Object6*)create_shadow_savant_effect((BattleShadowSavantActor*)self, (Battle321C90Object3*)D_3E6808,
                                                                                  (Battle321C90Object4*)&joint_position, (Battle321C90Object5*)&rotation,
                                                                                  self->unk50, (Battle321C90Object6*)&self->unk3008, 0.0f);

                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk3010, self->unk3008, self->unk300c) == 0)
                {
                    self->unk3008 = -1;
                    self->unk300c = -1;
                    self->unk3010 = -1;
                    self->unk3014 = 0;
                }

                Battle322D90Object6* model_effect = self->unk3014;

                if (is_other_object(model_effect, 0) != 0)
                {
                    model_effect->unk3a1 = 1;
                }

                self->unk678 = 0.0f;
            }

            break;
        case 1:
            Battle322D90Object4* left_finger_joint2 = self->unk220;

            if (left_finger_joint2 == 0)
            {
                func_115C20(274, D_3E73E0, 0x18A9A, 0, 0, 0, 0);
            }

            if (left_finger_joint2->unk61 == 0)
            {
                left_finger_joint2->func_slot60();
            }

            BattleState* battle = g_battle;
            joint_position2.x = left_finger_joint2->unk9c;
            joint_position2.y = left_finger_joint2->unkac;
            joint_position2.z = left_finger_joint2->unkbc;
            joint_position2.w = 1.0f;

            if (battle_is_effect_loaded((Battle243D50Object*)battle->app->effects, self->unk3000, self->unk2ff8, self->unk2ffc) == 0)
            {
                self->unk2ff8 = -1;
                self->unk2ffc = -1;
                self->unk3000 = -1;
                self->unk3004 = 0;
            }

            Battle322D90Object5* flight2 = self->unk3004;

            if (is_other_object(flight2, 0) != 0)
            {
                flight2->unk60 = joint_position2;
            }

            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk3010, self->unk3008, self->unk300c) == 0)
            {
                self->unk3008 = -1;
                self->unk300c = -1;
                self->unk3010 = -1;
                self->unk3014 = 0;
            }

            Battle322D90Object6* model_effect2 = self->unk3014;

            if (is_other_object(model_effect2, 0) != 0)
            {
                model_effect2->unk60 = joint_position2;
            }

            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk3000, self->unk2ff8, self->unk2ffc) == 0)
            {
                self->unk2ff8 = -1;
                self->unk2ffc = -1;
                self->unk3000 = -1;
                self->unk3004 = 0;
            }

            if (is_other_object(self->unk3004, 0) != 0)
            {
                float growth = self->unk678;
                growth += 0.016666668f * D_1B66B4;
                float shown_growth = growth;

                if (!(shown_growth < 1.0f))
                {
                    shown_growth = 1.0f;
                }

                const FieldVec4A* size = &FieldVec4A(shown_growth, shown_growth, shown_growth, 1.0f);
                self->unk3004->unk70 = *size;
                self->unk678 = shown_growth;
            }

            Battle322D90Object7* timing = (Battle322D90Object7*)(self->unkbf8[self->unk561] + 0x20);

            if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 75.0f + (float)(u32)timing->unk02))
            {
                self->unk570++;

                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, self->unk3000, self->unk2ff8, self->unk2ffc) == 0)
                {
                    self->unk2ff8 = -1;
                    self->unk2ffc = -1;
                    self->unk3000 = -1;
                    self->unk3004 = 0;
                }

                if (is_other_object(self->unk3004, 0) != 0)
                {
                    const FieldVec4A* range = &FieldVec4A(24.0f, 0.0f, 24.0f, 1.0f);
                    self->unk3004->unk460 = *range;
                    self->unk3004->set_unk39a(2);
                    self->unk3004 = 0;
                }

                resident_sound_play_at(g_sound, 0x1D6, (ResidentSoundEmitter*)self->unk58, 0, 0, 0x7F, -0x7D0);
            }

            break;
        }
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

void set_model_render_mode(Battle270480Object4* self, u8 value);

/**
 * @brief Fade out all effects, make the enemy visible and stop the sound.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleShadowSavantActor::on_state_change(u8 new_state, u8 previous_state)
{
    FieldVec4A color;
    s32 old_state = previous_state;

    if (old_state == 0xC)
    {
        for (s32 i = 0; i < 3; i++)
        {
            BattleGeneralAttack* attack = orbit_attacks[i].get();

            if (is_other_object(attack, 0) != 0)
            {
                attack->is_fading = 1;
                attack->fade_rate = 0.035714287f;
                orbit_attacks[i].object = 0;
            }
        }

        s32 release_delay = 0;

        if (is_orbiting == 0)
        {
            is_orbiting = 0;
            release_delay = 150;
        }

        void* sequencer = (void*)unk3030;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, release_delay);
            unk3030 = 0;
        }
    }
    else if (old_state == 0xD)
    {
        color.x = 1.0f;
        color.y = 1.0f;
        color.z = 1.0f;
        color.w = 1.0f;
        battle_effect_body_set_color((Battle270810Object6*)this, &color);
        set_model_render_mode((Battle270480Object4*)this, 0);
    }

    BattleGeneralFlight* flight = this->flight.get();

    if (is_other_object(flight, 0) != 0)
    {
        flight->is_fading = 1;
        flight->fade_rate = 0.035714287f;
        this->flight.object = 0;
    }

    BattleEffect* model_effect = this->model_effect.get();

    if (is_other_object(model_effect, 0) != 0)
    {
        model_effect->is_fading = 1;
        model_effect->fade_rate = 0.035714287f;
        this->model_effect.object = 0;
    }

    BattleModelEffect* skill_effect = this->skill_effect.get();

    if (is_other_object(skill_effect, 0) != 0)
    {
        skill_effect->release();
        this->skill_effect.object = 0;
    }

    s32 sound_handle = this->sound_handle;

    if (sound_handle >= 0)
    {
        resident_sound_stop(g_sound, sound_handle, 0);
        this->sound_handle = -1;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Pick the variant from the character number and clear the effects. */
void BattleShadowSavantActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x3B:
        variant = 0;
        break;
    case 0x176:
        variant = 1;
        break;
    case 0x177:
        variant = 2;
        break;
    case 0x178:
        variant = 3;
        break;
    case 0x179:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
