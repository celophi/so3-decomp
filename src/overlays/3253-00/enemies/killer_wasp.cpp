#include "overlays/3253-00/enemies/killer_wasp.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/enemy_behavior.h"
#include "overlays/3253-00/characters/enemy_character.h"
#include "overlays/3253-00/characters/enemy_plan.h"

struct Battle344350Object2;
struct Battle344350Object3;
float func_004E7600(void* object0, void* object1);

struct Battle344350Object2
{
    u8 unk00[0x9C];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle344350Object3
{
    u8 unk00[0x9C];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

/**
 * @brief Return the position of an actor's body.
 * @param out Receives the position.
 * @param actor Actor.
 */
static inline void get_position(FieldVec4A* out, const BattleKillerWaspActor* actor)
{
    const Battle344350Object2* bone = (Battle344350Object2*)actor->sound_emitter;
    out->x = bone->unk9c;
    out->y = bone->unkac;
    out->z = bone->unkbc;
    out->w = 1.0f;
}

/** @brief Run the attacks: jump at the target and grab it. */
void BattleKillerWaspActor::update_attack()
{
    BattleKillerWaspActor* self = (BattleKillerWaspActor*)this;
    FieldVec4A target_position;
    FieldVec4A offset2;
    FieldVec4A length;
    s32 first_motion;
    s32 motion_offset;

    if (g_battle->status->phase >= 5)
    {
        self->action_step = 100;
    }

    switch (self->action_step)
    {
    case 0:
        self->grab_step = 0;
        self->grabbed_actor = 0;
        self->unk542_bits.has_experience_bonus = 1;
        self->action_step++;
        break;
    case 1:
        if (self->action != 6 && !(battle_get_part_frame((BattlePartSet*)&self->part_set) < 10.0f))
        {
            self->grab_step = 1;
            self->grabbed_actor = self->target;
        }

        if (battle_part_is_finished((BattlePartSet*)&self->part_set))
        {
            if (self->action == 6)
            {
                self->set_motion(0x59, 0.0f, 0, 0);
                self->unk542_bits.has_experience_bonus = 0;
                self->action_step++;
            }
            else
            {
                ::get_position(&offset2, self);
                ::get_position(&target_position, (const BattleKillerWaspActor*)self->target);
                subtract_xyz(&offset2, &offset2, &target_position);

                const FieldVec4A* offset = &offset2;
                FieldVec4A* out = &length;
                vu0_length_xyz(out, offset);

                float target_distance = length.x;

                if (target_distance < 50.0f + (self->radius + self->target->radius))
                {
                    self->unk542_bits.has_experience_bonus = 0;
                    u8 value5612 = self->action;

                    if (value5612 == 0)
                    {
                        first_motion = 40;
                    }
                    else if (value5612 == 1)
                    {
                        first_motion = 0x30;
                    }

                    motion_offset = 1;
                    self->grab_step = 2;
                }
                else
                {
                    self->unk542_bits.has_experience_bonus = 1;
                    u8 value561 = self->action;

                    if (value561 == 0)
                    {
                        first_motion = 40;
                    }
                    else if (value561 == 1)
                    {
                        first_motion = 0x30;
                    }

                    self->grab_step = 0;
                    self->grabbed_actor = 0;
                    motion_offset = 2;
                }

                self->set_motion(first_motion + motion_offset, 0.0f, 0, 0);
                self->action_step += motion_offset & 0xFF;
            }
        }

        break;
    case 2:
        if (battle_part_is_finished((BattlePartSet*)&self->part_set))
        {
            self->grab_step = 0;
            self->grabbed_actor = 0;
            u8 action = self->action;

            if (action == 0)
            {
                self->set_motion(0x2A, 0.0f, 0, 0);
            }
            else if (action == 1)
            {
                self->set_motion(50, 0.0f, 0, 0);
            }
            else
            {
                u8 unused = self->unk542;
                self->unk542_bits.has_experience_bonus = 1;
                self->set_motion(90, 0.0f, 0, 0);
            }

            self->action_step++;
        }

        break;
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

float func_004E8EE0(void* object0, const void* object1);

/**
 * @brief Return the position of an actor's body.
 * @param out Receives the position.
 * @param actor Actor.
 */
static inline void get_position(FieldVec4A* out, const BattleActor* actor)
{
    const LibTransform* bone = (const LibTransform*)actor->sound_emitter;
    out->x = bone->transform.m[0][3];
    out->y = bone->transform.m[1][3];
    out->z = bone->transform.m[2][3];
    out->w = 1.0f;
}

/** @brief Keep the enemy at the actor it has grabbed, and keep that actor from acting. */
void BattleKillerWaspActor::update()
{
    FieldVec4A offset;
    FieldVec4A own_position;
    FieldVec4A angles;
    FieldVec4A new_rotation;
    FieldVec4A unused_angles;
    FieldVec4A own_angles;
    FieldVec4A unused_copy;

    if (flag546 != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0 && status->phase <= 8 && grab_step != 0)
        {
            if (battle_actor_is_down(grabbed_actor) == 0)
            {
                ::get_position(&own_position, this);
                ::get_position(&offset, grabbed_actor);
                // TODO: My guess is that the rotation came from an inline getter, its address is taken before the other argument.
                FieldVec4A* own_rotation = &rotation;
                func_004CDA40(&own_angles, own_rotation);
                angles = own_angles;
                unused_angles = own_angles;
                float x_distance = offset.x - own_position.x;
                float angle = 1.5707964f - atan2f(offset.z - own_position.z, x_distance);

                if (!(angle < 3.1415927f))
                {
                    angle -= 6.2831855f;
                }

                angles.y = angle;
                func_004E8EE0(&new_rotation, &angles);
                rotation = new_rotation;
                subtract_xyz(&offset, &offset, &own_position);
                float distance = vector_length(&offset);
                float reach = 10.0f + (radius + grabbed_actor->radius);

                if (!(distance <= reach))
                {
                    distance -= reach;
                }
                else
                {
                    distance = 0.0f;
                }

                func_004E7600(&new_rotation, &velocity);

                if (grab_step == 1)
                {
                    if (!(distance < 10.0f))
                    {
                        distance = 10.0f;
                    }
                }
                else
                {
                    func_002AFF00((Battle2AAA10Object*)grabbed_actor);
                }

                velocity.x *= distance;
                velocity.y *= distance;
                velocity.z *= distance;
                velocity.w *= distance;
                unused_copy = velocity;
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
    reset_enemy_plan_on_state_change(this, new_state, previous_state);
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
