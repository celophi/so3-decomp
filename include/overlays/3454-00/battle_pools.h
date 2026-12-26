#ifndef SO3_OVERLAYS_3454_00_BATTLE_POOLS_H
#define SO3_OVERLAYS_3454_00_BATTLE_POOLS_H

#include "types.h"
#include "main/main.h"
#include "main/resident_data.h"
#include "overlays/lib/emission.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/3454-00/battle_checks.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_vu0_steps.h"
#include "overlays/3454-00/battle_tail_line.h"
#ifdef SO3_BATTLE_3253
#include "overlays/3253-00/battle_debug.h"
#endif

/** Bit set of a pool's live cells, with vtable D_15D3A0 after its data. */
class BattleGridBitset
{
public:
    /** @brief Start empty, with no words. */
    BattleGridBitset() : bits(0), borrowed(0)
    {
    }

    /**
     * @brief Allocate word storage for a bit count.
     * @param count Number of bits.
     */
    BattleGridBitset(u32 count)
    {
        bits = 0;
        borrowed = 0;
        resize(count);
    }

    /**
     * @brief Replace the word storage with room for a bit count.
     * @param count Number of bits.
     */
    void resize(u32 count)
    {
        if (!borrowed)
        {
            delete[] bits;
        }

        this->count = count;
        words = (count + 63) >> 6;
#ifdef SO3_BATTLE_3253
        bits = new (52, D_3E08B8) u64[words];
#else
        bits = new (0) u64[words];
#endif
        borrowed = 0;
    }

    /**
     * @brief Clear one bit.
     * @param index Bit to clear.
     */
    void clear_bit(s32 index)
    {
        u32 word = (u32)index >> 6;
        u32 bit = index & 63;
        bits[word] &= ~((u64)1 << bit);
    }

    /** @brief Clear every word. */
    void clear()
    {
        s32 total = words;

        for (s32 i = 0; i < total; i++)
        {
            bits[i] = 0;
        }
    }

    s32 count;
    s32 words;
    u64* bits;
    bool borrowed;

    /** @brief Free the words unless they're borrowed. */
    virtual ~BattleGridBitset();
};

/** First 0x40 bytes of a pool cell, with vtable D_16DCD8. */
class BattlePoolCellBase : public FieldGridElement
{
public:
    BattlePoolCellBase()
    {
        unk30 = 0;
        unk34 = 0;
        unk38 = 0;
    }

    virtual ~BattlePoolCellBase()
    {
    }

    u8 unk04[0x2C];
    s32 unk30;
    s32 unk34;
    u8 unk38;
    u8 unk39[0x7];
};

/** 0x40-byte element of a pool's rows, with vtable D_16DD08. */
class BattlePoolRowElement : public FieldGridElement
{
public:
    BattlePoolRowElement();

    virtual ~BattlePoolRowElement();

    u8 unk04[0x3C];
};

/** 0xF0-byte pool cell, with vtable D_16DCC8. */
class BattlePoolCell16DCC8 : public BattlePoolCellBase, public FieldGridFrameMotion
{
public:
    BattlePoolCell16DCC8();

    virtual ~BattlePoolCell16DCC8();

    u8 unk70[0x80];
};

/** 0xC0-byte pool cell, with vtable D_16D478. */
class BattlePoolCell3A5B50 : public BattlePoolCellBase, public FieldGridFrameMotion
{
public:
    BattlePoolCell3A5B50();

    virtual ~BattlePoolCell3A5B50();

    u8 unk70[0x50];
};

/** 0xC0-byte pool cell, with vtable D_16CD28. */
class BattlePoolCell3B8FD0 : public BattlePoolCellBase, public FieldGridFrameMotion
{
public:
    BattlePoolCell3B8FD0();

    virtual ~BattlePoolCell3B8FD0();

    u8 unk70[0x50];
};

/** 0x80-byte pool cell owning the object at unk70, with vtable D_16CB48. */
class BattlePoolCell3BE550 : public BattlePoolCellBase, public FieldGridFrameMotion
{
public:
    BattlePoolCell3BE550();

    virtual ~BattlePoolCell3BE550();

    BattleTailLineSource* unk70;
    u8 unk74[0xC];
};

/** 0x80-byte record that a pool cell gives back when it is destroyed. */
struct BattlePoolRecord39C2C0
{
    u8 unk00[0x78];
    s32 unk78;
    s8 unk7c;
    u8 unk7d[0x3];
};

/** 0xE0-byte pool cell, with vtable D_16E5B0. */
class BattlePoolCell3D64E0 : public BattlePoolCellBase
{
public:
    BattlePoolCell3D64E0()
    {
        unk40 = 0;
        unkc8 = -1;
        unkd8 = 0;
    }

    /** @brief Give the record at unkc8 back. */
    virtual ~BattlePoolCell3D64E0();

    s32 unk40;
    u8 unk44[0x84];
    s32 unkc8;
    u8 unkcc[0xC];
    u8 unkd8;
    u8 unkd9[0x7];
};

/** 0x110-byte pool cell, with vtable D_1703D0. */
class BattlePoolCell3D5120 : public BattlePoolCell3D64E0
{
public:
    BattlePoolCell3D5120();

    virtual ~BattlePoolCell3D5120();

    u8 unke0[0x30];
};

/** 0x90-byte pool cell, with vtable D_1703C0. */
class BattlePoolCell3D58C0 : public BattlePoolCellBase
{
public:
    BattlePoolCell3D58C0()
    {
    }

    virtual ~BattlePoolCell3D58C0()
    {
    }

    u8 unk40[0x50];
};

/** 0xC0-byte pool cell, with vtable D_1703B0. */
class BattlePoolCell3D5FE0 : public BattlePoolCell3D58C0
{
public:
    BattlePoolCell3D5FE0();

    virtual ~BattlePoolCell3D5FE0();

    u8 unk90[0x30];
};

/** Storage every battle particle pool shares; Cell is the pool's own cell class. */
template <class Cell> struct BattlePool
{
    u8 unk00[0xC];
    s32 cell_count;
    s32 columns;
    Cell* cells;
    Cell* cell_storage;
    BattleGridBitset* live_cells;
    BattlePoolRowElement* rows;
    BattlePoolRowElement* row_storage;
};

/**
 * @brief Reallocate a pool's cells and bit set for a new size; the pool has no rows.
 * @param pool Pool to resize.
 * @param cell_count Cell count.
 * @param columns Column count to record.
 */
template <class Cell> inline void resize_pool_cells(BattlePool<Cell>* pool, s32 cell_count, s32 columns)
{
    pool->cells = 0;
    pool->rows = 0;
    delete[] pool->cell_storage;
    pool->cell_storage = new (0) Cell[cell_count + 2];

    if (pool->cell_storage == 0)
    {
        return;
    }

    delete pool->live_cells;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        pool->live_cells = new (0) BattleGridBitset(cell_count);
        resident_exchange_allocation_heap(heap);
    }
    else
    {
        pool->live_cells = new (0) BattleGridBitset(cell_count);
    }

    if (pool->live_cells == 0)
    {
        delete[] pool->cell_storage;
        pool->cell_storage = 0;
        return;
    }

    if (pool->live_cells->bits == 0)
    {
        delete[] pool->cell_storage;
        pool->cell_storage = 0;
        delete pool->live_cells;
        pool->live_cells = 0;
        return;
    }

    delete[] pool->row_storage;
    pool->row_storage = 0;

    if (pool->cell_storage != 0)
    {
        pool->cells = pool->cell_storage + 1;
    }

    pool->cell_count = cell_count;
    pool->columns = columns;
    pool->live_cells->clear();
}

/**
 * @brief Reallocate a pool's cells, bit set and rows for a new size; every cell gets a full row.
 * @param pool Pool to resize.
 * @param cell_count Cell count.
 * @param columns Row elements per cell.
 */
template <class Cell> inline void resize_pool_full_rows(BattlePool<Cell>* pool, s32 cell_count, s32 columns)
{
    pool->cells = 0;
    pool->rows = 0;
    delete[] pool->cell_storage;
    pool->cell_storage = new (0) Cell[cell_count + 2];

    if (pool->cell_storage == 0)
    {
        return;
    }

    delete pool->live_cells;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        pool->live_cells = new (0) BattleGridBitset(cell_count);
        resident_exchange_allocation_heap(heap);
    }
    else
    {
        pool->live_cells = new (0) BattleGridBitset(cell_count);
    }

    if (pool->live_cells == 0)
    {
        delete[] pool->cell_storage;
        pool->cell_storage = 0;
        return;
    }

    if (pool->live_cells->bits == 0)
    {
        delete[] pool->cell_storage;
        pool->cell_storage = 0;
        delete pool->live_cells;
        pool->live_cells = 0;
        return;
    }

    delete[] pool->row_storage;
    pool->row_storage = new (0) BattlePoolRowElement[cell_count * columns + 2];

    if (pool->row_storage == 0)
    {
        delete[] pool->cell_storage;
        pool->cell_storage = 0;
        delete pool->live_cells;
        pool->live_cells = 0;
        return;
    }

    if (pool->cell_storage != 0)
    {
        pool->cells = pool->cell_storage + 1;
    }

    if (pool->row_storage != 0)
    {
        pool->rows = pool->row_storage + 1;
    }

    pool->cell_count = cell_count;
    pool->columns = columns;
    pool->live_cells->clear();
}

/**
 * @brief Reallocate a pool's cells, bit set and rows for a new size; a single column needs no rows.
 * @param pool Pool to resize.
 * @param cell_count Cell count.
 * @param columns Row elements per cell plus one.
 */
template <class Cell> inline void resize_pool(BattlePool<Cell>* pool, s32 cell_count, s32 columns)
{
    pool->cells = 0;
    pool->rows = 0;
    delete[] pool->cell_storage;
    pool->cell_storage = new (0) Cell[cell_count + 2];

    if (pool->cell_storage == 0)
    {
        return;
    }

    delete pool->live_cells;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        pool->live_cells = new (0) BattleGridBitset(cell_count);

        if (pool->live_cells == 0)
        {
            delete[] pool->cell_storage;
            pool->cell_storage = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (pool->live_cells->bits == 0)
        {
            delete[] pool->cell_storage;
            pool->cell_storage = 0;
            delete pool->live_cells;
            pool->live_cells = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        pool->live_cells = new (0) BattleGridBitset(cell_count);

        if (pool->live_cells == 0)
        {
            delete[] pool->cell_storage;
            pool->cell_storage = 0;
            return;
        }

        if (pool->live_cells->bits == 0)
        {
            delete[] pool->cell_storage;
            pool->cell_storage = 0;
            delete pool->live_cells;
            pool->live_cells = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] pool->row_storage;
        pool->row_storage = new (0) BattlePoolRowElement[cell_count * (columns - 1) + 2];

        if (pool->row_storage == 0)
        {
            delete[] pool->cell_storage;
            pool->cell_storage = 0;
            delete pool->live_cells;
            pool->live_cells = 0;
            return;
        }
    }
    else
    {
        delete[] pool->row_storage;
        pool->row_storage = 0;
    }

    if (pool->cell_storage != 0)
    {
        pool->cells = pool->cell_storage + 1;
    }

    if (pool->row_storage != 0)
    {
        pool->rows = pool->row_storage + 1;
    }

    pool->cell_count = cell_count;
    pool->columns = columns;
    pool->live_cells->clear();
}

/** Pool whose cells play a frame animation. */
template <class Cell> struct BattleAnimatedPool
{
    u8 unk00[0xC];
    s32 cell_count;
    s32 columns;
    Cell* cells;
    Cell* cell_storage;
    BattleGridBitset* live_cells;
    BattlePoolRowElement* sub_elements;
    BattlePoolRowElement* row_storage;
    u8 unk28[0x14];
    u8 pause_mask;
    u8 unk3d[0x7];
    s32 cursor;
    FieldGridFrameHeader* frame_header;
    FieldGridFrameRecord* frame_records;
    u8 skip_frame_playback;
};

/**
 * @brief Advance a pool's live cells into an output batch, without moving them while the pool's group is paused. The
 *        frame time stays stopped when a paused pool has no animation.
 * @param pool Pool to advance.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldGridOutputRecord records, each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to keep the first row element's vector.
 */
template <class Cell> inline void advance_battle_pool(BattleAnimatedPool<Cell>* pool, s32 capacity, void* output, s32 preserve_row_vector)
{
    float saved_seconds = g_frame_seconds;

    if (has_missing_bits(g_battle->status->pause_flags, pool->pause_mask))
    {
        g_frame_seconds = 0.0f;
    }

    if (pool->frame_header == 0)
    {
        return;
    }

    FieldGridOutputRecord* record = static_cast<FieldGridOutputRecord*>(output);
    s32 columns = pool->columns;
    s32 index = pool->cursor;
    s32 cell_count = pool->cell_count;
    u64* words = pool->live_cells->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index >> 6;
    u64 active_word = words[word_index++];

    if (pool->skip_frame_playback != 0)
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

                FieldGridFrameMotion* state = &pool->cells[index];
                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&pool->cells[index]);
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

                FieldGridFrameMotion* state = &pool->cells[index];

                if (pool->sub_elements != 0)
                {
                    FieldGridFrameVector* previous = &reinterpret_cast<FieldGridSubElementData*>(pool->sub_elements)[index * (columns - 1)].frame_vector;

                    if (preserve_row_vector == 0)
                    {
                        previous->packed = state->value.packed;
                    }

                    previous->components.frame_index = 0;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&pool->cells[index]);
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
        s32 frame_count = pool->frame_header->frame_count;
        s32 loop_mode = pool->frame_header->loop_mode;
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

                FieldGridFrameMotion* state = &pool->cells[index];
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
                    frame->remaining_time += frame_seconds * pool->frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&pool->cells[index]);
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

                FieldGridFrameMotion* state = &pool->cells[index];
                FieldGridFrameState* frame = &state->frame;
                frame->remaining_time -= g_frame_seconds;
                s32 frame_index = frame->frame_index;

                if (pool->sub_elements != 0)
                {
                    FieldGridFrameVector* previous = &reinterpret_cast<FieldGridSubElementData*>(pool->sub_elements)[index * (columns - 1)].frame_vector;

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
                    frame->remaining_time += frame_seconds * pool->frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&pool->cells[index]);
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
