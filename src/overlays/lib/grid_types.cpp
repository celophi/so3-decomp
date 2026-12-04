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
LibClass177680::LibClass177680()
{
    unk04 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1c = 0;
    unk20 = 0;
    unk24 = 0;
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
    unk04 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1c = 0;
    unk20 = 0;
    unk24 = 0;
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
extern "C" void* func_0047DF40(const void* object, s32 index)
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
LibClass1774E0::LibClass1774E0()
{
    unk04 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1c = 0;
    unk20 = 0;
    unk24 = 0;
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
extern "C" void* func_0047E030(const void* object, s32 index)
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
    unk04 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1c = 0;
    unk20 = 0;
    unk24 = 0;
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
extern "C" void* func_0047E120(const void* object, s32 index)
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
LibClass177340::LibClass177340()
{
    unk04 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1c = 0;
    unk20 = 0;
    unk24 = 0;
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
    unk04 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1c = 0;
    unk20 = 0;
    unk24 = 0;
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
LibClass1771A0::LibClass1771A0()
{
    unk04 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1c = 0;
    unk20 = 0;
    unk24 = 0;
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
    unk04 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1c = 0;
    unk20 = 0;
    unk24 = 0;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void LibClass1771A0::resize(s32 rows, s32 columns)
{
    unk14 = 0;
    unk20 = 0;
    delete[] unk18;
    unk18 = new (0) LibClass177188[rows + 2];

    if (unk18 == 0)
    {
        return;
    }

    delete unk1c;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        unk1c = new (0) LibGridBitset(rows);

        if (unk1c == 0)
        {
            delete[] unk18;
            unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (unk1c->bits == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1c;
            unk1c = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        unk1c = new (0) LibGridBitset(rows);

        if (unk1c == 0)
        {
            delete[] unk18;
            unk18 = 0;
            return;
        }

        if (unk1c->bits == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1c;
            unk1c = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] unk24;
        unk24 = new (0) LibClass173F38[rows * (columns - 1) + 2];

        if (unk24 == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1c;
            unk1c = 0;
            return;
        }
    }
    else
    {
        delete[] unk24;
        unk24 = 0;
    }

    if (unk18 != 0)
    {
        unk14 = unk18 + 1;
    }

    if (unk24 != 0)
    {
        unk20 = unk24 + 1;
    }

    unk0c = rows;
    unk10 = columns;
    unk1c->clear();
}

/** @brief Construct the cell. */
LibClass177188::LibClass177188()
{
}

/** @brief Destroy the cell. */
LibClass177188::~LibClass177188()
{
}

/** @brief Release the cells, the bit set and the secondary elements. */
LibClass1771A0::~LibClass1771A0()
{
    delete[] unk18;
    delete unk1c;
    delete[] unk24;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void LibClass177270::resize(s32 rows, s32 columns)
{
    unk14 = 0;
    unk20 = 0;
    delete[] unk18;
    unk18 = new (0) LibClass174228[rows + 2];

    if (unk18 == 0)
    {
        return;
    }

    delete unk1c;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        unk1c = new (0) LibGridBitset(rows);

        if (unk1c == 0)
        {
            delete[] unk18;
            unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (unk1c->bits == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1c;
            unk1c = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        unk1c = new (0) LibGridBitset(rows);

        if (unk1c == 0)
        {
            delete[] unk18;
            unk18 = 0;
            return;
        }

        if (unk1c->bits == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1c;
            unk1c = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] unk24;
        unk24 = new (0) LibClass173F38[rows * (columns - 1) + 2];

        if (unk24 == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1c;
            unk1c = 0;
            return;
        }
    }
    else
    {
        delete[] unk24;
        unk24 = 0;
    }

    if (unk18 != 0)
    {
        unk14 = unk18 + 1;
    }

    if (unk24 != 0)
    {
        unk20 = unk24 + 1;
    }

    unk0c = rows;
    unk10 = columns;
    unk1c->clear();
}

/** @brief Release the cells, the bit set and the secondary elements. */
LibClass177270::~LibClass177270()
{
    delete[] unk18;
    delete unk1c;
    delete[] unk24;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void LibClass177340::resize(s32 rows, s32 columns)
{
    unk14 = 0;
    unk20 = 0;
    delete[] unk18;
    unk18 = new (0) LibClass177178[rows + 2];

    if (unk18 == 0)
    {
        return;
    }

    delete unk1c;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        unk1c = new (0) LibGridBitset(rows);

        if (unk1c == 0)
        {
            delete[] unk18;
            unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (unk1c->bits == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1c;
            unk1c = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        unk1c = new (0) LibGridBitset(rows);

        if (unk1c == 0)
        {
            delete[] unk18;
            unk18 = 0;
            return;
        }

        if (unk1c->bits == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1c;
            unk1c = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] unk24;
        unk24 = new (0) LibClass173F38[rows * (columns - 1) + 2];

        if (unk24 == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1c;
            unk1c = 0;
            return;
        }
    }
    else
    {
        delete[] unk24;
        unk24 = 0;
    }

    if (unk18 != 0)
    {
        unk14 = unk18 + 1;
    }

    if (unk24 != 0)
    {
        unk20 = unk24 + 1;
    }

    unk0c = rows;
    unk10 = columns;
    unk1c->clear();
}

/** @brief Construct the cell. */
LibClass177178::LibClass177178()
{
}

/** @brief Destroy the cell. */
LibClass177178::~LibClass177178()
{
}

/** @brief Release the cells, the bit set and the secondary elements. */
LibClass177340::~LibClass177340()
{
    delete[] unk18;
    delete unk1c;
    delete[] unk24;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void LibClass177410::resize(s32 rows, s32 columns)
{
    unk14 = 0;
    unk20 = 0;
    delete[] unk18;
    unk18 = new (0) LibClass174218[rows + 2];

    if (unk18 == 0)
    {
        return;
    }

    delete unk1c;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        unk1c = new (0) LibGridBitset(rows);

        if (unk1c == 0)
        {
            delete[] unk18;
            unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (unk1c->bits == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1c;
            unk1c = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        unk1c = new (0) LibGridBitset(rows);

        if (unk1c == 0)
        {
            delete[] unk18;
            unk18 = 0;
            return;
        }

        if (unk1c->bits == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1c;
            unk1c = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] unk24;
        unk24 = new (0) LibClass173F38[rows * (columns - 1) + 2];

        if (unk24 == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1c;
            unk1c = 0;
            return;
        }
    }
    else
    {
        delete[] unk24;
        unk24 = 0;
    }

    if (unk18 != 0)
    {
        unk14 = unk18 + 1;
    }

    if (unk24 != 0)
    {
        unk20 = unk24 + 1;
    }

    unk0c = rows;
    unk10 = columns;
    unk1c->clear();
}

/** @brief Release the cells, the bit set and the secondary elements. */
LibClass177410::~LibClass177410()
{
    delete[] unk18;
    delete unk1c;
    delete[] unk24;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void LibClass1774E0::resize(s32 rows, s32 columns)
{
    unk14 = 0;
    unk20 = 0;
    delete[] unk18;
    unk18 = new (0) LibClass177168[rows + 2];

    if (unk18 == 0)
    {
        return;
    }

    delete unk1c;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        unk1c = new (0) LibGridBitset(rows);

        if (unk1c == 0)
        {
            delete[] unk18;
            unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (unk1c->bits == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1c;
            unk1c = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        unk1c = new (0) LibGridBitset(rows);

        if (unk1c == 0)
        {
            delete[] unk18;
            unk18 = 0;
            return;
        }

        if (unk1c->bits == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1c;
            unk1c = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] unk24;
        unk24 = new (0) LibClass173F38[rows * (columns - 1) + 2];

        if (unk24 == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1c;
            unk1c = 0;
            return;
        }
    }
    else
    {
        delete[] unk24;
        unk24 = 0;
    }

    if (unk18 != 0)
    {
        unk14 = unk18 + 1;
    }

    if (unk24 != 0)
    {
        unk20 = unk24 + 1;
    }

    unk0c = rows;
    unk10 = columns;
    unk1c->clear();
}

/** @brief Construct the cell. */
LibClass177168::LibClass177168()
{
}

/** @brief Destroy the cell. */
LibClass177168::~LibClass177168()
{
}

/** @brief Release the cells, the bit set and the secondary elements. */
LibClass1774E0::~LibClass1774E0()
{
    delete[] unk18;
    delete unk1c;
    delete[] unk24;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void LibClass1775B0::resize(s32 rows, s32 columns)
{
    unk14 = 0;
    unk20 = 0;
    delete[] unk18;
    unk18 = new (0) LibClass174208[rows + 2];

    if (unk18 == 0)
    {
        return;
    }

    delete unk1c;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        unk1c = new (0) LibGridBitset(rows);

        if (unk1c == 0)
        {
            delete[] unk18;
            unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (unk1c->bits == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1c;
            unk1c = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        unk1c = new (0) LibGridBitset(rows);

        if (unk1c == 0)
        {
            delete[] unk18;
            unk18 = 0;
            return;
        }

        if (unk1c->bits == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1c;
            unk1c = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] unk24;
        unk24 = new (0) LibClass173F38[rows * (columns - 1) + 2];

        if (unk24 == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1c;
            unk1c = 0;
            return;
        }
    }
    else
    {
        delete[] unk24;
        unk24 = 0;
    }

    if (unk18 != 0)
    {
        unk14 = unk18 + 1;
    }

    if (unk24 != 0)
    {
        unk20 = unk24 + 1;
    }

    unk0c = rows;
    unk10 = columns;
    unk1c->clear();
}

/** @brief Release the cells, the bit set and the secondary elements. */
LibClass1775B0::~LibClass1775B0()
{
    delete[] unk18;
    delete unk1c;
    delete[] unk24;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void LibClass177680::resize(s32 rows, s32 columns)
{
    unk14 = 0;
    unk20 = 0;
    delete[] unk18;
    unk18 = new (0) LibClass177158[rows + 2];

    if (unk18 == 0)
    {
        return;
    }

    delete unk1c;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        unk1c = new (0) LibGridBitset(rows);

        if (unk1c == 0)
        {
            delete[] unk18;
            unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (unk1c->bits == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1c;
            unk1c = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        unk1c = new (0) LibGridBitset(rows);

        if (unk1c == 0)
        {
            delete[] unk18;
            unk18 = 0;
            return;
        }

        if (unk1c->bits == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1c;
            unk1c = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] unk24;
        unk24 = new (0) LibClass173F38[rows * (columns - 1) + 2];

        if (unk24 == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1c;
            unk1c = 0;
            return;
        }
    }
    else
    {
        delete[] unk24;
        unk24 = 0;
    }

    if (unk18 != 0)
    {
        unk14 = unk18 + 1;
    }

    if (unk24 != 0)
    {
        unk20 = unk24 + 1;
    }

    unk0c = rows;
    unk10 = columns;
    unk1c->clear();
}

/** @brief Construct the cell. */
LibClass177158::LibClass177158()
{
}

/** @brief Destroy the cell. */
LibClass177158::~LibClass177158()
{
}

/** @brief Release the cells, the bit set and the secondary elements. */
LibClass177680::~LibClass177680()
{
    delete[] unk18;
    delete unk1c;
    delete[] unk24;
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void LibClass177750::resize(s32 rows, s32 columns)
{
    unk14 = 0;
    unk20 = 0;
    delete[] unk18;
    unk18 = new (0) LibClass1741F8[rows + 2];

    if (unk18 == 0)
    {
        return;
    }

    delete unk1c;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        unk1c = new (0) LibGridBitset(rows);

        if (unk1c == 0)
        {
            delete[] unk18;
            unk18 = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (unk1c->bits == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1c;
            unk1c = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        unk1c = new (0) LibGridBitset(rows);

        if (unk1c == 0)
        {
            delete[] unk18;
            unk18 = 0;
            return;
        }

        if (unk1c->bits == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1c;
            unk1c = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] unk24;
        unk24 = new (0) LibClass173F38[rows * (columns - 1) + 2];

        if (unk24 == 0)
        {
            delete[] unk18;
            unk18 = 0;
            delete unk1c;
            unk1c = 0;
            return;
        }
    }
    else
    {
        delete[] unk24;
        unk24 = 0;
    }

    if (unk18 != 0)
    {
        unk14 = unk18 + 1;
    }

    if (unk24 != 0)
    {
        unk20 = unk24 + 1;
    }

    unk0c = rows;
    unk10 = columns;
    unk1c->clear();
}
