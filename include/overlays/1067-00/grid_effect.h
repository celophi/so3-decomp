#ifndef SO3_OVERLAYS_1067_00_GRID_EFFECT_H
#define SO3_OVERLAYS_1067_00_GRID_EFFECT_H

#include "types.h"
#include "overlays/lib/image_model.h"
#include "overlays/1067-00/field_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/field_vector4.h"

struct FieldGridBitset;
class FieldGrid;
class FieldParticleEffect;
class FieldEffectList;
class FieldEffect;

/** Partial FieldObjectRoot with vtable D_154D40 in main data; its only virtual is the destructor. */
class FieldClass154D40 : public FieldObjectRoot
{
public:
    FieldClass154D40()
    {
    }

    virtual ~FieldClass154D40()
    {
    }

    /**
     * @brief Allocate storage through the Lib allocator.
     * @param size Byte count.
     * @param heap Lib heap selector.
     * @return Object storage.
     */
    static void* operator new(u32 size, s32 heap);

    /**
     * @brief Release the object's storage through the Lib allocator.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /**
     * @brief Release the object's storage when its construction throws.
     * @param object Storage to release.
     * @param heap Lib heap selector passed to operator new.
     */
    static void operator delete(void* object, s32 heap);

    /**
     * @brief Allocate array storage through the Lib allocator.
     * @param size Byte count, including the array cookie.
     * @param heap Lib heap selector.
     * @return Array storage.
     */
    static void* operator new[](u32 size, s32 heap);

    /**
     * @brief Release array storage through the Lib allocator.
     * @param object Storage to release.
     */
    static void operator delete[](void* object);

    /**
     * @brief Release array storage when its construction throws.
     * @param object Storage to release.
     * @param heap Lib heap selector passed to operator new[].
     */
    static void operator delete[](void* object, s32 heap);
};

/** Partial FieldClass154D40 with vtable D_154E70 in main data; its only virtual is the destructor. */
class FieldGridElement : public FieldClass154D40
{
public:
    FieldGridElement()
    {
    }

    virtual ~FieldGridElement()
    {
    }
};

/** Partial FieldGridElement with vtable D_154E60 in main data: the 64-byte secondary grid element. */
class FieldGridSubElement : public FieldGridElement
{
public:
    FieldGridSubElement();

    virtual ~FieldGridSubElement();

    u8 unk04[0xC];
    FieldVector4 unk10;
    FieldVector4 unk20;
    FieldVector4 unk30;
};

/** Bit set with vtable D_154E80 in main data; its data comes before the vptr. */
struct FieldGridBitset
{
    /**
     * @brief Allocate cleared-on-demand word storage for a bit count.
     * @param count Number of bits.
     */
    FieldGridBitset(u32 count)
    {
        unk08 = 0;
        unk0C = 0;
        resize(count);
    }

    /**
     * @brief Replace the word storage with room for a bit count.
     * @param count Number of bits.
     */
    void resize(u32 count)
    {
        if (!unk0C)
        {
            delete[] unk08;
        }

        unk00 = count;
        unk04 = (count + 63) >> 6;
        unk08 = new (0) u64[unk04];
        unk0C = 0;
    }

    /**
     * @brief Read one bit.
     * @param index Bit to read.
     * @return Whether the bit is set.
     */
    bool test(u32 index) const
    {
        u32 bit = index & 63;
        return (unk08[index >> 6] >> bit) & 1;
    }

    /**
     * @brief Clear one bit.
     * @param index Bit to clear.
     */
    void reset(u32 index)
    {
        u32 word = index >> 6;
        unk08[word] &= ~((u64)1 << (index & 63));
    }

    /** @brief Clear every word. */
    void clear()
    {
        s32 words = unk04;

        for (s32 i = 0; i < words; i++)
        {
            unk08[i] = 0;
        }
    }

    s32 unk00;
    s32 unk04;
    u64* unk08;
    bool unk0C;

    /** @brief Release the word storage unless it is borrowed. */
    virtual ~FieldGridBitset();
};

/** Partial grid base with vtable D_154D50 in main data; its only virtual is the destructor. */
class FieldGrid : public FieldClass154D40
{
public:
    /** @brief Clear the borrowed-storage word. */
    FieldGrid()
    {
        unk08 = 0;
    }

    virtual ~FieldGrid()
    {
    }

    // Virtuals in vtable order (byte offset in the name). Most slots are pure here
    // and filled by the grid classes; only the slots used so far are listed.
    virtual void func_slot0c() = 0;

    /**
     * @brief Do nothing (shared by every grid).
     * @param capacity Output budget, counted in steps of the column count.
     * @param output Output records, one per column.
     * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
     */
    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    /** @brief Do nothing (shared by every grid). */
    virtual void func_002729B0();

    /**
     * @brief Advance the live cells and copy them into an output batch.
     * @param capacity Output budget, counted in steps of the column count.
     * @param output Output records, one per column.
     * @return Entries used.
     */
    virtual s32 func_slot18(s32 capacity, void* output) = 0;

    /**
     * @brief Find a row's primary cell.
     * @param index Row index.
     * @return The cell.
     */
    virtual void* row_at(s32 index) = 0;

    virtual void func_slot20() = 0;

    /**
     * @brief Find a cell by row and column.
     * @param row Row index.
     * @param column Column index.
     * @return The cell.
     */
    virtual void* cell_at(s32 row, s32 column) = 0;

    virtual void func_slot28() = 0;

    virtual void func_slot2c() = 0;

    /**
     * @brief Read the grid bit set.
     * @return The bit set.
     */
    virtual FieldGridBitset* func_slot30() = 0;

    virtual void func_slot34() = 0;

    virtual void func_slot38() = 0;

    /**
     * @brief Report no selected cell.
     * @return -1.
     */
    virtual s32 selected_cell();

    virtual void func_slot40() = 0;

    virtual void func_slot44() = 0;

    virtual void func_slot48() = 0;

    virtual void func_slot4c() = 0;

    virtual void func_slot50() = 0;

    virtual void func_slot54() = 0;

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    virtual void resize(s32 rows, s32 columns) = 0;

    u8 unk04;
    s32 unk08;
    s32 unk0C;
    s32 unk10;
};

class FieldVec4A;

/**
 * Partial Field object with vtable D_154EF0 in main data. Its destructor calls
 * slot 0x28 before the FieldListObject chain; it adds the slots from 0x1C.
 */
class FieldEffect : public FieldListObject
{
public:
    /** @brief Initialize the list object and its state. */
    FieldEffect();

    /** @brief Call slot 0x28, then destroy the object. */
    virtual ~FieldEffect();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach, release owned objects and queue this object once. */
    virtual void release();

    /** @brief Update the object for the current frame. */
    virtual void update();

    // Unnamed virtual handlers retain their slot offsets in the names.
    /**
     * @brief Do nothing with the linked object.
     * @param target Linked object; unused.
     */
    virtual void func_slot1c(LibObject1751A0* target);

    /** @brief Do nothing. */
    virtual void func_slot20();

    /**
     * @brief Report the fixed value.
     * @return Always 300.
     */
    virtual s32 func_slot24();

    /** @brief Release the linked object and any unborrowed grid. */
    virtual void func_slot28();

    /** @brief Clear bit 2 and copy bit 1 to bit 0. */
    virtual void func_slot2c();

    /** @brief Create the grid for this object. */
    virtual void func_slot30() = 0;

    /**
     * @brief Create and attach the linked Lib object.
     * @return The linked object.
     */
    virtual LibObject1751A0* func_slot34();

    /** @brief Clear every word of the grid bit set. */
    virtual void func_slot38();

    /**
     * @brief Set or clear bit 0 of the linked object flags.
     * @param enabled Nonzero to set the flag.
     */
    virtual void func_slot3c(s32 enabled);

    /**
     * @brief Report whether any bit of the attached shape's bitset is set.
     * @return One when a bit is set, otherwise zero.
     */
    s32 has_set_bits();

    /**
     * @brief Burst glows from a position: a ring of 64 white glows spread around the rotation given by the target angles,
     *        then 32 floating orange sparks with random velocities.
     * @param position Centre of the burst.
     * @param target Euler angles orienting the ring.
     */
    void burst_glows(FieldVec4A* position, FieldVec4A* target);

    /**
     * @brief Spawn drifting grey cells at a point.
     * @param position Spawn point.
     * @param direction Base drift direction; x and z are scaled randomly and y is replaced.
     * @param count Number of cells to try to claim.
     */
    void spawn_grey_cells(const FieldVec4A* position, const FieldVec4A* direction, s32 count);

    /**
     * @brief Run the effect update, then kick up dust behind the moving actors' feet: every 32 ticks of an actor's timer
     *        while it moves or is airborne, every 256 ticks while it stands.
     */
    void kick_up_dust();

    u32 key;
    LibObject1751A0* unk18;
    FieldGrid* unk1c;
    u8 unk20_0 : 1;
    u8 unk20_1 : 1;
    u8 unk20_2 : 1;
    u8 unk20_3 : 1;
    u8 unk20_4 : 1;
    u8 unk20_5_7 : 3;
    u8 unk21[7];
};

struct LibVector4;

/** Partial FieldEffect with vtable D_154E20 in main data, allocated from the Lib heap. */
class FieldParticleEffect : public FieldEffect
{
public:
    /** @brief Set state bit 4. */
    FieldParticleEffect()
    {
        unk20_4 = 1;
    }

    virtual ~FieldParticleEffect();

    /**
     * @brief Allocate the object's storage through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release the object's storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /**
     * @brief Claim up to count grid cells at a position and give each a random grey colour, the strength and a random
     * scale.
     * @param position Position of the cells.
     * @param count Cells to claim.
     * @param strength Value stored on each claimed cell.
     */
    void claim_grey_cells(const LibVector4* position, s32 count, float strength);

    /**
     * @brief Claim count particle cells at a position, each resting on the ground below it with a random scale and a
     *        randomly scaled and shifted copy of a velocity.
     * @param origin Position of the cells.
     * @param direction Velocity each cell starts from.
     * @param count Cells to claim.
     * @param bounces Flag stored on each cell.
     */
    void scatter_cells(const FieldVec4A* origin, const FieldVec4A* direction, s32 count, u8 bounces);

    /**
     * @brief Claim particle cells at a position and launch each with a random grey colour, a size and the direction
     *        scaled and jittered per axis.
     * @param origin Position to claim the cells at.
     * @param direction Base launch velocity.
     * @param count Number of cells to claim.
     */
    void launch_cells(const FieldVec4B* origin, const FieldVec4B* direction, s32 count);
};

/** 0x90-byte field list with its secondary list base at offset 0x14. */
class FieldEffectList : public FieldListObject, public FieldUpdateList
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object)
    {
        func_004DB570(object);
    }

    FieldEffectList()
    {
    }

    virtual ~FieldEffectList();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /** @brief Release the listed objects, detach this node and queue it for release. */
    virtual void release();

    /** @brief Advance the list's objects when their update conditions hold. */
    virtual void update();

    /** @brief Run every listed object's slot 0x2C handler. */
    void reset_objects();

    /** @brief Run every listed object's slot 0x38 handler. */
    void clear_objects();

    /** @brief Release every listed object: flagged ones through slot 0x28, the rest through their release handler. */
    void release_objects();

    /**
     * @brief Pass a flag to every listed object's slot 0x3C handler.
     * @param enabled Flag to pass.
     */
    void enable_objects(s32 enabled);

    /**
     * @brief Find the next listed object with a key.
     * @param key Key to look for.
     * @param after Object to continue after, or null to search from the start.
     * @return The object found, or null.
     */
    FieldEffect* find_object(u32 key, FieldEffect* after);

    u8 unk8c[4];
};

#endif
