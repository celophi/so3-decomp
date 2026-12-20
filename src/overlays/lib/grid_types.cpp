#include "include_asm.h"
#include "overlays/lib/particle_grid.h"
#include "overlays/lib/grid_types.h"
#include "overlays/lib/particle_step.h"
#include "ee.h"
#include "vu0.h"
#include "main/resident_data.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/row_fill.h"
#include "overlays/lib/particle_history.h"
#include "overlays/lib/grid_frame.h"
#include "overlays/lib/grid_frame_vu0.h"

/** @brief Start with no storage. */
LibGrid120::LibGrid120()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    active = 0;
    rows = 0;
    row_storage = 0;
}

void* func_0047DE50(void* object, s32 index)
{
    SingleIndexTableAddressOwnertext_0047AE20* receiver = (SingleIndexTableAddressOwnertext_0047AE20*)object;
    return receiver->base14 + index * 288;
}

void* func_0047DE70(void* object, s32 row, s32 column)
{
    TwoIndexTableAddressOwnertext_0047AE20* receiver = (TwoIndexTableAddressOwnertext_0047AE20*)object;
    return &receiver->entries[row * (receiver->count - 1) + column];
}

/** Return the word at receiver offset 0x1C. */
u32 func_0047DE90(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk1c;
}

/** Return the word at receiver offset 0xC. */
u32 func_0047DEA0(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk0c;
}

/** Return the word at receiver offset 0x10. */
u32 func_0047DEB0(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk10;
}

s32 func_0047DEC0(void* object)
{
    return 47;
}

s32 func_0047DED0(void* receiver)
{
    WordNonzeroOwnertext_0047AE20* object = (WordNonzeroOwnertext_0047AE20*)receiver;
    return object->unk14 != 0;
}

/** @brief Start with no storage. */
LibClass1775B0::LibClass1775B0()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    active = 0;
    rows = 0;
    row_storage = 0;
}

typedef struct MappedEntry0047DF40
{
    u8 unk00[0xF0];
} MappedEntry0047DF40;

typedef struct MappedOwner0047DF40
{
    u8 unk00[0x14];
    MappedEntry0047DF40* entries;
} MappedOwner0047DF40;

/**
 * @brief Return the address of an indexed 0xF0-byte record.
 * @param object Owner whose record table is at offset 0x14.
 * @param index Record index.
 * @return The record address.
 */
void* func_0047DF40(const void* object, s32 index)
{
    const MappedOwner0047DF40* owner = (const MappedOwner0047DF40*)object;
    return &owner->entries[index];
}

void* func_0047DF60(void* object, s32 row, s32 column)
{
    TwoIndexTableAddressOwnertext_0047AE20* receiver = (TwoIndexTableAddressOwnertext_0047AE20*)object;
    return &receiver->entries[row * (receiver->count - 1) + column];
}

/** Return the word at receiver offset 0x1C. */
u32 func_0047DF80(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk1c;
}

/** Return the word at receiver offset 0xC. */
u32 func_0047DF90(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk0c;
}

/** Return the word at receiver offset 0x10. */
u32 func_0047DFA0(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk10;
}

s32 func_0047DFB0(void* object)
{
    return 15;
}

s32 func_0047DFC0(void* receiver)
{
    WordNonzeroOwnertext_0047AE20* object = (WordNonzeroOwnertext_0047AE20*)receiver;
    return object->unk14 != 0;
}

/** @brief Start with no storage. */
LibGridB0::LibGridB0()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    active = 0;
    rows = 0;
    row_storage = 0;
}

typedef struct MappedEntry0047E030
{
    u8 unk00[0xB0];
} MappedEntry0047E030;

typedef struct MappedOwner0047E030
{
    u8 unk00[0x14];
    MappedEntry0047E030* entries;
} MappedOwner0047E030;

/**
 * @brief Return the address of an indexed 0xB0-byte record.
 * @param object Owner whose record table is at offset 0x14.
 * @param index Record index.
 * @return The record address.
 */
void* func_0047E030(const void* object, s32 index)
{
    const MappedOwner0047E030* owner = (const MappedOwner0047E030*)object;
    return &owner->entries[index];
}

void* func_0047E050(void* object, s32 row, s32 column)
{
    TwoIndexTableAddressOwnertext_0047AE20* receiver = (TwoIndexTableAddressOwnertext_0047AE20*)object;
    return &receiver->entries[row * (receiver->count - 1) + column];
}

/** Return the word at receiver offset 0x1C. */
u32 func_0047E070(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk1c;
}

/** Return the word at receiver offset 0xC. */
u32 func_0047E080(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk0c;
}

/** Return the word at receiver offset 0x10. */
u32 func_0047E090(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk10;
}

s32 func_0047E0A0(void* object)
{
    return 39;
}

s32 func_0047E0B0(void* receiver)
{
    WordNonzeroOwnertext_0047AE20* object = (WordNonzeroOwnertext_0047AE20*)receiver;
    return object->unk14 != 0;
}

/** @brief Start with no storage. */
LibClass177410::LibClass177410()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    active = 0;
    rows = 0;
    row_storage = 0;
}

typedef struct MappedEntry0047E120
{
    u8 unk00[0x80];
} MappedEntry0047E120;

typedef struct MappedOwner0047E120
{
    u8 unk00[0x14];
    MappedEntry0047E120* entries;
} MappedOwner0047E120;

/**
 * @brief Return the address of an indexed 0x80-byte record.
 * @param object Owner whose record table is at offset 0x14.
 * @param index Record index.
 * @return The record address.
 */
void* func_0047E120(const void* object, s32 index)
{
    const MappedOwner0047E120* owner = (const MappedOwner0047E120*)object;
    return &owner->entries[index];
}

void* func_0047E130(void* object, s32 row, s32 column)
{
    TwoIndexTableAddressOwnertext_0047AE20* receiver = (TwoIndexTableAddressOwnertext_0047AE20*)object;
    return &receiver->entries[row * (receiver->count - 1) + column];
}

/** Return the word at receiver offset 0x1C. */
u32 func_0047E150(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk1c;
}

/** Return the word at receiver offset 0xC. */
u32 func_0047E160(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk0c;
}

/** Return the word at receiver offset 0x10. */
u32 func_0047E170(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk10;
}

s32 func_0047E180(void* object)
{
    return 7;
}

s32 func_0047E190(void* receiver)
{
    WordNonzeroOwnertext_0047AE20* object = (WordNonzeroOwnertext_0047AE20*)receiver;
    return object->unk14 != 0;
}

/** @brief Start with no storage. */
LibGrid90::LibGrid90()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    active = 0;
    rows = 0;
    row_storage = 0;
}

void* func_0047E200(void* object, s32 index)
{
    SingleIndexTableAddressOwnertext_0047AE20* receiver = (SingleIndexTableAddressOwnertext_0047AE20*)object;
    return receiver->base14 + index * 144;
}

void* func_0047E220(void* object, s32 row, s32 column)
{
    TwoIndexTableAddressOwnertext_0047AE20* receiver = (TwoIndexTableAddressOwnertext_0047AE20*)object;
    return &receiver->entries[row * (receiver->count - 1) + column];
}

/** Return the word at receiver offset 0x1C. */
u32 func_0047E240(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk1c;
}

/** Return the word at receiver offset 0xC. */
u32 func_0047E250(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk0c;
}

/** Return the word at receiver offset 0x10. */
u32 func_0047E260(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk10;
}

s32 func_0047E270(void* object)
{
    return 35;
}

s32 func_0047E280(void* receiver)
{
    WordNonzeroOwnertext_0047AE20* object = (WordNonzeroOwnertext_0047AE20*)receiver;
    return object->unk14 != 0;
}

/** @brief Start with no storage. */
LibClass177270::LibClass177270()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    active = 0;
    rows = 0;
    row_storage = 0;
}

void* func_0047E2F0(void* object, s32 index)
{
    SingleIndexTableAddressOwnertext_0047AE20* receiver = (SingleIndexTableAddressOwnertext_0047AE20*)object;
    return receiver->base14 + index * 96;
}

void* func_0047E310(void* object, s32 row, s32 column)
{
    TwoIndexTableAddressOwnertext_0047AE20* receiver = (TwoIndexTableAddressOwnertext_0047AE20*)object;
    return &receiver->entries[row * (receiver->count - 1) + column];
}

/** Return the word at receiver offset 0x1C. */
u32 func_0047E330(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk1c;
}

/** Return the word at receiver offset 0xC. */
u32 func_0047E340(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk0c;
}

/** Return the word at receiver offset 0x10. */
u32 func_0047E350(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk10;
}

s32 func_0047E360(void* object)
{
    return 3;
}

s32 func_0047E370(void* receiver)
{
    WordNonzeroOwnertext_0047AE20* object = (WordNonzeroOwnertext_0047AE20*)receiver;
    return object->unk14 != 0;
}

/** @brief Start with no storage. */
LibGrid60::LibGrid60()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    active = 0;
    rows = 0;
    row_storage = 0;
}

void* func_0047E3E0(void* object, s32 index)
{
    SingleIndexTableAddressOwnertext_0047AE20* receiver = (SingleIndexTableAddressOwnertext_0047AE20*)object;
    return receiver->base14 + index * 96;
}

void* func_0047E400(void* object, s32 row, s32 column)
{
    TwoIndexTableAddressOwnertext_0047AE20* receiver = (TwoIndexTableAddressOwnertext_0047AE20*)object;
    return &receiver->entries[row * (receiver->count - 1) + column];
}

/** Return the word at receiver offset 0x1C. */
u32 func_0047E420(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk1c;
}

/** Return the word at receiver offset 0xC. */
u32 func_0047E430(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk0c;
}

/** Return the word at receiver offset 0x10. */
u32 func_0047E440(const void* object)
{
    const WordGetterOwnertext_0047AE20* receiver = (const WordGetterOwnertext_0047AE20*)object;
    return receiver->unk10;
}

s32 func_0047E450(void* object)
{
    return 33;
}

s32 func_0047E460(void* receiver)
{
    WordNonzeroOwnertext_0047AE20* object = (WordNonzeroOwnertext_0047AE20*)receiver;
    return object->unk14 != 0;
}

/** @brief Start with no storage. */
LibClass173E70::LibClass173E70()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    active = 0;
    rows = 0;
    row_storage = 0;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param new_cell_count Cell count.
 * @param new_columns Secondary elements per cell plus one.
 */
void LibGrid60::resize(s32 new_cell_count, s32 new_columns)
{
    cells = 0;
    rows = 0;
    delete[] cell_storage;
    cell_storage = new (0) LibGridCell60[new_cell_count + 2];

    if (cell_storage == 0)
    {
        return;
    }

    delete active;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        active = new (0) LibGridBitset(new_cell_count);

        if (active == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (active->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        active = new (0) LibGridBitset(new_cell_count);

        if (active == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            return;
        }

        if (active->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            return;
        }
    }

    if (new_columns > 1)
    {
        delete[] row_storage;
        row_storage = new (0) LibGridRowElement[new_cell_count * (new_columns - 1) + 2];

        if (row_storage == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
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
    active->clear();
}

/** @brief Construct the cell. */
LibGridCell60::LibGridCell60()
{
}

/** @brief Destroy the cell. */
LibGridCell60::~LibGridCell60()
{
}

/** @brief Release the cells, the bit set and the secondary elements. */
LibGrid60::~LibGrid60()
{
    delete[] cell_storage;
    delete active;
    delete[] row_storage;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param new_cell_count Cell count.
 * @param new_columns Secondary elements per cell plus one.
 */
void LibClass177270::resize(s32 new_cell_count, s32 new_columns)
{
    cells = 0;
    rows = 0;
    delete[] cell_storage;
    cell_storage = new (0) LibCommonGridCell[new_cell_count + 2];

    if (cell_storage == 0)
    {
        return;
    }

    delete active;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        active = new (0) LibGridBitset(new_cell_count);

        if (active == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (active->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        active = new (0) LibGridBitset(new_cell_count);

        if (active == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            return;
        }

        if (active->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            return;
        }
    }

    if (new_columns > 1)
    {
        delete[] row_storage;
        row_storage = new (0) LibGridRowElement[new_cell_count * (new_columns - 1) + 2];

        if (row_storage == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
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
    active->clear();
}

/** @brief Release the cells, the bit set and the secondary elements. */
LibClass177270::~LibClass177270()
{
    delete[] cell_storage;
    delete active;
    delete[] row_storage;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param new_cell_count Cell count.
 * @param new_columns Secondary elements per cell plus one.
 */
void LibGrid90::resize(s32 new_cell_count, s32 new_columns)
{
    cells = 0;
    rows = 0;
    delete[] cell_storage;
    cell_storage = new (0) LibGridCell90[new_cell_count + 2];

    if (cell_storage == 0)
    {
        return;
    }

    delete active;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        active = new (0) LibGridBitset(new_cell_count);

        if (active == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (active->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        active = new (0) LibGridBitset(new_cell_count);

        if (active == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            return;
        }

        if (active->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            return;
        }
    }

    if (new_columns > 1)
    {
        delete[] row_storage;
        row_storage = new (0) LibGridRowElement[new_cell_count * (new_columns - 1) + 2];

        if (row_storage == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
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
    active->clear();
}

/** @brief Construct the cell. */
LibGridCell90::LibGridCell90()
{
}

/** @brief Destroy the cell. */
LibGridCell90::~LibGridCell90()
{
}

/** @brief Release the cells, the bit set and the secondary elements. */
LibGrid90::~LibGrid90()
{
    delete[] cell_storage;
    delete active;
    delete[] row_storage;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param new_cell_count Cell count.
 * @param new_columns Secondary elements per cell plus one.
 */
void LibClass177410::resize(s32 new_cell_count, s32 new_columns)
{
    cells = 0;
    rows = 0;
    delete[] cell_storage;
    cell_storage = new (0) LibGridFadingCell[new_cell_count + 2];

    if (cell_storage == 0)
    {
        return;
    }

    delete active;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        active = new (0) LibGridBitset(new_cell_count);

        if (active == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (active->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        active = new (0) LibGridBitset(new_cell_count);

        if (active == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            return;
        }

        if (active->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            return;
        }
    }

    if (new_columns > 1)
    {
        delete[] row_storage;
        row_storage = new (0) LibGridRowElement[new_cell_count * (new_columns - 1) + 2];

        if (row_storage == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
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
    active->clear();
}

/** @brief Release the cells, the bit set and the secondary elements. */
LibClass177410::~LibClass177410()
{
    delete[] cell_storage;
    delete active;
    delete[] row_storage;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param new_cell_count Cell count.
 * @param new_columns Secondary elements per cell plus one.
 */
void LibGridB0::resize(s32 new_cell_count, s32 new_columns)
{
    cells = 0;
    rows = 0;
    delete[] cell_storage;
    cell_storage = new (0) LibGridCellB0[new_cell_count + 2];

    if (cell_storage == 0)
    {
        return;
    }

    delete active;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        active = new (0) LibGridBitset(new_cell_count);

        if (active == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (active->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        active = new (0) LibGridBitset(new_cell_count);

        if (active == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            return;
        }

        if (active->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            return;
        }
    }

    if (new_columns > 1)
    {
        delete[] row_storage;
        row_storage = new (0) LibGridRowElement[new_cell_count * (new_columns - 1) + 2];

        if (row_storage == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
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
    active->clear();
}

/** @brief Construct the cell. */
LibGridCellB0::LibGridCellB0()
{
}

/** @brief Destroy the cell. */
LibGridCellB0::~LibGridCellB0()
{
}

/** @brief Release the cells, the bit set and the secondary elements. */
LibGridB0::~LibGridB0()
{
    delete[] cell_storage;
    delete active;
    delete[] row_storage;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param new_cell_count Cell count.
 * @param new_columns Secondary elements per cell plus one.
 */
void LibClass1775B0::resize(s32 new_cell_count, s32 new_columns)
{
    cells = 0;
    rows = 0;
    delete[] cell_storage;
    cell_storage = new (0) LibGridSwirlCell[new_cell_count + 2];

    if (cell_storage == 0)
    {
        return;
    }

    delete active;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        active = new (0) LibGridBitset(new_cell_count);

        if (active == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (active->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        active = new (0) LibGridBitset(new_cell_count);

        if (active == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            return;
        }

        if (active->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            return;
        }
    }

    if (new_columns > 1)
    {
        delete[] row_storage;
        row_storage = new (0) LibGridRowElement[new_cell_count * (new_columns - 1) + 2];

        if (row_storage == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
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
    active->clear();
}

/** @brief Release the cells, the bit set and the secondary elements. */
LibClass1775B0::~LibClass1775B0()
{
    delete[] cell_storage;
    delete active;
    delete[] row_storage;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param new_cell_count Cell count.
 * @param new_columns Secondary elements per cell plus one.
 */
void LibGrid120::resize(s32 new_cell_count, s32 new_columns)
{
    cells = 0;
    rows = 0;
    delete[] cell_storage;
    cell_storage = new (0) LibGridCell120[new_cell_count + 2];

    if (cell_storage == 0)
    {
        return;
    }

    delete active;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        active = new (0) LibGridBitset(new_cell_count);

        if (active == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (active->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        active = new (0) LibGridBitset(new_cell_count);

        if (active == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            return;
        }

        if (active->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            return;
        }
    }

    if (new_columns > 1)
    {
        delete[] row_storage;
        row_storage = new (0) LibGridRowElement[new_cell_count * (new_columns - 1) + 2];

        if (row_storage == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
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
    active->clear();
}

/** @brief Construct the cell. */
LibGridCell120::LibGridCell120()
{
}

/** @brief Destroy the cell. */
LibGridCell120::~LibGridCell120()
{
}

/** @brief Release the cells, the bit set and the secondary elements. */
LibGrid120::~LibGrid120()
{
    delete[] cell_storage;
    delete active;
    delete[] row_storage;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param new_cell_count Cell count.
 * @param new_columns Secondary elements per cell plus one.
 */
void LibGrid140::resize(s32 new_cell_count, s32 new_columns)
{
    cells = 0;
    rows = 0;
    delete[] cell_storage;
    cell_storage = new (0) LibGridCell140[new_cell_count + 2];

    if (cell_storage == 0)
    {
        return;
    }

    delete active;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        active = new (0) LibGridBitset(new_cell_count);

        if (active == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (active->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        active = new (0) LibGridBitset(new_cell_count);

        if (active == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            return;
        }

        if (active->bits == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
            return;
        }
    }

    if (new_columns > 1)
    {
        delete[] row_storage;
        row_storage = new (0) LibGridRowElement[new_cell_count * (new_columns - 1) + 2];

        if (row_storage == 0)
        {
            delete[] cell_storage;
            cell_storage = 0;
            delete active;
            active = 0;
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
    active->clear();
}
