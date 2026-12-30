#include "include_asm.h"
#include "ee.h"
#include "main/resident_data.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/camera.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_loader.h"

static const float DEFAULT_NEAR_DEPTH = 40.0f;
static const float DEFAULT_FAR_DEPTH = 1000000.0f;

// TODO: The transitions inline all six Lib base destructors, and so does the unit's ~LibTransformOwner copy.
#pragma inline_depth(6)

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

    if (!screen_bounds_locked)
    {
        set_screen_bounds(camera, screen_near, screen_far);
    }
}

/**
 * @brief Set the camera's depth range and fill the screen bounds for the display unless they are locked; a zero depth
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
        if (!owner->screen_bounds_locked)
        {
            set_screen_bounds(camera, near_depth, far_depth);
        }

        camera->near_from_projection = 0;
    }
}

extern LibCamera* g_scene_camera;

// TODO: install_default_camera has this inlined while other units call it, and a static inline wrapper moves its first copy;
// a scoped auto_inline on the definition is the only way I've found to get both.
#pragma push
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
 * display unless they are locked.
 * @param owner Camera controller.
 */
void reset_depth_range(FieldCamera* owner)
{
    LibCamera* camera = owner->active_camera;

    if (!owner->screen_bounds_locked)
    {
        set_screen_bounds(camera, DEFAULT_NEAR_DEPTH, DEFAULT_FAR_DEPTH);
    }

    owner->active_camera->near_from_projection = 1;
    owner->near_depth = DEFAULT_NEAR_DEPTH;
    owner->far_depth = DEFAULT_FAR_DEPTH;
    memset(owner->depth_camera_name, 0, 0x11);
}

/**
 * @brief Create the camera's depth-of-field effect if needed, then set its focus acceleration and capture count.
 * @param count Captures to create.
 * @param acceleration Focus acceleration.
 */
void FieldCamera::setup_depth_of_field(u32 count, float acceleration)
{
    if (!depth_of_field)
    {
        depth_of_field = new (0) LibVramCaptureList(g_display, g_display_manager);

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

void* find_scene_camera_entry(struct FieldLoader* loader, const char* name);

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

extern const char g_camera01_text_2[];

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
 * camera current with the queued motion, fit it to the display and copy it to the field's own camera and transform.
 */
void FieldCamera::switch_to_queued_camera()
{
    if (screen_bounds_locked)
    {
        return;
    }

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
                lib_find_named_entry(static_cast<const LibEntryManager*>(scene->scene), g_camera01_text_2));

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

            if (!screen_bounds_locked)
            {
                set_screen_bounds(camera, screen_near, screen_far);
            }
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
    this->camera->copy_view_and_fog(active_camera);
    this->camera->set_translation_vector(&active_camera->translation);
    this->camera->set_orientation(&active_camera->orientation);
    this->camera->set_scale_vector(&active_camera->scale);
    LibTransform* look_at = active_camera->look_at_target;
    transform->set_translation_vector(&look_at->translation);
    transform->set_orientation(&look_at->orientation);
    transform->set_scale_vector(&look_at->scale);
}

/**
 * @brief Install the camera on its first update, otherwise follow the targets; then refresh the view distance and ease
 * the depth-of-field aperture.
 */
void FieldCamera::update()
{
    if (install_pending)
    {
        camera->fog_enabled = 0;
        LibVector4 position;
        set_vector(&position, 10000000.0f, 10000000.0f, 10000000.0f, 10000000.0f);
        camera->set_translation_vector(&position);
        float roll = motion.roll;
        LibCamera* view = camera;
        view->roll_angle = roll;
        copy_vector(&position, &LibVectorEntry(0.0f, 0.0f, 10000000.0f, 1.0f));
        transform->set_translation_vector(&position);
        show_display(g_display_manager, camera);
        active_camera = camera;
        install_pending = false;
    }
    else
    {
        switch_to_queued_camera();
    }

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

// TODO: The motion destructor is out of line in follow_camera but inlined here, so it's only inline in this unit.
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

extern const char g_default_camera_text_2[];

/**
 * @brief Reset the camera owner to the default camera: restart both motions, rebind them to the camera, queue a
 *        mode-two callback and drop the depth of field.
 * @param flag Nonzero when the view direction is already set, so the next switch keeps it.
 */
void FieldCamera::reset_to_default(s32 flag)
{
    motion.motion_flags &= ~(CAMERA_TURN_EASING | CAMERA_SWITCH_TURN);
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
    install_pending = 1;
    motion.attach_transform(camera, ATTACH_PLACE_CAMERA | ATTACH_EASE_TURN | ATTACH_KEEP_SAVED_POSITION);
    focus.attach_transform(camera->look_at_target, ATTACH_KEEP_SAVED_POSITION);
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

/**
 * @brief Reinstall the own camera on the next update and reattach both motions to it.
 * @param owner Field camera.
 */
static inline void rebind_motions(FieldCamera* owner)
{
    owner->install_pending = 1;
    owner->motion.attach_transform(owner->camera, ATTACH_PLACE_CAMERA | ATTACH_EASE_TURN | ATTACH_KEEP_SAVED_POSITION);
    owner->focus.attach_transform(owner->camera->look_at_target, ATTACH_KEEP_SAVED_POSITION);
}

/** @brief Reinstall the own camera on the next update and reattach both motions to it. */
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
        owner->camera = new (0) LibCamera(g_display);
    }

    owner->camera->initialize_projection(g_display);

    if (!owner->transform)
    {
        owner->transform = new (0) LibTransform;
    }

    owner->camera->look_at_target = owner->transform;
    LibVector4 position;
    set_vector(&position, 1000000.0f, 0.0f, 0.0f, 1.0f);
    owner->camera->set_translation_vector(&position);
    owner->camera->roll_angle = owner->motion.roll;
    owner->camera->horizontal_fov = 1.5707964f;
    LibVector4 translation;
    set_vector(&translation, 0.0f, 0.0f, 0.0f, 0.0f);
    owner->transform->set_translation_vector(&translation);
    LibVector4 orientation;
    set_vector(&orientation, 0.0f, 0.0f, 0.0f, 0.0f);
    owner->transform->set_orientation(&orientation);
    LibVector4 scale;
    set_vector(&scale, 1.0f, 1.0f, 1.0f, 1.0f);
    owner->transform->set_scale_vector(&scale);
    LibCamera* camera = owner->camera;

    if (!owner->screen_bounds_locked)
    {
        set_screen_bounds(camera, DEFAULT_NEAR_DEPTH, DEFAULT_FAR_DEPTH);
    }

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
    screen_bounds_locked = false;
    near_depth = DEFAULT_NEAR_DEPTH;
    far_depth = DEFAULT_FAR_DEPTH;
    install_pending = false;
}
