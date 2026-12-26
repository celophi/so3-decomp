#include "overlays/3454-00/enemies/attack_bot.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/effect_global.h"

struct Battle333280Object4
{
    u8 unk00[0x561];
    u8 unk561;
    u8 unk562[0x696];
    BattleActionData* unkbf8[2290];
    float unk2fc0[1];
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
void hit_actors_near_attack_bot_point(Battle333280Object4* self, FieldVec4A* center, float radius)
{
    FieldVec4A center_position;
    FieldVec4A direction;
    FieldVec4A other_position;
    center_position = (*center);
    float hit_delay = (float)(s32)self->unkbf8[self->unk561]->hit_interval;

    if (hit_delay == 0.0f)
    {
        hit_delay = 3.4028235e38f;
    }

    BattleCharacterManager* characters = (BattleCharacterManager*)g_battle->app->characters;
    s32 i = 0;

    while (i < 0xB)
    {
        BattleActor* member = (BattleActor*)characters->actors[i];

        if (member != 0 && battle_get_side((BattleActor*)member, 0) == 0 && !member->is_down() &&
            !is_out_of_battle((const BattleObjectB84*)member))
        {
            float hit_delay2 = self->unk2fc0[i];

            if (hit_delay2 <= 0.0f)
            {
                if (battle_point_near_actor((Battle3ACC50Object*)&center_position, (BattleActor*)member, radius))
                {
                    other_position = member->position;
                    other_position.y -= 0.5f * member->get_height();
                    direction = other_position;
                    direction.x = center_position.x - direction.x;
                    direction.y = center_position.y - direction.y;
                    direction.z = center_position.z - direction.z;
                    direction.w = center_position.w;
                    func_004CF5E0(&direction);
                    vu0_scale_and_add_xyz(&direction, &direction, &other_position, member->radius);
                    battle_apply_attack_hit(self, member, &direction, 1, self->unk561, 0, 0x100, 0, 0);
                    self->unk2fc0[i] = hit_delay;
                }
            }
            else
            {
                self->unk2fc0[i] = hit_delay2 - D_1B6688;
            }
        }

        i++;
    }
}

/**
 * @brief Keep both flames at their joints.
 * @param can_hit Nonzero to let the flames hit.
 */
void BattleAttackBotActor::update_attack_bot_flames(s32 can_hit)
{
    FieldVec4A joint_position;
    FieldVec4A forward;
    FieldVec4A rotation;
    LibTransform* joint = control_joint3;

    if (!joint->matrix_ready)
    {
        joint->update_transform_matrix();
    }

    joint_position.x = joint->transform.m[0][3];
    joint_position.y = joint->transform.m[1][3];
    joint_position.z = joint->transform.m[2][3];
    joint_position.w = 1.0f;
    s32 joint_matrix = (s32)&joint->transform;
    lib_matrix_to_quaternion((FieldVec4B*)&rotation, (LibMatrix44Value*)joint_matrix);
    func_004CCBE0(&rotation, &forward);

    BattleEffect* effect = right_flame.get();

    if (is_other_object(effect, 0) != 0)
    {
        effect->position = joint_position;
        right_flame.object->rotation = rotation;
    }

    LibTransform* control_joint4 = this->control_joint4;

    if (!control_joint4->matrix_ready)
    {
        control_joint4->update_transform_matrix();
    }

    joint_position.x = control_joint4->transform.m[0][3];
    joint_position.y = control_joint4->transform.m[1][3];
    joint_position.z = control_joint4->transform.m[2][3];
    joint_position.w = 1.0f;
    s32 joint_matrix2 = (s32)&control_joint4->transform;
    lib_matrix_to_quaternion((FieldVec4B*)&rotation, (LibMatrix44Value*)joint_matrix2);
    func_004CCBE0(&rotation, &forward);

    BattleEffect* effect2 = left_flame.get();

    if (is_other_object(effect2, 0) != 0)
    {
        effect2->position = joint_position;
        left_flame.object->rotation = rotation;
    }

    lib_matrix_to_quaternion((FieldVec4B*)&rotation, &sound_emitter->transform);
    func_004CCBE0(&rotation, &forward);
    LibTransform* emitter = sound_emitter;
    joint_position.x = emitter->transform.m[0][3];
    joint_position.y = emitter->transform.m[1][3];
    joint_position.z = emitter->transform.m[2][3];
    joint_position.w = 1.0f;

    if (can_hit != 0)
    {
        vu0_move_along_xyz(&joint_position, &joint_position, &forward, 400.0f);
        ::hit_actors_near_attack_bot_point((Battle333280Object4*)this, &joint_position, 500.0f);
    }
}

/** @brief Run skill 2: flames from both arms. */
void BattleAttackBotActor::update_skill_2()
{
    if (g_battle->status->phase >= 5)
    {
        BattleEffect* target = right_flame.get();

        if (is_other_object(target, 0) != 0)
        {
            target->is_fading = 1;
            target->fade_rate = 0.33333334f;
            right_flame.object = 0;
        }

        BattleEffect* target2 = left_flame.get();

        if (is_other_object(target2, 0) != 0)
        {
            target2->is_fading = 1;
            target2->fade_rate = 0.33333334f;
            left_flame.object = 0;
        }

        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        overrides_knockback = 1;
        overrides_knockback_power = 1;
        overrides_knockback_resistance = 1;
        overrides_down_chance = 1;
        knockback_forward = 0.0f;
        knockback_up = 70.0f;
        knockback_power = (void*)0x20;
        knockback_resistance = 0;
        down_chance = 0xFF;
        action_step++;
        break;
    case 1:
        BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 0x20);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->end_frame))
        {
            overrides_knockback = 0;
            overrides_knockback_power = 0;
            overrides_knockback_resistance = 0;
            overrides_down_chance = 0;
            action_step++;
        }

        break;
    case 2:
        BattleActionTiming* timing2 = (BattleActionTiming*)((s32)action_data[action] + 0x30);

        if (battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing2->start_frame)
        {
            break;
        }

        action_step++;
        right_flame.object =
            (BattleEffect*)create_enemy_model_effect((Battle27BD10Object3*)D_3E2540, 0, 0, 0, (Battle27BD10Object6*)&right_flame.slot, -1.0f);
        left_flame.object =
            (BattleEffect*)create_enemy_model_effect((Battle27BD10Object3*)D_3E2540, 0, 0, 0, (Battle27BD10Object6*)&left_flame.slot, -1.0f);
        this->sound_handle = resident_sound_play_at(g_sound, 0x1AA, sound_emitter, 0, 0, 100, 0x7D0);
        memset(hit_delays, 0, 0x2C);
    case 3:
        BattleActionTiming* timing3 = (BattleActionTiming*)((s32)action_data[action] + 0x30);

        if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing3->end_frame))
        {
            action_step++;

            BattleEffect* effect = right_flame.get();

            if (is_other_object(effect, 0) != 0)
            {
                effect->is_fading = 1;
                effect->fade_rate = 0.33333334f;
                right_flame.object = 0;
            }

            BattleEffect* effect2 = left_flame.get();

            if (is_other_object(effect2, 0) != 0)
            {
                effect2->is_fading = 1;
                effect2->fade_rate = 0.33333334f;
                left_flame.object = 0;
            }

            s32 sound_handle = this->sound_handle;

            if (sound_handle >= 0)
            {
                resident_sound_stop(g_sound, sound_handle, 0);
                this->sound_handle = -1;
            }
        }

        update_attack_bot_flames(1);

        break;
    }

    enemy_update_action();
}

struct Battle333C10Object5
{
    u8 unk00[0x58];
    s32 unk58;
    u8 unk5c[0x194];
    u8 unk1f0[120];
    LibTransform* unk268;
    LibTransform* unk26c;
    u8 unk270[0x2F1];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x687];
    Battle333C10Object2* unkbf8[1];
};

struct Battle333C10Object2
{
    u8 unk00[0x20];
    Battle328270Entry unk20[1];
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
            func_004CBAC0(&rotation, (void*)(self->unk58 + 0x90));
            LibTransform* joint = self->unk268;

            if (joint->matrix_ready == 0)
            {
                joint->update_transform_matrix();
            }

            joint_position.x = joint->transform.m[0][3];
            joint_position.y = joint->transform.m[1][3];
            joint_position.z = joint->transform.m[2][3];
            joint_position.w = 1.0f;
            ((BattleEnemyActor*)self)->shoot_enemy_projectile(0x12, (Battle27B1F0Object3*)D_3E2550, &joint_position, (FieldVec4A*)&rotation, 20, 0);
            LibTransform* control_joint4 = self->unk26c;

            if (control_joint4->matrix_ready == 0)
            {
                control_joint4->update_transform_matrix();
            }

            joint_position.x = control_joint4->transform.m[0][3];
            joint_position.y = control_joint4->transform.m[1][3];
            joint_position.z = control_joint4->transform.m[2][3];
            joint_position.w = 1.0f;
            ((BattleEnemyActor*)self)->shoot_enemy_projectile(0x12, (Battle27B1F0Object3*)D_3E2550, &joint_position, (FieldVec4A*)&rotation, 20, 0);
            resident_sound_play_at(g_sound, 0x1A7, (LibTransform*)self->unk58, 0, 0, 0x7F, 0);
        }

        break;
    }

    ((BattleEnemyActor*)self)->enemy_update_action();
}

/** @brief Run the attacks: shots or flames. */
void BattleAttackBotActor::update_attack()
{
    if (g_battle->status->phase >= 5)
    {
        BattleEffect* target = right_flame.get();

        if (is_other_object(target, 0) != 0)
        {
            target->is_fading = 1;
            target->fade_rate = 0.33333334f;
            right_flame.object = 0;
        }

        BattleEffect* target2 = left_flame.get();

        if (is_other_object(target2, 0) != 0)
        {
            target2->is_fading = 1;
            target2->fade_rate = 0.33333334f;
            left_flame.object = 0;
        }

        action_step = 100;
    }

    u8 action = this->action;

    if (action == 0 || action == 6)
    {
        switch (action_step)
        {
        case 0:
            BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action & 0xFF] + 0x20);

            if (battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame)
            {
                break;
            }

            action_step++;
            right_flame.object =
                (BattleEffect*)create_enemy_model_effect((Battle27BD10Object3*)D_3E2540, 0, 0, 0, (Battle27BD10Object6*)&right_flame.slot, -1.0f);
            left_flame.object =
                (BattleEffect*)create_enemy_model_effect((Battle27BD10Object3*)D_3E2540, 0, 0, 0, (Battle27BD10Object6*)&left_flame.slot, -1.0f);
            this->sound_handle = resident_sound_play_at(g_sound, 0x1AA, sound_emitter, 0, 0, 100, 0x7D0);
            memset(hit_delays, 0, 0x2C);
        case 1:
            BattleActionTiming* timing2 = (BattleActionTiming*)((s32)action_data[this->action] + 0x20);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing2->end_frame))
            {
                action_step++;

                BattleEffect* effect = right_flame.get();

                if (is_other_object(effect, 0) != 0)
                {
                    effect->is_fading = 1;
                    effect->fade_rate = 0.33333334f;
                    right_flame.object = 0;
                }

                BattleEffect* effect2 = left_flame.get();

                if (is_other_object(effect2, 0) != 0)
                {
                    effect2->is_fading = 1;
                    effect2->fade_rate = 0.33333334f;
                    left_flame.object = 0;
                }

                s32 sound_handle = this->sound_handle;

                if (sound_handle >= 0)
                {
                    resident_sound_stop(g_sound, sound_handle, 0);
                    this->sound_handle = -1;
                }
            }

            update_attack_bot_flames(1);

            break;
        }
    }

    enemy_update_action();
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
        target->is_fading = 1;
        target->fade_rate = 0.33333334f;
        right_flame.object = 0;
    }

    BattleEffect* effect = left_flame.get();

    if (is_other_object(effect, 0) != 0)
    {
        effect->is_fading = 1;
        effect->fade_rate = 0.33333334f;
        left_flame.object = 0;
    }

    if (previous_state == 0xC)
    {
        overrides_knockback = 0;
        overrides_knockback_power = 0;
        overrides_knockback_resistance = 0;
        overrides_down_chance = 0;
    }

    s32 sound_handle = this->sound_handle;

    if (sound_handle >= 0)
    {
        resident_sound_stop(g_sound, sound_handle, 0);
        this->sound_handle = -1;
    }

    ((BattleEnemyActor*)((Obj27E060*)this))->reset_enemy_plan_on_state_change(new_state, previous_state);
}

class Battle3343C0Object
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

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8C();

    u8 unk04[0x56C];
    FieldVec4A unk570;
};

/** @brief Let the color of a node pulse. */
void BattleAttackBotActor::update()
{
    FieldVec4A node_color;

    if (is_ready != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0 && status->phase <= 8 && this->colored_node != 0)
        {
            float ticks = color_time + g_frame_ticks;
            float cycle = 0.016666668f * ticks;

            if (!(cycle <= 1.0f))
            {
                cycle -= 1.0f;
                ticks = 60.0f * cycle;
            }

            color_time = ticks;
            node_color.x = cycle;
            node_color.w = 1.0f;
            node_color.y = cycle;
            node_color.z = cycle;
            Battle3343C0Object* colored_node = this->colored_node;
            colored_node->unk570 = node_color;
            colored_node->func_slot8C();
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}

s32 func_00473940(void* object0, const char* name);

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

    colored_node = (Battle3343C0Object*)func_00473940(model, (const char*)D_3E3DA0);
    find_model_joints((Battle2A1390Object4*)this);
}
