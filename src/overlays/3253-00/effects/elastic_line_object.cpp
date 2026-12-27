#include "overlays/3253-00/effects/elastic_line_object.h"
#include "overlays/3253-00/characters/stack_guard.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_elastic_line_grid.h"
#include "overlays/3253-00/interface/battle_interface_input.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/lib/scene.h"

/**
 * @brief Fill in the default settings of an elastic line emitter.
 * @param settings BattleElasticLineSettings to fill.
 */
void BattleElasticLineEmitter::set_default_settings(void* settings)
{
    BattleElasticLineSettings* line = (BattleElasticLineSettings*)settings;
    clear_vector((LibVector4*)&line->position);
    line->emission_flags = 0;
    line->emission_rate = 1.0f;
    line->offscreen_emission_rate = 0;
    line->blend_mode = 2;
    line->start_radius = 0;
    line->image_file = 0;
    line->image_index = 0;
    line->start_speed = 100.0f;
    line->end_speed = 100.0f;
    line->speed_spread = 0;
    line->end_mode = 0;
    line->end_limit = 0;
    line->line_flags = 0x12;
    line->start_width = 1.0f;
    line->end_width = 1.0f;
    line->width_spread = 0;
    clear_vector((LibVector4*)&line->start_color);
    clear_vector((LibVector4*)&line->end_color);
    line->alpha_speed = 0;
    line->alpha_acceleration = 0;
    line->line_count = 100;
    line->points_per_line = 1;
}

/**
 * @brief Turn a change per second into the change per frame.
 * @param value Change per second.
 * @return Change per frame.
 */
static inline float to_rate(const float& value)
{
    return (1.0f / 60.0f) * value;
}

/**
 * @brief Create the elastic line model and its grid from the settings and add the model to the effect manager. Lines with an image use the animated grid.
 * @param settings BattleElasticLineSettings of the lines.
 * @return One, or zero when something could not be made.
 */
s32 BattleElasticLineEmitter::create_model(const void* settings)
{
    const BattleElasticLineSettings* line = (const BattleElasticLineSettings*)settings;
    BattleElasticLineModel* new_model = new (308, g_elastic_line_object_cpp_name) BattleElasticLineModel;

    if (new_model != 0)
    {
        if (line->image_file != 0)
        {
            has_animated_grid = 1;
            BattleElasticLineAlternateGrid* new_grid = new (313, g_elastic_line_object_cpp_name) BattleElasticLineAlternateGrid;

            if (new_grid != 0)
            {
                grid = new_grid;
            }
            else
            {
                delete new_model;
                FlushCache(0);
                return 0;
            }
        }
        else
        {
            BattleElasticLineGrid* new_grid = new (325, g_elastic_line_object_cpp_name) BattleElasticLineGrid;

            if (new_grid != 0)
            {
                grid = new_grid;
            }
            else
            {
                delete new_model;
                FlushCache(0);
                return 0;
            }
        }
    }
    else
    {
        return 0;
    }

    BattleElasticLineGrid* lines = (BattleElasticLineGrid*)grid;
    lines->set_range(line->end_mode, line->end_limit);
    lines->line_flags = line->line_flags;
    lines->start_color = line->start_color;
    lines->end_color = line->end_color;
    lines->set_alpha_motion(line->alpha_speed, line->alpha_acceleration);
    lines->resize(line->line_count, line->points_per_line);
    s32 slot = -1;

    if (lines->has_cells())
    {
        new_model->set_translation_vector((const LibVector4*)&line->position);
        new_model->emission_flags = line->emission_flags;
        new_model->set_emission_rate(line->emission_rate, line->offscreen_emission_rate);
        new_model->blend_mode = line->blend_mode;
        new_model->start_radius = line->start_radius;
        new_model->set_image_source(line->image_file, line->image_index);
        float start_speed = to_rate(line->start_speed);
        float end_speed = to_rate(line->end_speed);
        new_model->set_speed(start_speed, end_speed);
        new_model->speed_spread = line->speed_spread;
        new_model->set_width(line->start_width, line->end_width);
        new_model->width_spread = line->width_spread;
        slot = g_battle->app->effects->add(new_model, 0, 3);
    }

    if (slot >= 0)
    {
        lib_image_model_hold(new_model, (LibGrid*)lines);
        new_model->pool = 3;
        new_model->slot = slot;
        new_model->set_up_drawing();
        model = new_model;
    }
    else
    {
        delete new_model;
        delete lines;
        grid = 0;
        FlushCache(0);
        return 0;
    }

    return 1;
}

/** @brief Destroy an elastic line emitter and release its model and its grid. */
BattleElasticLineEmitter::~BattleElasticLineEmitter()
{
    if (model != 0)
    {
        lib_image_model_release(model);
        ((BattleElasticLineModel*)model)->release();
    }

    if (has_animated_grid != 0)
    {
        delete (BattleElasticLineAlternateGrid*)grid;
        grid = 0;
    }
    else
    {
        delete (BattleElasticLineGrid*)grid;
        grid = 0;
    }

    FlushCache(0);
}

/**
 * @brief Emit the elastic lines that are due in this frame. They start around the center, either in random directions or evenly on a circle, and fly outward or
 * inward.
 */
void BattleElasticLineModel::emit_lines()
{
    float emission_rate = this->emission_rate;
    s32 line_flags = ((BattleElasticLineGrid*)reference)->line_flags;
    float angle_step;
    float angle;

    if (emission_flags & 2 && is_off_screen(g_battle, (const FieldVec4A*)&translation) == 1)
    {
        emission_rate = offscreen_emission_rate;
    }

    if (!(emission_flags & 1))
    {
        emission_rate *= g_frame_ticks;
    }

    if (line_flags & BATTLE_LINE_ON_CIRCLE)
    {
        angle = 0.0f;
        angle_step = 6.2831855f / emission_rate;
    }

    float emission_count = this->emission_count;
    float next_emission_count = emission_count + emission_rate;
    this->emission_count = next_emission_count;
    s32 line_count = (s32)next_emission_count - (s32)emission_count;
    BattleElasticLineCell* line = 0;
    LibSpriteMotion* sprite_motion = 0;
    float start_radius = this->start_radius;
    s32 has_speed_spread = speed_spread > 0.0f;
    s32 has_width_spread = width_spread > 0.0f;

    for (s32 i = 0; i < line_count; i++)
    {
        FieldVec4A direction;
        FieldVec4A sine_and_cosine;
        FieldVec4A start;
        line = 0;

        if (line_flags & BATTLE_LINE_ON_CIRCLE)
        {
            clear_vector((LibVector4*)&direction);
            direction.w = 1.0f;
            lib_compute_sine_cosine_pair_degree9(angle + angle_step * battle_random_fraction(), (LibVector4*)&sine_and_cosine);
            angle += angle_step;
            direction.x = 0.5f * sine_and_cosine.z;
            direction.y = 0.5f * sine_and_cosine.w;

            if (line_flags & BATTLE_LINE_USES_DEPTH)
            {
                direction.z = 1.0f - 2.0f * battle_random_fraction();
            }
        }
        else
        {
            clear_vector((LibVector4*)&direction);
            direction.w = 1.0f;
            direction.x = 0.5f - battle_random_fraction();
            direction.y = 0.5f - battle_random_fraction();

            if (line_flags & BATTLE_LINE_USES_DEPTH)
            {
                direction.z = 0.5f - battle_random_fraction();
            }
        }

        lib_normalize_vector3((float*)&direction);
        vu0_load_vf1(&direction);
        vu0_set_vf2(start_radius);
        vu0_mulx_xyz_vf1_vf1_vf2x();
        vu0_store_grid_frame_vector(&start);
        claim_cell((LibVector4*)&start, (LibParticleCell**)&line, &sprite_motion);

        if (line != 0)
        {
            if (image_file != 0)
            {
                clear_vector((LibVector4*)&((BattleAnimatedElasticLineCell*)line)->playback);
            }

            line->start = start;
            line->end = start;
            float first_speed = start_speed;
            float second_speed = end_speed;

            if (has_speed_spread != 0)
            {
                float rate = speed_spread;
                float range = first_speed * rate;
                first_speed += range - (range + range) * battle_random_fraction();
                range = second_speed * rate;
                second_speed += range - (range + range) * battle_random_fraction();
            }

            line->set_speed(first_speed, second_speed);
            float first_width = start_width;
            float second_width = end_width;

            if (has_width_spread != 0)
            {
                float rate = width_spread;
                float scale = 1.0f - (0.5f * rate - rate * battle_random_fraction());
                first_width *= scale;
                second_width *= scale;
            }

            line->set_width(first_width, second_width);

            if (line_flags & BATTLE_LINE_FLIES_INWARD)
            {
                vu0_load_vf1(&direction);
                vu0_subw_xyz_vf2_vf0_one_mul_xyz_vf1_vf1_vf2();
                vu0_store_grid_frame_vector(&direction);
            }

            line->set_direction(direction);
            line->age = 0;
        }
    }
}

/** @brief Emit elastic lines with the stack on the scratchpad. */
void BattleElasticLineModel::emit_lines_on_scratchpad()
{
    u32 stack;
    u64* guard = (u64*)SCRATCHPAD_STACK_GUARD_ADDRESS;
    u64 mark = SCRATCHPAD_STACK_GUARD;
    set_scratchpad_guard(guard, mark);
    stack = ee_use_scratchpad_stack();
    emit_lines();
    ee_restore_stack(stack);
    check_scratchpad_guard(guard, mark, 96, g_elastic_line_object_cpp_name, 1101);
}

/** @brief Emit new lines if the grid is ready. The scratchpad holds the stack when it is free. */
void BattleElasticLineModel::update_emission()
{
    LibGrid* grid = reference;

    if (grid != 0 && grid->has_cells())
    {
        if (g_battle->unk2c_bits.is_scratchpad_in_use == 0)
        {
            g_battle->unk2c_bits.is_scratchpad_in_use = 1;
            emit_lines_on_scratchpad();
            g_battle->unk2c_bits.is_scratchpad_in_use = 0;
            return;
        }

        emit_lines();
    }
}

/** @brief Set the primitive, the blending and the image of the lines. */
void BattleElasticLineModel::set_up_drawing()
{
    type_id = 0x5101;

    if (image_file == 0)
    {
        set_primitive(2, 0, blend_mode, 0.5f);
    }
    else
    {
        set_primitive(4, 0, blend_mode, 0.5f);
        set_image((LibResourceChunkHeader*)get_image_file(), image_index);
    }

    pauses_when_culled = 0;
    culled_grace_time = 0;
    blend_bucket = 1;
    bounds_padding = 1.0f;

    if (((BattleElasticLineGrid*)reference)->line_flags & BATTLE_LINE_FACES_CAMERA)
    {
        draw_flags |= LIB_DRAW_FACE_CAMERA_X | LIB_DRAW_FACE_CAMERA_Y | LIB_DRAW_FACE_CAMERA_Z;
    }
}
