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
struct Battle344350Object7;

float func_004E7600(void* object0, void* object1);

struct Battle344350Object4Bits542
{
    u8 bit0 : 3;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

class Battle344350Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    u8 unk04[0x58];
    Battle344350Object2* unk58;
    u8 unk5c[0x190];
    u8 unk1f0[816];
    float unk520;
    u8 unk524[0x1E];
    union
    {
        u8 unk542;
        Battle344350Object4Bits542 unk542_bits;
    };
    u8 unk543[0x27];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x60E];
    Battle344350Object7* unkb88;
    u8 unkb8c[0x2418];
    Battle344350Object7* unk2f94;
    s32 unk2f98;
};

struct Battle344350Object2
{
    u8 unk00[0x9C];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

struct Battle344350Object7
{
    u8 unk00[0x58];
    Battle344350Object3* unk58;
    u8 unk5c[0x4C4];
    float unk520;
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
static inline void get_position(FieldVec4A* out, const Battle344350Object4* actor)
{
    const Battle344350Object2* bone = actor->unk58;
    out->x = bone->unk9c;
    out->y = bone->unkac;
    out->z = bone->unkbc;
    out->w = 1.0f;
}

/** @brief Run the attacks: jump at the target and grab it. */
void BattleKillerWaspActor::update_attack()
{
    Battle344350Object4* self = (Battle344350Object4*)this;
    FieldVec4A target_position;
    FieldVec4A offset2;
    FieldVec4A length;
    s32 first_motion;
    s32 motion_offset;

    if (g_battle->status->phase >= 5)
    {
        self->unk570 = 100;
    }

    switch (self->unk570)
    {
    case 0:
        self->unk2f98 = 0;
        self->unk2f94 = 0;
        self->unk542_bits.bit3 = 1;
        self->unk570++;
        break;
    case 1:
        if (self->unk561 != 6 && !(battle_get_part_frame((BattlePartSet*)self->unk1f0) < 10.0f))
        {
            self->unk2f98 = 1;
            self->unk2f94 = self->unkb88;
        }

        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            if (self->unk561 == 6)
            {
                self->func_slot20(0x59, 0.0f, 0, 0);
                self->unk542_bits.bit3 = 0;
                self->unk570++;
            }
            else
            {
                ::get_position(&offset2, self);
                ::get_position(&target_position, (const Battle344350Object4*)self->unkb88);
                subtract_xyz(&offset2, &offset2, &target_position);

                const FieldVec4A* offset = &offset2;
                FieldVec4A* out = &length;
                vu0_length_xyz(out, offset);

                float target_distance = length.x;

                if (target_distance < 50.0f + (self->unk520 + self->unkb88->unk520))
                {
                    self->unk542_bits.bit3 = 0;
                    u8 value5612 = self->unk561;

                    if (value5612 == 0)
                    {
                        first_motion = 40;
                    }
                    else if (value5612 == 1)
                    {
                        first_motion = 0x30;
                    }

                    motion_offset = 1;
                    self->unk2f98 = 2;
                }
                else
                {
                    self->unk542_bits.bit3 = 1;
                    u8 value561 = self->unk561;

                    if (value561 == 0)
                    {
                        first_motion = 40;
                    }
                    else if (value561 == 1)
                    {
                        first_motion = 0x30;
                    }

                    self->unk2f98 = 0;
                    self->unk2f94 = 0;
                    motion_offset = 2;
                }

                self->func_slot20(first_motion + motion_offset, 0.0f, 0, 0);
                self->unk570 += motion_offset & 0xFF;
            }
        }

        break;
    case 2:
        if (battle_part_is_finished((BattlePartSet*)self->unk1f0))
        {
            self->unk2f98 = 0;
            self->unk2f94 = 0;
            u8 action = self->unk561;

            if (action == 0)
            {
                self->func_slot20(0x2A, 0.0f, 0, 0);
            }
            else if (action == 1)
            {
                self->func_slot20(50, 0.0f, 0, 0);
            }
            else
            {
                u8 unused = self->unk542;
                self->unk542_bits.bit3 = 1;
                self->func_slot20(90, 0.0f, 0, 0);
            }

            self->unk570++;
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
