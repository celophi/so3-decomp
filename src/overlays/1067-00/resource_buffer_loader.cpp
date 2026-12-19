#include "include_asm.h"
#include "overlays/1067-00/resource_buffer_loader.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/shutdown_sequence.h"
#include "main/resident_data.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/model.h"
#include "main/sound_set.h"
#include "main/system.h"
#include "main/utility.h"

/** @brief Destroy the object. */
FieldProgramExit::~FieldProgramExit()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 9.
 */
s32 FieldProgramExit::get_default_list_kind()
{
    return 9;
}

/** @brief Detach the object and add it to the resident release queue. */
void FieldProgramExit::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** Partial field context member at offset 0x14 with an attached object at 0x300. */
struct FieldContextOwner2D4D80
{
    u8 unk00[0x300];
    FieldListObject* unk300;
};

/** @brief Run the field shutdown once the load has finished and a stop was requested. */
void FieldProgramExit::update()
{
    resident_get_entry_table(resident_get_system());
    ResidentContext* context = g_field_context_ref->context;
    FieldLoaderManager* manager = static_cast<FieldLoaderManager*>(context->loader_manager);

    switch (stage)
    {
    case 0:
        reinterpret_cast<FieldListLinks*>(context->object_manager)->field_release_objects(0);
        reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->stop_or_suspend_sounds();
        static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->release_character_shadows();
        stage++;
        break;

    case 2:
    {
        if (reinterpret_cast<FieldSoundList*>(context->sounds)->any_sound_playing())
        {
            return;
        }

        if (resident_sound_bank_set_get_pending(g_field_context_ref->context->sound_banks))
        {
            return;
        }

        reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->release_nodes();
        static_cast<FieldEffectList*>(g_field_context_ref->context->effects)->release_nodes();
        static_cast<FieldEventShapeList*>(g_field_context_ref->context->event_shapes)->release_nodes();
        g_field_context_ref->context->controllers->release_nodes();
        g_field_context_ref->context->occluders->release_nodes();
        g_field_context_ref->context->object_slots->field_clear_object_slots();
        manager->release_all_requests();
        reinterpret_cast<FieldOccluder*>(g_field_context_ref->context->occluders)->release_occluders();

        FieldContextOwner2D4D80* owner = static_cast<FieldContextOwner2D4D80*>(g_field_context_ref->context->camera);

        if (owner->unk300 != 0)
        {
            lib_object_detach_owner(owner->unk300);
            owner->unk300->release();
            owner->unk300 = 0;
        }

        release_resource_buffers(reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader), 0, 0);
        static_cast<LibRenderer*>(g_renderer)->unk4464->unkaf = 0;
        static_cast<LibRenderer*>(g_renderer)->unk4468->unkaf = 0;
        LibRendererExtra* extra = static_cast<LibRenderer*>(g_renderer)->extra;
        extra->enabled = 0;
        extra->display = 0;
        D_001B6550 = 0;
        stage++;
        break;
    }

    default:
        stage++;
        break;
    }

    if (stage > 2 && field_released && receiver.done)
    {
        lib_object_detach_owner(this);
        release();
        g_field_context_ref->context->exit_program = buffer;
        g_update_list->append_node(new (0) FieldShutdownSequence, -1);
    }
}

/**
 * @brief Note that the field change has released the field.
 * @param arg Unused.
 */
void FieldProgramExit::on_notify(void* arg)
{
    field_released = 1;
}

/** @brief Queue resource 2 into a new buffer, add a FieldChangeRequest reporting here and start the level fade. */
FieldProgramExit::FieldProgramExit()
{
    receiver.done = 0;
    u32 size = (resident_get_resource_size(g_resource_archive, 2) + 0x7FF) & ~0x7FF;
    void* previous_heap = resident_exchange_allocation_heap(0);
    buffer = new (0) u8[size];
    resident_exchange_allocation_heap(previous_heap);
    resident_queue_resource_request(g_resource_queue, 2, buffer, 0x80000001, 0x34BC1, &receiver, size, 0, 1);

    FieldChangeRequest* fade = new FieldChangeRequest(-1, FIELD_CHANGE_RELEASE_LOADER_NODES);
    fade->done_callback = this;
    g_update_list->append_node(fade, -1);

    move_level(g_field_context_ref->context->sounds, 100.0f, 0.0f);
    switch_music_track(reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds), FIELD_MUSIC_NONE, 0, 0);
    g_field_context_ref->context->state_flags.exit_pending = 1;
    field_released = 0;
    stage = 0;
}
