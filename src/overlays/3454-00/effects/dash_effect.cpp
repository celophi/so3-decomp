#include "overlays/3454-00/effects/dash_effect.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/effect_owner.h"

struct Battle3BE7E0Object3
{
    float unk00;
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

    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        if (is_stopped == 0)
        {
            LibTransform* owner_node = (LibTransform*)((BattleActor*)attacker)->body_joint;

            if (owner_node->matrix_ready == 0)
            {
                owner_node->update_transform_matrix();
            }

            new_position.x = owner_node->transform.m[0][3];
            new_position.y = owner_node->transform.m[1][3];
            new_position.z = owner_node->transform.m[2][3];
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
            third_step++;
        }

        func_003B2750((Battle3B2750Object11*)this);

        if (third_step <= 2 && g_battle->status->phase <= 4)
        {
            Battle3BE7E0Object3* hit_timer = (Battle3BE7E0Object3*)&hit_timers;
            center = position;
            target_side = this->target_side;
            BattleCharacterManager* actor_list = (BattleCharacterManager*)g_battle->app->characters;
            s32 index = 0;

            while (index < 0xB)
            {
                BattleActor* actor = (BattleActor*)actor_list->actors[index];

                if (hit_timer->unk00 <= 0.0f && actor != 0 && (target_side & 0xFF) == (actor->battle_get_side((BattleActor*)attacker) & 0xFF) &&
                    !actor->battle_actor_is_down() && !is_out_of_battle((const BattleObjectB84*)actor) &&
                    battle_point_near_actor((Battle3ACC50Object*)&center, (BattleActor*)actor, hit_radius) != 0)
                {
                    hit_position = actor->position;
                    hit_position.y -= 0.5f * actor->get_height();
                    float offset_x = center.x - hit_position.x;
                    float offset_z = center.z - hit_position.z;
                    float inverse = ee_rsqrt(1.0f, offset_x * offset_x + offset_z * offset_z);
                    float actor_radius = actor->radius;
                    offset_x *= inverse;
                    offset_z *= inverse;
                    hit_position.x += offset_x * actor_radius;
                    hit_position.z += offset_z * actor_radius;
                    ((BattleActor*)attacker)->battle_apply_attack_hit(actor, &hit_position, attack_kind, attack_index, 0, (s32)(256.0f * power_rate), 0, 0);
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
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 BattleDashEffect::func_003BEAE0(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    FieldVec4A shape_scale;

    if (!(load_effect((Battle3B31B0Object2*)this, model_data, animation_data, shape_data, owns_shape_data) & 0xFF))
    {
        return 0;
    }

    ((BattleEffectOwner*)(&pool))->get_target_scale(&shape_scale, 0);
    model_scale = shape_scale;
    hit_radius = 85.0f * *(float*)&model_scale;
    void* owner = (void*)(s32)attacker;

    if (!(((BattleActor*)owner)->battle_get_side(owner) & 0xFF))
    {
        target_side = 1;
    }
    else
    {
        target_side = 0;
    }

    third_step = 0;
    return 1;
}
