#include "include_asm.h"
#include "overlays/lib/tracks.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/cell_drift_vu0.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "main/resident_data.h"
#include "vu0.h"
#include "main/object.h"
#include "overlays/lib/grid_emitter.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_random.h"
#include "main/utility.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/resource_requests.h"
#include "overlays/1067-00/menu_resources.h"
#include "overlays/1067-00/field_change.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "angle.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/shadow_object.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/shape_channel.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/scene_objects.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "clamp.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_flow_commands.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_script.h"
#include "main/input.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/pad_vibration.h"
#include "overlays/lib/character.h"
#include "main/sound.h"
#include "main/sound_set.h"
#include "main/system.h"
#include "main/entry_table.h"
#include "overlays/lib/image_capture.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/script_camera_commands.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/field_archive.h"
#include "main/heap.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/camera_motion.h"
#include "main/release_queue.h"
#include "types.h"

/** @brief Stop the pad vibration. */
FieldPadVibration::~FieldPadVibration()
{
    resident_pad_set_vibration(g_input_system, 0, 0, 0);
}

/** @brief Detach the effect and add it to the resident release queue. */
void FieldPadVibration::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Advance the timers and send the current motor levels to the pad. */
void FieldPadVibration::update()
{
    s32 level;

    elapsed += g_frame_ticks;

    if (!(elapsed < duration))
    {
        lib_object_detach_owner(this);
        release();
        return;
    }

    if (ramp_duration > 0.0f)
    {
        ramp_elapsed += g_frame_ticks;
        level = large_motor_start + ((float)large_motor - (float)large_motor_start) * (ramp_elapsed / ramp_duration);

        if (!(ramp_elapsed < ramp_duration))
        {
            ramp_elapsed = 0.0f;
            ramp_duration = 0.0f;
            large_motor_start = large_motor;
        }
    }
    else
    {
        level = large_motor_start;
    }

    if (field_system_settings()->vibration)
    {
        resident_pad_set_vibration(g_input_system, 0, small_motor, level);
    }
}

/**
 * @brief Start the vibration.
 * @param small_motor Small motor setting.
 * @param large_motor Large motor level to reach.
 * @param duration Time before the effect ends.
 * @param ramp_duration Time to reach the large motor level, or zero to set it at once.
 */
void FieldPadVibration::start(u8 small_motor, u8 large_motor, float duration, float ramp_duration)
{
    this->small_motor = 0;
    large_motor_start = 0;
    this->large_motor = 0;
    ramp_elapsed = 0.0f;
    this->ramp_duration = 0.0f;
    elapsed = 0.0f;
    this->duration = 0.0f;
    this->small_motor = small_motor;
    this->large_motor = large_motor;
    this->duration = duration;
    this->ramp_duration = ramp_duration;

    if (ramp_duration == 0.0f)
    {
        large_motor_start = this->large_motor;
    }
}

/** @brief Clear the motor levels and timers. */
void FieldPadVibration::reset()
{
    small_motor = 0;
    large_motor_start = 0;
    large_motor = 0;
    ramp_elapsed = 0.0f;
    ramp_duration = 0.0f;
    elapsed = 0.0f;
    duration = 0.0f;
}
