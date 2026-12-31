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
#include "overlays/1067-00/invention_info_manager.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/HeroCharacter.h"
#include "overlays/1067-00/FldScenario.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/MapManager.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/occluder_manager.h"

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
    rings = context->release_rings;

    switch (state)
    {
    case 0:
        if (rings_pending(rings))
        {
            break;
        }

        if (!g_saved_field_state)
        {
            context->loader_manager->release_all_requests();
            g_saved_field_state = new FieldSavedState;
            resident_remove_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SAVED_FIELD);
            g_field_context_ref->context->sounds->stop_or_suspend_sounds();

            {
                FieldUpdateList* saved = &g_saved_field_state->list0;
                FieldUpdateList* source = g_field_context_ref->context->sounds;
                FieldListLinks* current;
                FieldListLinks* node = source->list_head()->next;

                for (;;)
                {
                    current = node;

                    if (source->list_head() == node)
                    {
                        break;
                    }

                    node = node->next;
                    lib_object_detach_owner(current);
                    saved->append_node(current, -1);
                }
            }

            {
                FieldUpdateList* saved = &g_saved_field_state->list5;
                FieldUpdateList* source = g_field_context_ref->context->loader_manager;
                FieldListLinks* current;
                FieldListLinks* node = source->list_head()->next;

                for (;;)
                {
                    current = node;

                    if (source->list_head() == node)
                    {
                        break;
                    }

                    node = node->next;
                    lib_object_detach_owner(current);
                    saved->append_node(current, -1);
                }
            }

            void* previous_heap = resident_exchange_allocation_heap(g_field_context_ref->context->field_heap);
            g_saved_camera_motion = new (0) FieldCameraMotion;
            resident_exchange_allocation_heap(previous_heap);
            copy_motion(g_saved_camera_motion, &g_field_context_ref->context->camera->motion);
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
        context->sounds->stop_or_suspend_sounds();
        state++;
        break;
    case 3:
    {
        FieldSoundList* music = context->sounds;
        music_track = music->music;
        switch_music_track(music, -1, 60, 0);
        state++;
        break;
    }
    case 4:
        context->script->destroy_attachments();
        state++;
        break;
    case 6:
        context->script->stop_voices(-1, 1);
        state++;
        break;
    case 8:
        context->object_manager->release_character_reflections();
        state++;
        break;
    case 0xA:
        context->effects->release_objects();
        state++;
        break;
    case 0xC:
    {
        FieldCamera* camera = context->camera;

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
        FieldSharedCameraImage* held = g_shared_camera_image;

        if (held)
        {
            held->release_held_object();
            held->users = 0;
        }

        state++;
        break;
    }
    case 0x10:
    {
        FieldChangeRequest* change =
            new FieldChangeRequest(INVENTION_INFO_SCENE, FIELD_CHANGE_RELEASE_LOADER_NODES | FIELD_CHANGE_KEEP_FLAGGED_ARCHIVES |
                                                             FIELD_CHANGE_KEEP_MENU | FIELD_CHANGE_SKIP_PLAYER_FILE);
        g_update_list->append_node(change, -1);
        change->done_callback = this;
        state++;
        break;
    }
    case 0x12:
        if (context->sounds->any_sound_playing())
        {
            break;
        }

        state++;
        break;
    case 0x14:
        if (resident_sound_bank_set_is_loading(context->sound_banks))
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
        context->occluders->release_occluders();
        state++;
        break;
    case 0x1C:
        release_map_objects(context->loader, 0, 0);
        state++;
        break;
    case 0x1E:
        static_cast<LibRenderer*>(g_renderer)->blur_pass->enabled = 0;
        static_cast<LibRenderer*>(g_renderer)->glow_pass->enabled = 0;
        state++;
        break;
    case 0x20:
        resident_sound_free_read_ahead(g_sound);
        state++;
        break;
    case 0x22:
        release_link_shapes(RETAINED_LINK_SCRIPT);
        release_link_colliders(RETAINED_LINK_SCRIPT);
        state++;
        break;
    case 0x24:
        state++;
        break;
    case 0x28:
        g_saved_field_state->take_object_lists();
        g_saved_field_state->battle_options = g_field_context_ref->context->battle_options;
        state++;
        break;
    case 0x2A:
    {
        if (!change_done)
        {
            break;
        }

        context->loader_manager->release_all_requests();
        FieldListLinks* head = g_field_context_ref->context->object_manager->list_head();
        FieldListLinks* link = head;

        for (;;)
        {
            link = link->next;

            if (!link || head == link)
            {
                break;
            }

            FieldObject* object = static_cast<FieldObject*>(link);

            if (object->object_id)
            {
                object->object_id |= FIELD_OBJECT_ID_SUSPENDED;
            }
        }

        g_field_context_ref->context->script->load_script(0, 0, 0);
        g_field_context_ref->context->player->keep_shadow_mode = true;
        FieldMenuCamera* menu_camera = g_field_context_ref->context->menu_camera;
        menu_camera->keep_menu_active = false;
        menu_camera->screen_passes_cleared = true;

        if (menu_camera->menu)
        {
            field_close_menu_without_fade(menu_camera->menu);
        }

        state++;
        break;
    }
    case 0x2C:
        if (!context->script->effects.transition
            || is_transition_running(context->script->effects.transition))
        {
            start_screen_transition(g_field_context_ref->context->script, 0, 0x80000000, 0x80000000, 0, 0, 0, 0.0f, 0.0f, 0.0f);
        }

        if (g_field_context_ref->context->state_flags.menu_active)
        {
            break;
        }

        {
            FieldVec4A position(0.0f, 0.0f, 0.0f, 0.0f);
            (g_field_context_ref->context->loader)->start_scene(loader, &position, 0, 0.0f);
        }

        state++;
        break;
    case 0x2E:
    {
        if (context->loader->is_loading)
        {
            break;
        }

        loader->request_removal();
        FieldInventionInfoManager* manager = new (0) FieldInventionInfoManager;
        manager->set_saved_state(g_saved_field_state);
        manager->music_track = music_track;
        g_update_list->append_node(manager, -1);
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
    g_field_context_ref->context->object_manager->queue_object_releases(1);
    g_field_context_ref->context->is_suspended = 1;
    g_field_context_ref->context->loader_list->request_loader_removal(-1);
    loader = new FieldInventionInfoLoader;
    created = loader;

    if (created->uses_current_heap)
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
    loader->queue_field_requests(INVENTION_INFO_SCENE, PLAYER_FILE_NEVER);
    g_field_context_ref->context->loader_list->insert(loader);
    FieldMenuCamera* menu_camera = g_field_context_ref->context->menu_camera;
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
