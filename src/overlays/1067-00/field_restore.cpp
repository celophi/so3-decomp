#include "include_asm.h"
#include "main/resident_data.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/utility.h"
#include "overlays/1067-00/field_loader_state.h"
#include "overlays/1067-00/field_restore.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_save.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/field_loader.h"


FieldInventionInfoReturn::~FieldInventionInfoReturn()
{
}

s32 FieldInventionInfoReturn::get_default_list_kind()
{
    return 5;
}

void FieldInventionInfoReturn::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Find the retained loader state.
 * @param entries Resident entry table.
 * @return The loader state, entry 6 of the table.
 */
static inline FieldLoaderState* loader_state(void* entries)
{
    return reinterpret_cast<FieldLoaderState*>(resident_find_entry(entries, 6));
}

// TODO: The game calls the vector assignments inside the inlined motion copy, which only an inline depth of two
// gives; find the original setting.
#pragma push
#pragma inline_depth(2)
/**
 * @brief Step the return: put the player and the saved script back, load the field again, restore the camera motion,
 * then notify the waiting object.
 */
void FieldInventionInfoReturn::update()
{
    void* entries = resident_get_entry_table(resident_get_system());

    switch (state)
    {
    case 0:
    {
        FieldNameSection* section;
        FieldPlayerActor* player = static_cast<FieldPlayerActor*>(g_field_context_ref->context->player);
        section = (FieldNameSection*)resident_find_entry(entries, 4);
        FieldVec4A position = section->unkC7B0;
        update_heading(player, position.w, 0.0f);
        position.w = 1.0f;
        player->set_position(&position);
        player->keep_outline = false;
        s32 flags = section->unkbb;
        flags &= ~0x80;
        section->unkbb = flags;
        g_field_context_ref->context->controllers->release_nodes();
        release_resource_buffers(reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader), 0, 0);
        loader_state(entries)->state = 6;
        FieldSavedState* saved = D_001B6460;
        resident_store_entry(entries, saved, 5);
        D_001B6460 = 0;
        FieldDisplayScript* script = reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script);
        script->load_script(0, 0, 0);
        lib_object_detach_owner(script);
        const FieldScriptContext* saved_script = &saved->script;
        static_cast<FieldScriptContext&>(*script) = *saved_script;
        script->owner = 0;
        g_update_list->append_node(script, -1);
        g_field_runtime->character_names = script;
        FieldCamera* camera = static_cast<FieldCamera*>(g_field_context_ref->context->camera);
        memcpy_guess(camera->camera_name, saved->camera_name, 0x10);
        camera->camera_name[0x10] = 0;
        camera->mode = 0;
        loader = (reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader))->acquire_context_loader(resource_index, 2);
        loader->completion_callback = this;

        if (loader->request_state == 5)
        {
            state = 2;
            break;
        }

        state++;
    }
    case 1:
        if (!load_done)
        {
            break;
        }

        state++;
    case 2:
        if (reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->node_count)
        {
            reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->stop_sounds();
            break;
        }

        loader_state(entries)->state = 6;
        (reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader))->start_scene(loader, 0, 0, 0.0f);
        g_field_context_ref->context->state_flags.restore_active = 1;
        state++;
        break;
    case 3:
        if (g_field_context_ref->context->loader->load_flags & 1)
        {
            break;
        }

        if (g_field_context_ref->context->loader->current_object)
        {
            FieldListLinks* head = static_cast<FieldListLinks*>(g_field_context_ref->context->object_manager);
            FieldListLinks* object = head;

            for (;;)
            {
                object = object->next;

                if (!object || head == object)
                {
                    break;
                }

                static_cast<FieldObject*>(object)->object_id &= ~FIELD_OBJECT_ID_SUSPENDED;

                if (static_cast<FieldObject*>(object)->type_flags & FIELD_TYPE_ANIMATED)
                {
                    static_cast<FieldAnimatedActor*>(object)->saved_motion.callback = 0;
                }
            }

            FieldCameraMotion* saved = D_001B6464;
            FieldCamera* camera = static_cast<FieldCamera*>(g_field_context_ref->context->camera);
            FieldCameraMotion* motion = &camera->motion;
            LibPositionTransform* source = motion->attached_transform;
            copy_motion(motion, saved);
            motion->attached_transform = source;
            saved->zoom_curve = 0;
            saved->attached_transform = 0;
            saved->commands = 0;
            saved->track = 0;
            camera_position = saved->current_position;
            delete saved;
            motion->commands->release_nodes();
            motion->commands->delay = 0.0f;
            FieldFollowMotion* view = &camera->focus;
            view->commands->release_nodes();
            view->commands->delay = 0.0f;
            loader->request_removal();
            state++;
            break;
        }

        {
            s32 i;
            FieldAnimatedActor* player = static_cast<FieldAnimatedActor*>(g_field_context_ref->context->player);
            player->unload(0);
            player->stop_motion();
            FieldMotionList* motion = player->motion_list;

            if (motion)
            {
                motion->current = 0;

                for (i = 0; i < 2; i++)
                {
                    if (motion->cache[i])
                    {
                        motion->cache[i]->release();
                        motion->cache[i] = 0;
                    }
                }
            }

            g_field_context_ref->context->archives->destroy_listed(0);
            loader = (reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader))->acquire_context_loader(resource_index, 1);
            loader->completion_callback = this;
            state = 1;
            load_done = false;
            loader_state(entries)->state = 6;
        }

        break;
    case 4:
    {
        FieldCamera* camera = static_cast<FieldCamera*>(g_field_context_ref->context->camera);

        if (camera->mode == 1)
        {
            if (camera->is_switching())
            {
                break;
            }

            camera->motion.current_position = camera_position;
            camera->motion.target_position = camera_position;
        }

        g_field_context_ref->context->is_suspended = false;
        release();
        resident_sound_stop_all(g_sound, 0);

        if (done_callback)
        {
            done_callback->on_notify(0);
        }

        break;
    }
    }
}
#pragma pop

/**
 * @brief Note that the context loader finished.
 * @param arg Unused.
 */
void FieldInventionInfoReturn::on_notify(void* arg)
{
    load_done = 1;
}

/**
 * @brief Store the field to go back to, reset the state and pause the field.
 * @param resource_index Scene resource of the field to go back to.
 */
FieldInventionInfoReturn::FieldInventionInfoReturn(s32 resource_index)
{
    this->resource_index = resource_index;
    state = 0;
    load_done = 0;
    done_callback = 0;
    g_field_context_ref->context->is_suspended = 1;
    g_field_context_ref->context->menu_camera->invention_info_open = 0;
}
