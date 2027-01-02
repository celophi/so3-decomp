#include "include_asm.h"
#include "overlays/1067-00/BlockEffect.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/heap_probe.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/1067-00/FldCharacter.h"
#include "angle.h"
#include "ee.h"
#include "main/resident_data.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/MapManager.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/transform.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/color_model.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/vector_load_vu0.h"
#include "overlays/1067-00/map_object_inlines.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/FldScenario.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/lib/image_model.h"
#include "main/main.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "main/archive.h"
#include "overlays/lib/color_fade.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/BattleSwitcher.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "main/utility.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/field_frame.h"
#include "main/object_list.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/1067-00/AnimationCharacter.h"
#include "overlays/lib/vector.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/glow_effects.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/light_actor.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/WhiteBreath.h"
#include "overlays/1067-00/NPCCharacter.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/model.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "main/sound.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/depth_of_field.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/HeroCharacter.h"
#include "overlays/1067-00/menu_camera.h"
#include "types.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/CharacterManager.h"
#include "overlays/1067-00/SceChar.h"

/**
 * @brief Script command: switch the event camera on (bit 0 of the flags) or off. Switching on saves the camera
 * owner's and the field image's state, narrows the camera and resets the player's motion; switching off restores
 * them, drops the depth of field and the player's event state, and restores the display and sound.
 * @param flags Bit 0 switches the camera on; bit 4 skips the mode-one command when switching on.
 */
void FieldDisplayScript::set_event_camera(u32 flags)
{
    bool enable;
    FieldCamera* owner;
    FieldCameraMotion* motion;
    FieldMapWindow* image;
    u32 on;
    FieldPlayerActor* player;
    on = flags & 1;
    enable = on;

    if (enable && g_field_context_ref->context->item_panel)
    {
        g_field_context_ref->context->item_panel->skip_prompt_effect();
    }

    if ((event_active && enable) || (!event_active && !enable))
    {
        return;
    }

    event_active = on != 0;
    owner = g_field_context_ref->context->camera;
    motion = &owner->motion;
    image = g_field_context_ref->context->loader->map_window;
    player = g_field_context_ref->context->player;
    motion->set_focus_distance(0.0f, 0.0f);

    if (enable)
    {
        motion->script_flag = 0;
        motion->set_focus_distance(0.0f, 0.0f);
        owner->saved_mode = owner->mode;
        owner->aperture_goal = 22.4f;
        owner->aperture_step = (22.4f - owner->aperture) / 15.0f;
        owner->aperture_ticks = 15.0f;
        owner->track_focus_distance = 1;

        if (owner->active_camera)
        {
            owner->active_camera->track_focus_distance = 1;
        }

        set_depth_range(owner, 0, 40.0f, 1000000.0f);

        if (image)
        {
            u8 previous = image->layout;
            image->previous_layout = previous;
            image->unk13dc[0] = previous;
            image->layout = 2;
        }

        if (!(flags & 0x10))
        {
            FieldDisplayEffectRequest* command = new FieldDisplayEffectRequest;

            if (command)
            {
                command->enabled = 1;
                command->unk19 = 1;
                command->unk1a = 0;
                command->level = 2;
                g_update_list->append_node(command, -1);
            }
        }

        if (player->shadow_switch_pending)
        {
            player->saved_shadow_copies_shown = player->next_shadow_copies_shown;
        }
        else
        {
            player->saved_shadow_copies_shown = player->shadow_copies_shown;
        }

        player->restore_opacity();
        return;
    }

    owner->mode = owner->saved_mode;
    owner->aperture_goal = 22.4f;
    owner->aperture_step = (22.4f - owner->aperture) / 15.0f;
    owner->aperture_ticks = 15.0f;
    owner->track_focus_distance = 1;

    if (owner->active_camera)
    {
        owner->active_camera->track_focus_distance = 1;
    }

    if (owner->depth_of_field)
    {
        lib_object_detach_owner(owner->depth_of_field);
        owner->depth_of_field->destroy();
        owner->depth_of_field = 0;
    }

    reset_depth_range(owner);
    FieldDisplayEffectRequest* command = new FieldDisplayEffectRequest;

    if (command)
    {
        command->enabled = 0;
        command->unk19 = 1;
        command->unk1a = 0;
        command->level = 2;
        g_update_list->append_node(command, -1);
    }

    motion->turn_duration = CAMERA_TURN_TIME;
    motion->script_flag = 1;
    motion->commands->release_nodes();
    motion->commands->delay = 0.0f;
    u8 previous = motion->lean_mode;
    motion->lean_mode = CAMERA_LEAN_NONE;

    if (previous)
    {
        motion->set_roll_target(0.0f, CAMERA_LEAN_TIME);
    }

    motion->set_focus_distance(0.0f, 0.0f);
    FieldFollowMotion* look = &owner->focus;

    if (look->followed_key)
    {
        look->select_target(0, 1);
    }
    else
    {
        look->motion_flags |= CAMERA_FOLLOWING_TARGET;
    }

    look->commands->release_nodes();
    look->commands->delay = 0.0f;

    if (player->idle_commands)
    {
        player->idle_commands->restart_idle_animation();
    }

    player->commands.release_nodes();
    player->commands.delay = 0.0f;
    schedule_shadow_switch(player, player->saved_shadow_copies_shown);
    player->actor_flags &= ~(ACTOR_FLAG_NO_COLLISION | ACTOR_FLAG_IN_EVENT | ACTOR_FLAG_NO_FOOT_EFFECTS);
    player->select_step_sound_kind();

    if (player->motion_list)
    {
        player->motion_list->flags |= MOTION_ROOT_MOTION;
    }

    g_field_context_ref->context->time_scale = 1.0f;
    field_set_display_blend(g_field_context_ref->context, 0.0f);

    if (image)
    {
        image->previous_layout = image->layout;
        image->layout = image->unk13dc[0];
    }

    g_field_context_ref->context->menu_camera->button_delay = 10.0f;
    move_level(g_field_context_ref->context->sounds, 100.0f, 0.0f);
    resident_sound_set_listener(g_sound, motion->attached_transform, LISTENER_OFFSET, LISTENER_RANGE);
    create_action_prompt(1);
    release_link_shapes(RETAINED_LINK_SCRIPT);
    release_link_colliders(RETAINED_LINK_SCRIPT);
    resident_sound_free_read_ahead(g_sound);
}
