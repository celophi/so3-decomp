#include "include_asm.h"
#include "overlays/1067-00/text_002D3BD0.h"
#include "overlays/1067-00/field_class_15B130.h"
#include "overlays/1067-00/text_00202240.h"
#include "main/resident_data.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/1067-00/text_002764D0.h"
#include "overlays/1067-00/field_class_1530A0.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/text_002AE9E0.h"
#include "overlays/1067-00/text_001DED80.h"
#include "overlays/1067-00/text_0021DB80.h"
#include "overlays/1067-00/text_0026EE10.h"
#include "overlays/1067-00/text_00272360.h"
#include "overlays/1067-00/text_001ED7E0.h"
#include "overlays/1067-00/text_00257750.h"
#include "overlays/lib/model.h"
#include "main/sound_set.h"
#include "main/system.h"
#include "main/utility.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/text_0028E530.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/camera_context.h"
#include "main/sound.h"
#include "overlays/1067-00/field_frame.h"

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

/** @brief Destroy the object. */
FieldClass15B130::~FieldClass15B130()
{
}

/**
 * @brief Run the base handler, then clear unk3c0, unk3c8 and unk3c4.
 * @param value Release mode; the release ring passes zero.
 */
void FieldClass15B130::func_00204E40(s32 value)
{
    FieldClass150EB0::func_00204E40(value);
    unk3c0 = 0;
    unk3c8 = 0;
    unk3c4 = 0;
}

extern "C" s32 func_00202310(void* object);

extern const char D_31B0D8[];
extern const char D_31B0E0[];
extern const char D_31B0E8[];

/**
 * @brief Test the actor's unk204 flags.
 * @param actor Actor to test.
 * @param mask Flags to test.
 * @return One when any flag in the mask is set, otherwise zero.
 */
static inline u8 actor_test_flags(FieldClass150EB0* actor, u32 mask)
{
    return (actor->unk204 & mask) ? 1 : 0;
}

/**
 * @brief Animate the actor near the player: fade its two named models in while the player is close and out
 *        otherwise, spread them apart, bob the third model and play the approach sound once.
 */
void FieldClass15B130::update()
{
    if (g_field_context_ref->context->unkdd.unk6 || func_00291110(g_field_context_ref))
    {
        return;
    }

    if (!func_00204420())
    {
        if (unk3bb_0)
        {
            if (!func_00202310(this) && !actor_test_flags(this, 2))
            {
                unk20.y = func_00227840();
            }
            else
            {
                FieldClass1502E0* list = unk3a0;
                list->unk94 = -1;
                list->unk88 = 0;
            }
        }

        FieldClass150F90::update();
        return;
    }

    FieldClass150EB0::update();

    if (!unk7c)
    {
        return;
    }

    FieldClass150280* node = unk3a0->unk7c;

    if (node && node->unk14)
    {
        lib_animation_apply_frame(node->unk14, unk3d0, 0);
        unk3d0 = unk3d0 + field_frame_ticks();
    }

    bool near = false;
    FieldClass150F90* player = static_cast<FieldClass150F90*>(g_field_context_ref->context->unk18);

    FieldDelta delta = field_delta(player->unk20, unk20);

    if (field_length(delta) < 90.0f)
    {
        near = true;
    }

    if (!unk3c4 && unk7c)
    {
        unk3c4 = static_cast<LibColorModel*>(lib_find_named_entry(static_cast<LibEntryManager*>(unk7c), D_31B0D8));
    }

    if (!unk3c8 && unk7c)
    {
        unk3c8 = static_cast<LibColorModel*>(lib_find_named_entry(static_cast<LibEntryManager*>(unk7c), D_31B0E0));
    }

    if (near)
    {
        if (unk3d4 < 1.0f)
        {
            unk3d4 += 0.075f * field_frame_ticks();
        }

        if (unk3dc < 30.0f)
        {
            unk3dc += 1.5f * field_frame_ticks();
        }
    }
    else
    {
        if (unk3d4 > 0.5f)
        {
            unk3d4 -= 0.075f * field_frame_ticks();
        }

        if (unk3dc > 0.0f)
        {
            unk3dc -= 1.5f * field_frame_ticks();
        }
    }

    if (unk3c4 && unk3c8)
    {
        FieldVec4A vector(1.0f, 1.0f, 1.0f, unk3d4);
        unk3c4->LibColorModel::set_color_modulation(0, reinterpret_cast<const LibVector4*>(&vector));
        unk3c8->LibColorModel::set_color_modulation(0, reinterpret_cast<const LibVector4*>(&vector));
        vector = *reinterpret_cast<const FieldVec4A*>(&unk3c4->translation);
        vector.y = -unk3dc - 5.0f;
        unk3c4->set_translation_vector(reinterpret_cast<const LibVector4*>(&vector));
        vector = *reinterpret_cast<const FieldVec4A*>(&unk3c8->translation);
        vector.y = 5.0f + unk3dc;
        unk3c8->set_translation_vector(reinterpret_cast<const LibVector4*>(&vector));
    }

    if (!unk3c0)
    {
        if (unk7c)
        {
            unk3c0 = static_cast<LibColorModel*>(lib_find_named_entry(static_cast<LibEntryManager*>(unk7c), D_31B0E8));
        }
    }
    else
    {
        if (near)
        {
            if (unk3d8 > -130.0f)
            {
                unk3d8 -= 8.0f * field_frame_ticks();

                if (unk3d8 < -130.0f)
                {
                    unk3d8 = -130.0f;
                }
            }
        }
        else if (unk3d8 < 0.0f)
        {
            unk3d8 += 8.0f * field_frame_ticks();

            if (unk3d8 > 0.0f)
            {
                unk3d8 = 0.0f;
            }
        }

        unk3cc += 0.0628318548f * field_frame_ticks();

        if (unk3cc > 6.2831855f)
        {
            unk3cc = 0.0f;
        }

        FieldVec4A position = *reinterpret_cast<const FieldVec4A*>(&unk3c0->translation);
        position.y = unk3d8 + (-10.0f + 10.0f * lib_sine_degree9(unk3cc));
        unk3c0->set_translation_vector(reinterpret_cast<const LibVector4*>(&position));
    }

    if (near && !unk3e0_0)
    {
        unk3e0_0 = 1;
        resident_sound_play(g_sound, 0xB, 0, 0, 0x7F, 0x40, 0);
    }

    if (unk3e0_0 && unk3d8 >= 0.0f)
    {
        unk3e0_0 = false;
    }

    g_field_context_ref->context->unkdf_1 = near;
}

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
static inline void create_occluder(FieldClass150A20* node, const LibVector4* translation,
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
void func_002D47F0(FieldClass150A20* node, s32 id, const LibVector4* translation, const LibVector4* orientation,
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
void func_002D4930(FieldClass150A20* list)
{
    FieldClass150A20* current = list;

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
void func_002D4A30(FieldClass150A20* list)
{
    FieldClass150A20* current = list;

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
void func_002D4AA0(FieldClass150A20* list, s32 id)
{
    FieldClass150A20* node;
    FieldClass150A20* current = list->next();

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

extern "C" s16 D_30CD10[];

/**
 * @brief Pick the file key to load for a field resource: the next file key is matched against the ascending
 *        D_30CD10 list, ended by -1, and the auxiliary file offset is added.
 * @param resource_index Field resource descriptor index.
 * @param flag Nonzero to round down to the listed key below; zero to take the nearer of the two around it.
 * @return File key.
 */
s32 func_002D4B30(s32 resource_index, s32 flag)
{
    s16 key = D_303CB0[resource_index].file_key + 1;
    s16 result;
    s32 i;
    const s16* entry;

    i = 0;

    if (D_30CD10[0] != -1)
    {
        entry = D_30CD10;

        do
        {
            s32 value = key;

            if (value < *entry)
            {
                if (flag)
                {
                    if (i == 0)
                    {
                        result = D_30CD10[0];
                    }
                    else
                    {
                        result = D_30CD10[i - 1];
                    }
                }
                else if (i == 0)
                {
                    result = D_30CD10[i];
                }
                else
                {
                    s16 above = D_30CD10[i] - value;
                    s16 below = value - D_30CD10[i - 1];

                    if (below < above)
                    {
                        result = D_30CD10[i - 1];
                    }
                    else
                    {
                        result = D_30CD10[i];
                    }
                }

                break;
            }

            i++;
            entry++;
        } while (*entry != -1);
    }

    if (D_30CD10[i] == -1)
    {
        result = D_30CD10[i - 1];
    }

    return result + D_303CB0[resource_index].auxiliary_file_offset;
}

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

/** Partial field context member at offset 0x14 with an attached object at 0x300. */
struct FieldContextOwner2D4D80
{
    u8 unk00[0x300];
    FieldListObject* unk300;
};

/** @brief Run the field shutdown once the load has finished and a stop was requested. */
void FieldClass15B1D0::update()
{
    resident_get_entry_table(resident_get_system());
    ResidentContext* context = g_field_context_ref->context;
    FieldClass1522C0* manager = static_cast<FieldClass1522C0*>(context->unk34);

    switch (stage)
    {
    case 0:
        func_001DEF70(reinterpret_cast<FieldClass150060*>(context->unk04), 0);
        func_0027C020(g_field_context_ref->context->unk58);
        func_001DEF00(reinterpret_cast<FieldFlaggedListObject*>(g_field_context_ref->context->unk04));
        stage++;
        break;

    case 2:
    {
        if (func_0027B5F0(reinterpret_cast<FieldList27B5F0*>(context->unk58)))
        {
            return;
        }

        if (resident_sound_bank_set_get_pending(g_field_context_ref->context->unk24))
        {
            return;
        }

        reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->func_001DD730();
        static_cast<FieldClass154E90*>(g_field_context_ref->context->unk54)->func_001DD730();
        static_cast<FieldClass1505F0*>(g_field_context_ref->context->unk3c)->func_001DD730();
        g_field_context_ref->context->unk4c->func_001DD730();
        g_field_context_ref->context->unk68->func_001DD730();
        field_clear_object_slots(g_field_context_ref->context->object_slots);
        func_0021F760(manager);
        func_002D4A30(reinterpret_cast<FieldClass150A20*>(g_field_context_ref->context->unk68));

        FieldContextOwner2D4D80* owner = static_cast<FieldContextOwner2D4D80*>(g_field_context_ref->context->unk14);

        if (owner->unk300 != 0)
        {
            lib_object_detach_owner(owner->unk300);
            owner->unk300->func_001DD7B0();
            owner->unk300 = 0;
        }

        func_00258860(reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08), 0, 0);
        static_cast<LibRenderer*>(g_renderer)->unk4464->unkaf = 0;
        static_cast<LibRenderer*>(g_renderer)->unk4468->unkaf = 0;
        LibRendererExtra* extra = static_cast<LibRenderer*>(g_renderer)->extra;
        extra->enabled = 0;
        extra->display = 0;
        D_001B6550 = 0;
        stage++;
        break;
    }

    default:
        stage++;
        break;
    }

    if (stage > 2 && stop_requested && receiver.done)
    {
        lib_object_detach_owner(this);
        func_001DD7B0();
        g_field_context_ref->context->unk80 = buffer;
        g_update_list->append_node(new (0) FieldShutdownSequence, -1);
    }
}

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
    stage = 0;
}

