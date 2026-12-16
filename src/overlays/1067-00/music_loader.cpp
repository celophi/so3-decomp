#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/music_loader.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "sdk/main/libkernl_00121940.h"

void FieldClass15B040::update_requests(s32 cancel_request)
{
    ResidentContext* context = g_field_context_ref->context;

    if (context->unkdd.unk4 || context->unkdd.unk6)
    {
        return;
    }

    if (request_state == 0)
    {
        if (cancel_request != 0)
        {
            return;
        }

        if (!(context->unk58->unk1e0 <= 0.0f))
        {
            return;
        }

        if (field_records_blocked())
        {
            return;
        }

        while (current_request < request_count)
        {
            if (!requests[current_request].unk16_0)
            {
                break;
            }

            current_request++;
        }

        func_00433AA0();
        FlushCache(0);
        u32 size = requests[current_request].byte_capacity + 0x80;
        void* buffer = func_00433880(size, 0);

        if (buffer == 0)
        {
            FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(owner);
            FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&manager->sentinel);
            u8 busy = 0;

            for (;;)
            {
                node = node->unk08;

                if (reinterpret_cast<FieldClass150060*>(&manager->sentinel) == node)
                {
                    break;
                }

                FieldResourceLoadTask* loader = static_cast<FieldResourceLoadTask*>(node);

                if ((loader->get_load_kind() == 1 || loader->get_load_kind() == 2) && this != loader && loader->poll_request_release() == 1)
                {
                    busy = 1;
                }
            }

            if (busy)
            {
                return;
            }

            buffer = func_00433880(size, 0);

            if (buffer == 0)
            {
                return;
            }
        }

        if (buffer != 0)
        {
            FieldResourceRequest* record = &requests[current_request];
            record->buffer_base = (u32)buffer;
            record->unk08_0 = 0;
            start_current_read();
        }
    }
    else
    {
        FieldResourceLoader::update_requests(cancel_request);
    }
}

FieldClass15B040::~FieldClass15B040()
{
    if (!unk34_0)
    {
        g_field_context_ref->context->unk58->unk1c8 = 0;
    }
}
