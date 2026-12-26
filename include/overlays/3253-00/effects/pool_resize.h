#ifndef SO3_OVERLAYS_3253_00_EFFECTS_POOL_RESIZE_H
#define SO3_OVERLAYS_3253_00_EFFECTS_POOL_RESIZE_H

#include "types.h"
#include "main/main.h"
#include "main/resident_data.h"
#include "overlays/3253-00/battle_debug.h"
#include "overlays/3454-00/battle_pools.h"

/**
 * @brief Reallocate a pool's cells and bit set for a new size; the pool has no rows.
 * @param pool Pool to resize.
 * @param cell_count Cell count.
 * @param columns Column count to record.
 * @param file Source file of the allocations.
 * @param cells_line Source line that allocates the cells.
 * @param heap_bits_line Source line that allocates the bit set from the field heap.
 * @param bits_line Source line that allocates the bit set from the default heap.
 */
template <class Cell> inline void resize_pool_cells(BattlePool<Cell>* pool, s32 cell_count, s32 columns, const char* file, s32 cells_line,
                                                    s32 heap_bits_line, s32 bits_line)
{
    pool->cells = 0;
    pool->rows = 0;
    delete[] pool->cell_storage;
    pool->cell_storage = new (cells_line, file) Cell[cell_count + 2];

    if (pool->cell_storage == 0)
    {
        return;
    }

    delete pool->live_cells;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        pool->live_cells = new (heap_bits_line, file) BattleGridBitset(cell_count);
        resident_exchange_allocation_heap(heap);
    }
    else
    {
        pool->live_cells = new (bits_line, file) BattleGridBitset(cell_count);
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
 * @param file Source file of the allocations.
 * @param cells_line Source line that allocates the cells.
 * @param heap_bits_line Source line that allocates the bit set from the field heap.
 * @param bits_line Source line that allocates the bit set from the default heap.
 * @param rows_line Source line that allocates the rows.
 */
template <class Cell> inline void resize_pool_full_rows(BattlePool<Cell>* pool, s32 cell_count, s32 columns, const char* file, s32 cells_line,
                                                        s32 heap_bits_line, s32 bits_line, s32 rows_line)
{
    pool->cells = 0;
    pool->rows = 0;
    delete[] pool->cell_storage;
    pool->cell_storage = new (cells_line, file) Cell[cell_count + 2];

    if (pool->cell_storage == 0)
    {
        return;
    }

    delete pool->live_cells;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        pool->live_cells = new (heap_bits_line, file) BattleGridBitset(cell_count);
        resident_exchange_allocation_heap(heap);
    }
    else
    {
        pool->live_cells = new (bits_line, file) BattleGridBitset(cell_count);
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
    pool->row_storage = new (rows_line, file) BattlePoolRowElement[cell_count * columns + 2];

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
 * @param file Source file of the allocations.
 * @param cells_line Source line that allocates the cells.
 * @param heap_bits_line Source line that allocates the bit set from the field heap.
 * @param bits_line Source line that allocates the bit set from the default heap.
 * @param rows_line Source line that allocates the rows.
 */
template <class Cell> inline void resize_pool(BattlePool<Cell>* pool, s32 cell_count, s32 columns, const char* file, s32 cells_line,
                                              s32 heap_bits_line, s32 bits_line, s32 rows_line)
{
    pool->cells = 0;
    pool->rows = 0;
    delete[] pool->cell_storage;
    pool->cell_storage = new (cells_line, file) Cell[cell_count + 2];

    if (pool->cell_storage == 0)
    {
        return;
    }

    delete pool->live_cells;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        pool->live_cells = new (heap_bits_line, file) BattleGridBitset(cell_count);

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
        pool->live_cells = new (bits_line, file) BattleGridBitset(cell_count);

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
        pool->row_storage = new (rows_line, file) BattlePoolRowElement[cell_count * (columns - 1) + 2];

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

#endif
