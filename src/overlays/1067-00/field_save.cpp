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

FieldClass15B830::~FieldClass15B830()
{
}

s32 FieldClass15B830::get_default_list_kind()
{
    return 9;
}

void FieldClass15B830::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

// TODO: The game calls the vector assignments inside the inlined motion copy, which only an inline depth of two
// gives; find the original setting.
#pragma push
#pragma inline_depth(2)
/** @brief Step the shutdown: save the script and camera motion, release the field's objects, then load the menu scene. */
void FieldClass15B830::update()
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
            copy_motion(D_001B6464, &static_cast<FieldCamera*>(g_field_context_ref->context->camera)->unk30);
            state_saved = true;
        }
        else
        {
            state_saved = false;
        }

        state++;
        break;
    case 1:
        func_002721B0(context->context_loaders);
        state++;
        break;
    case 2:
        reinterpret_cast<FieldSoundList*>(context->sounds)->stop_or_suspend_sounds();
        state++;
        break;
    case 3:
    {
        ResidentContextSounds* music = context->sounds;
        unk28 = music->music_track;
        switch_music_track(reinterpret_cast<FieldSoundList*>(music), -1, 60, 0);
        state++;
        break;
    }
    case 4:
        reinterpret_cast<FieldScript*>(context->script)->destroy_attachments();
        state++;
        break;
    case 6:
        reinterpret_cast<FieldDisplayScript*>(context->script)->clear_field_requests(-1, 1);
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
        FieldHeldObject20* held = D_001B645C;

        if (held)
        {
            held->field_held_object_release();
            held->unk250 = 0;
        }

        state++;
        break;
    }
    case 0x10:
    {
        FieldChangeRequest* next = new FieldChangeRequest(0x156, 0x36);
        g_update_list->append_node(next, -1);
        next->unk18 = this;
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
        reinterpret_cast<FieldOccluder*>(context->occluders)->func_002D4A30();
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
        if (!stop_requested)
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
                object->object_id |= 0x80000000;
            }
        }

        reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script)->func_00217AD0(0, 0, 0);
        static_cast<FieldPlayerActor*>(g_field_context_ref->context->player)->keep_outline = true;
        ResidentContextMenuCamera* receiver = g_field_context_ref->context->menu_camera;
        receiver->unk51_6 = false;
        receiver->unk51_7 = true;

        if (receiver->preview)
        {
            func_002610E0(receiver->preview);
        }

        state++;
        break;
    }
    case 0x2C:
        if (!reinterpret_cast<FieldDisplayScript*>(context->script)->effects.transition
            || func_0022A160(reinterpret_cast<FieldDisplayScript*>(context->script)->effects.transition))
        {
            func_0020F230(reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script), 0, 0x80000000, 0x80000000, 0, 0, 0, 0.0f, 0.0f, 0.0f);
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
        FieldObject1573A0* next = new (0) FieldObject1573A0;
        next->set_source(reinterpret_cast<FieldObject1573A0Source*>(D_001B6460));
        next->unk24 = unk28;
        g_update_list->append_node(next, -1);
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

void FieldClass15B830::on_notify(void* arg)
{
    stop_requested = 1;
}

/** @brief Pause the field, drop pending loaders and queue a load of resource 0x156. */
FieldClass15B830::FieldClass15B830()
{
    void* previous_heap;
    FieldContextResourceLoader* created;

    stop_requested = false;
    state = 0;
    unk24 = g_field_context_ref->context->loader->map_index;
    static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->queue_object_releases(1);
    g_field_context_ref->context->is_suspended = 1;
    static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list)->field_request_loader_removal(-1);
    loader = new FieldClass157240;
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
    loader->select_retain_policy(0x156, 2);
    static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list)->insert(loader);
    ResidentContextMenuCamera* state = g_field_context_ref->context->menu_camera;
    state->unk51_6 = 1;
    state->opened_from_save = 1;
}

// TODO: Defined after FieldClass15B830's constructor because the game calls this copy
// there instead of inlining it. Inlining it whole needs the unit's level 6.
/** @brief Clear the retained resource selection and reset the loader. */
inline FieldContextResourceLoader::FieldContextResourceLoader()
{
    resource_index = 0;

    unk40 = 0;

    load_kind = 1;

    reset_requests();
}
