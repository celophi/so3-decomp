#include "overlays/3454-00/enemies/shadow_savant.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/system/battle_setup.h"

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
struct Battle321F10Object3;
struct Battle321F10Object5;
struct Battle322150Target;
struct Battle3226B0Object;
class Battle3226B0Object3;
class Battle322D90Object12;
struct Battle322D90Object2;
class Battle322D90Object4;
struct Battle322D90Object5;
struct Battle322D90Object6;
struct Battle323560Object3;
struct Battle323560Object4;

extern u8 D_3E2CF0[];
extern u8 D_3E2D10[];
extern u8 D_3E2D28[];
extern u8 D_3E2D38[];
extern u8 D_3E2D50[];
extern u8 D_3E2D60[];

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
    u8 unk33c[0x5D];
    s8 unk399;
    u8 unk39a[0x5];
    s8 unk39f;
    s8 unk3a0;
    s8 unk3a1;
    u8 unk3a2[0xB6];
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
    effect = (Battle321C90Object*)operator new(0x460, 0);

    if (effect != 0)
    {
        effect = (Battle321C90Object*)func_003B3430(effect);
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

struct Battle321F10Object4
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4F1];
    u8 unk561;
    u8 unk562[0x136];
    float unk698;

    float get_unk698() const
    {
    return unk698;
    }

    u8 unk69c[0x55C];
    Battle321F10Object5* unkbf8[2293];
    float unk2fcc[1];
};

struct Battle321F10Object5
{
    u8 unk00[0x50];
    u16 unk50;
};

struct Battle321F10Object2
{
    u8 unk00[0x78];
    Battle321F10Object3* unk78[1];
};

struct Battle321F10Object3
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x174];
    float unk698;

    float get_unk698() const
    {
    return unk698;
    }
};

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Hit every opponent near the enemy.
 *
 * Each one can be hit again only after a delay.
 *
 * @param self Enemy.
 */
void hit_actors_near_shadow_savant(Battle321F10Object4* self)
{
    FieldVec4A position;
    FieldVec4A direction;
    FieldVec4A other_position;
    position = self->unk60;
    position.y -= 0.5f * self->get_unk698();
    float hit_delay = (float)(s32)self->unkbf8[self->unk561]->unk50;

    if (hit_delay <= 0.001f)
    {
        hit_delay = 3.4028235e38f;
    }

    Battle321F10Object2* characters = (Battle321F10Object2*)g_battle->app->characters;
    s32 i = 0;

    while (i < 0xB)
    {
        Battle321F10Object3* member = characters->unk78[i];

        if (member != 0 && battle_get_side((BattleActor*)member, 0) == 0)
        {
            float hit_delay2 = self->unk2fcc[i];

            if (hit_delay2 <= 0.0f)
            {
                if (!battle_actor_is_down((BattleActor*)member) && !is_out_of_battle((const BattleObjectB84*)member) &&
                    battle_point_near_actor((Battle3ACC50Object*)&position, (Battle3ACC50Object2*)member, 150.0f))
                {
                    other_position = member->unk60;
                    other_position.y -= 0.5f * member->get_unk698();
                    direction = other_position;
                    direction.x = position.x - direction.x;
                    direction.y = position.y - direction.y;
                    direction.z = position.z - direction.z;
                    direction.w = position.w;
                    func_004CF5E0(&direction);
                    vu0_scale_and_add_xyz(&direction, &direction, &other_position, member->unk520);
                    battle_apply_attack_hit(self, member, &direction, 1, self->unk561, 0, 0x100, 0, 0);
                    self->unk2fcc[i] = hit_delay;
                }
            }
            else
            {
                self->unk2fcc[i] = hit_delay2 - D_1B6688;
            }
        }

        i++;
    }
}

struct Battle322150Target
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x2F0];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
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

extern Battle322150Offset D_3E2D70[];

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
                const Battle322150Offset* offset = &D_3E2D70[i];
                set_xyz(&vector, offset->x, offset->y, offset->z);
                vector.w = 1.0f;
                vu0_dot_matrix_rows((void*)((s32)sound_emitter + 0x90), &vector, &position);
                u8* rotation = (u8*)get_rotation();
                float delay = 20.0f;
                orbit_attacks[i].object = (BattleGeneralAttack*)(Battle322150Target*)battle_enemy_create_attack(
                    this, (Battle27BF90Object6*)D_3E2D60, 4, (Battle27BF90Object7*)&position, (Battle27BF90Object8*)rotation, (s32)model,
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
        func_004CFF50(&scale_matrix);
        orbit_scale += 1.6f;
        scale_matrix.unk00 = orbit_scale;
        scale_matrix.unk28 = orbit_scale;
        void* operand3241_0 = &orbit_matrix;
        vu0_multiply_matrix(operand3241_0, &orbit_matrix, &scale_matrix);

        for (s32 i = 0; i < 3; i++)
        {
            clear_vector((LibVector4*)&forward);
            const Battle322150Offset* offset = &D_3E2D70[i];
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

struct Battle3226B0Object
{
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    u8 unk70[0x130];
    float unk1a0;
    u8 unk1a4[0x45];
    s8 unk1e9;
};

class Battle3226B0Object3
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

/** @brief Run skill 1: play an effect that follows a joint, with sound. */
void BattleShadowSavantActor::update_skill_1()
{
    FieldVec4A position;
    FieldVec4A joint_position;
    FieldVec4A position2;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;

        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, skill_effect_pool, skill_effect_slot, skill_effect_serial) == 0)
        {
            skill_effect_slot = -1;
            skill_effect_serial = -1;
            skill_effect_pool = -1;
            this->skill_effect = 0;
        }

        Battle3226B0Object* target = (Battle3226B0Object*)this->skill_effect;

        if (is_other_object(target, 0) != 0)
        {
            target->unk1e9 = 1;
            target->unk1a0 = 0.25f;
            this->skill_effect = 0;
        }
    }

    switch (action_step)
    {
    case 0:
        battle_enemy_play_voice(this, 0x165A);
        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 40);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
        {
            action_step++;
            Battle3226B0Object3* target4 = (Battle3226B0Object3*)this->control_joint2;

            if (target4->unk61 == 0)
            {
                target4->func_slot60();
            }

            position.x = target4->unk9c;
            position.y = target4->unkac;
            position.z = target4->unkbc;
            position.w = 1.0f;
            s32 model = (s32)this->model;
            position2.x = 1.0f;
            position2.y = 1.0f;
            position2.z = 1.0f;
            position2.w = 1.0f;
            this->skill_effect = (Battle3226B0Object*)create_enemy_effect(this, 0x1C, (Battle27C2A0Object4*)&position, (Battle27C2A0Object5*)&rotation,
                                                                          (Battle27C2A0Object6*)&position2, model, (Battle27C2A0Object7*)&skill_effect_slot);

            if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, skill_effect_pool, skill_effect_slot, skill_effect_serial) == 0)
            {
                skill_effect_slot = -1;
                skill_effect_serial = -1;
                skill_effect_pool = -1;
                this->skill_effect = 0;
            }

            Battle3226B0Object* skill_effect = (Battle3226B0Object*)this->skill_effect;

            if (is_other_object(skill_effect, 0) != 0)
            {
                sound_handle = resident_sound_play_at(g_sound, 0x1EE, skill_effect->unk58, 0, 0, 90, 0x5DC);
            }
        }

        break;
    case 2:
        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, skill_effect_pool, skill_effect_slot, skill_effect_serial) == 0)
        {
            skill_effect_slot = -1;
            skill_effect_serial = -1;
            skill_effect_pool = -1;
            this->skill_effect = 0;
        }

        if (is_other_object((Battle3226B0Object*)this->skill_effect, 0) != 0)
        {
            Battle3226B0Object3* control_joint2 = (Battle3226B0Object3*)this->control_joint2;

            if (control_joint2->unk61 == 0)
            {
                control_joint2->func_slot60();
            }

            joint_position.x = control_joint2->unk9c;
            joint_position.y = control_joint2->unkac;
            joint_position.z = control_joint2->unkbc;
            joint_position.w = 1.0f;
            ((Battle3226B0Object*)this->skill_effect)->unk60 = joint_position;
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
    FieldVec4A color_value;
    FieldVec4A color_value2;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        get_motion_marker((BattlePartSet*)part_set.parts, &marker);

        if (!(marker < 1.0f))
        {
            action_step++;
            this->model_effect =
                (BattleEffectBody*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E2D38, (Battle27BD10Object4*)get_position(),
                                                             (Battle27BD10Object5*)get_rotation(), (s32)model, (Battle27BD10Object6*)&model_effect_slot, 0.0f);

            if (!(battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, model_effect_pool, model_effect_slot, model_effect_serial) & 0xFF))
            {
                model_effect_slot = -1;
                model_effect_serial = -1;
                model_effect_pool = -1;
                this->model_effect = 0;
            }

            BattleEffectBody* model_effect = (BattleEffectBody*)this->model_effect;

            if (is_other_object(model_effect, 0) != 0)
            {
                loop_motion_section((BattleActor*)model_effect, 2, 0, 0, 0);
            }

            this->skill_effect = (BattleModelObject*)create_enemy_effect(this, 0x1B, (Battle27C2A0Object4*)get_position(), (Battle27C2A0Object5*)get_rotation(),
                                                                         (Battle27C2A0Object6*)D_3E2D50, (s32)model, (Battle27C2A0Object7*)&skill_effect_slot);

            if (!(battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, skill_effect_pool, skill_effect_slot, skill_effect_serial) & 0xFF))
            {
                skill_effect_slot = -1;
                skill_effect_serial = -1;
                skill_effect_pool = -1;
                this->skill_effect = 0;
            }

            BattleModelObject* skill_effect = (BattleModelObject*)this->skill_effect;

            if (is_other_object(skill_effect, 0) != 0)
            {
                sound_handle = resident_sound_play_at(g_sound, 0x1EE, (ResidentSoundEmitter*)(s32)skill_effect->sound_emitter, 0, 0, 90, 0x5DC);
            }

            set_motion_hold((BattlePartSet*)part_set.parts, 1);
            memset(hit_delays, 0, 0x2C);
            this->action_timer = 1.0f;
            set_model_render_mode((Battle270480Object4*)this, 2);
        }

        break;
    case 1:
        if (invincibility_timer < 20.0f)
        {
            invincibility_timer = 20.0f;
        }

        float action_timer = this->action_timer;

        if (!(action_timer < 0.0f))
        {
            float scale3 = action_timer;
            scale3 -= 0.05f * D_1B6688;
            scale3 = ee_max(scale3, 0.0f);
            FieldVec4A* color = &color_value;
            color_value.x = scale3;
            color_value.y = scale3;
            color_value.z = scale3;
            color_value.w = scale3;
            battle_effect_body_set_color((Battle270810Object6*)this, color);
            this->action_timer = scale3;
        }

        hit_actors_near_shadow_savant((Battle321F10Object4*)this);
        BattleState* battle = g_battle;
        marker2 = 1.0f;

        if (!(battle_is_effect_loaded((Battle243D50Object*)battle->app->effects, model_effect_pool, model_effect_slot, model_effect_serial) & 0xFF))
        {
            model_effect_slot = -1;
            model_effect_serial = -1;
            model_effect_pool = -1;
            this->model_effect = 0;
        }

        BattleEffectBody* model_effect2 = (BattleEffectBody*)this->model_effect;

        if (is_other_object(model_effect2, 0) != 0)
        {
            get_motion_marker(&model_effect2->part_set, &marker2);
        }

        if (!(marker2 < 1.0f))
        {
            action_step++;
            set_motion_hold((BattlePartSet*)part_set.parts, 0);
            resume_motion((BattlePartSet*)part_set.parts);
        }

        break;
    case 2:
        float action_timer3 = this->action_timer;

        if (action_timer3 < 1.0f)
        {
            float action_timer2 = action_timer3;
            action_timer2 += 0.05f * D_1B6688;
            action_timer2 = ee_min(action_timer2, 1.0f);
            FieldVec4A* color = &color_value2;
            color_value2.x = action_timer2;
            color_value2.y = action_timer2;
            color_value2.z = action_timer2;
            color_value2.w = action_timer2;
            battle_effect_body_set_color((Battle270810Object6*)this, color);
            this->action_timer = action_timer2;
        }

        break;
    }

    battle_enemy_update_action(this);
}

struct Battle322D90Object8
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x4];
    s32 unk58;
    u8 unk5c[0x34];
    u8 unk90[352];

    u8* get_unk90()
    {
    return unk90;
    }

    u8 unk1f0[48];
    Battle322D90Object4* unk220;
    u8 unk224[0x33D];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x107];
    float unk678;
    u8 unk67c[0x57C];
    s32 unkbf8[2281];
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
    u8 unk00[0x58];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x304];
    s32 unk360;
    u8 unk364[0x45];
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
    u8 unk00[0x58];
    Battle322D90Object12* unk58;
    u8 unk5c[0x4];
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x210];
    u8 unk290[266];
    s8 unk39a;

    void set_unk39a(s8 value)
    {
    unk39a = value;
    }

    u8 unk39b[0xC5];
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
    u8 unk70[0x331];
    s8 unk3a1;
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
            self->unk2fa8 = (Battle322D90Object2*)battle_enemy_create_attack((BattleEnemyActor*)self, (Battle27BF90Object6*)D_3E2CF0, 4,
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
                    self->unk3028 = resident_sound_play_at(g_sound, 0x1FB, orbit_attacks->unk58, 0, 0, 0x7F, 0);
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

                if (left_finger_joint->unk61 == 0)
                {
                    left_finger_joint->func_slot60();
                }

                joint_position.x = left_finger_joint->unk9c;
                joint_position.y = left_finger_joint->unkac;
                joint_position.z = left_finger_joint->unkbc;
                joint_position.w = 1.0f;
                func_004CBAC0(&rotation, (void*)(self->unk58 + 0x90));
                self->unk3004 = (Battle322D90Object5*)battle_enemy_create_flight((Battle27B490Object5*)self, (Battle27B490Object6*)D_3E2D10, 700.0f,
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
                self->unk3014 = (Battle322D90Object6*)create_shadow_savant_effect((BattleShadowSavantActor*)self, (Battle321C90Object3*)D_3E2D28,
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
                growth += 0.016666668f * D_1B6688;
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

                resident_sound_play_at(g_sound, 0x210, (ResidentSoundEmitter*)self->unk58, 0, 0, 0x7F, -0x7D0);
            }

            break;
        }
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

struct Battle323560Object2
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle323560Object3
{
    u8 unk00[0x360];
    s32 unk360;
    u8 unk364[0x45];
    s8 unk3a9;
};

struct Battle323560Object4
{
    u8 unk00[0x1A0];
    float unk1a0;
    u8 unk1a4[0x45];
    s8 unk1e9;
};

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

    if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, flight_pool, flight_slot, flight_serial) == 0)
    {
        flight_slot = -1;
        flight_serial = -1;
        flight_pool = -1;
        this->flight = 0;
    }

    Battle323560Object2* flight = this->flight;

    if (is_other_object(flight, 0) != 0)
    {
        flight->unk3a9 = 1;
        flight->unk360 = 0x3D124925;
        this->flight = 0;
    }

    if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, model_effect_pool, model_effect_slot, model_effect_serial) == 0)
    {
        model_effect_slot = -1;
        model_effect_serial = -1;
        model_effect_pool = -1;
        this->model_effect = 0;
    }

    Battle323560Object3* model_effect = (Battle323560Object3*)this->model_effect;

    if (is_other_object(model_effect, 0) != 0)
    {
        model_effect->unk3a9 = 1;
        model_effect->unk360 = 0x3D124925;
        this->model_effect = 0;
    }

    if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, skill_effect_pool, skill_effect_slot, skill_effect_serial) == 0)
    {
        skill_effect_slot = -1;
        skill_effect_serial = -1;
        skill_effect_pool = -1;
        this->skill_effect = 0;
    }

    Battle323560Object4* skill_effect = (Battle323560Object4*)this->skill_effect;

    if (is_other_object(skill_effect, 0) != 0)
    {
        skill_effect->unk1e9 = 1;
        skill_effect->unk1a0 = 0.25f;
        this->skill_effect = 0;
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
    case 0x25A:
    case 630:
        variant = 5;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
