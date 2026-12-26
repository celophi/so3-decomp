#include "overlays/3253-00/magic/ray_object.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/magic/magic_common.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_emitters.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/change_clut_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/laser_object.h"
#include "overlays/3253-00/effects/ring_object.h"
#include "overlays/3253-00/effects/sphere_object.h"
#include "overlays/3253-00/interface/effect_manager.h"

class BattleActor;

struct FieldArgumentStore12;

struct Battle3A5C30Object2;
struct Battle3A5C30Object3;
struct Battle3A5C30Object4;
struct Battle3ADD30Object;
struct Battle3B5870Object;

extern u8 D_3E8120[];
extern const u8 D_3E8618[];

u32 func_4A0FC0(u32 value, const void* data);

struct Battle382610Object9
{
    FieldVec4A unk00;
    u8 unk10[0x20];
    float unk30;
    float unk34;
    float unk38;
    u8 unk3c[0x4];
    float unk40;
    float unk44;
    float unk48;
    u8 unk4c[0x34];
    s32 unk80;
    u8 unk84[0x4];
    s32 unk88;
    float unk8c;
    float unk90;
    s32 unk94;
    u8 unk98[0x4];
    float unk9c;
    s32 unka0;
    u8 unka4[0x4];
    float unka8;
    u8 unkac[0x8];
    float unkb4;
    float unkb8;
    float unkbc;
    float unkc0;
    u8 unkc4[0xC];
    s32 unkd0;
    float unkd4;
    u8 unkd8[0x4];
    s32 unkdc;
    s32 unke0;
    u8 unke4[0x4C];
};

class Battle382610Object2
{
public:
    u8 unk00[0xC];

    virtual void func_slot08();

    virtual s32 func_slot0C(Battle382610Object9* params);

    virtual void func_slot10(Battle382610Object9* params);
};

struct Battle382610Object5
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    u8 unk38[0x8];
};

/**
 * @brief Burst the bullet in sparks and a shock wave.
 * @param self Bullet to work on.
 */
void create_ray_bullet_burst(BattleRayBullet* self)
{
    BattleTimedSparkEmitter* object = new (754, D_3E85C8) BattleTimedSparkEmitter;

    if (object != 0)
    {
        Battle382610Object9 settings;
        ((Battle382610Object2*)&object->model)->func_slot10(&settings);
        BattleState* battle = g_battle;
        settings.unk00 = self->position;
        settings.unk88 = 3;
        settings.unk8c = 50.0f;
        settings.unk90 = 25.0f;
        settings.unk94 = 3;
        settings.unk9c = 20.0f;
        settings.unk80 = get_effect_texture(battle->app->clut_changer);
        settings.unka0 = 0xD;
        settings.unka8 = 1.4f;
        settings.unk30 = 1000.0f;
        settings.unk34 = 1000.0f;
        settings.unk38 = 1000.0f;
        settings.unk40 = -700.0f;
        settings.unk44 = -700.0f;
        settings.unk48 = -700.0f;
        settings.unkb4 = -200.0f;
        settings.unkb8 = -350.0f;
        bool has_failed = true;
        settings.unkbc = 2.4f;
        settings.unkc0 = 2.4f;
        settings.unkd0 = 3;
        settings.unkd4 = 1.0f;
        settings.unkdc = 50;
        settings.unke0 = 3;
        object->lifetime = 1.0f;

        if (((Battle382610Object2*)&object->model)->func_slot0C(&settings) != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), object, 1, 2);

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
            func_0013DAA0(0);
        }
    }

    if (object == 0)
    {
        battle_show_debug_text(new (794, D_3E85C8) BattleDebugText, D_3E85E0);
    }

    BattleShockWaveModel* wave = new (797, D_3E85C8) BattleShockWaveModel;

    if (wave != 0)
    {
        set_shared_texture((Battle39B040Object2*)wave, 0x1C, -1);
        FieldVec4A wave_position = self->position;
        wave->set_translation_vector((LibVector4*)&wave_position);
        set_ring_shape((Battle3AE210Object*)wave, 0x804060FF, 0x804060FF, 120.0f, 20.0f, 0.0f);
        wave->unk298 = 0;
        wave->unk29c = 0;
        FieldVec4A size;
        FieldVec4A growth;
        clear_vector((LibVector4*)&size);
        size.x = size.y = 1200.0f;
        clear_vector((LibVector4*)&growth);
        growth.x = growth.y = -800.0f;
        Battle382610Object5* outer = (Battle382610Object5*)&wave->outer_velocity;
        wave->outer_velocity = size;
        vu0_scale_xyz(&outer->unk10, &growth, 0.5f);
        outer->unk30 = -200.0f;
        outer->unk34 = -350.0f;
        outer->unk34 *= 0.5f;
        size.x = size.y = 900.0f;
        growth.x = growth.y = -600.0f;
        Battle382610Object5* inner = (Battle382610Object5*)&wave->inner_velocity;
        inner->unk00 = size;
        vu0_scale_xyz(&inner->unk10, &growth, 0.5f);
        inner->unk30 = -200.0f;
        inner->unk34 = -350.0f;
        inner->unk34 *= 0.5f;
        wave->segment_count = 0xC;
        bool was_added = false;

        if (wave->owner_slot08() != 0)
        {
            s32 slot = battle_add_effect((Battle243E90Object3*)(g_battle->app->effects), wave, 0, 2);

            if (slot >= 0)
            {
                was_added = true;
                wave->unk290 = 2;
                wave->unk294 = slot;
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
        battle_show_debug_text(new (834, D_3E85C8) BattleDebugText, D_3E8600);
    }
}

/**
 * @brief Fade the bullet out without a burst.
 * @param self Bullet to work on.
 */
void fade_out_ray_bullet(BattleRayBullet* self)
{
    self->skips_burst = 1;
    fade_out_effect((Battle3B24E0Object6*)self);
}

void turn_direction_toward(void* self, void* object, Battle3ADD30Object* object2, float amount, s32 value);

/** @brief Turn the bullet toward its goal, faster every tick, and move it on. It bursts within 150 of the goal. */
void BattleRayBullet::update()
{
    FieldVec4A position;
    FieldVec4A direction;

    if (!!has_missing_bits(g_battle->status->pause_flags, unk2a4) || g_battle->status->phase >= 9)
    {
        return;
    }

    func_003AD2A0((Battle3B2750Object11*)this);
    update_effect_shape_lines((BattleEffectOwner*)&unk290);
    position = this->position;
    direction = this->direction;

    if (vector_distance(&position, ((u8*)&goal)) <= 150.0f)
    {
        is_finished = 1;
    }

    turn_direction_toward(&position, ((u8*)&goal), (Battle3ADD30Object*)&direction, turn_speed * g_frame_ticks, 0);
    turn_speed += 0.004363323f * g_frame_ticks;
    turn_speed = ee_min(turn_speed, 0.34906584f);
    this->direction = direction;
    const void* start = &position;
    const void* heading = &direction;
    vu0_move_along_xyz(&position, start, heading, 35.0f * g_frame_ticks);
    this->position = position;

    if (!!is_finished && skips_burst == 0 && g_battle->status->phase <= 4)
    {
        create_ray_bullet_burst(this);
    }
}

/**
 * @brief Load the bullet and work out a speed from the way to the place above its target.
 * @param self Bullet to work on.
 * @param model_data Model file.
 * @param animation_data Animation file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero if the bullet frees the hit shape.
 * @return One if the bullet was loaded, zero otherwise.
 */
s32 load_ray_bullet(BattleRayBullet* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    FieldVec4A position;
    FieldVec4A goal;

    if (load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) == 0)
    {
        return 0;
    }

    position = self->position;
    goal = ((BattleActor*)self->target)->position;
    goal.y = -1200.0f;
    self->speed = 0.02f * vector_distance(&position, &goal);
    return 1;
}

/** @brief Destroy the object. */
BattleRayBullet::~BattleRayBullet()
{
}

/**
 * @brief Skip to the fading state and stop the motion once the animation is over.
 * @param self Effect to work on.
 */
void fade_out_ray_sky_circle(BattleRaySkyCircle* self)
{
    self->state = 2;

    if (battle_part_is_finished(&self->part_set))
    {
        self->advances_motion = 0;
    }
}

/**
 * @brief Hit an actor at three quarters of its height.
 * @param self Effect to work on.
 * @param origin Place where the hit comes from.
 * @param emitter Not used.
 * @param target Actor that was hit.
 */
void hit_actor_with_ray(BattleRaySkyCircle* self, void* origin, s32 emitter, BattleActor* target)
{
    FieldVec4A hit_position = target->position;
    hit_position.y -= 0.75f * target->height;

    if (self->unk338 == 0)
    {
        func_115C20(568, D_3E85C8, 0x18A97, 0, 0, 0, 0);
    }

    if (self->attack_kind == -1)
    {
        func_115C20(569, D_3E85C8, 0x18A98, 0, 0, 0, 0);
    }

    if (self->attack_index == -1)
    {
        func_115C20(570, D_3E85C8, 0x18A98, 0, 0, 0, 0);
    }

    battle_apply_attack_hit(self->unk338, target, &hit_position, self->attack_kind, self->attack_index, origin, 0x100, 0, 0);
}

/** @brief Find the light in the model of the effect. */
void BattleRaySkyCircle::on_model_created()
{
    dark_light = (Battle382E70Object2*)func_4A0FC0((u32)model, D_3E8618);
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

class Battle3832B0Object
{
public:
    Battle3A5C30Object2* unk00;
    u8 unk04[0x8];

    virtual ~Battle3832B0Object();

    virtual s32 func_slot0C(void* value0);

    virtual void func_slot10(void* value0);
};

/** One circle of a wave: how it moves, how it fades and what it looks like. */
struct BattleRayWaveRing
{
    FieldVec4A unk00;
    FieldVec4A unk10;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    float unk38;
    float unk3c;
    u8 unk40[0x4];
    u32 unk44;
    u8 unk48[0x8];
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
 * @param self Effect to work on.
 */
void start_ray_explosions(BattleRaySkyCircle* self)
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
        FieldVec4A place = self->get_position();
        place.x += x;
        place.y = 0.0f;
        place.z += z;
        s32 free_index = -1;

        for (s32 sphere_index = 0; sphere_index < 6; sphere_index++)
        {
            if (self->spheres[sphere_index] == 0)
            {
                free_index = sphere_index;
                break;
            }
        }

        if (free_index >= 0)
        {
            BattleSphereModel* sphere = new (429, D_3E85C8) BattleSphereModel;

            if (sphere != 0)
            {
                sphere->set_translation_vector((LibVector4*)&place);
                sphere->unk938 = 1;
                *(float*)&sphere->radius = 70.0f;
                sphere->color = 0x805050FF;
                sphere->side_count = 8;
                sphere->unk961 = 7;
                sphere->ring_count = 4;
                bool was_added = false;

                if (sphere->owner_slot08() != 0)
                {
                    s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, sphere, 0, 2);

                    if (slot >= 0)
                    {
                        sphere->unk290 = 2;
                        sphere->unk294 = slot;
                        was_added = true;
                        self->spheres[free_index] = sphere;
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
                battle_show_debug_text(new (450, D_3E85C8) BattleDebugText, D_3E8630);
            }
        }
        else
        {
            printf(D_3E8650);
        }

        BattleMultiWaveModel* waves = self->waves;

        if (waves != 0)
        {
            FieldVec4A speed;
            FieldVec4A acceleration;
            clear_vector((LibVector4*)&speed);
            speed.x = speed.y = 1750.0f;
            clear_vector((LibVector4*)&acceleration);
            acceleration.x = acceleration.y = 2800.0f;
            s32 wave_index = find_free_wave((Battle39FF00Object2*)waves);

            if (wave_index >= 0)
            {
                BattleRayWave* wave = (BattleRayWave*)reset_wave((Battle39FE30Object2*)waves, wave_index);
                wave->unk00 = place;
                wave->unk15 = 0;
                BattleRayWaveRing* inner = (BattleRayWaveRing*)reset_wave_ring((Battle39FE80Object2*)waves, wave_index);
                BattleRayWaveRing* outer = inner;
                outer++;
                inner->unk30 = -730.0f;
                inner->unk34 = -450.0f;
                inner->unk38 = 120.0f;
                inner->unk3c = 100.0f;
                inner->unk44 = 0x804040A0;
                outer->unk30 = -730.0f;
                outer->unk34 = -450.0f;
                outer->unk38 = 30.0f;
                outer->unk3c = -100.0f;
                outer->unk44 = 0;
                outer->unk00 = speed;
                outer->unk10 = acceleration;
                speed.x = speed.y = 2200.0f;
                speed.z = -340.0f;
                inner->unk00 = speed;
                inner->unk10 = acceleration;
                start_wave((Battle39FF50Object3*)waves, wave_index);
            }
        }
    }
}

/**
 * @brief Update the circle in the sky. When it is open it rains lasers on the ground, lets spheres burst there and hits for 120 ticks, then it fades out.
 */
void BattleRaySkyCircle::update()
{
    if (!has_missing_bits(g_battle->status->pause_flags, unk2a4))
    {
        if (g_battle->status->phase >= 6 && waves != 0)
        {
            waves->ends_when_idle = 1;
            waves = 0;
        }

        BattleEffect::update();
        update_effect_shape_lines((BattleEffectOwner*)&unk290);
        float time = timer;

        switch (state)
        {
        case 0:
            if (battle_part_is_finished(&part_set))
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
            test_effect_hit((Battle3B5870Object*)&unk290, &ground_position, 0xF, 4);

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
                    emit_laser_trail(lasers->unk00, (Battle3A5C30Object3*)&start, (Battle3A5C30Object4*)&end);
                }

                pattern_index = pattern;
            }

            explosion_timer -= g_frame_ticks;

            if (explosion_timer <= 0.0f)
            {
                explosion_timer = 3.0f;
                start_ray_explosions(this);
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
            FieldVec4A color = scale;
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

struct Battle3832B0Object3
{
    u8 unk00[0x4];
    float unk04;
    u8 unk08[0x18];
    s32 unk20;
    s32 unk24;
    u8 unk28[0x4];
    float unk2c;
    u8 unk30[0x4];
    s32 unk34;
    u8 unk38[0xC];
    s32 unk44;
    float unk48;
    s32 unk4c;
    s32 unk50;
    float unk54;
    float unk58;
    s32 unk5c;
    float unk60;
    s32 unk64;
    float unk68;
    s32 unk6c;
    s32 unk70;
    s32 unk74;
    u8 unk78[0x8];
};

/**
 * @brief Load the circle 1200 above its target and make the objects that draw its lasers and its waves.
 * @param self Effect to work on.
 * @param model_data Model file.
 * @param animation_data Animation file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero if the effect frees the hit shape.
 * @return One if the effect was loaded, zero otherwise.
 */
s32 load_ray_sky_circle(BattleRaySkyCircle* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    FieldVec4A position;
    Battle3832B0Object3 settings;
    FieldVec4A settings_position;

    if (load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) == 0)
    {
        return 0;
    }

    position = ((BattleActor*)self->target)->position;
    position.y = -1200.0f;
    self->position = position;
    Battle3832B0Object* lasers = (Battle3832B0Object*)operator new(0x10, 149, D_3E85C8);

    if (lasers != 0)
    {
        lasers = (Battle3832B0Object*)func_0039ECA0((FieldArgumentStore12*)lasers);
    }

    if (lasers != 0)
    {
        lasers->func_slot10(&settings_position);
        settings_position = self->position;
        settings.unk04 = 1.0f;
        func_004EA000(&settings);
        settings.unk44 = 0x3F860A92;
        settings.unk68 = 3.0f;
        settings.unk20 = self->laser_texture;
        settings.unk2c = 1.0f;
        settings.unk34 = 1;
        settings.unk48 = 600.0f;
        settings.unk50 = 0xC51C4000;
        settings.unk54 = -3200.0f;
        settings.unk58 = 12.0f;
        settings.unk6c = 0x3F1C61AA;
        settings.unk64 = 0x44BB8000;
        settings.unk5c = 2;
        settings.unk60 = 0.25f;
        settings.unk70 = 0x24;
        settings.unk74 = 0xF;
        settings.unk24 = 0;
        settings.unk4c = 0;

        if (lasers->func_slot0C(&settings_position) != 0)
        {
            self->lasers = lasers;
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
        battle_show_debug_text(new (188, D_3E85C8) BattleDebugText, D_3E8678);
    }

    BattleMultiWaveModel* waves = new (191, D_3E85C8) BattleMultiWaveModel;

    if (waves != 0)
    {
        waves->segment_count = 10;
        bool was_added = false;

        if (allocate_waves((Battle3A16D0Object3*)waves, 6) != 0)
        {
            waves->unk938 = 1;
            set_shared_texture((Battle39B040Object2*)waves, 0x29, 0);
            FieldVec4A place = self->position;
            place.y = -15.0f;
            waves->set_translation_vector((LibVector4*)&place);
            waves->unk298 = 0;
            waves->unk29c = 24.0f;

            if (waves->owner_slot08() != 0)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, waves, 0, 2);

                if (slot >= 0)
                {
                    was_added = true;
                    waves->unk290 = 2;
                    waves->unk294 = slot;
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

    self->waves = waves;

    if (waves == 0)
    {
        battle_show_debug_text(new (220, D_3E85C8) BattleDebugText, D_3E8690);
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
