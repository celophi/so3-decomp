#include "include_asm.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "main/resident_data.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/context_resource_loader.h"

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

    request_state = 5;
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
    case 0:
        if (g_field_context_ref->context->state_flags.menu_open)
        {
            break;
        }

        if (!cancel_request)
        {
            if (field_records_blocked())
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

                    if ((loader->get_load_kind() == 1 || loader->get_load_kind() == 2) && this != loader && loader->poll_request_release() == 2)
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
                request_state = 2;
                return;
            }

            FlushCache(0);
            func_00433AA0();
            void* buffer = func_00433880((requests[current_request].byte_capacity + 0x7FF) & ~0x7FF, 0x80);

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
    case 1:
        if (g_field_context_ref->context->state_flags.menu_open)
        {
            return;
        }

        break;
    case 2:
        if (field_records_blocked())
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

        request_state = 5;
        break;
    }

    if (request_state != 0 && request_state != 2)
    {
        FieldSceneResourceLoader::update_requests(cancel_request);
    }
}

/** @brief Consume completion and advance past requests already marked available. */
void FieldContextResourceLoader::advance_requests()
{
    if (!request_ready())
    {
        return;
    }

    if (request_state == 1)
    {
        if (field_records_blocked())
        {
            return;
        }

        do
        {
            current_request++;
        } while (current_request < request_count && requests[current_request].is_loaded);

        if (current_request >= request_count)
        {
            request_state = 2;
        }
        else
        {
            request_state = 0;
        }
    }

    callback_ready = 0;
}

/**
 * @brief Queue the scene, data and optional auxiliary file requests for a field resource.
 * @param resource_index Field resource index.
 * @param policy 0 loads the auxiliary file when it differs from the current one's, 1 always, 2 never.
 */
void FieldContextResourceLoader::select_retain_policy(s32 resource_index, u8 policy)
{
    this->resource_index = resource_index;
    auxiliary_policy = policy;

    switch (policy)
    {
    case 0:
        if (D_303CB0[resource_index].auxiliary_file_offset != D_303CB0[g_field_context_ref->context->loader->map_index].auxiliary_file_offset)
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

    if ((s32)resident_get_resource_size(g_resource_archive, D_303CB0[this->resource_index].file_key) > 0x800)
    {
        field_append_file_request(D_303CB0[this->resource_index].file_key, 0);
    }

    FieldSceneResourceRequest* record = field_append_file_request(D_303CB0[this->resource_index].file_key + 1, 1);
    record->byte_capacity = (D_303CB0[this->resource_index].byte_count + 0x7FF) & ~0x7FF;

    if (load_auxiliary)
    {
        field_append_file_request(func_002D4B30(this->resource_index, 0), 2);
    }
}

/**
 * @brief Append a file-backed resource request when a slot remains.
 * @param file_key File key used to look up the resource size.
 * @param kind Resource kind stored in the request.
 * @return Appended request, or null when the array is full.
 */
FieldSceneResourceRequest* FieldContextResourceLoader::field_append_file_request(s32 file_key, s32 kind)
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
FieldContextLoaderList::~FieldContextLoaderList()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 3.
 */
s32 FieldContextLoaderList::get_default_list_kind()
{
    return 3;
}

/** @brief Detach this node and queue it for release. */
void FieldContextLoaderList::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** List object with four hook slots after the FieldListObject ones. */
class FieldListHooks2720C0 : public FieldListObject
{
public:
    virtual void func_slot1c();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();
};

/** Owner of a hook list whose sentinel starts at offset 0x14. */
struct FieldHookList2720C0
{
    u8 unk00[0x14];
    FieldListLinks head;
};

/**
 * @brief Run slot 0x24 on every listed object, reading each link before the call.
 * @param object Owner of the list.
 */
void func_002720C0(void* object)
{
    FieldHookList2720C0* list = static_cast<FieldHookList2720C0*>(object);
    FieldListLinks* node = list->head.next;

    for (;;)
    {
        FieldListLinks* current = node;

        if (!current || &list->head == current)
        {
            break;
        }

        node = node->next;
        static_cast<FieldListHooks2720C0*>(current)->func_slot24();
    }
}

/** @brief Default handler that performs no work. */
void FieldController::set_attached_flag()
{
}

/**
 * @brief Run slot 0x28 on every listed object.
 * @param object Owner of the list.
 */
void func_00272140(void* object)
{
    FieldHookList2720C0* list = static_cast<FieldHookList2720C0*>(object);
    FieldListLinks* node = &list->head;

    for (;;)
    {
        node = node->next;

        if (&list->head == node)
        {
            break;
        }

        static_cast<FieldListHooks2720C0*>(node)->func_slot28();
    }
}

/** @brief Default handler that performs no work. */
void FieldController::clear_attached_flag()
{
}

/**
 * @brief Run slot 0x1C on every listed object, reading each link before the call.
 * @param object Owner of the list.
 */
void func_002721B0(void* object)
{
    FieldHookList2720C0* list = static_cast<FieldHookList2720C0*>(object);
    FieldListLinks* node = list->head.next;

    for (;;)
    {
        FieldListLinks* current = node;

        if (!current || &list->head == current)
        {
            break;
        }

        node = node->next;
        static_cast<FieldListHooks2720C0*>(current)->func_slot1c();
    }
}

/** @brief Default reset handler. */
void FieldController::release_resources()
{
}

/**
 * @brief Run slot 0x20 on every listed object.
 * @param object Owner of the list.
 */
void func_00272230(void* object)
{
    FieldHookList2720C0* list = static_cast<FieldHookList2720C0*>(object);
    FieldListLinks* node = &list->head;

    for (;;)
    {
        node = node->next;

        if (&list->head == node)
        {
            break;
        }

        static_cast<FieldListHooks2720C0*>(node)->func_slot20();
    }
}

/** @brief Clear the controller's state bit. */
void FieldController::clear_state_bit()
{
    unk1C_0 = 0;
}

/** @brief Advance the list's objects when their update conditions hold. */
void FieldContextLoaderList::update()
{
    ResidentContext* ctx = g_field_context_ref->context;

    if (ctx->is_suspended || ctx->state_flags.menu_active || ctx->state_flags.restore_active || ctx->state_flags.exit_pending || !ctx->loader->current_object)
    {
        return;
    }

    update_nodes();
}
