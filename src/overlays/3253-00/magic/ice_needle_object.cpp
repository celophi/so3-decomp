#include "overlays/3253-00/magic/ice_needle_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/magic/magic_common.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"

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
    BattleActor* hit_actor;
    FieldVec4A color;
    FieldVec4A next_position;
    Battle387660Object4 query;
    s32 hit_kind;

    if (has_missing_bits(g_battle->status->pause_flags, unk2a4) || g_battle->status->phase >= 9)
    {
        return;
    }

    BattleModelEffect::update();
    update_effect_shape_lines((BattleEffectOwner*)&unk290);
    float time = timer;

    switch (state)
    {
    case 1:
    case 2:
        float opacity = 1.0f - 0.05f * time;

        if (opacity <= 0.0f)
        {
            opacity = 0.0f;
            is_finished = 1;
        }

        color.x = opacity;
        color.y = opacity;
        color.z = opacity;
        color.w = opacity;
        battle_effect_body_set_color((Battle270810Object6*)this, &color);
    case 0:
        const void* point = &position;
        const void* heading = &direction;
        vu0_move_along_xyz_scale_first(&next_position, point, heading, 35.0f * g_frame_ticks);

        if (state != 2)
        {
            u8 one = 1;
            query.unk0c = one;
            query.unk0f = one;
            query.unk11 = 4;
            query.unk00 = (s32)&next_position;
            query.unk04 = (s32)&hit_position;
            query.unk08 = (s32)&hit_actor;
            query.unk0d = 0;
            query.unk0e = 0;
            hit_kind = find_effect_hit((Battle3B5210Object*)&unk290, &query);
        }
        else
        {
            hit_kind = -1;
        }

        if (hit_kind == 0)
        {
            if (unk338 == 0)
            {
                func_115C20(183, D_3E89E0, 0x18A97, 0, 0, 0, 0);
            }

            if (attack_kind == -1)
            {
                func_115C20(184, D_3E89E0, 0x18A98, 0, 0, 0, 0);
            }

            if (attack_index == -1)
            {
                func_115C20(185, D_3E89E0, 0x18A98, 0, 0, 0, 0);
            }

            battle_apply_attack_hit((BattleActor*)unk338, hit_actor, &hit_position, attack_kind, attack_index, &next_position, 0x100, 0, 0);
            next_position.y = 10000.0f;
            has_broken = 1;
            is_finished = 1;
        }
        else if (hit_kind == 3)
        {
            is_finished = 1;
        }
        else if (!(time < unk2a0))
        {
            if (unk298 == 0)
            {
                next_position.y = 10000.0f;
                has_broken = 1;
                is_finished = 1;
            }
            else
            {
                state = 1;
                time = 0.0f;
                set_model_render_mode((Battle270480Object4*)this, 2);
            }
        }
        else
        {
            float lowest_y;
            float highest_y;
            float y;
            y = next_position.y;
            lowest_y = g_battle->ground_y;
            highest_y = g_battle->ground_max_y;

            if (lowest_y <= y && y <= highest_y)
            {
                float ground = get_ground_height(&next_position);

                if (!(next_position.y < ground))
                {
                    next_position.y = ground;
                    hit_position = next_position;
                    next_position.y = 10000.0f;
                    has_broken = 1;
                    is_finished = 1;
                }
            }
        }

        position = next_position;
        Battle387660Object3* tail = (Battle387660Object3*)tail_line;

        if (tail != 0 && state == 0)
        {
            tail->func_slot5C((s32)&next_position, 1);
        }

        break;
    default:
        is_finished = 1;
        break;
    }

    time += g_frame_ticks;
    timer = time;
}

/**
 * @brief Load the needle and work out how long it flies until it meets the stage.
 * @param self Needle to work on.
 * @param model_data Model file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero if the needle frees the hit shape.
 * @return One if the needle was loaded, zero otherwise.
 */
s32 load_ice_needle(BattleIceNeedleEffect* self, void* model_data, s32 shape_data, s32 owns_shape_data)
{
    if (!(load_model_effect((Battle3B3C00Object2*)self, model_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    g_ground_test_radius = 5.0f;
    float distance = cast_battle_ray(&self->position, &self->direction, &self->hit_position, 0, 0, 1, 2000.0f, 100.0f);
    *(s32*)&g_ground_test_radius = 0;

    if (!(distance < 0.0f))
    {
        self->unk2a0 = 0.028571429f * distance;
        self->unk298 = 0;
    }
    else
    {
        self->unk2a0 = 57.142857f;
        self->unk298 = 1;
    }

    return 1;
}
