#include "overlays/3454-00/magic/ray_object.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_emitters.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/change_clut_object.h"
#include "overlays/3454-00/effects/effect_global.h"
#include "overlays/3454-00/effects/laser_object.h"
#include "overlays/3454-00/effects/ring_object.h"
#include "overlays/3454-00/effects/sphere_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/battle_spark_settings.h"
#include "overlays/3454-00/battle_laser_grid.h"
#include "overlays/lib/quaternion.h"

struct Battle382E70Object2;
class BattleActor;

extern u8 D_3E3F60[];
extern const u8 D_3E3FF8[];

class Battle382610Object2
{
public:
    u8 unk00[0xC];

    virtual void func_slot08();

    virtual s32 func_slot0C(BattleSparkSettings* params);

    virtual void func_slot10(BattleSparkSettings* params);
};

class Battle382610Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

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

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8C();

    virtual void func_slot90();

    virtual void func_slot94();

    virtual void func_slot98();

    virtual void func_slot9C();

    virtual void func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotF4();

    virtual void func_slotF8();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual s32 func_slot108(void* value0, void* value1);

    u8 unk04[0x81C];
    s32 unk820;
    s32 unk824;
    s32 unk828;
    s32 unk82c;
    u8 unk830[0x13C];
    s8 unk96c;
    u8 unk96d[0x3];
    BattleWaveMotion unk970;
    BattleWaveMotion unk9b0;
};

/**
 * @brief Burst the bullet in sparks and a shock wave.
 */
void BattleRayBullet::create_ray_bullet_burst()
{
    BattleTimedSparkEmitter* object = new (0) BattleTimedSparkEmitter;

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
            FlushCache(0);
        }
    }

    void* allocated = new (0) BattleShockWaveModel;

    object = (BattleTimedSparkEmitter*)allocated;

    if (((Battle382610Object4*)object) != 0)
    {
        set_shared_texture((Battle39B040Object2*)(((Battle382610Object4*)object)), 0x1C, -1);
        FieldVec4A wave_position = position;
        ((Battle382610Object4*)object)->func_slot20(&wave_position);
        set_ring_shape((Battle3AE210Object*)(((Battle382610Object4*)object)), 0x804060FF, 0x804060FF, 120.0f, 20.0f, 0.0f);
        ((Battle382610Object4*)object)->unk828 = 0;
        ((Battle382610Object4*)object)->unk82c = 0;
        FieldVec4A size;
        FieldVec4A growth;
        clear_vector((LibVector4*)&size);
        size.x = size.y = 1200.0f;
        clear_vector((LibVector4*)&growth);
        growth.x = growth.y = -800.0f;
        BattleWaveMotion* start_shape = &((Battle382610Object4*)object)->unk970;
        *(FieldVec4A*)&((Battle382610Object4*)object)->unk970.velocity = size;
        vu0_scale_xyz(&start_shape->acceleration, &growth, 0.5f);
        start_shape->alpha_speed = -200.0f;
        start_shape->alpha_acceleration = -350.0f;
        start_shape->alpha_acceleration *= 0.5f;
        size.x = size.y = 900.0f;
        growth.x = growth.y = -600.0f;
        BattleWaveMotion* end_shape = &((Battle382610Object4*)object)->unk9b0;
        end_shape->set(size, growth, -200.0f, -350.0f);
        ((Battle382610Object4*)object)->unk96c = 0xC;
        bool was_added = false;

        if (((Battle382610Object4*)object)->func_slot108(end_shape, start_shape) != 0)
        {
            s32 slot = g_battle->app->effects->add(((Battle382610Object4*)object), 0, 2);

            if (slot >= 0)
            {
                was_added = true;
                ((Battle382610Object4*)object)->unk820 = 2;
                ((Battle382610Object4*)object)->unk824 = slot;
            }
        }

        if (!was_added)
        {
            ((Battle382610Object4*)object)->func_slot10();
            FlushCache(0);
        }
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

    if (battle_part_is_finished(&part_set))
    {
        advances_motion = 0;
    }
}

struct Battle382DB0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
};

/**
 * @brief Hit an actor at three quarters of its height.
 * @param origin Place where the hit comes from.
 * @param emitter Not used.
 * @param target Actor that was hit.
 */
void BattleRaySkyCircle::hit_actor_with_ray(void* origin, s32 emitter, Battle382DB0Object2* target)
{
    FieldVec4A hit_position = target->unk60;
    hit_position.y -= 0.75f * target->unk698;
    battle_apply_attack_hit(attacker, target, &hit_position, attack_kind, attack_index, origin, power_rate * power, 0, 0);
}

/** @brief Find the light in the model of the effect. */
void BattleRaySkyCircle::on_model_created()
{
    dark_light = (Battle382E70Object2*)model->lib_find_light_entry((const char*)D_3E3FF8);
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

void test_effect_hit(BattleEffectOwner* self, void* object, u8 value, s8 value2);

/**
 * @brief Update the circle in the sky. When it is open it rains lasers on the ground and hits for 120 ticks, then it fades out.
 */
void BattleRaySkyCircle::update()
{
    FieldVec4A ground_position;
    FieldVec4A start;
    FieldVec4A end;
    FieldVec4A color;

    if (!has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        BattleEffect::update();
        u8 state = this->state;
        float time = timer;

        switch (state)
        {
        case 0:
            if (battle_part_is_finished(&part_set))
            {
                advances_motion = 0;
                this->state = 1;
                this->pattern_index = 0;
                hit_interval = 30.0f;
                BattleEffectSettings settings;
                settings.data = file_index;
                settings.model_entry = 7;
                settings.animation_entry = 8;
                FieldVec4A explosion_position;
                explosion_position = position;
                explosion_position.y = get_ground_height(&explosion_position) - 35.0f;
                settings.position = &explosion_position;
                settings.attacker = (BattleActor*)attacker;
                settings.target = (BattleActor*)this->target;
                create_effect_from_settings(&settings);
            }

            return;
        case 1:
            ground_position = position;
            ground_position.y = 0.0f;
            test_effect_hit((BattleEffectOwner*)&pool, &ground_position, 0xF, 4);

            if (this->lasers != 0)
            {
                u8 pattern_index = this->pattern_index;
                s32 line_count = 3.0f * g_frame_ticks;
                s32 index = 0;

                while (index < line_count)
                {
                    Battle382E70Object* offset = (Battle382E70Object*)((s32)D_3E3F60 + (pattern_index & 0xFF) * 8);
                    pattern_index++;

                    if (pattern_index >= 10)
                    {
                        pattern_index = 0;
                    }

                    clear_vector((LibVector4*)&start);
                    start.x = offset->unk00;
                    start.z = offset->unk04;
                    end = start;
                    end.x += 200.0f - 400.0f * battle_random_fraction();
                    end.y = 1000.0f;
                    end.z += 200.0f - 400.0f * battle_random_fraction();
                    ((BattleLaserModel*)this->lasers->model)->emit_trail(&start, &end);
                    index++;
                }

                this->pattern_index = pattern_index;
            }

            if (!(time < 120.0f))
            {
                time = 0.0f;
                this->state = 2;
            }

            break;
        case 2:
            color = this->scale;
            float opacity = color.x * (1.0f - 0.025f * time);
            opacity = ee_max(opacity, 0.0f);
            color.w = opacity;
            battle_effect_body_set_color((Battle270810Object6*)this, &color);
            Battle382E70Object2* light = dark_light;

            if (light != 0)
            {
                light->unk22c *= opacity;
            }

            if (opacity == 0.0f)
            {
                this->state++;
                is_finished = 1;
                BattleLaserEmitter* lasers = this->lasers;

                delete lasers;

                this->lasers = 0;
                FlushCache(0);
            }

            break;
        default:
            is_finished = 1;
            break;
        }

        time += g_frame_ticks;
        timer = time;
    }
}

/**
 * @brief Load the circle 1200 above its target and make the object that draws its lasers.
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
    BattleLaserEmitter* lasers = new (0) BattleLaserEmitter;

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

            FlushCache(0);
        }
    }

    return 1;
}

/** @brief Delete the lasers that the circle still has. */
BattleRaySkyCircle::~BattleRaySkyCircle()
{
    BattleLaserEmitter* target = lasers;

    if (target != 0)
    {
        delete target;

        lasers = 0;
        FlushCache(0);
    }
}
