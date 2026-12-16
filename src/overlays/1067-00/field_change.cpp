#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/script_object.h"

/**
 * @brief Ask every listed type-1 loader to remove itself.
 * @return True when every type-1 loader was queued for removal.
 */
extern "C" bool func_0025E420();

/**
 * @brief Keep or start the context loader for a resource with a policy.
 * @param loader Field loader.
 * @param resource_index Resource the context loader must load.
 * @param policy Auxiliary policy the context loader must use.
 * @return The kept or new context loader.
 */
extern "C" FieldContextResourceLoader* func_00258980(FieldClass153CD0* loader, s32 resource_index, s32 policy);

/** @brief Destroy the object. */
FieldClass1530A0::~FieldClass1530A0()
{
}

void func_0023A6E0(FieldObject1530A0* object)
{
    lib_object_detach_owner(object);
    resident_enqueue_object(g_resident_release_queues, object);
}

/**
 * @brief Wait for the queued deletes and releases, the start delay and the sound list; then hand over to the loader
 * of the resource (or wait until no scene loader is running), clear the other loaders, wait for the screen transition
 * when asked, notify the owner and delete this object.
 */
void FieldClass1530A0::update()
{
    if (rings_have_entries(static_cast<FieldClass153590*>(g_field_context_ref->context->unk40)))
    {
        return;
    }

    if (unk28 > 0)
    {
        unk28--;
        return;
    }

    if (!unk2d_3)
    {
        if (func_0027B5F0(reinterpret_cast<FieldList27B5F0*>(g_field_context_ref->context->unk58)))
        {
            return;
        }

        if (g_field_context_ref->context->unk2c)
        {
            func_00201FF0(g_field_context_ref->context->unk2c, unk2d_2);
        }
    }

    if (g_field_context_ref->context->unk30)
    {
        field_request_loader_removal(static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30), 0);
    }

    if (unk2d_1)
    {
        static_cast<FieldClass1522C0*>(g_field_context_ref->context->unk34)->func_001DD730();
    }

    if (loader)
    {
        if (!g_field_context_ref->context->unkde_1 && !func_00291080(g_field_context_ref))
        {
            func_001DD7B0();
            return;
        }

        FieldResourceLoaderList* loaders = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30);
        FieldResourceLoadTask* node = reinterpret_cast<FieldResourceLoadTask*>(&loaders->sentinel);

        for (;;)
        {
            node = static_cast<FieldResourceLoadTask*>(node->unk08);

            if (static_cast<void*>(&loaders->sentinel) == node)
            {
                break;
            }

            if (node->get_load_kind() == 1)
            {
                FieldContextResourceLoader* candidate = static_cast<FieldContextResourceLoader*>(node);

                if (kind == candidate->resource_index && policy == candidate->auxiliary_policy &&
                    candidate->request_state == 5)
                {
                    loader = candidate;
                    break;
                }
            }
        }

        if (loader->request_state != 5)
        {
            return;
        }

        bool finished = true;

        for (FieldResourceLoadTask* next = reinterpret_cast<FieldResourceLoadTask*>(loaders->sentinel.next);;)
        {
            node = next;

            if (next == 0 || static_cast<void*>(&loaders->sentinel) == next)
            {
                break;
            }

            next = static_cast<FieldResourceLoadTask*>(next->unk08);

            if (node->get_load_kind() != 6 && node != loader)
            {
                node->request_removal();
                finished = false;
            }
        }

        if (!finished)
        {
            return;
        }
    }
    else
    {
        FieldResourceLoaderList* loaders = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30);
        FieldResourceLoadTask* node = reinterpret_cast<FieldResourceLoadTask*>(&loaders->sentinel);

        for (;;)
        {
            node = static_cast<FieldResourceLoadTask*>(node->unk08);

            if (static_cast<void*>(&loaders->sentinel) == node)
            {
                break;
            }

            if (node->get_load_kind() == 1)
            {
                return;
            }
        }
    }

    if (unk20 && static_cast<FieldResourceLoadTask*>(unk20)->request_state != 5)
    {
        return;
    }

    if (!unk2d_4 && g_field_context_ref->context->unkdd.unk7)
    {
        FieldClass152600* transition = reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38)->effects.transitions[0];

        if (!transition)
        {
            return;
        }

        if (func_0022A160(transition))
        {
            return;
        }

        FieldClass1537C0* camera = reinterpret_cast<FieldClass1537C0*>(g_field_context_ref->context->unk44);

        if (camera->menu)
        {
            camera->menu->func_001DD7B0();
        }

        camera->func_001DDB30(0);
    }

    if (unk18)
    {
        unk18->func_001DDB30(loader);
    }

    func_001DD7B0();
}

/**
 * @brief Initialize the object and start the context loader for the resource, then ask the loader list to drop the
 * loaders it no longer needs.
 * @param kind Resource index, or negative for none.
 * @param flags Low six bits stored as separate flag bits at offset 0x2D.
 */
FieldClass1530A0::FieldClass1530A0(s32 kind, s32 flags)
{
    this->kind = kind;
    unk18 = 0;
    loader = 0;
    unk20 = 0;
    unk28 = 4;
    policy = 0;
    unk2d_0 = (flags & 1) != 0;
    unk2d_1 = (flags & 2) != 0;
    unk2d_2 = (flags & 4) != 0;
    unk2d_3 = (flags & 8) != 0;
    unk2d_4 = (flags & 0x10) != 0;
    unk2d_5 = (flags & 0x20) != 0;

    FieldClass153CD0* field_loader = reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08);

    if (kind < 0 || unk2d_3)
    {
        func_0025E420();
    }
    else
    {
        u8 selected = unk2d_5 ? 2 : !unk2d_2;
        policy = selected;
        loader = func_00258980(field_loader, kind, selected);
    }

    FieldResourceLoaderList* loaders = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30);

    if (!unk2d_0)
    {
        field_request_loader_removal(loaders, 2);
        g_field_context_ref->context->unk1c = 0;
    }
    else
    {
        field_request_loader_removal(loaders, 6);
        unk20 = g_field_context_ref->context->unk1c;
    }
}
