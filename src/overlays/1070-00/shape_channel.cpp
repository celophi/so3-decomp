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
#include "overlays/1070-00/debug_build.h"
#include "overlays/1070-00/debug_lines.h"

extern const char D_3343C0[];

/**
 * @brief Store the sphere around a channel's three spheres.
 * @param channel Channel to update.
 * @param sphere Centre with the radius as w.
 */
static inline void field_store_sphere(FieldBoundShapeChannel* channel, const FieldVec4B& sphere)
{
    reinterpret_cast<FieldVec4B&>(channel->body_descriptor.bounding_sphere) = sphere;
}

/**
 * @brief Read a sphere's radius.
 * @param sphere Sphere with the radius as w.
 * @return The radius.
 */
static inline float field_sphere_radius(const FieldVec4B* sphere)
{
    return sphere->w;
}

/**
 * @brief Measure the vector's xyz length.
 * @param v Vector to measure.
 * @return Length of the xyz components.
 */
static inline float field_length(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

/**
 * @brief Find one of a channel's spheres.
 * @param spheres First sphere.
 * @param index Sphere index.
 * @return The sphere.
 */
static inline FieldVec4B* field_sphere_at(FieldVec4B* spheres, s32 index)
{
    return &spheres[index];
}

/**
 * @brief Put three spheres of one radius at the origin.
 * @param spheres First of the three spheres.
 * @param radius Radius for each.
 */
static inline void field_reset_spheres(FieldVec4B* spheres, float radius)
{
    for (s32 i = 0; i < 3; i++)
    {
        spheres[i] = FieldVec4B(0.0f, 0.0f, 0.0f, radius);
    }
}

/** @brief Destroy the object. */
FieldBoundShapeChannel::~FieldBoundShapeChannel()
{
}

void* func_001E4540(void* object)
{
    return (u8*)object + 0x90;
}

/** @brief Show the lines while their debug option is on, creating them first. */
void FieldBoundShapeChannel::update_channel()
{
    if (shape_lines)
    {
        shape_lines->visible = (shape_line_options() & 0x100) != 0;
    }
    else
    {
        create_shape_lines();
    }
}

/**
 * @brief Replace the lines around the channel's shapes with new ones, or create the default ones.
 * @param enabled Nonzero for new lines, zero for the default ones.
 */
void FieldBoundShapeChannel::set_shape_lines(u8 enabled)
{
    if (shape_lines)
    {
        shape_lines->release();
        shape_lines = 0;
    }

    if (enabled)
    {
        shape_lines = new (112, D_3343C0) LibShapeLines(this);

        if (shape_lines)
        {
            g_field_context_ref->context->debug_state->display->append_node(shape_lines, -1);
        }
    }
    else
    {
        create_shape_lines();
    }
}

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma inline_depth(6)
FieldGsRegisterTransform::~FieldGsRegisterTransform()
{
}
#pragma pop

/** @brief Create the lines around the channel's shapes, then add one for each of the three spheres. */
void FieldBoundShapeChannel::create_shape_lines()
{
    FieldShapeChannel::create_shape_lines();

    if (shape_lines)
    {
        if (bound_transform)
        {
            for (s32 i = 0; i < 3; i++)
            {
                FieldChannelVolume* bounds = &volume;
                shape_lines->func_003F95E0(&bounds->spheres[i], bound_transform);
            }
        }

        shape_lines->unkcc_2 = false;
    }
}

/**
 * @brief Copy a channel's volume.
 * @param channel Channel receiving the copy.
 * @param source Channel to copy.
 */
static inline void field_copy_volume(FieldBoundShapeChannel* channel, const FieldBoundShapeChannel* source)
{
    channel->volume = source->volume;
}

#pragma push
#pragma inline_depth(2)
/**
 * @brief Copy the source channel.
 * @param other Source channel.
 */
void FieldBoundShapeChannel::copy_channel(FieldShapeChannel* other)
{
    FieldBoundShapeChannel* source = static_cast<FieldBoundShapeChannel*>(other);
    field_copy_volume(this, source);
    body_data.prefix.unk00 = source->body_data.prefix.unk00;
    body_data.prefix.flags = source->body_data.prefix.flags;
    body_data.prefix.shape_count = source->body_data.prefix.shape_count;
    body_data.prefix.unk04 = source->body_data.prefix.unk04;
    body_data.prefix.entries = source->body_data.prefix.entries;
    body_data.prefix.records = source->body_data.prefix.records;
    body_data.min = source->body_data.min;
    body_data.max = source->body_data.max;
    body_descriptor.children = source->body_descriptor.children;
    body_descriptor.transform = source->body_descriptor.transform;
    body_descriptor.shape_masks[0] = source->body_descriptor.shape_masks[0];
    body_descriptor.shape_masks[1] = source->body_descriptor.shape_masks[1];
    body_descriptor.flags = source->body_descriptor.flags;
    body_descriptor.kind = source->body_descriptor.kind;
    body_descriptor.entry_index = source->body_descriptor.entry_index;
    body_descriptor.record_index = source->body_descriptor.record_index;
    reinterpret_cast<FieldVec4B&>(body_descriptor.bounding_sphere) = reinterpret_cast<const FieldVec4B&>(source->body_descriptor.bounding_sphere);

    for (s32 i = 0; i < 3; i++)
    {
        reinterpret_cast<FieldVec4B&>(body_records[i]) = reinterpret_cast<const FieldVec4B&>(source->body_records[i]);
        reinterpret_cast<FieldVec4B&>(body_records[i].centre) = reinterpret_cast<const FieldVec4B&>(source->body_records[i].centre);
    }
}
#pragma pop

void func_001E4A00(unsigned __int128* first, unsigned __int128* second, const unsigned __int128* source)
{
    unsigned __int128 value = *source;
    *second = value;
    *first = value;
}

/**
 * @brief Copy the corners, the sphere and the half size.
 * @param other Box to copy.
 * @return This box.
 */
FieldBoxBounds& FieldBoxBounds::operator=(const FieldBoxBounds& other)
{
    min = other.min;
    max = other.max;
    sphere = other.sphere;
    half_size = other.half_size;
    return *this;
}

/**
 * @brief Fit three spheres along the channel shape's box, describe them as shape records, then store the sphere
 *        around all three.
 * @param channel Channel to update.
 */
void fit_channel_spheres(FieldBoundShapeChannel* channel)
{
    FieldShapeAttributes* shape = channel->data;
    channel->volume.bounds.set_box(reinterpret_cast<const FieldVec4A*>(&shape->min),
                  reinterpret_cast<const FieldVec4A*>(&shape->max));

    float radius = channel->volume.bounds.half_size.x > channel->volume.bounds.half_size.z ? channel->volume.bounds.half_size.x
                                                                               : channel->volume.bounds.half_size.z;

    field_reset_spheres(channel->volume.spheres, radius);

    channel->volume.spheres[0].y = channel->volume.bounds.sphere.y - 0.5f * channel->volume.bounds.half_size.y;
    channel->volume.spheres[1].y = channel->volume.bounds.sphere.y;
    channel->volume.spheres[2].y = 1.6f * -radius;

    FieldVec4B centre(0.0f, 0.0f, 0.0f, 1.0f);

    for (s32 i = 0; i < 3; i++)
    {
        FieldVec4B* sphere = field_sphere_at(channel->volume.spheres, i);
        centre += *sphere;
        FieldShapeRecord* record = &channel->body_records[i];
        FieldShapeRecordInfo* info = &channel->body_records[i].info;
        record->centre = reinterpret_cast<const FieldVec4A&>(*sphere);
        FieldVec4A size;
        size.x = size.y = size.z = sphere->w;
        record->half_x = size.x;
        record->half_y = size.y;
        record->half_z = size.z;
        info->shape_type = 1;
        info->every_third_frame = 0;
        info->is_last = i == 2 ? 1 : 0;
        info->unk00_6 = 0;
        info->unk00_7_15 = 0;
        info->id = i;
    }

    centre *= 1.0f / 3.0f;
    float extent = 0.0f;

    for (s32 i = 0; i < 3; i++)
    {
        FieldVec4B* sphere = field_sphere_at(channel->volume.spheres, i);
        FieldVec4B difference;
        difference = *sphere - centre;
        float reach = field_length(difference) + field_sphere_radius(sphere);

        if (extent < reach)
        {
            extent = reach;
        }
    }

    centre.w = extent;
    field_store_sphere(channel, centre);
}

/**
 * @brief Set a box's sphere: the scaled sum of its corners, with the length of the scaled half diagonal as w.
 * @param bounds Box whose corners are set.
 * @param scale Scale for the sum and difference of the corners.
 */
static inline void field_set_bounds_sphere(FieldBoxBounds* bounds, float scale)
{
    FieldVec4A scale_vector;
    scale_vector.x = scale;
    bounds->sphere.x = scale * (bounds->min.x + bounds->max.x);
    bounds->sphere.y = scale * (bounds->min.y + bounds->max.y);
    bounds->sphere.z = scale * (bounds->min.z + bounds->max.z);
    vu0_bounds_sphere(&bounds->sphere, &bounds->min, &bounds->max, &scale_vector);
}

/**
 * @brief Set a box's corners, then derive the sphere around it and its half size.
 * @param min Minimum corner.
 * @param max Maximum corner.
 */
void FieldBoxBounds::set_box(const FieldVec4A* min, const FieldVec4A* max)
{
    reinterpret_cast<FieldVec4B&>(this->min) = *min;
    reinterpret_cast<FieldVec4B&>(this->max) = *max;
    field_set_bounds_sphere(this, 0.5f);
    half_size.x = 0.5f * (this->max.x - this->min.x);
    half_size.y = 0.5f * (this->max.y - this->min.y);
    half_size.z = 0.5f * (this->max.z - this->min.z);
    half_size.w = 1.0f;
}

/** @brief Point the built-in shape at its data: one descriptor with three sphere records. */
FieldBoundShapeChannel::FieldBoundShapeChannel()
{
    body_descriptor.shape_masks[0] = 3;
    body_descriptor.kind = 0;
    body_descriptor.entry_index = 0;
    body_descriptor.record_index = -1;
    reinterpret_cast<FieldVec4B&>(body_descriptor.bounding_sphere) = FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f);
    body_shape.data = &body_data;
    body_data.prefix.unk00 = 2;
    body_data.prefix.flags = 0x80;
    body_data.prefix.shape_count = 1;
    body_data.prefix.unk04 = 3;
    body_data.prefix.records = body_records;
    body_descriptor.children = 0;
    body_descriptor.transform = 0;
    body_descriptor.shape_masks[1] = body_descriptor.shape_masks[0];
    body_descriptor.flags = 0x20;
    body_descriptor.record_index = 0;
}

/**
 * @brief Copy an aligned 16-byte value to offset 0x20.
 * @param object Receiver containing the aligned destination value.
 * @param source Aligned value to copy.
 */
void func_001E5000(FieldCopy5000* object, const unsigned __int128* source)
{
    object->unk20 = *source;
}

/**
 * @brief Copy an aligned 16-byte value to offset 0x20.
 * @param object Receiver containing the aligned destination value.
 * @param source Aligned value to copy.
 */
void func_001E5010(FieldCopy5010* object, const unsigned __int128* source)
{
    object->unk20 = *source;
}

/**
 * @brief Store three floating-point values and set the following value to one.
 * @param object Receiver whose values are initialized.
 * @param first Value to store at offset 0x20.
 * @param second Value to store at offset 0x24.
 * @param third Value to store at offset 0x28.
 */
void func_001E5020(FieldFloatValues20* object, float first, float second, float third)
{
    object->unk20 = first;
    object->unk24 = second;
    object->unk28 = third;
    object->unk2c = 1.0f;
}
