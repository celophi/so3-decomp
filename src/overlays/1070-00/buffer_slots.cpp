#include "include_asm.h"
#include "overlays/1070-00/text_002E55F0.h"
#include "overlays/1070-00/text_002649B0.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/1067-00/list_window.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/resource_widgets.h"
#include "overlays/1067-00/text_transform.h"
#include "vu0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/script_object.h"
#include "main/resident_data.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/camera_context.h"
#include "main/sound.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/window_base.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_windows.h"
#include "overlays/lib/color_fade.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/cequip/cequip.h"
#include "overlays/cstatus/text.h"
#include "overlays/cskill/text.h"
#include "overlays/citem/citem.h"
#include "overlays/cconfig/config_controller.h"
#include "overlays/cmc/cmc.h"
#include "overlays/ctactics/ctactics.h"
#include "overlays/cshop/cshop.h"
#include "overlays/citemcreation/item_creation_state.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/text_marker.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/path_motion.h"
#include "overlays/lib/vector.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/model_entries.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/tooltip_frame.h"
#include "gs.h"
#include "overlays/1067-00/status_damage.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/1067-00/resource_buffer_loader.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/shutdown_sequence.h"
#include "overlays/lib/depth_of_field.h"
#include "main/sound_set.h"
#include "main/utility.h"
#include "overlays/1067-00/row_containers.h"
#include "overlays/lib/widget_aggregate.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/list_indicator_inlines.h"
#include "overlays/1067-00/music_loader.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/field_sounds.h"
#include "sdk/main/libkernl_00121940.h"

extern void* D_001B6620;

void func_121E80(void* owner, void* object);

extern u8 D_329170[];

void func_4D7EB0(void* object);

/** Partial receiver with three zeroed words at offsets 0x3C0, 0x3C4, and 0x3C8. */
struct FieldZeroState3C0
{
    u8 unk00[0x3C0];
    u32 unk3c0;
    u32 unk3c4;
    u32 unk3c8;
};

s32 func_002EBA30(void* object)
{
    return 14;
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_002EBA40(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

void func_002EBA70(void* object)
{
}

/**
 * @brief Read the size of an indexed buffer slot.
 * @param index Slot index, from 0 through 2.
 * @return The stored buffer size.
 */
s32 FieldBufferSlots::get_buffer_slot_size(s32 index) const
{
    return buffer_sizes[index];
}

/**
 * @brief Read the aligned pointer of an indexed buffer slot.
 * @param index Slot index, from 0 through 2.
 * @return The stored aligned buffer pointer.
 */
void* FieldBufferSlots::get_aligned_buffer_slot(s32 index) const
{
    return aligned_buffers[index];
}

/**
 * @brief Attach an allocation to an empty buffer slot and store its aligned address.
 * @param allocation Allocation to attach.
 * @param size Allocation size; must be positive.
 * @param index Slot index from zero to two.
 * @return One when attached, or zero when rejected.
 */
u8 FieldBufferSlots::attach_buffer_slot(void* allocation, s32 size, s32 index)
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

    if (buffer_allocations[index] != 0)
    {
        return 0;
    }

    void*& buffer = buffer_allocations[index];
    buffer_sizes[index] = size;
    buffer = allocation;
    aligned_buffers[index] = (void*)(((u32)buffer + 127) & ~0x7F);
    return 1;
}

/**
 * @brief Find an indexed record by following relative offsets in the aligned resource allocation.
 * @param object Receiver containing the resource allocation.
 * @param index Zero-based record index.
 * @return The record header, or null if the allocation or indexed record is absent.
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
 * @brief Store a size and install the allocation if the size is positive and the slot is empty.
 * @param allocation Allocation to install.
 * @param size Allocation size to store.
 * @return One if the allocation was installed, otherwise zero.
 */
u8 FieldBufferSlots::attach_resource_chain(void* allocation, s32 size)
{
    block_chain_size = size;

    if (block_chain_size <= 0)
    {
        return 0;
    }

    if (block_chain_allocation != 0)
    {
        return 0;
    }

    block_chain_allocation = allocation;
    return 1;
}

void* field_get_aligned_allocation(const FieldBufferSlots* object, u8 index)
{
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

    if (index >= FIELD_BUFFER_ALLOCATION_COUNT)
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
 * @brief Install an allocation into an empty table entry.
 * @param allocation Non-null allocation to install.
 * @param index Table index, from 0 through 63.
 * @return One if the allocation was installed, otherwise zero.
 */
u8 FieldBufferSlots::attach_allocation(void* allocation, u8 index)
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

    if (allocations[index] != 0)
    {
        return 0;
    }

    allocations[index] = allocation;
    return 1;
}

void* func_002EBD10(void)
{
    return D_329170;
}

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

/** @brief Delete every attached allocation. */
FieldBufferSlots::~FieldBufferSlots()
{
    // TODO: each pointer is tested twice in the target; a guarded call to a null-checking helper is the shape that
    // gives both tests.
    if (block_chain_allocation != 0)
    {
        free_allocation(block_chain_allocation);
    }

    for (s32 i = 0; i < FIELD_BUFFER_ALLOCATION_COUNT; i++)
    {
        if (allocations[i] != 0)
        {
            free_allocation(allocations[i]);
        }
    }

    for (s32 i = 0; i < FIELD_BUFFER_SLOT_COUNT; i++)
    {
        if (buffer_allocations[i] != 0)
        {
            free_allocation(buffer_allocations[i]);
        }
    }

    for (s32 i = 0; i < FIELD_BUFFER_EXTRA_ALLOCATION_COUNT; i++)
    {
        if (extra_allocations[i] != 0)
        {
            free_allocation(extra_allocations[i]);
        }
    }
}

/** @brief Start with every slot empty. */
FieldBufferSlots::FieldBufferSlots()
{
    for (s32 i = 0; i < FIELD_BUFFER_ALLOCATION_COUNT; i++)
    {
        allocations[i] = 0;
    }

    block_chain_allocation = 0;
    block_chain_size = 0;

    for (s32 i = 0; i < FIELD_BUFFER_SLOT_COUNT; i++)
    {
        buffer_allocations[i] = 0;
        aligned_buffers[i] = 0;
        buffer_sizes[i] = 0;
    }

    buffers_attached = 0;

    for (s32 i = 0; i < FIELD_BUFFER_EXTRA_ALLOCATION_COUNT; i++)
    {
        extra_allocations[i] = 0;
    }
}

/** @brief Destroy the object. */
FieldSavePoint::~FieldSavePoint()
{
}

void func_002EBFC0(void* object)
{
    FieldZeroState3C0* state = (FieldZeroState3C0*)object;
    func_0026FEB0(object);
    state->unk3c0 = 0;
    state->unk3c8 = 0;
    state->unk3c4 = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/buffer_slots", func_002EBFF0);

/** @brief Detach and destroy the renderer occluder, if there is one. */
void FieldOccluder::release_renderer_occluder()
{
    if (occluder != 0)
    {
        lib_object_detach_owner(occluder);
        occluder->destroy();
        occluder = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/buffer_slots", func_002EC670);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/buffer_slots", func_002EC7B0);

/** @brief Drop every listed occluder's renderer occluder, keeping the nodes so it can be rebuilt. */
void FieldOccluderList::release_occluders()
{
    FieldListLinks* link = list_head();

    for (;;)
    {
        link = link->next;

        if (list_head() == link)
        {
            break;
        }

        FieldOccluder* current = static_cast<FieldOccluder*>(link);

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
 * @brief Detach and release every listed occluder with the given id.
 * @param id Id to remove.
 */
void FieldOccluderList::release_by_id(s32 id)
{
    FieldOccluder* node;
    FieldOccluder* current = static_cast<FieldOccluder*>(list_head()->next);

    for (;;)
    {
        node = current;

        if (current == 0 || list_head() == current)
        {
            break;
        }

        current = current->get_next();

        if (id == node->id)
        {
            lib_object_detach_owner(node);
            node->release();
        }
    }
}

extern s16 g_auxiliary_base_keys[];

/**
 * @brief Pick the auxiliary file key of a field resource: the key after the resource's file is matched against an
 *        ascending list of base keys ended by -1, and the resource's auxiliary file offset is added.
 * @param resource_index Field resource descriptor index.
 * @param flag Nonzero to round down to the listed key below; zero to take the nearer of the two around it.
 * @return File key.
 */
s32 field_auxiliary_file_key(s32 resource_index, s32 flag)
{
    s16 key = g_field_resources[resource_index].file_key + 1;
    s16 result;
    s32 i;
    const s16* entry;

    i = 0;

    if (g_auxiliary_base_keys[0] != -1)
    {
        entry = g_auxiliary_base_keys;

        do
        {
            s32 value = key;

            if (value < *entry)
            {
                if (flag)
                {
                    if (i == 0)
                    {
                        result = g_auxiliary_base_keys[0];
                    }
                    else
                    {
                        result = g_auxiliary_base_keys[i - 1];
                    }
                }
                else if (i == 0)
                {
                    result = g_auxiliary_base_keys[i];
                }
                else
                {
                    s16 above = g_auxiliary_base_keys[i] - value;
                    s16 below = value - g_auxiliary_base_keys[i - 1];

                    if (below < above)
                    {
                        result = g_auxiliary_base_keys[i - 1];
                    }
                    else
                    {
                        result = g_auxiliary_base_keys[i];
                    }
                }

                break;
            }

            i++;
            entry++;
        } while (*entry != -1);
    }

    if (g_auxiliary_base_keys[i] == -1)
    {
        result = g_auxiliary_base_keys[i - 1];
    }

    return result + g_field_resources[resource_index].auxiliary_file_offset;
}
