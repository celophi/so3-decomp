#include "overlays/3454-00/magic/ice_needle_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"

/**
 * @brief Put the needle in the state that shrinks it away.
 * @param self Needle to work on.
 */
void fade_out_ice_needle(ConstantByteSetterOwnertext_003806E0* self)
{
    self->unk1ac = 0x2;
}

struct Battle270480Object4;
class Battle387660Object3;
struct Battle3B5210Object;

struct Battle387660Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x68];
    s32 unkd8;
    u8 unkdc[0x4];
    float unke0;
    u8 unke4;
    u8 unke5[0xB];
    u8 unkf0[136];
    void* unk178;
    u8 unk17c[0x1C];
    s32 unk198;
    s32 unk19c;
    u8 unk1a0[0x8];
    float unk1a8;
    u8 unk1ac;
    u8 unk1ad[0x23];
    s32 unk1d0;
    float unk1d4;
    u8 unk1d8[0x5];
    s8 unk1dd;
    u8 unk1de[0x42];
    FieldVec4A unk220;
    Battle387660Object3* unk230;
    s8 unk234;
};

struct Battle387660Object4
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s8 unk0c;
    s8 unk0d;
    s8 unk0e;
    s8 unk0f;
    u8 unk10[0x1];
    s8 unk11;
    u8 unk12[0xE];
};

class Battle387660Object3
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

    virtual float func_slot5C(s32 value0, s32 value1);
};

/**
 * @brief Move the needle, hit the first actor in its way and break it on an actor or on the ground. Let it fade out if it meets nothing.
 */
void BattleIceNeedleEffect::update()
{
    Battle387660Object2* self = (Battle387660Object2*)this;
    void* hit_actor;
    FieldVec4A color;
    FieldVec4A position;
    Battle387660Object4 query;
    s32 hit_kind;

    if (has_missing_bits(g_battle->status->pause_flags, self->unke4) || g_battle->status->phase >= 9)
    {
        return;
    }

    func_003B3710((Battle3B3710Object4*)self);
    u8 state = self->unk1ac;
    float time = self->unk1a8;

    switch (state)
    {
    case 1:
    case 2:
        float opacity = 1.0f - 0.05f * time;

        if (opacity <= 0.0f)
        {
            opacity = 0.0f;
            self->unk1dd = 1;
        }

        color.x = opacity;
        color.y = opacity;
        color.z = opacity;
        color.w = opacity;
        battle_effect_body_set_color((Battle270810Object6*)self, &color);
    case 0:
        const void* point = &self->unk60;
        const void* direction = self->unkf0;
        vu0_move_along_xyz_scale_first(&position, point, direction, 35.0f * D_1B6688);

        if (self->unk1ac != 2)
        {
            u8 one = 1;
            query.unk0c = one;
            query.unk0f = one;
            query.unk11 = 4;
            query.unk00 = (s32)&position;
            query.unk04 = (s32)&self->unk220;
            query.unk08 = (s32)&hit_actor;
            query.unk0d = 0;
            query.unk0e = 0;
            hit_kind = find_effect_hit((Battle3B5210Object*)((u8*)self + 0xD0), &query);
        }
        else
        {
            hit_kind = -1;
        }

        if (hit_kind == 0)
        {
            battle_apply_attack_hit(self->unk178, hit_actor, &self->unk220, self->unk198, self->unk19c, &position, (s32)(self->unk1d4 * self->unk1d0), 0, 0);
            position.y = 10000.0f;
            self->unk234 = 1;
            self->unk1dd = 1;
        }
        else if (hit_kind == 3)
        {
            self->unk1dd = 1;
        }
        else if (!(time < self->unke0))
        {
            if (self->unkd8 == 0)
            {
                position.y = 10000.0f;
                self->unk234 = 1;
                self->unk1dd = 1;
            }
            else
            {
                self->unk1ac = 1;
                time = 0.0f;
                set_model_render_mode((Battle270480Object4*)self, 2);
            }
        }
        else
        {
            float lowest_y;
            float highest_y;
            float y;
            y = position.y;
            lowest_y = g_battle->ground_y;
            highest_y = g_battle->ground_max_y;

            if (lowest_y <= y && y <= highest_y)
            {
                float ground = get_ground_height(&position);

                if (!(position.y < ground))
                {
                    position.y = ground;
                    self->unk220 = position;
                    position.y = 10000.0f;
                    self->unk234 = 1;
                    self->unk1dd = 1;
                }
            }
        }

        self->unk60 = position;
        Battle387660Object3* tail = self->unk230;

        if (tail != 0 && self->unk1ac == 0)
        {
            tail->func_slot5C((s32)&position, 1);
        }

        break;
    default:
        self->unk1dd = 1;
        break;
    }

    time += D_1B6688;
    self->unk1a8 = time;
}

/**
 * @brief Load the needle and work out how long it flies until it meets the stage.
 * @param self Needle to work on.
 * @param model_data Model file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero if the needle frees the hit shape.
 * @return One if the needle was loaded, zero otherwise.
 */
s32 load_ice_needle(BattleEffectBody* self, void* model_data, s32 shape_data, s32 owns_shape_data)
{
    if (!(load_model_effect((Battle3B3C00Object2*)self, model_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    g_ground_test_radius = 5.0f;
    float distance = cast_battle_ray(&self->position, &self->motion_slots[3], &self->left_finger_joint, 0, 0, 1, 2000.0f, 100.0f);
    *(s32*)&g_ground_test_radius = 0;

    if (!(distance < 0.0f))
    {
        self->section_start = 0.028571429f * distance;
        self->part_count = 0;
    }
    else
    {
        self->section_start = 57.142857f;
        self->part_count = 1;
    }

    return 1;
}
