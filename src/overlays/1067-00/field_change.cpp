#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/field_loader.h"

/**
 * @brief Ask every listed type-1 loader to remove itself.
 * @return True when every type-1 loader was queued for removal.
 */
bool func_0025E420();

/** @brief Destroy the object. */
FieldChangeRequest::~FieldChangeRequest()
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
void FieldChangeRequest::update()
{
    if (rings_have_entries(static_cast<FieldReleaseRings*>(g_field_context_ref->context->release_rings)))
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
        if (reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->any_sound_playing())
        {
            return;
        }

        if (g_field_context_ref->context->archives)
        {
            g_field_context_ref->context->archives->destroy_listed(unk2d_2);
        }
    }

    if (g_field_context_ref->context->loader_list)
    {
        static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list)->field_request_loader_removal(0);
    }

    if (unk2d_1)
    {
        static_cast<FieldLoaderManager*>(g_field_context_ref->context->loader_manager)->release_nodes();
    }

    if (loader)
    {
        if (!g_field_context_ref->context->is_suspended && !func_00291080(g_field_context_ref))
        {
            release();
            return;
        }

        FieldResourceLoaderList* loaders = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list);
        FieldResourceLoadTask* node = reinterpret_cast<FieldResourceLoadTask*>(&loaders->sentinel);

        for (;;)
        {
            node = static_cast<FieldResourceLoadTask*>(node->next);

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

            next = static_cast<FieldResourceLoadTask*>(next->next);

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
        FieldResourceLoaderList* loaders = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list);
        FieldResourceLoadTask* node = reinterpret_cast<FieldResourceLoadTask*>(&loaders->sentinel);

        for (;;)
        {
            node = static_cast<FieldResourceLoadTask*>(node->next);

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

    if (!unk2d_4 && g_field_context_ref->context->state_flags.menu_active)
    {
        FieldClass152600* transition = reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script)->effects.transitions[0];

        if (!transition)
        {
            return;
        }

        if (func_0022A160(transition))
        {
            return;
        }

        FieldMenuCamera* camera = reinterpret_cast<FieldMenuCamera*>(g_field_context_ref->context->menu_camera);

        if (camera->menu)
        {
            camera->menu->release();
        }

        camera->on_notify(0);
    }

    if (unk18)
    {
        unk18->on_notify(loader);
    }

    release();
}

/**
 * @brief Initialize the object and start the context loader for the resource, then ask the loader list to drop the
 * loaders it no longer needs.
 * @param kind Resource index, or negative for none.
 * @param flags Low six bits stored as separate flag bits at offset 0x2D.
 */
FieldChangeRequest::FieldChangeRequest(s32 kind, s32 flags)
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

    FieldLoader* field_loader = reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader);

    if (kind < 0 || unk2d_3)
    {
        func_0025E420();
    }
    else
    {
        u8 selected = unk2d_5 ? 2 : !unk2d_2;
        policy = selected;
        loader = field_loader->acquire_context_loader(kind, selected);
    }

    FieldResourceLoaderList* loaders = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list);

    if (!unk2d_0)
    {
        loaders->field_request_loader_removal(2);
        g_field_context_ref->context->battle_preloader = 0;
    }
    else
    {
        loaders->field_request_loader_removal(6);
        unk20 = g_field_context_ref->context->battle_preloader;
    }
}
