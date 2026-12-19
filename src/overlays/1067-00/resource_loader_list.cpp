#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/resource_loader_list.h"

/**
 * @brief Free the buffer when this request owns it.
 * @return One if the buffer was freed, otherwise zero.
 */
s32 FieldResourceRequest::release_buffer()
{
    if (buffer_base && release_when_done)
    {
        delete reinterpret_cast<u8*>(buffer_base);
        buffer_base = 0;
        return 1;
    }

    return 0;
}

/**
 * @brief Poll every registered loader with the selected load kind to release its buffers.
 * @param owner Resource-loader list to traverse.
 * @param load_kind Load kind's low byte, or -1 to include every loader.
 */
void field_release_loader_buffers(FieldResourceLoaderList* owner, s16 load_kind)
{
    FieldResourceLoadTask* loader = reinterpret_cast<FieldResourceLoadTask*>(&owner->sentinel);

    for (;;)
    {
        loader = static_cast<FieldResourceLoadTask*>(loader->next);

        if (static_cast<void*>(&owner->sentinel) == loader)
        {
            break;
        }

        if (load_kind == -1 || static_cast<u8>(load_kind) == loader->get_load_kind())
        {
            loader->poll_request_release();
        }
    }
}

/**
 * @brief Request removal of registered loaders with the selected load kind.
 * @param load_kind Load kind's low byte, or -1 to include every loader.
 */
void FieldResourceLoaderList::field_request_loader_removal(s16 load_kind)
{
    FieldResourceLoadTask* loader;

    for (FieldResourceLoadTask* next = reinterpret_cast<FieldResourceLoadTask*>(sentinel.next);;)
    {
        loader = next;

        if (!next || static_cast<void*>(&sentinel) == next)
        {
            break;
        }

        // Removal can detach this node, so keep the following link first.
        next = static_cast<FieldResourceLoadTask*>(next->next);

        if (load_kind == -1 || static_cast<u8>(load_kind) == loader->get_load_kind())
        {
            loader->request_removal();
        }
    }
}

/**
 * @brief Poll other loaders in reverse snapshot order until one reports released buffers.
 * @param owner Resource-loader list whose registered nodes are inspected.
 * @param excluded Loader whose buffers must be retained.
 * @return One when a loader reports released buffers, otherwise zero.
 */
u8 field_reclaim_loader_buffers(FieldResourceLoaderList* owner, FieldListObject* excluded)
{
    owner->active_node_count = owner->node_count;
    owner->active_node_buffer = new(0) void*[owner->active_node_count];
    LibUpdateList& list = *owner;
    lib_list_collect_nodes_by_kind(&list, owner->active_node_buffer);
    u8 released = 0;

    for (owner->active_node_index = owner->active_node_count - 1; owner->active_node_index >= 0; owner->active_node_index--)
    {
        FieldResourceLoadTask* loader = static_cast<FieldResourceLoadTask*>(owner->active_node_buffer[owner->active_node_index]);

        if (loader && loader->is_listed && excluded != loader && loader->poll_request_release() == 1)
        {
            released = 1;
            break;
        }
    }

    delete[] owner->active_node_buffer;
    owner->active_node_buffer = 0;
    return released;
}

/**
 * @brief Allow snapshot entry zero to load and request cancellation from later entries.
 *
 * Skipping a null or detached entry zero does not promote another loader.
 */
void FieldResourceLoaderList::update_nodes()
{
    if (reinterpret_cast<FieldDiscNoticeContext*>(g_field_context_ref->context)->field_is_disc_notice_shown())
    {
        return;
    }

    active_node_count = node_count;

    if (active_node_count == 0)
    {
        return;
    }

    void** items = new(0) void*[active_node_count];

    if (!items)
    {
        // This resident hook currently does no work, but still receives the selected heap.
        resident_sound_do_nothing(resident_get_allocation_heap());
        return;
    }

    LibUpdateList& list = *this;
    lib_list_collect_nodes_by_kind(&list, items);

    for (s32 index = 0; index < active_node_count; index++)
    {
        FieldResourceLoadTask* loader = static_cast<FieldResourceLoadTask*>(items[index]);

        if (loader && loader->is_listed)
        {
            if (index == 0)
            {
                loader->update_requests(0);
            }
            else
            {
                loader->update_requests(1);
            }
        }
    }

    delete[] items;
}

/** @brief Destroy the Lib list owner and detach the inherited field node. */
FieldResourceLoaderList::~FieldResourceLoaderList()
{
}

/** @brief Dispatch the list's virtual update handler. */
void FieldResourceLoaderList::update()
{
    update_nodes();
}

/**
 * @brief Report this object's default list kind.
 * @return Always 12.
 */
s32 FieldResourceLoaderList::get_default_list_kind()
{
    return 12;
}
