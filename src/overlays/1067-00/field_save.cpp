#include "include_asm.h"
#include "main/resident_data.h"
#include "main/entry_table.h"
#include "main/main.h"
#include "main/sound_set.h"
#include "main/system.h"
#include "main/utility.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_save.h"
#include "overlays/1067-00/button_wait.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/field_loader.h"

/** Scene resource the main menu's invention info item loads. */
enum
{
    INVENTION_INFO_SCENE = 0x156
};

FieldInventionInfoEnter::~FieldInventionInfoEnter()
{
}

s32 FieldInventionInfoEnter::get_default_list_kind()
{
    return 9;
}

void FieldInventionInfoEnter::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

// TODO: The game calls the vector assignments inside the inlined motion copy, which only an inline depth of two
// gives; find the original setting.
#pragma push
#pragma inline_depth(2)
/**
 * @brief Step the hand-over: keep the field's state and camera motion, release the field's objects, then start the
 * invention info scene and hand over to the object that waits to go back.
 */
void FieldInventionInfoEnter::update()
{
    resident_get_entry_table(resident_get_system());
    FieldReleaseRings* rings;
    ResidentContext* context = g_field_context_ref->context;
    rings = static_cast<FieldReleaseRings*>(context->release_rings);

    switch (state)
    {
    case 0:
        if (rings_pending(rings))
        {
            break;
        }

        if (!D_001B6460)
        {
            static_cast<FieldLoaderManager*>(context->loader_manager)->release_all_requests();
            D_001B6460 = new FieldSavedState;
            resident_remove_entry(resident_get_entry_table(resident_get_system()), 5);
            reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->stop_or_suspend_sounds();

            {
                FieldUpdateList* saved = &D_001B6460->list0;
                FieldUpdateList* source = reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds);
                FieldListLinks* current;
                FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&source->sentinel)->next;

                for (;;)
                {
                    current = node;

                    if (reinterpret_cast<FieldListLinks*>(&source->sentinel) == node)
                    {
                        break;
                    }

                    node = node->next;
                    lib_object_detach_owner(current);
                    saved->append_node(current, -1);
                }
            }

            {
                FieldUpdateList* saved = &D_001B6460->list5;
                FieldUpdateList* source = static_cast<FieldLoaderManager*>(g_field_context_ref->context->loader_manager);
                FieldListLinks* current;
                FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&source->sentinel)->next;

                for (;;)
                {
                    current = node;

                    if (reinterpret_cast<FieldListLinks*>(&source->sentinel) == node)
                    {
                        break;
                    }

                    node = node->next;
                    lib_object_detach_owner(current);
                    saved->append_node(current, -1);
                }
            }

            void* previous_heap = resident_exchange_allocation_heap(g_field_context_ref->context->field_heap);
            D_001B6464 = new (0) FieldCameraMotion;
            resident_exchange_allocation_heap(previous_heap);
            copy_motion(D_001B6464, &static_cast<FieldCamera*>(g_field_context_ref->context->camera)->motion);
            state_saved = true;
        }
        else
        {
            state_saved = false;
        }

        state++;
        break;
    case 1:
        field_controllers_release_resources(context->controllers);
        state++;
        break;
    case 2:
        reinterpret_cast<FieldSoundList*>(context->sounds)->stop_or_suspend_sounds();
        state++;
        break;
    case 3:
    {
        ResidentContextSounds* music = context->sounds;
        music_track = music->music_track;
        switch_music_track(reinterpret_cast<FieldSoundList*>(music), -1, 60, 0);
        state++;
        break;
    }
    case 4:
        reinterpret_cast<FieldScript*>(context->script)->destroy_attachments();
        state++;
        break;
    case 6:
        reinterpret_cast<FieldDisplayScript*>(context->script)->stop_voices(-1, 1);
        state++;
        break;
    case 8:
        static_cast<FieldObjectManager*>(context->object_manager)->release_character_shadows();
        state++;
        break;
    case 0xA:
        static_cast<FieldEffectList*>(context->effects)->release_objects();
        state++;
        break;
    case 0xC:
    {
        FieldCamera* camera = static_cast<FieldCamera*>(context->camera);

        if (camera->depth_of_field)
        {
            lib_object_detach_owner(camera->depth_of_field);
            camera->depth_of_field->destroy();
            camera->depth_of_field = 0;
        }

        state++;
        break;
    }
    case 0xE:
    {
        FieldSharedCameraImageRef* held = D_001B645C;

        if (held)
        {
            held->field_held_object_release();
            held->users = 0;
        }

        state++;
        break;
    }
    case 0x10:
    {
        FieldChangeRequest* change =
            new FieldChangeRequest(INVENTION_INFO_SCENE, FIELD_CHANGE_RELEASE_LOADER_NODES | FIELD_CHANGE_KEEP_FLAGGED_ARCHIVES |
                                                             FIELD_CHANGE_KEEP_MENU | FIELD_CHANGE_SKIP_AUXILIARY);
        g_update_list->append_node(change, -1);
        change->done_callback = this;
        state++;
        break;
    }
    case 0x12:
        if (reinterpret_cast<FieldSoundList*>(context->sounds)->any_sound_playing())
        {
            break;
        }

        state++;
        break;
    case 0x14:
        if (resident_sound_bank_set_get_pending(context->sound_banks))
        {
            break;
        }

        state++;
        break;
    case 0x16:
        if (rings_pending(rings))
        {
            break;
        }

        state++;
        break;
    case 0x18:
        state++;
        break;
    case 0x1A:
        reinterpret_cast<FieldOccluder*>(context->occluders)->release_occluders();
        state++;
        break;
    case 0x1C:
        release_resource_buffers(reinterpret_cast<FieldLoader*>(context->loader), 0, 0);
        state++;
        break;
    case 0x1E:
        static_cast<LibRenderer*>(g_renderer)->unk4464->unkaf = 0;
        static_cast<LibRenderer*>(g_renderer)->unk4468->unkaf = 0;
        state++;
        break;
    case 0x20:
        resident_sound_free_read_ahead(g_sound);
        state++;
        break;
    case 0x22:
        func_00428B90(1);
        func_004288C0(1);
        state++;
        break;
    case 0x24:
        state++;
        break;
    case 0x28:
        D_001B6460->take_object_lists();
        D_001B6460->unk8cc = g_field_context_ref->context->battle_options;
        state++;
        break;
    case 0x2A:
    {
        if (!change_done)
        {
            break;
        }

        static_cast<FieldLoaderManager*>(context->loader_manager)->release_all_requests();
        FieldObject* head = static_cast<FieldObject*>(g_field_context_ref->context->object_manager);
        FieldObject* object = head;

        for (;;)
        {
            object = static_cast<FieldObject*>(object->next);

            if (!object || head == object)
            {
                break;
            }

            if (object->object_id)
            {
                object->object_id |= FIELD_OBJECT_ID_SUSPENDED;
            }
        }

        reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script)->load_script(0, 0, 0);
        static_cast<FieldPlayerActor*>(g_field_context_ref->context->player)->keep_outline = true;
        ResidentContextMenuCamera* menu_camera = g_field_context_ref->context->menu_camera;
        menu_camera->keep_menu_active = false;
        menu_camera->fog_cleared = true;

        if (menu_camera->preview)
        {
            field_close_menu_without_fade(menu_camera->preview);
        }

        state++;
        break;
    }
    case 0x2C:
        if (!reinterpret_cast<FieldDisplayScript*>(context->script)->effects.transition
            || is_transition_running(reinterpret_cast<FieldDisplayScript*>(context->script)->effects.transition))
        {
            start_screen_transition(reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script), 0, 0x80000000, 0x80000000, 0, 0, 0, 0.0f, 0.0f, 0.0f);
        }

        if (g_field_context_ref->context->state_flags.menu_active)
        {
            break;
        }

        {
            FieldVec4A position(0.0f, 0.0f, 0.0f, 0.0f);
            (reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader))->start_scene(loader, &position, 0, 0.0f);
        }

        state++;
        break;
    case 0x2E:
    {
        if (context->loader->load_flags & 1)
        {
            break;
        }

        loader->request_removal();
        FieldInventionInfoWait* wait = new (0) FieldInventionInfoWait;
        wait->set_source(reinterpret_cast<FieldObject1573A0Source*>(D_001B6460));
        wait->music_track = music_track;
        g_update_list->append_node(wait, -1);
        g_field_context_ref->context->is_suspended = false;
        release();
        break;
    }
    default:
        state++;
        break;
    }
}
#pragma pop

/**
 * @brief Note that the change request finished.
 * @param arg Unused.
 */
void FieldInventionInfoEnter::on_notify(void* arg)
{
    change_done = 1;
}

/** @brief Pause the field, drop the pending loaders and queue the invention info scene's load. */
FieldInventionInfoEnter::FieldInventionInfoEnter()
{
    void* previous_heap;
    FieldContextResourceLoader* created;

    change_done = false;
    state = 0;
    map_index = g_field_context_ref->context->loader->map_index;
    static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->queue_object_releases(1);
    g_field_context_ref->context->is_suspended = 1;
    static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list)->field_request_loader_removal(-1);
    loader = new FieldInventionInfoLoader;
    created = loader;

    if (created->unk30_0)
    {
        if (created->requests != 0)
        {
            delete[] created->requests;
        }

        created->requests = new (0) FieldSceneResourceRequest[3];
    }
    else
    {
        previous_heap = resident_exchange_allocation_heap(g_field_context_ref->context->field_heap);

        if (created->requests != 0)
        {
            delete[] created->requests;
        }

        created->requests = new (0) FieldSceneResourceRequest[3];
        resident_exchange_allocation_heap(previous_heap);
    }

    created->request_capacity = 3;
    loader->queue_field_requests(INVENTION_INFO_SCENE, 2);
    static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list)->insert(loader);
    ResidentContextMenuCamera* menu_camera = g_field_context_ref->context->menu_camera;
    menu_camera->keep_menu_active = 1;
    menu_camera->invention_info_open = 1;
}

// TODO: Defined after FieldInventionInfoEnter's constructor because the game calls this copy
// there instead of inlining it. Inlining it whole needs the unit's level 6.
/** @brief Clear the retained resource selection and reset the loader. */
inline FieldContextResourceLoader::FieldContextResourceLoader()
{
    resource_index = 0;

    load_options = 0;

    load_kind = 1;

    reset_requests();
}
