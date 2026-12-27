#ifndef SO3_OVERLAYS_1067_00_EFFECT_GRIDS_H
#define SO3_OVERLAYS_1067_00_EFFECT_GRIDS_H

#include "types.h"
#include "ee.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/particle_grid.h"
#include "overlays/lib/particle_grid_methods.h"

/** LibParticleVertex with plain vectors; y and z of the size are the width and the height. */
struct FieldParticleOutput
{
    FieldVec4B position;
    FieldVec4B color;
    FieldVec4B size;
};

/**
 * Particles that a field effect moves itself. The settings of the particles in scene files, such as trails and emitters,
 * have no meaning for them.
 */
template <class Cell> class FieldEffectGrid : public LibCellGrid<Cell>
{
public:
    FieldEffectGrid()
    {
        cursor = 0;
    }

    virtual ~FieldEffectGrid()
    {
    }

    /** @brief Get no sprite motion. */
    virtual LibSpriteMotion* get_sprite_motion(s32 index)
    {
        return 0;
    }

    /** @brief Do nothing: nothing has to happen after a rebuild. */
    virtual void after_rebuild()
    {
    }

    /** @brief Do nothing: these particles have no trails. */
    virtual void place_trail(LibParticleCell* cell, LibTrailElement* trail, bool write_size, const LibVector4* velocity,
                             const LibVector4* angles, const LibVector4* radius, const LibVector4* angle_velocity,
                             const LibVector4* radius_velocity)
    {
    }

    /** @brief Do nothing: these particles have no trails. */
    virtual void collapse_trail(LibParticleCell* cell, LibTrailElement* trail, bool write_size, const LibVector4* point)
    {
    }

    /** @brief Get how far the particles reach past their positions. */
    virtual float get_particle_size()
    {
        return 100.0f;
    }

    /** @brief Do nothing: the size is fixed. */
    virtual void set_particle_size(float value)
    {
    }

    /** @brief Do nothing: these particles play no images. */
    virtual void bind_sprite(LibImageEntry* header, LibSpriteFrame* frames)
    {
    }

    /** @brief Do nothing: these particles play no images. */
    virtual void clear_sprite(s32 skip_playback)
    {
    }

    /** @brief Do nothing: these particles have no trails. */
    virtual void set_trail_color_mode(u8 mode)
    {
    }

    /** @brief Get the colour mode of no trails. */
    virtual u8 get_trail_color_mode()
    {
        return 0;
    }

    /** @brief Do nothing: these particles have no trails. */
    virtual void set_trail_alpha_step(float value)
    {
    }

    /** @brief Do nothing: these particles have no trails. */
    virtual void set_trail_mode(u8 mode)
    {
    }

    /** @brief Get the size mode of no trails. */
    virtual u8 get_trail_mode()
    {
        return 0;
    }

    /** @brief Do nothing: these particles have no trails. */
    virtual void set_trail_scale(float value)
    {
    }

    /** @brief Get the size change of no trails. */
    virtual float get_trail_scale()
    {
        return 0.0f;
    }

    /** @brief Do nothing: these particles have no trails. */
    virtual void set_trail_spacing(float value)
    {
    }

    /** @brief Do nothing: these particles emit nothing. */
    virtual void set_end_emitter(LibParticleEmitter* emitter)
    {
    }

    /** @brief Get no emitter. */
    virtual LibParticleEmitter* get_end_emitter()
    {
        return 0;
    }

    /** @brief Do nothing: these particles emit nothing. */
    virtual void set_end_emission_count(u8 count)
    {
    }

    /** @brief Do nothing: these particles emit nothing. */
    virtual void set_end_emission_flags(u8 flags)
    {
    }

    /** @brief Do nothing: these particles emit nothing. */
    virtual void set_flight_emitter(LibParticleEmitter* emitter)
    {
    }

    /** @brief Get no emitter. */
    virtual LibParticleEmitter* get_flight_emitter()
    {
        return 0;
    }

    /** @brief Do nothing: these particles emit nothing. */
    virtual void set_flight_emission_count(u8 count)
    {
    }

    /** @brief Do nothing: these particles emit nothing. */
    virtual void set_flight_emission_interval(float value)
    {
    }

    /** @brief Do nothing: these particles emit nothing. */
    virtual void set_flight_emission_scale(float value)
    {
    }

    /** @brief Do nothing: these particles emit nothing. */
    virtual void set_flight_emission_flags(u8 flags)
    {
    }

    /** @brief Do nothing: these particles aren't pushed. */
    virtual void set_lights(LibLightPointerList* lights)
    {
    }

    /** @brief Get no lights. */
    virtual LibLightPointerList* get_lights()
    {
        return 0;
    }

    /** @brief Do nothing: these particles don't bounce. */
    virtual void set_colliders(LibColliderList* colliders)
    {
    }

    /** @brief Get no colliders. */
    virtual LibColliderList* get_colliders()
    {
        return 0;
    }

    /** @brief Do nothing: the particles end by themselves. */
    virtual void set_end_limit(float value)
    {
    }

    /** @brief Get the limit of no end condition. */
    virtual float get_end_limit()
    {
        return 0.0f;
    }

    s32 cursor;
};

/** Particles of a field effect that play the images of a sprite. */
template <class Cell> class FieldSpriteEffectGrid : public FieldEffectGrid<Cell>
{
public:
    /** @brief Start without a sprite. */
    FieldSpriteEffectGrid()
    {
        sprite_header = 0;
        sprite_frames = 0;
        skip_playback = 0;
    }

    virtual ~FieldSpriteEffectGrid()
    {
    }

    /** @brief Animate the sprites of the next live cells and write their shapes. */
    virtual void advance_sprites(s32 capacity, void* vertices, bool keep_trail_shape);

    /** @brief Animate the particles with an image. A single image isn't played. */
    virtual void bind_sprite(LibImageEntry* header, LibSpriteFrame* frames)
    {
        sprite_header = header;
        sprite_frames = frames;

        if (sprite_header->frame_count == 1)
        {
            skip_playback = 1;
        }
        else
        {
            skip_playback = 0;
        }
    }

    LibImageEntry* sprite_header;
    LibSpriteFrame* sprite_frames;
    u8 skip_playback;
};

/**
 * @brief Animate the sprites of the next live cells and write their shapes.
 * @param capacity Number of vertices that fit.
 * @param vertices First vertex; every cell starts a row of the grid's columns.
 * @param keep_trail_shape Whether to leave the shape of the newest trail element alone.
 */
// TODO: The casts to LibSpriteMotion have to be C casts. The cells of the capture smoke have no sprite, and the game
// takes the start of the cell for one there.
template <class Cell> void FieldSpriteEffectGrid<Cell>::advance_sprites(s32 capacity, void* vertices, bool keep_trail_shape)
{
    if (sprite_header == 0)
    {
        return;
    }

    LibParticleVertex* output = static_cast<LibParticleVertex*>(vertices);
    s32 columns = this->columns;
    s32 index = this->cursor;
    s32 cell_count = this->cell_count;
    const u64* words = live_cells->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 live_word = words[word_index++];

    if (skip_playback != 0)
    {
        s32 consumed = 0;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cell_count)
            {
                u64 live = lib_take_next_bit(live_word, mask, word_index, words);

                if (live == 0)
                {
                    index++;
                    continue;
                }

                LibSpriteMotion* motion = (LibSpriteMotion*)&cells[index];
                vu0_load_grid_frame_vectors(&motion->shape, &motion->rate);
                index++;
                ee_prefetch(&cells[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&output->shape);
                vu0_store_grid_frame_vector(&motion->shape);
                output += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cell_count)
            {
                u64 live = lib_take_next_bit(live_word, mask, word_index, words);

                if (live == 0)
                {
                    index++;
                    continue;
                }

                LibSpriteMotion* motion = (LibSpriteMotion*)&cells[index];

                if (trails != 0)
                {
                    LibParticleShape* previous = &trails[index * (columns - 1)].shape;

                    if (!keep_trail_shape)
                    {
                        previous->packed = motion->shape.packed;
                    }

                    previous->sprite.frame_index = 0;
                }

                vu0_load_grid_frame_vectors(&motion->shape, &motion->rate);
                index++;
                ee_prefetch(&cells[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&output->shape);
                vu0_store_grid_frame_vector(&motion->shape);
                output += columns;
            }
        }
    }
    else
    {
        s32 consumed = 0;
        s32 frame_count = sprite_header->frame_count;
        s32 loop_mode = sprite_header->loop_mode;
        float frame_seconds = 1.0f / 60.0f;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cell_count)
            {
                u64 live = lib_take_next_bit(live_word, mask, word_index, words);

                if (live == 0)
                {
                    index++;
                    continue;
                }

                LibSpriteMotion* motion = (LibSpriteMotion*)&cells[index];
                LibSpritePlayback* playback = &motion->playback;
                playback->remaining_time -= g_frame_seconds;
                s32 frame_index = playback->frame_index;
                vu0_load_grid_frame_vectors(&motion->shape, &motion->rate);

                lib_step_sprite(playback, frame_index, frame_count, loop_mode, frame_seconds, sprite_frames);

                index++;
                ee_prefetch(&cells[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&output->shape);
                output->shape.sprite.frame_index = frame_index;
                vu0_store_grid_frame_vector(&motion->shape);
                output += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cell_count)
            {
                u64 live = lib_take_next_bit(live_word, mask, word_index, words);

                if (live == 0)
                {
                    index++;
                    continue;
                }

                LibSpriteMotion* motion = (LibSpriteMotion*)&cells[index];
                LibSpritePlayback* playback = &motion->playback;
                playback->remaining_time -= g_frame_seconds;
                s32 frame_index = playback->frame_index;

                if (trails != 0)
                {
                    LibParticleShape* previous = &trails[index * (columns - 1)].shape;

                    if (!keep_trail_shape)
                    {
                        previous->packed = motion->shape.packed;
                    }

                    previous->sprite.frame_index = frame_index;
                }

                vu0_load_grid_frame_vectors(&motion->shape, &motion->rate);

                lib_step_sprite(playback, frame_index, frame_count, loop_mode, frame_seconds, sprite_frames);

                index++;
                ee_prefetch(&cells[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&output->shape);
                output->shape.sprite.frame_index = frame_index;
                vu0_store_grid_frame_vector(&motion->shape);
                output += columns;
            }
        }
    }
}

#endif
