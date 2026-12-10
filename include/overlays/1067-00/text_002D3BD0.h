#ifndef SO3_OVERLAYS_1067_00_TEXT_002D3BD0_H
#define SO3_OVERLAYS_1067_00_TEXT_002D3BD0_H

#include "types.h"
#include "overlays/1067-00/text_002CEAF0.h"

#ifdef __cplusplus
#include "overlays/1067-00/text_001DD3C0.h"
#include "overlays/1067-00/text_002CABC0.h"
#else
typedef struct FieldListObject FieldListObject;
#endif

#ifdef __cplusplus
/**
 * @brief Field list object that loads resource 2 into its own buffer, with vtable D_15B1D0 in main data.
 *
 * The 0x2C-byte object's FieldClass1DD400 base at offset 0x14 receives the
 * stop request; the receiver member at 0x18 is told when the read completes.
 */
class FieldClass15B1D0 : public FieldListObject, public FieldClass1DD400
{
public:
    FieldClass15B1D0();

    virtual ~FieldClass15B1D0();

    /**
     * @brief Report this object's default list kind.
     * @return Always 9.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and add it to the resident release queue. */
    virtual void func_001DD7B0();

    /** @brief Run the field shutdown once the load has finished and a stop was requested. */
    virtual void update();

    /**
     * @brief Request a stop.
     * @param arg Unused.
     */
    virtual void func_001DDB30(void* arg);

    FieldClass15AD20 receiver;
    u8* buffer;
    s32 stage;
    u8 stop_requested;
};
#endif

#ifdef __cplusplus
class LibClass1734D0;

/**
 * List object with vtable D_150A20 in main data that owns one renderer occluder and keeps its placement so the
 * occluder can be rebuilt.
 */
class FieldClass150A20 : public FieldListObject
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release the object's storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Start with no occluder and no id. */
    FieldClass150A20()
    {
        occluder = 0;
        unk44 = -1;
    }

    virtual ~FieldClass150A20();

    /**
     * @brief Read the next node in the list.
     * @return The next node, or the list's sentinel.
     */
    FieldClass150A20* next()
    {
        return static_cast<FieldClass150A20*>(unk08);
    }

    u8 unk14[0xC];
    LibVector4 translation;
    LibVector4 orientation;
    LibClass1734D0* occluder;
    s32 unk44;
    float half_width;
    float half_depth;
    u8 unk50_0 : 1;
    u8 unk51[0xF];
};
#else
typedef struct FieldClass150A20 FieldClass150A20;
#endif

#ifdef __cplusplus
extern "C" {
#endif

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
 * @brief Create the node's occluder and remember its placement.
 * @param node Node receiving the occluder.
 * @param id Value stored at offset 0x44.
 * @param translation Occluder position.
 * @param orientation Occluder rotation quaternion.
 * @param half_width Half the occluder's width.
 * @param half_depth Half the occluder's depth.
 * @param flag Value for the occluder's flag byte.
 */
void func_002D47F0(FieldClass150A20* node, s32 id, const LibVector4* translation, const LibVector4* orientation,
                   float half_width, float half_depth, u8 flag);

/**
 * @brief Rebuild every node's occluder from its remembered placement.
 * @param list Sentinel node of the list.
 */
void func_002D4930(FieldClass150A20* list);

/**
 * @brief Detach and release every node with the given id.
 * @param list Sentinel node of the list.
 * @param id Id to remove.
 */
void func_002D4AA0(FieldClass150A20* list, s32 id);

/**
 * @brief Detach and dispose of the attached object, then clear the pointer.
 * @param object Receiver with the attached object at offset 0x40.
 */
void func_002D47A0(void* object);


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
extern "C"
{
    s32 func_002D4B30(s32 resource_index, s32 flag);
}
#endif

#endif
