#ifndef SO3_OVERLAYS_LIB_PARTICLE_STEPS_H
#define SO3_OVERLAYS_LIB_PARTICLE_STEPS_H

#include "overlays/lib/colliders.h"
#include "overlays/lib/lights.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/particle_grid_methods.h"
#include "overlays/lib/particle_step_vu0.h"
#include "overlays/lib/particle_trails.h"
#include "overlays/lib/particles.h"
#include "overlays/lib/ground.h"

/**
 * @brief Tell whether a cell is live.
 * @param live_cells Bits of the live cells.
 * @param index Cell index.
 * @return The cell's bit.
 */
static inline u64 lib_cell_is_live(const LibGridBitset* live_cells, u32 index)
{
    u32 bit = index & 63;
    return (live_cells->bits[index >> 6] >> bit) & 1;
}

// TODO: Only here for the collide call's colour argument. Written as &cell->color the argument moves are
// issued in the wrong order.
/**
 * @brief Get a cell's colour vector.
 * @param cell Cell.
 * @return The cell's colour.
 */
static inline FieldVec4A* lib_cell_color(LibParticleCell* cell)
{
    return &cell->color;
}

/**
 * @brief Zero a cell's vector through a cleared local.
 * @param output Vector to clear.
 */
static inline void lib_clear_cell_vector(FieldVec4B* output)
{
    LibVector4 zero;
    zero.x = 0.0f;
    zero.y = 0.0f;
    zero.z = 0.0f;
    zero.w = 0.0f;
    const LibVector4* value = &zero;
    *(unsigned __int128*)output = *(unsigned __int128*)value;
}

/**
 * @brief Write the next live cells.
 * @param capacity Number of vertices that fit.
 * @param vertices First vertex; every cell starts a row of the grid's columns.
 * @return Number of vertices written, 0 when no cells are left.
 */
template <class Cell> s32 LibStillParticles<Cell>::fill_batch(s32 capacity, void* vertices)
{
    LibParticleVertex* output = static_cast<LibParticleVertex*>(vertices);
    s32 written = 0;

    while (written < capacity && cursor < cell_count)
    {
        if (!lib_cell_is_live(live_cells, cursor))
        {
            cursor++;
            continue;
        }

        Cell* cell = &cells[cursor];
        output->position.set(cell->position);
        vu0_load_vf1(&output->position);
        const FieldVec4A& color = cell->color;
        output->color = color;
        vu0_extend_bounds_vf1();
        cursor++;
        output += columns;
        written += columns;
    }

    return written;
}

/**
 * @brief Write the next live cells, with their size.
 * @param capacity Number of vertices that fit.
 * @param vertices First vertex; every cell starts a row of the grid's columns.
 * @return Number of vertices written, 0 when no cells are left.
 */
template <class Cell> s32 LibStillSizedParticles<Cell>::fill_batch(s32 capacity, void* vertices)
{
    LibParticleVertex* output = static_cast<LibParticleVertex*>(vertices);
    s32 written = 0;

    while (written < capacity && cursor < cell_count)
    {
        if (!lib_cell_is_live(live_cells, cursor))
        {
            cursor++;
            continue;
        }

        Cell* cell = &cells[cursor];
        output->position.set(cell->position);
        vu0_load_vf1(&output->position);
        const FieldVec4A& color = cell->color;
        output->color = color;
        vu0_extend_bounds_vf1();
        output->shape.floats[3] = particle_size;
        output += columns;
        cursor++;
        written += columns;
    }

    return written;
}

/**
 * @brief Move the next live cells on and write them.
 * @param capacity Number of vertices that fit.
 * @param vertices First vertex; every cell starts a row of the grid's columns.
 * @return Number of vertices written, 0 when no cells are left.
 */
template <class Cell> s32 LibMovingParticles<Cell>::fill_batch(s32 capacity, void* vertices)
{
    LibParticleVertex* output = static_cast<LibParticleVertex*>(vertices);
    s32 consumed = 0;
    s32 cursor = this->cursor;
    s32 columns = this->columns;
    const u64* words = live_cells->bits;
    u64 mask = (u64)1 << (cursor & 63);
    s32 word_index = cursor / 64;
    u64 live_word;
    s32 cell_limit = cell_count;
    live_word = words[word_index++];
    float limit = end_limit;
    vu0_set_emission_delta(g_frame_seconds);
    bool trail = trail_spacing != 1.0f ? true : false;

    while (consumed < capacity && cursor < cell_limit)
    {
        u64 live = lib_take_next_bit(live_word, mask, word_index, words);

        if (live == 0)
        {
            cursor++;
            continue;
        }

        Cell* cell = &cells[cursor];
        FieldVec4B* position = &cell->position;
        vu0_particle_load_position(position);
        FieldVec4B* velocity = &cell->velocity;
        vu0_particle_load_velocity(velocity);
        FieldVec4B* travel = &cell->travel;
        vu0_particle_load_travel(travel);
        FieldVec4B* acceleration = &cell->acceleration;
        vu0_particle_load_acceleration(acceleration);
        vu0_particle_step(travel);
        FieldVec4A* color = &cell->color;
        output->color = *color;
        vu0_extend_bounds_vf1();
        vu0_particle_store_position(output);
        output += columns;
        consumed += columns;

        switch (end_condition)
        {
            case LIB_PARTICLE_END_AGE:
                vu0_particle_store_motion(travel, position, velocity);

                if (limit <= travel->w)
                {
                    end_particle(cursor, position, velocity, acceleration, 0);
                }

                break;
            case LIB_PARTICLE_END_DISTANCE:
            {
                LibVector4 length;

                vu0_particle_store_motion_travel_length(travel, position, velocity);
                vu0_particle_store_travel_length(&length);

                if (!(length.x < limit))
                {
                    end_particle(cursor, position, velocity, acceleration, 0);
                }

                break;
            }
            case LIB_PARTICLE_END_HEIGHT:
            {
                LibVector4 local;

                vu0_particle_to_local(transform_rows);
                vu0_particle_store_motion_local(travel, position, velocity, &local);

                if (limit <= local.y)
                {
                    end_particle(cursor, position, velocity, acceleration, 0);
                }

                break;
            }
            case LIB_PARTICLE_END_COLLISION:
                vu0_particle_store_motion(travel, position, velocity);

                if (g_grid_collider && g_grid_collider->collide(transform_rows, (LibVector4*)position, color, travel, limit))
                {
                    end_particle(cursor, position, velocity, acceleration, 0);
                }

                break;
            default:
                vu0_particle_store_motion(travel, position, velocity);
                break;
        }

        if (trail)
        {
            space_trail(output - columns, columns);
        }

        if (flight_emitter && velocity->w <= 0.0f)
        {
            emit_in_flight((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        cursor++;
    }

    this->cursor = cursor;
    return consumed;
}

/**
 * @brief Move the next live cells on, change their colour and write them.
 * @param capacity Number of vertices that fit.
 * @param vertices First vertex; every cell starts a row of the grid's columns.
 * @return Number of vertices written, 0 when no cells are left.
 */
template <class Cell> s32 LibFadingParticles<Cell>::fill_batch(s32 capacity, void* vertices)
{
    LibParticleVertex* output = static_cast<LibParticleVertex*>(vertices);
    s32 consumed = 0;
    s32 cursor = this->cursor;
    s32 columns = this->columns;
    const u64* words = live_cells->bits;
    u64 mask = (u64)1 << (cursor & 63);
    s32 word_index = cursor / 64;
    u64 live_word;
    s32 cell_limit = cell_count;
    live_word = words[word_index++];
    float limit = end_limit;
    vu0_set_emission_delta(g_frame_seconds);
    LibVector4 ceiling;
    ceiling.x = 255.0f;
    ceiling.y = 255.0f;
    ceiling.z = 255.0f;
    ceiling.w = 255.0f;
    vu0_clear_grid_vf30();
    vu0_load_grid_color_limit(&ceiling);
    bool trail = trail_spacing != 1.0f ? true : false;

    while (consumed < capacity && cursor < cell_limit)
    {
        u64 live = lib_take_next_bit(live_word, mask, word_index, words);

        if (live == 0)
        {
            cursor++;
            continue;
        }

        Cell* cell = &cells[cursor];
        FieldVec4B* position = &cell->position;
        vu0_particle_load_position(position);
        FieldVec4B* velocity = &cell->velocity;
        vu0_particle_load_velocity(velocity);
        FieldVec4B* travel = &cell->travel;
        vu0_particle_load_travel(travel);
        FieldVec4B* acceleration = &cell->acceleration;
        vu0_particle_load_acceleration(acceleration);
        FieldVec4A* color = &cell->color;
        vu0_particle_load_color(color);
        FieldVec4B* color_velocity = &cell->color_velocity;
        vu0_particle_load_color_velocity(color_velocity);
        FieldVec4B* color_acceleration = &cell->color_acceleration;
        vu0_particle_load_color_acceleration(color_acceleration);
        vu0_particle_step_color(color_acceleration, output);
        output += columns;
        consumed += columns;

        switch (end_condition)
        {
            case LIB_PARTICLE_END_AGE:
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);

                if (limit <= travel->w)
                {
                    end_particle(cursor, position, velocity, acceleration, color);
                }

                break;
            case LIB_PARTICLE_END_FADED:
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);

                if (color->w < 1.0f)
                {
                    end_particle(cursor, position, velocity, acceleration, color);
                }

                break;
            case LIB_PARTICLE_END_DISTANCE:
            {
                LibVector4 length;

                vu0_particle_store_color_state_travel_length(travel, position, velocity, color, color_velocity);
                vu0_particle_store_travel_length(&length);

                if (!(length.x < limit))
                {
                    end_particle(cursor, position, velocity, acceleration, color);
                }

                break;
            }
            case LIB_PARTICLE_END_HEIGHT:
            {
                LibVector4 local;

                vu0_particle_to_local(transform_rows);
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);
                vu0_particle_store_local(&local);

                if (limit <= local.y)
                {
                    end_particle(cursor, position, velocity, acceleration, color);
                }

                break;
            }
            case LIB_PARTICLE_END_COLLISION:
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);

                if (g_grid_collider &&
                    g_grid_collider->collide(transform_rows, (LibVector4*)position, lib_cell_color(cell), travel, limit))
                {
                    end_particle(cursor, position, velocity, acceleration, color);
                }

                break;
            default:
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);
                break;
        }

        if (trail)
        {
            space_trail(output - columns, columns);
        }

        if (flight_emitter && velocity->w <= 0.0f)
        {
            emit_in_flight((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        cursor++;
    }

    this->cursor = cursor;
    return consumed;
}

/**
 * @brief Circle the next live cells around their path, change their colour and write them.
 * @param capacity Number of vertices that fit.
 * @param vertices First vertex; every cell starts a row of the grid's columns.
 * @return Number of vertices written, 0 when no cells are left.
 */
template <class Cell> s32 LibSwirlingParticles<Cell>::fill_batch(s32 capacity, void* vertices)
{
    LibParticleVertex* output = static_cast<LibParticleVertex*>(vertices);
    s32 consumed = 0;
    s32 cursor = this->cursor;
    s32 columns = this->columns;
    const u64* words = live_cells->bits;
    u64 mask = (u64)1 << (cursor & 63);
    s32 word_index = cursor / 64;
    u64 live_word;
    s32 cell_limit;
    live_word = words[word_index++];
    cell_limit = cell_count;
    float limit = end_limit;
    vu0_set_emission_delta(g_frame_seconds);
    LibVector4 ceiling;
    ceiling.x = 255.0f;
    ceiling.y = 255.0f;
    ceiling.z = 255.0f;
    ceiling.w = 255.0f;
    vu0_clear_grid_vf30();
    vu0_load_grid_color_limit(&ceiling);
    bool trail = trail_spacing != 1.0f ? true : false;

    while (consumed < capacity && cursor < cell_limit)
    {
        u64 live = lib_take_next_bit(live_word, mask, word_index, words);

        if (live == 0)
        {
            cursor++;
            continue;
        }

        Cell* cell = &cells[cursor];
        FieldVec4B* position = &cell->position;
        vu0_particle_load_position(position);
        FieldVec4B* angle = &cell->angle;
        FieldVec4B* radius = &cell->radius;
        vu0_particle_load_radius(radius);
        vu0_particle_load_angle(angle);
        FieldVec4B* radius_velocity = &cell->radius_velocity;
        vu0_particle_load_radius_velocity(radius_velocity);
        FieldVec4B* angle_velocity = &cell->angle_velocity;
        vu0_particle_load_angle_velocity(angle_velocity);
        FieldVec4B* velocity = &cell->velocity;
        FieldVec4B* swirl = &cell->swirl;
        vu0_particle_swirl_advance(velocity);
        vu0_particle_store_radius(radius);
        vu0_particle_store_angle(angle);
        LibVector4 second;
        LibVector4 first;
        LibVector4 delta;
        lib_compute_sine_cosine_pair(angle->x, &first);
        lib_compute_sine_cosine_pair(angle->y, &second);
        float x = first.z * (radius->x * second.z);
        delta.x = x - swirl->x;
        swirl->x = x;
        float y = radius->y * first.w;
        delta.y = y - swirl->y;
        swirl->y = y;
        float z = first.z * (radius->z * second.w);
        delta.z = z - swirl->z;
        swirl->z = z;
        vu0_particle_load_velocity(velocity);
        FieldVec4B* travel = &cell->travel;
        vu0_particle_load_travel(travel);
        FieldVec4B* acceleration = &cell->acceleration;
        vu0_particle_load_acceleration(acceleration);
        FieldVec4A* color = &cell->color;
        vu0_particle_load_color(color);
        FieldVec4B* color_velocity = &cell->color_velocity;
        vu0_particle_load_color_velocity(color_velocity);
        vu0_particle_load_color_acceleration(&cell->color_acceleration);
        vu0_particle_load_swirl_delta(&delta);
        vu0_particle_load_radius_acceleration(&cell->radius_acceleration);
        FieldVec4B* angle_acceleration = &cell->angle_acceleration;
        vu0_particle_load_angle_acceleration(angle_acceleration);
        vu0_particle_load_radius_velocity(radius_velocity);
        vu0_particle_load_angle_velocity(angle_velocity);
        vu0_particle_step_swirl(angle_acceleration);
        vu0_particle_store_position(output);
        vu0_particle_store_output_color(output);
        output += columns;
        consumed += columns;

        switch (end_condition)
        {
            case LIB_PARTICLE_END_AGE:
                vu0_particle_store_swirl_state(travel, position, velocity, color, color_velocity, radius_velocity,
                                               angle_velocity);

                if (limit <= travel->w)
                {
                    end_particle(cursor, position, velocity, acceleration, color);
                }

                break;
            case LIB_PARTICLE_END_FADED:
                vu0_particle_store_swirl_state(travel, position, velocity, color, color_velocity, radius_velocity,
                                               angle_velocity);

                if (color->w < 1.0f)
                {
                    end_particle(cursor, position, velocity, acceleration, color);
                }

                break;
            case LIB_PARTICLE_END_DISTANCE:
            {
                LibVector4 length;

                vu0_particle_store_swirl_state_travel_length(travel, position, velocity, color, color_velocity,
                                                             radius_velocity, angle_velocity, angle_acceleration);
                vu0_particle_store_travel_length(&length);

                if (!(length.x < limit))
                {
                    end_particle(cursor, position, velocity, acceleration, color);
                }

                break;
            }
            case LIB_PARTICLE_END_HEIGHT:
            {
                LibVector4 local;

                vu0_particle_store_radius_velocity(radius_velocity);
                vu0_particle_store_angle_velocity(angle_velocity);
                vu0_particle_to_local(transform_rows);
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);
                vu0_particle_store_local(&local);

                if (limit <= local.y)
                {
                    end_particle(cursor, position, velocity, acceleration, color);
                }

                break;
            }
            case LIB_PARTICLE_END_COLLISION:
                vu0_particle_store_swirl_state(travel, position, velocity, color, color_velocity, radius_velocity,
                                               angle_velocity);

                if (g_grid_collider &&
                    g_grid_collider->collide(transform_rows, (LibVector4*)position, lib_cell_color(cell), travel, limit))
                {
                    end_particle(cursor, position, velocity, acceleration, color);
                }

                break;
            default:
                vu0_particle_store_swirl_state(travel, position, velocity, color, color_velocity, radius_velocity,
                                               angle_velocity);
                break;
        }

        if (trail)
        {
            space_trail(output - columns, columns);
        }

        if (flight_emitter && velocity->w <= 0.0f)
        {
            emit_in_flight((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        cursor++;
    }

    this->cursor = cursor;
    return consumed;
}

/**
 * @brief Copy the settings of another grid and make room for as many particles.
 * @param source Grid to copy.
 */
template <class Cell> void LibCollidingParticles<Cell>::copy_settings(const LibGrid* source)
{
    const LibCollidingParticles* other = static_cast<const LibCollidingParticles*>(source);

    LibGridEmitter<Cell>::copy_settings(other);
    lights = other->lights;
    colliders = other->colliders;
}

/**
 * @brief Move the next live cells on, push them with the lights, bounce them off the colliders and write them.
 * @param capacity Number of vertices that fit.
 * @param vertices First vertex; every cell starts a row of the grid's columns.
 * @return Number of vertices written, 0 when no cells are left.
 */
template <class Cell> s32 LibCollidingParticles<Cell>::fill_batch(s32 capacity, void* vertices)
{
    LibParticleVertex* output = static_cast<LibParticleVertex*>(vertices);
    s32 consumed = 0;
    s32 cursor = this->cursor;
    s32 columns = this->columns;
    const u64* words = live_cells->bits;
    u64 mask = (u64)1 << (cursor & 63);
    s32 word_index = cursor / 64;
    u64 live_word;
    s32 cell_limit;
    live_word = words[word_index++];
    cell_limit = cell_count;
    float limit = end_limit;
    bool trail = trail_spacing != 1.0f ? true : false;
    LibVector4 scratch;
    FieldVec4B corrected;

    while (consumed < capacity && cursor < cell_limit)
    {
        u64 live = lib_take_next_bit(live_word, mask, word_index, words);

        if (live == 0)
        {
            cursor++;
            continue;
        }

        Cell* cell = &cells[cursor];
        FieldVec4B* position = &cell->position;
        vu0_particle_load_position(position);
        FieldVec4B* velocity = &cell->velocity;
        vu0_particle_load_velocity(velocity);
        FieldVec4B* travel = &cell->travel;
        vu0_particle_load_travel(travel);
        FieldVec4B* acceleration = &cell->acceleration;
        vu0_particle_load_acceleration(acceleration);
        FieldVec4A* color = &cell->color;
        vu0_particle_load_color(color);
        FieldVec4B* color_velocity = &cell->color_velocity;
        vu0_particle_load_color_velocity(color_velocity);
        FieldVec4B* color_acceleration = &cell->color_acceleration;
        vu0_particle_load_color_acceleration(color_acceleration);

        if (lights && lights->has_positional)
        {
            lights->sum_lights((LibVector4*)position, (LibVector4*)velocity, &scratch);
            vu0_particle_load_force(&scratch);
        }

        vu0_particle_step_with_force(color_acceleration);
        vu0_particle_store_position(output);

        if (colliders)
        {
            vu0_particle_store_velocity(velocity);

            if (lib_collide_moving_point(colliders, (LibVector4*)position, (LibVector4*)output,
                             (LibVector4*)velocity, &scratch, (LibVector4*)&corrected))
            {
                vu0_particle_load_bounce(&scratch);
                vu0_particle_load_position(&corrected);
                output->position.set(corrected);
                vu0_particle_add_bounce();
            }
        }

        vu0_particle_store_output_color(output);
        output += columns;
        consumed += columns;

        switch (end_condition)
        {
            case LIB_PARTICLE_END_AGE:
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);

                if (limit <= travel->w)
                {
                    end_particle(cursor, position, velocity, acceleration, color);
                }

                break;
            case LIB_PARTICLE_END_FADED:
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);

                if (color->w < 1.0f)
                {
                    end_particle(cursor, position, velocity, acceleration, color);
                }

                break;
            case LIB_PARTICLE_END_DISTANCE:
            {
                LibVector4 length;

                vu0_particle_store_state_travel_length(travel, position, velocity, acceleration, color, color_velocity);
                vu0_particle_store_travel_length(&length);

                if (!(length.x < limit))
                {
                    end_particle(cursor, position, velocity, acceleration, color);
                }

                break;
            }
            case LIB_PARTICLE_END_HEIGHT:
            {
                LibVector4 local;

                vu0_particle_to_local(transform_rows);
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);
                vu0_particle_store_local(&local);

                if (limit <= local.y)
                {
                    end_particle(cursor, position, velocity, acceleration, color);
                }

                break;
            }
            case LIB_PARTICLE_END_COLLISION:
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);

                if (g_grid_collider && g_grid_collider->collide(transform_rows, (LibVector4*)position, &cell->color, travel, limit))
                {
                    end_particle(cursor, position, velocity, acceleration, color);
                }

                break;
            default:
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);
                break;
        }

        if (trail)
        {
            space_trail(output - columns, columns);
        }

        if (flight_emitter && velocity->w <= 0.0f)
        {
            emit_in_flight((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        cursor++;
    }

    this->cursor = cursor;
    return consumed;
}

/**
 * @brief Start over at the first cell, bring the lights and colliders into the model's space, and load the force of the
 *        lights that shine everywhere, the frame time and the colour limit into VU0.
 * @param model Image model that draws the particles.
 */
template <class Cell> void LibCollidingParticles<Cell>::begin_pass(LibTransform* model)
{
    LibGridEmitter<Cell>::begin_pass(model);

    if (colliders)
    {
        colliders->run_against(model);
    }

    if (lights)
    {
        lights->transform_into(model);
        vu0_load_grid_force(&lights->ambient);
    }
    else
    {
        vu0_clear_grid_force();
    }

    vu0_clear_grid_vf10();
    vu0_set_emission_delta(g_frame_seconds);

    FieldVec4A limit(255.0f, 255.0f, 255.0f, 255.0f);
    vu0_clear_grid_vf30();
    vu0_load_grid_color_limit(&limit);
}

/**
 * @brief Copy the settings of another grid, borrow its script and make room for as many particles.
 * @param source Grid to copy.
 */
template <class Cell> void LibScriptedParticles<Cell>::copy_settings(const LibGrid* source)
{
    const LibScriptedParticles* other = static_cast<const LibScriptedParticles*>(source);

    LibGridEmitter<Cell>::copy_settings(other);
    lights = other->lights;
    colliders = other->colliders;
    script_capacity = other->script_capacity;
    script_length = other->script_length;
    swirl = other->swirl;
    // TODO: The copy marks its own storage borrowed by storing the same pointers back. I think this was
    // an inline setter given both pointers, but every helper form I tried loads them in the other order.
    u8* first = opcodes;
    LibVectorEntry* second = operands;
    borrowed_script = 1;
    opcodes = first;
    operands = second;
    script_length = 0;
}

/**
 * @brief Run the scripts of the next live cells, move them on, push them with the lights, bounce them off the colliders and
 *        write them.
 * @param capacity Number of vertices that fit.
 * @param vertices First vertex; every cell starts a row of the grid's columns.
 * @return Number of vertices written, 0 when no cells are left.
 */
template <class Cell> s32 LibScriptedParticles<Cell>::fill_batch(s32 capacity, void* vertices)
{
    LibParticleVertex* output = static_cast<LibParticleVertex*>(vertices);
    s32 consumed = 0;
    LibVector4 scratch;
    FieldVec4B corrected;
    s32 cursor = this->cursor;
    s32 column_count = columns;
    const u64* words = live_cells->bits;
    u64 mask = (u64)1 << (cursor & 63);
    s32 word_index = cursor / 64;
    u64 live_word;
    s32 cell_limit;
    live_word = words[word_index++];
    cell_limit = cell_count;
    float limit = end_limit;
    bool trail = trail_spacing != 0.0f ? true : false;

    while (consumed < capacity && cursor < cell_limit)
    {
        u64 live = lib_take_next_bit(live_word, mask, word_index, words);

        if (live == 0)
        {
            cursor++;
            continue;
        }

        LibVector4 second;
        LibVector4 first;
        LibVector4 delta;
        u8 stop_on_hit = 0;
        Cell* cell = &cells[cursor];
        FieldVec4B* acceleration = &cell->acceleration;
        FieldVec4B* position = &cell->position;
        s32 state = 0;
        FieldVec4B* velocity = &cell->velocity;
        FieldVec4B* travel = &cell->travel;
        FieldVec4A* color = &cell->color;

        while (state != 2)
        {
            s32 wait = cell->wait_mode;

            if (wait == LIB_PARTICLE_WAITS_FOR_NOTHING)
            {
                s32 position_in_script = cell->script_position;

                while (state == 0)
                {
                    const FieldVec4B* arg = reinterpret_cast<const FieldVec4B*>(&operands[position_in_script]);

                    switch (opcodes[position_in_script])
                    {
                    case LIB_PARTICLE_SET_VELOCITY:
                        cell->velocity.set(*arg);
                        break;
                    case LIB_PARTICLE_SET_ACCELERATION:
                        cell->acceleration.set(*arg);
                        break;
                    case LIB_PARTICLE_SET_ANGLE_VELOCITY:
                        cell->angle_velocity.set(*arg);
                        break;
                    case LIB_PARTICLE_SET_ANGLE_ACCELERATION:
                        cell->angle_acceleration.set(*arg);
                        break;
                    case LIB_PARTICLE_SET_RADIUS_VELOCITY:
                        cell->radius_velocity.set(*arg);
                        break;
                    case LIB_PARTICLE_SET_RADIUS_ACCELERATION:
                        cell->radius_acceleration.set(*arg);
                        break;
                    case LIB_PARTICLE_SCALE_ACCELERATION:
                        cell->acceleration.x = arg->x * cell->velocity.x;
                        cell->acceleration.y = arg->y * cell->velocity.y;
                        cell->acceleration.z = arg->z * cell->velocity.z;
                        break;
                    case LIB_PARTICLE_SCALE_ANGLE_ACCELERATION:
                        cell->angle_acceleration.x = arg->x * cell->angle_velocity.x;
                        cell->angle_acceleration.y = arg->y * cell->angle_velocity.y;
                        cell->angle_acceleration.z = arg->z * cell->angle_velocity.z;
                        break;
                    case LIB_PARTICLE_SCALE_RADIUS_ACCELERATION:
                        cell->radius_acceleration.x = arg->x * cell->radius_velocity.x;
                        cell->radius_acceleration.y = arg->y * cell->radius_velocity.y;
                        cell->radius_acceleration.z = arg->z * cell->radius_velocity.z;
                        break;
                    case LIB_PARTICLE_PAUSE_SPRITE:
                        cell->flags |= LIB_PARTICLE_SPRITE_PAUSED;
                        break;
                    case LIB_PARTICLE_PLAY_SPRITE:
                        cell->flags &= ~LIB_PARTICLE_SPRITE_PAUSED;
                        break;
                    case LIB_PARTICLE_SET_COLOR_VELOCITY:
                        cell->color_velocity.set(*arg);
                        break;
                    case LIB_PARTICLE_SET_COLOR_ACCELERATION:
                        cell->color_acceleration.set(*arg);
                        break;
                    case LIB_PARTICLE_SCALE_COLOR_ACCELERATION:
                        cell->color_acceleration.x = arg->x * cell->color_velocity.x;
                        cell->color_acceleration.y = arg->y * cell->color_velocity.y;
                        cell->color_acceleration.z = arg->z * cell->color_velocity.z;
                        cell->color_acceleration.w = arg->w * cell->color_velocity.w;
                        break;
                    case LIB_PARTICLE_COLOR_STEADY:
                        cell->color_mode = LIB_PARTICLE_COLOR_MODE_STEADY;
                        break;
                    case LIB_PARTICLE_COLOR_FLICKER:
                        cell->color_mode = LIB_PARTICLE_COLOR_MODE_FLICKER;
                        cell->color_range.set(*arg);
                        break;
                    case LIB_PARTICLE_COLOR_WAVE_SPEED:
                        cell->color_mode = LIB_PARTICLE_COLOR_MODE_WAVE;
                        cell->color_range.set(*arg);
                        break;
                    case LIB_PARTICLE_COLOR_WAVE_SIZE:
                    {
                        cell->color_mode = LIB_PARTICLE_COLOR_MODE_WAVE;
                        cell->color_wave_size.set(*arg);
                        lib_clear_cell_vector(&cell->color_wave);
                        lib_clear_cell_vector(&cell->color_wave_angles);
                        break;
                    }
                    case LIB_PARTICLE_END:
                        state = 2;
                        break;
                    case LIB_PARTICLE_WAIT_AGE:
                        state = 1;
                        cell->wait_mode = LIB_PARTICLE_WAITS_FOR_AGE;
                        cell->wait_value = arg->w;
                        break;
                    case LIB_PARTICLE_WAIT_DISTANCE:
                        cell->wait_mode = LIB_PARTICLE_WAITS_FOR_DISTANCE;
                        state = 1;
                        cell->wait_value = arg->w;
                        break;
                    case LIB_PARTICLE_WAIT_FADED:
                        state = 1;
                        cell->wait_mode = LIB_PARTICLE_WAITS_FOR_FADED;
                        break;
                    case LIB_PARTICLE_WAIT_BLACK:
                        state = 1;
                        cell->wait_mode = LIB_PARTICLE_WAITS_FOR_BLACK;
                        break;
                    case LIB_PARTICLE_WAIT_SPRITE_LOOPS:
                        cell->wait_mode = LIB_PARTICLE_WAITS_FOR_SPRITE_LOOPS;
                        state = 1;
                        cell->wait_value = arg->w;
                        break;
                    case LIB_PARTICLE_WAIT_BOUNCE:
                        state = 1;
                        cell->wait_mode = LIB_PARTICLE_WAITS_FOR_BOUNCE;
                        break;
                    case LIB_PARTICLE_WAIT_GROUND:
                        state = 1;
                        cell->wait_mode = LIB_PARTICLE_WAITS_FOR_GROUND;
                        break;
                    case LIB_PARTICLE_WAIT_HEIGHT:
                        cell->wait_mode = LIB_PARTICLE_WAITS_FOR_HEIGHT;
                        state = 1;
                        cell->wait_value = arg->w;
                        break;
                    case LIB_PARTICLE_WAIT_COLLISION:
                        cell->wait_mode = LIB_PARTICLE_WAITS_FOR_COLLISION;
                        state = 1;
                        cell->wait_value = arg->w;
                        break;
                    case LIB_PARTICLE_EMIT:
                        if (end_emitter)
                        {
                            end_emission_count = (s32)arg->w;
                            emit_at_end((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                        }

                        break;
                    case LIB_PARTICLE_SET_ROTATION_SPEED:
                        lib_cell_sprite_motion(cell)->rate.sprite.rotation = arg->w;
                        break;
                    case LIB_PARTICLE_SET_SCALE_SPEED:
                    {
                        LibSpriteMotion* motion = lib_cell_sprite_motion(cell);
                        motion->rate.sprite.width = arg->x;
                        motion->rate.sprite.height = arg->y;
                        break;
                    }
                    case LIB_PARTICLE_JITTER_VELOCITY:
                    {
                        FieldVec4B* target = &cell->velocity;
                        target->x += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->y += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->z += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        break;
                    }
                    case LIB_PARTICLE_JITTER_ACCELERATION:
                    {
                        FieldVec4B* target = &cell->acceleration;
                        target->x += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->y += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->z += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        break;
                    }
                    case LIB_PARTICLE_JITTER_ANGLE_VELOCITY:
                    {
                        FieldVec4B* target = &cell->angle_velocity;
                        target->x += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->y += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->z += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        break;
                    }
                    case LIB_PARTICLE_JITTER_ANGLE_ACCELERATION:
                    {
                        FieldVec4B* target = &cell->angle_acceleration;
                        target->x += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->y += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->z += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        break;
                    }
                    case LIB_PARTICLE_JITTER_RADIUS_VELOCITY:
                    {
                        FieldVec4B* target = &cell->radius_velocity;
                        target->x += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->y += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->z += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        break;
                    }
                    case LIB_PARTICLE_JITTER_RADIUS_ACCELERATION:
                    {
                        FieldVec4B* target = &cell->radius_acceleration;
                        target->x += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->y += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->z += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        break;
                    }
                    case LIB_PARTICLE_JITTER_COLOR_VELOCITY:
                    {
                        FieldVec4B* target = &cell->color_velocity;
                        target->x += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->y += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->z += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        target->w += arg->w * (vu0_random_next() - 1.0f) - 0.5f * arg->w;
                        break;
                    }
                    case LIB_PARTICLE_JITTER_COLOR_ACCELERATION:
                    {
                        FieldVec4B* target = &cell->color_acceleration;
                        target->x += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->y += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->z += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        target->w += arg->w * (vu0_random_next() - 1.0f) - 0.5f * arg->w;
                        break;
                    }
                    case LIB_PARTICLE_JITTER_ROTATION_SPEED:
                    {
                        LibSpriteMotion* motion = lib_cell_sprite_motion(cell);
                        LibParticleShape* target = &motion->rate;
                        target->sprite.rotation += arg->w * (vu0_random_next() - 1.0f) - 0.5f * arg->w;
                        break;
                    }
                    case LIB_PARTICLE_JITTER_SCALE_SPEED:
                    {
                        LibSpriteMotion* motion = lib_cell_sprite_motion(cell);
                        LibParticleShape* target = &motion->rate;
                        target->sprite.width += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->sprite.height += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        break;
                    }
                    }

                    if (state == 2)
                    {
                        live_cells->clear_bit(cursor);
                    }
                    else
                    {
                        position_in_script++;

#ifdef SO3_FIELD_1070
                        if (position_in_script >= script_capacity)
                        {
                            debug_report_error(516, g_progparticles_h_name, 0x4A, script_capacity, 0, 0, 0);
                        }
#endif
                    }
                }

                cell->script_position = position_in_script;
            }
            else
            {
                state = 0;

                if (!(travel->w < limit))
                {
                    wait = LIB_PARTICLE_WAITS_FOR_NOTHING;
                }

                switch (wait)
                {
                case LIB_PARTICLE_WAITS_FOR_AGE:
                {
                    float value = cell->wait_value;

                    if (!(travel->w < value))
                    {
                        wait = LIB_PARTICLE_WAITS_FOR_NOTHING;
                    }

                    break;
                }
                case LIB_PARTICLE_WAITS_FOR_DISTANCE:
                {
                    LibVector4 length;
                    vu0_particle_load_travel(travel);
                    vu0_particle_squared_travel();
                    vu0_particle_store_squared_travel(&length);

                    if (!(length.x < cell->wait_value))
                    {
                        wait = LIB_PARTICLE_WAITS_FOR_NOTHING;
                    }

                    break;
                }
                case LIB_PARTICLE_WAITS_FOR_FADED:
                    if (color->w < 1.0f)
                    {
                        wait = LIB_PARTICLE_WAITS_FOR_NOTHING;
                    }

                    break;
                case LIB_PARTICLE_WAITS_FOR_BLACK:
                    if (color->x < 1.0f && color->y < 1.0f &&
                        color->z < 1.0f)
                    {
                        wait = LIB_PARTICLE_WAITS_FOR_NOTHING;
                    }

                    break;
                case LIB_PARTICLE_WAITS_FOR_SPRITE_LOOPS:
                    if (reinterpret_cast<s32*>(position)[3] > (s32)cell->wait_value)
                    {
                        wait = LIB_PARTICLE_WAITS_FOR_NOTHING;
                    }

                    break;
                case LIB_PARTICLE_WAITS_FOR_BOUNCE:
                    stop_on_hit = 1;
                    break;
                case LIB_PARTICLE_WAITS_FOR_GROUND:
                {
                    FieldVec4B local;
                    vu0_particle_point_through(position, transform_rows, &local);

                    if (g_particle_step_ground->ground_height_at(&local, 0) <= local.y)
                    {
                        wait = LIB_PARTICLE_WAITS_FOR_NOTHING;
                    }

                    vu0_particle_restore_time_step(g_frame_seconds);
                    break;
                }
                case LIB_PARTICLE_WAITS_FOR_HEIGHT:
                {
                    FieldVec4B local;
                    vu0_particle_point_through(position, transform_rows, &local);

                    if (!(local.y < cell->wait_value))
                    {
                        wait = LIB_PARTICLE_WAITS_FOR_NOTHING;
                    }

                    vu0_particle_restore_time_step(g_frame_seconds);
                    break;
                }
                case LIB_PARTICLE_WAITS_FOR_COLLISION:
                    if (g_grid_collider &&
                        g_grid_collider->collide(transform_rows, reinterpret_cast<const LibVector4*>(position), lib_cell_color(cell), travel, limit))
                    {
                        wait = LIB_PARTICLE_WAITS_FOR_NOTHING;
                    }

                    break;
                }

                if (wait != LIB_PARTICLE_WAITS_FOR_NOTHING)
                {
                    break;
                }

                cell->wait_mode = LIB_PARTICLE_WAITS_FOR_NOTHING;
            }
        }

        if (swirl)
        {
            FieldVec4B* radius = &cell->radius;
            FieldVec4B* angle = &cell->angle;
            vu0_particle_load_radius(radius);
            vu0_particle_load_angle(angle);
            FieldVec4B* radius_velocity = &cell->radius_velocity;
            vu0_particle_load_radius_velocity(radius_velocity);
            FieldVec4B* angle_velocity = &cell->angle_velocity;
            vu0_particle_load_angle_velocity(angle_velocity);
            FieldVec4B* cell_swirl = &cell->swirl;
            vu0_particle_swirl_advance(&cell->velocity);
            vu0_particle_store_radius(radius);
            vu0_particle_store_angle(angle);
            lib_compute_sine_cosine_pair(angle->x, &first);
            lib_compute_sine_cosine_pair(angle->y, &second);
            float x = first.z * (radius->x * second.z);
            delta.x = x - cell_swirl->x;
            cell_swirl->x = x;
            float y = radius->y * first.w;
            delta.y = y - cell_swirl->y;
            cell_swirl->y = y;
            float z = first.z * (radius->z * second.w);
            delta.z = z - cell_swirl->z;
            cell_swirl->z = z;
            vu0_particle_load_swirl_delta(&delta);
            vu0_particle_load_radius_velocity(radius_velocity);
            vu0_particle_load_radius_acceleration(&cell->radius_acceleration);
            vu0_particle_load_angle_velocity(angle_velocity);
            vu0_particle_load_angle_acceleration(&cell->angle_acceleration);
            vu0_particle_swirl_accelerate();
            vu0_particle_store_radius_velocity(radius_velocity);
            vu0_particle_store_angle_velocity(angle_velocity);
        }
        else
        {
            vu0_particle_clear_swirl_delta();
        }

        s32 mode = cell->color_mode;

        if (mode)
        {
            FieldVec4B* range = &cell->color_range;

            if (mode == LIB_PARTICLE_COLOR_MODE_FLICKER)
            {
                LibVector4 offset;
                offset.x = range->x * (vu0_random_next() - 1.0f) - 0.5f * range->x;
                offset.y = range->y * (vu0_random_next() - 1.0f) - 0.5f * range->y;
                offset.z = range->z * (vu0_random_next() - 1.0f) - 0.5f * range->z;
                offset.w = range->w * (vu0_random_next() - 1.0f) - 0.5f * range->w;
                vu0_particle_load_color_offset(&offset);
            }
            else
            {
                LibVector4 rotation;
                LibVector4 saved;
                FieldVec4B* base = &cell->color_wave_size;
                FieldVec4B* angles = &cell->color_wave_angles;
                vu0_particle_load_spin_angles(angles);
                vu0_particle_save_swirl_delta(&saved);
                lib_sine3((FieldVec4A*)&rotation, angles->x, angles->y, angles->z);
                rotation.w = lib_sine_degree9(angles->w);
                vu0_particle_load_swirl_delta(&saved);
                vu0_particle_clear_script_force();
                vu0_particle_load_spin_rate(range);
                vu0_particle_load_spin_rotation(&rotation);
                vu0_particle_load_spin_offset(base);
                FieldVec4B* rotated = &cell->color_wave;
                vu0_particle_load_spin_previous(rotated);
                vu0_particle_spin();
                vu0_particle_store_spin_angles(angles);
                vu0_particle_store_spin_offset(rotated);
            }
        }
        else
        {
            vu0_particle_clear_color_offset();
        }

        vu0_particle_load_position(position);
        vu0_particle_load_velocity(velocity);
        vu0_particle_load_acceleration(acceleration);
        vu0_particle_load_travel(travel);
        vu0_particle_load_color(color);
        FieldVec4B* color_velocity = &cell->color_velocity;
        vu0_particle_load_color_velocity(color_velocity);
        FieldVec4B* color_acceleration = &cell->color_acceleration;
        vu0_particle_load_color_acceleration(color_acceleration);

        if (lights && lights->has_positional)
        {
            lights->sum_lights((LibVector4*)position, (LibVector4*)velocity, &scratch);
            vu0_particle_load_script_force(&scratch);
        }

        vu0_particle_step_scripted(color_acceleration);
        vu0_particle_store_position(output);

        if (colliders)
        {
            vu0_particle_store_velocity(velocity);

            if (lib_collide_moving_point(colliders, (LibVector4*)position, (LibVector4*)output,
                              (LibVector4*)velocity, &scratch, (LibVector4*)&corrected))
            {
                if (stop_on_hit)
                {
                    cell->wait_mode = LIB_PARTICLE_WAITS_FOR_NOTHING;
                }

                vu0_particle_load_bounce(&scratch);
                vu0_particle_load_position(&corrected);
                output->position.set(corrected);
                vu0_particle_add_bounce();
            }
        }

        vu0_particle_store_output_color(output);
        vu0_particle_store_travel(travel);
        vu0_particle_store_position(position);
        vu0_particle_store_velocity(velocity);
        vu0_particle_store_acceleration(acceleration);
        vu0_particle_store_color(color);
        vu0_particle_store_color_velocity(color_velocity);

        if (trail)
        {
            space_trail(output, column_count);
        }

        if (flight_emitter && velocity->w <= 0.0f)
        {
            emit_in_flight((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        output += column_count;
        consumed += column_count;
        cursor++;
    }

    this->cursor = cursor;
    return consumed;
}

/**
 * @brief Start over at the first cell, bring the lights and colliders into the model's space, and load the force of the
 *        lights that shine everywhere, the frame time and the colour limit into VU0.
 * @param model Image model that draws the particles.
 */
template <class Cell> void LibScriptedParticles<Cell>::begin_pass(LibTransform* model)
{
    LibGridEmitter<Cell>::begin_pass(model);

    if (colliders)
    {
        colliders->run_against(model);
    }

    if (lights)
    {
        lights->transform_into(model);
        vu0_load_grid_force_vf18(&lights->ambient);
    }
    else
    {
        vu0_clear_grid_force_vf18();
    }

    vu0_clear_grid_vf17();
    vu0_set_emission_delta(g_frame_seconds);

    FieldVec4A limit(255.0f, 255.0f, 255.0f, 255.0f);
    vu0_clear_grid_vf30();
    vu0_load_grid_color_limit(&limit);
}

/** @brief Start without a script. */
template <class Cell> LibScriptedParticles<Cell>::LibScriptedParticles()
{
    swirl = 0;
    borrowed_script = 0;
    lights = 0;
    colliders = 0;
    opcodes = 0;
    operands = 0;
}

/** @brief Free the script unless another grid owns it. */
template <class Cell> LibScriptedParticles<Cell>::~LibScriptedParticles()
{
    if (!borrowed_script)
    {
        delete[] opcodes;
        delete[] operands;
    }
}

/**
 * @brief Start a new particle's script and place its trail along the way it would have come.
 * @param cell New particle.
 * @param trail First element of its trail.
 * @param write_size Whether to write the trail's sizes too.
 * @param velocity Velocity.
 * @param angles Swirl angles, or null.
 * @param radius Swirl radius, or null.
 * @param angle_velocity Speed of the swirl angles, or null.
 * @param radius_velocity Speed of the swirl radius, or null.
 */
template <class Cell>
void LibScriptedParticles<Cell>::place_trail(LibParticleCell* cell, LibTrailElement* trail, bool write_size,
                                             const LibVector4* velocity, const LibVector4* angles,
                                             const LibVector4* radius, const LibVector4* angle_velocity,
                                             const LibVector4* radius_velocity)
{
    start_script(static_cast<LibScriptedCell*>(cell));
    LibGridEmitter<Cell>::place_trail(cell, trail, write_size, velocity, angles, radius, angle_velocity,
                                      radius_velocity);
}

/**
 * @brief Start a new particle's script and put its whole trail at one point.
 * @param cell New particle.
 * @param trail First element of its trail.
 * @param write_size Whether to write the trail's sizes too.
 * @param point The point.
 */
template <class Cell>
void LibScriptedParticles<Cell>::collapse_trail(LibParticleCell* cell, LibTrailElement* trail, bool write_size,
                                                const LibVector4* point)
{
    start_script(static_cast<LibScriptedCell*>(cell));
    LibGridEmitter<Cell>::collapse_trail(cell, trail, write_size, point);
}

/**
 * @brief Add an instruction to the script. A full script ignores it.
 * @param opcode LibParticleOpcode value.
 * @param operand Vector of the instruction, or null.
 */
template <class Cell> void LibScriptedParticles<Cell>::add_instruction(u8 opcode, const LibVector4* operand)
{
    if (script_length >= script_capacity)
    {
#ifdef SO3_FIELD_1070
        debug_report_error(200, g_progparticles_h_name, 0x47, script_capacity, 0, 0, 0);
#endif
        return;
    }

    opcodes[script_length] = opcode;

    if (operand)
    {
        *(unsigned __int128*)&operands[script_length] = *(const unsigned __int128*)operand;
    }

    script_length++;
}

#endif
