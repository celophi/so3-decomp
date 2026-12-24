#include "include_asm.h"
#include "overlays/1070-00/text_002A4F10.h"
#include "overlays/lib/particle_history.h"
#include "vu0.h"
#include "ee.h"
#include "overlays/lib/grid_cells.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/delayed_link_list.h"
#include "overlays/lib/model.h"
#include "overlays/lib/row_fill.h"
#include "main/resident_data.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/lib/grid_frame.h"
#include "overlays/lib/particle_grid.h"
#include "overlays/lib/particle_step.h"
#include "overlays/lib/particle_step_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/lights.h"
#include "overlays/1067-00/timed_quads.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/image_model.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/render_buffer.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/lib/renderer.h"
#include "main/system.h"
#include "main/utility.h"
#include "main/heap.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/packet_drawer.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1070-00/text_002B4F20.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/boot/title_menu.h"
#include "overlays/1067-00/ray_sphere_vu0.h"
#include "overlays/1067-00/segment_closest_vu0.h"
#include "overlays/1067-00/tangent_vu0.h"
#include "overlays/1067-00/hp_mp_gauge.h"
#include "overlays/1067-00/arc_effect.h"
#include "overlays/1067-00/rigid_body.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/corner_boxes.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/lib/counted_list.h"
#include "overlays/lib/transform.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/plane_intersect_vu0.h"
#include "overlays/1067-00/project_triangle_vu0.h"
#include "overlays/lib/scene.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/1067-00/point_velocity_vu0.h"
#include "overlays/1067-00/triangle_plane_vu0.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/rigid_step_vu0.h"
#include "overlays/1067-00/triangle_overlap_vu0.h"
#include "overlays/1067-00/segment_midpoint_vu0.h"
#include "overlays/1067-00/contact_impulse_vu0.h"
#include "overlays/1067-00/rigid_integrate_vu0.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/1067-00/dust_effect.h"
#include "overlays/lib/clip_region.h"
#include "overlays/1067-00/menu_screen.h"
#include "main/main.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/render_channels.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/lib.h"
#include "overlays/lib/camera.h"
#include "gs.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/skill_status.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/tooltip_frame.h"
#include "overlays/1067-00/screen_drawer.h"
#include "overlays/1067-00/screen_transitions.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/experience_table.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1067-00/resource_requests.h"
#include "overlays/1067-00/buffer_slots.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/1067-00/menu_manager.h"

extern const char D_335950[];

/** Request state between FIELD_REQUEST_READING and FIELD_REQUEST_COMPLETE: every request is read, the callback is due. */
enum
{
    CONTEXT_REQUESTS_READ = 2
};

/** @brief Destroy the context loader. */
FieldContextResourceLoader::~FieldContextResourceLoader()
{
}

/** @brief Notify the context callback and finish the loader requests. */
void FieldContextResourceLoader::finish_requests()
{
    FieldCallback* child = completion_callback;

    if (child != 0)
    {
        child->on_notify(this);
    }

    request_state = FIELD_REQUEST_COMPLETE;
}

/**
 * @brief Advance retained resource reads and handle cancellation or field-state changes.
 *
 * The first read waits for the start delay and for any other scene loader that still holds
 * buffers; a finished set of requests notifies the completion callback.
 * @param cancel_request One requests cancellation; zero advances loading.
 */
void FieldContextResourceLoader::update_requests(s32 cancel_request)
{
    switch (request_state)
    {
    case FIELD_REQUEST_IDLE:
        if (g_field_context_ref->context->state_flags.menu_open)
        {
            break;
        }

        if (!cancel_request)
        {
            if (g_resource_archive->read_busy || resident_update_resource_queue(g_resource_queue))
            {
                return;
            }

            if (current_request == 0)
            {
                if (start_delay != 0)
                {
                    start_delay--;
                    return;
                }

                FieldResourceLoaderList* list = static_cast<FieldResourceLoaderList*>(owner);
                LibListSentinel* node = &list->sentinel;
                u8 busy = 0;

                for (;;)
                {
                    node = node->next;

                    if (&list->sentinel == node)
                    {
                        break;
                    }

                    FieldResourceLoadTask* loader = reinterpret_cast<FieldResourceLoadTask*>(node);

                    if ((loader->get_load_kind() == FIELD_LOAD_KIND_CONTEXT || loader->get_load_kind() == FIELD_LOAD_KIND_BATTLE) && this != loader && loader->poll_request_release() == 1)
                    {
                        busy = 1;
                    }
                }

                if (busy)
                {
                    return;
                }
            }

            for (; current_request < request_count; current_request++)
            {
                if (!requests[current_request].is_loaded)
                {
                    break;
                }
            }

            if (current_request >= request_count)
            {
                request_state = CONTEXT_REQUESTS_READ;
                return;
            }

            lib_settle_c_heap();
            FlushCache(0);
            void* buffer = lib_allocate_highest(requests[current_request].byte_capacity + 0x80, 0x40);

            if (!buffer)
            {
                return;
            }

            FieldSceneResourceRequest* record = &requests[current_request];
            record->buffer_base = (u32)buffer;
            record->borrows_buffer = 0;
            start_current_read();
        }
        else
        {
            start_delay = 10;
        }

        return;
    case FIELD_REQUEST_READING:
        if (g_field_context_ref->context->state_flags.menu_open)
        {
            return;
        }

        break;
    case CONTEXT_REQUESTS_READ:
        if (g_resource_archive->read_busy || resident_update_resource_queue(g_resource_queue))
        {
            return;
        }

        {
            FieldCallback* child = completion_callback;

            if (child != 0)
            {
                child->on_notify(this);
            }
        }

        request_state = FIELD_REQUEST_COMPLETE;
        break;
    }

    if (request_state != FIELD_REQUEST_IDLE && request_state != CONTEXT_REQUESTS_READ)
    {
        FieldSceneResourceLoader::update_requests(cancel_request);
    }
}

/** @brief Move on to the next request that isn't loaded once the current read finishes. */
void FieldContextResourceLoader::advance_requests()
{
    if (!static_cast<const FieldContextResourceLoader*>(this)->callback_ready)
    {
        return;
    }

    callback_ready = 0;

    if (request_state == FIELD_REQUEST_READING)
    {
        do
        {
            current_request++;
        } while (current_request < request_count && requests[current_request].is_loaded);

        if (current_request >= request_count)
        {
            printf(D_335950, resource_index);
            request_state = CONTEXT_REQUESTS_READ;
        }
        else
        {
            request_state = FIELD_REQUEST_IDLE;
        }
    }
}

/**
 * @brief Queue the base file (when it holds more than one sector), map file and optional auxiliary file requests for a
 *        field resource.
 * @param resource_index Field resource index.
 * @param policy 0 loads the auxiliary file when it differs from the current field's, 1 always, 2 never.
 */
void FieldContextResourceLoader::queue_field_requests(s32 resource_index, u8 policy)
{
    this->resource_index = resource_index;
    auxiliary_policy = policy;

    switch (policy)
    {
    case 0:
        if (g_field_resources[resource_index].auxiliary_file_offset != g_field_resources[g_field_context_ref->context->loader->map_index].auxiliary_file_offset)
        {
            load_auxiliary = 1;
        }
        else
        {
            load_auxiliary = 0;
        }

        break;
    case 1:
        load_auxiliary = 1;
        break;
    case 2:
        load_auxiliary = 0;
        break;
    }

    if ((s32)resident_get_resource_size(g_resource_archive, g_field_resources[this->resource_index].file_key) > 0x800)
    {
        append_file_request(g_field_resources[this->resource_index].file_key, FIELD_RECORD_BASE_FILE);
    }

    FieldSceneResourceRequest* record = append_file_request(g_field_resources[this->resource_index].file_key + 1, FIELD_RECORD_MAP_FILE);
    record->byte_capacity = (g_field_resources[this->resource_index].byte_count + 0x7FF) & ~0x7FF;

    if (load_auxiliary)
    {
        append_file_request(field_auxiliary_file_key(this->resource_index, 0), FIELD_RECORD_AUXILIARY_FILE);
    }
}

/**
 * @brief Append a file-backed resource request when a slot remains.
 * @param file_key File key used to look up the resource size.
 * @param kind Resource kind stored in the request.
 * @return Appended request, or null when the array is full.
 */
FieldSceneResourceRequest* FieldContextResourceLoader::append_file_request(s32 file_key, s32 kind)
{
    if (request_count >= request_capacity)
    {
        return 0;
    }

    requests[request_count].reset_request();
    requests[request_count].file_key = file_key;
    requests[request_count].set_capacity(resident_get_resource_size(g_resource_archive, requests[request_count].file_key));
    requests[request_count].slot_index = request_count;
    requests[request_count].kind = kind;
    request_count++;
    return &requests[request_count - 1];
}
