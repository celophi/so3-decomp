#include "include_asm.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "main/resident_data.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/player_file.h"

/** Request state between FIELD_REQUEST_READING and FIELD_REQUEST_COMPLETE: every request is read, the callback is due. */
enum
{
    CONTEXT_REQUESTS_READ = 2
};

/** @brief Destroy the context loader. */
FieldContextResourceLoader::~FieldContextResourceLoader()
{
}

/**
 * @brief Release request buffers and delay the next read when cleanup found a buffer.
 * @return The inherited request-release result.
 */
s32 FieldContextResourceLoader::poll_request_release()
{
    s32 result = FieldSceneResourceLoader::poll_request_release();

    if (result == 1)
    {
        start_delay = 10;
    }

    return result;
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
 * @param must_wait One while another loader goes first, which drops a running read; zero to go on.
 */
void FieldContextResourceLoader::update_requests(s32 must_wait)
{
    switch (request_state)
    {
    case FIELD_REQUEST_IDLE:
        if (g_field_context_ref->context->state_flags.menu_open)
        {
            break;
        }

        if (!must_wait)
        {
            if (resource_reads_busy())
            {
                return;
            }

            if (current_request == 0)
            {
                if (start_delay > 0)
                {
                    start_delay--;
                    return;
                }

                FieldResourceLoaderList* list = static_cast<FieldResourceLoaderList*>(owner);
                LibListSentinel* node = &list->sentinel;
                bool busy = false;

                for (;;)
                {
                    node = node->next;

                    if (&list->sentinel == node)
                    {
                        break;
                    }

                    FieldResourceLoadTask* loader = reinterpret_cast<FieldResourceLoadTask*>(node);

                    if ((loader->get_load_kind() == FIELD_LOAD_KIND_CONTEXT || loader->get_load_kind() == FIELD_LOAD_KIND_BATTLE) && this != loader && loader->poll_request_release() == FIELD_RELEASE_STILL_HELD)
                    {
                        busy = true;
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

            FlushCache(0);
            lib_settle_c_heap();
            void* buffer = lib_allocate_highest(round_up_to_sector(requests[current_request].byte_capacity), 0x80);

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
        if (resource_reads_busy())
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
        FieldSceneResourceLoader::update_requests(must_wait);
    }
}

/** @brief Consume completion and advance past requests already marked available. */
void FieldContextResourceLoader::advance_requests()
{
    if (!request_ready())
    {
        return;
    }

    if (request_state == FIELD_REQUEST_READING)
    {
        if (resource_reads_busy())
        {
            return;
        }

        do
        {
            current_request++;
        } while (current_request < request_count && requests[current_request].is_loaded);

        if (current_request >= request_count)
        {
            request_state = CONTEXT_REQUESTS_READ;
        }
        else
        {
            request_state = FIELD_REQUEST_IDLE;
        }
    }

    callback_ready = 0;
}

/**
 * @brief Queue the base file (when it holds more than one sector), map file and optional player file requests for a
 *        field resource.
 * @param resource_index Field resource index.
 * @param policy FieldPlayerFilePolicy.
 */
void FieldContextResourceLoader::queue_field_requests(s32 resource_index, u8 policy)
{
    this->resource_index = resource_index;
    player_file_policy = policy;

    switch (policy)
    {
    case PLAYER_FILE_WHEN_DIFFERENT:
        if (g_field_resources[resource_index].player_file_offset != g_field_resources[g_field_context_ref->context->loader->map_index].player_file_offset)
        {
            load_player_file = 1;
        }
        else
        {
            load_player_file = 0;
        }

        break;
    case PLAYER_FILE_ALWAYS:
        load_player_file = 1;
        break;
    case PLAYER_FILE_NEVER:
        load_player_file = 0;
        break;
    }

    if ((s32)resident_get_resource_size(g_resource_archive, g_field_resources[this->resource_index].file_key) > DISC_SECTOR_SIZE)
    {
        append_file_request(g_field_resources[this->resource_index].file_key, FIELD_RECORD_BASE_FILE);
    }

    FieldSceneResourceRequest* record = append_file_request(g_field_resources[this->resource_index].file_key + 1, FIELD_RECORD_MAP_FILE);
    record->byte_capacity = round_up_to_sector(g_field_resources[this->resource_index].byte_count);

    if (load_player_file)
    {
        append_file_request(field_player_file_key(this->resource_index, 0), FIELD_RECORD_PLAYER_FILE);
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

/** @brief Destroy the field node and its secondary list. */
FieldControllerList::~FieldControllerList()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 3.
 */
s32 FieldControllerList::get_default_list_kind()
{
    return 3;
}

/** @brief Detach this node and queue it for release. */
void FieldControllerList::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** View of FieldControllerList as the controller ring its update pass walks. */
struct FieldControllerRing
{
    u8 unk00[0x14];
    FieldListLinks head;
};

/**
 * @brief Call set_attached_flag on every controller in a list, reading each controller's link before the call.
 * @param controllers The context's controller list.
 */
void field_controllers_set_attached_flag(void* controllers)
{
    FieldControllerRing* list = static_cast<FieldControllerRing*>(controllers);
    FieldListLinks* node = list->head.next;

    for (;;)
    {
        FieldListLinks* current = node;

        if (!current || &list->head == current)
        {
            break;
        }

        node = node->next;
        static_cast<FieldController*>(current)->set_attached_flag();
    }
}

/** @brief Default handler that performs no work. */
void FieldController::set_attached_flag()
{
}

/**
 * @brief Call clear_attached_flag on every controller in a list.
 * @param controllers The context's controller list.
 */
void field_controllers_clear_attached_flag(void* controllers)
{
    FieldControllerRing* list = static_cast<FieldControllerRing*>(controllers);
    FieldListLinks* node = &list->head;

    for (;;)
    {
        node = node->next;

        if (&list->head == node)
        {
            break;
        }

        static_cast<FieldController*>(node)->clear_attached_flag();
    }
}

/** @brief Default handler that performs no work. */
void FieldController::clear_attached_flag()
{
}

/**
 * @brief Call release_resources on every controller in a list, reading each controller's link before the call.
 * @param controllers The context's controller list.
 */
void field_controllers_release_resources(void* controllers)
{
    FieldControllerRing* list = static_cast<FieldControllerRing*>(controllers);
    FieldListLinks* node = list->head.next;

    for (;;)
    {
        FieldListLinks* current = node;

        if (!current || &list->head == current)
        {
            break;
        }

        node = node->next;
        static_cast<FieldController*>(current)->release_resources();
    }
}

/** @brief Default reset handler. */
void FieldController::release_resources()
{
}

/**
 * @brief Call clear_state_bit on every controller in a list.
 * @param controllers The context's controller list.
 */
void field_controllers_clear_state_bit(void* controllers)
{
    FieldControllerRing* list = static_cast<FieldControllerRing*>(controllers);
    FieldListLinks* node = &list->head;

    for (;;)
    {
        node = node->next;

        if (&list->head == node)
        {
            break;
        }

        static_cast<FieldController*>(node)->clear_state_bit();
    }
}

/** @brief Clear the controller's state bit. */
void FieldController::clear_state_bit()
{
    started = 0;
}

/** @brief Advance the list's objects when their update conditions hold. */
void FieldControllerList::update()
{
    ResidentContext* ctx = g_field_context_ref->context;

    if (ctx->is_suspended || ctx->state_flags.menu_active || ctx->state_flags.restore_active || ctx->state_flags.exit_pending || !ctx->loader->current_object)
    {
        return;
    }

    update_nodes();
}
