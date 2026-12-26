#include "overlays/3454-00/enemies/killer_wasp.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/characters/enemy_character.h"
#include "overlays/3454-00/characters/enemy_plan.h"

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

    u8 unk04[0x54];
    Battle344350Object2* unk58;
    u8 unk5c[0x194];
    u8 unk1f0[816];
    float unk520;
    u8 unk524[0x1E];
    u8 overrides_knockback_power : 1;
    u8 overrides_knockback_resistance : 1;
    u8 unk542_2 : 1;
    u8 suppresses_hits : 1;
    u8 renews_disable_2 : 1;
    u8 is_changing_equipment : 1;
    u8 renews_disable_4 : 1;
    u8 is_updating_conditions : 1;
    u8 unk543[0x1E];
    u8 unk561;
    u8 unk562[0xE];
    u8 unk570;
    u8 unk571[0x617];
    Battle344350Object7* unkb88;
    u8 unkb8c[0x2408];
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
        self->suppresses_hits = 1;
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
                self->suppresses_hits = 0;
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
                    self->suppresses_hits = 0;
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
                    self->suppresses_hits = 1;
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
                self->suppresses_hits = 1;
                self->func_slot20(90, 0.0f, 0, 0);
            }

            self->unk570++;
        }

        break;
    }

    battle_enemy_update_action((BattleEnemyActor*)self);
}

struct Battle344740Object5Bits544
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle344740Object5
{
    u8 unk00[0x58];
    Battle344740Object3* unk58;
    u8 unk5c[0x34];
    FieldVec4A unk90;
    u8 unka0[1152];
    float unk520;
    u8 unk524[0x20];
    u8 was_strengthened : 1;
    u8 has_petrify_tint : 1;
    u8 has_poison_tint : 1;
    u8 has_freeze_tint : 1;
    u8 slows_in_air : 1;
    u8 is_ready : 1;
    u8 touches_ground : 1;
    u8 ignores_gravity : 1;
    u8 unk545[0x2A4F];
    Battle344740Object6* unk2f94;
    s32 unk2f98;
};

struct Battle344740Object3
{
    u8 unk00[0x9C];
    float unk9c;
    u8 unka0[0xC];
    float unkac;
    u8 unkb0[0xC];
    float unkbc;
};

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

float func_004CE4C0(void* object0, const void* object1);

/**
 * @brief Return the position of an actor's body.
 * @param out Receives the position.
 * @param actor Actor.
 */
static inline void get_position(FieldVec4A* out, const Battle344740Object5* actor)
{
    const Battle344740Object3* bone = actor->unk58;
    out->x = bone->unk9c;
    out->y = bone->unkac;
    out->z = bone->unkbc;
    out->w = 1.0f;
}

/** @brief Keep the enemy at the actor it has grabbed, and keep that actor from acting. */
void BattleKillerWaspActor::update()
{
    Battle344740Object5* self = (Battle344740Object5*)this;
    FieldVec4A offset;
    FieldVec4A own_position;
    FieldVec4A angles2;
    FieldVec4A rotation;
    FieldVec4A angles22;
    FieldVec4A angles3;

    if (self->is_ready != 0)
    {
        BattleStatus* status = g_battle->status;

        if (status->pause_flags == 0 && status->phase <= 8 && self->unk2f98 != 0)
        {
            if (battle_actor_is_down((BattleActor*)self->unk2f94) == 0)
            {
                ::get_position(&own_position, self);
                ::get_position(&offset, (const Battle344740Object5*)self->unk2f94);
                FieldVec4A* angles = &self->unk90;
                func_004CDA40(&angles3, angles);
                angles2 = angles3;
                angles22 = angles3;
                float x_distance = offset.x - own_position.x;
                float angle = 1.5707964f - func_00142148(offset.z - own_position.z, x_distance);

                if (!(angle < 3.1415927f))
                {
                    angle -= 6.2831855f;
                }

                angles2.y = angle;
                func_004CE4C0(&rotation, &angles2);
                self->unk90 = rotation;
                subtract_xyz(&offset, &offset, &own_position);
                float distance = vector_length(&offset);
                float reach = 10.0f + (self->unk520 + self->unk2f94->unk520);

                if (!(distance <= reach))
                {
                    distance -= reach;
                }
                else
                {
                    distance = 0.0f;
                }

                func_004CCBE0(&rotation, self->unka0);

                if (self->unk2f98 == 1)
                {
                    distance = ee_min(distance, 10.0f);
                }
                else if (!get_actor_disable_flags((BattleActor*)self->unk2f94))
                {
                    func_002AA980((BattleActor*)self->unk2f94);
                }

                vu0_scale_xyz(self->unka0, self->unka0, distance);
            }
            else
            {
                self->unk2f98 = 0;
                self->unk2f94 = 0;
            }
        }

        update_enemy_actor((Battle27F800Object4*)self);
    }
}

struct WrapperState003449B0
{
    u8 unk00[0x2F94];
    u32 unk2F94;
    u32 unk2F98;
};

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
