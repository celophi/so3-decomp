#ifndef SO3_OVERLAYS_1067_00_BUFFER_SLOTS_H
#define SO3_OVERLAYS_1067_00_BUFFER_SLOTS_H

#include "types.h"
#include "overlays/1067-00/animated_actor.h"

class FieldBufferSlots;

enum
{
    FIELD_BUFFER_ALLOCATION_COUNT = 64,
    FIELD_BUFFER_SLOT_COUNT = 3,
    FIELD_BUFFER_EXTRA_ALLOCATION_COUNT = 4
};

/** Partial header of a resource record linked by a byte offset. */
struct FieldResourceRecord
{
    u8 unk00[8];
    u32 size;
    u32 next_offset;
};

/**
 * @brief Test whether the event-skip prompt is open.
 * @param object Unused.
 * @return One while the field script shows the prompt, otherwise zero.
 */
s32 field_event_skip_prompt_open(void* object);

/**
 * @brief Return the built-in DTT resource data.
 * @param object Callback receiver; unused.
 * @param raw_index Resource slot index; unused.
 * @return Address of the embedded DTT data.
 */
void* field_get_builtin_resource_data(void* object, u32 raw_index);

/**
 * @brief Find an indexed record in the attached resource chain.
 * @param object Receiver containing the resource allocation.
 * @param index Zero-based record index.
 * @return The requested record, or null if unavailable.
 */
FieldResourceRecord* field_find_resource_record(const FieldBufferSlots* object, s32 index);

#ifdef SO3_FIELD_1070
/**
 * @brief Read an allocation pointer rounded up to a 128-byte boundary.
 * @param object Receiver containing the allocation table.
 * @param index Allocation index.
 * @return The aligned pointer, or null if the index is outside the table.
 */
void* field_get_aligned_allocation(const FieldBufferSlots* object, u8 index);
#else
/**
 * @brief Read an allocation pointer aligned upward to 128 bytes.
 * @param object Receiver containing the allocation table.
 * @param raw_index Allocation slot index; only its low eight bits are used.
 * @return The aligned pointer, or null when the normalized index is 64 or greater.
 */
void* field_get_aligned_allocation(const FieldBufferSlots* object, u32 raw_index);
#endif

/**
 * @brief Queue an attached allocation and clear its slot.
 * @param object Receiver containing the allocation table.
 * @param index Allocation slot index.
 * @return One when the slot was cleared, or zero when it was empty or invalid.
 */
u8 field_queue_allocation_release(FieldBufferSlots* object, u8 index);

/**
 * @brief Save point: its metal00, metal01 and DummyPitching models react to the player coming within 90 units, and
 *        while the player is that close the main menu offers saving.
 *
 * Vtable D_15B130 in main data; add_save_point builds it from resource 0xF80C.
 */
class FieldSavePoint : public FieldAnimatedActor
{
public:
    /** @brief Set type bit 0x40000 and start with no models found and the metal models half transparent. */
    FieldSavePoint()
    {
        type_flags |= FIELD_TYPE_PROXIMITY_ACTOR;
        pitching_model = 0;
        metal01_model = 0;
        metal00_model = 0;
        bob_phase = 0;
        animation_frame = 0;
        metal_alpha = 0.5f;
        metal_spread = 0;
        pitching_offset = 0;
        approach_sound_played = 0;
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

    virtual ~FieldSavePoint();

    /**
     * @brief Run the base handler, then forget the three models looked up in the scene.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void unload(s32 value);

    /**
     * @brief Animate the actor near the player: fade its two named models in while the player is close and out
     *        otherwise, spread them apart, bob the third model, play the approach sound once and record whether the
     *        player is near a save point.
     */
    virtual void update();

    LibColorModel* pitching_model;
    LibColorModel* metal00_model;
    LibColorModel* metal01_model;
    float bob_phase;
    float animation_frame;
    float metal_alpha;
    float pitching_offset;
    float metal_spread;
    u8 approach_sound_played : 1;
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
    virtual void release();

    /** @brief Do nothing. */
    virtual void update();

    /**
     * @brief Read the stored size for a buffer slot.
     * @param index Slot index from zero to two; the caller supplies a valid index.
     * @return The stored signed size.
     */
    s32 get_buffer_slot_size(s32 index) const;

    /**
     * @brief Read the aligned pointer for a buffer slot.
     * @param index Slot index from zero to two; the caller supplies a valid index.
     * @return The stored aligned pointer.
     */
    void* get_aligned_buffer_slot(s32 index) const;

    /**
     * @brief Attach an allocation to an empty buffer slot and store its aligned address.
     * @param allocation Allocation to attach.
     * @param size Allocation size; must be positive.
     * @param index Slot index from zero to two.
     * @return One when attached, or zero when rejected.
     */
    u8 attach_buffer_slot(void* allocation, s32 size, s32 index);

    /**
     * @brief Store the chain size, then attach its allocation if the slot is empty.
     * The size is written even when the allocation cannot be attached.
     * @param allocation Allocation to attach.
     * @param size Allocation size to store.
     * @return One when attached, or zero when rejected.
     */
    u8 attach_resource_chain(void* allocation, s32 size);

    /**
     * @brief Attach a non-null allocation to an empty allocation slot.
     * @param allocation Allocation to attach.
     * @param index Allocation slot index.
     * @return One when attached, or zero when rejected.
     */
    u8 attach_allocation(void* allocation, u8 index);

    void* allocations[FIELD_BUFFER_ALLOCATION_COUNT];
    void* block_chain_allocation;
    s32 block_chain_size;
    void* buffer_allocations[FIELD_BUFFER_SLOT_COUNT];
    void* aligned_buffers[FIELD_BUFFER_SLOT_COUNT];
    s32 buffer_sizes[FIELD_BUFFER_SLOT_COUNT];
    u8 buffers_attached;
    void* extra_allocations[FIELD_BUFFER_EXTRA_ALLOCATION_COUNT];
};

#endif
