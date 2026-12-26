#include "overlays/3253-00/enemies/attack_bot.h"
#include "overlays/3253-00/enemies/enemy_helpers.h"
#include "overlays/3253-00/enemies/will_o_wisp.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_vectors.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_behavior.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/effect_global.h"

struct Battle333280Object2
{
    u8 unk00[0x78];
    BattleActor* unk78[11];
};

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Hit every opponent near a point.
 *
 * Each one can be hit again only after a delay.
 *
 * @param self Enemy.
 * @param center Center of the area.
 * @param radius Radius of the area.
 */
void hit_actors_near_attack_bot_point(BattleAttackBotActor* self, const FieldVec4A* center, float radius)
{
    FieldVec4A center_position = *center;
    float hit_delay = (float)(s32)self->action_data[self->action]->hit_interval;

    if (hit_delay == 0.0f)
    {
        hit_delay = 3.4028235e38f;
    }

    Battle333280Object2* characters = (Battle333280Object2*)g_battle->app->characters;

    for (s32 i = 0; i < 11; i++)
    {
        BattleActor* member = characters->unk78[i];

        if (member != 0 && member->is_enemy == 0 && !battle_actor_is_down(member) && !is_out_of_battle((const BattleObjectB84*)member))
        {
            if (self->hit_delays[i] <= 0.0f)
            {
                if (battle_point_near_actor((Battle3ACC50Object*)&center_position, (Battle3ACC50Object2*)member, radius))
                {
                    FieldVec4A direction;
                    FieldVec4A other_position = member->position;
                    other_position.y -= 0.5f * member->height;
                    direction = other_position;
                    subtract_xyz(&direction, &center_position, &direction);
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

/**
 * @brief Keep both flames at their joints.
 * @param self Enemy.
 * @param can_hit Nonzero to let the flames hit.
 */
void update_attack_bot_flames(BattleAttackBotActor* self, s32 can_hit)
{
    FieldVec4A joint_position;
    FieldVec4A forward;
    FieldVec4A rotation;
    LibTransform* right_joint = (LibTransform*)self->control_joint3;

    if (!right_joint->matrix_ready)
    {
        right_joint->update_transform_matrix();
    }

    joint_position.x = right_joint->transform.m[0][3];
    joint_position.y = right_joint->transform.m[1][3];
    joint_position.z = right_joint->transform.m[2][3];
    joint_position.w = 1.0f;
    lib_matrix_to_quaternion((FieldVec4B*)&rotation, &right_joint->transform);
    func_004E7600(&rotation, &forward);

    BattleEffect* right_flame = self->right_flame.get();

    if (is_other_object(right_flame, 0) != 0)
    {
        right_flame->position = joint_position;
        self->right_flame.object->rotation = rotation;
    }

    LibTransform* left_joint = self->control_joint4;

    if (!left_joint->matrix_ready)
    {
        left_joint->update_transform_matrix();
    }

    joint_position.x = left_joint->transform.m[0][3];
    joint_position.y = left_joint->transform.m[1][3];
    joint_position.z = left_joint->transform.m[2][3];
    joint_position.w = 1.0f;
    lib_matrix_to_quaternion((FieldVec4B*)&rotation, &left_joint->transform);
    func_004E7600(&rotation, &forward);

    BattleEffect* left_flame = self->left_flame.get();

    if (is_other_object(left_flame, 0) != 0)
    {
        left_flame->position = joint_position;
        self->left_flame.object->rotation = rotation;
    }

    lib_matrix_to_quaternion((FieldVec4B*)&rotation, &((LibTransform*)self->sound_emitter)->transform);
    func_004E7600(&rotation, &forward);
    right_joint = (LibTransform*)self->sound_emitter;
    joint_position.x = right_joint->transform.m[0][3];
    joint_position.y = right_joint->transform.m[1][3];
    joint_position.z = right_joint->transform.m[2][3];
    joint_position.w = 1.0f;

    if (can_hit != 0)
    {
        *(FieldVec4B*)&forward *= 400.0f;
        joint_position.x += forward.x;
        joint_position.y += forward.y;
        joint_position.z += forward.z;
        joint_position.w = forward.w;
        hit_actors_near_attack_bot_point(self, &joint_position, 500.0f);
    }
}

/** @brief Run skill 2: flames from both arms. */
void BattleAttackBotActor::update_skill_2()
{
    if (g_battle->status->phase >= 5)
    {
        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, right_flame.pool, right_flame.slot, right_flame.serial) == 0)
        {
            right_flame.slot = -1;
            right_flame.serial = -1;
            right_flame.pool = -1;
            right_flame.object = 0;
        }

        BattleEffect* target = right_flame.object;

        if (is_other_object(target, 0) != 0)
        {
            target->release();
            right_flame.object = 0;
        }

        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, left_flame.pool, left_flame.slot, left_flame.serial) == 0)
        {
            left_flame.slot = -1;
            left_flame.serial = -1;
            left_flame.pool = -1;
            left_flame.object = 0;
        }

        BattleEffect* target2 = left_flame.object;

        if (is_other_object(target2, 0) != 0)
        {
            target2->release();
            left_flame.object = 0;
        }

        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        unk541_bits.touches_ground = 1;
        unk542_bits.ignores_invincibility = 1;
        unk542_bits.overrides_silent_hit = 1;
        unk542_bits.silent_hit = 1;
        knockback_forward = 0.0f;
        knockback_up = 70.0f;
        knockback_power = (void*)0x20;
        knockback_resistance = 0;
        unk5c8 = 0xFF;
        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->end_frame))
        {
            unk541_bits.touches_ground = 0;
            unk542_bits.ignores_invincibility = 0;
            unk542_bits.overrides_silent_hit = 0;
            unk542_bits.silent_hit = 0;
            action_step++;
        }

        break;
    case 2:
        BattleActionTiming* timing2 = (BattleActionTiming*)((s32)action_data[action] + 0x30);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing2->start_frame))
        {
            action_step++;
            right_flame.object =
                (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E6020, 0, 0, 0, (Battle27BD10Object6*)&right_flame.slot, -1.0f);
            left_flame.object =
                (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E6020, 0, 0, 0, (Battle27BD10Object6*)&left_flame.slot, -1.0f);
            this->sound_handle = resident_sound_play_at(g_sound, 0x170, sound_emitter, 0, 0, 100, 0x7D0);
            memset(hit_delays, 0, 0x2C);
        case_0:
            BattleActionTiming* timing3 = (BattleActionTiming*)((s32)action_data[action] + 0x30);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing3->end_frame))
            {
                action_step++;

                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, right_flame.pool, right_flame.slot, right_flame.serial) == 0)
                {
                    right_flame.slot = -1;
                    right_flame.serial = -1;
                    right_flame.pool = -1;
                    right_flame.object = 0;
                }

                BattleEffect* effect = right_flame.object;

                if (is_other_object(effect, 0) != 0)
                {
                    effect->release();
                    right_flame.object = 0;
                }

                if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, left_flame.pool, left_flame.slot, left_flame.serial) == 0)
                {
                    left_flame.slot = -1;
                    left_flame.serial = -1;
                    left_flame.pool = -1;
                    left_flame.object = 0;
                }

                BattleEffect* effect2 = left_flame.object;

                if (is_other_object(effect2, 0) != 0)
                {
                    effect2->release();
                    left_flame.object = 0;
                }

                s32 sound_handle = this->sound_handle;

                if (sound_handle >= 0)
                {
                    resident_sound_stop(g_sound, sound_handle, 0);
                    this->sound_handle = -1;
                }
            }

            update_attack_bot_flames(this, 1);
        }

        break;
    case 3:
        goto case_0;
    }

    battle_enemy_update_action(this);
}

struct Battle333C10Object5
{
    u8 unk00[0x5C];
    s32 unk58;
    u8 unk5c[0x190];
    u8 unk1f0[120];
    Battle333C10Object3* unk268;
    Battle333C10Object4* unk26c;
    u8 unk270[0x2FA];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x67E];
    Battle333C10Object2* unkbf8[1];
};

struct Battle333C10Object2
{
    u8 unk00[0x20];
    Battle328270Entry unk20[1];
};

class Battle333C10Object3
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

class Battle333C10Object4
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

struct Battle333C10Object6
{
    u8 unk00[0x10];
};

/**
 * @brief Look up one of the attack's six timing entries.
 * @param data Attack data.
 * @param index Entry to look up.
 * @return The entry, or null for an index out of range.
 */
static inline Battle328270Entry* get_entry(Battle333C10Object2* timing, s32 index)
{
    if (index < 0 || index >= 6)
    {
        return 0;
    }

    return &timing->unk20[index];
}

/** @brief Run skill 1: shoot from both arms three times. */
void BattleAttackBotActor::update_skill_1()
{
    FieldVec4A joint_position;
    Battle333C10Object6 rotation;
    Battle333C10Object5* self = (Battle333C10Object5*)this;

    if (g_battle->status->phase >= 5)
    {
        self->unk570 = 100;
    }

    u8 step = self->unk570;

    switch (step)
    {
    case 0:
    case 1:
    case 2:
        Battle328270Entry* timing = get_entry(self->unkbf8[self->unk561], step);

        if (!(battle_get_part_frame((BattlePartSet*)self->unk1f0) < (float)(u32)timing->unk02))
        {
            self->unk570++;
            func_004E64E0(&rotation, (void*)(self->unk58 + 0x90));
            Battle333C10Object3* joint = self->unk268;

            if (joint->unk61 == 0)
            {
                joint->func_slot60();
            }

            joint_position.x = joint->unk9c;
            joint_position.y = joint->unkac;
            joint_position.z = joint->unkbc;
            joint_position.w = 1.0f;
            shoot_enemy_projectile((BattleEnemyActor*)self, 0x12, (Battle27B1F0Object3*)D_3E6030, &joint_position, (Battle27B1F0Object4*)&rotation, 20, 0);
            Battle333C10Object4* control_joint4 = self->unk26c;

            if (control_joint4->unk61 == 0)
            {
                control_joint4->func_slot60();
            }

            joint_position.x = control_joint4->unk9c;
            joint_position.y = control_joint4->unkac;
            joint_position.z = control_joint4->unkbc;
            joint_position.w = 1.0f;
            shoot_enemy_projectile((BattleEnemyActor*)self, 0x12, (Battle27B1F0Object3*)D_3E6030, &joint_position, (Battle27B1F0Object4*)&rotation, 20, 0);
            resident_sound_play_at(g_sound, 0x16D, (ResidentSoundEmitter*)self->unk58, 0, 0, 0x7F, 0);
        }

        break;
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

/** @brief Run the attacks: shots or flames. */
void BattleAttackBotActor::update_attack()
{
    if (g_battle->status->phase >= 5)
    {
        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, right_flame.pool, right_flame.slot, right_flame.serial) == 0)
        {
            right_flame.slot = -1;
            right_flame.serial = -1;
            right_flame.pool = -1;
            right_flame.object = 0;
        }

        BattleEffect* target = right_flame.object;

        if (is_other_object(target, 0) != 0)
        {
            target->release();
            right_flame.object = 0;
        }

        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, left_flame.pool, left_flame.slot, left_flame.serial) == 0)
        {
            left_flame.slot = -1;
            left_flame.serial = -1;
            left_flame.pool = -1;
            left_flame.object = 0;
        }

        BattleEffect* target2 = left_flame.object;

        if (is_other_object(target2, 0) != 0)
        {
            target2->release();
            left_flame.object = 0;
        }

        action_step = 100;
    }

    u8 action = this->action;

    if (action != 0)
    {
        if (action == 6)
        {
            goto block_13;
        }
    }
    else
    {
    block_13:

        switch (action_step)
        {
        case 0:
            BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action & 0xFF] + 0x20);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
            {
                action_step++;
                right_flame.object =
                    (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E6020, 0, 0, 0, (Battle27BD10Object6*)&right_flame.slot, -1.0f);
                left_flame.object =
                    (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E6020, 0, 0, 0, (Battle27BD10Object6*)&left_flame.slot, -1.0f);
                this->sound_handle = resident_sound_play_at(g_sound, 0x170, sound_emitter, 0, 0, 100, 0x7D0);
                memset(hit_delays, 0, 0x2C);
            case_0:
                BattleActionTiming* timing2 = (BattleActionTiming*)((s32)action_data[this->action] + 0x20);

                if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing2->end_frame))
                {
                    action_step++;

                    if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, right_flame.pool, right_flame.slot, right_flame.serial) == 0)
                    {
                        right_flame.slot = -1;
                        right_flame.serial = -1;
                        right_flame.pool = -1;
                        right_flame.object = 0;
                    }

                    BattleEffect* effect = right_flame.object;

                    if (is_other_object(effect, 0) != 0)
                    {
                        effect->release();
                        right_flame.object = 0;
                    }

                    if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, left_flame.pool, left_flame.slot, left_flame.serial) == 0)
                    {
                        left_flame.slot = -1;
                        left_flame.serial = -1;
                        left_flame.pool = -1;
                        left_flame.object = 0;
                    }

                    BattleEffect* effect2 = left_flame.object;

                    if (is_other_object(effect2, 0) != 0)
                    {
                        effect2->release();
                        left_flame.object = 0;
                    }

                    s32 sound_handle = this->sound_handle;

                    if (sound_handle >= 0)
                    {
                        resident_sound_stop(g_sound, sound_handle, 0);
                        this->sound_handle = -1;
                    }
                }

                update_attack_bot_flames(this, 1);
            }

            break;
        case 1:
            goto case_0;
        }
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Put out the flames, stop the sound and end the special knockback.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleAttackBotActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleEffect* target = right_flame.get();

    if (is_other_object(target, 0) != 0)
    {
        target->release();
        right_flame.object = 0;
    }

    BattleEffect* effect = left_flame.get();

    if (is_other_object(effect, 0) != 0)
    {
        effect->release();
        left_flame.object = 0;
    }

    if (previous_state == 0xC)
    {
        unk541_bits.touches_ground = 0;
        unk542_bits.ignores_invincibility = 0;
        unk542_bits.overrides_silent_hit = 0;
        unk542_bits.silent_hit = 0;
    }

    s32 sound_handle = this->sound_handle;

    if (sound_handle >= 0)
    {
        resident_sound_stop(g_sound, sound_handle, 0);
        this->sound_handle = -1;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Let the color of a node pulse. */
void BattleAttackBotActor::update()
{
    if (flag546 != 0)
    {
        if (g_battle->status->pause_flags == 0 && g_battle->status->phase <= 8 && colored_node != 0)
        {
            FieldVec4A color;
            float ticks = color_time + g_frame_ticks;
            float brightness = 0.016666668f * ticks;

            if (!(brightness <= 1.0f))
            {
                brightness -= 1.0f;
                ticks = 60.0f * brightness;
            }

            color_time = ticks;
            color.x = brightness;
            color.y = brightness;
            color.z = brightness;
            color.w = 1.0f;
            colored_node->set_color(color);
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}

s32 func_004A1120(void* object0, const char* name);

/** @brief Pick the variant from the character number and find the node with the pulsing color. */
void BattleAttackBotActor::on_model_created()
{
    switch (record->character_id)
    {
    case 70:
        variant = 0;
        break;
    case 0x1A2:
        variant = 1;
        break;
    case 0x1A3:
        variant = 2;
        break;
    case 420:
        variant = 3;
        break;
    case 0x1A5:
        variant = 4;
        break;
    }

    colored_node = (BattleColorNode*)func_004A1120(model, (const char*)D_3E7628);
    find_model_joints((Battle2A1390Object4*)this);
}
