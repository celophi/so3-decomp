#include "include_asm.h"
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
#include "overlays/1067-00/light_actor.h"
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
#include "overlays/1070-00/debug_build.h"
#include "overlays/1070-00/debug_lines.h"
#include "overlays/lib/counted_list.h"

extern const char g_camera_process_cpp_name[];
extern const char g_camera01_text[];
extern const char g_default_camera_text_2[];

extern LibCamera* g_scene_camera;

static const float DEFAULT_NEAR_DEPTH = 40.0f;
static const float DEFAULT_FAR_DEPTH = 1000000.0f;

/**
 * @brief Append a line between two points, unless either one is off the screen.
 * @param packet Packet to append to.
 * @param from First point.
 * @param to Second point.
 */
void FieldDebugLines::draw_line(ResidentPacket* packet, const FieldVec4B* from, const FieldVec4B* to)
{
    LibVector4 start;
    LibVector4 end;
    vu0_start_microprogram_vf5(from);
    u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 3));

    if (!cursor)
    {
        on_packet_full();
        return;
    }

    vu0_wait_microprogram();
    vu0_read_vf6(&start);
    vu0_start_microprogram_vf5(to);

    if (start.x < 1728.0f || start.x > 2368.0f || start.y < 1728.0f || start.y > 2368.0f || start.z < 0.0f)
    {
        return;
    }

    vu0_wait_microprogram();
    vu0_read_vf6(&end);

    if (end.x < 1728.0f || end.x > 2368.0f || end.y < 1728.0f || end.y > 2368.0f || end.z < 0.0f)
    {
        return;
    }

    *cursor++ = GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
    *cursor++ = 0xF551;
    *reinterpret_cast<u32*>(cursor) = color;
    cursor++;
    *cursor++ = (s64)(s32)(16.0f * start.x) | ((s64)(s32)(16.0f * start.y) << 16) | ((s64)(s32)start.z << 32);
    *cursor++ = (s64)(s32)(16.0f * end.x) | ((s64)(s32)(16.0f * end.y) << 16) | ((s64)(s32)end.z << 32);
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
}

/** @brief Called when a packet has no room for a line; does nothing. */
void FieldDebugLines::on_packet_full()
{
}

/**
 * @brief Fit a camera's screen bounds to the display area, centred on the GS coordinate centre, with a depth range.
 * @param camera Camera to update.
 * @param near_depth Near depth.
 * @param far_depth Far depth.
 */
static inline void set_screen_bounds(LibCamera* camera, float near_depth, float far_depth)
{
    s32 half_width = g_display->display_area.width / 2;
    s32 half_height = g_display->display_area.height / 2;
    resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS);
    camera->screen_min.x = GS_COORDINATE_CENTRE - half_width;
    camera->screen_min.y = GS_COORDINATE_CENTRE - half_height;
    camera->screen_min.z = near_depth;
    camera->screen_min.w = 1.0f;
    camera->screen_max.x = GS_COORDINATE_CENTRE + half_width;
    camera->screen_max.y = GS_COORDINATE_CENTRE + half_height;
    camera->screen_max.z = far_depth;
    camera->screen_max.w = 1.0f;
}

/**
 * @brief Report this object's default list kind.
 * @return Always 2.
 */
s32 FieldCamera::get_default_list_kind()
{
    return 2;
}

/** @brief Release the depth of field, then detach this object and queue it for release. */
void FieldCamera::release()
{
    if (depth_of_field != 0)
    {
        lib_object_detach_owner(depth_of_field);
        depth_of_field->destroy();
        depth_of_field = 0;
    }

    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Fit the camera's screen bounds to the display, using this object's near and far depths. */
void FieldCamera::fit_screen_bounds()
{
    LibCamera* camera = active_camera;

    if (camera == 0)
    {
        return;
    }

    float screen_near;
    float screen_far;
    screen_far = far_depth;
    screen_near = near_depth;

    set_screen_bounds(camera, screen_near, screen_far);
}

/**
 * @brief Set the camera's depth range and fill the screen bounds for the display; a zero depth
 * resets the range instead.
 * @param owner Camera controller.
 * @param name Name of the scene camera to set, or null for the controller's own camera.
 * @param near_depth Near depth.
 * @param far_depth Far depth.
 */
void set_depth_range(FieldCamera* owner, const char* name, float near_depth, float far_depth)
{
    if (near_depth == 0.0f || far_depth == 0.0f)
    {
        reset_depth_range(owner);
        return;
    }

    LibCamera* camera;
    owner->near_depth = near_depth;
    owner->far_depth = far_depth;

    if (name)
    {
        FieldObject* scene = g_field_context_ref->context->loader->current_object;

        if (scene && scene->scene)
        {
            camera =
                static_cast<LibCamera*>(lib_find_named_entry(static_cast<const LibEntryManager*>(scene->scene), name));
        }
    }
    else
    {
        camera = owner->active_camera;
    }

    if (camera)
    {
        set_screen_bounds(camera, near_depth, far_depth);

        camera->near_from_projection = 0;
    }
}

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
        (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS);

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

/**
 * @brief Reset the camera's depth range to 40 to 1000000 and clear the name, filling the screen bounds for the
 * display.
 * @param owner Camera controller.
 */
void reset_depth_range(FieldCamera* owner)
{
    LibCamera* camera = owner->active_camera;

    set_screen_bounds(camera, DEFAULT_NEAR_DEPTH, DEFAULT_FAR_DEPTH);

    owner->active_camera->near_from_projection = 1;
    owner->near_depth = DEFAULT_NEAR_DEPTH;
    owner->far_depth = DEFAULT_FAR_DEPTH;
    memset(owner->depth_camera_name, 0, 0x11);
}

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
        depth_of_field = new (308, g_camera_process_cpp_name) LibVramCaptureList(g_display, g_display_manager);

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
 * @param flags FieldAttachFlags; only ATTACH_EASE_ALL uses the duration.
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
 * @param flags FieldAttachFlags.
 * @return Always one.
 */
s32 queue_named_camera_switch(FieldCamera* camera, const char* name, u32 flags)
{
    camera->next_camera = static_cast<LibCamera*>(find_scene_camera_entry(g_field_context_ref->context->loader, name));
    memcpy(camera->next_camera_name, name, 0x11);
    camera->next_flags = flags;
    return 1;
}

/**
 * @brief Make an object the display manager's current display.
 * @param manager Display manager.
 * @param display Object to show.
 */
static inline void show_display(LibDisplayManager* manager, LibListObject* display)
{
    manager->current_display = display;
}

/**
 * @brief Subtract the first three components of one vector from another.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return The difference, with left's fourth component.
 */
static inline FieldVec4B vector_difference(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B result(left);
    const FieldVec4B* origin = &right;
    result.x -= origin->x;
    result.y -= origin->y;
    result.z -= origin->z;
    return result;
}

/**
 * @brief Switch to the camera queued by name: aim along the named camera's view on the first switch, make the new
 * camera current with the queued motion and fit it to the display.
 */
void FieldCamera::switch_to_queued_camera()
{
    if (!next_camera)
    {
        return;
    }

    LibTransform* target = next_camera->look_at_target;

    if (!view_direction_set)
    {
        FieldObject* scene = g_field_context_ref->context->loader->current_object;

        if (scene->scene)
        {
            LibCamera* named = static_cast<LibCamera*>(
                lib_find_named_entry(static_cast<const LibEntryManager*>(scene->scene), g_camera01_text));

            if (named && named->look_at_target)
            {
                view_direction_set = 1;
                reinterpret_cast<FieldVec4B&>(view_direction) =
                    vector_difference(*reinterpret_cast<const FieldVec4B*>(&named->look_at_target->translation),
                                      *reinterpret_cast<const FieldVec4B*>(&named->translation));

                if (view_direction.x < 0.001f && view_direction.x > -0.001f)
                {
                    view_direction.x = 0.0f;
                }

                if (view_direction.z < 0.001f && view_direction.z > -0.001f)
                {
                    view_direction.z = 0.0f;
                }

                view_direction.y = 0.0f;
                view_direction.w = 1.0f;
                lib_normalize4(&view_direction.x);
                view_direction.w = 1.0f;
            }
        }
    }

    active_camera = next_camera;
    next_camera = 0;
    memcpy(camera_name, next_camera_name, 0x11);
    memset(next_camera_name, 0, 0x11);
    focus.attach_transform(target, 0);

    if (next_flags & ATTACH_EASE_ALL)
    {
        motion.ease_to_camera(active_camera, next_duration);
    }
    else
    {
        motion.attach_transform(active_camera, next_flags);
    }

    if (target)
    {
        set_pixel_aspect(active_camera);
        LibCamera* camera = active_camera;

        if (camera)
        {
            float screen_near;
            float screen_far;
            screen_far = far_depth;
            screen_near = near_depth;

            set_screen_bounds(camera, screen_near, screen_far);
        }

        float aperture = this->aperture;
        LibCamera* view = active_camera;

        if (aperture < 1.0f)
        {
            aperture = 1.0f;
        }

        if (aperture > 44.0f)
        {
            aperture = 44.0f;
        }

        view->aperture = aperture;
    }

    set_depth_range(this, depth_camera_name[0] ? depth_camera_name : 0, near_depth, far_depth);
    active_camera->set_depth_range(10, 0xFFFFF0);
    g_field_context_ref->context->object_manager->set_scene_fog(active_camera->fog_enabled);
    show_display(g_display_manager, active_camera);
}

/**
 * @brief Follow the targets; then refresh the view distance and ease
 * the depth-of-field aperture.
 */
void FieldCamera::update()
{
    switch_to_queued_camera();
    focus.update_motion();
    motion.update_motion();
    const FieldVec4A* focus_position = &focus.current_position;
    FieldDelta offset = field_delta(motion.current_position, *focus_position);
    focus_distance = field_length(offset);

    if (!(aperture_ticks <= 0.0f))
    {
        float ticks = g_frame_ticks;
        aperture_ticks -= ticks;
        aperture += aperture_step;

        if (aperture_ticks <= 0.0f)
        {
            aperture_ticks = 0.0f;
            aperture = aperture_goal;
        }

        LibCamera* view = active_camera;

        if (view)
        {
            float aperture = this->aperture;

            if (aperture < 1.0f)
            {
                aperture = 1.0f;
            }

            if (!(aperture <= 44.0f))
            {
                aperture = 44.0f;
            }

            view->aperture = aperture;
        }
    }

    if (view_dirty)
    {
        view_dirty = false;

        LibCamera* view = active_camera;

        if (view)
        {
            view->transform_dirty = 1;
            view->matrix_ready = 0;
            view->matrix_changed = 0;
            g_field_context_ref->context->object_manager->list_head()->submit_character_entries();
        }
    }
}

/** @brief Destroy the motion. */
inline FieldFollowMotion::~FieldFollowMotion()
{
}

/** @brief Destroy the camera and transform, stop the motion, then destroy the members and the list node. */
FieldCamera::~FieldCamera()
{
    if (camera != 0)
    {
        camera->destroy();
        camera = 0;
    }

    if (transform != 0)
    {
        transform->destroy();
        transform = 0;
    }

    motion.delete_zoom_curve();
}

/**
 * @brief Move the own camera and its look-at transform far away, show the camera and attach both motions to it.
 * @param owner Field camera.
 */
static inline void rebind_motions(FieldCamera* owner)
{
    owner->camera->fog_enabled = 0;
    LibVector4 position;
    set_vector(&position, 10000000.0f, 10000000.0f, 10000000.0f, 10000000.0f);
    owner->camera->set_translation_vector(&position);
    float roll = owner->motion.roll;
    LibCamera* view = owner->camera;
    view->roll_angle = roll;
    copy_vector(&position, &LibVectorEntry(0.0f, 0.0f, 10000000.0f, 1.0f));
    owner->transform->set_translation_vector(&position);
    show_display(g_display_manager, owner->camera);
    owner->active_camera = owner->camera;
    owner->motion.attach_transform(owner->active_camera, ATTACH_PLACE_CAMERA | ATTACH_EASE_TURN);
    owner->focus.attach_transform(owner->active_camera->look_at_target, 0);
}

/**
 * @brief Reset the camera owner to the default camera: restart both motions, rebind them to the camera, queue a
 *        mode-two callback and drop the depth of field.
 * @param flag Nonzero when the view direction is already set, so the next switch keeps it.
 */
void FieldCamera::reset_to_default(s32 flag)
{
    motion.turn_duration = CAMERA_TURN_TIME;
    motion.script_flag = 1;
    u8 previous = motion.lean_mode;
    motion.lean_mode = CAMERA_LEAN_NONE;

    if (previous)
    {
        motion.set_roll_target(0.0f, CAMERA_LEAN_TIME);
    }

    focus.select_target(0, 0);
    motion.track->clear();
    focus.track->clear();
    memcpy(camera_name, g_default_camera_text_2, 0x10);
    camera_name[0x10] = 0;
    rebind_motions(this);
    mode = CAMERA_MODE_ORBIT;
    aperture = 22.4f;
    FieldDisplayEffectRequest* command = new FieldDisplayEffectRequest;

    if (command)
    {
        command->enabled = 0;
        command->unk19 = 1;
        command->unk1a = 0;
        command->level = 2;
        g_update_list->append_node(command, -1);
    }

    track_focus_distance = 1;
    view_direction_set = flag;

    if (depth_of_field != 0)
    {
        lib_object_detach_owner(depth_of_field);
        depth_of_field->destroy();
        depth_of_field = 0;
    }
}

/** @brief Clear the path and release its timing. */
void FieldCameraMotionTrack::clear()
{
    FieldMotionTrack::clear();
    release_timing();
}

/** @brief Show the own camera again and reattach both motions to it. */
void FieldCamera::reattach_motion_states()
{
    rebind_motions(this);
}

/**
 * @brief Create the field camera and its look-at transform if they are missing, reset them to the default view and
 *        show the camera.
 * @param owner Camera controller.
 */
void install_default_camera(FieldCamera* owner)
{
    owner->motion.attached_transform = 0;
    owner->motion.create_zoom_curve();
    owner->motion.zoom = 1.0f;
    owner->focus.attached_transform = 0;

    if (!owner->camera)
    {
        owner->camera = new (52, g_camera_process_cpp_name) LibCamera(g_display);

        if (!owner->camera)
        {
            debug_report_error(55, g_camera_process_cpp_name, 0xA035, 0, 0, 0, 0);
            return;
        }
    }
    else
    {
        owner->camera->initialize_projection(g_display);
    }

    if (!owner->transform)
    {
        owner->transform = new (63, g_camera_process_cpp_name) LibTransform;

        if (!owner->transform)
        {
            debug_report_error(66, g_camera_process_cpp_name, 0xA036, 0, 0, 0, 0);
            return;
        }
    }

    owner->camera->look_at_target = owner->transform;
    LibVector4 position;
    set_vector(&position, 1000000.0f, 0.0f, 0.0f, 1.0f);
    owner->camera->set_translation_vector(&position);
    owner->camera->roll_angle = owner->motion.roll;
    LibVector4 translation;
    set_vector(&translation, 0.0f, 0.0f, 0.0f, 0.0f);
    owner->transform->set_translation_vector(&translation);
    LibCamera* camera = owner->camera;

    set_screen_bounds(camera, DEFAULT_NEAR_DEPTH, DEFAULT_FAR_DEPTH);

    owner->camera->set_depth_range(10, 0xFFE3D0);
    owner->camera->near_from_projection = 1;
    owner->camera->set_centre(2048.0f, 2048.0f);
    owner->camera->width_scale = 1.0f;
    owner->camera->centre_depth_scale = 0.25f;
    owner->set_pixel_aspect(owner->camera);
    g_display_manager->append_node(owner->camera, -1);
    rebind_motions(owner);
}

/** @brief Name the default camera and set the default view distances and flags. */
FieldCamera::FieldCamera()
{
    memset(camera_name, 0, sizeof(camera_name));
    memcpy(camera_name, g_default_camera_text_2, 0x10);
    memset(depth_camera_name, 0, sizeof(depth_camera_name));
    next_camera = 0;
    active_camera = 0;
    camera = 0;
    transform = 0;
    depth_of_field = 0;
    mode = CAMERA_MODE_ORBIT;
    aperture = 22.4f;
    aperture_ticks = 0;
    track_focus_distance = 1;
    view_direction_set = false;
    view_dirty = false;
    near_depth = DEFAULT_NEAR_DEPTH;
    far_depth = DEFAULT_FAR_DEPTH;
}
