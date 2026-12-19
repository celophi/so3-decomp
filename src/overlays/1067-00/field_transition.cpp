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
void FieldReturnTransition::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Report the list this object joins by default.
 * @return Always 4.
 */
s32 FieldReturnTransition::get_default_list_kind()
{
    return 4;
}

extern const char D_31AD40[];

/**
 * @brief Count down the delay and fade out; then put the player and the camera back at the field's return point and
 * fade in.
 */
void FieldReturnTransition::update()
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

    timer = timer - g_frame_ticks;

    if (timer < 50.0f && !fade_started)
    {
        fade_started = 1;
        start_screen_transition((FieldDisplayScript*)g_field_context_ref->context->script, 0, 0, 0x80000000, 0, 0, 0, 30.0f, 0.0f,
                      0.0f);
    }

    if (timer <= 0.0f)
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
        start_screen_transition((FieldDisplayScript*)g_field_context_ref->context->script, 0, 0x80000000, 0, 0, 0, 0, 20.0f, 0.0f,
                      0.0f);

        FieldAnimatedActor* actor = static_cast<FieldAnimatedActor*>(g_field_context_ref->context->player);

        if (actor->has_actor_flags(ACTOR_FLAG_ON_EDGE))
        {
            actor->leave_edge();
        }

        static_cast<FieldPlayerActor*>(actor)->reset_state(1);
        FieldDisplayScript* display = (FieldDisplayScript*)g_field_context_ref->context->script;
        actor->set_position(&display->return_position);
        set_rotation_and_facing(actor, (const FieldVector2624*)&display->return_rotation, 0.0f);

        if (actor->idle_commands)
        {
            actor->idle_commands->release_nodes();
        }

        actor->play_idle_motion();
        actor->motion_list->set_parameters(actor->motion_set, 4, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
        actor->set_move_state(0);
        actor->fall_speed = 0.0f;

        FieldCamera* camera = static_cast<FieldCamera*>(g_field_context_ref->context->camera);
        camera->reset_to_default(1);
        FieldVec4A axis(0.0f, ((FieldDisplayScript*)g_field_context_ref->context->script)->return_camera_heading, 0.0f, 1.0f);
        camera->motion.set_rotation(axis);
        queue_named_camera_switch(camera, D_31AD40, 3);
        camera->focus.move_to_target(1);
        camera->motion.update_placement();
        camera->mode = saved_camera_mode;
        static_cast<FieldEffectList*>(g_field_context_ref->context->effects)->clear_objects();
        static_cast<FieldUpdateList&>(*(FieldDisplayScript*)g_field_context_ref->context->script).release_nodes();
        g_field_context_ref->context->script->event_active = 0;
        g_field_context_ref->context->transition_active = 0;
        create_action_prompt(1);
    }
}

FieldReturnTransition::~FieldReturnTransition()
{
}

/**
 * @brief Start sending the player back to the field's return point after a delay, optionally with a glow burst and a
 * rumble; the player stops colliding and the camera holds still meanwhile.
 * @param object Transition object to start.
 * @param effect Nonzero to add the glow burst and rumble the pad.
 * @param position Glow burst position.
 * @param direction Glow burst angles.
 * @param delay Ticks until the player is moved; the fade out starts 50 ticks before.
 * @return Zero when a transition is already running, otherwise 1.
 */
s32 start_timed_transition(FieldReturnTransition* object, s32 effect, const FieldVec4A* position, const FieldVec4A* direction,
                  float delay)
{
    if (g_field_context_ref->context->transition_active)
    {
        return 0;
    }

    if (effect)
    {
        object->glow_burst = new (0) FieldGlowBurst;
        object->glow_burst->angles = *direction;
        object->glow_burst->position = *position;
        g_update_list->append_node(object->glow_burst, -1);
        start_vibration(g_field_context_ref->context->script, 1, 0xC4, 30.0f, 0.0f);
    }

    object->timer = delay;
    g_field_context_ref->context->script->event_active = 1;
    g_field_context_ref->context->transition_active = 1;
    object->saved_camera_mode = static_cast<FieldCamera*>(g_field_context_ref->context->camera)->mode;
    static_cast<FieldCamera*>(g_field_context_ref->context->camera)->mode = 1;
    static_cast<FieldAnimatedActor*>(g_field_context_ref->context->player)->actor_flags |= ACTOR_FLAG_NO_COLLISION;
    return 1;
}
