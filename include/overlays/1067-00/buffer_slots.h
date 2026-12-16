#ifndef SO3_OVERLAYS_1067_00_BUFFER_SLOTS_H
#define SO3_OVERLAYS_1067_00_BUFFER_SLOTS_H

#include "types.h"
#include "overlays/1067-00/animated_actor.h"

#ifdef __cplusplus
class FieldBufferSlots;
#else
typedef struct FieldBufferSlots FieldBufferSlots;
#endif

/** Partial header of a resource record linked by a byte offset. */
typedef struct FieldResourceRecord
{
    u8 unk00[8];
    u32 unk08;
    u32 next_offset;
} FieldResourceRecord;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Return whether the current field context's nested word at offset 0x5D4 is nonzero.
 * @param object Receiver or first argument; unused.
 * @return One if the nested word is nonzero, otherwise zero.
 */
s32 func_00291110(void* object);

/**
 * @brief Return the built-in DTT resource data.
 * @param object Callback receiver; unused.
 * @param raw_index Resource slot index; unused.
 * @return Address of the embedded DTT data.
 */
void* field_get_builtin_resource_data(void* object, u32 raw_index);

/**
 * @brief Clear attached objects in a circular list.
 * @param list Sentinel node of the list.
 */
void func_002D4A30(FieldClass150A20* list);

/**
 * @brief Rebuild every node's occluder from its remembered placement.
 * @param list Sentinel node of the list.
 */
void func_002D4930(FieldClass150A20* list);

/**
 * @brief Attach an allocation to an empty buffer slot and store its aligned address.
 * @param object Receiver containing the three buffer slots.
 * @param allocation Allocation to attach.
 * @param size Allocation size; must be positive.
 * @param index Slot index from zero to two.
 * @return One when attached, or zero when rejected.
 */
u8 field_attach_buffer_slot(FieldBufferSlots* object, void* allocation, s32 size, s32 index);

/**
 * @brief Read the stored size for a buffer slot.
 * @param object Receiver containing the buffer slots.
 * @param index Slot index from zero to two; the caller supplies a valid index.
 * @return The stored signed size.
 */
s32 field_get_buffer_slot_size(const FieldBufferSlots* object, s32 index);

/**
 * @brief Read the aligned pointer for a buffer slot.
 * @param object Receiver containing the buffer slots.
 * @param index Slot index from zero to two; the caller supplies a valid index.
 * @return The stored aligned pointer.
 */
void* field_get_aligned_buffer_slot(const FieldBufferSlots* object, s32 index);

/**
 * @brief Find an indexed record in the attached resource chain.
 * @param object Receiver containing the resource allocation.
 * @param index Zero-based record index.
 * @return The requested record, or null if unavailable.
 */
FieldResourceRecord* field_find_resource_record(const FieldBufferSlots* object, s32 index);

/**
 * @brief Store the chain size, then attach its allocation if the slot is empty.
 * The size is written even when the allocation cannot be attached.
 * @param object Receiver containing the resource allocation.
 * @param allocation Allocation to attach.
 * @param size Allocation size to store.
 * @return One when attached, or zero when rejected.
 */
u8 field_attach_resource_chain(FieldBufferSlots* object, void* allocation, s32 size);

/**
 * @brief Read an allocation pointer aligned upward to 128 bytes.
 * @param object Receiver containing the allocation table.
 * @param raw_index Allocation slot index; only its low eight bits are used.
 * @return The aligned pointer, or null when the normalized index is 64 or greater.
 */
void* field_get_aligned_allocation(const FieldBufferSlots* object, u32 raw_index);

/**
 * @brief Queue an attached allocation and clear its slot.
 * @param object Receiver containing the allocation table.
 * @param index Allocation slot index.
 * @return One when the slot was cleared, or zero when it was empty or invalid.
 */
u8 field_queue_allocation_release(FieldBufferSlots* object, u8 index);

/**
 * @brief Attach a non-null allocation to an empty allocation slot.
 * @param object Receiver containing the allocation table.
 * @param allocation Allocation to attach.
 * @param index Allocation slot index.
 * @return One when attached, or zero when rejected.
 */
u8 field_attach_allocation(FieldBufferSlots* object, void* allocation, u8 index);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
/** Partial FieldClass150EB0 with vtable D_15B130 in main data; func_001FE010 builds it. */
class FieldClass15B130 : public FieldClass150EB0
{
public:
    /** @brief Set type bit 0x40000 and clear the extra state, with 0.5 at offset 0x3D4. */
    FieldClass15B130()
    {
        unk78 |= 0x40000;
        unk3c0 = 0;
        unk3c8 = 0;
        unk3c4 = 0;
        unk3cc = 0;
        unk3d0 = 0;
        unk3d4 = 0.5f;
        unk3dc = 0;
        unk3d8 = 0;
        unk3e0_0 = 0;
    }

    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    virtual ~FieldClass15B130();

    /**
     * @brief Run the base handler, then clear unk3c0, unk3c8 and unk3c4.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void func_00204E40(s32 value);

    /**
     * @brief Animate the actor near the player: fade its two named models in while the player is close and out
     *        otherwise, spread them apart, bob the third model and play the approach sound once.
     */
    virtual void update();

    LibColorModel* unk3c0;
    LibColorModel* unk3c4;
    LibColorModel* unk3c8;
    float unk3cc;
    float unk3d0;
    float unk3d4;
    float unk3d8;
    float unk3dc;
    u8 unk3e0_0 : 1;
    u8 unk3e0_1_7 : 7;
    u8 unk3e1[0xF];
};

/** Field list object owning 64 allocations, a resource chain and three aligned buffer slots, with vtable D_15B110. */
class FieldBufferSlots : public FieldListObject
{
public:
    /** @brief Start with every slot empty. */
    FieldBufferSlots();

    /** @brief Delete every attached allocation. */
    virtual ~FieldBufferSlots();

    /**
     * @brief Report this object's default list kind.
     * @return Always 14.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and queue it for disposal. */
    virtual void func_001DD7B0();

    /** @brief Do nothing. */
    virtual void update();

    void* allocations[64];
    void* block_chain_allocation;
    s32 block_chain_size;
    void* buffer_allocations[3];
    void* aligned_buffers[3];
    s32 buffer_sizes[3];
    u8 unk140;
    void* unk144[4];
};
#endif

#endif
