#include "overlays/lib/particle_steps.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/ground.h"

LibSceneStillStrip::~LibSceneStillStrip()
{
}

/**
 * @brief Write the next live cells, one after the other.
 * @param capacity Room in the batch, in vertices.
 * @param vertices Vertices of the batch.
 * @return Vertices written, counting whole trails.
 */
s32 LibSceneStillStrip::fill_batch(s32 capacity, void* vertices)
{
    LibParticleVertex* vertex = static_cast<LibParticleVertex*>(vertices);
    s32 written = 0;

    while (written < capacity && cursor < cell_count)
    {
        if (!lib_cell_is_live(live_cells, cursor))
        {
            cursor++;
            continue;
        }

        LibParticleCell* cell = &cells[cursor];
        vertex->position.set(cell->position);
        vu0_load_vf1(&vertex->position);
        const FieldVec4A& color = cell->color;
        vertex->color = color;
        vu0_extend_bounds_vf1();
        cursor++;
        vertex++;
        written += columns;
    }

    return written;
}

/**
 * @brief Test whether a particle has sunk into the ground.
 * @param transform Transform of the particle's grid.
 * @param position Particle position.
 * @param color Particle color; unused.
 * @param travel Way the particle came in this step; unused.
 * @param limit End limit of the grid. Only 0 asks for the test.
 * @return Whether the particle is below the ground, or true for any other limit.
 */
bool LibGridCollider::collide(const LibVector4* transform, const LibVector4* position, const void* color,
                              const void* travel, float limit)
{
    if (limit == 0.0f)
    {
        unsigned __int128 saved[7];
        FieldVec4B world;

        vu0_save_particle_registers(saved);
        vu0_apply_matrix(reinterpret_cast<const LibMatrix44Value*>(transform), position, &world);
        bool below_ground = g_particle_grid_ground->ground_height_at(&world, 0) < world.y;
        vu0_restore_particle_registers(saved);
        return below_ground;
    }

    return true;
}

LibSceneScriptedSprites::~LibSceneScriptedSprites()
{
}

/**
 * @brief Animate the next live sprites that aren't paused and write their shapes. Every sprite's loop count is kept in
 *        its position's fourth word, where the script reads it.
 * @param capacity Room in the batch, in vertices.
 * @param vertices Vertices of the batch; every sprite starts a row of the grid's columns.
 * @param keep_trail_shape Whether to leave the size of the newest trail element alone.
 */
void LibSceneScriptedSprites::advance_sprites(s32 capacity, void* vertices, bool keep_trail_shape)
{
    LibParticleVertex* output = static_cast<LibParticleVertex*>(vertices);
    s32 column_count = columns;
    s32 cursor = this->cursor;
    s32 cell_limit = cell_count;
    u64* words = live_cells->bits;
    u64 mask = (u64)1 << (cursor & 63);
    s32 word_index = cursor / 64;
    u64 live_word = words[word_index++];
    s32 consumed = 0;
    LibImageEntry* header = sprite_header;
    float frame_seconds = 1.0f / 60.0f;
    float delta = g_frame_seconds;
    s32 frame_count = header->frame_count;
    s32 loop_mode = header->loop_mode;
    vu0_set_grid_frame_delta(delta);

    if (column_count == 1)
    {
        while (consumed < capacity && cursor < cell_limit)
        {
            u64 live = live_word & mask;
            LibScriptedSpriteCell* cell;
            LibSpritePlayback* playback;
            s32 frame_index;
            FieldVec4B* position;
            LibParticleShape* shape;

            mask <<= 1;

            if (mask == 0)
            {
                mask = 1;
                live_word = words[word_index++];
            }

            if (live == 0)
            {
                cursor++;
                continue;
            }

            cell = &cells[cursor];
            playback = &cell->playback;

            if (!(cell->flags & LIB_PARTICLE_SPRITE_PAUSED))
            {
                playback->remaining_time -= delta;
            }

            shape = &cell->shape;
            frame_index = playback->frame_index;
            position = &cell->position;
            vu0_load_grid_frame_vectors(shape, &cell->rate);

            while (playback->remaining_time <= 0.0f)
            {
                s32 step = playback->reverse != 0 ? -1 : 1;
                playback->remaining_time += frame_seconds * sprite_frames[frame_index].duration_frames;
                frame_index += step;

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
            }

            cursor++;
            *reinterpret_cast<s32*>(&position->w) = playback->boundary_count;
            ee_prefetch(&cells[cursor]);
            vu0_advance_grid_frame_vector();
            consumed += column_count;
            vu0_store_grid_frame_vector(&output->shape);
            output->shape.sprite.frame_index = frame_index;
            vu0_store_grid_frame_vector(shape);
            output += column_count;
        }
    }
    else
    {
        while (consumed < capacity && cursor < cell_limit)
        {
            u64 live = live_word & mask;
            LibScriptedSpriteCell* cell;
            LibSpritePlayback* playback;
            s32 frame_index;
            FieldVec4B* position;
            LibParticleShape* shape;
            LibParticleShape* previous;

            mask <<= 1;

            if (mask == 0)
            {
                mask = 1;
                live_word = words[word_index++];
            }

            if (live == 0)
            {
                cursor++;
                continue;
            }

            cell = &cells[cursor];
            playback = &cell->playback;

            if (!(cell->flags & LIB_PARTICLE_SPRITE_PAUSED))
            {
                playback->remaining_time -= delta;
            }

            frame_index = playback->frame_index;
            previous = &trails[cursor * (column_count - 1)].shape;
            position = &cell->position;
            shape = &cell->shape;

            if (!keep_trail_shape)
            {
                previous->packed = shape->packed;
            }

            previous->sprite.frame_index = frame_index;
            vu0_load_grid_frame_vectors(shape, &cell->rate);

            while (playback->remaining_time <= 0.0f)
            {
                s32 step = playback->reverse != 0 ? -1 : 1;
                playback->remaining_time += frame_seconds * sprite_frames[frame_index].duration_frames;
                frame_index += step;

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
            }

            cursor++;
            *reinterpret_cast<s32*>(&position->w) = playback->boundary_count;
            ee_prefetch(&cells[cursor]);
            vu0_advance_grid_frame_vector();
            consumed += column_count;
            vu0_store_grid_frame_vector(&output->shape);
            output->shape.sprite.frame_index = frame_index;
            vu0_store_grid_frame_vector(shape);
            output += column_count;
        }
    }
}

/**
 * @brief Clear a new sprite's loop count, start its script and place its trail along the way it would have come.
 * @param cell New sprite.
 * @param trail First element of its trail.
 * @param write_size Whether to write the trail's sizes too.
 * @param velocity Velocity.
 * @param angles Swirl angles, or null.
 * @param radius Swirl radius, or null.
 * @param angle_velocity Speed of the swirl angles, or null.
 * @param radius_velocity Speed of the swirl radius, or null.
 */
void LibSceneScriptedSprites::place_trail(LibParticleCell* cell, LibTrailElement* trail, bool write_size,
                                          const LibVector4* velocity, const LibVector4* angles,
                                          const LibVector4* radius, const LibVector4* angle_velocity,
                                          const LibVector4* radius_velocity)
{
    *reinterpret_cast<s32*>(&cell->position.w) = 0;
    LibScriptedParticles<LibScriptedSpriteCell>::place_trail(cell, trail, write_size, velocity, angles, radius,
                                                             angle_velocity, radius_velocity);
}

/**
 * @brief Clear a new sprite's loop count, start its script and put its whole trail at one point.
 * @param cell New sprite.
 * @param trail First element of its trail.
 * @param write_size Whether to write the trail's sizes too.
 * @param point The point.
 */
void LibSceneScriptedSprites::collapse_trail(LibParticleCell* cell, LibTrailElement* trail, bool write_size,
                                             const LibVector4* point)
{
    *reinterpret_cast<s32*>(&cell->position.w) = 0;
    LibScriptedParticles<LibScriptedSpriteCell>::collapse_trail(cell, trail, write_size, point);
}
