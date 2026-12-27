#include "include_asm.h"
#include "vu0.h"
#include "overlays/1067-00/character_resources.h"
#include "overlays/1067-00/field_sounds.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/light_random.h"
#include "main/entry_table.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/animation.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_object.h"
#include "main/resident_data.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/idle_command_list.h"
#include "angle.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "main/sound.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/depth_of_field.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "main/system.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/camera_commands.h"
#include "overlays/1067-00/field_frame.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1067-00/resource_channel.h"
#include "overlays/lib/message_window.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/quaternion_inlines.h"
#include "main/utility.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/music_loader.h"
#include "ee.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/actor_commands.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/track_actor.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/transform_list.h"
#include "main/archive.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/transitions.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/model_actor.h"
#include "types.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/image_model.h"
#include "main/release_queue.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/actor_base.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/color_model.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/vector_load_vu0.h"
#include "overlays/1067-00/map_object_inlines.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/retained_resource_loader.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/script_actor_commands.h"

extern const char g_camera_object_cpp_name[];

/** @brief Start the interpolation from the current position and mark it running. */
void FieldTransformMotion::start_interpolation()
{
    track->rebuild(&current_position.x, 0);
    interpolating = 1;
}

/**
 * @brief Report whether the interpolation is running.
 * @return True while it runs.
 */
bool FieldTransformMotion::is_busy() const
{
    return interpolating != 0;
}

/**
 * @brief Move a value a frame-scaled fraction of the way toward a target.
 * @param target Value to reach.
 * @param value Value to move.
 * @param threshold Smallest step, before scaling, that is still taken; smaller steps snap to the target.
 * @param speed Step scale.
 * @return True when the value moved and has not reached the target yet.
 */
bool FieldTransformMotion::approach_value(float target, float* value, float threshold, float speed)
{
    float divisor;

    if (g_field_context_ref->context->script->event_active)
    {
        divisor = 10.0f;
    }
    else
    {
        divisor = 5.0f;
    }

    float delta = target - *value;

    if (delta == 0.0f)
    {
        return false;
    }

    float step = speed * (delta / divisor) * field_frame_ticks();
    float size = ee_abs(step);

    if (size < speed * (threshold / divisor) * field_frame_ticks())
    {
        *value = target;
        return false;
    }

    *value = *value + step;
    return true;
}

#pragma push
#pragma inline_depth(5)
#pragma auto_inline on
/** @brief Create the interpolation and command lists once, on the field's allocation heap. */
void FieldTransformMotion::create_lists()
{
    if (!lists_created)
    {
        void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->field_heap);
        track = new (99, g_camera_object_cpp_name) FieldCameraMotionTrack;
        commands = new (100, g_camera_object_cpp_name) FieldMotionCommandList;
        resident_exchange_allocation_heap(heap);
        commands->motion = this;
        lists_created = 1;
    }
}
#pragma pop

/** @brief Create the lists if needed, update the command list, then step the position toward its interpolated target. */
void FieldTransformMotion::update_motion()
{
    create_lists();
    commands->update_nodes();

    if (interpolating && track)
    {
        if (!g_field_context_ref->context->script->event_active)
        {
            track->clear();
            interpolating = 0;
        }
        else
        {
            FieldVec4B position = current_position;
            bool finished = track->advance(&position, 0);
            reinterpret_cast<FieldVec4B*>(&target_position)->set(position);

            if (finished)
            {
                track->clear();
                interpolating = 0;
            }
        }
    }

    FieldVec4B target = reinterpret_cast<const FieldVec4B&>(target_position) + reinterpret_cast<const FieldVec4B&>(sway_offset)
        + reinterpret_cast<const FieldVec4B&>(shake_offset);
    FieldVec4A next = current_position;
    approach_value(target.x, &next.x, 0.1f, 1.0f);
    approach_value(target.y, &next.y, 0.1f, 1.0f);
    approach_value(target.z, &next.z, 0.1f, 1.0f);

    if (current_position.x != next.x)
    {
        current_position.x = next.x;
    }

    if (current_position.y != next.y)
    {
        current_position.y = next.y;
    }

    if (current_position.z != next.z)
    {
        current_position.z = next.z;
    }

    current_position.w = 1.0f;
}

/**
 * @brief Follow a new transform: hand the old one the current position, then take the new one's translation.
 * @param source Transform to follow, or null.
 * @param flags Unused.
 */
void FieldTransformMotion::follow_transform(void* source, u32 flags)
{
    if (attached_transform)
    {
        attached_transform->set_translation_vector(reinterpret_cast<const LibVector4*>(&saved_translation));
    }

    attached_transform = static_cast<LibPositionTransform*>(source);

    if (attached_transform)
    {
        saved_translation = reinterpret_cast<const FieldVec4B&>(attached_transform->translation);
    }
}

FieldTransformMotion::~FieldTransformMotion()
{
    delete track;
    track = 0;
    delete commands;
    commands = 0;
}

FieldMotionCommandList::~FieldMotionCommandList()
{
}

/** @brief Release interpolation storage, then destroy the inherited list. */
FieldCameraMotionTrack::~FieldCameraMotionTrack()
{
    release_timing();
}

/** @brief Clear the source, the lists, the motion vectors and the state bits. */
FieldTransformMotion::FieldTransformMotion()
{
    attached_transform = 0;
    current_position = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    sway_offset = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    target_position = current_position;
    shake_offset = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    interpolating = 0;
    lists_created = 0;
    motion_flags = 0;
    kind = 0;
    track = 0;
    commands = 0;
}
