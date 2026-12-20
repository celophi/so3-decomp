#ifndef SO3_OVERLAYS_LIB_GRID_TYPES_H
#define SO3_OVERLAYS_LIB_GRID_TYPES_H

#include "types.h"
#include "overlays/lib/particle_grid.h"

typedef struct WordNonzeroOwnertext_0047AE20
{
    u8 unk00[0x14];
    u32 unk14;
} WordNonzeroOwnertext_0047AE20;

typedef struct WordGetterOwnertext_0047AE20
{
    u8 unk00[0xC];
    u32 unk0c;
    u32 unk10;
    u8 unk14[0x8];
    u32 unk1c;
    u8 unk20[0x28];
    u32 unk48;
    u8 unk4c[0x4];
    u32 unk50;
} WordGetterOwnertext_0047AE20;
typedef struct TwoIndexTableEntryOwnertext_0047AE20
{
    u8 data[0x40];
} TwoIndexTableEntryOwnertext_0047AE20;
typedef struct TwoIndexTableAddressOwnertext_0047AE20
{
    u8 pad00[0x10];
    s32 count;
    u8 pad14[0xC];
    TwoIndexTableEntryOwnertext_0047AE20* entries;
} TwoIndexTableAddressOwnertext_0047AE20;
typedef struct SingleIndexTableAddressOwnertext_0047AE20
{
    u8 pad00[0x14];
    u8* base14;
} SingleIndexTableAddressOwnertext_0047AE20;

/** Return the word at receiver offset 0x1C. */
u32 func_0047DE90(const void* object);

/** Return the word at receiver offset 0xC. */
u32 func_0047DEA0(const void* object);

/** Return the word at receiver offset 0x10. */
u32 func_0047DEB0(const void* object);

/** Return the word at receiver offset 0x1C. */
u32 func_0047DF80(const void* object);

/** Return the word at receiver offset 0xC. */
u32 func_0047DF90(const void* object);

/** Return the word at receiver offset 0x10. */
u32 func_0047DFA0(const void* object);

/** Return the word at receiver offset 0x1C. */
u32 func_0047E070(const void* object);

/** Return the word at receiver offset 0xC. */
u32 func_0047E080(const void* object);

/** Return the word at receiver offset 0x10. */
u32 func_0047E090(const void* object);

/** Return the word at receiver offset 0x1C. */
u32 func_0047E150(const void* object);

/** Return the word at receiver offset 0xC. */
u32 func_0047E160(const void* object);

/** Return the word at receiver offset 0x10. */
u32 func_0047E170(const void* object);

/** Return the word at receiver offset 0x1C. */
u32 func_0047E240(const void* object);

/** Return the word at receiver offset 0xC. */
u32 func_0047E250(const void* object);

/** Return the word at receiver offset 0x10. */
u32 func_0047E260(const void* object);

/** Return the word at receiver offset 0x1C. */
u32 func_0047E330(const void* object);

/** Return the word at receiver offset 0xC. */
u32 func_0047E340(const void* object);

/** Return the word at receiver offset 0x10. */
u32 func_0047E350(const void* object);

/** Return the word at receiver offset 0x1C. */
u32 func_0047E420(const void* object);

/** Return the word at receiver offset 0xC. */
u32 func_0047E430(const void* object);

/** Return the word at receiver offset 0x10. */
u32 func_0047E440(const void* object);

/** Return whether the receiver's word at offset 0x14 is nonzero. */
s32 func_0047DED0(void* receiver);

/** Return whether the receiver's word at offset 0x14 is nonzero. */
s32 func_0047DFC0(void* receiver);

/** Return whether the receiver's word at offset 0x14 is nonzero. */
s32 func_0047E0B0(void* receiver);

/** Return whether the receiver's word at offset 0x14 is nonzero. */
s32 func_0047E190(void* receiver);

/** Return whether the receiver's word at offset 0x14 is nonzero. */
s32 func_0047E280(void* receiver);

/** Return whether the receiver's word at offset 0x14 is nonzero. */
s32 func_0047E370(void* receiver);

/** Return whether the receiver's word at offset 0x14 is nonzero. */
s32 func_0047E460(void* receiver);

/** Return the fixed integer value 47. */
s32 func_0047DEC0(void* object);

/** Return the fixed integer value 15. */
s32 func_0047DFB0(void* object);

/** Return the fixed integer value 39. */
s32 func_0047E0A0(void* object);

/** Return the fixed integer value 7. */
s32 func_0047E180(void* object);

/** Return the fixed integer value 35. */
s32 func_0047E270(void* object);

/** Return the fixed integer value 3. */
s32 func_0047E360(void* object);

/** Return the fixed integer value 33. */
s32 func_0047E450(void* object);

/** Return the 64-byte table entry at row * (count - 1) + column. */
void* func_0047DE70(void* object, s32 row, s32 column);

/** Return the 64-byte table entry at row * (count - 1) + column. */
void* func_0047DF60(void* object, s32 row, s32 column);

/** Return the 64-byte table entry at row * (count - 1) + column. */
void* func_0047E050(void* object, s32 row, s32 column);

/** Return the 64-byte table entry at row * (count - 1) + column. */
void* func_0047E130(void* object, s32 row, s32 column);

/** Return the 64-byte table entry at row * (count - 1) + column. */
void* func_0047E220(void* object, s32 row, s32 column);

/** Return the 64-byte table entry at row * (count - 1) + column. */
void* func_0047E310(void* object, s32 row, s32 column);

/** Return the 64-byte table entry at row * (count - 1) + column. */
void* func_0047E400(void* object, s32 row, s32 column);

/** Return the table address at base + index * 288. */
void* func_0047DE50(void* object, s32 index);

/** Return the table address at base + index * 144. */
void* func_0047E200(void* object, s32 index);

/** Return the table address at base + index * 96. */
void* func_0047E2F0(void* object, s32 index);

/** Return the table address at base + index * 96. */
void* func_0047E3E0(void* object, s32 index);

/** Partial grid with vtable D_1771A0 in main data. */
class LibGrid60 : public LibClass173A40
{
    public:
        /** @brief Start with no storage. */
        LibGrid60();

        /** @brief Release the grid's storage. */
        virtual ~LibGrid60();

        /**
         * @brief Copy another grid's size and resize this grid to match.
         * @param source Grid to copy.
         */
        virtual void copy_settings(const LibClass173A40* source);

        /**
         * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
         * @param rows Cell count.
         * @param columns Secondary elements per cell plus one.
         */
        virtual void resize(s32 rows, s32 columns);

        virtual void func_slot1C();

        virtual void func_slot24();

        virtual LibGridBitset* get_live_cells();

        virtual s32 get_cell_count();

        virtual s32 get_columns();

        virtual void func_slotC0();

        LibGridCell60* cells;
        LibGridCell60* cell_storage;
        LibGridBitset* active;
        LibGridRowElement* rows;
        LibGridRowElement* row_storage;
};

/** Partial grid with vtable D_177270 in main data. */
class LibClass177270 : public LibClass173A40
{
    public:
        /** @brief Start with no storage. */
        LibClass177270();

        /** @brief Release the grid's storage. */
        virtual ~LibClass177270();

        /**
         * @brief Copy another grid's size and resize this grid to match.
         * @param source Grid to copy.
         */
        virtual void copy_settings(const LibClass173A40* source);

        /**
         * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
         * @param rows Cell count.
         * @param columns Secondary elements per cell plus one.
         */
        virtual void resize(s32 rows, s32 columns);

        virtual void func_slot1C();

        virtual void func_slot24();

        virtual LibGridBitset* get_live_cells();

        virtual s32 get_cell_count();

        virtual s32 get_columns();

        virtual void func_slotC0();

        LibCommonGridCell* cells;
        LibCommonGridCell* cell_storage;
        LibGridBitset* active;
        LibGridRowElement* rows;
        LibGridRowElement* row_storage;
};

/** Partial grid with vtable D_177340 in main data. */
class LibGrid90 : public LibClass173A40
{
    public:
        /** @brief Start with no storage. */
        LibGrid90();

        /** @brief Release the grid's storage. */
        virtual ~LibGrid90();

        /**
         * @brief Copy another grid's size and resize this grid to match.
         * @param source Grid to copy.
         */
        virtual void copy_settings(const LibClass173A40* source);

        /**
         * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
         * @param rows Cell count.
         * @param columns Secondary elements per cell plus one.
         */
        virtual void resize(s32 rows, s32 columns);

        virtual void func_slot1C();

        virtual void func_slot24();

        virtual LibGridBitset* get_live_cells();

        virtual s32 get_cell_count();

        virtual s32 get_columns();

        virtual void func_slotC0();

        LibGridCell90* cells;
        LibGridCell90* cell_storage;
        LibGridBitset* active;
        LibGridRowElement* rows;
        LibGridRowElement* row_storage;
};

/** Partial grid with vtable D_177410 in main data. */
class LibClass177410 : public LibClass173A40
{
    public:
        /** @brief Start with no storage. */
        LibClass177410();

        /** @brief Release the grid's storage. */
        virtual ~LibClass177410();

        /**
         * @brief Copy another grid's size and resize this grid to match.
         * @param source Grid to copy.
         */
        virtual void copy_settings(const LibClass173A40* source);

        /**
         * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
         * @param rows Cell count.
         * @param columns Secondary elements per cell plus one.
         */
        virtual void resize(s32 rows, s32 columns);

        virtual void func_slot1C();

        virtual void func_slot24();

        virtual LibGridBitset* get_live_cells();

        virtual s32 get_cell_count();

        virtual s32 get_columns();

        virtual void func_slotC0();

        LibGridFadingCell* cells;
        LibGridFadingCell* cell_storage;
        LibGridBitset* active;
        LibGridRowElement* rows;
        LibGridRowElement* row_storage;
};

/** Partial grid with vtable D_1774E0 in main data. */
class LibGridB0 : public LibClass173A40
{
    public:
        /** @brief Start with no storage. */
        LibGridB0();

        /** @brief Release the grid's storage. */
        virtual ~LibGridB0();

        /**
         * @brief Copy another grid's size and resize this grid to match.
         * @param source Grid to copy.
         */
        virtual void copy_settings(const LibClass173A40* source);

        /**
         * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
         * @param rows Cell count.
         * @param columns Secondary elements per cell plus one.
         */
        virtual void resize(s32 rows, s32 columns);

        virtual void func_slot1C();

        virtual void func_slot24();

        virtual LibGridBitset* get_live_cells();

        virtual s32 get_cell_count();

        virtual s32 get_columns();

        virtual void func_slotC0();

        LibGridCellB0* cells;
        LibGridCellB0* cell_storage;
        LibGridBitset* active;
        LibGridRowElement* rows;
        LibGridRowElement* row_storage;
};

/** Partial grid with vtable D_1775B0 in main data. */
class LibClass1775B0 : public LibClass173A40
{
    public:
        /** @brief Start with no storage. */
        LibClass1775B0();

        /** @brief Release the grid's storage. */
        virtual ~LibClass1775B0();

        /**
         * @brief Copy another grid's size and resize this grid to match.
         * @param source Grid to copy.
         */
        virtual void copy_settings(const LibClass173A40* source);

        /**
         * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
         * @param rows Cell count.
         * @param columns Secondary elements per cell plus one.
         */
        virtual void resize(s32 rows, s32 columns);

        virtual void func_slot1C();

        virtual void func_slot24();

        virtual LibGridBitset* get_live_cells();

        virtual s32 get_cell_count();

        virtual s32 get_columns();

        virtual void func_slotC0();

        LibGridSwirlCell* cells;
        LibGridSwirlCell* cell_storage;
        LibGridBitset* active;
        LibGridRowElement* rows;
        LibGridRowElement* row_storage;
};

/** Partial grid with vtable D_177680 in main data. */
class LibGrid120 : public LibClass173A40
{
    public:
        /** @brief Start with no storage. */
        LibGrid120();

        /** @brief Release the grid's storage. */
        virtual ~LibGrid120();

        /**
         * @brief Copy another grid's size and resize this grid to match.
         * @param source Grid to copy.
         */
        virtual void copy_settings(const LibClass173A40* source);

        /**
         * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
         * @param rows Cell count.
         * @param columns Secondary elements per cell plus one.
         */
        virtual void resize(s32 rows, s32 columns);

        virtual void func_slot1C();

        virtual void func_slot24();

        virtual LibGridBitset* get_live_cells();

        virtual s32 get_cell_count();

        virtual s32 get_columns();

        virtual void func_slotC0();

        LibGridCell120* cells;
        LibGridCell120* cell_storage;
        LibGridBitset* active;
        LibGridRowElement* rows;
        LibGridRowElement* row_storage;
};

#endif
