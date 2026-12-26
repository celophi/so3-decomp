#ifndef SO3_OVERLAYS_3454_00_BATTLE_PARTICLE_GRID_H
#define SO3_OVERLAYS_3454_00_BATTLE_PARTICLE_GRID_H

#include "types.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/3454-00/battle_model_settings.h"
#include "overlays/3454-00/battle_pools.h"

/** Point of a particle in the draw buffer. */
struct BattleParticleVertex
{
    FieldVec4A position;
    FieldVec4A color;
    FieldVec4A size;
};

/**
 * Grid of battle particles that an image model draws. It answers the grid questions that have the same answer for every
 * kind of particle and leaves out the features that the battle particles do not have.
 */
template <class Cell> class BattleParticleGrid : public BattlePool<Cell>, public BattleModelSettings
{
public:
    BattleParticleGrid()
    {
        cursor = 0;
    }

    virtual ~BattleParticleGrid()
    {
    }

    virtual s32 func_slot20(s32 index)
    {
        return 0;
    }

    /** @brief Do nothing. The grid needs no step after it was built again. */
    virtual void after_rebuild()
    {
    }

    /** @brief Do nothing. The cells have no settings of this kind. */
    virtual void func_slot40()
    {
    }

    /** @brief Do nothing. The cells have no settings of this kind. */
    virtual void func_slot44()
    {
    }

    /**
     * @brief Get the particle size, which is the same for all battle grids.
     * @return Particle size.
     */
    virtual float get_particle_size()
    {
        return 100.0f;
    }

    /**
     * @brief Do nothing. The particle size cannot be changed.
     * @param value Not used.
     */
    virtual void set_particle_size(float value)
    {
    }

    /**
     * @brief Do nothing. A plain grid has no frame animation.
     * @param header Not used.
     * @param records Not used.
     */
    virtual void bind_grid_frame_resource(FieldGridFrameHeader* header, FieldGridFrameRecord* records)
    {
    }

    /**
     * @brief Do nothing. A plain grid has no frame animation.
     * @param skip_playback Not used.
     */
    virtual void clear_grid_frame_resource(s32 skip_playback)
    {
    }

    virtual void func_slot5C()
    {
    }

    virtual u8 func_slot60()
    {
        return 0;
    }

    virtual void func_slot64()
    {
    }

    virtual void func_slot68()
    {
    }

    virtual s32 func_slot6C()
    {
        return 0;
    }

    virtual void func_slot70()
    {
    }

    virtual float func_slot74()
    {
        return 0.0f;
    }

    virtual void func_slot78()
    {
    }

    virtual void func_slot7C(void* object)
    {
    }

    virtual s32 func_slot80()
    {
        return 0;
    }

    virtual void func_slot84()
    {
    }

    virtual void func_slot88()
    {
    }

    virtual void func_slot8C(void* object)
    {
    }

    virtual s32 func_slot90()
    {
        return 0;
    }

    virtual void func_slot94()
    {
    }

    virtual void func_slot98()
    {
    }

    virtual void func_slot9C()
    {
    }

    virtual void func_slotA0(void* value)
    {
    }

    virtual void func_slotA4(void* links)
    {
    }

    virtual s32 func_slotA8()
    {
        return 0;
    }

    virtual void func_slotAC(void* links)
    {
    }

    virtual s32 func_slotB0()
    {
        return 0;
    }

    virtual void func_slotB8(float value)
    {
    }

    virtual float func_slotBC()
    {
        return 0.0f;
    }

    s32 cursor;
};

/** Grid whose cells play the frames of an image animation. */
template <class Cell> class BattleAnimatedParticleGrid : public BattleParticleGrid<Cell>
{
public:
    BattleAnimatedParticleGrid()
    {
        frame_header = 0;
        frame_records = 0;
        skip_frame_playback = 0;
    }

    virtual ~BattleAnimatedParticleGrid()
    {
    }

    /**
     * @brief Advance the animation of the next live cells and write their frames, without moving them while the game is paused.
     *
     * The frame time stays stopped when a paused grid has no animation.
     *
     * @param capacity Number of records that fit, counted in steps of the column count.
     * @param output FieldGridOutputRecord records, each cell written at the start of its row.
     * @param preserve_row_vector Nonzero to keep the vector of the first trail point.
     */
    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    /**
     * @brief Give the cells the frames of their animation. A single frame does not have to be played.
     * @param header Header of the animation.
     * @param records Frames of the animation.
     */
    virtual void bind_grid_frame_resource(FieldGridFrameHeader* header, FieldGridFrameRecord* records)
    {
        frame_header = header;
        frame_records = records;
        skip_frame_playback = frame_header->frame_count == 1;
    }

    /**
     * @brief Take the animation away.
     * @param skip_playback Nonzero to also stop playing frames.
     */
    virtual void clear_grid_frame_resource(s32 skip_playback)
    {
        frame_header = 0;
        frame_records = 0;

        if (skip_playback)
        {
            skip_frame_playback = 1;
        }
        else
        {
            skip_frame_playback = 0;
        }
    }

    FieldGridFrameHeader* frame_header;
    FieldGridFrameRecord* frame_records;
    u8 skip_frame_playback;
};

template <class Cell> void BattleAnimatedParticleGrid<Cell>::advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector)
{
    float saved_seconds = g_frame_seconds;

    if (has_missing_bits(g_battle->status->pause_flags, effect_pause_mask))
    {
        g_frame_seconds = 0.0f;
    }

    if (frame_header == 0)
    {
        return;
    }

    FieldGridOutputRecord* record = static_cast<FieldGridOutputRecord*>(output);
    s32 columns = this->columns;
    s32 index = this->cursor;
    s32 cell_count = this->cell_count;
    u64* words = live_cells->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index >> 6;
    u64 active_word = words[word_index++];

    if (skip_frame_playback != 0)
    {
        s32 consumed = 0;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cell_count)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &cells[index];
                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&cells[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cell_count)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &cells[index];

                if (rows != 0)
                {
                    FieldGridFrameVector* previous = &reinterpret_cast<FieldGridSubElementData*>(rows)[index * (columns - 1)].frame_vector;

                    if (preserve_row_vector == 0)
                    {
                        previous->packed = state->value.packed;
                    }

                    previous->components.frame_index = 0;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&cells[index]);
                vu0_mulx_w_vf1_vf0_vf0x();
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
    }
    else
    {
        s32 consumed = 0;
        s32 frame_count = frame_header->frame_count;
        s32 loop_mode = frame_header->loop_mode;
        float frame_seconds = 1.0f / 60.0f;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cell_count)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &cells[index];
                FieldGridFrameState* frame = &state->frame;
                frame->remaining_time -= g_frame_seconds;
                s32 frame_index = frame->frame_index;
                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                        case FIELD_GRID_FRAME_WRAP:
                            frame_index = 0;
                            break;

                        case FIELD_GRID_FRAME_PING_PONG:
                            frame->reverse = 1;
                            frame_index--;
                            break;

                        case FIELD_GRID_FRAME_HOLD_LAST:
                            frame_index--;
                            break;
                        }

                        frame->boundary_count++;
                    }
                    else if (frame_index < 0)
                    {
                        frame->reverse = 0;
                        frame_index = 0;
                        frame->boundary_count++;
                    }

                    frame->frame_index = frame_index;
                    frame->remaining_time += frame_seconds * frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&cells[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                record->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cell_count)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &cells[index];
                FieldGridFrameState* frame = &state->frame;
                frame->remaining_time -= g_frame_seconds;
                s32 frame_index = frame->frame_index;

                if (rows != 0)
                {
                    FieldGridFrameVector* previous = &reinterpret_cast<FieldGridSubElementData*>(rows)[index * (columns - 1)].frame_vector;

                    if (preserve_row_vector == 0)
                    {
                        previous->packed = state->value.packed;
                    }

                    previous->components.frame_index = frame_index;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                        case FIELD_GRID_FRAME_WRAP:
                            frame_index = 0;
                            break;

                        case FIELD_GRID_FRAME_PING_PONG:
                            frame->reverse = 1;
                            frame_index--;
                            break;

                        case FIELD_GRID_FRAME_HOLD_LAST:
                            frame_index--;
                            break;
                        }

                        frame->boundary_count++;
                    }
                    else if (frame_index < 0)
                    {
                        frame->reverse = 0;
                        frame_index = 0;
                        frame->boundary_count++;
                    }

                    frame->frame_index = frame_index;
                    frame->remaining_time += frame_seconds * frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&cells[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                record->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
    }

    g_frame_seconds = saved_seconds;
}

#endif
