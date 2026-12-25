#include "overlays/3454-00/effects/dash_effect.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"

class Battle3BE7E0Object2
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

struct Battle3BE7E0Object3
{
    float unk00;
};

struct Battle3BE7E0Object4
{
    u8 unk00[0x78];
    Battle3BE7E0Object5* unk78[1];
};

struct Battle3BE7E0Object5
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

/**
 * @brief Follow the owner and hit every actor of the target side that comes close.
 *
 * Each actor can be hit again only after a pause.
 *
 */
void BattleDashEffect::update()
{
    FieldVec4A new_position;
    FieldVec4A center;
    FieldVec4A hit_position;
    u8 target_side;

    if (!has_missing_bits(g_battle->status->pause_flags, unk2a4))
    {
        if (is_stopped == 0)
        {
            Battle3BE7E0Object2* owner_node = (Battle3BE7E0Object2*)((BattleActor*)unk338)->body_joint;

            if (owner_node->unk61 == 0)
            {
                owner_node->func_slot60();
            }

            new_position.x = owner_node->unk9c;
            new_position.y = owner_node->unkac;
            new_position.z = owner_node->unkbc;
            new_position.w = 1.0f;

            if (has_offset != 0)
            {
                new_position.x += direction.x * this->offset_x;
                new_position.y += offset_y;
                new_position.z += direction.z * this->offset_z;
            }

            position = new_position;
        }
        else
        {
            unk36f++;
        }

        func_003B2750((Battle3B2750Object11*)this);

        if (unk36f <= 2 && g_battle->status->phase <= 4)
        {
            Battle3BE7E0Object3* hit_timer = (Battle3BE7E0Object3*)&hit_timers;
            center = position;
            target_side = this->target_side;
            Battle3BE7E0Object4* actor_list = (Battle3BE7E0Object4*)g_battle->app->characters;
            s32 index = 0;

            while (index < 0xB)
            {
                Battle3BE7E0Object5* actor = actor_list->unk78[index];

                if (hit_timer->unk00 <= 0.0f && actor != 0 && (target_side & 0xFF) == (battle_get_side((BattleActor*)actor, (BattleActor*)unk338) & 0xFF) &&
                    !battle_actor_is_down((BattleActor*)actor) && !is_out_of_battle((const BattleObjectB84*)actor) &&
                    battle_point_near_actor((Battle3ACC50Object*)&center, (Battle3ACC50Object2*)actor, hit_radius) != 0)
                {
                    hit_position = actor->unk60;
                    hit_position.y -= 0.5f * actor->get_unk698();
                    float offset_x = center.x - hit_position.x;
                    float offset_z = center.z - hit_position.z;
                    float inverse = ee_rsqrt(1.0f, offset_x * offset_x + offset_z * offset_z);
                    float actor_radius = actor->unk520;
                    offset_x *= inverse;
                    offset_z *= inverse;
                    hit_position.x += offset_x * actor_radius;
                    hit_position.z += offset_z * actor_radius;
                    battle_apply_attack_hit((BattleActor*)unk338, actor, &hit_position, attack_kind, attack_index, 0, (s32)(256.0f * power_rate), 0, 0);
                    hit_timer->unk00 = hit_interval;
                }

                hit_timer++;
                index++;
            }
        }
    }
}

/**
 * @brief Load the effect, and take the hit radius from its shape and the target side from its owner.
 * @param self Dash effect.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 func_003BEAE0(BattleDashEffect* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    FieldVec4A shape_scale;

    if (!(load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    get_target_scale((Battle3B5900Object2*)&self->unk290, &shape_scale, 0);
    self->model_scale = shape_scale;
    self->hit_radius = 85.0f * *(float*)&self->model_scale;
    void* owner = (void*)(s32)self->unk338;

    if (!(battle_get_side((BattleActor*)owner, owner) & 0xFF))
    {
        self->target_side = 1;
    }
    else
    {
        self->target_side = 0;
    }

    self->unk36f = 0;
    return 1;
}
