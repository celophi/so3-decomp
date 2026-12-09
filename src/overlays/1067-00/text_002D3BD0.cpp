#include "include_asm.h"
#include "overlays/1067-00/text_002D3BD0.h"
#include "overlays/1067-00/text_00202240.h"
#include "main/resident_data.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/1067-00/text_002764D0.h"
#include "overlays/1067-00/field_class_1530A0.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/lib/renderer.h"

struct FieldReset2D4160
{
    u8 unk00[0x3C0];
    s32 unk3C0;
    s32 unk3C4;
    s32 unk3C8;
};

/** Partial receiver with an attached Field object at offset 0x40. */
typedef struct FieldAttached2D47A0
{
    u8 unk00[0x40];
    FieldListObject* unk40;
} FieldAttached2D47A0;

extern u8 D_30EC10[];

/**
 * @brief Delete an allocation and clear its slot.
 * @param allocation Slot holding the allocation; left unchanged when null.
 */
static inline void free_allocation(void*& allocation)
{
    if (allocation != 0)
    {
        ::operator delete(allocation);
        allocation = 0;
    }
}

/**
 * @brief Report this object's default list kind.
 * @return Always 14.
 */
s32 FieldBufferSlots::get_default_list_kind()
{
    return 14;
}

/** @brief Detach the object and queue it for disposal. */
void FieldBufferSlots::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Do nothing. */
void FieldBufferSlots::update()
{
}

/**
 * @brief Read the stored size for a buffer slot.
 * @param object Receiver containing the buffer slots.
 * @param index Slot index from zero to two; the caller supplies a valid index.
 * @return The stored signed size.
 */
s32 field_get_buffer_slot_size(const FieldBufferSlots* object, s32 index)
{
    return object->buffer_sizes[index];
}

/**
 * @brief Read the aligned pointer for a buffer slot.
 * @param object Receiver containing the buffer slots.
 * @param index Slot index from zero to two; the caller supplies a valid index.
 * @return The stored aligned pointer.
 */
void* field_get_aligned_buffer_slot(const FieldBufferSlots* object, s32 index)
{
    return object->aligned_buffers[index];
}

/**
 * @brief Attach an allocation to an empty buffer slot and store its aligned address.
 * @param object Receiver containing the three buffer slots.
 * @param allocation Allocation to attach.
 * @param size Allocation size; must be positive.
 * @param index Slot index from zero to two.
 * @return One when attached, or zero when rejected.
 */
u8 field_attach_buffer_slot(FieldBufferSlots* object, void* allocation, s32 size, s32 index)
{
    if (index < 0)
    {
        return 0;
    }

    if (index > 2)
    {
        return 0;
    }

    if (size <= 0)
    {
        return 0;
    }

    if (object->buffer_allocations[index] != 0)
    {
        return 0;
    }

    void*& buffer = object->buffer_allocations[index];
    object->buffer_sizes[index] = size;
    buffer = allocation;
    object->aligned_buffers[index] = (void*)(((u32)buffer + 127) & ~0x7F);
    return 1;
}

/**
 * @brief Find an indexed record in the attached resource chain.
 * @param object Receiver containing the resource allocation.
 * @param index Zero-based record index.
 * @return The requested record, or null if unavailable.
 */
FieldResourceRecord* field_find_resource_record(const FieldBufferSlots* object, s32 index)
{
    if (index < 0)
    {
        return 0;
    }

    if (object->block_chain_allocation == 0)
    {
        return 0;
    }

    FieldResourceRecord* record = (FieldResourceRecord*)(((u32)object->block_chain_allocation + 127) & ~0x7F);

    for (s32 position = 0; ; position++)
    {
        if (position == index)
        {
            return record;
        }

        record = record->next_offset == 0 ? 0 : (FieldResourceRecord*)((u8*)record + record->next_offset);

        if (record == 0)
        {
            break;
        }
    }

    return 0;
}

/**
 * @brief Store the chain size, then attach its allocation if the slot is empty.
 * The size is written even when the allocation cannot be attached.
 * @param object Receiver containing the resource allocation.
 * @param allocation Allocation to attach.
 * @param size Allocation size to store.
 * @return One when attached, or zero when rejected.
 */
u8 field_attach_resource_chain(FieldBufferSlots* object, void* allocation, s32 size)
{
    object->block_chain_size = size;

    if (object->block_chain_size <= 0)
    {
        return 0;
    }

    if (object->block_chain_allocation != 0)
    {
        return 0;
    }

    object->block_chain_allocation = allocation;
    return 1;
}

/**
 * @brief Read an allocation pointer aligned upward to 128 bytes.
 * @param object Receiver containing the allocation table.
 * @param raw_index Allocation slot index; only its low eight bits are used.
 * @return The aligned pointer, or null when the normalized index is 64 or greater.
 */
void* field_get_aligned_allocation(const FieldBufferSlots* object, u32 raw_index)
{
    u8 index = (u8)raw_index;

    if (index >= 64)
    {
        return 0;
    }

    return (void*)(((u32)object->allocations[index] + 127) & ~0x7F);
}

/**
 * @brief Queue an attached allocation and clear its slot.
 * @param object Receiver containing the allocation table.
 * @param index Allocation slot index.
 * @return One when the slot was cleared, or zero when it was empty or invalid.
 */
u8 field_queue_allocation_release(FieldBufferSlots* object, u8 index)
{
    if (index < 0)
    {
        return 0;
    }

    if (index >= 64)
    {
        return 0;
    }

    void* allocation = object->allocations[index];

    if (allocation == 0)
    {
        return 0;
    }

    resident_queue_allocation_release(g_resident_release_queues, allocation);
    object->allocations[index] = 0;
    return 1;
}

/**
 * @brief Attach a non-null allocation to an empty allocation slot.
 * @param object Receiver containing the allocation table.
 * @param allocation Allocation to attach.
 * @param index Allocation slot index.
 * @return One when attached, or zero when rejected.
 */
u8 field_attach_allocation(FieldBufferSlots* object, void* allocation, u8 index)
{
    if (allocation == 0)
    {
        return 0;
    }

    if (index < 0)
    {
        return 0;
    }

    if (index >= 64)
    {
        return 0;
    }

    if (object->allocations[index] != 0)
    {
        return 0;
    }

    object->allocations[index] = allocation;
    return 1;
}

/**
 * @brief Return the built-in DTT resource data.
 * @param object Callback receiver; unused.
 * @param raw_index Resource slot index; unused.
 * @return Address of the embedded DTT data.
 */
void* field_get_builtin_resource_data(void* object, u32 raw_index)
{
    return D_30EC10;
}

/** @brief Delete every attached allocation. */
FieldBufferSlots::~FieldBufferSlots()
{
    // TODO: each pointer is tested twice in the target; a guarded call to a null-checking helper is the shape that
    // gives both tests.
    if (block_chain_allocation != 0)
    {
        free_allocation(block_chain_allocation);
    }

    for (s32 i = 0; i < 64; i++)
    {
        if (allocations[i] != 0)
        {
            free_allocation(allocations[i]);
        }
    }

    for (s32 i = 0; i < 3; i++)
    {
        if (buffer_allocations[i] != 0)
        {
            free_allocation(buffer_allocations[i]);
        }
    }

    for (s32 i = 0; i < 4; i++)
    {
        if (unk144[i] != 0)
        {
            free_allocation(unk144[i]);
        }
    }
}

/** @brief Start with every slot empty. */
FieldBufferSlots::FieldBufferSlots()
{
    for (s32 i = 0; i < 64; i++)
    {
        allocations[i] = 0;
    }

    block_chain_allocation = 0;
    block_chain_size = 0;

    for (s32 i = 0; i < 3; i++)
    {
        buffer_allocations[i] = 0;
        aligned_buffers[i] = 0;
        buffer_sizes[i] = 0;
    }

    unk140 = 0;

    for (s32 i = 0; i < 4; i++)
    {
        unk144[i] = 0;
    }
}

/** Partial FieldClass150EB0 with vtable D_15B130 in main data. */
class FieldClass15B130 : public FieldClass150EB0
{
public:
    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Destroy the object. */
    virtual ~FieldClass15B130();
};

/** @brief Destroy the object. */
FieldClass15B130::~FieldClass15B130()
{
}

/**
 * @brief Clear three receiver fields after releasing attached resources.
 * @param object Receiver to reset.
 */
void func_002D4160(FieldReset2D4160* object)
{
    func_00202840(object);
    object->unk3C0 = 0;
    object->unk3C8 = 0;
    object->unk3C4 = 0;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002D3BD0", func_002D4190);

/**
 * @brief Detach and dispose of the attached object, then clear the pointer.
 * @param receiver Receiver with the attached object at offset 0x40.
 */
void func_002D47A0(void* receiver)
{
    FieldAttached2D47A0* object = (FieldAttached2D47A0*)receiver;

    if (object->unk40 != 0)
    {
        lib_object_detach_owner(object->unk40);
        object->unk40->func_001DD7B0();
        object->unk40 = 0;
    }
}

/**
 * @brief Create the node's occluder, place it and add it to the renderer's occluder list.
 * @param node Node receiving the occluder.
 * @param translation Occluder position.
 * @param orientation Occluder rotation quaternion.
 * @param half_width Half the occluder's width.
 * @param half_depth Half the occluder's depth.
 * @param flag Value for the occluder's flag byte.
 */
static inline void create_occluder(FieldLinkedAttached2D4A30* node, const LibVector4* translation,
                                   const LibVector4* orientation, float half_width, float half_depth, u8 flag)
{
    node->occluder = new (0) LibClass1734D0;

    if (node->occluder != 0)
    {
        node->occluder->set_translation_vector(translation);
        node->occluder->set_orientation(orientation);
        node->occluder->half_width = half_width;
        node->occluder->half_depth = half_depth;
        node->occluder->unk21c = flag;
        func_00431020(node->occluder);
        static_cast<LibRenderer*>(g_renderer)->unk40d8.append_node(node->occluder, -1);
    }
}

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
void func_002D47F0(FieldLinkedAttached2D4A30* node, s32 id, const LibVector4* translation, const LibVector4* orientation,
                   float half_width, float half_depth, u8 flag)
{
    create_occluder(node, translation, orientation, half_width, half_depth, flag);
    node->unk44 = id;
    copy_vector(&node->translation, translation);
    copy_vector(&node->orientation, orientation);
    node->half_width = half_width;
    node->half_depth = half_depth;
    node->unk50_0 = flag;
}

/**
 * @brief Rebuild every node's occluder from its remembered placement.
 * @param list Sentinel node of the list.
 */
void func_002D4930(FieldLinkedAttached2D4A30* list)
{
    FieldLinkedAttached2D4A30* current = list;

    for (;;)
    {
        current = current->next();

        if (list == current)
        {
            break;
        }

        create_occluder(current, &current->translation, &current->orientation, current->half_width,
                        current->half_depth, current->unk50_0);
    }
}

/**
 * @brief Detach and dispose of every node's occluder.
 * @param list Sentinel node of the list.
 */
void func_002D4A30(FieldLinkedAttached2D4A30* list)
{
    FieldLinkedAttached2D4A30* current = list;

    for (;;)
    {
        current = current->next();

        if (list == current)
        {
            break;
        }

        if (current->occluder == 0)
        {
            continue;
        }

        lib_object_detach_owner(current->occluder);
        current->occluder->destroy();
        current->occluder = 0;
    }
}

/**
 * @brief Detach and release every node with the given id.
 * @param list Sentinel node of the list.
 * @param id Id to remove.
 */
void func_002D4AA0(FieldLinkedAttached2D4A30* list, s32 id)
{
    FieldLinkedAttached2D4A30* node;
    FieldLinkedAttached2D4A30* current = list->next();

    for (;;)
    {
        node = current;

        if (current == 0 || list == current)
        {
            break;
        }

        current = current->next();

        if (id == node->unk44)
        {
            lib_object_detach_owner(node);
            node->func_001DD7B0();
        }
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002D3BD0", func_002D4B30);

/** @brief Destroy the object. */
FieldClass15B1D0::~FieldClass15B1D0()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 9.
 */
s32 FieldClass15B1D0::get_default_list_kind()
{
    return 9;
}

/** @brief Detach the object and add it to the resident release queue. */
void FieldClass15B1D0::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002D3BD0", update__16FieldClass15B1D0Fv);

/**
 * @brief Request a stop.
 * @param arg Unused.
 */
void FieldClass15B1D0::func_001DDB30(void* arg)
{
    stop_requested = 1;
}

/** @brief Queue resource 2 into a new buffer, add a FieldClass1530A0 reporting here and start the level fade. */
FieldClass15B1D0::FieldClass15B1D0()
{
    receiver.done = 0;
    u32 size = (resident_get_resource_size(g_resource_archive, 2) + 0x7FF) & ~0x7FF;
    void* previous_heap = resident_exchange_allocation_heap(0);
    buffer = new (0) u8[size];
    resident_exchange_allocation_heap(previous_heap);
    resident_queue_resource_request(g_resource_queue, 2, buffer, 0x80000001, 0x34BC1, &receiver, size, 0, 1);

    FieldClass1530A0* fade = new FieldClass1530A0(-1, 2);
    fade->unk18 = this;
    g_update_list->append_node(fade, -1);

    func_0027C180(g_field_context_ref->context->unk58, 100.0f, 0.0f);
    func_0027CB50(reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58), -1, 0, 0);
    g_field_context_ref->context->unkdd.unk5 = 1;
    stop_requested = 0;
    unk24 = 0;
}

