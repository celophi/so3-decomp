#include "include_asm.h"
#include "clamp.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/character.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/shadow_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/model.h"
#include "vu0.h"
#include "main/resident_data.h"
#include "overlays/1067-00/height_map_object.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/matrix.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/rigid_body.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/transform_list.h"
#include "main/decode.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/field_frame.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "main/sound.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/lib/grid_emitter.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/timed_command_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/shape_channel.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/path_motion.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/lib/battle_setup.h"
#include "main/sound_set.h"
#include "overlays/1067-00/resource_requests.h"
#include "overlays/1067-00/menu_resources.h"
#include "main/utility.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/resource_channel.h"
#include "overlays/1070-00/debug_build.h"
#include "main/release_queue.h"
#include "main/object.h"
#include "overlays/lib/save_data.h"
#include "angle.h"
#include "overlays/1067-00/event_shapes.h"
#include "types.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/script_actor_commands.h"

extern const char g_lay_penalty_cpp_name[];

/**
 * @brief Report this prompt's default list kind.
 * @return Always 3.
 */
s32 FieldActionPrompt::get_default_list_kind()
{
    return 3;
}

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

extern const char g_return_camera_name[];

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
        start_screen_transition(g_field_context_ref->context->script, 0, 0, 0x80000000, 0, 0, 0, 30.0f, 0.0f,
                      0.0f);
    }

    if (timer <= 0.0f)
    {
        start_camera_shake(g_field_context_ref->context->script, 0.0f, 0.0f, 0.0f, 0.0f);
        FieldCallback* callback = g_field_context_ref->context->transition_callback;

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
        g_field_context_ref->context->object_manager->list_head()->reset_object_states();
        start_screen_transition(g_field_context_ref->context->script, 0, 0x80000000, 0, 0, 0, 0, 20.0f, 0.0f,
                      0.0f);

        FieldAnimatedActor* actor = g_field_context_ref->context->player;

        if (actor->has_actor_flags(ACTOR_FLAG_ON_EDGE))
        {
            actor->leave_edge();
        }

        static_cast<FieldPlayerActor*>(actor)->reset_state(1);
        FieldDisplayScript* display = g_field_context_ref->context->script;
        actor->set_position(&display->return_position);
        actor->set_rotation_and_facing(&display->return_rotation, 0.0f);

        if (actor->idle_commands)
        {
            actor->idle_commands->release_nodes();
        }

        actor->play_idle_motion();
        actor->motion_list->set_parameters(actor->motion_set, MOTION_REPEAT, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
        actor->set_move_state(MOVE_STATE_WALK);
        actor->fall_speed = 0.0f;

        FieldCamera* camera = g_field_context_ref->context->camera;
        camera->reset_to_default(1);
        FieldVec4A axis(0.0f, (g_field_context_ref->context->script)->return_camera_heading, 0.0f, 1.0f);
        camera->motion.set_rotation(axis);
        queue_named_camera_switch(camera, g_return_camera_name, ATTACH_PLACE_CAMERA | ATTACH_EASE_TURN);
        camera->focus.move_to_target(1);
        camera->motion.update_placement();
        camera->mode = saved_camera_mode;
        g_field_context_ref->context->effects->clear_objects();
        static_cast<FieldUpdateList&>(*g_field_context_ref->context->script).release_nodes();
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
        object->glow_burst = new (25, g_lay_penalty_cpp_name) FieldGlowBurst;
        object->glow_burst->angles = *direction;
        object->glow_burst->position = *position;
        g_update_list->append_node(object->glow_burst, -1);
        start_vibration(g_field_context_ref->context->script, 1, 0xC4, 30.0f, 0.0f);
    }

    object->timer = delay;
    g_field_context_ref->context->script->event_active = 1;
    g_field_context_ref->context->transition_active = 1;
    object->saved_camera_mode = g_field_context_ref->context->camera->mode;
    g_field_context_ref->context->camera->mode = CAMERA_MODE_FREE;
    g_field_context_ref->context->player->actor_flags |= ACTOR_FLAG_NO_COLLISION;
    return 1;
}
