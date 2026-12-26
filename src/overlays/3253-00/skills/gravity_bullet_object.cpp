#include "overlays/3253-00/skills/gravity_bullet_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3454-00/battle_body_parts.h"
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
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/gravity_bullet.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/skills/skill_rings.h"

/**
 * @brief Go to the end of the bullet's motion and stop the effect on the ground.
 * @param self Bullet.
 */
void fade_out_gravity_bullet(BattleGravityBulletEffect* self)
{
    if (self->fade_timer == 0.0f)
    {
        battle_set_part_frame(&self->part_set, 168.0f);
        self->unk36d = 2;
        BattleEffect* ground_effect = self->ground_effect;

        if (ground_effect != 0)
        {
            ground_effect->advances_motion = 0;
            self->has_ground_effect = 0;
        }
    }

    self->fade_timer += g_frame_ticks;
}

class BattleEffect;

struct Battle3B5870Object;

/**
 * @brief Show two spreading rings where the gravity bullet starts, turned in the direction of its flight.
 * @param bullet Gravity bullet.
 */
void create_gravity_bullet_rings(BattleEffect* bullet)
{
    BattleShockWaveModel* rings = new (254, D_3E3BE0) BattleShockWaveModel;

    if (rings != 0)
    {
        set_shared_texture((Battle39B040Object2*)rings, 0x12, 4);
        FieldVec4A direction = bullet->direction;
        vu0_begin_move_along_xyz(&bullet->position, &direction, 60.0f);
        rings->facing = direction;
        FieldVec4A ring_position;
        vu0_end_move_against_xz(&ring_position);
        rings->set_translation_vector((const LibVector4*)&ring_position);
        set_skill_ring_shape(rings, 0x80808080, 0x80808080, 60.0f, -40.0f, 0.0f);
        rings->unk298 = 0;
        rings->unk29c = 0.0f;
        FieldVec4A speed;
        clear_vector((LibVector4*)&speed);
        speed.x = speed.y = 100.0f;
        FieldVec4A acceleration;
        clear_vector((LibVector4*)&acceleration);
        acceleration.x = acceleration.y = 800.0f;
        SkillRingGrowth* outer_growth = (SkillRingGrowth*)&rings->outer_velocity;
        outer_growth->set(speed, acceleration, -350.0f, -180.0f);
        SkillRingGrowth* inner_growth = (SkillRingGrowth*)&rings->inner_velocity;
        inner_growth->set(speed, acceleration, -350.0f, -180.0f);
        bool is_added = 0;

        if (rings->owner_slot08() != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, rings, 0, 2);

            if (slot >= 0)
            {
                is_added = 1;
                rings->unk290 = 2;
                rings->unk294 = slot;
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
        battle_show_debug_text(new (307, D_3E3BE0) BattleDebugText, D_3E3C00);
    }
}

/**
 * @brief Update the bullet: it gets faster on its way and can hit until tick 145. An effect follows it on the ground while it is less than 250 units above it.
 * @param self Bullet.
 */
void update_gravity_bullet(BattleGravityBulletEffect* self)
{
    if (has_missing_bits(g_battle->status->pause_flags, self->unk2a4) || g_battle->status->phase >= 9)
    {
        return;
    }

    func_003AD2A0((Battle3B2750Object11*)self);
    update_effect_shape_lines((BattleEffectOwner*)&self->unk290);

    u8 is_finished = battle_part_is_finished(&self->part_set);

    if (!is_finished)
    {
        if (self->unk36d > 0)
        {
            vu0_begin_move_along_xyz(&self->position, &self->direction, self->speed);
            self->speed *= 1.005f;
            FieldVec4A new_position;
            vu0_end_move_along_xyz(&new_position);
            self->position = new_position;

            if (self->has_ground_effect && self->ground_effect != 0)
            {
                float ground_height = get_ground_height(&new_position);
                BattleEffect* ground_effect = self->ground_effect;

                if (ground_height - new_position.y <= 250.0f)
                {
                    FieldVec4A ground_position = new_position;
                    ground_position.y = ground_height;
                    ground_effect->position = ground_position;
                }
                else
                {
                    ground_effect->advances_motion = 0;
                    stop_effect_emitters(&ground_effect->unk290);
                    self->has_ground_effect = 0;
                }
            }

            if (self->unk36d == 1)
            {
                test_effect_hit((Battle3B5870Object*)&self->unk290, &new_position, 0xF, 4);

                if (!(self->timer < 145.0f))
                {
                    self->unk36d++;
                }
            }
        }
    }
    else
    {
        self->is_finished = 1;
    }

    if (self->is_finished != 0)
    {
        bool is_done = 1;
        BattleEffect* ground_effect = self->ground_effect;

        if (ground_effect != 0)
        {
            stop_effect_emitters(&ground_effect->unk290);

            if (!has_live_particles((Battle3B5CC0Object7*)&ground_effect->unk290))
            {
                battle_remove_effect((Battle2440D0Object3*)g_battle->app->effects, self->ground_effect_pool, self->ground_effect_slot);
            }
            else
            {
                is_done = 0;
            }
        }

        if (is_done)
        {
            static_cast<BattleEffectOwner&>(*self).release();
        }
    }

    self->timer += g_frame_ticks;
}

/**
 * @brief Load the bullet and create the effect that follows it on the ground.
 * @param self Bullet.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the effect.
 * @return Whether loading worked.
 */
s32 load_gravity_bullet(BattleGravityBulletEffect* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    if (load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) == 0)
    {
        return 0;
    }

    BattleEffect* smoke = new (87, D_3E3BE0) BattleEffect;

    if (smoke != 0)
    {
        FieldVec4A ground_position = self->position;
        ground_position.y = get_ground_height(&ground_position);
        smoke->position = ground_position;
        FieldVec4A angles;
        clear_vector((LibVector4*)&angles);
        func_004E9850(&angles, &self->direction, 0.0f);
        func_004E8EE0(&smoke->rotation, &angles);
        bool has_failed = 1;

        if (smoke->load((void*)self->smoke_model_data, self->smoke_particle_data, 0, 0) & 0xFF)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, smoke, 1, 2);

            if (slot >= 0)
            {
                smoke->ends_itself = 1;
                self->ground_effect_slot = slot;
                self->ground_effect_pool = 2;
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

    self->ground_effect = smoke;

    if (smoke == 0)
    {
        battle_show_debug_text(new (126, D_3E3BE0) BattleDebugText, D_3E3C20);
    }

    self->hit_interval = 6.0f;
    self->hit_mode = 2;
    return 1;
}
