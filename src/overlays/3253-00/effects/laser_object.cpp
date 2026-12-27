#include "overlays/3253-00/effects/laser_object.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_laser_grid.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/lib/scene.h"

/**
 * @brief Fill in the default settings of a laser emitter.
 * @param settings BattleLaserSettings to fill.
 */
void BattleLaserEmitter::set_default_settings(void* settings)
{
    BattleLaserSettings* laser = (BattleLaserSettings*)settings;
    clear_vector((LibVector4*)&laser->position);
    laser->emission_flags = 0;
    laser->emission_rate = 1.0f;
    laser->offscreen_emission_rate = 0;
    laser->blend_mode = 2;
    laser->start_radius = 0;
    laser->image_file = 0;
    laser->image_index = 0;
    laser->end_mode = 0;
    laser->end_limit = 0;
    clear_vector((LibVector4*)&laser->direction);
    laser->spread = 0;
    laser->speed = 0;
    laser->acceleration = 0;
    laser->alpha_speed = 0;
    laser->alpha_acceleration = 0;
    laser->color.x = 128.0f;
    laser->color.y = 128.0f;
    laser->color.z = 128.0f;
    laser->color.w = 128.0f;
    laser->max_distance = -1.0f;
    laser->step_unit = 0;
    laser->step_time = 0;
    laser->width = 1.0f;
    laser->turn_time = 0;
    laser->turn_speed = 0.08726646f;
    laser->trail_count = 100;
    laser->points_per_trail = 1;
}

/**
 * @brief Create the laser model and its particle grid from the settings and add the model to the effect manager.
 * @param settings BattleLaserSettings of the lasers.
 * @return One, or zero when something could not be made.
 */
s32 BattleLaserEmitter::create_model(const void* settings)
{
    const BattleLaserSettings* laser = (const BattleLaserSettings*)settings;
    BattleLaserModel* new_model = new (588, g_laser_object_cpp_name) BattleLaserModel;

    if (new_model != 0)
    {
        has_animated_grid = 1;
        BattleLaserGrid* new_grid = new (591, g_laser_object_cpp_name) BattleLaserGrid;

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
        return 0;
    }

    BattleLaserGrid* trails = (BattleLaserGrid*)grid;
    trails->set_range(laser->end_mode, laser->end_limit);
    trails->set_alpha_motion(laser->alpha_speed, laser->alpha_acceleration);
    trails->max_distance = laser->max_distance;
    trails->set_step(laser->step_unit, laser->step_time);
    trails->width = laser->width;
    trails->turn_time = laser->turn_time;
    trails->turn_speed = laser->turn_speed;
    trails->resize(laser->trail_count, laser->points_per_trail);
    s32 slot = -1;

    if (trails->has_cells())
    {
        new_model->set_translation_vector((const LibVector4*)&laser->position);
        new_model->emission_flags = laser->emission_flags;
        new_model->set_emission_rate(laser->emission_rate, laser->offscreen_emission_rate);
        new_model->primitive = 4;
        new_model->blend_mode = laser->blend_mode;
        new_model->start_radius = laser->start_radius;
        new_model->set_image_source(laser->image_file, laser->image_index);
        new_model->set_direction(laser->direction, laser->spread);
        new_model->set_speed(laser->speed, laser->acceleration);
        new_model->color = laser->color;
        slot = g_battle->app->effects->add(new_model, 0, 3);
    }

    if (slot >= 0)
    {
        lib_image_model_hold(new_model, (LibGrid*)trails);
        new_model->pool = 3;
        new_model->slot = slot;
        new_model->set_up_drawing();
        model = new_model;
    }
    else
    {
        delete new_model;
        delete trails;
        grid = 0;
        FlushCache(0);
        return 0;
    }

    return 1;
}

/** @brief Destroy a laser emitter and release its model and its grid. */
BattleLaserEmitter::~BattleLaserEmitter()
{
    BattleLaserModel* laser_model = (BattleLaserModel*)model;

    if (laser_model != 0)
    {
        lib_image_model_release(laser_model);
        ((BattleLaserModel*)model)->release();
    }

    delete grid;
    grid = 0;
    FlushCache(0);
}

/** @brief Construct a laser emitter without a model. */
BattleLaserEmitter::BattleLaserEmitter()
{
}

/**
 * @brief Fill in the width of every vertex of a batch of laser trails.
 * @param capacity Largest number of vertices to fill.
 * @param output LibParticleVertex records to fill.
 * @param keep_trail_shape Not used.
 */
void BattleLaserGrid::advance_sprites(s32 capacity, void* output, bool keep_trail_shape)
{
    LibParticleVertex* vertex = (LibParticleVertex*)output;
    s32 vertices_per_cell = columns;
    float vertex_width = width;
    s32 cell_index = cursor;
    s32 end_index = cell_count;
    s32 vertex_count = 0;
    BattleLaserCell* cell = &cells[cell_index];

    while (vertex_count < capacity && cell_index < end_index)
    {
        if (cell->is_drawn != 0)
        {
            for (s32 i = 0; i < vertices_per_cell; i++)
            {
                clear_vector((LibVector4*)&vertex->shape);
                vertex->shape.size = vertex_width;
                vertex++;
            }

            vertex_count += vertices_per_cell;
        }

        cell_index++;
        cell++;
    }
}

/**
 * @brief Write the points of every live laser trail with their colors, advance the age of the trails and free those that reached their end.
 * @param capacity Largest number of vertices to write.
 * @param output Receives LibParticleVertex records.
 * @return Number of vertices written.
 */
s32 BattleLaserGrid::fill_batch(s32 capacity, void* output)
{
    LibParticleVertex* vertex = (LibParticleVertex*)output;
    s32 cell_index = cursor;
    s32 points_per_trail = columns;
    s32 end_index = cell_count;
    LibGridBitset* used_cells = get_live_cells();
    bool is_running = !has_missing_bits(g_battle->status->pause_flags, effect_pause_mask);
    float limit = end_limit;
    s32 mode = end_mode;
    s32 vertex_count = 0;
    BattleLaserCell* trail = &cells[cell_index];

    while (vertex_count < capacity && cell_index < end_index)
    {
        if (trail->is_drawn != 0)
        {
            s32 first_point = cell_index * points_per_trail;
            LibTrailElement* point = &trails[first_point];

            for (s32 i = 0; i < points_per_trail; i++)
            {
                const FieldVec4B* position = &point->position;
                vu0_load_vf1(position);
                const FieldVec4A* color = &point->color;
                point++;
                vertex->position.set(*position);
                vertex->color = *color;
                vertex++;
                vu0_extend_bounds_vf1();
            }

            float age = trail->age;

            switch (mode)
            {
            case 1:
                if (!(age < 60.0f * limit))
                {
                    used_cells->clear_bit(cell_index);
                }

                break;
            case 0:
                point = &trails[first_point];

                if (point->color.w <= limit)
                {
                    used_cells->clear_bit(cell_index);
                }

                break;
            case 2:
                if (!(trail->distance < limit))
                {
                    used_cells->clear_bit(cell_index);
                }

                break;
            default:
                used_cells->clear_bit(cell_index);
                break;
            }

            if (is_running)
            {
                trail->age = 1.0f + age;
            }

            vertex_count += points_per_trail;
        }

        cell_index++;
        trail++;
    }

    cursor = cell_index;
    return vertex_count;
}

/**
 * @brief Get the reciprocal of a value.
 * @param value The value.
 * @return 1 divided by it, or 0 for 0.
 */
static inline float inverse(float value)
{
    if (value != 0.0f)
    {
        return 1.0f / value;
    }

    return 0.0f;
}

/**
 * @brief Advance all laser trails. The head moves on and turns toward its goal for a while, and the other points follow it. With a largest distance set, a
 * trail stops there and fades out.
 * @param model Not used.
 */
void BattleLaserGrid::begin_pass(LibTransform* model)
{
    s32 i = 0;
    cursor = i;
    float largest_distance = max_distance;
    s32 trail_count = cell_count;
    s32 points_per_trail = columns;
    bool has_max_distance;

    if (!(largest_distance <= 0.0f))
    {
        has_max_distance = true;
    }
    else
    {
        has_max_distance = false;
    }

    float step_frames = get_step_frames();
    float inverse_step_frames = inverse(step_frames);
    float fade_speed = alpha_speed;
    float fade_acceleration = half_alpha_acceleration;
    float turn = turn_speed;
    BattleLaserCell* trail = &cells[i];

    for (; i < trail_count; i++, trail++)
    {
        if (live_cells->test(i))
        {
            trail->is_drawn = 1;
            LibTrailElement* points = &trails[i * points_per_trail];

            if (!trail->has_started)
            {
                start_trail(i);
            }

            vu0_load_vf3(&trail->direction);
            float time = trail->age;
            float last_step_time = trail->last_step_age;
            s32 steps = inverse_step_frames * (time - last_step_time);
            trail->last_step_age = last_step_time + step_frames * steps;
            float earlier_age = trail->earlier_age;
            float inverse_step_count;
            // TODO: My guess is that this was meant to be used below; the next value replaces it.
            float scale = 0.016666668f * earlier_age;
            float speed = trail->speed;
            inverse_step_count = 1.0f / steps;
            float alpha_speed_step = fade_speed * inverse_step_count;
            time = last_step_time;
            float alpha_acceleration_step = fade_acceleration * inverse_step_count;
            float turn_step = turn * inverse_step_count;
            scale = inverse_step_count * speed;
            vu0_set_vf4(scale);
            trail->speed += trail->acceleration;

            for (s32 j = 0; j < steps; j++)
            {
                time += step_frames;

                if (has_max_distance)
                {
                    if (trail->distance > largest_distance)
                    {
                        FieldVec4A color = trail->get_color();
                        float seconds = 0.016666668f * time;
                        float square = seconds * seconds;
                        float alpha = color.w + (alpha_speed_step * seconds + alpha_acceleration_step * square);
                        alpha = ee_max(alpha, 0.0f);
                        alpha = ee_min(alpha, 255.0f);
                        color.w = alpha;
                        points->get_color() = color;

                        LibTrailElement* point = points;

                        for (s32 k = 0; k < points_per_trail; k++, point++)
                        {
                            point->color = color;
                        }
                    }
                    else
                    {
                        FieldVec4A moved;
                        FieldVec4A distance;
                        vu0_load_vf1(&trail->position);
                        vu0_store_moved_vf25_vf3_vf4(&moved);
                        trail->get_position().set(moved);
                        FieldVec4A* end = &trail->start_position;
                        vu0_begin_distance_vf25(end);

                        LibTrailElement* point = &points[points_per_trail - 1];
                        LibTrailElement* point_before = point - 1;

                        for (s32 k = 1; k < points_per_trail; k++, point_before--, point--)
                        {
                            point->position.set(point_before->position);
                        }

                        points->get_position().set(moved);
                        FieldVec4A* out = &distance;
                        vu0_store_root_vf24(out);
                        trail->distance = distance.x;
                    }
                }
                else
                {
                    FieldVec4A color = trail->get_color();
                    FieldVec4A moved;
                    float seconds = 0.016666668f * time;
                    float square = seconds * seconds;
                    float alpha = color.w + (alpha_speed_step * seconds + alpha_acceleration_step * square);
                    alpha = ee_max(alpha, 0.0f);
                    alpha = ee_min(alpha, 255.0f);
                    color.w = alpha;
                    points->get_color() = color;
                    FieldVec4B* place = &trail->position;
                    vu0_load_vf1(place);
                    vu0_store_moved_vf1_vf3_vf4(&moved);
                    trail->get_position().set(moved);

                    LibTrailElement* point = &points[points_per_trail - 1];
                    LibTrailElement* point_before = point - 1;

                    for (s32 k = 1; k < points_per_trail; k++, point_before--, point--)
                    {
                        point->position.set(point_before->position);
                        point->color = color;
                    }

                    points->position.set(moved);
                }

                if (trail->turns_to_goal)
                {
                    if (time < turn_time)
                    {
                        FieldVec4A velocity;
                        vu0_particle_store_spin_offset(&velocity);
                        turn_direction_toward(&trail->get_position(), &trail->get_goal(), (FieldVec4A*)&velocity, turn_step, 0);
                        trail->direction = velocity;
                        vu0_load_vf3(&velocity);
                    }
                    else
                    {
                        trail->turns_to_goal = 0;
                    }
                }
            }
        }
        else
        {
            trail->is_drawn = 0;
        }
    }
}

/**
 * @brief Put all points of a new trail on its start position.
 * @param index Trail to start.
 */
void BattleLaserGrid::start_trail(s32 index)
{
    FieldVec4A position;
    FieldVec4A color;
    BattleLaserCell* trail = &cells[index];
    trail->has_started = 1;
    position = trail->position;
    color = trail->color;
    s32 point_count = columns;
    LibTrailElement* point = &trails[index * point_count];

    for (s32 i = 0; i < point_count; i++)
    {
        point->position.set(position);
        point->color = color;
        point++;
    }
}

/**
 * @brief Make room for another number of trails.
 * @param new_cell_count Trail count.
 * @param new_columns Points per trail.
 */
void BattleLaserGrid::resize(s32 new_cell_count, s32 new_columns)
{
    resize_with_full_trails(new_cell_count, new_columns, g_laser_object_cpp_name, 143, 151, 154, 170);
}

BattleLaserCell::BattleLaserCell()
{
}

BattleLaserCell::~BattleLaserCell()
{
}

/**
 * @brief Emit one laser trail that starts at a position and turns toward a goal.
 * @param position Where the trail starts.
 * @param goal Place the trail turns to.
 */
void BattleLaserModel::emit_trail(const FieldVec4A* position, const FieldVec4A* goal)
{
    BattleLaserCell* trail;
    LibSpriteMotion* sprite_motion;
    FieldVec4A trail_direction;
    FieldVec4A origin;
    FieldVec4A random_direction;
    LibGrid* grid = reference;

    if (grid != 0 && grid->has_cells())
    {
        trail = 0;
        sprite_motion = 0;
        claim_cell((const LibVector4*)position, (LibParticleCell**)&trail, &sprite_motion);

        if (trail != 0)
        {
            clear_vector((LibVector4*)&trail->playback);
            trail_direction = direction;

            if (has_spread != 0)
            {
                clear_vector((LibVector4*)&origin);
                random_direction.x = 1.0f - 2.0f * battle_random_fraction();
                random_direction.y = 1.0f - 2.0f * battle_random_fraction();
                random_direction.z = 1.0f - 2.0f * battle_random_fraction();
                turn_direction_toward(&origin, &random_direction, (FieldVec4A*)&trail_direction, spread * battle_random_fraction(), 0);
            }

            trail->direction = trail_direction;
            trail->start_position = *position;
            trail->goal = *goal;
            trail->set_speed(speed, acceleration);
            trail->color = color;
            trail->has_started = 0;
            trail->age = 0;
            trail->earlier_age = 0;
            trail->last_step_age = 0;
            trail->distance = 0;
            trail->turns_to_goal = 1;
        }
    }
}

/** @brief Set the primitive, blend mode and image of the model. */
void BattleLaserModel::set_up_drawing()
{
    type_id = 0x5104;
    set_primitive(primitive, 0, blend_mode, 0.5f);
    pauses_when_culled = 0;
    culled_grace_time = 0;
    blend_bucket = 1;
    bounds_padding = 50.0f;
    set_image((LibResourceChunkHeader*)get_image_file(), image_index);
}
