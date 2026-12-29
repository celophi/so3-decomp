#include "include_asm.h"
#include "overlays/lib/tracks.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/cell_drift_vu0.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "main/resident_data.h"
#include "vu0.h"
#include "main/object.h"
#include "overlays/lib/grid_emitter.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_random.h"
#include "main/utility.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/resource_requests.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/field_change.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "angle.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/shadow_object.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/shape_channel.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/scene_objects.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "clamp.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_flow_commands.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_script.h"
#include "main/input.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/pad_vibration.h"
#include "overlays/lib/character.h"
#include "main/sound.h"
#include "main/sound_set.h"
#include "main/system.h"
#include "main/entry_table.h"
#include "overlays/lib/image_capture.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/script_camera_commands.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/field_archive.h"
#include "main/heap.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/lib/heap_probe.h"
#include "types.h"

extern FieldMenuRuntime* g_menu_runtime;
extern const char g_read_file_data_h_name_2[];
extern const char g_cbasefile_cpp_name[];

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
FieldKeyedResourceLoader* FieldResourceRequestHandler::start_keyed_resource_request(s32 file_key, u8 mode)
{
    g_field_context_ref->context->loader_list->request_loader_removal(FIELD_LOAD_KIND_KEYED);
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

    request_loader = new (951, g_cbasefile_cpp_name) FieldKeyedResourceLoader(this->file_key);

    if (!request_loader)
    {
        debug_report_error(953, g_cbasefile_cpp_name, 0xea85, 0, 0, 0, 0);
        return 0;
    }

    request_loader->completion_callback = static_cast<FieldCallback*>(this);
    g_field_context_ref->context->loader_list->append_node(request_loader, -1);
    return request_loader;
}

/**
 * @brief Reinsert a listed keyed loader for the stored key, or create and insert one when absent.
 */
void FieldResourceRequestHandler::update()
{
    FieldResourceLoaderList* manager = g_field_context_ref->context->loader_list;
    FieldListLinks* node = manager->list_head();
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
                prefetch_loader = new (922, g_cbasefile_cpp_name) FieldKeyedResourceLoader(key);

                if (!prefetch_loader)
                {
                    debug_report_error(924, g_cbasefile_cpp_name, 0xEA85, 0, 0, 0, 0);
                    return;
                }

                manager->insert(prefetch_loader);
            }
        }
    }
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
 * @brief Align an allocation address upward to 128 bytes.
 * @param allocation Allocation address.
 * @return Aligned address.
 */
static inline void* field_aligned_buffer(u8* allocation)
{
    return reinterpret_cast<void*>(((u32)allocation + 0x7F) & ~0x7F);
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
 * @brief Fill the main and shop menus' missing resource slots.
 * @param loader Completed record loader.
 * @return 1 when loading completes, or 0 when the loader or decoding fails.
 */
s32 FieldResourceRequestHandler::attach_resource_group(FieldResourceLoader* loader)
{
    if (!loader)
    {
        return 0;
    }

    {
        bool present = field_has_allocation(buffer_slots, 0);

        if (!present)
        {
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder, loader->requests->resource_header(), 1, 1);
            ResidentResourceHeader* decoded_source = loader->requests->resource_header();

            if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), 1))
            {
                debug_report_error(773, g_cbasefile_cpp_name, 0xEA85, 0, 0, 0, 0);

                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->attach_allocation(allocation, 0);

            if (!attached)
            {
                delete[] allocation;
            }
        }
    }

    {
        bool present = field_has_allocation(buffer_slots, 9);

        if (!present)
        {
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder, loader->requests->resource_header(), 2, 1);
            ResidentResourceHeader* decoded_source = loader->requests->resource_header();

            if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), 2))
            {
                debug_report_error(786, g_cbasefile_cpp_name, 0xEA85, 0, 0, 0, 0);

                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->attach_allocation(allocation, 9);

            if (!attached)
            {
                delete[] allocation;
            }
        }
    }

    for (s32 slot = 0, index = 3; index < 11; index++, slot++)
    {
        bool present = field_has_allocation(buffer_slots, slot + 1);

        if (!present)
        {
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder, loader->requests->resource_header(), index, 1);
            ResidentResourceHeader* decoded_source = loader->requests->resource_header();

            if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), index))
            {
                debug_report_error(801, g_cbasefile_cpp_name, 0xEA85, 0, 0, 0, 0);

                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->attach_allocation(allocation, slot + 1);

            if (!attached)
            {
                delete[] allocation;
            }
        }
    }

    {
        bool present = field_has_allocation(buffer_slots, 10);

        if (!present)
        {
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder, loader->requests->resource_header(), 11, 1);
            ResidentResourceHeader* decoded_source = loader->requests->resource_header();

            if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), 11))
            {
                debug_report_error(816, g_cbasefile_cpp_name, 0xEA85, 0, 0, 0, 0);

                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->attach_allocation(allocation, 10);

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
        u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder, record->resource_header(), 12, 1);
        ResidentResourceHeader* decoded_source = loader->requests->resource_header();

        if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), 12))
        {
            debug_report_error(837, g_cbasefile_cpp_name, 0xEA85, 0, 0, 0, 0);

            if (allocation)
            {
                delete allocation;
            }

            return 0;
        }

        u8 attached = buffer_slots->attach_resource_chain(allocation, size);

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
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder, record->resource_header(), resource_index, 1);
            ResidentResourceHeader* decoded_source = loader->requests->resource_header();

            if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), resource_index))
            {
                debug_report_error(853, g_cbasefile_cpp_name, 0xEA85, 0, 0, 0, 0);

                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->attach_buffer_slot(allocation, size, slot);

            if (!attached)
            {
                delete[] allocation;
            }
        }
    }

    buffer_slots->buffers_attached = 1;

    s32 index;
    u8* allocation;
    s32 slot;

    for (slot = 0, index = 16; index < 24; index++, slot++)
    {
        bool present = field_has_allocation(buffer_slots, slot + 49);

        if (!present)
        {
            allocation = resident_allocate_decode_buffer(g_resident_resource_decoder, loader->requests->resource_header(), index, 1);
            ResidentResourceHeader* decoded_source = loader->requests->resource_header();

            if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), index))
            {
                debug_report_error(869, g_cbasefile_cpp_name, 0xEA85, 0, 0, 0, 0);

                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->attach_allocation(allocation, slot + 49);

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
                loader->requests->resource_header(), 1, 1);
            ResidentResourceHeader* decoded_source = loader->requests->resource_header();

            if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), 1))
            {
                debug_report_error(653, g_cbasefile_cpp_name, 0xEA85, 0, 0, 0, 0);

                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->attach_allocation(allocation, 0);

            if (!attached)
            {
                delete[] allocation;
            }
        }
    }

    {
        bool present = field_has_allocation(buffer_slots, 9);

        if (!present)
        {
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
                loader->requests->resource_header(), 2, 1);
            ResidentResourceHeader* decoded_source = loader->requests->resource_header();

            if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), 2))
            {
                debug_report_error(666, g_cbasefile_cpp_name, 0xEA85, 0, 0, 0, 0);

                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->attach_allocation(allocation, 9);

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
                loader->requests->resource_header(), 3, 1);
            ResidentResourceHeader* decoded_source = loader->requests->resource_header();

            if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), 3))
            {
                debug_report_error(680, g_cbasefile_cpp_name, 0xEA85, 0, 0, 0, 0);

                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->attach_allocation(allocation, 11);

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
            record->resource_header(), 4, 1);
        ResidentResourceHeader* decoded_source = loader->requests->resource_header();

        if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), 4))
        {
            debug_report_error(700, g_cbasefile_cpp_name, 0xEA85, 0, 0, 0, 0);

            if (allocation)
            {
                delete allocation;
            }

            return 0;
        }

        u8 attached = buffer_slots->attach_resource_chain(allocation, size);

        if (!attached)
        {
            delete[] allocation;
        }
    }

    for (s32 slot = 0; slot < 37; slot++)
    {
        u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
            loader->requests->resource_header(), slot + 5, 1);
        ResidentResourceHeader* decoded_source = loader->requests->resource_header();

        if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), slot + 5))
        {
            debug_report_error(714, g_cbasefile_cpp_name, 0xEA85, 0, 0, 0, 0);

            if (allocation)
            {
                delete allocation;
            }

            return 0;
        }

        u8 attached = buffer_slots->attach_allocation(allocation, (u8)(slot + 21));

        if (!attached)
        {
            delete[] allocation;
        }
    }

    {
        bool present = field_has_allocation(buffer_slots, 12);

        if (!present)
        {
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder,
                loader->requests->resource_header(), 42, 1);
            ResidentResourceHeader* decoded_source = loader->requests->resource_header();

            if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), 42))
            {
                debug_report_error(730, g_cbasefile_cpp_name, 0xEA85, 0, 0, 0, 0);

                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->attach_allocation(allocation, 12);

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
            bool present = field_has_allocation(buffer_slots, index + 13);

            if (!present)
            {
                u16 resource_index = index + 1;
                u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder, loader->requests->resource_header(), resource_index, 1);
                ResidentResourceHeader* decoded_source = loader->requests->resource_header();

                if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), resource_index))
                {
                    debug_report_error(606, g_cbasefile_cpp_name, 0xEA85, 0, 0, 0, 0);

                    if (allocation)
                    {
                        delete allocation;
                    }

                    return 0;
                }

                u8 attached = buffer_slots->attach_allocation(allocation, index + 13);

                if (!attached)
                {
                    delete[] allocation;
                }
            }
        }
        else
        {
            s32 slot = secondary_index + 58;
            bool present = field_has_allocation(buffer_slots, slot);

            if (!present)
            {
                u16 resource_index = index + 1;
                u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder, loader->requests->resource_header(), resource_index, 1);
                ResidentResourceHeader* decoded_source = loader->requests->resource_header();

                if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), resource_index))
                {
                    debug_report_error(622, g_cbasefile_cpp_name, 0xEA85, 0, 0, 0, 0);

                    if (allocation)
                    {
                        delete allocation;
                    }

                    return 0;
                }

                u8 attached = buffer_slots->attach_allocation(allocation, slot);
                secondary_index++;

                if (!attached)
                {
                    delete[] allocation;
                }
            }
        }
    }

    return 1;
}

/**
 * @brief Decode the card menu's missing resource allocations into the owner's buffer slots.
 * @param loader Completed record loader.
 * @return 1 when loading completes, or 0 when the loader or decoding fails.
 */
s32 FieldResourceRequestHandler::fill_aligned_slots(FieldResourceLoader* loader)
{
    if (!loader)
    {
        return 0;
    }

    {
        bool present = field_has_allocation(buffer_slots, 9);

        if (!present)
        {
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder, loader->requests->resource_header(), 1, 1);
            ResidentResourceHeader* decoded_source = loader->requests->resource_header();

            if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), 1))
            {
                debug_report_error(512, g_cbasefile_cpp_name, 0xEA85, 0, 0, 0, 0);

                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->attach_allocation(allocation, 9);

            if (!attached)
            {
                delete[] allocation;
            }
        }
    }

    for (s32 slot = 0; slot < 8; slot++)
    {
        bool present = field_has_allocation(buffer_slots, slot + 1);

        if (!present)
        {
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder, loader->requests->resource_header(), slot + 2, 1);
            ResidentResourceHeader* decoded_source = loader->requests->resource_header();

            if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), slot + 2))
            {
                debug_report_error(527, g_cbasefile_cpp_name, 0xEA85, 0, 0, 0, 0);

                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->attach_allocation(allocation, slot + 1);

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
        u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder, record->resource_header(), 10, 1);
        ResidentResourceHeader* decoded_source = loader->requests->resource_header();

        if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), 10))
        {
            debug_report_error(543, g_cbasefile_cpp_name, 0xEA85, 0, 0, 0, 0);

            if (allocation)
            {
                delete allocation;
            }

            return 0;
        }

        u8 attached = buffer_slots->attach_resource_chain(allocation, size);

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
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder, record->resource_header(), index, 1);
            ResidentResourceHeader* decoded_source = loader->requests->resource_header();

            if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), index))
            {
                debug_report_error(559, g_cbasefile_cpp_name, 0xEA85, 0, 0, 0, 0);

                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->attach_buffer_slot(allocation, size, slot);

            if (!attached)
            {
                delete[] allocation;
            }
        }
    }

    buffer_slots->buffers_attached = 1;

    return 1;
}

/**
 * @brief Decode and attach the tactics menu's missing resource buffers.
 * @param loader Completed record loader.
 * @return 1 when loading completes, or 0 when the loader or decoding fails.
 */
s32 FieldResourceRequestHandler::attach_decoded_resources(FieldResourceLoader* loader)
{
    if (!loader)
    {
        return 0;
    }

    {
        bool present = field_has_allocation(buffer_slots, 0);

        if (!present)
        {
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder, loader->requests->resource_header(), 1, 1);
            ResidentResourceHeader* decoded_source = loader->requests->resource_header();

            if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), 1))
            {
                debug_report_error(433, g_cbasefile_cpp_name, 0xEA85, 0, 0, 0, 0);

                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->attach_allocation(allocation, 0);

            if (!attached)
            {
                delete[] allocation;
            }
        }
    }

    {
        bool present = field_has_allocation(buffer_slots, 9);

        if (!present)
        {
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder, loader->requests->resource_header(), 2, 1);
            ResidentResourceHeader* decoded_source = loader->requests->resource_header();

            if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), 2))
            {
                debug_report_error(446, g_cbasefile_cpp_name, 0xEA85, 0, 0, 0, 0);

                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->attach_allocation(allocation, 9);

            if (!attached)
            {
                delete[] allocation;
            }
        }
    }

    for (s32 slot = 0, index = 3; index < 11; index++, slot++)
    {
        bool present = field_has_allocation(buffer_slots, slot + 1);

        if (!present)
        {
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder, loader->requests->resource_header(), index, 1);
            ResidentResourceHeader* decoded_source = loader->requests->resource_header();

            if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), index))
            {
                debug_report_error(462, g_cbasefile_cpp_name, 0xEA85, 0, 0, 0, 0);

                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->attach_allocation(allocation, slot + 1);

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
        u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder, record->resource_header(), 11, 1);
        ResidentResourceHeader* decoded_source = loader->requests->resource_header();

        if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), 11))
        {
            debug_report_error(485, g_cbasefile_cpp_name, 0xEA85, 0, 0, 0, 0);

            if (allocation)
            {
                delete allocation;
            }

            return 0;
        }

        u8 attached = buffer_slots->attach_resource_chain(allocation, size);

        if (!attached)
        {
            delete[] allocation;
        }
    }

    return 1;
}

/**
 * @brief Decode the equip and item menus' resource into buffer slot 12 unless the slot is already occupied.
 * @param loader Completed record loader.
 * @return 1 when loading completes, or 0 when the loader or decoding fails.
 */
s32 FieldResourceRequestHandler::attach_single_resource(FieldResourceLoader* loader)
{
    if (!loader)
    {
        return 0;
    }

    {
        bool present = field_has_allocation(buffer_slots, 12);

        if (!present)
        {
            u8* allocation = resident_allocate_decode_buffer(g_resident_resource_decoder, loader->requests->resource_header(), 1, 1);
            ResidentResourceHeader* decoded_source = loader->requests->resource_header();

            if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), 1))
            {
                debug_report_error(406, g_cbasefile_cpp_name, 0xEA85, 0, 0, 0, 0);

                if (allocation)
                {
                    delete allocation;
                }

                return 0;
            }

            u8 attached = buffer_slots->attach_allocation(allocation, 12);

            if (!attached)
            {
                delete[] allocation;
            }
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
            if (static_cast<FieldKeyedResourceLoader*>(loader)->file_key != 0x47)
            {
                loaded = handler->attach_resource_group(loader);
            }

            break;
        case FIELD_MENU_EQUIP:
            loaded = handler->attach_single_resource(loader);
            break;
        case FIELD_MENU_STATUS:
            loaded = handler->attach_additional_resources(loader);
            break;
        case FIELD_MENU_SKILL:
        case 9:
        case 10:
            break;
        case FIELD_MENU_ITEM:
            loaded = handler->attach_single_resource(loader);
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
    ResidentResourceHeader* source;
    u8* allocation;
    FieldResourceLoaderList* manager;
    FieldListLinks* node;
    u32 menu_id;

    if (!g_menu_runtime)
    {
        return 0;
    }

    receiver = g_menu_runtime->manager->controller;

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
    // TODO: resource_header() here changes the register allocation of the whole function.
    source = reinterpret_cast<ResidentResourceHeader*>(loader->requests->buffer_address());
    allocation = resident_allocate_decode_buffer(g_resident_resource_decoder, source, 0, 1);

    if (!allocation)
    {
        manager = g_field_context_ref->context->loader_list;
        node = manager->list_head();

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

        allocation = resident_allocate_decode_buffer(g_resident_resource_decoder, source, 0, 1);

        if (!allocation)
        {
            debug_report_error(334, g_cbasefile_cpp_name, 0xEA85, (u8)menu_id, source->decoded_size, 0, 0);
            return 0;
        }
    }

    ResidentResourceHeader* decoded_source = loader->requests->resource_header();

    if (!resident_decode_resource_block(g_resident_resource_decoder, decoded_source, field_aligned_buffer(allocation), 0))
    {
        debug_report_error(338, g_cbasefile_cpp_name, 0xEA85, 0, 0, 0, 0);

        if (allocation)
        {
            delete allocation;
        }

        return 0;
    }

    u8 loaded = field_load_menu_resources(this, menu_id, loader);

    if (!loaded)
    {
        debug_report_error(385, g_cbasefile_cpp_name, 0xEA85, 0, 0, 0, 0);
        return 0;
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

    if (!buffer)
    {
        debug_report_error(285, g_cbasefile_cpp_name, 0xEA85, 0, 0, 0, 0);
        return;
    }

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

extern void* g_menu_overlay_slot[];

/**
 * @brief Decode an overlay request into the overlay area and start it, or retain the loader for the menu.
 * @param arg Completed record loader.
 */
void FieldResourceRequestHandler::on_notify(void* arg)
{
    if (request_mode == FIELD_REQUEST_MODE_OVERLAY)
    {
        FieldResourceLoader* loader = static_cast<FieldResourceLoader*>(arg);
        ResidentResourceHeader* source = loader->requests->resource_header();
        void* destination = g_menu_overlay_slot[0];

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
            start_keyed_resource_request(next_file_key, next_request_mode);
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
void FieldResourceRequestHandler::set_next_resource_request(u32 file_key, u8 mode)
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
        if (cancel_request == 0)
        {
            if (current_request == 0)
            {
                if (start_delay)
                {
                    start_delay--;
                    return;
                }

                u8 menu = g_menu_runtime->manager->menu;

                if (menu == FIELD_MENU_ITEM_CREATION || menu == FIELD_MENU_CARD)
                {
                    FieldResourceLoaderList* manager = g_field_context_ref->context->loader_list;
                    FieldListLinks* node = manager->list_head();
                    u8 busy = 0;

                    for (;;)
                    {
                        node = node->next;

                        if (manager->list_head() == node)
                        {
                            break;
                        }

                        FieldResourceLoadTask* loader = static_cast<FieldResourceLoadTask*>(node);

                        if (this != loader && (loader->get_load_kind() == FIELD_LOAD_KIND_CONTEXT || loader->get_load_kind() == FIELD_LOAD_KIND_BATTLE) && loader->poll_request_release() == FIELD_RELEASE_FREED)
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
            s32 field_free = 0;
            s32 battle_free = 0;
            s32 used = 0;
            ResidentHeap* heap = g_field_context_ref->context->field_heap;

            if (heap)
            {
                heap->get_usage(&field_free, &used);
            }

            heap = g_field_context_ref->context->resident_heap;

            if (heap)
            {
                heap->get_usage(&used, &battle_free);
            }

            buffer_allocation = malloc(allocation_size + 0x7D000);

            if (buffer_allocation)
            {
                free(buffer_allocation);
                buffer_allocation = new (140, g_cbasefile_cpp_name) u8[allocation_size];
            }
            else
            {
                FieldResourceLoaderList* manager = g_field_context_ref->context->loader_list;
                FieldListLinks* node = manager->list_head();
                u8 busy = 0;

                for (;;)
                {
                    node = node->next;

                    if (manager->list_head() == node)
                    {
                        break;
                    }

                    FieldResourceLoadTask* loader = static_cast<FieldResourceLoadTask*>(node);

                    if (this != loader && (loader->get_load_kind() == FIELD_LOAD_KIND_CONTEXT || loader->get_load_kind() == FIELD_LOAD_KIND_BATTLE))
                    {
                        if (loader->poll_request_release() == FIELD_RELEASE_FREED)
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

            if (heap)
            {
                heap->get_usage(&field_free, &used);
            }

            heap = g_field_context_ref->context->resident_heap;

            if (heap)
            {
                heap->get_usage(&used, &battle_free);
            }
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

    completion_ready = 0;

    if (request_state == FIELD_REQUEST_READING)
    {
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
}

/**
 * @brief Mark the current request ready to advance.
 * @param arg Unused secondary-interface argument.
 */
void FieldKeyedResourceLoader::on_notify(void* arg)
{
    completion_ready = 1;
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
            // TODO: this build's base loader records are four bytes longer, but the keyed loader steps by a plain
            // request; maybe its array had its own type here.
            FieldResourceRequest* record = &((FieldResourceRequest*)requests)[i];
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
 * @brief Replace a loader's requests with fresh ones.
 * @param loader Loader to change.
 * @param count Number of requests.
 */
static inline void allocate_loader_requests(FieldResourceLoader* loader, s32 count)
{
    if (loader->requests != 0)
    {
        delete[] loader->requests;
    }

    loader->requests = ::new FieldResourceRequest[count];

    if (!loader->requests)
    {
        debug_report_error(209, g_read_file_data_h_name_2, 0xA119, 0, 0, 0, 0);
        return;
    }

    loader->request_capacity = count;
}

/**
 * @brief Create the keyed loader's record array and prepare its first record.
 * @param key Request key.
 */
FieldKeyedResourceLoader::FieldKeyedResourceLoader(s32 key)
{
    reset_requests();
    allocate_loader_requests(this, FIELD_KEYED_REQUEST_CAPACITY);
    file_key = key;
    FieldResourceRequest* record = append_resource_request(file_key, 0);
    initial_request_slot = record->slot_index;
    resident_get_resource_size(g_resource_archive, file_key);
    u32 aligned_size = (resident_get_resource_size(g_resource_archive, file_key) + 0x7FF) & ~0x7FF;
    record->set_capacity(aligned_size);
}
