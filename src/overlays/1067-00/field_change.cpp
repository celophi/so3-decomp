#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/FldScenario.h"
#include "overlays/1067-00/MapManager.h"
#include "overlays/1067-00/field_sounds.h"
#include "overlays/1067-00/ReadFileData.h"
#include "overlays/1067-00/field_context.h"

/**
 * @brief Ask every listed context loader to remove itself.
 * @return True when every context loader was queued for removal.
 */
bool remove_context_loaders();

/** @brief Destroy the object. */
FieldChangeRequest::~FieldChangeRequest()
{
}

/** @brief Detach the object and add it to the resident release queue. */
void FieldChangeRequest::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Wait for the queued deletes and releases, the start delay and the sound list; then hand over to the loader
 * of the resource (or wait until no scene loader is running), clear the other loaders, wait for the screen transition
 * when asked, notify the owner and delete this object.
 */
void FieldChangeRequest::update()
{
    if (rings_have_entries(g_field_context_ref->context->release_rings))
    {
        return;
    }

    if (start_delay > 0)
    {
        start_delay--;
        return;
    }

    if (!keep_resources)
    {
        if (g_field_context_ref->context->sounds->any_sound_playing())
        {
            return;
        }

        if (g_field_context_ref->context->archives)
        {
            g_field_context_ref->context->archives->destroy_listed(keep_flagged_archives);
        }
    }

    if (g_field_context_ref->context->loader_list)
    {
        g_field_context_ref->context->loader_list->request_loader_removal(FIELD_LOAD_KIND_SCRIPT);
    }

    if (release_loader_nodes)
    {
        g_field_context_ref->context->loader_manager->release_nodes();
    }

    if (loader)
    {
        if (!g_field_context_ref->context->is_suspended && !field_movie_active(g_field_context_ref))
        {
            release();
            return;
        }

        FieldResourceLoaderList* loaders = g_field_context_ref->context->loader_list;
        FieldResourceLoadTask* node = reinterpret_cast<FieldResourceLoadTask*>(&loaders->sentinel);

        for (;;)
        {
            node = static_cast<FieldResourceLoadTask*>(node->next);

            if (static_cast<void*>(&loaders->sentinel) == node)
            {
                break;
            }

            if (node->get_load_kind() == FIELD_LOAD_KIND_CONTEXT)
            {
                FieldContextResourceLoader* candidate = static_cast<FieldContextResourceLoader*>(node);

                if (resource_index == candidate->resource_index && policy == candidate->player_file_policy &&
                    candidate->request_state == FIELD_REQUEST_COMPLETE)
                {
                    loader = candidate;
                    break;
                }
            }
        }

        if (loader->request_state != FIELD_REQUEST_COMPLETE)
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

            if (node->get_load_kind() != FIELD_LOAD_KIND_MUSIC && node != loader)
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
        FieldResourceLoaderList* loaders = g_field_context_ref->context->loader_list;
        FieldResourceLoadTask* node = reinterpret_cast<FieldResourceLoadTask*>(&loaders->sentinel);

        for (;;)
        {
            node = static_cast<FieldResourceLoadTask*>(node->next);

            if (static_cast<void*>(&loaders->sentinel) == node)
            {
                break;
            }

            if (node->get_load_kind() == FIELD_LOAD_KIND_CONTEXT)
            {
                return;
            }
        }
    }

    if (battle_preloader && static_cast<FieldResourceLoadTask*>(battle_preloader)->request_state != FIELD_REQUEST_COMPLETE)
    {
        return;
    }

    if (!keep_menu && g_field_context_ref->context->state_flags.menu_active)
    {
        FieldColorTransition* transition = g_field_context_ref->context->script->effects.transitions[0];

        if (!transition)
        {
            return;
        }

        if (is_transition_running(transition))
        {
            return;
        }

        FieldMenuCamera* camera = g_field_context_ref->context->menu_camera;

        if (camera->menu)
        {
            camera->menu->release();
        }

        camera->on_notify(0);
    }

    if (done_callback)
    {
        done_callback->on_notify(loader);
    }

    release();
}

/**
 * @brief Start the context loader for the next scene (unless asked to keep the resources), then ask the loader list
 * to drop the loaders it no longer needs.
 * @param resource_index Scene resource to load, or negative for none.
 * @param flags FieldChangeFlags.
 */
FieldChangeRequest::FieldChangeRequest(s32 resource_index, s32 flags)
{
    this->resource_index = resource_index;
    done_callback = 0;
    loader = 0;
    battle_preloader = 0;
    start_delay = 4;
    policy = 0;
    keep_battle_preloader = (flags & FIELD_CHANGE_KEEP_BATTLE_PRELOADER) != 0;
    release_loader_nodes = (flags & FIELD_CHANGE_RELEASE_LOADER_NODES) != 0;
    keep_flagged_archives = (flags & FIELD_CHANGE_KEEP_FLAGGED_ARCHIVES) != 0;
    keep_resources = (flags & FIELD_CHANGE_KEEP_RESOURCES) != 0;
    keep_menu = (flags & FIELD_CHANGE_KEEP_MENU) != 0;
    skip_player_file = (flags & FIELD_CHANGE_SKIP_PLAYER_FILE) != 0;

    FieldLoader* field_loader = g_field_context_ref->context->loader;

    if (resource_index < 0 || keep_resources)
    {
        remove_context_loaders();
    }
    else
    {
        u8 selected = skip_player_file ? PLAYER_FILE_NEVER : !keep_flagged_archives;
        policy = selected;
        loader = field_loader->acquire_context_loader(resource_index, selected);
    }

    FieldResourceLoaderList* loaders = g_field_context_ref->context->loader_list;

    if (!keep_battle_preloader)
    {
        loaders->request_loader_removal(FIELD_LOAD_KIND_BATTLE);
        g_field_context_ref->context->battle_preloader = 0;
    }
    else
    {
        loaders->request_loader_removal(FIELD_LOAD_KIND_MUSIC);
        battle_preloader = g_field_context_ref->context->battle_preloader;
    }
}
