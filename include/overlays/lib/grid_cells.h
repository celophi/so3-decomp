#ifndef SO3_OVERLAYS_LIB_GRID_CELLS_H
#define SO3_OVERLAYS_LIB_GRID_CELLS_H

#include "types.h"
#include "vu0.h"
#include "overlays/lib/grid_bitset.h"
#include "overlays/lib/grid_emitter.h"

class LibGridRowElement;
struct LibColliderList;
class LibGridCell170;

typedef struct WordNonzeroOwnertext_0043A920
{
    u8 unk00[0x14];
    u32 unk14;
} WordNonzeroOwnertext_0043A920;

typedef struct ByteGetterOwnertext_0043A920
{
    u8 unk00[0x4D];
    u8 unk4d;
    u8 unk4e[0x8];
    u8 unk56;
} ByteGetterOwnertext_0043A920;

typedef struct ByteSetterOwnertext_0043A920
{
    u8 unk00[0x4D];
    u8 unk4d;
    u8 unk4e;
    u8 unk4f;
    u8 unk50[0x4];
    u8 unk54;
    u8 unk55;
    u8 unk56;
} ByteSetterOwnertext_0043A920;

typedef struct WordSetterOwnertext_0043A920
{
    u8 unk00[0x48];
    u32 unk48;
    u8 unk4c[0x4];
    u32 unk50;
    u8 unk54[0x64];
    u32 unkb8;
    u32 unkbc;
} WordSetterOwnertext_0043A920;

typedef struct WordGetterOwnertext_0043A920
{
    u8 unk00[0x4];
    u32 unk04;
    u8 unk08[0x4];
    u32 unk0c;
    u32 unk10;
    u8 unk14[0x8];
    u32 unk1c;
    u8 unk20[0x20];
    u32 unk40;
    u8 unk44[0x4];
    u32 unk48;
    u8 unk4c[0x4];
    u32 unk50;
    u8 unk54[0x64];
    u32 unkb8;
    u32 unkbc;
} WordGetterOwnertext_0043A920;

typedef struct LibFloatFieldOwner0043A920
{
    u8 unk00[0x28];
    float unk28;
    u8 unk2c[4];
    float unk30;
    float unk34;
    float unk38;
    float unk3c;
    float unk40;
    float unk44;
} LibFloatFieldOwner0043A920;

typedef struct FourQuadwordCopyTargetOwnertext_0043A920
{
    u8 pad00[0x2C];
    u32 unk2C;
    u8 pad30[0x30];
    unsigned __int128 values60[4];
} FourQuadwordCopyTargetOwnertext_0043A920;

typedef struct FourQuadwordCopySourceOwnertext_0043A920
{
    u8 pad00[0x150];
    unsigned __int128 values150[4];
} FourQuadwordCopySourceOwnertext_0043A920;

typedef struct TwoIndexTableEntryOwnertext_0043A920
{
    u8 data[0x40];
} TwoIndexTableEntryOwnertext_0043A920;

typedef struct TwoIndexTableAddressOwnertext_0043A920
{
    u8 pad00[0x10];
    s32 count;
    u8 pad14[0xC];
    TwoIndexTableEntryOwnertext_0043A920* entries;
} TwoIndexTableAddressOwnertext_0043A920;

/**
 * @brief Store the value at receiver offset 0x28.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_00444CF0(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x30.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_00444D00(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x34.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_00444D40(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x44.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_00444D70(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x3C.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_00444E10(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x40.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_00444E30(void* object, float value);

/**
 * @brief Store the value at receiver offset 0x38.
 * @param object Receiver whose float field is updated.
 * @param value Value to store.
 */
void func_00444EB0(void* object, float value);

/** Return the float member at receiver offset 0x30. */
float func_00444D10(void* object);

/** Return the float member at receiver offset 0x44. */
float func_00444D80(void* object);

/** Return the float member at receiver offset 0x28. */
float func_00444D90(void* object);

/** Return the word at receiver offset 0x48. */
u32 func_00444DB0(const void* object);

/** Return the word at receiver offset 0x50. */
u32 func_00444DF0(const void* object);

/** Return the word at receiver offset 0x1C. */
u32 func_00444F00(const void* object);

/** Return the word at receiver offset 0xC. */
u32 func_00444F10(const void* object);

/** Return the word at receiver offset 0x10. */
u32 func_00444F20(const void* object);

/** Store the word at receiver offset 0x48. */
void func_00444DA0(void* object, u32 value);

/** Store the word at receiver offset 0x50. */
void func_00444DE0(void* object, u32 value);

/** Store the byte at receiver offset 0x4D. */
void func_00444D20(void* object, u8 value);

/** Store the byte at receiver offset 0x56. */
void func_00444D50(void* object, u8 value);

/** Store the byte at receiver offset 0x4F. */
void func_00444DC0(void* object, u8 value);

/** Store the byte at receiver offset 0x4E. */
void func_00444DD0(void* object, u8 value);

/** Store the byte at receiver offset 0x55. */
void func_00444E00(void* object, u8 value);

/** Store the byte at receiver offset 0x54. */
void func_00444E20(void* object, u8 value);

/** Return the unsigned byte at receiver offset 0x4D. */
u8 func_00444D30(const void* object);

/** Return the unsigned byte at receiver offset 0x56. */
u8 func_00444D60(const void* object);

/** Return whether the receiver's word at offset 0x14 is nonzero. */
s32 func_00444F40(void* receiver);

/** Return the floating-point value 1.0f. */
float func_00447DC0(void* object);

/** Return the fixed integer value 63. */
s32 func_00444F30(void* object);

/** Return the fixed integer value 1. */
s32 func_004471A0(void* object);

/** Return the fixed value 0. */
s32 func_00447C70(void* object);

/** Return the fixed value 0. */
s32 func_00447C90(void* object);

void func_00447190(void* object);

void func_00447C60(void* object);

void func_00447C80(void* object);

/** Store a byte source and word, then set state 0x57 from the source byte. */
void func_00444E40(void* object, const u8* source, u32 value);

/** Clear two pointer fields and set the byte at receiver offset 0x57 from enabled. */
void func_00444E80(void* object, s32 enabled);

/** Clear the word at receiver offset 0x2C and copy four aligned values from the source. */
void func_00447160(void* object, const void* source);

/** Return the 64-byte table entry at row * (count - 1) + column. */
void* func_00444EE0(void* object, s32 row, s32 column);

/** Partial transform base with vtable D_173BB0 in main data; its subclasses fill in its two extra slots. */
class LibClass173BB0 : public LibTransform
{
public:
    /** @brief Clear the two leading floats. */
    LibClass173BB0()
    {
        unk210 = 0.0f;
        unk214 = 0.0f;
    }

    virtual ~LibClass173BB0()
    {
    }

    virtual void func_slot84(const LibMatrix44Value* matrix, const LibMatrix44Value* second, const LibMatrix44Value* third) = 0;

    /**
     * @brief Test a moving point against the collider and push it out on a hit.
     * @param previous Position before the step.
     * @param position Position after the step.
     * @param velocity Velocity over the step.
     * @param out_velocity Receives the velocity after the bounce.
     * @param out_position Receives the corrected position.
     * @return Whether the point hit the collider.
     */
    virtual bool collide(const LibVector4* previous, const LibVector4* position, const LibVector4* velocity, LibVector4* out_velocity, LibVector4* out_position) = 0;

    float unk210;
    float unk214;
    u8 unk218[8];
    u8 started;
    u8 unk221;
    u8 unk222[2];
    float radius;
    union
    {
        float radius_squared;
        LibWaterGrid* splash;
    };
    LibClass173490* ripple;
};

class LibTransform;

/** Colliders a particle grid tests its moving particles against. */
struct LibColliderList
{
    /**
     * @brief Move a grid's colliders with the transform it emits from.
     * @param source Transform.
     */
    void run_against(LibTransform* source);

    u8 unk00[2];
    s16 count;
    LibClass173BB0** colliders;
    u8 unk08[4];
    u8 hit;
};

/** Partial grid with vtable D_174240 in main data. */
class LibGrid170 : public LibClass173A40
{
    public:
        /** @brief Start with no storage. */
        LibGrid170();

        /** @brief Release the grid's storage. */
        virtual ~LibGrid170();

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

    /**
     * @brief Get a cell.
     * @param index Cell index.
     * @return The cell's address.
     */
    LibGridCell170* func_00444EC0(s32 index);

        LibGridCell170* cells;
        LibGridCell170* cell_storage;
        LibGridBitset* active;
        LibGridRowElement* rows;
        LibGridRowElement* row_storage;
};

/** Partial grid that drives linked emitters, with vtable D_174050 in main data. */
class LibClass174050 : public LibGrid170
{
    public:
        /** @brief Start with default emission settings. */
        LibClass174050()
        {
            trail_spacing = 1.0f;
            trail_scale = 0;
            primary_emitter = 0;
            emission_kind = 0;
            trail_color_mode = 0;
            primary_emission_count = 1;
            secondary_emitter = 0;
            secondary_emission_count = 1;
            trail_mode = 0;
            skip_frame_playback = 0;
            track_bounds = 1;
        }

        virtual ~LibClass174050()
        {
        }

        /**
         * @brief Copy another grid's size and emission settings.
         * @param source Grid to copy.
         */
        virtual void copy_settings(const LibClass173A40* source);

        virtual void func_slot0C();

        virtual void func_slot20();

        virtual void after_rebuild();

        virtual s32 rebuilds_every_frame();

        virtual void func_slot40();

        virtual void func_slot44();

        virtual float get_particle_size();

        virtual void set_particle_size(float value);

        virtual void bind_grid_frame_resource(void* header, void* records);

        virtual void clear_grid_frame_resource(s32 skip_playback);

        virtual void func_slot5C(u8 mode);

        virtual void func_slot60();

        virtual void func_slot64(float value);

        virtual void func_slot68(u8 value);

        virtual void func_slot6C();

        virtual void func_slot70(float value);

        virtual void func_slot74();

        virtual void func_slot78(float value);

        virtual void func_slot7C(u32 value);

        virtual void func_slot80();

        virtual void func_slot84(u8 value);

        virtual void func_slot88(u8 flags);

        virtual void func_slot8C(u32 value);

        virtual void func_slot90();

        virtual void func_slot94(u8 value);

        virtual void func_slot98(float value);

        virtual void func_slot9C(float value);

        virtual void func_slotA0(u8 flags);

        virtual void func_slotA4();

        virtual void func_slotA8();

        virtual void func_slotAC();

        virtual void func_slotB0();

        virtual void func_slotB8();

        virtual void func_slotBC();

        float particle_size;
        u32 index;
        float emission_value;
        float trail_alpha_step;
        float trail_spacing;
        float secondary_emission_interval;
        float secondary_emission_scale;
        u32 trail_scale;
        LibParticleEmitter* primary_emitter;
        u8 emission_kind;
        u8 trail_color_mode;
        u8 primary_emission_flags;
        u8 primary_emission_count;
        u32 secondary_emitter;
        u8 secondary_emission_flags;
        u8 secondary_emission_count;
        u8 trail_mode;
        u8 skip_frame_playback;
        u8 unk58[8];
        LibVector4 transform_rows[4];
        u32 frame_header;
        u32 frame_records;
        u8 unka8[8];

        /**
         * @brief Set how the grid emits and the value that goes with it.
         * @param kind Emission kind.
         * @param value Emission value.
         */
        void set_emission(u8 kind, float value)
        {
            emission_kind = kind;
            emission_value = value;
        }
};

class LibTransform;
struct LibGridParticleOutput20;

/** Partial LibClass174050 with vtable D_174120 in main data. */
class LibScriptedParticles : public LibClass174050
{
    public:
        /** @brief Start with no storage. */
        LibScriptedParticles();

        /** @brief Free the storage unless it's borrowed, then destroy the grid. */
        virtual ~LibScriptedParticles();

        /**
         * @brief Copy another grid's size, emission settings and storage settings.
         * @param source Grid to copy.
         */
        virtual void copy_settings(const LibClass173A40* source);

        virtual void fill_batch();

    /**
     * @brief Run each live particle's script and step it (force field, colliders, swirl, color jitter, trails) into
     *        draw records.
     * @param capacity Draw records available.
     * @param output Draw records; each live particle fills one row of the grid's columns.
     * @return Draw records used.
     */
    s32 func_00445950(s32 capacity, LibGridParticleOutput20* output);

    /**
     * @brief Set up a grid's particle pass: restart its index, copy the source's transposed matrix, refresh its colliders
     *        and force field (vf18 from the force, else zero), and load the pass constants (vf17, the frame delta in vf5,
     *        vf30 and the 255 colour limit in vf29). Vtable slot 0x0C of LibScriptedParticles and LibSceneScriptedParticles.
     * @param source Transform the grid is attached to.
     */
    void func_00446EA0(LibTransform* source);

        u8* script_opcodes;
        LibVectorEntry* script_operands;
        void* lights;
        void* colliders;
        u32 script_capacity;
        u32 script_length;
        u8 swirl;
        u8 borrowed_script;
        u8 unkca[6];
};

typedef struct ByteSourceStateOwnertext_0043A920 { u8 pad00[0x57]; u8 state57; u8 pad58[0x48]; const u8* sourceA0; u32 valueA4; } ByteSourceStateOwnertext_0043A920;

typedef struct TwoWordClearArgStateOwnertext_0043A920 { u8 pad00[0x57]; u8 state57; u8 pad58[0x48]; void* unkA0; void* unkA4; } TwoWordClearArgStateOwnertext_0043A920;

/**
 * @brief Clear an active cell bit.
 * @param object Bit set owning the storage.
 * @param index Unsigned cell index.
 */
static inline void lib_clear_grid_cell_bit(LibGridBitset* object, u32 index)
{
    u32 word_index = index >> 6;
    u64 keep_mask = ~((u64)1 << (index & 63));
    object->bits[word_index] &= keep_mask;
}

#endif
