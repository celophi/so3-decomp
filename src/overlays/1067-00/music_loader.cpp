#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/music_loader.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/field_sounds.h"
#include "sdk/main/libkernl_00121940.h"

/**
 * @brief Allocate the next record's buffer and start its read once the field is idle, asking the context and battle
 * loaders to give storage back when the allocation fails.
 * @param must_wait One while another loader goes first, which drops a running read; zero to go on.
 */
void FieldMusicLoader::update_requests(s32 must_wait)
{
    ResidentContext* context = g_field_context_ref->context;

    if (context->state_flags.battle_starting || context->state_flags.menu_open)
    {
        return;
    }

    if (request_state == FIELD_REQUEST_IDLE)
    {
        if (must_wait != 0)
        {
            return;
        }

        if (!(context->sounds->music_delay <= 0.0f))
        {
            return;
        }

        if (resource_reads_busy())
        {
            return;
        }

        while (current_request < request_count)
        {
            if (!requests[current_request].is_loaded)
            {
                break;
            }

            current_request++;
        }

        lib_settle_c_heap();
        FlushCache(0);
        u32 size = requests[current_request].byte_capacity + 0x80;
        void* buffer = lib_allocate_highest(size, 0);

        if (buffer == 0)
        {
            FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(owner);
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

                if ((loader->get_load_kind() == FIELD_LOAD_KIND_CONTEXT || loader->get_load_kind() == FIELD_LOAD_KIND_BATTLE) && this != loader && loader->poll_request_release() == FIELD_RELEASE_FREED)
                {
                    busy = 1;
                }
            }

            if (busy)
            {
                return;
            }

            buffer = lib_allocate_highest(size, 0);

            if (buffer == 0)
            {
                return;
            }
        }

        if (buffer != 0)
        {
            FieldResourceRequest* record = &requests[current_request];
            record->buffer_base = (u32)buffer;
            record->borrows_buffer = 0;
            start_current_read();
        }
    }
    else
    {
        FieldResourceLoader::update_requests(must_wait);
    }
}

/** @brief Clear the sound list's pointer to this loader unless a newer loader replaced it. */
FieldMusicLoader::~FieldMusicLoader()
{
    if (!replaced)
    {
        g_field_context_ref->context->sounds->music_loader = 0;
    }
}
