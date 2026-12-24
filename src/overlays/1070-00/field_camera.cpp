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

extern const char D_334430[];

void func_002F4250(void* object);

void func_002F4580(void* object);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_camera", func_001E9870);

void func_001E9AE0(void* object)
{
}

s32 func_001E9AF0(void* object)
{
    return 2;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_camera", func_001E9B00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_camera", func_001E9B70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_camera", func_001E9C70);

extern LibCamera* g_scene_camera;

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma optimization_level 4
#pragma inline_depth(6)
#pragma auto_inline on
/**
 * @brief Set a camera's pixel aspect from the display size, widened for a 16:9 screen, then reset the scene camera to
 * the plain 4:3 aspect and a 90 degree field of view.
 * @param camera Camera to update, or null for the controller's own.
 */
void FieldCamera::set_pixel_aspect(LibCamera* camera)
{
    if (!camera)
    {
        camera = active_camera;
    }

    LibSystemSettings* settings =
        (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), 1);

    if (settings->widescreen)
    {
        camera->pixel_aspect = (1.7777778f * (1.3333334f * (1.0714285f * (float)g_display->display_area.height) /
                                              (float)g_display->display_area.width)) /
                               1.3333334f;
    }
    else
    {
        camera->pixel_aspect =
            (1.3333334f * (1.0714285f * (float)g_display->display_area.height)) / (float)g_display->display_area.width;
    }

    g_scene_camera->pixel_aspect =
        (1.3333334f * (1.0714285f * (float)g_display->display_area.height)) / (float)g_display->display_area.width;
    g_scene_camera->horizontal_fov = 1.5707964f;
}
#pragma pop

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_camera", func_001E9F30);

#pragma push
#pragma optimization_level 4
#pragma inline_depth(6)
/**
 * @brief Create the camera's depth-of-field effect if needed, then set its focus acceleration and capture count.
 * @param count Captures to create.
 * @param acceleration Focus acceleration.
 */
void FieldCamera::setup_depth_of_field(u32 count, float acceleration)
{
    if (!depth_of_field)
    {
        depth_of_field = new (308, D_334430) LibVramCaptureList(g_display, g_display_manager);

        if (depth_of_field)
        {
            static_cast<LibUpdateList*>(g_update_list)->append_node(depth_of_field, -1);
        }
        else
        {
            return;
        }
    }

    depth_of_field->focus_acceleration = acceleration;
    depth_of_field->set_capture_count(count);
}
#pragma pop

/**
 * @brief Transform a direction by the camera's matrix and reverse it, with negative zeros cleared and w = 1.
 * @param direction Direction to transform.
 * @return The reversed, transformed direction.
 */
FieldVec4B FieldCamera::transform_direction(FieldVec4B direction)
{
    lib_transform_vector(&motion.yaw_matrix, &direction, &direction);
    direction *= -1.0f;

    if (ee_abs(direction.x) == 0.0f)
    {
        direction.x = 0.0f;
    }

    if (ee_abs(direction.y) == 0.0f)
    {
        direction.y = 0.0f;
    }

    if (ee_abs(direction.z) == 0.0f)
    {
        direction.z = 0.0f;
    }

    direction.w = 1.0f;
    return direction;
}

/**
 * @brief Queue a switch to a scene camera, unless it is the active one, keeping its name for the switch.
 * @param object Field camera.
 * @param handle Scene camera to switch to.
 * @param flags Switch options; 4 aims the camera motion at the new camera over the duration.
 * @param duration Time the aim takes.
 * @return One when queued, zero when the camera is already active.
 */
s32 queue_camera_switch(void* object, void* handle, u32 flags, float duration)
{
    if (static_cast<FieldCamera*>(object)->active_camera == handle)
    {
        return 0;
    }

    lib_copy_handle_entry_name(
        static_cast<const LibEntryManager*>(g_field_context_ref->context->loader->current_object->scene), handle,
        static_cast<FieldCamera*>(object)->next_camera_name);
    static_cast<FieldCamera*>(object)->next_camera = static_cast<LibCamera*>(handle);
    static_cast<FieldCamera*>(object)->next_flags = flags;
    static_cast<FieldCamera*>(object)->next_duration = duration;
    return 1;
}

void* find_scene_camera_entry(FieldLoader* loader, const char* name);

/**
 * @brief Queue a switch to the current scene's camera with a name.
 * @param camera Field camera.
 * @param name Camera name, up to 16 characters.
 * @param flags Switch options.
 * @return Always one.
 */
s32 queue_named_camera_switch(FieldCamera* camera, const char* name, u32 flags)
{
    camera->next_camera = static_cast<LibCamera*>(find_scene_camera_entry(g_field_context_ref->context->loader, name));
    memcpy(camera->next_camera_name, name, 0x11);
    camera->next_flags = flags;
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_camera", func_001EA2F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_camera", func_001EA7B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_camera", __dt__11FieldCameraFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_camera", func_001EAA80);

void func_001EAD20(void* object)
{
    func_002F4250(object);
    func_002F4580(object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_camera", func_001EAD50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_camera", func_001EAE30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_camera", func_001EB2D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_camera", __dt__17FieldFollowMotionFv);
