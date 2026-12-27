#include "overlays/3253-00/magic/ray_object.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/magic/magic_common.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_emitters.h"
#include "overlays/3454-00/battle_spark_settings.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/change_clut_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/laser_object.h"
#include "overlays/3253-00/effects/ring_object.h"
#include "overlays/3253-00/effects/sphere_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/battle_laser_grid.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/scene.h"

class BattleActor;

struct Battle3B5870Object;

extern u8 D_3E8120[];
extern const char g_dark_light_text[];

class Battle382610Object2
{
public:
    u8 unk00[0xC];

    virtual void func_slot08();

    virtual s32 func_slot0C(BattleSparkSettings* params);

    virtual void func_slot10(BattleSparkSettings* params);
};

/**
 * @brief Burst the bullet in sparks and a shock wave.
 */
void BattleRayBullet::create_ray_bullet_burst()
{
    BattleTimedSparkEmitter* object = new (754, g_ray_object_cpp_name) BattleTimedSparkEmitter;

    if (object != 0)
    {
        BattleSparkSettings settings;
        ((Battle382610Object2*)&object->model)->func_slot10(&settings);
        BattleState* battle = g_battle;
        settings.position = position;
        settings.emission_flags = 3;
        settings.emission_rate = 50.0f;
        settings.offscreen_emission_rate = 25.0f;
        settings.primitive = 3;
        settings.start_radius = 20.0f;
        settings.image_file = battle->app->effect_textures->get_texture();
        settings.image_index = 0xD;
        settings.velocity_spread = 1.4f;
        settings.velocity.x = 1000.0f;
        settings.velocity.y = 1000.0f;
        settings.velocity.z = 1000.0f;
        settings.acceleration.x = -700.0f;
        settings.acceleration.y = -700.0f;
        settings.acceleration.z = -700.0f;
        settings.alpha_speed = -200.0f;
        settings.alpha_acceleration = -350.0f;
        bool has_failed = true;
        settings.width = 2.4f;
        settings.height = 2.4f;
        settings.trail_kind = 3;
        settings.trail_step = 1.0f;
        settings.spark_count = 50;
        settings.trail_length = 3;
        object->lifetime = 1.0f;

        if (((Battle382610Object2*)&object->model)->func_slot0C(&settings) != 0)
        {
            s32 slot = g_battle->app->effects->add(object, 1, 2);

            if (slot >= 0)
            {
                has_failed = false;
                object->pool = 2;
                object->slot = slot;
            }
        }

        if (has_failed)
        {
            object->destroy();
            object = 0;
            FlushCache(0);
        }
    }

    if (object == 0)
    {
        battle_show_debug_text(new (794, g_ray_object_cpp_name) BattleDebugText, g_ray_bullet_spark_effect_text);
    }

    BattleShockWaveModel* wave = new (797, g_ray_object_cpp_name) BattleShockWaveModel;

    if (wave != 0)
    {
        set_shared_texture(wave, 0x1C, -1);
        FieldVec4A wave_position = position;
        wave->set_translation_vector((LibVector4*)&wave_position);
        set_ring_shape((Battle3AE210Object*)wave, 0x804060FF, 0x804060FF, 120.0f, 20.0f, 0.0f);
        wave->end_mode = 0;
        wave->end_limit = 0;
        FieldVec4A size;
        FieldVec4A growth;
        clear_vector((LibVector4*)&size);
        size.x = size.y = 1200.0f;
        clear_vector((LibVector4*)&growth);
        growth.x = growth.y = -800.0f;
        BattleWaveMotion* outer = &wave->outer;
        outer->set(size, growth, -200.0f, -350.0f);
        size.x = size.y = 900.0f;
        growth.x = growth.y = -600.0f;
        BattleWaveMotion* inner = &wave->inner;
        inner->set(size, growth, -200.0f, -350.0f);
        wave->segment_count = 0xC;
        bool was_added = false;

        if (wave->owner_slot08())
        {
            s32 slot = g_battle->app->effects->add(wave, 0, 2);

            if (slot >= 0)
            {
                was_added = true;
                wave->pool = 2;
                wave->slot = slot;
            }
        }

        if (!was_added)
        {
            wave->destroy();
            wave = 0;
            FlushCache(0);
        }
    }

    if (wave == 0)
    {
        battle_show_debug_text(new (834, g_ray_object_cpp_name) BattleDebugText, g_ray_bullet_shock_wave_text);
    }
}

/**
 * @brief Fade the bullet out without a burst.
 */
void BattleRayBullet::fade_out_ray_bullet()
{
    skips_burst = 1;
    fade_out_effect((Battle3B24E0Object6*)this);
}

void turn_direction_toward(const void* self, const void* object, FieldVec4A* object2, float amount, s32 value);

/** @brief Turn the bullet toward its goal, faster every tick, and move it on. It bursts within 150 of the goal. */
void BattleRayBullet::update()
{
    FieldVec4A position;
    FieldVec4A direction;

    if (!!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask) || g_battle->status->phase >= 9)
    {
        return;
    }

    BattleEffect::update();
    ((BattleEffectOwner*)(&pool))->update_effect_shape_lines();
    position = this->position;
    direction = this->direction;

    if (vector_distance(&position, ((u8*)&goal)) <= 150.0f)
    {
        is_finished = 1;
    }

    turn_direction_toward(&position, ((u8*)&goal), (FieldVec4A*)&direction, turn_speed * g_frame_ticks, 0);
    turn_speed += 0.004363323f * g_frame_ticks;
    turn_speed = ee_min(turn_speed, 0.34906584f);
    this->direction = direction;
    const void* start = &position;
    const void* heading = &direction;
    vu0_move_along_xyz(&position, start, heading, 35.0f * g_frame_ticks);
    this->position = position;

    if (!!is_finished && skips_burst == 0 && g_battle->status->phase <= 4)
    {
        create_ray_bullet_burst();
    }
}

/**
 * @brief Load the bullet and work out a speed from the way to the place above its target.
 * @param model_data Model file.
 * @param animation_data Animation file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero if the bullet frees the hit shape.
 * @return One if the bullet was loaded, zero otherwise.
 */
s32 BattleRayBullet::load_ray_bullet(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    FieldVec4A position;
    FieldVec4A goal;

    if (load_effect((Battle3B31B0Object2*)this, model_data, animation_data, shape_data, owns_shape_data) == 0)
    {
        return 0;
    }

    position = this->position;
    goal = ((BattleActor*)target)->position;
    goal.y = -1200.0f;
    speed = 0.02f * vector_distance(&position, &goal);
    return 1;
}

/** @brief Destroy the object. */
BattleRayBullet::~BattleRayBullet()
{
}

/**
 * @brief Skip to the fading state and stop the motion once the animation is over.
 */
void BattleRaySkyCircle::fade_out_ray_sky_circle()
{
    state = 2;

    if (motion_player.is_finished())
    {
        advances_motion = 0;
    }
}

/**
 * @brief Hit an actor at three quarters of its height.
 * @param origin Place where the hit comes from.
 * @param emitter Not used.
 * @param target Actor that was hit.
 */
void BattleRaySkyCircle::hit_actor_with_ray(void* origin, s32 emitter, BattleActor* target)
{
    FieldVec4A hit_position = target->position;
    hit_position.y -= 0.75f * target->height;

    if (attacker == 0)
    {
        debug_report_error(568, g_ray_object_cpp_name, 0x18A97, 0, 0, 0, 0);
    }

    if (attack_kind == -1)
    {
        debug_report_error(569, g_ray_object_cpp_name, 0x18A98, 0, 0, 0, 0);
    }

    if (attack_index == -1)
    {
        debug_report_error(570, g_ray_object_cpp_name, 0x18A98, 0, 0, 0, 0);
    }

    battle_apply_attack_hit(attacker, target, &hit_position, attack_kind, attack_index, origin, 0x100, 0, 0);
}

/** @brief Find the light in the model of the effect. */
void BattleRaySkyCircle::on_model_created()
{
    dark_light = (Battle382E70Object2*)model->lib_find_light_entry(g_dark_light_text);
}

struct Battle382E70Object
{
    float unk00;
    float unk04;
};

struct Battle382E70Object2
{
    u8 unk00[0x22C];
    float unk22c;
};

/** Place and settings of one wave. */
struct BattleRayWave
{
    FieldVec4A unk00;
    u8 unk10[0x5];
    s8 unk15;
};

void test_effect_hit(Battle3B5870Object* self, void* object, u8 value, u8 value2);

/**
 * @brief Let spheres burst on the ground below the circle, one for every tick that has passed, and start a wave with each.
 */
void BattleRaySkyCircle::start_ray_explosions()
{
    s32 count = g_frame_ticks;

    for (s32 index = 0; index < count; index++)
    {
        Battle382E70Object* offset = (Battle382E70Object*)D_3E8120 + battle_random() % 10;
        float x_random;
        *(u32*)&x_random = (lib_light_random() & 0x7FFFFF) | 0x3F800000;
        float x = offset->unk00 + (200.0f - 400.0f * (x_random - 1.0f));
        float z_random;
        *(u32*)&z_random = (lib_light_random() & 0x7FFFFF) | 0x3F800000;
        float z = offset->unk04 + (200.0f - 400.0f * (z_random - 1.0f));
        FieldVec4A place = get_position();
        place.x += x;
        place.y = 0.0f;
        place.z += z;
        s32 free_index = -1;

        for (s32 sphere_index = 0; sphere_index < 6; sphere_index++)
        {
            if (spheres[sphere_index] == 0)
            {
                free_index = sphere_index;
                break;
            }
        }

        if (free_index >= 0)
        {
            BattleSphereModel* sphere = new (429, g_ray_object_cpp_name) BattleSphereModel;

            if (sphere != 0)
            {
                sphere->set_translation_vector((LibVector4*)&place);
                sphere->blend_mode = 1;
                sphere->radius = 70.0f;
                sphere->color = 0x805050FF;
                sphere->side_count = 8;
                sphere->unk961 = 7;
                sphere->ring_count = 4;
                bool was_added = false;

                if (sphere->owner_slot08())
                {
                    s32 slot = g_battle->app->effects->add(sphere, 0, 2);

                    if (slot >= 0)
                    {
                        sphere->pool = 2;
                        sphere->slot = slot;
                        was_added = true;
                        spheres[free_index] = sphere;
                    }
                }

                if (!was_added)
                {
                    sphere->destroy();
                    sphere = 0;
                    FlushCache(0);
                }
            }

            if (sphere == 0)
            {
                battle_show_debug_text(new (450, g_ray_object_cpp_name) BattleDebugText, g_ray_explode_sphere_text);
            }
        }
        else
        {
            printf(g_ray_object_sphere_task_is_text);
        }

        BattleMultiWaveModel* waves = this->waves;

        if (waves != 0)
        {
            FieldVec4A speed;
            FieldVec4A acceleration;
            clear_vector((LibVector4*)&speed);
            speed.x = speed.y = 1750.0f;
            clear_vector((LibVector4*)&acceleration);
            acceleration.x = acceleration.y = 2800.0f;
            s32 wave_index = waves->find_free_wave();

            if (wave_index >= 0)
            {
                BattleRayWave* wave = (BattleRayWave*)waves->reset_wave(wave_index);
                wave->unk00 = place;
                wave->unk15 = 0;
                BattleWaveRing* inner = waves->reset_wave_ring(wave_index);
                BattleWaveRing* outer = inner;
                outer++;
                inner->alpha_speed = -730.0f;
                inner->alpha_acceleration = -450.0f;
                inner->radius = 120.0f;
                inner->height = 100.0f;
                inner->color = 0x804040A0;
                outer->alpha_speed = -730.0f;
                outer->alpha_acceleration = -450.0f;
                outer->radius = 30.0f;
                outer->height = -100.0f;
                outer->color = 0;
                outer->velocity = speed;
                outer->acceleration = acceleration;
                speed.x = speed.y = 2200.0f;
                speed.z = -340.0f;
                inner->velocity = speed;
                inner->acceleration = acceleration;
                waves->start_wave(wave_index);
            }
        }
    }
}

/**
 * @brief Update the circle in the sky. When it is open it rains lasers on the ground, lets spheres burst there and hits for 120 ticks, then it fades out.
 */
void BattleRaySkyCircle::update()
{
    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        if (g_battle->status->phase >= 6 && waves != 0)
        {
            waves->ends_when_idle = 1;
            waves = 0;
        }

        BattleEffect::update();
        ((BattleEffectOwner*)(&pool))->update_effect_shape_lines();
        float time = timer;

        switch (state)
        {
        case 0:
            if (motion_player.is_finished())
            {
                advances_motion = 0;
                state = 1;
                pattern_index = 0;
                hit_interval = 30.0f;
            }

            return;
        case 1:
        {
            FieldVec4A ground_position = position;
            ground_position.y = 0.0f;
            test_effect_hit((Battle3B5870Object*)&pool, &ground_position, 0xF, 4);

            if (lasers != 0)
            {
                u8 pattern = pattern_index;
                s32 line_count = 3.0f * g_frame_ticks;

                for (s32 index = 0; index < line_count; index++)
                {
                    Battle382E70Object* offset = (Battle382E70Object*)((s32)D_3E8120 + (pattern & 0xFF) * 8);
                    pattern++;

                    if (pattern >= 10)
                    {
                        pattern = 0;
                    }

                    FieldVec4A start;
                    clear_vector((LibVector4*)&start);
                    start.x = offset->unk00;
                    start.z = offset->unk04;
                    FieldVec4A end = start;
                    end.x += 200.0f - 400.0f * lib_light_random_fraction();
                    end.y = 1000.0f;
                    end.z += 200.0f - 400.0f * lib_light_random_fraction();
                    ((BattleLaserModel*)lasers->model)->emit_trail(&start, &end);
                }

                pattern_index = pattern;
            }

            explosion_timer -= g_frame_ticks;

            if (explosion_timer <= 0.0f)
            {
                explosion_timer = 3.0f;
                start_ray_explosions();
            }

            if (!(time < 120.0f))
            {
                state = 2;
                time = 0.0f;

                if (waves != 0)
                {
                    waves->ends_when_idle = 1;
                    waves = 0;
                }
            }

            break;
        }
        case 2:
        {
            FieldVec4A color = this->color;
            float opacity = color.x * (1.0f - 0.025f * time);
            opacity = ee_max(opacity, 0.0f);
            color.w = opacity;
            battle_effect_body_set_color((Battle270810Object6*)this, &color);

            if (dark_light != 0)
            {
                dark_light->unk22c *= opacity;
            }

            if (opacity == 0.0f && are_spheres_gone != 0)
            {
                state++;
                is_finished = 1;
                delete lasers;
                lasers = 0;
                FlushCache(0);
            }

            break;
        }
        default:
            is_finished = 1;
            break;
        }

        bool are_gone = true;

        for (s32 index = 0; index < 6; index++)
        {
            BattleSphereModel* sphere = spheres[index];

            if (sphere != 0)
            {
                FieldVec4A size = *(FieldVec4A*)&sphere->scale;
                FieldVec4A color = *(FieldVec4A*)&sphere->base_color_factor;
                size.z = size.y = size.x = size.x + 0.45f * g_frame_ticks;
                sphere->set_scale_vector((LibVector4*)&size);
                float opacity = color.w - 0.125f * g_frame_ticks;
                opacity = ee_max(opacity, 0.0f);
                color.w = opacity;
                *(FieldVec4A*)&sphere->base_color_factor = color;
                vu0_multiply_xyzw(&sphere->combined_color_factor, &sphere->base_color_factor, &sphere->color_modulation);

                if (opacity <= 0.0f)
                {
                    static_cast<BattleModelSettings&>(*sphere).release();
                    spheres[index] = 0;
                }
                else
                {
                    are_gone = false;
                }
            }
        }

        are_spheres_gone = are_gone;
        time += g_frame_ticks;
        timer = time;
    }
}

/**
 * @brief Load the circle 1200 above its target and make the objects that draw its lasers and its waves.
 * @param model_data Model file.
 * @param animation_data Animation file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero if the effect frees the hit shape.
 * @return One if the effect was loaded, zero otherwise.
 */
s32 BattleRaySkyCircle::load_ray_sky_circle(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    FieldVec4A position;
    BattleLaserSettings settings;

    if (load_effect((Battle3B31B0Object2*)this, model_data, animation_data, shape_data, owns_shape_data) == 0)
    {
        return 0;
    }

    position = ((BattleActor*)target)->position;
    position.y = -1200.0f;
    this->position = position;
    BattleLaserEmitter* lasers = new (149, g_ray_object_cpp_name) BattleLaserEmitter;

    if (lasers != 0)
    {
        lasers->set_default_settings(&settings);
        settings.position = this->position;
        settings.direction.y = 1.0f;
        lib_normalize_vector3((float*)&settings.direction);
        settings.spread = 1.0471976f;
        settings.turn_time = 3.0f;
        settings.image_file = laser_texture;
        settings.emission_rate = 1.0f;
        settings.blend_mode = 1;
        settings.speed = 600.0f;
        settings.alpha_speed = -2500.0f;
        settings.alpha_acceleration = -3200.0f;
        settings.width = 12.0f;
        settings.turn_speed = 0.61086524f;
        settings.max_distance = 1500.0f;
        settings.step_unit = 2;
        settings.step_time = 0.25f;
        settings.trail_count = 0x24;
        settings.points_per_trail = 0xF;
        settings.image_index = 0;
        settings.acceleration = 0;

        if (lasers->create_model(&settings) != 0)
        {
            this->lasers = lasers;
        }
        else
        {
            delete lasers;
            lasers = 0;
            FlushCache(0);
        }
    }

    if (lasers == 0)
    {
        battle_show_debug_text(new (188, g_ray_object_cpp_name) BattleDebugText, g_ray_laser_text);
    }

    BattleMultiWaveModel* waves = new (191, g_ray_object_cpp_name) BattleMultiWaveModel;

    if (waves != 0)
    {
        waves->segment_count = 10;
        bool was_added = false;

        if (waves->allocate_waves(6) != 0)
        {
            waves->blend_mode = 1;
            set_shared_texture((BattleBufferedModel*)waves, 0x29, 0);
            FieldVec4A place = this->position;
            place.y = -15.0f;
            waves->set_translation_vector((LibVector4*)&place);
            waves->end_mode = 0;
            waves->end_limit = 24.0f;

            if (waves->owner_slot08())
            {
                s32 slot = g_battle->app->effects->add(waves, 0, 2);

                if (slot >= 0)
                {
                    was_added = true;
                    waves->pool = 2;
                    waves->slot = slot;
                }
            }
        }

        if (!was_added)
        {
            waves->destroy();
            waves = 0;
            FlushCache(0);
        }
    }

    this->waves = waves;

    if (waves == 0)
    {
        battle_show_debug_text(new (220, g_ray_object_cpp_name) BattleDebugText, g_ray_shock_wave_text);
    }

    return 1;
}

/** @brief Delete the lasers that the circle still has. */
BattleRaySkyCircle::~BattleRaySkyCircle()
{
    if (lasers != 0)
    {
        delete lasers;
        lasers = 0;
        FlushCache(0);
    }
}
