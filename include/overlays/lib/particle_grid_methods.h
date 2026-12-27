#ifndef SO3_OVERLAYS_LIB_PARTICLE_GRID_METHODS_H
#define SO3_OVERLAYS_LIB_PARTICLE_GRID_METHODS_H

#include "overlays/lib/image_model.h"
#include "overlays/lib/particle_grid.h"
#include "overlays/lib/matrix.h"

#if defined(LIB_DEBUG_BUILD) && !defined(LIB_PARTICLE_OBJECT_FILE)
extern const char g_particleobject_h_name[];
#define LIB_PARTICLE_OBJECT_FILE g_particleobject_h_name
#endif

/** @brief Start without cells. */
template <class Cell> LibCellGrid<Cell>::LibCellGrid()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    live_cells = 0;
    trails = 0;
    trail_storage = 0;
}

/** @brief Free the cells, their bits and their trails. */
template <class Cell> LibCellGrid<Cell>::~LibCellGrid()
{
    delete[] cell_storage;
    delete live_cells;
    delete[] trail_storage;
}

/**
 * @brief Mark a cell as free.
 * @param live_cells Bits of the live cells.
 * @param index Cell index.
 */
static inline void lib_clear_live_cell(LibGridBitset* live_cells, u32 index)
{
    u32 word_index = index >> 6;
    u64 keep_mask = ~((u64)1 << (index & 63));
    live_cells->bits[word_index] &= keep_mask;
}

/**
 * @brief Make room for another number of particles. A failed allocation frees what was made before it.
 * @param new_cell_count Number of particles.
 * @param new_columns Vertices per particle: one, and one more for every trail element.
 */
template <class Cell> void LibCellGrid<Cell>::resize(s32 new_cell_count, s32 new_columns)
{
    cells = 0;
    trails = 0;
    delete[] cell_storage;
    cell_storage = LIB_NEW(236, LIB_PARTICLE_OBJECT_FILE) Cell[new_cell_count + 2];

    if (cell_storage == 0)
    {
        return;
    }

    delete live_cells;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        live_cells = LIB_NEW(243, LIB_PARTICLE_OBJECT_FILE) LibGridBitset(new_cell_count);

        if (live_cells == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (live_cells->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete live_cells;
            live_cells = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        live_cells = LIB_NEW(261, LIB_PARTICLE_OBJECT_FILE) LibGridBitset(new_cell_count);

        if (live_cells == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            return;
        }

        if (live_cells->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete live_cells;
            live_cells = 0;
            return;
        }
    }

    if (new_columns > 1)
    {
        delete[] trail_storage;
        trail_storage = LIB_NEW(278, LIB_PARTICLE_OBJECT_FILE) LibTrailElement[new_cell_count * (new_columns - 1) + 2];

        if (trail_storage == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete live_cells;
            live_cells = 0;
            return;
        }
    }
    else
    {
        delete[] trail_storage;
        trail_storage = 0;
    }

    if (cell_storage != 0)
    {
        cells = cell_storage + 1;
    }

    if (trail_storage != 0)
    {
        trails = trail_storage + 1;
    }

    cell_count = new_cell_count;
    columns = new_columns;
    live_cells->clear();
}

/**
 * @brief Step a sprite through its animation until the current image has time left.
 * @param playback Where the sprite is in its animation; its time for this frame is already taken off.
 * @param frame_index Current image, updated.
 * @param frame_count Images of the animation.
 * @param loop_mode LibSpriteLoopMode value.
 * @param frame_seconds Seconds per frame.
 * @param frames Images of the animation.
 */
static inline void lib_step_sprite(LibSpritePlayback* playback, s32& frame_index, const s32& frame_count, const s32& loop_mode, const float& frame_seconds,
                                   LibSpriteFrame* const& frames)
{
    while (playback->remaining_time <= 0.0f)
    {
        frame_index += playback->reverse != 0 ? -1 : 1;

        if (frame_index >= frame_count)
        {
            switch (loop_mode)
            {
                case LIB_SPRITE_WRAP:
                    frame_index = 0;
                    break;
                case LIB_SPRITE_PING_PONG:
                    playback->reverse = 1;
                    frame_index--;
                    break;
                case LIB_SPRITE_HOLD_LAST:
                    frame_index--;
                    break;
            }

            playback->boundary_count++;
        }
        else if (frame_index < 0)
        {
            playback->reverse = 0;
            frame_index = 0;
            playback->boundary_count++;
        }

        playback->frame_index = frame_index;
        playback->remaining_time += frame_seconds * frames[frame_index].duration_frames;
    }
}

/**
 * @brief Animate the sprites of the next live cells and write their shapes. The next cells are left for fill_batch() to move.
 * @param capacity Number of vertices that fit.
 * @param vertices First vertex; every cell starts a row of the grid's columns.
 * @param keep_trail_shape Whether to leave the size of the newest trail element alone.
 */
template <class Cell> void LibGridEmitter<Cell>::advance_sprites(s32 capacity, void* vertices, bool keep_trail_shape)
{
    LibParticleVertex* output = static_cast<LibParticleVertex*>(vertices);
    s32 column_count = columns;
    s32 cursor = this->cursor;
    s32 cell_limit = cell_count;
    const u64* words = live_cells->bits;
    u64 mask = (u64)1 << (cursor & 63);
    s32 word_index = cursor / 64;
    u64 live_word = words[word_index++];

    if (skip_playback != 0)
    {
        s32 consumed = 0;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (column_count == 1)
        {
            while (consumed < capacity && cursor < cell_limit)
            {
                u64 live = lib_take_next_bit(live_word, mask, word_index, words);
                LibSpriteMotion* motion;

                if (live == 0)
                {
                    cursor++;
                    continue;
                }

                motion = lib_cell_sprite_motion(&cells[cursor]);
                vu0_load_grid_frame_vectors(&motion->shape, &motion->rate);
                cursor++;
                ee_prefetch(&cells[cursor]);
                vu0_advance_grid_frame_vector();
                consumed += column_count;
                vu0_store_grid_frame_vector(&output->shape);
                vu0_store_grid_frame_vector(&motion->shape);
                output += column_count;
            }
        }
        else
        {
            while (consumed < capacity && cursor < cell_limit)
            {
                u64 live = lib_take_next_bit(live_word, mask, word_index, words);
                LibSpriteMotion* motion;
                LibParticleShape* previous;

                if (live == 0)
                {
                    cursor++;
                    continue;
                }

                motion = lib_cell_sprite_motion(&cells[cursor]);
                previous = &trails[cursor * (column_count - 1)].shape;

                if (!keep_trail_shape)
                {
                    previous->packed = motion->shape.packed;
                }

                vu0_load_grid_frame_vectors(&motion->shape, &motion->rate);
                previous->sprite.frame_index = 0;
                cursor++;
                ee_prefetch(&cells[cursor]);
                vu0_advance_grid_frame_vector();
                consumed += column_count;
                vu0_store_grid_frame_vector(&output->shape);
                vu0_store_grid_frame_vector(&motion->shape);
                output += column_count;
            }
        }
    }
    else
    {
        s32 consumed = 0;

#ifdef SO3_FIELD_1070
        if (sprite_header == 0)
        {
            debug_report_error(2387, LIB_PARTICLE_OBJECT_FILE, 0x57, 0, 0, 0, 0);
            debug_show_errors(0);
        }

#endif
        s32 frame_count = sprite_header->frame_count;
        s32 loop_mode = sprite_header->loop_mode;
        s32 boundary_limit = (s32)end_limit;
        float frame_seconds = 1.0f / 60.0f;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (column_count == 1)
        {
            while (consumed < capacity && cursor < cell_limit)
            {
                u64 live = lib_take_next_bit(live_word, mask, word_index, words);
                LibSpriteMotion* motion;
                LibSpritePlayback* playback;
                s32 frame_index;

                if (live == 0)
                {
                    cursor++;
                    continue;
                }

                motion = lib_cell_sprite_motion(&cells[cursor]);
                playback = &motion->playback;

                if (end_condition == LIB_PARTICLE_END_SPRITE_LOOPS && boundary_limit < playback->boundary_count)
                {
                    lib_clear_live_cell(live_cells, cursor);
                    cursor++;
                    continue;
                }

                playback->remaining_time -= g_frame_seconds;
                frame_index = playback->frame_index;
                vu0_load_grid_frame_vectors(&motion->shape, &motion->rate);

                lib_step_sprite(playback, frame_index, frame_count, loop_mode, frame_seconds, sprite_frames);
                cursor++;
                ee_prefetch(&cells[cursor]);
                vu0_advance_grid_frame_vector();
                consumed += column_count;
                vu0_store_grid_frame_vector(&output->shape);
                output->shape.sprite.frame_index = frame_index;
                vu0_store_grid_frame_vector(&motion->shape);
                output += column_count;
            }
        }
        else
        {
            while (consumed < capacity && cursor < cell_limit)
            {
                u64 live = lib_take_next_bit(live_word, mask, word_index, words);
                LibSpriteMotion* motion;
                LibSpritePlayback* playback;
                LibParticleShape* previous;
                s32 frame_index;

                if (live == 0)
                {
                    cursor++;
                    continue;
                }

                motion = lib_cell_sprite_motion(&cells[cursor]);
                playback = &motion->playback;

                if (end_condition == LIB_PARTICLE_END_SPRITE_LOOPS && boundary_limit < playback->boundary_count)
                {
                    lib_clear_live_cell(live_cells, cursor);
                    cursor++;
                    continue;
                }

                playback->remaining_time -= g_frame_seconds;
                frame_index = playback->frame_index;
                previous = &trails[cursor * (column_count - 1)].shape;

                if (!keep_trail_shape)
                {
                    previous->packed = motion->shape.packed;
                }

                previous->sprite.frame_index = frame_index;
                vu0_load_grid_frame_vectors(&motion->shape, &motion->rate);

                lib_step_sprite(playback, frame_index, frame_count, loop_mode, frame_seconds, sprite_frames);
                cursor++;
                ee_prefetch(&cells[cursor]);
                vu0_advance_grid_frame_vector();
                consumed += column_count;
                vu0_store_grid_frame_vector(&output->shape);
                output->shape.sprite.frame_index = frame_index;
                vu0_store_grid_frame_vector(&motion->shape);
                output += column_count;
            }
        }
    }
}

/**
 * @brief Place a new particle's trail along the way it would have come.
 * @param cell The particle.
 * @param trail First element of its trail.
 * @param write_size Nonzero to give the elements the particle size.
 * @param velocity Movement per element, or null to put the whole trail at the particle.
 * @param angles Angles the particle circles at, or null when it doesn't circle.
 * @param radius Radius per axis of the circle.
 * @param angle_velocity Change of the angles per element.
 * @param radius_velocity Change of the radius per element.
 */
template <class Cell> void LibGridEmitter<Cell>::place_trail(LibParticleCell* cell, LibTrailElement* trail, bool write_size, const LibVector4* velocity,
                                       const LibVector4* angles, const LibVector4* radius, const LibVector4* angle_velocity,
                                       const LibVector4* radius_velocity)
{
    if (flight_emitter != 0)
    {
        static_cast<LibMovingCell*>(cell)->velocity.w = flight_emission_interval;
    }

    bool follow_color = false;

    if (trail_color_mode != LIB_TRAIL_COLOR_OWN && trail_color_mode != LIB_TRAIL_COLOR_OWN_FADING)
    {
        follow_color = true;
    }

    if (velocity != 0)
    {
        if (angles != 0)
        {
            // TODO: Only a second pointer to the cell gives the original code of the larger cells, and only the smallest
            // cell does without it. My guess is that they got here through a cast.
            const LibParticleCell* source_cell = cell;
            FieldVec4B position;
            FieldVec4B current_radius;
            FieldVec4B current_angles;
            LibVector4 second_trig;
            LibVector4 first_trig;
            s32 count = columns - 1;
            current_angles.set(*reinterpret_cast<const FieldVec4B*>(angles));
            current_radius.set(*reinterpret_cast<const FieldVec4B*>(radius));
            lib_compute_sine_cosine_pair(current_angles.x, &first_trig);
            lib_compute_sine_cosine_pair(current_angles.y, &second_trig);
            float previous_x = first_trig.z * (current_radius.x * second_trig.z);
            float previous_y = current_radius.y * first_trig.w;
            float previous_z = first_trig.z * (current_radius.z * second_trig.w);
            position.set((Cell::FEATURES == LIB_CELL_POSITION ? cell : source_cell)->get_position());
            position.w = 1.0f;

            for (s32 i = 0; i < count; i++)
            {
                current_angles.x -= angle_velocity->x;
                current_angles.y -= angle_velocity->y;
                current_radius.x -= radius_velocity->x;
                current_radius.y -= radius_velocity->y;
                current_radius.z -= radius_velocity->z;
                lib_compute_sine_cosine_pair(current_angles.x, &first_trig);
                lib_compute_sine_cosine_pair(current_angles.y, &second_trig);
                float x = first_trig.z * (current_radius.x * second_trig.z);
                position.x += x - previous_x;
                previous_x = x;
                float y = current_radius.y * first_trig.w;
                position.y += y - previous_y;
                previous_y = y;
                float z = first_trig.z * (current_radius.z * second_trig.w);
                position.z += z - previous_z;
                previous_z = z;
                position.x -= velocity->x;
                position.y -= velocity->y;
                position.z -= velocity->z;
                trail->position.set(position);

                if (follow_color)
                {
                    trail->color = (Cell::FEATURES == LIB_CELL_POSITION ? cell : source_cell)->color;
                }

                trail->shape.packed = 0;

                if (write_size)
                {
                    trail->shape.size = particle_size;
                }

                trail++;
            }
        }
        else
        {
            s32 count = columns - 1;
            FieldVec4B position;
            position.set(cell->get_position());

            for (s32 i = 0; i < count; i++)
            {
                position.x -= velocity->x;
                position.y -= velocity->y;
                position.z -= velocity->z;
                trail->position.set(position);

                if (follow_color)
                {
                    trail->color = cell->color;
                }

                trail->shape.packed = 0;

                if (write_size)
                {
                    trail->shape.size = particle_size;
                }

                trail++;
            }
        }
    }
    else
    {
        s32 count = columns - 1;

        for (s32 i = 0; i < count; i++)
        {
            trail->position.set(cell->get_position());

            if (follow_color)
            {
                trail->color = cell->color;
            }

            trail->shape.packed = 0;
            trail++;
        }
    }
}

/**
 * @brief Put a new particle's whole trail at one point.
 * @param cell The particle.
 * @param trail First element of its trail.
 * @param write_size Not used.
 * @param point The point, or null for the particle's position.
 */
template <class Cell> void LibGridEmitter<Cell>::collapse_trail(LibParticleCell* cell, LibTrailElement* trail, bool write_size, const LibVector4* point)
{
    if (flight_emitter != 0)
    {
        static_cast<LibMovingCell*>(cell)->velocity.w = flight_emission_interval;
    }

    bool follow_color = false;

    if (trail_color_mode != LIB_TRAIL_COLOR_OWN && trail_color_mode != LIB_TRAIL_COLOR_OWN_FADING)
    {
        follow_color = true;
    }

    s32 count = columns - 1;

    if (point == 0)
    {
        for (s32 i = 0; i < count; i++)
        {
            trail->position.set(cell->get_position());

            if (follow_color)
            {
                trail->color = cell->color;
            }

            trail->shape.packed = 0;
            trail++;
        }
    }
    else
    {
        for (s32 i = 0; i < count; i++)
        {
            trail->position.set(*reinterpret_cast<const FieldVec4B*>(point));

            if (follow_color)
            {
                trail->color = cell->color;
            }

            trail->shape.packed = 0;
            trail++;
        }
    }
}

/**
 * @brief Start new particles where a particle ends.
 * @param position Position of the particle.
 * @param velocity Velocity of the particle.
 * @param acceleration Acceleration of the particle.
 * @param color Colour of the particle, or null.
 */
template <class Cell> void LibGridEmitter<Cell>::emit_at_end(const LibVector4* position, const LibVector4* velocity,
                                       const LibVector4* acceleration, const LibVector4* color)
{
    LibVector4 transformed_position;
    LibVector4 transformed_velocity;
    LibVector4 transformed_acceleration;
    LibVector4 saved_state[2];
    const LibVector4* position_arg;
    const LibVector4* velocity_arg;
    const LibVector4* acceleration_arg;
    const LibVector4* color_arg;
    u8 flags = end_emission_flags;

    if (flags & LIB_EMISSION_POSITION)
    {
        vu0_transform_emission_point(transform_rows, position, &transformed_position);
        position_arg = &transformed_position;
    }
    else
    {
        position_arg = 0;
    }

    if (flags & LIB_EMISSION_VELOCITY)
    {
        vu0_transform_emission_direction(transform_rows, velocity, &transformed_velocity);
        velocity_arg = &transformed_velocity;
    }
    else
    {
        velocity_arg = 0;
    }

    if (flags & LIB_EMISSION_ACCELERATION)
    {
        vu0_transform_emission_direction(transform_rows, acceleration, &transformed_acceleration);
        acceleration_arg = &transformed_acceleration;
    }
    else
    {
        acceleration_arg = 0;
    }

    if (flags & LIB_EMISSION_COLOR)
    {
        color_arg = color;
    }
    else
    {
        color_arg = 0;
    }

    vu0_save_emission_state(saved_state);
    end_emitter->emit_entries(end_emission_count, position_arg, velocity_arg, acceleration_arg,
                                        color_arg, 0, 0, 0, 0, 0, 0);
    vu0_reset_emission_state();
    vu0_set_emission_delta(g_frame_seconds);
    vu0_restore_emission_state(saved_state);
}

/**
 * @brief Start new particles along the way of a particle and restart its emission timer.
 * @param position Position of the particle.
 * @param velocity Velocity of the particle; its w receives the time until the next emission.
 * @param acceleration Acceleration of the particle.
 * @param color Colour of the particle, or null.
 */
template <class Cell> void LibGridEmitter<Cell>::emit_in_flight(const LibVector4* position, LibVector4* velocity,
                                          const LibVector4* acceleration, const LibVector4* color)
{
    if (flight_emitter != 0)
    {
        LibVector4 transformed_position;
        LibVector4 transformed_velocity;
        LibVector4 transformed_acceleration;
        LibVector4 saved_state[2];
        const LibVector4* position_arg;
        const LibVector4* velocity_arg;
        const LibVector4* acceleration_arg;
        const LibVector4* color_arg;
        u8 flags = flight_emission_flags;

        if (flags & LIB_EMISSION_POSITION)
        {
            vu0_transform_emission_point(transform_rows, position, &transformed_position);
            position_arg = &transformed_position;
        }
        else
        {
            position_arg = 0;
        }

        if (flags & LIB_EMISSION_VELOCITY)
        {
            vu0_transform_emission_direction(transform_rows, velocity, &transformed_velocity);
            velocity_arg = &transformed_velocity;
            float scale = flight_emission_scale;
            transformed_velocity.x *= scale;
            transformed_velocity.y *= scale;
            transformed_velocity.z *= scale;
        }
        else
        {
            velocity_arg = 0;
        }

        if (flags & LIB_EMISSION_ACCELERATION)
        {
            vu0_transform_emission_direction(transform_rows, acceleration, &transformed_acceleration);
            acceleration_arg = &transformed_acceleration;
        }
        else
        {
            acceleration_arg = 0;
        }

        if (flags & LIB_EMISSION_COLOR)
        {
            color_arg = color;
        }
        else
        {
            color_arg = 0;
        }

        vu0_save_emission_state(saved_state);
        flight_emitter->emit_entries(flight_emission_count, position_arg, velocity_arg,
                                              acceleration_arg, color_arg, 0, 0, 0, 0, 0, 0);
        vu0_reset_emission_state();
        vu0_set_emission_delta(g_frame_seconds);
        vu0_restore_emission_state(saved_state);
        velocity->w = flight_emission_interval;
    }
}

#endif
