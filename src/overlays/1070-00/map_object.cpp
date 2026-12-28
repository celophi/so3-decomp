#include "include_asm.h"
#include "overlays/1070-00/debug_build.h"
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
#include "overlays/1067-00/delayed_link_list.h"
#include "overlays/lib/light_list.h"
#include "overlays/1067-00/field_object.h"
#include "overlays/lib/counted_list.h"

#include "overlays/lib/debug_allocation.h"

extern char g_atr_character_cpp_name[];

/** @brief Delete the optional channel and destroy the inherited field object. */
FieldShapedObject::~FieldShapedObject()
{
    if (shape_channel)
    {
        delete shape_channel;
        shape_channel = 0;
    }
}

/**
 * @brief Report this object's default list kind.
 * @return Always 4.
 */
s32 FieldObject::get_default_list_kind()
{
    return 4;
}

/** @brief Default handler that performs no work. */
void FieldListObject::reserved_slot_5()
{
}

/**
 * @brief Move the object.
 * @param value New position.
 */
void FieldObject::set_position(const FieldVec4A* value)
{
    position = *value;
}

/** @brief Perform the default actor handler. */
void FieldObject::apply_motion()
{
}

/**
 * @brief Copy another shaped object, with a shape channel of its own when the source has one.
 * @param other Object to copy.
 * @return One, or zero when the base copy or the channel allocation failed.
 */
s32 FieldShapedObject::copy_from(void* other)
{
    if (!FieldObject::copy_from(other))
    {
        return 0;
    }

    FieldShapeChannel* channel = static_cast<FieldShapedObject*>(other)->shape_channel;

    if (channel)
    {
        if (!allocate_shape_channel())
        {
            return 0;
        }

        shape_channel->bound_transform = transform;
        shape_channel->copy_channel(channel);
        shape_channel->bind_transform(transform);
    }

    return 1;
}

/**
 * @brief Default transform binding, which does nothing.
 * @param transform Unused.
 */
void FieldShapeChannel::bind_transform(void* transform)
{
}

/**
 * @brief Default copy handler.
 * @param other Unused source channel.
 */
void FieldShapeChannel::copy_channel(FieldShapeChannel* other)
{
}

/** @brief Re-apply the visibility settings, then build the shape channel if there is shape data but no channel yet. */
void FieldShapedObject::restore_visibility()
{
    FieldObject::restore_visibility();

    if (shape_data && !shape_channel)
    {
        bind_shape_channel();
    }
}

/** @brief Update the object, then its shape channel. */
void FieldShapedObject::update()
{
    FieldObject::update();

    if (shape_channel)
    {
        shape_channel->update_channel();
    }
}

void FieldShapeChannel::update_channel()
{
}

/**
 * @brief Load the 'CHAR' resource selected by its key.
 * @param key Resource key, or -1.
 * @return One on success, zero otherwise.
 */
s32 FieldShapedObject::load_resource(s32 key)
{
    return FieldObject::load_resource(key) != 0;
}

/**
 * @brief Set the flag of a shape record of a shaped object's channel, when the object has shape data.
 * @param object Shaped object.
 * @param id Record identifier.
 * @param enabled New flag value.
 */
void set_shape_record_flag(FieldShapedObject* object, s32 id, u32 enabled)
{
    if (object->shape_data)
    {
        object->shape_channel->set_record_every_third_frame(id, enabled != 0);
    }
}

/**
 * @brief Unload the object, then drop its shape data and channel.
 * @param value Release mode; the release ring passes zero.
 */
void FieldShapedObject::unload(s32 value)
{
    FieldObject::unload(value);
    shape_data = 0;
    delete shape_channel;
    shape_channel = 0;
}

/** @brief Create the object's shape channel, bind it to the shape data and size the object by the channel's bounds. */
void FieldShapedObject::bind_shape_channel()
{
    if (allocate_shape_channel())
    {
        FieldBoundShapeChannel* channel = static_cast<FieldBoundShapeChannel*>(shape_channel);
        channel->bind_transform(transform);
        bind_shape_resource(channel, shape_data);
        bind_shape_transforms(channel, scene);
        fit_channel_spheres(channel);
        channel->bound_transform = transform;
        height = 2.0f * channel->volume.bounds.half_size.y;
        radius = channel->volume.spheres[0].w;
    }
}

/**
 * @brief Bind the built-in descriptor to the object's transform.
 * @param transform Transform the spheres move with.
 */
void FieldBoundShapeChannel::bind_transform(void* transform)
{
    body_descriptor.transform = static_cast<LibTransformOwner*>(transform);
}

/**
 * @brief Give the object a new shape channel.
 * @return One, or zero when the allocation failed.
 */
s32 FieldShapedObject::allocate_shape_channel()
{
    shape_channel = new (43, g_atr_character_cpp_name) FieldBoundShapeChannel;

    if (!shape_channel)
    {
        debug_report_error(46, g_atr_character_cpp_name, 0xA081, 0, 0, 0, 0);
        return 0;
    }

    return 1;
}

/**
 * @brief Store the shape resource and its 128-byte aligned data, and report data that isn't version 2.
 * @param resource Shape resource.
 */
void FieldShapedObject::set_shape_resource(void* resource)
{
    shape_resource = resource;
    shape_data = (void*)(((u32)resource + 0x7F) & ~0x7F);
    const LibResourceChunkHeader* chunk = static_cast<const LibResourceChunkHeader*>(shape_data);

    if (*reinterpret_cast<const u8*>(chunk + 1) != 2)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_WRONG_SHAPE_VERSION, 0, 0);
        return;
    }
}

/** @brief Start with no shape resource or channel, a radius of 50 and a height of 180, and mark the object type. */
FieldShapedObject::FieldShapedObject()
{
    shape_resource = 0;
    shape_data = 0;
    shape_channel = 0;
    radius = 50.0f;
    height = 180.0f;
    type_flags |= FIELD_TYPE_SHAPED;
}
