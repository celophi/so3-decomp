#include "include_asm.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/1067-00/shape_channel.h"
#include "types.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/bounds_sphere_vu0.h"
#include "vu0.h"
#include "overlays/1067-00/field_duration.h"
#include "main/resident_data.h"
#include "overlays/1067-00/menu_windows.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_save.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/string_label.h"
#include "overlays/1067-00/grid_marker.h"
#include "main/system.h"
#include "main/object.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/text_marker.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/list_indicator_inlines.h"
#include "overlays/lib/message_window_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "main/sound.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/experience_table.h"
#include "overlays/1067-00/hp_mp_gauge.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/1067-00/selection_widgets.h"
#include "overlays/lib/character.h"
#include "overlays/lib/marker.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/lib/transform.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/menu_controller.h"
#include "overlays/1067-00/window_base.h"
#include "overlays/1067-00/map_object.h"
#include "overlays/1067-00/release_rings.h"
#include "main/release_queue.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/lib/palette_blend_channel.h"
#include "angle.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/map_effects.h"
#include "overlays/1067-00/shadow_object.h"
#include "ee.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/heap_probe.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "sdk/main/libc_0013CA60.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/track_actor.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/1067-00/field_light.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "clamp.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/rigid_body.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/transform_list.h"
#include "main/decode.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/lib/matrix.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/resource_buffer_loader.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/lib/glow.h"
#include "overlays/lib/color_fade.h"
#include "main/entry_table.h"
#include "main/utility.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/1067-00/resource_widgets.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/tooltip_frame.h"
#include "gs.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/field_archive.h"
#include "main/heap.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/door_state.h"

/**
 * @brief Divide all four components of a vector by a scalar.
 * @param left Vector to scale.
 * @param right Divisor.
 * @return The scaled vector.
 */
static inline FieldVec4B operator/(const FieldVec4B& left, float right)
{
    FieldVec4B result(left);
    float inverse = 1.0f / right;
    result.x *= inverse;
    result.y *= inverse;
    result.z *= inverse;
    result.w *= inverse;
    return result;
}

/** @brief Move the field camera, its follow target and the scene lights by the current offset. */
void FieldCameraShake::apply_offset()
{
    ResidentContext*& root = g_field_context_ref->context;
    FieldCamera* camera = static_cast<FieldCamera*>(root->camera);
    FieldFollowMotion* follow = &camera->focus;
    FieldVec4B value;
    FieldVec4B light;
    value = reinterpret_cast<const FieldVec4B&>(offset) * 0.2f;
    camera->motion.shake_offset = reinterpret_cast<FieldVec4A&>(value);
    const FieldVec4B& follow_position = reinterpret_cast<const FieldVec4B&>(follow->target_position);
    value = reinterpret_cast<const FieldVec4B&>(camera->motion.target_position) - follow_position;
    value = reinterpret_cast<const FieldVec4B&>(offset) * 0.4f *
            (40.0f + field_vector_length(reinterpret_cast<const FieldVec4A&>(value))) / 40.0f;
    follow->shake_offset = reinterpret_cast<FieldVec4A&>(value);
    light = reinterpret_cast<const FieldVec4B&>(offset) * -0.2f;
    ResidentContext*& context = g_field_context_ref->context;

    if (context->loader && context->loader->current_object)
    {
        static_cast<LibTransform*>(context->loader->current_object->transform)
            ->set_translation_vector(reinterpret_cast<LibVector4*>(&light));
    }

    FieldObjectManager* scene = g_field_context_ref->context->object_manager;

    if (scene)
    {
        scene->root_transform.set_translation_vector(reinterpret_cast<LibVector4*>(&light));
    }

    light_offset_y = light.y;
}

/**
 * @brief Set the update byte to one and copy an aligned 16-byte value.
 * @param object Receiver containing the update byte and destination value.
 * @param source Aligned value to copy.
 */
void func_001E5750(FieldCopy5750* object, const unsigned __int128* source)
{
    object->unk50 = 1;
    object->unk20 = *source;
}

/**
 * @brief Ramp the strength in (or fade it out and release the object once it reaches zero), pick a new random
 *        target offset scaled by the strength every four time units, and drift the offset towards it.
 */
void FieldCameraShake::update()
{
    float level;

    if (duration != 0.0f && !(elapsed < duration))
    {
        strength -= 0.1f * g_frame_ticks;

        if (strength <= 0.0f)
        {
            lib_object_detach_owner(this);
            release();
            return;
        }

        level = strength;
    }
    else
    {
        elapsed += g_frame_ticks;

        if (ramp_duration == 0.0f)
        {
            level = strength;
        }
        else if (!(ramp_elapsed < ramp_duration))
        {
            level = strength;
        }
        else
        {
            ramp_elapsed += g_frame_ticks;
            level = previous_strength + (strength - previous_strength) * ramp_elapsed / ramp_duration;
        }
    }

    retarget_timer -= speed * g_frame_ticks;

    if (retarget_timer <= 0.0f)
    {
        s32 seed = field_random();
        FieldVec4B target;
        target.x = 0.075f * ((seed & 0xFF) % 20 - 10) * level;
        target.y = 0.075f * ((seed >> 8 & 0xFF) % 20 - 10) * level;
        target.z = 0.075f * ((seed >> 16 & 0xFF) % 20 - 10) * level;
        target -= reinterpret_cast<const FieldVec4B&>(offset);
        reinterpret_cast<FieldVec4B&>(offset_step) = target * (1.0f / (retarget_timer = 4.0f));
    }

    reinterpret_cast<FieldVec4B&>(offset) += reinterpret_cast<const FieldVec4B&>(offset_step) * speed * g_frame_ticks;
    offset.w = 1.0f;
    apply_offset();
}

/** @brief Clear the offset, apply it once more, then add this object to the resident queue. */
void FieldCameraShake::release()
{
    offset = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    apply_offset();
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Restart the shake, ramping from the current strength to a new one.
 * @param strength Strength to shake at.
 * @param duration Time before the shake fades out, or zero to shake until stopped.
 * @param ramp_duration Time to reach the new strength, or zero to switch at once.
 * @param speed How fast the offset moves and picks new targets.
 */
void FieldCameraShake::start(float strength, float duration, float ramp_duration, float speed)
{
    previous_strength = this->strength;
    reset();
    this->strength = strength;
    this->duration = duration;
    this->ramp_duration = ramp_duration;
    this->speed = speed;
}

/** @brief Destroy the object. */
FieldCameraShake::~FieldCameraShake()
{
}

/** @brief Clear the queued object's state. */
FieldCameraShake::FieldCameraShake()
{
    key = 5;
    reset();
}
