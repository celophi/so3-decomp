#include "include_asm.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/script_object.h"
#include "main/resident_data.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/script_field_commands.h"

/** @brief Detach the object and add it to the resident release queue. */
void FieldDelayedObject::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Report the list this object joins by default.
 * @return Always 4.
 */
s32 FieldDelayedObject::get_default_list_kind()
{
    return 4;
}

extern const char D_31AD40[];

/** @brief Count down the delay, fade out, then hand the field back to the party leader. */
void FieldDelayedObject::update()
{
    if (g_field_context_ref->context->state_flags.menu_active)
    {
        return;
    }

    if (g_field_context_ref->context->is_suspended || g_field_context_ref->context->state_flags.battle_starting)
    {
        lib_object_detach_owner(this);
        release();
        return;
    }

    unk18 = unk18 - g_frame_ticks;

    if (unk18 < 50.0f && !unk1d_0)
    {
        unk1d_0 = 1;
        func_0020F230((FieldDisplayScript*)g_field_context_ref->context->script, 0, 0, 0x80000000, 0, 0, 0, 30.0f, 0.0f,
                      0.0f);
    }

    if (unk18 <= 0.0f)
    {
        start_camera_shake(g_field_context_ref->context->script, 0.0f, 0.0f, 0.0f, 0.0f);
        FieldCallback* callback = static_cast<FieldCallback*>(g_field_context_ref->context->transition_callback);

        if (callback)
        {
            s32 done = 0;
            callback->on_notify(&done);

            if (!done)
            {
                ResidentContext* context = g_field_context_ref->context;
                ::operator delete(context->transition_callback);
                context->transition_callback = 0;
            }
        }

        lib_object_detach_owner(this);
        release();
        static_cast<FieldListLinks*>(g_field_context_ref->context->object_manager)->field_reset_object_states();
        func_0020F230((FieldDisplayScript*)g_field_context_ref->context->script, 0, 0x80000000, 0, 0, 0, 0, 20.0f, 0.0f,
                      0.0f);

        FieldAnimatedActor* actor = static_cast<FieldAnimatedActor*>(g_field_context_ref->context->player);

        if (actor->has_actor_flags(0x200))
        {
            actor->enable_linked_object();
        }

        static_cast<FieldPlayerActor*>(actor)->reset_state(1);
        FieldDisplayScript* display = (FieldDisplayScript*)g_field_context_ref->context->script;
        actor->set_position(&display->unk5e0);
        set_rotation_and_facing(actor, (const FieldVector2624*)&display->unk5f0, 0.0f);

        if (actor->idle_commands)
        {
            actor->idle_commands->release_nodes();
        }

        actor->play_idle_motion();
        actor->motion_list->set_parameters(actor->motion_set, 4, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
        actor->func_00200110(0);
        actor->fall_speed = 0.0f;

        FieldCamera* camera = static_cast<FieldCamera*>(g_field_context_ref->context->camera);
        camera->reset_to_default(1);
        FieldVec4A axis(0.0f, ((FieldDisplayScript*)g_field_context_ref->context->script)->unk600, 0.0f, 1.0f);
        camera->unk30.set_rotation(axis);
        func_00225790(camera, D_31AD40, 3);
        camera->unk250.move_to_target(1);
        camera->unk30.update_placement();
        camera->mode = unk1c;
        static_cast<FieldEffectList*>(g_field_context_ref->context->effects)->clear_objects();
        static_cast<FieldUpdateList&>(*(FieldDisplayScript*)g_field_context_ref->context->script).release_nodes();
        g_field_context_ref->context->script->event_active = 0;
        g_field_context_ref->context->transition_active = 0;
        create_action_prompt(1);
    }
}

FieldDelayedObject::~FieldDelayedObject()
{
}

s32 start_timed_transition(FieldDelayedObject* object, s32 effect, const FieldVec4A* position, const FieldVec4A* direction,
                  float delay)
{
    if (g_field_context_ref->context->transition_active)
    {
        return 0;
    }

    if (effect)
    {
        object->unk14 = new (0) FieldClass156E60;
        object->unk14->unk30 = *direction;
        object->unk14->unk20 = *position;
        g_update_list->append_node(object->unk14, -1);
        start_vibration(g_field_context_ref->context->script, 1, 0xC4, 30.0f, 0.0f);
    }

    object->unk18 = delay;
    g_field_context_ref->context->script->event_active = 1;
    g_field_context_ref->context->transition_active = 1;
    object->unk1c = static_cast<FieldCamera*>(g_field_context_ref->context->camera)->mode;
    static_cast<FieldCamera*>(g_field_context_ref->context->camera)->mode = 1;
    static_cast<FieldAnimatedActor*>(g_field_context_ref->context->player)->actor_flags |= 8;
    return 1;
}
