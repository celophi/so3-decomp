#include "overlays/3253-00/enemies/mechafly.h"
#include "overlays/3253-00/enemies/enemy_helpers.h"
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
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_character_common.h"
#include "overlays/3253-00/characters/enemy_plan.h"
#include "overlays/3253-00/effects/effect_global.h"

struct Battle334570Object2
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
void hit_actors_near_mechafly_point(BattleMechaflyActor* self, const FieldVec4A* center, float radius)
{
    FieldVec4A center_position = *center;
    float hit_delay = (float)(s32)self->action_data[self->action]->hit_interval;

    if (hit_delay == 0.0f)
    {
        hit_delay = 3.4028235e38f;
    }

    Battle334570Object2* characters = (Battle334570Object2*)g_battle->app->characters;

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
        BattlePartSet* parts = &part_set;
        parts->parts[parts->index]->is_looping = 1;
        is_flying = 0;
        is_falling = 1;
        is_on_ground = 0;
        attack.object = (BattleGeneralAttack*)battle_enemy_create_attack(this, (Battle27BF90Object6*)D_3E6000, 4, 0, 0, (s32)model,
                                                                         (Battle27BF90Object9*)&attack.slot, 15.0f);

        if (is_other_object(attack.get(), 0) != 0)
        {
            sound_handle = resident_sound_play_at(g_sound, 0x192, sound_emitter, 0, 0, 0x7F, -0xBB8);
            ((Battle334790Object6*)attack.object->sound_emitter)->unk208 = (s32)sound_emitter;
        }

        if (is_equal((s32)attack.get(), 0))
        {
            battle_show_debug_text(new (241, D_3E7638) BattleDebugText, D_3E7650);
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

            resident_sound_play_at(g_sound, 0x17D, sound_emitter, 0, 0, 0x7F, 0);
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
            target->release();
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
            BattleActionTiming* timing = (BattleActionTiming*)((s32)action_data[action] + 0x20);

            if (!(battle_get_part_frame((BattlePartSet*)part_set.parts) < (float)(u32)timing->start_frame))
            {
                action_step++;
                flame_effect.object =
                    (BattleEffect*)create_enemy_model_effect(this, (Battle27BD10Object3*)D_3E6010, 0, 0, 0, (Battle27BD10Object6*)&flame_effect.slot, -1.0f);
                this->sound_handle = resident_sound_play_at(g_sound, 0x170, sound_emitter, 0, 0, 100, 0x7D0);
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
                        target2->release();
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

                    flame_position.x = joint->transform.m[0][3];
                    flame_position.y = joint->transform.m[1][3];
                    flame_position.z = joint->transform.m[2][3];
                    flame_position.w = 1.0f;
                    lib_matrix_to_quaternion((FieldVec4B*)&rotation, &joint->transform);
                    func_004E7600(&rotation, &forward);
                    scale_vector(forward, 400.0f);
                    const FieldVec4A* origin = &flame_position;
                    forward.x += origin->x;
                    forward.y += origin->y;
                    forward.z += origin->z;
                    forward.w = origin->w;
                    hit_actors_near_mechafly_point(this, &forward, 500.0f);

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
        effect->release();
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
