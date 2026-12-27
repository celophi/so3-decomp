#include "overlays/3253-00/effects/spark_object.h"
#include "overlays/3253-00/characters/stack_guard.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_spark_grid.h"
#include "overlays/3454-00/battle_tail_line_grid.h"
#include "overlays/3253-00/interface/battle_interface_input.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/lib/scene.h"

/**
 * @brief Fill in the default settings of a spark emitter.
 * @param settings BattleSparkSettings to fill.
 */
void BattleSparkEmitter::set_default_settings(void* settings)
{
    BattleSparkSettings* spark = (BattleSparkSettings*)settings;
    clear_vector((LibVector4*)&spark->position);
    spark->emission_flags = 0;
    spark->emission_rate = 1.0f;
    spark->offscreen_emission_rate = 0.0f;
    spark->primitive = 0;
    spark->blend_mode = 2;
    spark->start_radius = 0.0f;
    spark->image_file = 0;
    spark->image_index = 0;
    spark->spread_axes = 7;
    clear_vector((LibVector4*)&spark->position_range);
    spark->start_delay = 0.0f;
    spark->velocity_spread = 0.0f;
    spark->end_mode = 0;
    spark->end_limit = 0.0f;
    clear_vector((LibVector4*)&spark->velocity);
    clear_vector((LibVector4*)&spark->acceleration);
    spark->alpha_speed = 0.0f;
    spark->alpha_acceleration = 0.0f;
    clear_vector((LibVector4*)&spark->spin_speed);
    clear_vector((LibVector4*)&spark->spin_acceleration);
    clear_vector((LibVector4*)&spark->spin_spread);
    spark->color.x = 128.0f;
    spark->color.y = 128.0f;
    spark->color.z = 128.0f;
    spark->color.w = 128.0f;
    spark->width = 1.0f;
    spark->height = 1.0f;
    spark->size_spread = 0.0f;
    spark->sprite_spin_speed = 0.0f;
    spark->max_distance = -1.0f;
    spark->trail_kind = 0;
    spark->trail_step = 0.0f;
    spark->point_size = 1.0f;
    spark->spark_count = 100;
    spark->trail_length = 1;
    spark->gravity = 0.0f;
    spark->has_tail_lines = 0;
    spark->trail_shrinks = 0;
    spark->trail_fades = 1;
    spark->starts_with_full_trail = 0;
    spark->animates_tiles = 0;
    spark->scales_with_camera_distance = 0;
    spark->flies_to_target = 0;
    spark->effect_pause_mask = 0;
}

/**
 * @brief Create the spark model and its grid from the settings and add the model to the effect manager. Sparks with an image use the tiled grid.
 * @param settings BattleSparkSettings of the sparks.
 * @return One, or zero when something could not be made.
 */
s32 BattleSparkEmitter::create_model(const void* settings)
{
    const BattleSparkSettings* spark = (const BattleSparkSettings*)settings;
    BattleSparkModel* new_model = new (559, g_spark_object_cpp_name) BattleSparkModel;

    if (new_model != 0)
    {
        if (spark->image_file != 0)
        {
            has_animated_grid = 1;
            BattleSparkTiledGrid* new_grid = new (564, g_spark_object_cpp_name) BattleSparkTiledGrid;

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
            BattleSparkGrid* new_grid = new (576, g_spark_object_cpp_name) BattleSparkGrid;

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

    BattleSparkGrid* sparks = (BattleSparkGrid*)grid;
    sparks->set_range(spark->end_mode, spark->end_limit);
    sparks->set_motion(spark->alpha_speed, spark->alpha_acceleration, &spark->spin_speed, &spark->spin_acceleration);
    sparks->set_spin_spread(&spark->spin_spread);
    sparks->set_gravity(spark->gravity);
    sparks->max_distance = spark->max_distance;
    sparks->set_trail(spark->trail_kind, spark->trail_step);
    sparks->point_size = spark->point_size;
    sparks->trail_shrinks = spark->trail_shrinks;
    sparks->trail_fades = spark->trail_fades;
    sparks->starts_with_full_trail = spark->starts_with_full_trail;
    sparks->animates_tiles = spark->animates_tiles;
    sparks->scales_with_camera_distance = spark->scales_with_camera_distance;
    sparks->resize(spark->spark_count, spark->trail_length);
    sparks->flies_to_target = spark->flies_to_target;
    sparks->effect_pause_mask = spark->effect_pause_mask;
    s32 slot = -1;

    if (sparks->has_cells())
    {
        new_model->set_translation_vector((const LibVector4*)&spark->position);
        new_model->emission_flags = spark->emission_flags;
        new_model->set_emission_rate(spark->emission_rate, spark->offscreen_emission_rate);
        new_model->primitive = spark->primitive;
        new_model->blend_mode = spark->blend_mode;
        new_model->start_radius = spark->start_radius;
        new_model->set_image_source(spark->image_file, spark->image_index);
        new_model->spread_axes = spark->spread_axes;
        new_model->position_range = spark->position_range;
        new_model->set_motion(&spark->velocity, &spark->acceleration, 0);
        new_model->color = spark->color;
        float frames_per_second = 60.0f;
        new_model->start_age = frames_per_second * -spark->start_delay;
        new_model->velocity_spread = spark->velocity_spread;
        new_model->has_tail_lines = spark->has_tail_lines;
        new_model->flies_to_target = spark->flies_to_target;

        if (spark->has_tail_lines != 0)
        {
            memcpy(&new_model->tail_line, &spark->tail_line, sizeof(BattleSparkTailSettings));
        }

        new_model->set_scale(spark->width, spark->height, spark->size_spread);
        new_model->sprite_spin_speed = spark->sprite_spin_speed;
        slot = g_battle->app->effects->add(new_model, 0, 3);
    }

    if (slot >= 0)
    {
        lib_image_model_hold(new_model, (LibGrid*)sparks);
        new_model->pool = 3;
        new_model->slot = slot;
        new_model->set_up_drawing();
        model = new_model;
    }
    else
    {
        delete new_model;
        delete sparks;
        grid = 0;
        FlushCache(0);
        return 0;
    }

    return 1;
}

/** @brief Destroy a spark emitter and release its model and its grid. */
BattleSparkEmitter::~BattleSparkEmitter()
{
    if (model != 0)
    {
        lib_image_model_release(model);
        ((BattleSparkModel*)model)->release();
    }

    if (has_animated_grid != 0)
    {
        delete (BattleSparkTiledGrid*)grid;
        grid = 0;
    }
    else
    {
        delete (BattleSparkGrid*)grid;
        grid = 0;
    }

    FlushCache(0);
}

#pragma push
#pragma auto_inline on
/** @brief Construct a spark emitter without a model. */
BattleSparkEmitter::BattleSparkEmitter()
{
}
#pragma pop

/**
 * @brief Set how new sparks move.
 * @param new_velocity Velocity at the start.
 * @param new_acceleration Change of the velocity.
 * @param applies_to_all Nonzero to change the sparks that are alive too.
 */
void BattleSparkModel::set_motion(const FieldVec4A* new_velocity, const FieldVec4A* new_acceleration, s32 applies_to_all)
{
    velocity = *new_velocity;
    vu0_scale_xyz(&half_acceleration, new_acceleration, 0.5f);

    if (applies_to_all != 0)
    {
        if (image_file != 0)
        {
            ((BattleSparkTiledGrid*)reference)->change_velocity(new_velocity, new_acceleration, velocity_spread);
        }
        else
        {
            ((BattleSparkGrid*)reference)->change_velocity(new_velocity, new_acceleration, velocity_spread);
        }
    }
}

/**
 * @brief Emit the sparks that are due in this frame, each with its own start, velocity, size and spin. They start in a random direction or evenly on a circle,
 * and a tail line can follow each of them.
 */
void BattleSparkModel::emit_sparks()
{
    float emission_rate;
    float start_radius;
    float start_age;
    float velocity_spread;
    float spark_width;
    float spark_height;
    float size_spread;
    float spin_speed;
    float angle;
    BattleSparkCell* spark;
    LibSpriteMotion* sprite_motion;
    FieldVec4A color;
    FieldVec4A position_range;
    FieldVec4A velocity;
    FieldVec4A acceleration;
    FieldVec4A offset;
    FieldVec4A sine_and_cosine;
    FieldVec4A ring_direction;
    FieldVec4A squares;
    FieldVec4A start;
    FieldVec4A angles;
    FieldVec4A direction;
    bool has_velocity_spread;
    bool has_size_spread;
    bool spreads_x;
    bool spreads_y;
    bool spreads_z;
    bool flies_inward;
    bool spins;
    bool flies_to_target;
    bool has_tail_line;
    s32 cell_index;
    s32 turns_to_direction;
    float angle_step;
    float offset_x;
    float offset_y;
    float offset_z;
    start_radius = this->start_radius;
    s32 axis_flags = spread_axes;

    if (image_file != 0)
    {
        turns_to_direction = ((BattleSparkTiledGrid*)reference)->spins;
    }
    else
    {
        turns_to_direction = ((BattleSparkGrid*)reference)->spins;
    }

    color = this->color;
    start_age = this->start_age;
    position_range = this->position_range;
    velocity = this->velocity;
    acceleration = half_acceleration;
    velocity_spread = this->velocity_spread;
    spark_width = width;
    spark_height = height;
    size_spread = this->size_spread;
    spin_speed = sprite_spin_speed;
    has_velocity_spread = velocity_spread != 0.0f;
    has_size_spread = size_spread != 0.0f;
    spreads_x = (axis_flags & 1) != 0;
    spreads_y = (axis_flags & 2) != 0;
    spreads_z = (axis_flags & 4) != 0;
    flies_inward = (axis_flags & 8) != 0;
    spins = spin_speed != 0.0f;
    angle = 0.0f;
    const BattleSparkTailSettings* tail_settings = &this->tail_line;
    bool emits_ring = 0;
    flies_to_target = this->flies_to_target != 0;
    has_tail_line = has_tail_lines != 0;
    spark = 0;
    sprite_motion = 0;
    s32 emission_flags = this->emission_flags;
    emission_rate = this->emission_rate;
    bool uses_exact_position = 0;

    if (emission_flags != 0x80)
    {
        if (emission_flags & 2 && is_off_screen(g_battle, (const FieldVec4A*)&translation) == 1)
        {
            emission_rate = offscreen_emission_rate;
        }

        if (!(emission_flags & 1))
        {
            emission_rate *= g_frame_ticks;
        }

        if (emission_flags & 0x40)
        {
            uses_exact_position = 1;
        }
    }
    else
    {
        emits_ring = 1;
    }

    float emission_count = this->emission_count;
    float next_emission_count = emission_count + emission_rate;
    this->emission_count = next_emission_count;
    s32 spark_count = (s32)next_emission_count - (s32)emission_count;

    if (emits_ring)
    {
        angle_step = 6.2831855f / spark_count;
    }

    s32 spark_index = 0;

    while (spark_index < spark_count)
    {
        if (!emits_ring)
        {
            if (spreads_x)
            {
                offset_x = 0.5f - battle_random_fraction();
            }
            else
            {
                offset_x = 0.0f;
            }

            offset.x = offset_x;

            if (spreads_y)
            {
                offset_y = 0.5f - battle_random_fraction();
            }
            else
            {
                offset_y = 0.0f;
            }

            offset.y = offset_y;

            if (spreads_z)
            {
                offset_z = 0.5f - battle_random_fraction();
            }
            else
            {
                offset_z = 0.0f;
            }

            offset.z = offset_z;
            vu0_load_bounds_vf1_vf2(&offset, &position_range);
            vu0_move_cell();
        }
        else
        {
            lib_compute_sine_cosine_pair_degree9(angle, (LibVector4*)&sine_and_cosine);
            angle += angle_step;
            ring_direction.x = sine_and_cosine.z;
            ring_direction.y = 0.0f;
            ring_direction.z = sine_and_cosine.w;
            vu0_load_vf1(&ring_direction);
        }

        vu0_store_squares_vf1(&squares);
        vu0_set_vf2(ee_rsqrt(1.0f, squares.z + (squares.x + squares.y)));
        vu0_mulx_xyz_vf1_vf1_vf2x();

        if (!uses_exact_position)
        {
            vu0_set_vf2(start_radius);
            spark = 0;
            vu0_mulx_xyz_vf3_vf1_vf2x();
            vu0_particle_store_spin_offset(&start);
        }
        else
        {
            start = exact_position;
        }

        cell_index = claim_cell((LibVector4*)&start, (LibParticleCell**)&spark, &sprite_motion);

        if (spark != 0)
        {
            if (turns_to_direction != 0)
            {
                vu0_store_grid_frame_vector(&direction);
                angles.x = atan2f(direction.y, direction.z);
                angles.y = atan2f(direction.z, direction.x);
                angles.z = atan2f(direction.x, direction.y);
            }
            else
            {
                clear_vector((LibVector4*)&angles);
            }

            spark->set_start_angles(angles);

            if (flies_inward)
            {
                vu0_subw_xyz_vf2_vf0_one_mul_xyz_vf1_vf1_vf2();
            }

            vu0_store_grid_frame_vector(&spark->direction);

            if (image_file != 0)
            {
                clear_vector((LibVector4*)&((BattleTiledSparkCell*)spark)->playback);
            }

            vu0_load_vf1(&velocity);

            if (has_velocity_spread)
            {
                float x = battle_random_fraction();
                float y = battle_random_fraction();
                float z = battle_random_fraction();
                vu0_set_vf3_vf4_vf5_vf2(x, y, z, velocity_spread);
                vu0_battle_step68();
            }

            spark->set_motion(acceleration);

            if (!has_size_spread)
            {
                spark->set_size(spark_width, spark_height);
            }
            else
            {
                float this_width = spark_width;
                float this_height = spark_height;
                float scale = size_spread - 2.0f * size_spread * battle_random_fraction();
                this_width += scale;
                this_height += scale;
                spark->set_size(this_width, this_height);
            }

            spark->color = color;
            spark->age = start_age;
            spark->earlier_age = 0;
            clear_vector((LibVector4*)&spark->spin);
            spark->has_trail = 0;
            spark->last_step_age = 0;
            spark->distance = 0;

            if (flies_to_target)
            {
                spark->target_position = target_position;
                spark->set_target(target);
                spark->set_arrival_gift(receiver, given_hp, given_mp);
            }

            if (spins)
            {
                spark->set_sprite_spin(6.2831855f * battle_random_fraction(), spin_speed);
            }
            else
            {
                spark->set_sprite_spin(0.0f, 0.0f);
            }

            s32 tail_line_index = -1;

            if (has_tail_line)
            {
                BattleSparkTailSource* tail_source = new (363, g_spark_object_cpp_name) BattleSparkTailSource;

                if (tail_source != 0)
                {
                    tail_source->grid = (BattleSparkTiledGrid*)reference;
                    tail_source->model = this;
                    tail_source->cell_index = cell_index;
                    tail_source->start_color = tail_settings->start_color;
                    tail_source->end_color = tail_settings->end_color;
                    tail_source->start_width = tail_settings->start_width;
                    tail_source->end_width = tail_settings->end_width;
                    tail_source->point_count = tail_settings->point_count;
                    tail_source->has_opacity = tail_settings->has_opacity != 0;
                    tail_source->scales_with_distance = tail_settings->scales_with_distance != 0;
                    tail_source->pause_mask = tail_settings->pause_mask;
                    tail_line_index = g_battle->app->tail_lines->get_model()->add_line(tail_source);
                }
            }

            spark->tail_line = tail_line_index;
        }

        spark_index++;
    }
}

/** @brief Emit sparks with the stack on the scratchpad. */
void BattleSparkModel::emit_sparks_on_scratchpad()
{
    u32 stack;
    u64* guard = (u64*)SCRATCHPAD_STACK_GUARD_ADDRESS;
    u64 mark = SCRATCHPAD_STACK_GUARD;
    set_scratchpad_guard(guard, mark);
    stack = ee_use_scratchpad_stack();
    emit_sparks();
    ee_restore_stack(stack);
    check_scratchpad_guard(guard, mark, 87, g_spark_object_cpp_name, 1102);
}

/** @brief Emit new sparks if the grid is ready. The scratchpad holds the stack when it is free. */
void BattleSparkModel::update_emission()
{
    LibGrid* grid = reference;

    if (grid != 0 && grid->has_cells())
    {
        if (g_battle->unk2c_bits.is_scratchpad_in_use == 0)
        {
            g_battle->unk2c_bits.is_scratchpad_in_use = 1;
            emit_sparks_on_scratchpad();
            g_battle->unk2c_bits.is_scratchpad_in_use = 0;
            return;
        }

        emit_sparks();
    }
}

/** @brief Set the primitive, the blending and the image of the sparks. */
void BattleSparkModel::set_up_drawing()
{
    type_id = 0x5102;
    set_primitive(primitive, 0, blend_mode, 0.5f);
    pauses_when_culled = 0;
    culled_grace_time = 0;
    blend_bucket = 1;
    bounds_padding = 50.0f;
    s32 file = image_file;

    if (file != 0)
    {
        set_image((LibResourceChunkHeader*)file, image_index);
    }
}
