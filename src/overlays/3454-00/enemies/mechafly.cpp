#include "overlays/3454-00/enemies/mechafly.h"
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
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_character_common.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/effects/effect_global.h"

struct Battle334570Object5
{
    FieldVec4A unk00;
};

struct Battle334570Object4
{
    u8 unk00[0x561];
    u8 unk561;
    u8 unk562[0x696];
    Battle334570Object6* unkbf8[2288];
    float unk2fb8[1];
};

struct Battle334570Object6
{
    u8 unk00[0x50];
    u16 unk50;
};

struct Battle334570Object2
{
    u8 unk00[0x78];
    Battle334570Object3* unk78[1];
};

struct Battle334570Object3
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
 * @brief Hit every opponent near a point.
 *
 * Each one can be hit again only after a delay.
 *
 * @param self Enemy.
 * @param center Center of the area.
 * @param radius Radius of the area.
 */
void hit_actors_near_mechafly_point(Battle334570Object4* self, Battle334570Object5* center, float radius)
{
    FieldVec4A center_position;
    FieldVec4A direction;
    FieldVec4A other_position;
    center_position = center->unk00;
    float hit_delay = (float)(s32)self->unkbf8[self->unk561]->unk50;

    if (hit_delay == 0.0f)
    {
        hit_delay = 3.4028235e38f;
    }

    Battle334570Object2* characters = (Battle334570Object2*)g_battle->app->characters;
    s32 i = 0;

    while (i < 0xB)
    {
        Battle334570Object3* member = characters->unk78[i];

        if (member != 0 && battle_get_side((BattleActor*)member, 0) == 0 && !battle_actor_is_down((BattleActor*)member) &&
            !is_out_of_battle((const BattleObjectB84*)member))
        {
            float hit_delay2 = self->unk2fb8[i];

            if (hit_delay2 <= 0.0f)
            {
                if (battle_point_near_actor((Battle3ACC50Object*)&center_position, (Battle3ACC50Object2*)member, radius))
                {
                    other_position = member->unk60;
                    other_position.y -= 0.5f * member->get_unk698();
                    direction = other_position;
                    direction.x = center_position.x - direction.x;
                    direction.y = center_position.y - direction.y;
                    direction.z = center_position.z - direction.z;
                    direction.w = center_position.w;
                    func_004CF5E0(&direction);
                    vu0_scale_and_add_xyz(&direction, &direction, &other_position, member->unk520);
                    battle_apply_attack_hit(self, member, &direction, 1, self->unk561, 0, 0x100, 0, 0);
                    self->unk2fb8[i] = hit_delay;
                }
            }
            else
            {
                self->unk2fb8[i] = hit_delay2 - D_1B6688;
            }
        }

        i++;
    }
}

struct Battle334790Object3
{
    u8 unk00[0x202];
    s8 unk202;
};

struct Battle334790Object6
{
    u8 unk00[0x208];
    s32 unk208;
};

/** @brief Run skill 1: explode and die. The party gets no reward. */
void BattleMechaflyActor::update_skill_1()
{
    if (g_battle->status->phase >= 5)
    {
        BattleGeneralAttack* target = attack.get();

        if (is_other_object(target, 0) != 0)
        {
            target->is_fading = 1;
            target->fade_rate = 0.035714287f;
            attack.object = 0;
        }

        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        BattlePartSet* current_part = (BattlePartSet*)part_set.parts;
        current_part = (BattlePartSet*)((s32)current_part + part_set.index * 4);
        current_part = (BattlePartSet*)((u8*)current_part + 0);
        ((Battle334790Object3*)*(s32*)((u8*)current_part))->unk202 = 1;
        is_flying = 0;
        is_falling = 1;
        is_on_ground = 0;
        attack.object = (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E2520, 4, 0, 0, (s32)model,
                                                                         (Battle27BF90Object9*)&attack.slot, 15.0f);

        if (is_other_object(attack.get(), 0) != 0)
        {
            this->sound_handle = resident_sound_play_at(g_sound, 460, sound_emitter, 0, 0, 0x7F, -0xBB8);
            ((Battle334790Object6*)attack.object->sound_emitter)->unk208 = (s32)sound_emitter;
        }

        action_timer = 0.0f;
        action_step++;
    case 1:
        if (!(action_timer < (float)(u32)action_data[action]->timings[0].start_frame))
        {
            s32 sound_handle = this->sound_handle;

            if (sound_handle >= 0)
            {
                resident_sound_stop(g_sound, sound_handle, 0);
            }

            resident_sound_play_at(g_sound, 0x1B7, sound_emitter, 0, 0, 0x7F, 0);
            action_step++;
        }

        if (invincibility_timer < 2.0f)
        {
            invincibility_timer = 2.0f;
        }

        break;
    case 2:
        if (is_equal((s32)attack.get(), 0))
        {
            withholds_reward = 1;
            try_instant_defeat(this, 1, 0.0f);
            action_step++;
        }

        if (invincibility_timer < 2.0f)
        {
            invincibility_timer = 2.0f;
        }

        break;
    }

    action_timer += g_frame_ticks;
}

/** @brief Run the attacks: a flame in front of the enemy. */
void BattleMechaflyActor::update_attack()
{
    FieldVec4A flame_position;
    FieldVec4A forward;
    FieldVec4A rotation;

    if (g_battle->status->phase >= 5)
    {
        if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, flame_effect.pool, flame_effect.slot, flame_effect.serial) == 0)
        {
            flame_effect.slot = -1;
            flame_effect.serial = -1;
            flame_effect.pool = -1;
            flame_effect.object = 0;
        }

        BattleEffect* target = flame_effect.object;

        if (is_other_object(target, 0) != 0)
        {
            target->is_fading = 1;
            target->fade_rate = 0.33333334f;
            flame_effect.object = 0;
        }

        action_step = 100;
    }

    u8 action = this->action;

    if (action == 0 || action == 6)
    {
        switch (action_step)
        {
        case 0:
            BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[this->action] + 0x20);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
            {
                action_step++;
                flame_effect.object =
                    (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E2530, 0, 0, 0, (Battle27BD10Object6*)&flame_effect.slot, -1.0f);
                this->sound_handle = resident_sound_play_at(g_sound, 0x1AA, sound_emitter, 0, 0, 100, 0x7D0);
                memset(hit_delays, 0, 0x2C);
            case_0:
                BattleActionTiming* timing2 = (BattleActionTiming*)((s32)action_data[this->action] + 0x20);

                if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing2->end_frame))
                {
                    action_step++;

                    if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, flame_effect.pool, flame_effect.slot, flame_effect.serial) == 0)
                    {
                        flame_effect.slot = -1;
                        flame_effect.serial = -1;
                        flame_effect.pool = -1;
                        flame_effect.object = 0;
                    }

                    BattleEffect* target2 = flame_effect.object;

                    if (is_other_object(target2, 0) != 0)
                    {
                        target2->is_fading = 1;
                        target2->fade_rate = 0.33333334f;
                        flame_effect.object = 0;
                    }

                    s32 sound_handle = this->sound_handle;

                    if (sound_handle >= 0)
                    {
                        resident_sound_stop(g_sound, sound_handle, 0);
                        this->sound_handle = -1;
                    }
                }
                else
                {
                    LibTransform* joint = (LibTransform*)control_joint3;

                    if (!joint->matrix_ready)
                    {
                        joint->update_transform_matrix();
                    }

                    LibMatrix44Value* joint_matrix = &joint->transform;
                    flame_position.x = joint_matrix->m[0][3];
                    flame_position.y = joint_matrix->m[1][3];
                    flame_position.z = joint->transform.m[2][3];
                    flame_position.w = 1.0f;
                    lib_matrix_to_quaternion((FieldVec4B*)&rotation, &joint->transform);
                    func_004CCBE0(&rotation, &forward);
                    vu0_move_along_xyz(&forward, &flame_position, &forward, 400.0f);
                    hit_actors_near_mechafly_point((Battle334570Object4*)this, (Battle334570Object5*)&forward, 500.0f);

                    if (battle_is_effect_loaded((Battle243D50Object*)g_battle->app->effects, flame_effect.pool, flame_effect.slot, flame_effect.serial) == 0)
                    {
                        flame_effect.slot = -1;
                        flame_effect.serial = -1;
                        flame_effect.pool = -1;
                        flame_effect.object = 0;
                    }

                    BattleEffect* effect = flame_effect.object;

                    if (is_other_object(effect, 0) != 0)
                    {
                        effect->position = flame_position;
                        flame_effect.object->rotation = rotation;
                    }
                }
            }

            break;
        case 1:
            goto case_0;
        }
    }

    battle_enemy_update_action(this);
}

/**
 * @brief Fade out the attack, put out the flame and stop the sound.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleMechaflyActor::on_state_change(u8 new_state, u8 previous_state)
{
    BattleGeneralAttack* target = attack.get();

    if (is_other_object(target, 0) != 0)
    {
        target->is_fading = 1;
        target->fade_rate = 0.035714287f;
        attack.object = 0;
    }

    BattleEffect* effect = flame_effect.get();

    if (is_other_object(effect, 0) != 0)
    {
        effect->is_fading = 1;
        effect->fade_rate = 0.33333334f;
        flame_effect.object = 0;
    }

    s32 sound_handle = this->sound_handle;

    if (sound_handle >= 0)
    {
        resident_sound_stop(g_sound, sound_handle, 0);
        this->sound_handle = -1;
    }

    reset_enemy_plan_on_state_change((BattleEnemyActor*)(Obj27E060*)this, new_state, previous_state);
}

/** @brief Pick the variant from the character number. */
void BattleMechaflyActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0x45:
        variant = 0;
        break;
    case 0x19E:
        variant = 1;
        break;
    case 0x19F:
        variant = 2;
        break;
    case 0x1A0:
        variant = 3;
        break;
    case 0x1A1:
        variant = 4;
        break;
    }

    find_model_joints((Battle2A1390Object4*)this);
}
