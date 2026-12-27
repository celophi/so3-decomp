#include "overlays/3253-00/magic/thunder_flare_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/magic/magic_common.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_spark_settings.h"
#include "overlays/3253-00/characters/base_polygon.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/change_clut_object.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/3253-00/effects/faint_light_object.h"
#include "overlays/3253-00/effects/ring_object.h"
#include "overlays/3253-00/effects/spark_object.h"
#include "overlays/3253-00/effects/sphere_object.h"
#include "overlays/3253-00/effects/thunder_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/battle_spark_grid.h"
#include "overlays/3454-00/battle_thunder_grid.h"

/**
 * @brief Let the beam shrink away: a beam that still works skips to its end. Count the ticks since then.
 */
void BattleThunderFlareEffect::fade_out_thunder_flare()
{
    if (fade_timer == 0.0f)
    {
        u8 state = this->state;

        if (state < 2)
        {
            this->state = 2;
            second_step = 1;
        }
        else if (state < 4)
        {
            second_step = 1;
        }
    }

    fade_timer += g_frame_ticks;
}

class Battle37E5E0Object3;
class BattleActor;

struct Battle270810Object6;
struct Battle272A10Object;
struct Battle37E2E0Object2;
class Battle37E5E0Object2;
struct Battle3AAC80Object2;

struct Battle37DC70Object2
{
    u8 unk00[0x78];
    s32 unk78[1];
};

struct Battle37DC70Object3
{
    BattleActor* unk00;
};

struct Battle37DC70Object6
{
    u8 unk00[0x30];
};

s32 find_attack_targets(Battle272A10Object* value, void* value2, void* value3, void* value4, s32 value5, s32 value6, s32 value7, void* value8, void* value9,
                        void* value10, u8 value11, u8 value12);

float battle_apply_attack_hit(void* object0, void* object1, void* object2, s32 value3, s32 value4, void* object5, s32 value6, s32 value7, s32 value8);

/**
 * @brief Hit every living actor inside the ball of lightning whose hit timer is over.
 * @param self Effect to work on.
 * @param power Power of the hit, 256 is normal.
 */
void hit_actors_with_thunder_flare(BattleThunderFlareEffect* self, s32 power)
{
    Battle37DC70Object6 hits;
    FieldVec4A center;
    FieldVec4A size;
    FieldVec4A direction;
    FieldVec4A hit_position;

    if (g_battle->status->phase <= 5)
    {
        BattleActor* target_actor = (BattleActor*)self->target;
        Battle37DC70Object2* attacked_actor = (Battle37DC70Object2*)target_actor->owner;

        if (attacked_actor != 0)
        {
            u8 side = target_actor->is_enemy;
            s32 hit_count = find_attack_targets((Battle272A10Object*)attacked_actor, 0, &self->shape, &hits, 4, (side + 1) & 0xFF, 0, 0, 0, 0, 0, 1);
            center = self->position;
            size = self->model_scale;
            center.y -= 300.0f * size.x;
            vu0_load_vf2(&center);
            Battle37DC70Object3* hit = (Battle37DC70Object3*)&hits;
            s32 index = 0;

            while (index < hit_count)
            {
                BattleActor* actor = hit->unk00;
                bool can_hit = 0;
                s32 actor_index = 0;

                while (actor_index < 0xB)
                {
                    if (attacked_actor->unk78[actor_index] == (s32)actor)
                    {
                        if (self->hit_timers[actor_index] <= 0.0f)
                        {
                            can_hit = 1;
                            self->hit_timers[actor_index] = self->hit_interval;
                        }

                        break;
                    }

                    actor_index++;
                }

                if (can_hit)
                {
                    vu0_load_vf1(((u8*)&actor->position));
                    vu0_store_difference_vf1_vf2(&direction);
                    lib_normalize_vector3((float*)&direction);
                    direction.w = 0.0f;
                    vu0_load_vf3(&direction);
                    vu0_store_moved_back_vf1_vf3(&hit_position);
                    hit_position.y += 0.0001f;

                    if (self->attacker == 0)
                    {
                        debug_report_error(1024, g_thunder_flare_object_cpp_name, 0x18A97, 0, 0, 0, 0);
                    }

                    if (self->attack_kind == -1)
                    {
                        debug_report_error(1025, g_thunder_flare_object_cpp_name, 0x18A98, 0, 0, 0, 0);
                    }

                    if (self->attack_index == -1)
                    {
                        debug_report_error(1026, g_thunder_flare_object_cpp_name, 0x18A98, 0, 0, 0, 0);
                    }

                    battle_apply_attack_hit(self->attacker, actor, &hit_position, self->attack_kind, self->attack_index, &center, power, 0, 0);
                }

                hit++;
                index++;
            }
        }
    }
}

/**
 * @brief Set the first three components of a vector.
 * @param vector Vector to fill.
 * @param x X.
 * @param y Y.
 * @param z Z.
 */
static inline void place(FieldVec4A* vector, float x, float y, float z)
{
    vector->x = x;
    vector->y = y;
    vector->z = z;
}

/**
 * @brief Send out two crossing shock waves from the ball of lightning.
 * @param is_last Zero for the waves while the ball works, nonzero for the last ones.
 */
void BattleThunderFlareEffect::create_thunder_flare_shock_waves(u8 is_last)
{
    float inner_edge;
    float outer_edge;
    s32 index;
    FieldVec4A position;
    FieldVec4A size;
    FieldVec4A wave_size;
    FieldVec4A wave_growth;
    FieldVec4A direction;

    if (g_battle->status->phase <= 5)
    {
        position = this->position;
        size = model_scale;
        clear_vector((LibVector4*)&wave_size);
        clear_vector((LibVector4*)&wave_growth);
        position.y -= 300.0f * size.x;

        if (is_last == 0)
        {
            wave_size.x = 2000.0f;
            wave_size.y = 2000.0f;
            wave_growth.x = -1500.0f;
            wave_growth.y = -1500.0f;
            inner_edge = -500.0f;
            outer_edge = -350.0f;
        }
        else
        {
            wave_size.x = 1250.0f;
            wave_size.y = 1250.0f;
            wave_growth.x = 1000.0f;
            wave_growth.y = 1000.0f;
            inner_edge = -300.0f;
            outer_edge = -200.0f;
        }

        direction.z = battle_random_fraction();
        direction.y = -0.5f;
        direction.x = battle_random_fraction();
        index = 0;

        while (index < 2)
        {
            BattleShockWaveModel* wave = new (903, g_thunder_flare_object_cpp_name) BattleShockWaveModel;

            if (wave != 0)
            {
                wave->blend_mode = 1;

                if (is_last == 0)
                {
                    wave->segment_count = 32;
                    set_ring_shape((Battle3AE210Object*)wave, 0x80FFE5A0, 0, 400.0f, 50.0f, 10.0f);
                }
                else
                {
                    set_shared_texture((BattleBufferedModel*)wave, 0x12, 3);
                    set_ring_shape((Battle3AE210Object*)wave, 0x60808080, 0x60808080, 400.0f, 50.0f, 10.0f);
                }

                wave->set_translation_vector((LibVector4*)&position);
                BattleWaveMotion* area = &wave->outer;
                area->set(wave_size, wave_growth, inner_edge, outer_edge);
                BattleWaveMotion* area2 = &wave->inner;
                area2->set(wave_size, wave_growth, inner_edge, outer_edge);

                if (index > 0)
                {
                    float x = direction.x;
                    direction.x = -direction.z;
                    direction.z = x;
                }

                wave->facing = direction;
                bool was_added = 0;

                if (wave->owner_slot08())
                {
                    s32 slot = g_battle->app->effects->add(wave, 0, 2);

                    if (slot >= 0)
                    {
                        was_added = 1;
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
                battle_show_debug_text(new (941, g_thunder_flare_object_cpp_name) BattleDebugText, g_thunder_flare_shock_wave_text);
            }

            index++;
        }
    }
}

struct Battle37E2E0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x400];
    BattleSparkEmitter* unk480;
    u8 unk484[0x11];
    s8 unk495;
};

/**
 * @brief Make the particles that fly around the ball of lightning.
 * @param self Effect to work on.
 */
void create_thunder_flare_sparks(Battle37E2E0Object2* self)
{
    BattleSparkSettings settings;
    BattleSparkEmitter* emitter = new (803, g_thunder_flare_object_cpp_name) BattleSparkEmitter;

    if (emitter != 0)
    {
        emitter->set_default_settings(&settings);
        settings.position = self->unk60;
        settings.position.y -= 300.0f;
        settings.emission_flags = 1;
        settings.emission_rate = 8.0f;
        settings.primitive = 3;
        settings.start_radius = 300.0f;
        settings.image_file = g_battle->app->effect_textures->get_texture();
        settings.velocity.x = 200.0f;
        settings.velocity.y = 200.0f;
        settings.velocity.z = 200.0f;
        settings.image_index = 4;
        settings.velocity_spread = 1.5f;
        settings.max_distance = 200.0f;
        settings.spin_speed.x = -1.5707964f;
        settings.spin_speed.y = 3.7699115f;
        settings.spin_acceleration.x = -0.47123894f;
        settings.spin_acceleration.y = 0.94247788f;
        settings.spin_spread.x = -1.5707964f;
        settings.spin_spread.y = -3.7699115f;
        settings.spin_spread.w = 1.0f;
        settings.width = 4.5f;
        settings.height = 4.5f;
        settings.trail_kind = 3;
        settings.trail_step = 0.5f;
        settings.spark_count = 24;
        settings.trail_length = 10;

        if (emitter->create_model(&settings) != 0)
        {
            self->unk480 = emitter;
        }
        else
        {
            delete emitter;

            emitter = 0;
            FlushCache(0);
        }
    }

    if (emitter == 0)
    {
        battle_show_debug_text(new (843, g_thunder_flare_object_cpp_name) BattleDebugText, g_thunder_flare_girth_particle_text);
    }

    self->unk495 = 0;
}

/**
 * @brief Make the lightning that strikes out of the ball.
 * @param height Not used.
 */
void BattleThunderFlareEffect::create_thunder_flare_bolts(float height)
{
    BattleThunderSettings settings;
    BattleThunderEmitter* bolts = new (754, g_thunder_flare_object_cpp_name) BattleThunderEmitter;

    if (bolts != 0)
    {
        bolts->set_default_settings(&settings);
        settings.position = position;
        settings.position.y -= 300.0f;
        settings.emission_flags = 1;
        settings.emission_rate = 50.0f;
        settings.start_radius = 300.0f;
        settings.image_file = thunder_texture;
        settings.image_index = 1;
        settings.length = 300.0f;
        settings.growth_speed = 2000.0f;
        settings.alpha_speed = -100.0f;
        settings.alpha_acceleration = -200.0f;
        settings.color.x = 128.0f;
        settings.color.y = 92.0f;
        settings.color.z = 255.0f;
        settings.color.w = 128.0f;
        settings.width = 15.0f;
        settings.width_spread = 5.0f;
        settings.smallest_offset = 5.0f;
        settings.largest_offset = 20.0f;
        settings.jitter_interval = 5.0f;
        settings.segment_count = 6;
        settings.cell_count = 300;

        if (bolts->create_model(&settings) != 0)
        {
            this->bolts = bolts;
        }
        else
        {
            delete bolts;

            bolts = 0;
            FlushCache(0);
        }
    }

    if (bolts == 0)
    {
        battle_show_debug_text(new (785, g_thunder_flare_object_cpp_name) BattleDebugText, g_thunder_flare_outside_thunder_text);
    }
}

struct Battle37E5E0Object12
{
    u8 unk00[0x40];
    FieldVec4A unk40;
    u8 unk50[0x10];
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x224];
    u8 unk2a4;
    u8 unk2a5[0x63];
    s32 unk308[11];
    BattleActor* unk334;
    u8 unk338[0x30];
    float unk368;
    u8 unk36c;
    u8 unk36d;
    u8 unk36e;
    u8 unk36f[0x22];
    s8 unk39d;
    u8 unk39e[0xBE];
    FieldVec4A unk460;
    Battle37E5E0Object2* unk470;
    Battle37E5E0Object3* unk474;
    BattleThunderEmitter* unk478;
    BattleThunderEmitter* unk47c;
    BattleSparkEmitter* unk480;
    s32 unk484;
    u8 unk488[0xC];
    u8 unk494;
    u8 unk495;
    u8 unk496;
};

class Battle37E5E0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(void* value0);

    u8 unk04[0x81C];
    u8 unk820[1];
};

class Battle37E5E0Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual float func_slot20(void* value0);

    u8 unk04[0x228];
    float unk22c;
    u8 unk230[0x38];
    float unk268;
    u8 unk26c[0x10];
    float unk27c;
    float unk280;
    u8 unk284[0x7];
    u8 unk28b;
};

class Battle37E5E0Object11
{
public:
    u8 unk00[0x18];

    virtual void func_slot08();

    virtual void func_slot0C();
};

/**
 * @brief Set all components of a vector to one value.
 * @param vector Vector to fill.
 * @param value Value.
 */
static inline void set_all(FieldVec4A* vector, float value)
{
    vector->x = value;
    vector->y = value;
    vector->z = value;
    vector->w = value;
}

/**
 * @brief Set the range of a light and work out the factor for its falloff again.
 * @param light Light to change.
 * @param radius Range.
 */
static inline void set_radius(Battle37E5E0Object3* light, float radius)
{
    light->unk268 = radius;

    switch (light->unk28b)
    {
    case 0:
    case 1:
        light->unk280 = light->unk268 / light->unk27c;
        break;
    case 2:
        float value268 = light->unk268;
        float value27c = light->unk27c;
        light->unk280 = value268 * value268 / (value27c * value27c);
        break;
    }
}

/**
 * @brief Let a value fall by four percent for every tick.
 * @param value Value at the start.
 * @param steps Whole ticks that have passed.
 * @param fraction Rest of a tick.
 * @return Value after that time.
 */
static inline float decay(float value, s32 steps, float fraction)
{
    for (s32 i = 0; i < steps; i++)
    {
        value *= 0.96f;
    }

    if (!(fraction <= 0.0f))
    {
        value -= 0.04f * value * fraction;
    }

    return value;
}

/**
 * @brief Update the ball of lightning. It grows, flashes and hits three times, shrinks, bursts in a last flash and fades out.
 */
void BattleThunderFlareEffect::update()
{
    Battle37E5E0Object12* self = (Battle37E5E0Object12*)this;

    if (has_missing_bits(g_battle->status->pause_flags, self->unk2a4) || g_battle->status->phase >= 9)
    {
        return;
    }

    ((BattleEffect*)self)->BattleEffect::update();
    ((BattleEffectOwner*)(&pool))->update_effect_shape_lines();
    float time = self->unk368;

    switch (self->unk36c)
    {
    case 0:
    {
        FieldVec4A size;
        FieldVec4A position;
        size = self->unk70;
        float scale = size.x;
        scale += 0.033333335f * g_frame_ticks;
        scale = ee_min(scale, 1.0f);
        set_all(&size, scale);
        self->unk70 = size;
        float shown = 0.75f * scale;
        set_all(&size, shown);
        battle_effect_body_set_color((Battle270810Object6*)self, (const FieldVec4A*)&size);
        position = self->unk334->position;
        float half = 0.5f * (float)self->unk334->height;
        position.y += 300.0f - half;
        float ground = get_ground_height(&position);
        float height = position.y;

        if (!(scale < 1.0f))
        {
            self->unk36c = 1;
            ((BattleThunderFlareEffect*)self)->create_thunder_flare_bolts(ground < height ? height - ground : 0.0f);
            time = 45.0f;
            create_thunder_flare_sparks((Battle37E2E0Object2*)self);
        }

        height = ee_min(height, ground);
        position.y = height;
        self->unk60 = position;
        position.y -= 300.0f * scale;

        if (self->unk470 != 0)
        {
            self->unk470->func_slot20(&position);
            set_faint_light_radius((u8*)self->unk470, 430.0f * scale);
            u8 alpha = (u32)(80.0f * scale);
            set_faint_light_color((u8*)self->unk470, alpha << 24, 0x81);
        }

        if (self->unk474 != 0)
        {
            self->unk474->func_slot20(&position);
            self->unk474->unk22c = scale;
        }

        break;
    }
    case 1:
    {
        FieldVec4A flicker;
        FieldVec4A size;

        if (self->unk478 != 0 && self->unk36d <= 2)
        {
            ((BattleThunderModel*)self->unk478->model)->update_emission();
        }

        float flash = 0.95f + 0.099999964f * battle_random_fraction();
        set_all(&flicker, flash);
        self->unk70 = flicker;
        size = self->unk40;

        if (!(size.x <= 0.75f))
        {
            float scale = size.x - 0.033333335f;
            scale = ee_max(scale, 0.75f);
            set_all(&size, scale);
            battle_effect_body_set_color((Battle270810Object6*)self, (const FieldVec4A*)&size);

            if (self->unk470 != 0)
            {
                float fade = (float)(u32)get_faint_light_color((u8*)self->unk470, 0x81);
                fade -= 3.5555556f;
                fade = ee_max(fade, 80.0f);
                u8 alpha = (u32)fade;
                set_faint_light_color((u8*)self->unk470, alpha << 24, 0x81);
            }

            if (self->unk474 != 0)
            {
                float bright = self->unk474->unk22c;
                bright -= 0.044444446f;
                bright = ee_max(bright, 1.0f);
                self->unk474->unk22c = bright;
                set_radius(self->unk474, 400.0f * bright);
            }
        }

        if (self->unk495 != 0)
        {
            self->unk495 = 0;

            if (self->unk480 != 0)
            {
                ((BattleSparkModel*)self->unk480->model)->update_emission();
            }
        }

        if (!(time < 45.0f))
        {
            if (self->unk36d <= 2)
            {
                if (self->unk36e == 0)
                {
                    if (self->unk47c == 0 || !(self->unk47c->has_live_cells() & 0xFF))
                    {
                        FieldVec4A normal;
                        FieldVec4A large;
                        FieldVec4A burst;
                        set_all(&normal, 1.0f);
                        self->unk70 = normal;
                        set_all(&large, 1.5f);
                        battle_effect_body_set_color((Battle270810Object6*)self, (const FieldVec4A*)&large);

                        if (self->unk470 != 0)
                        {
                            float fade = 160.0f;
                            fade = ee_min(fade, 255.0f);
                            u8 alpha = (u32)fade;
                            set_faint_light_color((u8*)self->unk470, alpha << 24, 0x81);
                        }

                        if (self->unk474 != 0)
                        {
                            self->unk474->unk22c = 2.0f;
                            set_radius(self->unk474, 800.0f);
                        }

                        if (self->unk47c != 0 && g_battle->status->phase <= 5)
                        {
                            ((BattleThunderModel*)self->unk47c->model)->update_emission();
                        }

                        ((BattleThunderFlareEffect*)self)->create_thunder_flare_shock_waves(0);
                        self->unk495 = 1;
                        set_all(&burst, 1.2f);
                        self->unk70 = burst;
                        self->unk36e = 1;
                    }
                }
                else
                {
                    for (s32 i = 0; i < 11; i++)
                    {
                        self->unk308[i] = 0;
                    }

                    hit_actors_with_thunder_flare((BattleThunderFlareEffect*)self, 0x100);
                    self->unk36e = 0;
                    time = 0.0f;
                    self->unk36d++;
                }
            }
            else
            {
                FieldVec4A normal;
                self->unk36c = 2;
                self->unk36d = 0;
                set_all(&normal, 1.0f);
                self->unk70 = normal;
            }
        }
        else
        {
            hit_actors_with_thunder_flare((BattleThunderFlareEffect*)self, 0x1A);
        }

        break;
    }
    case 2:
        self->unk36c = 3;

        if (self->unk480 != 0)
        {
            FieldVec4A near_offset;
            FieldVec4A far_offset;
            BattleSparkModel* trail = (BattleSparkModel*)self->unk480->model;
            trail->velocity_spread = 1.2f;
            near_offset.x = -500.0f;
            near_offset.y = -500.0f;
            near_offset.z = -500.0f;
            far_offset.x = -300.0f;
            far_offset.y = -300.0f;
            far_offset.z = -300.0f;
            trail->set_motion(&near_offset, &far_offset, 1);
            BattleSparkGrid* spark_grid = (BattleSparkGrid*)trail->reference;
            spark_grid->alpha_speed = -200.0f;
            spark_grid->half_alpha_acceleration = -150.0f;
            spark_grid->max_distance = -1.0f;
        }
    case 3:
    {
        FieldVec4A size;
        FieldVec4A position;
        bool last = self->unk36d != 0;
        float rate;

        if (!last)
        {
            rate = 0.05f;
        }
        else
        {
            rate = 0.035714287f;
        }

        size = self->unk70;
        float scale = size.x;
        scale -= g_frame_ticks * rate;
        scale += 0.1f - 0.2f * battle_random_fraction();

        if (!last)
        {
            scale = ee_max(scale, 0.15f);
        }
        else
        {
            scale = ee_max(scale, 0.0f);
        }

        set_all(&size, scale);
        self->unk70 = size;

        if (last)
        {
            battle_effect_body_set_color((Battle270810Object6*)self, (const FieldVec4A*)&size);
        }

        position = self->unk60;
        position.y -= 300.0f * scale;

        if (self->unk470 != 0)
        {
            self->unk470->func_slot20(&position);
            set_faint_light_radius((u8*)self->unk470, 430.0f * scale);

            if (last)
            {
                u8 alpha = (u32)scale;
                set_faint_light_color((u8*)self->unk470, alpha << 24, 0x81);
            }
        }

        if (self->unk474 != 0)
        {
            self->unk474->func_slot20(&position);
            self->unk474->unk22c = scale;
        }

        if (self->unk480 != 0 && !(self->unk480->has_live_cells() & 0xFF))
        {
            delete self->unk480;
            self->unk480 = 0;
            FlushCache(0);
        }

        if ((!last && scale <= 0.2f) || (last && scale <= 0.0f))
        {
            if (self->unk478 != 0)
            {
                delete self->unk478;
                self->unk478 = 0;
            }

            if (self->unk47c != 0)
            {
                delete self->unk47c;
                self->unk47c = 0;
            }

            FlushCache(0);

            if (!last)
            {
                self->unk36c = 4;
            }
            else
            {
                FieldVec4A none;
                self->unk36c = 5;
                clear_vector((LibVector4*)&none);
                battle_effect_body_set_color((Battle270810Object6*)self, (const FieldVec4A*)&none);
            }

            time = 0.0f;
            self->unk460 = self->unk60;
        }

        break;
    }
    case 4:
        if (!(time < 6.0f))
        {
            FieldVec4A size;
            size = self->unk70;
            float scale = size.x;

            if (scale < 1.7f || self->unk494 == 0)
            {
                FieldVec4A position;
                scale += 0.068f * g_frame_ticks;
                scale = ee_min(scale, 1.7f);
                set_all(&size, scale);
                self->unk70 = size;
                position = self->unk460;
                position.y += 300.0f * scale;
                self->unk60 = position;

                if (self->unk494 == 0 && !(scale < 1.0f))
                {
                    if (self->unk36e == 0)
                    {
                        ((BattleThunderFlareEffect*)self)->create_thunder_flare_shock_waves(1);
                        self->unk36e = 1;
                    }
                    else
                    {
                        for (s32 i = 0; i < 11; i++)
                        {
                            self->unk308[i] = 0;
                        }

                        hit_actors_with_thunder_flare((BattleThunderFlareEffect*)self, 0x180);
                        self->unk494 = 1;
                    }
                }

                if (self->unk474 != 0 && self->unk474->unk22c < 2.0f)
                {
                    float bright = 2.0f * (0.2f * (time - 6.0f));
                    bright = ee_min(bright, 2.0f);
                    self->unk474->unk22c = bright;
                    set_radius(self->unk474, 600.0f * bright);
                }
            }
            else
            {
                FieldVec4A shrunk;
                shrunk = self->unk40;
                s32 steps = g_frame_ticks;
                float fraction = g_frame_ticks - (float)steps;
                float width = decay(shrunk.x, steps, fraction);
                set_all(&shrunk, width);
                battle_effect_body_set_color((Battle270810Object6*)self, (const FieldVec4A*)&shrunk);

                if (width < 0.05f)
                {
                    self->unk36c = 5;
                    time = 0.0f;
                }

                if (self->unk474 != 0)
                {
                    float bright = decay(self->unk474->unk22c, steps, fraction);
                    self->unk474->unk22c = bright;
                    set_radius(self->unk474, 600.0f * bright);
                }

                if (self->unk470 != 0)
                {
                    float fade = decay((float)(u32)get_faint_light_color((u8*)self->unk470, 0x81), steps, fraction);
                    u8 alpha = (u32)fade;
                    set_faint_light_color((u8*)self->unk470, alpha << 24, 0x81);
                }
            }

            if (self->unk47c == 0 && g_battle->status->phase <= 5)
            {
                BattleThunderSettings data;
                BattleThunderEmitter* made = new (619, g_thunder_flare_object_cpp_name) BattleThunderEmitter;

                BattleThunderEmitter* target = made;

                if (target != 0)
                {
                    target->set_default_settings(&data);
                    data.position = self->unk60;
                    data.emission_flags = 1;
                    data.emission_rate = 30.0f;
                    data.start_radius = 50.0f;
                    data.image_file = self->unk484;
                    data.image_index = 1;
                    data.length = 600.0f;
                    data.growth_speed = 800.0f;
                    data.alpha_speed = -30.0f;
                    data.alpha_acceleration = -350.0f;
                    data.color.x = 128.0f;
                    data.color.y = 92.0f;
                    data.color.z = 255.0f;
                    data.color.w = 128.0f;
                    data.tip_alpha = 48.0f;
                    data.width = 30.0f;
                    data.width_spread = 0.0f;
                    data.smallest_offset = 10.0f;
                    data.largest_offset = 30.0f;
                    data.jitter_interval = 10.0f;
                    data.jitter_interval_spread = 4.0f;
                    data.segment_count = 10;
                    data.cell_count = 300;

                    if (target->create_model(&data) != 0)
                    {
                        self->unk47c = target;
                        ((BattleThunderModel*)target->model)->update_emission();
                    }
                    else
                    {
                        delete target;

                        target = 0;
                        FlushCache(0);
                    }
                }

                if (self->unk496 != 0)
                {
                    if (target == 0)
                    {
                        battle_show_debug_text(new (654, g_thunder_flare_object_cpp_name) BattleDebugText, g_thunder_flare_explode_thunder_text);
                    }

                    self->unk496 = 0;
                }
            }
        }
        else
        {
            FieldVec4A size;
            FieldVec4A position;
            size = self->unk70;
            position = self->unk460;
            position.y += 300.0f * size.x;
            self->unk60 = position;
        }

        break;
    case 5:
        if (!(time < 30.0f))
        {
            self->unk39d = 1;

            if (self->unk470 != 0)
            {
                ((Battle37E5E0Object11*)self->unk470->unk820)->func_slot0C();
                self->unk470 = 0;
            }

            delete self->unk478;
            self->unk478 = 0;

            delete self->unk47c;
            self->unk47c = 0;

            delete self->unk480;
            self->unk480 = 0;

            if (self->unk474 != 0)
            {
                self->unk474->func_slot10();
                self->unk474 = 0;
            }

            FlushCache(0);
        }

        break;
    }

    time += g_frame_ticks;
    self->unk368 = time;
}

struct Battle37F930Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    FieldVec4A unk70;
    u8 unk80[0x2D0];
    float unk350;
    u8 unk354[0x3A];
    s8 unk39a;
    u8 unk39b[0xD1];
    BattleDiscModel* unk470;
    LibLight* unk474;
};

/**
 * @brief Load the ball of lightning and make its glow and its light.
 * @param self Effect to work on.
 * @param model_data Model file.
 * @param animation_data Animation file.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero if the effect frees the hit shape.
 * @return One if the effect was loaded, zero otherwise.
 */
s32 load_thunder_flare(Battle37F930Object5* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data)
{
    FieldVec4A color;
    FieldVec4A position;

    if (load_effect((Battle3B31B0Object2*)self, model_data, animation_data, shape_data, owns_shape_data) == 0)
    {
        return 0;
    }

    clear_vector((LibVector4*)&color);
    self->unk70 = color;
    ((BattleModelObject*)self)->set_model_render_mode(2);
    battle_effect_body_set_color((Battle270810Object6*)self, &color);
    BattleDiscModel* glow = (BattleDiscModel*)operator new(0x960, 135, g_thunder_flare_object_cpp_name);

    if (glow != 0)
    {
        glow = (BattleDiscModel*)func_003A5A30((Battle3AAC80Object2*)glow);
    }

    if (glow != 0 && glow != 0)
    {
        position = self->unk60;
        position.y -= 300.0f;
        glow->set_translation_vector((const LibVector4*)&position);
        glow->radius = 430.0f;
        glow->center_color = 0xE6FF80;
        glow->edge_color = 0;
        glow->blend_mode = 1;
        bool was_added = 0;

        if (glow->owner_slot08())
        {
            s32 slot = g_battle->app->effects->add(glow, 0, 2);

            if (slot >= 0)
            {
                was_added = 1;
                glow->pool = 2;
                glow->slot = slot;
                self->unk470 = glow;
            }
        }

        if (!was_added)
        {
            glow->destroy();
            glow = 0;
            FlushCache(0);
        }
    }

    if (glow == 0)
    {
        battle_show_debug_text(new (161, g_thunder_flare_object_cpp_name) BattleDebugText, g_thunder_flare_faint_light_text);
    }

    LibLight* light = (LibLight*)new (166, g_thunder_flare_object_cpp_name) LibLight;

    if (light != 0)
    {
        self->unk474 = light;
        light->set_translation_vector((const LibVector4*)&self->unk60);
        light->kind = 5;
        light->set_falloff(2);

        light->color.x = 0.0f;
        light->color.y = 0.75f;
        light->color.z = 1.0f;
        light->color.w = 0.0f;
        light->set_range(400.0f);

        light->mask = 3;
        light->unk289 = 1;
        light->unk288 = 1;
        light->unk28e = 1;
        light->has_cutoff = 1;
        light->set_cutoff_distance(1000.0f);

        g_light_list->append_node(light, -1);
    }

    if (light == 0)
    {
        battle_show_debug_text(new (184, g_thunder_flare_object_cpp_name) BattleDebugText, g_thunder_flare_light_text);
    }

    self->unk39a = 2;
    self->unk350 = 14.0f;
    return 1;
}
