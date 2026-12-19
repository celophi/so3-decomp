#include "include_asm.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/field_change.h"
#include "main/resident_data.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/heap_probe.h"
#include "main/utility.h"
#include "overlays/1067-00/resource_requests.h"
#include "overlays/1067-00/menu_runtime.h"

/** Prefix of the menu manager: the running menu controller, the menu id and its argument. */
struct FieldMenuManager
{
    u8 unk00[0x14];
    FieldMenuController* state;
    u8 menu;
    u8 unk19;
    u16 argument;
};

/** Prefix of the resident menu runtime, holding the menu manager. */
struct FieldMenuRuntime
{
    u8 unk00[0x10];
    FieldMenuManager* manager;
};

extern FieldMenuRuntime* D_001B643C;

extern void* D_001B5FC0[];

/**
 * @brief Report this object's default list kind.
 * @return Always 4.
 */
s32 FieldResourceRequestHandler::get_default_list_kind()
{
    return 4;
}

void FieldResourceRequestHandler::release()
{
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Cancel the listed keyed loaders, initialize the request, and append its new loader.
 * @param file_key File key to request.
 * @param mode FIELD_REQUEST_MODE_OVERLAY decodes the file into the overlay area and starts it; other values
 *        retain the completed loader for the menu.
 * @return Created loader, or null when allocation fails.
 */
FieldKeyedResourceLoader* FieldResourceRequestHandler::field_start_keyed_resource_request(s32 file_key, u8 mode)
{
    static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list)->field_request_loader_removal(FIELD_LOAD_KIND_KEYED);
    notification_pending = 1;
    this->file_key = file_key;
    request_completed = 0;
    request_mode = mode;

    if (mode == FIELD_REQUEST_MODE_OVERLAY)
    {
        overlay_ready = 0;
    }
    else
    {
        overlay_ready = 1;
        overlay_was_ready = 1;
    }

    request_loader = new(0) FieldKeyedResourceLoader(this->file_key);

    if (!request_loader)
    {
        return 0;
    }

    request_loader->completion_callback = static_cast<FieldCallback*>(this);
    static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list)->append_node(request_loader, -1);
    return request_loader;
}

/**
 * @brief Reinsert a listed keyed loader for the stored key, or create and insert one when absent.
 */
void FieldResourceRequestHandler::update()
{
    FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list);
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&static_cast<LibUpdateList&>(*manager));
    bool found = false;

    if (request_completed != 1 && (request_completed != 0 || request_mode != FIELD_REQUEST_MODE_OVERLAY || overlay_ready != 1))
    {
        s32 key = file_key;

        if (key > 0 && notification_pending == 1)
        {
            for (;;)
            {
                node = node->next;

                if (null_node(node) || static_cast<void*>(&static_cast<LibUpdateList&>(*manager)) == node)
                {
                    break;
                }

                FieldKeyedResourceLoader* loader = static_cast<FieldKeyedResourceLoader*>(node);

                if (loader->get_load_kind() == FIELD_LOAD_KIND_KEYED && key == loader->file_key)
                {
                    lib_object_detach_owner(loader);
                    manager->insert(loader);
                    found = true;
                    break;
                }
            }

            if (found == false)
            {
                prefetch_loader = new(0) FieldKeyedResourceLoader(key);

                if (prefetch_loader)
                {
                    manager->insert(prefetch_loader);
                }
            }
        }
    }
}

/**
 * @brief Handle a completed request buffer in the base receiver.
 * @param buffer Completed buffer; unused.
 * @return Always zero.
 */
s32 FieldMenuController::on_resource_loaded(void* buffer)
{
    return 0;
}

/**
 * @brief Test whether an allocation slot is occupied.
 * @param slots Buffer owner.
 * @param index Slot index.
 * @return True when occupied.
 */
static inline bool field_has_allocation(const FieldBufferSlots* slots, u8 index)
{
    return slots->allocations[index] != 0;
}

/**
 * @brief Test whether the resource allocation is attached.
 * @param slots Buffer owner.
 * @return True when attached.
 */
static inline bool field_has_resource(const FieldBufferSlots* slots)
{
    return slots->block_chain_allocation != 0;
}

/**
 * @brief Test whether an aligned buffer slot is occupied.
 * @param slots Buffer owner.
 * @param index Slot index.
 * @return True when occupied.
 */
static inline bool field_has_slot_buffer(const FieldBufferSlots* slots, s32 index)
{
    return slots->buffer_allocations[index] != 0;
}

/**
 * @brief Align an allocation address upward to 128 bytes.
 * @param allocation Allocation address.
 * @return Aligned address.
 */
static inline void* field_aligned_buffer(u8* allocation)
{
    return reinterpret_cast<void*>(((u32)allocation + 0x7F) & ~0x7F);
}

/**
 * @brief Advance along a resource chain and read the selected payload size.
 * @param source Resource pointer advanced while following relative links.
 * @param index Number of links to follow.
 * @return Selected payload size, or zero when the chain ends.
 */
static inline s32 field_resource_size(FieldResourceRecord*& source, s32 index)
{
    for (s32 position = 0; position < index; position++)
    {
        if (!source->next_offset)
        {
            return 0;
        }

        source = reinterpret_cast<FieldResourceRecord*>(reinterpret_cast<u8*>(source) + source->next_offset);
    }

    if (!source)
    {
        return 0;
    }

    return source->size;
}

/**
 * @brief Decode a resource after reading its source record address.
 * @param loader Completed record loader.
 * @param allocation Allocation whose aligned address receives the resource.
 * @param index Resource index.
 * @return Decode result.
 */
static inline s32 field_decode_resource(FieldResourceLoader* loader, u8* allocation, s32 index)
{
    ResidentResourceHeader* source = reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address());
    return resident_decode_resource_block(g_resident_resource_decoder, source, field_aligned_buffer(allocation), index);
}

/**
 * @brief Fill the main and shop menus' missing resource slots, retrying allocations on the alternate heap.
 * @param loader Completed record loader.
 * @return 1 when loading completes, or 0 when the loader or decoding fails.
 */
s32 FieldResourceRequestHandler::attach_resource_group(FieldResourceLoader* loader)
{
    if (!loader)
    {
        return 0;
    }

    bool present_1 = field_has_allocation(buffer_slots, 0);

    if (!present_1)
    {
        u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
            reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), 1, 1);

        if (!allocation)
        {
            void* previous_heap = resident_exchange_allocation_heap(0);
            allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
                reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), 1, 1);
            resident_exchange_allocation_heap(previous_heap);
        }

        if (!allocation || !field_decode_resource(loader, allocation, 1))
        {
            resident_find_resource_block(g_resident_resource_decoder,
                reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), 1);
            field_decode_resource(loader, allocation, 1);

            if (allocation)
            {
                delete allocation;
            }

            return 0;
        }

        u8 attached = buffer_slots->field_attach_allocation(allocation, 0);

        if (!attached)
        {
            delete[] allocation;
        }
    }

    bool present_2 = field_has_allocation(buffer_slots, 11);

    if (!present_2)
    {
        u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
            reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), 2, 1);

        if (!allocation)
        {
            void* previous_heap = resident_exchange_allocation_heap(0);
            allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
                reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), 2, 1);
            resident_exchange_allocation_heap(previous_heap);
        }

        if (!allocation || !field_decode_resource(loader, allocation, 2))
        {
            resident_find_resource_block(g_resident_resource_decoder,
                reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), 2);
            field_decode_resource(loader, allocation, 2);

            if (allocation)
            {
                delete allocation;
            }

            return 0;
        }

        u8 attached = buffer_slots->field_attach_allocation(allocation, 11);

        if (!attached)
        {
            delete[] allocation;
        }
    }

    for (s32 slot = 0, index = 3; index < 11; index++, slot++)
    {
        bool present = field_has_allocation(buffer_slots, slot + 1);

        if (!present)
        {
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
                reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), index, 1);

            if (!allocation)
            {
                void* previous_heap = resident_exchange_allocation_heap(0);
                allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
                    reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), index, 1);
                resident_exchange_allocation_heap(previous_heap);
            }

            if (!allocation || !field_decode_resource(loader, allocation, index))
            {
                resident_find_resource_block(g_resident_resource_decoder,
                    reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), index);
                field_decode_resource(loader, allocation, index);

                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->field_attach_allocation(allocation, slot + 1);

            if (!attached)
            {
                delete[] allocation;
            }
        }
    }

    bool present_11 = field_has_allocation(buffer_slots, 12);

    if (!present_11)
    {
        u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
            reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), 11, 1);

        if (!allocation)
        {
            void* previous_heap = resident_exchange_allocation_heap(0);
            allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
                reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), 11, 1);
            resident_exchange_allocation_heap(previous_heap);
        }

        if (!allocation || !field_decode_resource(loader, allocation, 11))
        {
            resident_find_resource_block(g_resident_resource_decoder,
                reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), 11);
            field_decode_resource(loader, allocation, 11);

            if (allocation)
            {
                delete allocation;
            }

            return 0;
        }

        u8 attached = buffer_slots->field_attach_allocation(allocation, 12);

        if (!attached)
        {
            delete[] allocation;
        }
    }

    bool resource_present = field_has_resource(buffer_slots);

    if (!resource_present)
    {
        FieldResourceRecord* source;
        FieldResourceRequest* record = loader->requests;
        source = reinterpret_cast<FieldResourceRecord*>(record->buffer_address());

        for (s32 position = 0; position < 12; position++)
        {
            if (!source->next_offset)
            {
                return 0;
            }

            source = reinterpret_cast<FieldResourceRecord*>(reinterpret_cast<u8*>(source) + source->next_offset);
        }

        if (!source)
        {
            return 0;
        }

        s32 size = source->size;
        u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
            reinterpret_cast<ResidentResourceHeader*>(record->buffer_address()), 12, 1);

        if (!allocation)
        {
            void* previous_heap = resident_exchange_allocation_heap(0);
            allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
                reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), 12, 1);
            resident_exchange_allocation_heap(previous_heap);
        }

        if (!allocation || !field_decode_resource(loader, allocation, 12))
        {
            resident_find_resource_block(g_resident_resource_decoder,
                reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), 12);
            field_decode_resource(loader, allocation, 12);

            if (allocation)
            {
                delete allocation;
            }

            return 0;
        }

        u8 attached = buffer_slots->field_attach_resource_chain(allocation, size);

        if (!attached)
        {
            delete[] allocation;
        }
    }

    s32 resource_index;

    for (s32 slot = 0; slot < 3; slot++)
    {
        bool present = field_has_slot_buffer(buffer_slots, slot);

        if (!present)
        {
            resource_index = slot + 13;
            FieldResourceRecord* source;
            FieldResourceRequest* record = loader->requests;
            source = reinterpret_cast<FieldResourceRecord*>(record->buffer_address());
            s32 size = field_resource_size(source, resource_index);
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
                reinterpret_cast<ResidentResourceHeader*>(record->buffer_address()), resource_index, 1);

            if (!allocation)
            {
                void* previous_heap = resident_exchange_allocation_heap(0);
                allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
                    reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), resource_index, 1);
                resident_exchange_allocation_heap(previous_heap);
            }

            if (!allocation || !field_decode_resource(loader, allocation, resource_index))
            {
                resident_find_resource_block(g_resident_resource_decoder,
                    reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), resource_index);
                field_decode_resource(loader, allocation, resource_index);

                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->field_attach_buffer_slot(allocation, size, slot);

            if (!attached)
            {
                delete[] allocation;
            }
        }
    }

    buffer_slots->buffers_attached = 1;
    s32 index;
    u8* allocation;
    void* previous_heap;
    s32 slot;

    for (slot = 0, index = 16; index < 24; index++, slot++)
    {
        bool present = field_has_allocation(buffer_slots, slot + 49);

        if (!present)
        {
            allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
                reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), index, 1);

            if (!allocation)
            {
                previous_heap = resident_exchange_allocation_heap(0);
                allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
                    reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), index, 1);
                resident_exchange_allocation_heap(previous_heap);
            }

            if (!allocation || !field_decode_resource(loader, allocation, index))
            {
                resident_find_resource_block(g_resident_resource_decoder,
                    reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), index);
                field_decode_resource(loader, allocation, index);

                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->field_attach_allocation(allocation, slot + 49);

            if (!attached)
            {
                delete[] allocation;
            }
        }
    }

    for (s32 slot = 0; slot < 2; slot++)
    {
        bool present = field_has_allocation(buffer_slots, slot + 9);

        if (!present)
        {
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
                reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), slot + 24, 1);

            if (!allocation)
            {
                void* previous_heap = resident_exchange_allocation_heap(0);
                allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
                    reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), slot + 24, 1);
                resident_exchange_allocation_heap(previous_heap);
            }

            if (!allocation || !field_decode_resource(loader, allocation, slot + 24))
            {
                resident_find_resource_block(g_resident_resource_decoder,
                    reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), slot + 24);
                field_decode_resource(loader, allocation, slot + 24);

                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->field_attach_allocation(allocation, slot + 9);

            if (!attached)
            {
                delete[] allocation;
            }
        }
    }

    for (s32 slot = 0; slot < 2; slot++)
    {
        bool present = field_has_allocation(buffer_slots, slot + 57);

        if (!present)
        {
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
                reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), slot + 26, 1);

            if (!allocation)
            {
                void* previous_heap = resident_exchange_allocation_heap(0);
                allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
                    reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), slot + 26, 1);
                resident_exchange_allocation_heap(previous_heap);
            }

            if (!allocation || !field_decode_resource(loader, allocation, slot + 26))
            {
                resident_find_resource_block(g_resident_resource_decoder,
                    reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), slot + 26);
                field_decode_resource(loader, allocation, slot + 26);

                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->field_attach_allocation(allocation, slot + 57);

            if (!attached)
            {
                delete[] allocation;
            }
        }
    }

    return 1;
}

/**
 * @brief Decode and attach the item creation menu's resource buffers.
 * @param loader Completed record loader.
 * @return One when the required resources have been processed, otherwise zero.
 */
s32 FieldResourceRequestHandler::attach_resource_buffers(FieldResourceLoader* loader)
{
    if (!loader)
    {
        return 0;
    }

    {
        bool present = field_has_allocation(buffer_slots, 0);

        if (!present)
        {
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
                reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), 1, 1);
            ResidentResourceHeader* decoded_source = reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address());

            if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), 1))
            {
                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->field_attach_allocation(allocation, 0);

            if (!attached)
            {
                delete[] allocation;
            }
        }
    }

    {
        bool present = field_has_allocation(buffer_slots, 11);

        if (!present)
        {
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
                reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), 2, 1);
            ResidentResourceHeader* decoded_source = reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address());

            if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), 2))
            {
                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->field_attach_allocation(allocation, 11);

            if (!attached)
            {
                delete[] allocation;
            }
        }
    }

    {
        bool present = field_has_allocation(buffer_slots, 13);

        if (!present)
        {
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
                reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), 3, 1);
            ResidentResourceHeader* decoded_source = reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address());

            if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), 3))
            {
                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->field_attach_allocation(allocation, 13);

            if (!attached)
            {
                delete[] allocation;
            }
        }
    }

    bool resource_present = field_has_resource(buffer_slots);

    if (!resource_present)
    {
        FieldResourceRecord* source;
        FieldResourceRequest* record = loader->requests;
        source = reinterpret_cast<FieldResourceRecord*>(record->buffer_address());

        for (s32 position = 0; position < 4; position++)
        {
            if (!source->next_offset)
            {
                return 0;
            }

            source = reinterpret_cast<FieldResourceRecord*>(reinterpret_cast<u8*>(source) + source->next_offset);
        }

        if (!source)
        {
            return 0;
        }

        s32 size = source->size;
        u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
            reinterpret_cast<ResidentResourceHeader*>(record->buffer_address()), 4, 1);
        ResidentResourceHeader* decoded_source = reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address());

        if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), 4))
        {
            if (allocation)
            {
                delete allocation;
            }

            return 0;
        }

        u8 attached = buffer_slots->field_attach_resource_chain(allocation, size);

        if (!attached)
        {
            delete[] allocation;
        }
    }

    for (s32 slot = 0; slot < 38; slot++)
    {
        u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
            reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), slot + 5, 1);
        ResidentResourceHeader* decoded_source = reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address());

        if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), slot + 5))
        {
            if (allocation)
            {
                delete allocation;
            }

            return 0;
        }

        u8 attached = buffer_slots->field_attach_allocation(allocation, (u8)(slot + 21));

        if (!attached)
        {
            delete[] allocation;
        }
    }

    {
        bool present = field_has_allocation(buffer_slots, 14);

        if (!present)
        {
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
                reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), 43, 1);
            ResidentResourceHeader* decoded_source = reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address());

            if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), 43))
            {
                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->field_attach_allocation(allocation, 14);

            if (!attached)
            {
                delete[] allocation;
            }
        }
    }

    return 1;
}

/**
 * @brief Attach the status menu's decoded resources to the remaining allocation slots.
 * @param loader Completed record loader.
 * @return 1 when loading completes, or 0 when the loader or decoding fails.
 */
s32 FieldResourceRequestHandler::attach_additional_resources(FieldResourceLoader* loader)
{
    if (!loader)
    {
        return 0;
    }

    u16 secondary_index = 0;

    for (s32 index = 0; index < 10; index++)
    {
        if (index < 8)
        {
            bool present = field_has_allocation(buffer_slots, index + 15);

            if (!present)
            {
                u16 resource_index = index + 1;
                u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
                    reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), resource_index, 1);
                ResidentResourceHeader* decoded_source = reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address());

                if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), resource_index))
                {
                    if (allocation)
                    {
                        delete allocation;
                    }

                    return 0;
                }

                u8 attached = buffer_slots->field_attach_allocation(allocation, index + 15);

                if (!attached)
                {
                    delete[] allocation;
                }
            }
        }
        else
        {
            s32 slot = secondary_index + 59;
            bool present = field_has_allocation(buffer_slots, slot);

            if (!present)
            {
                u16 resource_index = index + 1;
                u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
                    reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), resource_index, 1);
                ResidentResourceHeader* decoded_source = reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address());

                if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), resource_index))
                {
                    if (allocation)
                    {
                        delete allocation;
                    }

                    return 0;
                }

                u8 attached = buffer_slots->field_attach_allocation(allocation, slot);
                secondary_index++;

                if (!attached)
                {
                    delete[] allocation;
                }
            }
        }
    }

    for (s32 index = 0; index < 2; index++)
    {
        bool present = field_has_allocation(buffer_slots, index + 23);

        if (!present)
        {
            u16 resource_index = index + 11;
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
                reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), resource_index, 1);
            ResidentResourceHeader* decoded_source = reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address());

            if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), resource_index))
            {
                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->field_attach_allocation(allocation, index + 23);

            if (!attached)
            {
                delete[] allocation;
            }
        }
    }

    return 1;
}

/**
 * @brief Decode the card menu's missing resource allocations into the owner's buffer slots.
 * @param loader Completed record loader.
 * @return One after processing the resource slots, or zero on decode failure.
 */
s32 FieldResourceRequestHandler::fill_aligned_slots(FieldResourceLoader* loader)
{
    if (!loader)
    {
        return 0;
    }

    bool present = field_has_allocation(buffer_slots, 11);

    if (!present)
    {
        u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder, reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), 1, 1);
        ResidentResourceHeader* decoded_source = reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address());

        if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), 1))
        {
            if (allocation)
            {
                delete allocation;
            }

            return 0;
        }

        u8 attached = buffer_slots->field_attach_allocation(allocation, 11);

        if (!attached)
        {
            delete[] allocation;
        }
    }

    for (s32 slot = 0; slot < 8; slot++)
    {
        bool present = field_has_allocation(buffer_slots, slot + 1);

        if (!present)
        {
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder, reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), slot + 2, 1);
            ResidentResourceHeader* decoded_source = reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address());

            if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), slot + 2))
            {
                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->field_attach_allocation(allocation, slot + 1);

            if (!attached)
            {
                delete[] allocation;
            }
        }
    }

    bool resource_present = field_has_resource(buffer_slots);

    if (!resource_present)
    {
        FieldResourceRecord* source;
        FieldResourceRequest* record = loader->requests;
        source = reinterpret_cast<FieldResourceRecord*>(record->buffer_address());
        s32 size = field_resource_size(source, 10);
        u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder, reinterpret_cast<ResidentResourceHeader*>(record->buffer_address()), 10, 1);
        ResidentResourceHeader* decoded_source = reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address());

        if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), 10))
        {
            if (allocation)
            {
                delete allocation;
            }

            return 0;
        }

        u8 attached = buffer_slots->field_attach_resource_chain(allocation, size);

        if (!attached)
        {
            delete[] allocation;
        }
    }

    s32 index;

    for (s32 slot = 0; slot < 3; slot++)
    {
        bool present = field_has_slot_buffer(buffer_slots, slot);

        if (!present)
        {
            index = slot + 11;
            FieldResourceRecord* source;
            FieldResourceRequest* record = loader->requests;
            source = reinterpret_cast<FieldResourceRecord*>(record->buffer_address());
            s32 size = field_resource_size(source, index);
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder, reinterpret_cast<ResidentResourceHeader*>(record->buffer_address()), index, 1);
            ResidentResourceHeader* decoded_source = reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address());

            if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), index))
            {
                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->field_attach_buffer_slot(allocation, size, slot);

            if (!attached)
            {
                delete[] allocation;
            }
        }
    }

    buffer_slots->buffers_attached = 1;

    for (s32 slot = 0; slot < 2; slot++)
    {
        bool present = field_has_allocation(buffer_slots, slot + 9);

        if (!present)
        {
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder, reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), slot + 14, 1);
            ResidentResourceHeader* decoded_source = reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address());

            if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), slot + 14))
            {
                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->field_attach_allocation(allocation, slot + 9);

            if (!attached)
            {
                delete[] allocation;
            }
        }
    }

    for (s32 slot = 0; slot < 10; slot++)
    {
        bool present = field_has_allocation(buffer_slots, slot + 49);

        if (!present)
        {
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder, reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), slot + 16, 1);
            ResidentResourceHeader* decoded_source = reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address());

            if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), slot + 16))
            {
                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->field_attach_allocation(allocation, slot + 49);

            if (!attached)
            {
                delete[] allocation;
            }
        }
    }

    return 1;
}

/**
 * @brief Decode and attach the tactics menu's missing resource buffers from a completed record loader.
 * @param loader Completed record loader.
 * @return One when the required buffers are available, otherwise zero.
 */
s32 FieldResourceRequestHandler::attach_decoded_resources(FieldResourceLoader* loader)
{
    if (!loader)
    {
        return 0;
    }

    bool present = field_has_allocation(buffer_slots, 0);

    if (!present)
    {
        u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
            reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), 1, 1);
        ResidentResourceHeader* decoded_source = reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address());

        if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), 1))
        {
            if (allocation)
            {
                delete allocation;
            }

            return 0;
        }

        u8 attached = buffer_slots->field_attach_allocation(allocation, 0);

        if (!attached)
        {
            delete[] allocation;
        }
    }

    bool second_present = field_has_allocation(buffer_slots, 11);

    if (!second_present)
    {
        u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
            reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), 2, 1);
        ResidentResourceHeader* decoded_source = reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address());

        if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), 2))
        {
            if (allocation)
            {
                delete allocation;
            }

            return 0;
        }

        u8 attached = buffer_slots->field_attach_allocation(allocation, 11);

        if (!attached)
        {
            delete[] allocation;
        }
    }

    for (s32 slot = 0, index = 3; index < 11; index++, slot++)
    {
        bool present = field_has_allocation(buffer_slots, slot + 1);

        if (!present)
        {
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
                reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), index, 1);
            ResidentResourceHeader* decoded_source = reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address());

            if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), index))
            {
                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->field_attach_allocation(allocation, slot + 1);

            if (!attached)
            {
                delete[] allocation;
            }
        }
    }

    bool resource_present = field_has_resource(buffer_slots);

    if (!resource_present)
    {
        FieldResourceRecord* source;
        FieldResourceRequest* record = loader->requests;
        source = reinterpret_cast<FieldResourceRecord*>(record->buffer_address());

        for (s32 position = 0; position < 11; position++)
        {
            if (!source->next_offset)
            {
                return 0;
            }

            source = reinterpret_cast<FieldResourceRecord*>(reinterpret_cast<u8*>(source) + source->next_offset);
        }

        if (!source)
        {
            return 0;
        }

        s32 size = source->size;
        u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
            reinterpret_cast<ResidentResourceHeader*>(record->buffer_address()), 11, 1);
        ResidentResourceHeader* decoded_source = reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address());

        if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), 11))
        {
            if (allocation)
            {
                delete allocation;
            }

            return 0;
        }

        u8 attached = buffer_slots->field_attach_resource_chain(allocation, size);

        if (!attached)
        {
            delete[] allocation;
        }
    }

    for (s32 slot = 0; slot < 2; slot++)
    {
        bool present = field_has_allocation(buffer_slots, slot + 9);

        if (!present)
        {
            s32 index = slot + 12;
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
                reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), index, 1);
            ResidentResourceHeader* decoded_source = reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address());

            if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), index))
            {
                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->field_attach_allocation(allocation, slot + 9);

            if (!attached)
            {
                delete[] allocation;
            }
        }
    }

    return 1;
}

/**
 * @brief Decode the block-chain resource into buffer slot 14 unless the slot is already occupied.
 * @param handler Request owner whose buffer slots receive the resource.
 * @param loader Completed record loader, or null.
 * @return 1 when the slot holds the resource, 0 when the loader or decoding fails.
 */
static inline u8 field_load_block_chain(FieldResourceRequestHandler* handler, FieldResourceLoader* loader)
{
    if (!loader)
    {
        return 0;
    }

    bool present = field_has_allocation(handler->buffer_slots, 14);

    if (!present)
    {
        u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
            reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address()), 1, 1);

        if (!field_decode_resource(loader, allocation, 1))
        {
            if (allocation)
            {
                delete allocation;
            }

            return 0;
        }

        u8 attached = handler->buffer_slots->field_attach_allocation(allocation, 14);

        if (!attached)
        {
            delete[] allocation;
        }
    }

    return 1;
}

/**
 * @brief Load the extra resources a menu needs after its main resource is decoded.
 * @param handler Request owner.
 * @param menu Menu id.
 * @param loader Completed record loader.
 * @return 1 when the menu's resources are loaded, 0 when a step fails or the menu is unknown.
 */
static inline s32 field_load_menu_resources(FieldResourceRequestHandler* handler, u32 menu, FieldResourceLoader* loader)
{
    u8 loaded = 1;

    switch (menu)
    {
        case FIELD_MENU_MAIN:
            if (static_cast<FieldKeyedResourceLoader*>(loader)->file_key != 0x4C)
            {
                loaded = handler->attach_resource_group(loader);
            }

            break;
        case FIELD_MENU_EQUIP:
            loaded = field_load_block_chain(handler, loader);
            break;
        case FIELD_MENU_STATUS:
            loaded = handler->attach_additional_resources(loader);
            break;
        case FIELD_MENU_SKILL:
        case 9:
        case 10:
            break;
        case FIELD_MENU_ITEM:
            loaded = field_load_block_chain(handler, loader);
            break;
        case FIELD_MENU_CONFIG:
            loaded = 1;
            break;
        case FIELD_MENU_CARD:
            loaded = handler->fill_aligned_slots(loader);
            break;
        case FIELD_MENU_TACTICS:
            loaded = handler->attach_decoded_resources(loader);
            break;
        case FIELD_MENU_SHOP:
            loaded = handler->attach_resource_group(loader);
            break;
        case FIELD_MENU_ITEM_CREATION:
            loaded = handler->attach_resource_buffers(loader);
            break;
        default:
            loaded = 0;
            break;
    }

    return loaded;
}

/**
 * @brief Decode the completed loader's resource for the menu being launched, reclaiming other loaders' buffers when
 *        the first allocation fails, then load the menu's extra resources.
 * @param loader Completed record loader.
 * @return The decoded buffer, or null when there is no receiver or a step fails.
 */
u8* FieldResourceRequestHandler::decode_request_resources(FieldResourceLoader* loader)
{
    s32 index;
    ResidentResourceHeader* source;
    FieldListLinks* node;
    u32 menu_id;
    u8* allocation;

    if (!D_001B643C)
    {
        return 0;
    }

    receiver = D_001B643C->manager->state;

    if (!unk24 || !receiver)
    {
        return 0;
    }

    menu_id = menu;

    if (!menu_id)
    {
        return 0;
    }

    notification_pending = 0;
    request_mode = 0;
    index = 0;

    if (menu_id == FIELD_MENU_ITEM_CREATION && D_001B643C->manager->argument == 1)
    {
        index = 44;
    }

    source = reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address());
    allocation = resident_allocate_decode_buffer(g_resident_resource_decoder, source, index, 1);

    if (!allocation)
    {
        FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list);
        node = reinterpret_cast<FieldListLinks*>(&manager->sentinel);

        for (;;)
        {
            node = node->next;

            if (static_cast<void*>(&manager->sentinel) == node)
            {
                break;
            }

            if (this == node)
            {
                continue;
            }

            FieldResourceLoadTask* task = static_cast<FieldResourceLoadTask*>(node);

            if (task->get_load_kind() == FIELD_LOAD_KIND_CONTEXT || task->get_load_kind() == FIELD_LOAD_KIND_BATTLE)
            {
                task->poll_request_release();
            }
        }

        allocation = resident_allocate_decode_buffer(g_resident_resource_decoder, source, index, 1);

        if (!allocation)
        {
            return 0;
        }
    }

    if (!field_decode_resource(loader, allocation, index))
    {
        if (allocation)
        {
            delete allocation;
        }

        return 0;
    }

    u8 loaded = field_load_menu_resources(this, menu_id, loader);

    if (!loaded)
    {
        allocation = 0;
    }

    return allocation;
}

/**
 * @brief Notify the request receiver when a completed buffer is present.
 * @param object Request owner.
 * @param buffer Completed buffer.
 */
static inline void notify_request_buffer(FieldResourceRequestHandler* object, u8* buffer)
{
    if (buffer)
    {
        FieldMenuController* receiver = object->receiver;
        receiver->on_resource_loaded(buffer);
        object->notification_pending = 0;
    }
}

/**
 * @brief Pass a completed request buffer to its receiver, then release its loader.
 */
void FieldResourceRequestHandler::deliver_completed_request()
{
    u8* buffer = decode_request_resources(completed_loader);

    if (buffer)
    {
        notify_request_buffer(this, buffer);
        delete[] buffer;
        FieldResourceLoader* loader = completed_loader;

        if (loader)
        {
            lib_object_detach_owner(loader);
            loader->release();
        }

        FlushCache(0);
    }
}

/**
 * @brief Decode an overlay request into the overlay area and start it, or retain the loader for the menu.
 * @param arg Completed record loader.
 */
void FieldResourceRequestHandler::on_notify(void* arg)
{
    if (request_mode == FIELD_REQUEST_MODE_OVERLAY)
    {
        FieldResourceLoader* loader = static_cast<FieldResourceLoader*>(arg);
        ResidentResourceHeader* source = reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address());
        void* destination = D_001B5FC0[0];

        if (destination)
        {
            resident_decode_resource_block(g_resident_resource_decoder, source, destination, 0);
            FlushCache(0);
            resident_system_init_overlay(resident_get_system(), destination, 4, source->decoded_size);
        }

        request_mode = 0;

        if (loader)
        {
            lib_object_detach_owner(loader);
            loader->release();
        }

        overlay_was_ready = 1;
        overlay_ready = 1;

        if (next_file_key)
        {
            field_start_keyed_resource_request(next_file_key, next_request_mode);
        }
    }
    else
    {
        completed_loader = static_cast<FieldResourceLoader*>(arg);
        request_completed = 1;
    }
}

/**
 * @brief Store the file key and mode for the request that follows the overlay request.
 * @param file_key Next file key; zero leaves no request queued.
 * @param mode Mode passed to the next keyed request.
 */
void FieldResourceRequestHandler::field_set_next_resource_request(u32 file_key, u8 mode)
{
    next_file_key = file_key;
    next_request_mode = mode;
}

/** @brief Release the owned buffers and destroy the request handler. */
FieldResourceRequestHandler::~FieldResourceRequestHandler()
{
    s32 i;

    for (i = 0; i < FIELD_OWNED_BUFFER_COUNT; i++)
    {
        if (owned_buffers[i])
        {
            delete[] owned_buffers[i];
            owned_buffers[i] = 0;
        }
    }
}

/**
 * @brief Set the key to -1 and clear the request state, parallel arrays, and loader pointers.
 */
FieldResourceRequestHandler::FieldResourceRequestHandler()
{
    file_key = -1;
    request_mode = 0;
    request_completed = 0;
    overlay_ready = 0;
    notification_pending = 0;
    overlay_was_ready = 0;
    unk24 = 0;
    menu = 0;
    receiver = 0;
    unk38 = 0;
    completed_loader = 0;
    next_file_key = 0;
    next_request_mode = 0;
    unk40 = 0;

    for (s32 index = 0; index < FIELD_OWNED_BUFFER_COUNT; index++)
    {
        owned_buffers[index] = 0;
        unk6c[index] = 0;
    }

    buffer_slots = 0;
    request_loader = 0;
    prefetch_loader = 0;
}

/**
 * @brief Queue the loader on the resident object queue without detaching it.
 */
void FieldKeyedResourceLoader::release()
{
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Allocate storage for the next keyed request and advance its loader state.
 * @param cancel_request One requests cancellation; zero advances reads.
 */
void FieldKeyedResourceLoader::update_requests(s32 cancel_request)
{
    advance_requests();

    if (request_state == FIELD_REQUEST_IDLE)
    {
        if (cancel_request == 0 && !field_records_blocked())
        {
            if (current_request == 0)
            {
                if (start_delay)
                {
                    start_delay--;
                    return;
                }

                u8 menu = D_001B643C->manager->menu;

                if (menu == FIELD_MENU_ITEM_CREATION || menu == FIELD_MENU_CARD)
                {
                    FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list);
                    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&manager->sentinel);
                    u8 busy = 0;

                    for (;;)
                    {
                        node = node->next;

                        if (reinterpret_cast<FieldListLinks*>(&manager->sentinel) == node)
                        {
                            break;
                        }

                        FieldResourceLoadTask* loader = static_cast<FieldResourceLoadTask*>(node);

                        if (this != loader && (loader->get_load_kind() == FIELD_LOAD_KIND_CONTEXT || loader->get_load_kind() == FIELD_LOAD_KIND_BATTLE) && loader->poll_request_release() == 1)
                        {
                            busy = 1;
                        }
                    }

                    if (busy)
                    {
                        return;
                    }
                }
            }

            u32 allocation_size = requests[current_request].byte_capacity + 0x80;
            buffer_allocation = malloc_guess(allocation_size + 0x7D000);

            if (buffer_allocation)
            {
                free_guess(buffer_allocation);
                buffer_allocation = new(0) u8[(allocation_size + 0x7FF) & ~0x7FF];
            }
            else
            {
                FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list);
                FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&manager->sentinel);
                u8 busy = 0;

                for (;;)
                {
                    node = node->next;

                    if (reinterpret_cast<FieldListLinks*>(&manager->sentinel) == node)
                    {
                        break;
                    }

                    FieldResourceLoadTask* loader = static_cast<FieldResourceLoadTask*>(node);

                    if (this != loader && (loader->get_load_kind() == FIELD_LOAD_KIND_CONTEXT || loader->get_load_kind() == FIELD_LOAD_KIND_BATTLE))
                    {
                        if (loader->poll_request_release() == 1)
                        {
                            busy = 1;
                        }

                        if (busy)
                        {
                            return;
                        }
                    }
                }
            }

            FieldResourceRequest* record = &requests[current_request];
            record->buffer_base = (u32)buffer_allocation;
            record->borrows_buffer = 0;
            start_current_read();
        }
    }
    else
    {
        FieldResourceLoader::update_requests(cancel_request);
    }
}

/**
 * @brief Advance a completed keyed request and notify its owner when the batch finishes.
 */
void FieldKeyedResourceLoader::advance_requests()
{
    if (!completion_ready)
    {
        return;
    }

    if (request_state == FIELD_REQUEST_READING)
    {
        if (field_records_blocked())
        {
            return;
        }

        for (; current_request < request_count; )
        {
            current_request++;

            if (!requests[current_request].is_loaded)
            {
                break;
            }
        }

        if (current_request >= request_count)
        {
            request_state = FIELD_REQUEST_COMPLETE;

            if (completion_callback)
            {
                completion_callback->on_notify(this);
            }
        }
        else
        {
            request_state = FIELD_REQUEST_IDLE;
        }
    }

    completion_ready = 0;
}

/**
 * @brief Flush the cache once for this loader.
 * @param arg Unused secondary-interface argument.
 */
void FieldKeyedResourceLoader::on_notify(void* arg)
{
    if (!completion_ready)
    {
        FlushCache(0);
        completion_ready = 1;
    }
}

/**
 * @brief Reset request slots, restore the start delay, and clear the initial slot index.
 * Existing buffer addresses are cleared without freeing their storage.
 */
void FieldKeyedResourceLoader::reset_requests()
{
    s32 i;

    if (requests)
    {
        for (i = 0; i < request_capacity; i++)
        {
            FieldResourceRequest* record = &requests[i];
            record->file_key = -1;
            record->buffer_base = 0;
            record->request_address = 0;
            record->is_loaded = 0;
            record->release_when_done = 1;
            record->borrows_buffer = 0;
            record->is_unaligned = 0;
            record->slot_index = 0;
            record->kind = 0;
        }
    }

    completion_callback = 0;
    unk2f = 0;
    request_count = 0;
    current_request = 0;
    load_kind = FIELD_LOAD_KIND_KEYED;
    unk2f = 0;
    start_delay = 2;
    initial_request_slot = -1;
}

/**
 * @brief Detach the keyed loader, then destroy its record-loader base.
 */
FieldKeyedResourceLoader::~FieldKeyedResourceLoader()
{
    lib_object_detach_owner(this);
}

/**
 * @brief Create the keyed loader's record array and prepare its first record.
 * @param key Request key.
 */
FieldKeyedResourceLoader::FieldKeyedResourceLoader(s32 key)
{
    reset_requests();

    if (uses_current_heap)
    {
        if (requests)
        {
            delete[] requests;
        }

        requests = new(0) FieldResourceRequest[FIELD_KEYED_REQUEST_CAPACITY];
    }
    else
    {
        void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->field_heap);

        if (requests)
        {
            delete[] requests;
        }

        requests = new(0) FieldResourceRequest[FIELD_KEYED_REQUEST_CAPACITY];
        resident_exchange_allocation_heap(heap);
    }

    request_capacity = FIELD_KEYED_REQUEST_CAPACITY;
    file_key = key;
    FieldResourceRequest* record = field_append_resource_request(file_key, 0);
    initial_request_slot = record->slot_index;
    resident_get_resource_size(g_resource_archive, file_key);
    u32 aligned_size = (resident_get_resource_size(g_resource_archive, file_key) + 0x7FF) & ~0x7FF;
    record->set_capacity(aligned_size);
}

/**
 * @brief Reset request slots, counts, and the completion callback.
 * Existing buffer addresses are cleared without freeing their storage.
 */
void FieldResourceLoader::reset_requests()
{
    s32 i;

    if (requests)
    {
        for (i = 0; i < request_capacity; i++)
        {
            FieldResourceRequest* record = &requests[i];
            record->file_key = -1;
            record->buffer_base = 0;
            record->request_address = 0;
            record->is_loaded = 0;
            record->release_when_done = 1;
            record->borrows_buffer = 0;
            record->is_unaligned = 0;
            record->slot_index = 0;
            record->kind = 0;
        }
    }

    completion_callback = 0;
    unk2f = 0;
    request_count = 0;
    current_request = 0;
}

/**
 * @brief Start the request for the current counted record.
 */
void FieldResourceLoader::start_current_read()
{
    FieldResourceRequest* record = &requests[current_request];

    if (record->buffer_address())
    {
        FieldCallback* owner = this;
        u32 submitted_byte_count = record->byte_capacity;
        resident_queue_resource_request(g_resource_queue, record->file_key, (void*)record->buffer_address(), FIELD_RESOURCE_READ_TAG, request_priority, owner, submitted_byte_count, 0, 1);
        u32 byte_count = record->byte_capacity;
        u32 buffer_address = record->buffer_address();
        record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);
        request_state = FIELD_REQUEST_READING;
        callback_ready = 0;
    }
}

/**
 * @brief Advance the current record request after its pending operation finishes.
 */
void FieldResourceLoader::advance_requests()
{
    if (!callback_ready)
    {
        return;
    }

    if (request_state == FIELD_REQUEST_READING)
    {
        if (field_records_blocked())
        {
            return;
        }

        FieldResourceRequest* record = &requests[current_request];
        u32 byte_count = record->byte_capacity;
        u32 buffer_address = record->buffer_address();

        if (resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0))
        {
            return;
        }

        for (; current_request < request_count; )
        {
            current_request++;

            if (!requests[current_request].is_loaded)
            {
                break;
            }
        }

        if (current_request >= request_count)
        {
            request_state = FIELD_REQUEST_COMPLETE;
        }
        else
        {
            request_state = FIELD_REQUEST_IDLE;
        }
    }

    callback_ready = 0;
}

/**
 * @brief Release record storage and destroy the owned array.
 */
FieldResourceLoader::~FieldResourceLoader()
{
    if (requests)
    {
        release_requests();
        delete[] requests;
        requests = 0;
    }
}

/**
 * @brief Advance record requests or handle a requested cancellation.
 * @param cancel_request One requests cancellation; zero advances reads.
 */
void FieldResourceLoader::update_requests(s32 cancel_request)
{
    switch (request_state)
    {
    case FIELD_REQUEST_IDLE:
        if (!cancel_request && requests)
        {
            FlushCache(0);
            FieldResourceRequest* record = &requests[current_request];
            void* result = field_allocate_request_buffer((record->byte_capacity + 0x7FF) & ~0x7FF, 1);

            if (result)
            {
                record->buffer_base = (u32)result;
                record->borrows_buffer = 0;
                start_current_read();
            }
        }

        break;
    case FIELD_REQUEST_READING:
        if (cancel_request == 1)
        {
            for (s32 i = 0; i < request_count; i++)
            {
                FieldResourceRequest* record = &requests[i];
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);
            }

            request_state = FIELD_REQUEST_CANCELLED;
        }
        else
        {
            FieldResourceRequest* record = &requests[current_request];
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();

            if (!resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0) && !field_records_blocked())
            {
                on_notify(0);
            }
        }

        break;
    case FIELD_REQUEST_CANCELLED:
        if (!cancel_request)
        {
            start_current_read();
        }

        break;
    case FIELD_REQUEST_RECLAIMING:
    {
        bool done = true;
        FieldResourceRequest* records = requests;

        for (s32 i = 0; i < request_count; i++)
        {
            FieldResourceRequest* record = &records[i];
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();
            record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);

            if (record->request_address)
            {
                done = false;
            }
        }

        if (field_records_blocked())
        {
            done = false;
        }

        if (done)
        {
            for (s32 i = 0; i < request_capacity; i++, records++)
            {
                records->release_buffer();
            }

            current_request = 0;
            request_state = FIELD_REQUEST_IDLE;
        }

        break;
    }
    case FIELD_REQUEST_REMOVING:
    {
        bool done = true;
        FieldResourceRequest* record = requests;

        for (s32 i = 0; i < request_count; i++, record++)
        {
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();
            record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);

            if (record->request_address)
            {
                done = false;
            }
        }

        if (field_records_blocked())
        {
            done = false;
        }

        if (done)
        {
            release();
        }

        break;
    }
    }

    advance_requests();
}

/**
 * @brief Finish or cancel pending record requests and report their remaining state.
 * @return One when cancelled storage remains, two when requests remain, or zero otherwise.
 */
s32 FieldResourceLoader::poll_request_release()
{
    s32 result = 0;
    FieldResourceRequest* records = requests;

    switch (request_state)
    {
    case FIELD_REQUEST_READING:
    {
        for (s32 i = 0; i < request_count; i++)
        {
            const FieldResourceRequest* record = records + i;

            if (!record->borrows_buffer)
            {
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);
            }
        }

        request_state = FIELD_REQUEST_RECLAIMING;
        break;
    }
    case FIELD_REQUEST_RECLAIMING:
        break;
    case FIELD_REQUEST_CANCELLED:
        if (field_records_blocked())
        {
            break;
        }
    default:
    {
        for (s32 i = 0; i < request_count; i++)
        {
            FieldResourceRequest* record = records + i;

            if (record->buffer_address())
            {
                result = 1;
                break;
            }
        }

        for (s32 i = 0; i < request_capacity; i++)
        {
            records[i].release_buffer();
        }

        request_state = FIELD_REQUEST_IDLE;
        current_request = 0;
        break;
    }
    }

    if (result != 1)
    {
        for (s32 i = 0; i < request_count; i++)
        {
            FieldResourceRequest* record = records + i;

            if (record->buffer_address())
            {
                result = 2;
                break;
            }
        }
    }

    return result;
}

/**
 * @brief Advance the loader record release state.
 * @return One after releasing the loader, otherwise zero.
 */
s32 FieldResourceLoader::request_removal()
{
    switch (request_state)
    {
    case FIELD_REQUEST_READING:
    {
        FieldResourceRequest* record = requests;

        for (s32 i = 0; i < request_count; i++, record++)
        {
            const FieldResourceRequest* entry = record;

            if (!entry->borrows_buffer)
            {
                u32 byte_count = entry->byte_capacity;
                u32 buffer_address = entry->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, entry->file_key, buffer_address, FIELD_RESOURCE_READ_TAG, byte_count, 0);
            }
        }

        request_state = FIELD_REQUEST_REMOVING;
        break;
    }
    case FIELD_REQUEST_CANCELLED:
    case FIELD_REQUEST_RECLAIMING:
        request_state = FIELD_REQUEST_REMOVING;
        break;
    case FIELD_REQUEST_REMOVING:
        break;
    default:
        release();
        return 1;
    }

    return 0;
}

/**
 * @brief Release each record in the loader's array.
 */
void FieldResourceLoader::release_requests()
{
    for (s32 index = 0; index < request_capacity; index++)
    {
        requests[index].release_buffer();
    }
}

/**
 * @brief Mark a record request as ready to advance.
 * @param arg Callback argument; unused.
 */
void FieldResourceLoader::on_notify(void* arg)
{
    if (!callback_ready)
    {
        FlushCache(0);
        callback_ready = 1;
    }
}

/**
 * @brief Append a file-backed resource request when a slot remains.
 * @param file_key File key used to look up the resource size.
 * @param kind Resource kind stored in the request.
 * @return Appended request, or null when the array is full.
 */
FieldResourceRequest* FieldResourceLoader::field_append_resource_request(s32 file_key, u8 kind)
{
    if (request_count >= request_capacity)
    {
        return 0;
    }

    FieldResourceRequest* record = requests + request_count;
    record->file_key = -1;
    record->buffer_base = 0;
    record->request_address = 0;
    record->is_loaded = 0;
    record->release_when_done = 1;
    record->borrows_buffer = 0;
    record->is_unaligned = 0;
    record->slot_index = 0;
    record->kind = 0;
    requests[request_count].file_key = file_key;
    requests[request_count].set_capacity(resident_get_resource_size(g_resource_archive, requests[request_count].file_key));
    requests[request_count].slot_index = request_count;
    requests[request_count].kind = kind;
    request_count++;
    return requests + (request_count - 1);
}

/**
 * @brief Allocate a 128-byte-aligned buffer, retrying after other loaders release storage.
 * @param size Requested buffer size in bytes.
 * @param mode Nonzero for the library allocator, zero for the resident allocator.
 * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
 */
void* FieldListObject::field_allocate_request_buffer(u32 size, s32 mode)
{
    FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(owner);

    for (s32 attempt = 0; attempt < FIELD_ALLOCATION_ATTEMPTS; attempt++)
    {
        void* result;

        if (mode)
        {
            func_00433AA0();
            result = func_00433880(size, 0x80);
        }
        else
        {
            result = memalign(0x80, size);
        }

        if (result)
        {
            return result;
        }

        if (manager->node_count == 1 || !field_reclaim_loader_buffers(manager, this))
        {
            break;
        }
    }

    return 0;
}
