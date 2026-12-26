#ifndef SO3_OVERLAYS_3454_00_BATTLE_POOLS_H
#define SO3_OVERLAYS_3454_00_BATTLE_POOLS_H

#include "types.h"
#include "main/main.h"
#include "main/resident_data.h"
#include "overlays/lib/emission.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/3454-00/battle_allocation.h"
#include "overlays/3454-00/battle_checks.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/3454-00/battle_grid_bitset.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_vu0_steps.h"

class BattleActor;

/** First 0x40 bytes of a pool cell, with vtable D_16DCD8. */
class BattleParticleCell : public FieldGridElement
{
public:
    enum
    {
        FEATURES = 1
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

    u8 unk04[0xC];
    FieldVec4A position;
    FieldVec4A color;
    float age;
    float earlier_age;
    u8 is_drawn;
    u8 unk39[0x7];
};

/** 0x40-byte element of a pool's rows, with vtable D_16DD08. */
class BattleTrailPoint : public FieldGridElement
{
public:
    BattleTrailPoint();

    virtual ~BattleTrailPoint();

    /**
     * @brief Get the position.
     * @return The position itself.
     */
    FieldVec4A& get_position()
    {
        return position;
    }

    /**
     * @brief Get the color.
     * @return The color itself.
     */
    FieldVec4A& get_color()
    {
        return color;
    }

    /**
     * @brief Get the size.
     * @return The size itself.
     */
    FieldVec4A& get_size()
    {
        return size;
    }

    u8 unk04[0xC];
    FieldVec4A position;
    FieldVec4A color;
    FieldVec4A size;
};

#pragma push
#pragma inline_depth(7)
/** Particle cells with their trail points and the bit set of the cells in use; Cell is the class of the particles. */
template <class Cell> class BattlePool : public FieldGrid
{
public:
    /** @brief Start without memory for cells. */
    BattlePool();

    /** @brief Free the cells, their bit set and their trail points. */
    virtual ~BattlePool();

    /**
     * @brief Get a cell.
     * @param index Cell index.
     * @return The cell.
     */
    virtual void* row_at(s32 index)
    {
        return &cells[index];
    }

    /**
     * @brief Get one of the trail points of a cell.
     * @param row Cell index.
     * @param column Index of the point behind the cell itself.
     * @return The point.
     */
    virtual void* cell_at(s32 row, s32 column)
    {
        return &rows[row * (columns - 1) + column];
    }

    /**
     * @brief Get the bit set of the cells in use.
     * @return The bit set.
     */
    virtual FieldGridBitset* get_live_cells()
    {
        return (FieldGridBitset*)live_cells;
    }

    /**
     * @brief Get how many cells the pool has room for.
     * @return Cell count.
     */
    virtual s32 get_cell_count()
    {
        return cell_count;
    }

    /**
     * @brief Get how many points each cell has, with the cell itself.
     * @return Point count.
     */
    virtual s32 get_columns()
    {
        return columns;
    }

    /**
     * @brief Tell which features the cells have.
     * @return Feature bits.
     */
    virtual u32 feature_mask()
    {
        return Cell::FEATURES;
    }

    /**
     * @brief Get the particle size.
     * @return Particle size.
     */
    virtual float get_particle_size()
    {
        return 1.0f;
    }

    /**
     * @brief Make room for another number of cells and trail points. A single column needs no trail points.
     * @param new_cell_count Cell count.
     * @param new_columns Points per cell, with the cell itself.
     */
    virtual void resize(s32 new_cell_count, s32 new_columns)
    {
        cells = 0;
        rows = 0;
        delete[] cell_storage;
        cell_storage = BATTLE_NEW(236, D_3EA860) Cell[new_cell_count + 2];

        if (cell_storage == 0)
        {
            return;
        }

        delete live_cells;

        if (g_field_allocation_heap != 0)
        {
            void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
            live_cells = BATTLE_NEW(243, D_3EA860) BattleGridBitset(new_cell_count);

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
            live_cells = BATTLE_NEW(261, D_3EA860) BattleGridBitset(new_cell_count);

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
            delete[] row_storage;
            row_storage = BATTLE_NEW(278, D_3EA860) BattleTrailPoint[new_cell_count * (new_columns - 1) + 2];

            if (row_storage == 0)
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
            delete[] row_storage;
            row_storage = 0;
        }

        if (cell_storage != 0)
        {
            cells = cell_storage + 1;
        }

        if (row_storage != 0)
        {
            rows = row_storage + 1;
        }

        cell_count = new_cell_count;
        columns = new_columns;
        live_cells->clear();
    }

    virtual void func_slot5C() = 0;

    virtual u8 func_slot60() = 0;

    virtual void func_slot64() = 0;

    virtual void func_slot68() = 0;

    virtual s32 func_slot6C() = 0;

    virtual void func_slot70() = 0;

    virtual float func_slot74() = 0;

    virtual void func_slot78() = 0;

    virtual void func_slot7C(void* object) = 0;

    virtual s32 func_slot80() = 0;

    virtual void func_slot84() = 0;

    virtual void func_slot88() = 0;

    virtual void func_slot8C(void* object) = 0;

    virtual s32 func_slot90() = 0;

    virtual void func_slot94() = 0;

    virtual void func_slot98() = 0;

    virtual void func_slot9C() = 0;

    virtual void func_slotA0(void* value) = 0;

    virtual void func_slotA4(void* links) = 0;

    virtual s32 func_slotA8() = 0;

    virtual void func_slotAC(void* links) = 0;

    virtual s32 func_slotB0() = 0;

    /**
     * @brief Take the size of another grid and make room for as many cells.
     * @param source Grid to copy the size from.
     */
    virtual void copy_settings(const FieldGrid* source)
    {
        cell_count = source->cell_count;
        columns = source->columns;
        resize(cell_count, columns);
    }

    virtual void func_slotB8(float value) = 0;

    virtual float func_slotBC() = 0;

    /**
     * @brief Tell whether the pool has memory for its cells.
     * @return Whether it has.
     */
    virtual s32 has_cells()
    {
        return cells != 0;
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
    void resize_without_rows(s32 new_cell_count, s32 new_columns, const char* file, s32 cells_line, s32 heap_bits_line,
                             s32 bits_line)
#else
    void resize_without_rows(s32 new_cell_count, s32 new_columns)
#endif
    {
        cells = 0;
        rows = 0;
        delete[] cell_storage;
        cell_storage = BATTLE_NEW(cells_line, file) Cell[new_cell_count + 2];

        if (cell_storage == 0)
        {
            return;
        }

        delete live_cells;

        if (g_field_allocation_heap != 0)
        {
            void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
            live_cells = BATTLE_NEW(heap_bits_line, file) BattleGridBitset(new_cell_count);
            resident_exchange_allocation_heap(heap);
        }
        else
        {
            live_cells = BATTLE_NEW(bits_line, file) BattleGridBitset(new_cell_count);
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

        delete[] row_storage;
        row_storage = 0;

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
     * @param rows_line Source line that allocates the trail points.
     */
#ifdef SO3_BATTLE_3253
    void resize_with_full_rows(s32 new_cell_count, s32 new_columns, const char* file, s32 cells_line, s32 heap_bits_line,
                               s32 bits_line, s32 rows_line)
#else
    void resize_with_full_rows(s32 new_cell_count, s32 new_columns)
#endif
    {
        cells = 0;
        rows = 0;
        delete[] cell_storage;
        cell_storage = BATTLE_NEW(cells_line, file) Cell[new_cell_count + 2];

        if (cell_storage == 0)
        {
            return;
        }

        delete live_cells;

        if (g_field_allocation_heap != 0)
        {
            void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
            live_cells = BATTLE_NEW(heap_bits_line, file) BattleGridBitset(new_cell_count);
            resident_exchange_allocation_heap(heap);
        }
        else
        {
            live_cells = BATTLE_NEW(bits_line, file) BattleGridBitset(new_cell_count);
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

        delete[] row_storage;
        row_storage = BATTLE_NEW(rows_line, file) BattleTrailPoint[new_cell_count * new_columns + 2];

        if (row_storage == 0)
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

        if (row_storage != 0)
        {
            rows = row_storage + 1;
        }

        cell_count = new_cell_count;
        columns = new_columns;
        live_cells->clear();
    }

    Cell* cells;
    Cell* cell_storage;
    BattleGridBitset* live_cells;
    BattleTrailPoint* rows;
    BattleTrailPoint* row_storage;
};

template <class Cell> BattlePool<Cell>::~BattlePool()
{
    delete[] cell_storage;
    delete live_cells;
    delete[] row_storage;
}

template <class Cell> BattlePool<Cell>::BattlePool()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    live_cells = 0;
    rows = 0;
    row_storage = 0;
}
#pragma pop

#endif
