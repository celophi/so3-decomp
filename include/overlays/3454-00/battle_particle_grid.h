#ifndef SO3_OVERLAYS_3454_00_BATTLE_PARTICLE_GRID_H
#define SO3_OVERLAYS_3454_00_BATTLE_PARTICLE_GRID_H

#include "types.h"
#include "main/resident_data.h"
#include "overlays/3454-00/battle_allocation.h"
#ifdef SO3_BATTLE_3253
#include "overlays/3253-00/battle_debug.h"
#endif
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/lib/particle_grid.h"
#include "overlays/lib/particle_grid_methods.h"
#include "overlays/1067-00/ParticleManager.h"
#include "overlays/3454-00/battle_checks.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/3454-00/battle_model_settings.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_vu0_steps.h"

/** Particle of a battle effect. */
class BattleParticleCell : public LibParticleCell
{
public:
    enum
    {
        FEATURES = LIB_CELL_POSITION
    };

    BattleParticleCell()
    {
        age = 0.0f;
        earlier_age = 0.0f;
        is_drawn = 0;
    }

    virtual ~BattleParticleCell()
    {
    }

    float age;
    float earlier_age;
    u8 is_drawn;
    u8 unk39[0x7];
};

/**
 * Particles that a battle effect moves itself. The settings of the particles in scene files, such as trails and emitters,
 * have no meaning for them.
 */
template <class Cell> class BattleParticleGrid : public LibCellGrid<Cell>, public BattleModelSettings
{
public:
    BattleParticleGrid()
    {
        cursor = 0;
    }

    virtual ~BattleParticleGrid()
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

    /** @brief Get the color mode of no trails. */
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

    /**
     * @brief Make room for another number of cells without trail points.
     * @param new_cell_count Cell count.
     * @param new_columns Points per cell to remember.
     * @param file Source file of the allocations, in the debug build.
     * @param cells_line Source line that allocates the cells.
     * @param heap_bits_line Source line that allocates the bit set from the field heap.
     * @param bits_line Source line that allocates the bit set from the default heap.
     */
#ifdef SO3_BATTLE_3253
    void resize_without_trails(s32 new_cell_count, s32 new_columns, const char* file, s32 cells_line, s32 heap_bits_line,
                             s32 bits_line)
#else
    void resize_without_trails(s32 new_cell_count, s32 new_columns)
#endif
    {
        cells = 0;
        trails = 0;
        delete[] cell_storage;
        cell_storage = LIB_NEW(cells_line, file) Cell[new_cell_count + 2];

        if (cell_storage == 0)
        {
            return;
        }

        delete live_cells;

        if (g_field_allocation_heap != 0)
        {
            void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
            live_cells = LIB_NEW(heap_bits_line, file) LibGridBitset(new_cell_count);
            resident_exchange_allocation_heap(heap);
        }
        else
        {
            live_cells = LIB_NEW(bits_line, file) LibGridBitset(new_cell_count);
        }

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

        delete[] trail_storage;
        trail_storage = 0;

        if (cell_storage != 0)
        {
            cells = cell_storage + 1;
        }

        cell_count = new_cell_count;
        columns = new_columns;
        live_cells->clear();
    }

    /**
     * @brief Make room for another number of cells. Every cell gets as many trail points as there are columns.
     * @param new_cell_count Cell count.
     * @param new_columns Trail points per cell.
     * @param file Source file of the allocations, in the debug build.
     * @param cells_line Source line that allocates the cells.
     * @param heap_bits_line Source line that allocates the bit set from the field heap.
     * @param bits_line Source line that allocates the bit set from the default heap.
     * @param trails_line Source line that allocates the trail points.
     */
#ifdef SO3_BATTLE_3253
    void resize_with_full_trails(s32 new_cell_count, s32 new_columns, const char* file, s32 cells_line, s32 heap_bits_line,
                               s32 bits_line, s32 trails_line)
#else
    void resize_with_full_trails(s32 new_cell_count, s32 new_columns)
#endif
    {
        cells = 0;
        trails = 0;
        delete[] cell_storage;
        cell_storage = LIB_NEW(cells_line, file) Cell[new_cell_count + 2];

        if (cell_storage == 0)
        {
            return;
        }

        delete live_cells;

        if (g_field_allocation_heap != 0)
        {
            void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
            live_cells = LIB_NEW(heap_bits_line, file) LibGridBitset(new_cell_count);
            resident_exchange_allocation_heap(heap);
        }
        else
        {
            live_cells = LIB_NEW(bits_line, file) LibGridBitset(new_cell_count);
        }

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

        delete[] trail_storage;
        trail_storage = LIB_NEW(trails_line, file) LibTrailElement[new_cell_count * new_columns + 2];

        if (trail_storage == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete live_cells;
            live_cells = 0;
            return;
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

    s32 cursor;
};

/** Grid whose cells play the frames of an image animation. */
template <class Cell> class BattleAnimatedParticleGrid : public BattleParticleGrid<Cell>
{
public:
    BattleAnimatedParticleGrid()
    {
        sprite_header = 0;
        sprite_frames = 0;
        skip_playback = 0;
    }

    virtual ~BattleAnimatedParticleGrid()
    {
    }

    /**
     * @brief Advance the animation of the next live cells and write their frames, without moving them while the game is paused.
     *
     * The frame time stays stopped when a paused grid has no animation.
     *
     * @param capacity Number of vertices that fit.
     * @param vertices First vertex; every cell starts a row of the grid's columns.
     * @param keep_trail_shape Whether to leave the shape of the newest trail element alone.
     */
    virtual void advance_sprites(s32 capacity, void* vertices, bool keep_trail_shape);

    /**
     * @brief Give the cells the frames of their animation. A single frame does not have to be played.
     * @param header Header of the animation.
     * @param frames Images of the animation.
     */
    virtual void bind_sprite(LibImageEntry* header, LibSpriteFrame* frames)
    {
        sprite_header = header;
        sprite_frames = frames;
        skip_playback = sprite_header->frame_count == 1;
    }

    /**
     * @brief Take the animation away.
     * @param stop_playback Nonzero to also stop playing frames.
     */
    virtual void clear_sprite(s32 stop_playback)
    {
        sprite_header = 0;
        sprite_frames = 0;

        if (stop_playback)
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

template <class Cell> void BattleAnimatedParticleGrid<Cell>::advance_sprites(s32 capacity, void* vertices, bool keep_trail_shape)
{
    float saved_seconds = g_frame_seconds;

    if (has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        g_frame_seconds = 0.0f;
    }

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
    s32 word_index = index >> 6;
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

                LibSpriteMotion* motion = &cells[index];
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

                LibSpriteMotion* motion = &cells[index];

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
                vu0_mulx_w_vf1_vf0_vf0x();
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

                LibSpriteMotion* motion = &cells[index];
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

                LibSpriteMotion* motion = &cells[index];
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

    g_frame_seconds = saved_seconds;
}

#endif
