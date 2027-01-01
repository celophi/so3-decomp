#include "overlays/3454-00/effects/GuardMarkEffect.h"
#include "overlays/3253-00/system/Init.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3253-00/effects/multi_wave_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3253-00/effects/change_clut_object.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_spark_settings.h"

/** Numbers of waves and sparks, and the image of a spark in the texture of the common effects. */
enum
{
    WAVE_COUNT = 3,
    WAVE_SEGMENTS = 32,
    SPARK_COUNT = 40,
    SPARK_IMAGE = 1
};

/** @brief Send three waves shortly after each other, let the light fade, and end once the sparks are gone. */
void BattleGuardMark::update()
{
    BattleStatus* status = g_battle->status;

    if (status->pause_flags != 0)
    {
        return;
    }

    if (status->phase >= BATTLE_PHASE_END_SCREEN)
    {
        step = STEP_WAIT_FOR_SPARKS;
        release_waves();
    }

    float time = this->time;

    if (light != 0)
    {
        float brightness = light->color.w;
        brightness -= 0.04f * g_frame_ticks;
        float new_brightness = brightness;
        new_brightness = ee_max(new_brightness, 0.0f);
        light->color.w = new_brightness;

        if (new_brightness <= 0.0f)
        {
            destroy_light();
        }
    }

    switch (step)
    {
    case STEP_START:
        create();
        add_wave();

        if (spark_emitter != 0)
        {
            ((BattleParticleModel*)spark_emitter->model)->update_emission();
        }

        step++;
        break;
    case STEP_SECOND_WAVE:
        if (!(time < 6.0f))
        {
            add_wave();
            step++;
        }

        break;
    case STEP_THIRD_WAVE:
        if (!(time < 12.0f))
        {
            add_wave();
            step++;
            release_waves();
        }

        break;
    case STEP_WAIT_FOR_SPARKS:
        if (spark_emitter == 0)
        {
            release();
            step++;
            return;
        }

        if (!(spark_emitter->has_live_cells() & 0xFF))
        {
            delete spark_emitter;
            spark_emitter = 0;
            FlushCache(0);
        }

        break;
    }

    time += g_frame_ticks;

    if (!(time < 100.0f))
    {
        release();
    }

    this->time = time;
}

/** @brief Start the next wave. */
void BattleGuardMark::add_wave()
{
    FieldVec4A outer_velocity;
    FieldVec4A outer_acceleration;
    FieldVec4A inner_velocity;
    FieldVec4A inner_acceleration;
    BattleMultiWaveModel* waves = this->waves;

    if (waves != 0)
    {
        s32 index = find_idle_wave(waves);

        if (index >= 0)
        {
            clear_wave(waves, index);
            BattleWaveRing* rings = waves->reset_wave_ring(index);
            outer_velocity.x = 400.0f;
            outer_velocity.y = 400.0f;
            outer_velocity.z = 400.0f;
            outer_acceleration.x = 200.0f;
            outer_acceleration.y = 200.0f;
            outer_acceleration.z = 300.0f;
            rings[0].velocity = outer_velocity;
            rings[0].acceleration = outer_acceleration;
            rings[0].alpha_speed = -150.0f;
            rings[0].alpha_acceleration = -2000.0f;
            rings[0].radius = 120.0f;
            rings[0].height = 10.0f;
            rings[0].color = 0x80E0804E;
            inner_velocity.x = 400.0f;
            inner_velocity.y = 400.0f;
            inner_velocity.z = 40.0f;
            inner_acceleration.x = 200.0f;
            inner_acceleration.y = 200.0f;
            inner_acceleration.z = 100.0f;
            rings[1].velocity = inner_velocity;
            rings[1].acceleration = inner_acceleration;
            rings[1].alpha_speed = -150.0f;
            rings[1].alpha_acceleration = -2000.0f;
            rings[1].radius = 10.0f;
            rings[1].color = 0x80E0804E;
            run_wave(waves, index);
        }
    }
}

/** @brief Create a white light at the mark. */
inline void BattleGuardMark::create_light()
{
    LibLight* light = new (217, g_guard_mark_effect_cpp_name) LibLight;

    if (light != 0)
    {
        this->light = light;
        light->set_translation_vector((const LibVector4*)&position);
        light->kind = LIB_LIGHT_KIND_POINT;
        light->set_falloff(2);
        light->color.x = 1.0f;
        light->color.y = 1.0f;
        light->color.z = 1.0f;
        light->color.w = 1.0f;
        light->set_range(250.0f);
        light->mask = 3;
        light->unk289 = 1;
        light->unk288 = 1;
        light->unk28e = 1;
        light->has_cutoff = 1;
        light->set_cutoff_distance(600.0f);
        g_light_list->append_node(light, -1);
    }
}

/**
 * @brief Create the sparks that fly off the mark.
 * @param texture Texture with the image of a spark.
 */
inline void BattleGuardMark::create_sparks(s32 texture)
{
    BattleSparkEmitter* sparks = new (173, g_guard_mark_effect_cpp_name) BattleSparkEmitter;

    if (sparks != 0)
    {
        BattleSparkSettings settings;
        sparks->set_default_settings(&settings);
        settings.position = position;
        settings.emission_rate = 30.0f;
        settings.offscreen_emission_rate = 15.0f;
        settings.start_radius = 20.0f;
        settings.primitive = LIB_PRIMITIVE_SPRITES;
        settings.emission_flags = SPARK_RATE_PER_FRAME | SPARK_RATE_OFF_SCREEN;
        settings.image_file = texture;
        settings.image_index = SPARK_IMAGE;
        settings.velocity_spread = 0.5f;
        FieldVec4A position_range;
        clear_vector((LibVector4*)&position_range);
        position_range.y = -0.5f;
        settings.velocity.x = 250.0f;
        settings.velocity.y = 250.0f;
        settings.velocity.z = 250.0f;
        settings.alpha_speed = -80.0f;
        settings.alpha_acceleration = -120.0f;
        settings.gravity = 0.7f;
        settings.color.x = 192.0f;
        settings.color.y = 128.0f;
        settings.color.z = 48.0f;
        settings.color.w = 128.0f;
        settings.trail_kind = SPARK_TRAIL_FRAMES;
        settings.trail_step = 1.0f;
        settings.trail_length = 3;
        settings.width = 0.6f;
        settings.height = 0.6f;
        settings.spark_count = SPARK_COUNT;
        settings.position_range = position_range;

        if (sparks->create_model(&settings) != 0)
        {
            spark_emitter = sparks;
        }
        else
        {
            delete sparks;
            sparks = 0;
            FlushCache(0);
        }
    }

    if (sparks == 0)
    {
        battle_show_debug_text(new (211, g_guard_mark_effect_cpp_name) BattleDebugText, g_cguard_mark_effect_spark_text);
    }
}

/**
 * @brief Create the model of the waves.
 * @return The model, or null.
 */
inline BattleMultiWaveModel* BattleGuardMark::create_waves()
{
    BattleMultiWaveModel* waves = new (139, g_guard_mark_effect_cpp_name) BattleMultiWaveModel;

    if (waves != 0)
    {
        waves->segment_count = WAVE_SEGMENTS;
        bool is_added = false;

        if (waves->allocate_waves(WAVE_COUNT) != 0)
        {
            waves->set_translation_vector((const LibVector4*)&position);
            waves->facing = direction;
            waves->blend_mode = LIB_BLEND_ALPHA;
            waves->end_mode = WAVE_ENDS_AFTER_TIME;
            waves->end_limit = 0.2f;
            waves->texture = (void*)get_effect_texture();
            BattleImageRegion* region = find_effect_image(EFFECT_IMAGE_GUARD_WAVE);
            waves->uv_start = region->uv_start;
            waves->uv_end = region->uv_end;
            waves->palette = region->palette_row;

            if (waves->owner_slot08())
            {
                s32 slot = g_battle->app->effects->add(waves, BattleEffectManager::LIST_RENDERER, 2);

                if (slot >= 0)
                {
                    is_added = true;
                    waves->pool = 2;
                    waves->slot = slot;
                    this->waves = waves;
                }
            }
        }

        if (!is_added)
        {
            waves->destroy();
            waves = 0;
            FlushCache(0);
        }
    }

    if (waves == 0)
    {
        battle_show_debug_text(new (164, g_guard_mark_effect_cpp_name) BattleDebugText, g_general_ripple_laser_multi_wave_text);
    }

    return waves;
}

/**
 * @brief Create the waves, the sparks and the light.
 * @return One, or zero when the waves could not be made.
 */
s32 BattleGuardMark::create()
{
    s32 texture = get_effect_texture();

    if (create_waves() == 0)
    {
        return 0;
    }

    create_sparks(texture);
    create_light();
    return 1;
}

/** @brief Delete the sparks and the light. */
BattleGuardMark::~BattleGuardMark()
{
    if (spark_emitter != 0)
    {
        delete spark_emitter;
        spark_emitter = 0;
        FlushCache(0);
    }

    destroy_light();
}

/**
 * @brief Place a guard mark in front of an actor, on the side where the hit came from.
 * @param target Actor that was attacked.
 * @param hit_point Where the hit landed.
 */
BattleGuardMark::BattleGuardMark(BattleActor* target, const FieldVec4A* hit_point)
{
    FieldVec4A direction;
    FieldVec4A center;
    float height = target->height;
    float radius = target->radius;
    float half_height = 0.5f * height;
    float distance = ee_max(half_height, radius);
    vu0_load_vf1(hit_point);
    FieldVec4A* target_position = &target->position;
    center = (*target_position);
    center.y -= half_height;
    vu0_subtract_from_vf1_xyz(&direction, &center);
    lib_normalize_vector3((float*)&direction);
    vu0_load_vf1_direction_and_scale(&direction, 30.0f + distance);
    vu0_store_vf2_moved_along_vf1(&position);
    vu0_store_opposite_vf1(&this->direction);
    step = STEP_START;
    time = 0.0f;
    waves = 0;
    spark_emitter = 0;
    light = 0;
}
