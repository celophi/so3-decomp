#include "overlays/3454-00/enemies/killer_wasp.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_plan.h"

class LibTransform;

class LibTransform;

class BattleKillerWaspActor;

struct Battle344740Object4;

/**
 * @brief Return the position of an actor's body.
 * @param out Receives the position.
 * @param actor Actor.
 */
static inline void get_position(FieldVec4A* out, const BattleKillerWaspActor* actor)
{
    const LibTransform* bone = actor->sound_emitter;
    out->x = bone->transform.m[0][3];
    out->y = bone->transform.m[1][3];
    out->z = bone->transform.m[2][3];
    out->w = 1.0f;
}

/** @brief Run the attacks: jump at the target and grab it. */
void BattleKillerWaspActor::update_attack()
{
    FieldVec4A target_position;
    FieldVec4A offset2;
    FieldVec4A length;
    s32 first_motion;
    s32 motion_offset;

    if (g_battle->status->phase >= 5)
    {
        action_step = 100;
    }

    switch (action_step)
    {
    case 0:
        grab_step = 0;
        grabbed_actor = 0;
        suppresses_hits = 1;
        action_step++;
        break;
    case 1:
        if (this->action != 6 && !(((BattleEffectBody*)this)->motion_player.get_frame() < 10.0f))
        {
            grab_step = 1;
            grabbed_actor = ((BattleKillerWaspActor*)target);
        }

        if (((BattleEffectBody*)this)->motion_player.is_finished())
        {
            if (this->action == 6)
            {
                set_motion(0x59, 0.0f, 0, 0);
                suppresses_hits = 0;
                action_step++;
            }
            else
            {
                ::get_position(&offset2, this);
                ::get_position(&target_position, (const BattleKillerWaspActor*)((BattleKillerWaspActor*)target));
                subtract_xyz(&offset2, &offset2, &target_position);

                const FieldVec4A* offset = &offset2;
                FieldVec4A* out = &length;
                vu0_length_xyz(out, offset);

                float target_distance = length.x;

                if (target_distance < 50.0f + (radius + ((BattleKillerWaspActor*)target)->radius))
                {
                    suppresses_hits = 0;
                    u8 value5612 = this->action;

                    if (value5612 == 0)
                    {
                        first_motion = 40;
                    }
                    else if (value5612 == 1)
                    {
                        first_motion = 0x30;
                    }

                    motion_offset = 1;
                    grab_step = 2;
                }
                else
                {
                    suppresses_hits = 1;
                    u8 value561 = this->action;

                    if (value561 == 0)
                    {
                        first_motion = 40;
                    }
                    else if (value561 == 1)
                    {
                        first_motion = 0x30;
                    }

                    grab_step = 0;
                    grabbed_actor = 0;
                    motion_offset = 2;
                }

                set_motion(first_motion + motion_offset, 0.0f, 0, 0);
                action_step += motion_offset & 0xFF;
            }
        }

        break;
    case 2:
        if (((BattleEffectBody*)this)->motion_player.is_finished())
        {
            grab_step = 0;
            grabbed_actor = 0;
            u8 action = this->action;

            if (action == 0)
            {
                set_motion(0x2A, 0.0f, 0, 0);
            }
            else if (action == 1)
            {
                set_motion(50, 0.0f, 0, 0);
            }
            else
            {
                suppresses_hits = 1;
                set_motion(90, 0.0f, 0, 0);
            }

            action_step++;
        }

        break;
    }

    ((BattleEnemyActor*)this)->enemy_update_action();
}

struct Battle344740Object6
{
    u8 unk00[0x58];
    Battle344740Object4* unk58;
    u8 unk5c[0x4C4];
    float unk520;
};

struct Battle344740Object4
{
    u8 unk00[0x9C];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

/** @brief Keep the enemy at the actor it has grabbed, and keep that actor from acting. */
void BattleKillerWaspActor::update()
{
    FieldVec4A offset;
    FieldVec4A own_position;
    FieldVec4A angles2;
    FieldVec4A rotation;
    FieldVec4A angles22;
    FieldVec4A angles3;

    if (is_ready != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0 && status->phase <= 8 && grab_step != 0)
        {
            if (((BattleActor*)(Battle344740Object6*)grabbed_actor)->is_down() == 0)
            {
                ::get_position(&own_position, this);
                ::get_position(&offset, (const BattleKillerWaspActor*)(Battle344740Object6*)grabbed_actor);
                FieldVec4A* angles = &this->rotation;
                func_004CDA40(&angles3, angles);
                angles2 = angles3;
                angles22 = angles3;
                float x_distance = offset.x - own_position.x;
                float angle = 1.5707964f - atan2f(offset.z - own_position.z, x_distance);

                if (!(angle < 3.1415927f))
                {
                    angle -= 6.2831855f;
                }

                angles2.y = angle;
                lib_quaternion_from_euler((FieldVec4B*)&rotation, (const float*)&angles2);
                this->rotation = rotation;
                subtract_xyz(&offset, &offset, &own_position);
                float distance = vector_length(&offset);
                float reach = 10.0f + (radius + ((Battle344740Object6*)grabbed_actor)->unk520);

                if (!(distance <= reach))
                {
                    distance -= reach;
                }
                else
                {
                    distance = 0.0f;
                }

                ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&velocity);

                if (grab_step == 1)
                {
                    distance = ee_min(distance, 10.0f);
                }
                else if (!((BattleActor*)(Battle344740Object6*)grabbed_actor)->get_actor_disable_flags())
                {
                    ((BattleActor*)(Battle344740Object6*)grabbed_actor)->func_002AA980();
                }

                vu0_scale_xyz(&velocity, &velocity, distance);
            }
            else
            {
                grab_step = 0;
                grabbed_actor = 0;
            }
        }

        update_enemy_actor((Battle27F800Object4*)this);
    }
}

/**
 * @brief Let go of the grabbed actor.
 * @param new_state State that starts.
 * @param previous_state State that ended.
 */
void BattleKillerWaspActor::on_state_change(u8 new_state, u8 previous_state)
{
    grab_step = 0;
    grabbed_actor = 0;
    reset_enemy_plan_on_state_change(new_state, previous_state);
}

/** @brief Pick the variant from the character number. */
void BattleKillerWaspActor::on_model_created()
{
    switch (record->character_id)
    {
    case 0xC:
        variant = 0;
        break;
    case 0x92:
        variant = 1;
        break;
    case 0x93:
        variant = 2;
        break;
    case 0x94:
        variant = 3;
        break;
    case 0x95:
        variant = 4;
        break;
    }

    grab_step = 0;
    find_model_joints((Battle2A1390Object4*)this);
}
