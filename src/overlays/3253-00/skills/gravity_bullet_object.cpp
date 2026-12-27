#include "overlays/3253-00/skills/gravity_bullet_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/effect_owner.h"
#include "overlays/3253-00/effects/ring_object.h"
#include "overlays/3253-00/effects/sphere_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/skills/gravity_bullet.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/skills/skill_rings.h"
#include "overlays/lib/quaternion.h"

/**
 * @brief Go to the end of the bullet's motion and stop the effect on the ground.
 */
void BattleGravityBulletEffect::fade_out_gravity_bullet()
{
    if (fade_timer == 0.0f)
    {
        motion_player.set_frame(168.0f);
        second_step = 2;
        BattleEffect* ground_effect = this->ground_effect;

        if (ground_effect != 0)
        {
            ground_effect->advances_motion = 0;
            has_ground_effect = 0;
        }
    }

    fade_timer += g_frame_ticks;
}

class BattleEffect;

struct Battle3B5870Object;

/**
 * @brief Show two spreading rings where the gravity bullet starts, turned in the direction of its flight.
 * @param bullet Gravity bullet.
 */
void create_gravity_bullet_rings(BattleEffect* bullet)
{
    BattleShockWaveModel* rings = new (254, g_gravity_villet_object_cpp_name) BattleShockWaveModel;

    if (rings != 0)
    {
        set_shared_texture(rings, 0x12, 4);
        FieldVec4A direction = bullet->direction;
        vu0_begin_move_along_xyz(&bullet->position, &direction, 60.0f);
        rings->facing = direction;
        FieldVec4A ring_position;
        vu0_end_move_against_xz(&ring_position);
        rings->set_translation_vector((const LibVector4*)&ring_position);
        set_skill_ring_shape(rings, 0x80808080, 0x80808080, 60.0f, -40.0f, 0.0f);
        rings->end_mode = 0;
        rings->end_limit = 0.0f;
        FieldVec4A speed;
        clear_vector((LibVector4*)&speed);
        speed.x = speed.y = 100.0f;
        FieldVec4A acceleration;
        clear_vector((LibVector4*)&acceleration);
        acceleration.x = acceleration.y = 800.0f;
        BattleWaveMotion* outer_growth = &rings->outer;
        outer_growth->set(speed, acceleration, -350.0f, -180.0f);
        BattleWaveMotion* inner_growth = &rings->inner;
        inner_growth->set(speed, acceleration, -350.0f, -180.0f);
        bool is_added = 0;

        if (rings->owner_slot08())
        {
            s32 slot = g_battle->app->effects->add(rings, 0, 2);

            if (slot >= 0)
            {
                is_added = 1;
                rings->pool = 2;
                rings->slot = slot;
            }
        }

        if (!is_added)
        {
            rings->destroy();
            rings = 0;
            FlushCache(0);
        }
    }

    if (rings == 0)
    {
        battle_show_debug_text(new (307, g_gravity_villet_object_cpp_name) BattleDebugText, g_gravity_villet_start_wave_text);
    }
}

/**
 * @brief Update the bullet: it gets faster on its way and can hit until tick 145. An effect follows it on the ground while it is less than 250 units above it.
 */
void BattleGravityBulletEffect::update_gravity_bullet()
{
    if (has_missing_bits(g_battle->status->pause_flags, effect_pause_mask) || g_battle->status->phase >= 9)
    {
        return;
    }

    BattleEffect::update();
    ((BattleEffectOwner*)(&pool))->update_effect_shape_lines();

    u8 is_finished = motion_player.is_finished();

    if (!is_finished)
    {
        if (second_step > 0)
        {
            vu0_begin_move_along_xyz(&position, &direction, speed);
            speed *= 1.005f;
            FieldVec4A new_position;
            vu0_end_move_along_xyz(&new_position);
            position = new_position;

            if (has_ground_effect && this->ground_effect != 0)
            {
                float ground_height = get_ground_height(&new_position);
                BattleEffect* ground_effect = this->ground_effect;

                if (ground_height - new_position.y <= 250.0f)
                {
                    FieldVec4A ground_position = new_position;
                    ground_position.y = ground_height;
                    ground_effect->position = ground_position;
                }
                else
                {
                    ground_effect->advances_motion = 0;
                    stop_effect_emitters(&ground_effect->pool);
                    has_ground_effect = 0;
                }
            }

            if (second_step == 1)
            {
                ::test_effect_hit((Battle3B5870Object*)&pool, &new_position, 0xF, 4);

                if (!(timer < 145.0f))
                {
                    second_step++;
                }
            }
        }
    }
    else
    {
        this->is_finished = 1;
    }

    if (this->is_finished != 0)
    {
        bool is_done = 1;
        BattleEffect* ground_effect = this->ground_effect;

        if (ground_effect != 0)
        {
            stop_effect_emitters(&ground_effect->pool);

            if (!((BattleEffectOwner*)(&ground_effect->pool))->has_live_particles())
            {
                g_battle->app->effects->remove(ground_effect_pool, ground_effect_slot);
            }
            else
            {
                is_done = 0;
            }
        }

        if (is_done)
        {
            static_cast<BattleEffectOwner&>(*this).release();
        }
    }

    timer += g_frame_ticks;
}

/**
 * @brief Load the bullet and create the effect that follows it on the ground.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 BattleGravityBulletEffect::load_gravity_bullet(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    if (load_effect((Battle3B31B0Object2*)this, model_data, animation_data, shape_data, owns_shape_data) == 0)
    {
        return 0;
    }

    BattleEffect* smoke = new (87, g_gravity_villet_object_cpp_name) BattleEffect;

    if (smoke != 0)
    {
        FieldVec4A ground_position = position;
        ground_position.y = get_ground_height(&ground_position);
        smoke->position = ground_position;
        FieldVec4A angles;
        clear_vector((LibVector4*)&angles);
        lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&direction, 0.0f);
        lib_quaternion_from_euler((FieldVec4B*)&smoke->rotation, (const float*)&angles);
        bool has_failed = 1;

        if (smoke->load((void*)smoke_model_data, smoke_particle_data, 0, 0) & 0xFF)
        {
            s32 slot = g_battle->app->effects->add(smoke, 1, 2);

            if (slot >= 0)
            {
                smoke->ends_itself = 1;
                ground_effect_slot = slot;
                ground_effect_pool = 2;
                has_failed = 0;
            }
        }

        if (has_failed)
        {
            delete smoke;
            smoke = 0;
            FlushCache(0);
        }
    }

    ground_effect = smoke;

    if (smoke == 0)
    {
        battle_show_debug_text(new (126, g_gravity_villet_object_cpp_name) BattleDebugText, g_gravity_villet_smoke_text);
    }

    hit_interval = 6.0f;
    hit_mode = 2;
    return 1;
}
