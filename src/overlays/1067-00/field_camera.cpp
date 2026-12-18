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

// TODO: The transitions inline all six Lib base destructors, and so does the unit's ~LibTransformOwner copy.
#pragma inline_depth(6)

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
    LibCamera* camera = unk308;

    if (camera == 0)
    {
        return;
    }

    float near_depth;
    float far_depth;
    far_depth = unk348;
    near_depth = unk344;

    if (!unk370_3)
    {
        s32 half_width = g_display->display_area.width / 2;
        s32 half_height = g_display->display_area.height / 2;
        resident_find_entry(resident_get_entry_table(resident_get_system()), 1);
        camera->screen_min.x = GS_COORDINATE_CENTRE - half_width;
        camera->screen_min.y = GS_COORDINATE_CENTRE - half_height;
        camera->screen_min.z = near_depth;
        camera->screen_min.w = 1.0f;
        camera->screen_max.x = GS_COORDINATE_CENTRE + half_width;
        camera->screen_max.y = GS_COORDINATE_CENTRE + half_height;
        camera->screen_max.z = far_depth;
        camera->screen_max.w = 1.0f;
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
    owner->unk344 = near_depth;
    owner->unk348 = far_depth;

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
        camera = owner->unk308;
    }

    if (camera)
    {
        if (!owner->unk370_3)
        {
            s32 half_width = g_display->display_area.width / 2;
            s32 half_height = g_display->display_area.height / 2;
            resident_find_entry(resident_get_entry_table(resident_get_system()), 1);
            camera->screen_min.x = GS_COORDINATE_CENTRE - half_width;
            camera->screen_min.y = GS_COORDINATE_CENTRE - half_height;
            camera->screen_min.z = near_depth;
            camera->screen_min.w = 1.0f;
            camera->screen_max.x = GS_COORDINATE_CENTRE + half_width;
            camera->screen_max.y = GS_COORDINATE_CENTRE + half_height;
            camera->screen_max.z = far_depth;
            camera->screen_max.w = 1.0f;
        }

        camera->unk3d2 = 0;
    }
}

extern LibCamera* g_scene_camera;

// TODO: func_002263B0 has this inlined while other units call it, and a static inline wrapper moves its first copy;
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
        camera = unk308;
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

/**
 * @brief Reset the camera's depth range to 40 to 1000000 and clear the name, filling the screen bounds for the
 * display unless they are locked.
 * @param owner Camera controller.
 */
void reset_depth_range(FieldCamera* owner)
{
    LibCamera* camera = owner->unk308;

    if (!owner->unk370_3)
    {
        s32 half_width = g_display->display_area.width / 2;
        s32 half_height = g_display->display_area.height / 2;
        resident_find_entry(resident_get_entry_table(resident_get_system()), 1);
        camera->screen_min.x = GS_COORDINATE_CENTRE - half_width;
        camera->screen_min.y = GS_COORDINATE_CENTRE - half_height;
        camera->screen_min.z = 40.0f;
        camera->screen_min.w = 1.0f;
        camera->screen_max.x = GS_COORDINATE_CENTRE + half_width;
        camera->screen_max.y = GS_COORDINATE_CENTRE + half_height;
        camera->screen_max.z = 1000000.0f;
        camera->screen_max.w = 1.0f;
    }

    owner->unk308->unk3d2 = 1;
    owner->unk344 = 40.0f;
    owner->unk348 = 1000000.0f;
    memset_guess(owner->unk34c, 0, 0x11);
}

/** Partial receiver of a named operand record. */
struct FieldObject225790
{
    u8 unk00[0x308];
    void* excluded;
    u8 unk30c[8];
    void* resource;
    char name[0x11];
    u32 flags;
    float scale;
};

/**
 * @brief Create the camera's depth-of-field effect if needed, then set its focus acceleration and capture count.
 * @param count Captures to create.
 * @param acceleration Focus acceleration.
 */
void FieldCamera::setup_depth_of_field(u32 count, float acceleration)
{
    if (!depth_of_field)
    {
        depth_of_field = new (0) LibClass1745F0(g_display, g_display_manager);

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
    func_00433730(&unk30.unk1D0, &direction, &direction);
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
 * @brief Bind an entry handle and copy its name, unless the handle is the one already excluded.
 * @param object Receiver.
 * @param handle Entry handle to bind.
 * @param flags Flags retained with the handle.
 * @param scale Scalar retained with the handle.
 * @return One when bound, zero when the handle is excluded.
 */
s32 func_00225700(void* object, void* handle, u32 flags, float scale)
{
    if (static_cast<FieldObject225790*>(object)->excluded == handle)
    {
        return 0;
    }

    lib_copy_handle_entry_name(
        static_cast<const LibEntryManager*>(g_field_context_ref->context->loader->current_object->scene), handle,
        static_cast<FieldObject225790*>(object)->name);
    static_cast<FieldObject225790*>(object)->resource = handle;
    static_cast<FieldObject225790*>(object)->flags = flags;
    static_cast<FieldObject225790*>(object)->scale = scale;
    return 1;
}

void* func_00258F30(struct FieldLoader* loader, const char* name);

/**
 * @brief Copy a 17-byte operand record and select the resident receiver.
 * @param object Receiver selected by the resident state.
 * @param source Packed operand record to retain.
 * @param flags Flags retained with the record.
 * @return Always one.
 */
s32 func_00225790(void* object, const void* source, u32 flags)
{
    static_cast<FieldObject225790*>(object)->resource = func_00258F30(
        reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader), static_cast<const char*>(source));
    memcpy_guess(static_cast<FieldObject225790*>(object)->name, source, 0x11);
    static_cast<FieldObject225790*>(object)->flags = flags;
    return 1;
}

extern const char D_31A8B0[];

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
    if (unk370_3)
    {
        return;
    }

    if (!next_camera)
    {
        return;
    }

    LibTransform* target = next_camera->look_at_target;

    if (!unk370_1)
    {
        FieldObject* scene = g_field_context_ref->context->loader->current_object;

        if (scene->scene)
        {
            LibCamera* named = static_cast<LibCamera*>(
                lib_find_named_entry(static_cast<const LibEntryManager*>(scene->scene), D_31A8B0));

            if (named && named->look_at_target)
            {
                unk370_1 = 1;
                reinterpret_cast<FieldVec4B&>(unk20) =
                    vector_difference(*reinterpret_cast<const FieldVec4B*>(&named->look_at_target->translation),
                                      *reinterpret_cast<const FieldVec4B*>(&named->translation));

                if (unk20.x < 0.001f && unk20.x > -0.001f)
                {
                    unk20.x = 0.0f;
                }

                if (unk20.z < 0.001f && unk20.z > -0.001f)
                {
                    unk20.z = 0.0f;
                }

                unk20.y = 0.0f;
                unk20.w = 1.0f;
                func_004CF640(&unk20.x);
                unk20.w = 1.0f;
            }
        }
    }

    unk308 = next_camera;
    next_camera = 0;
    memcpy_guess(camera_name, next_camera_name, 0x11);
    memset_guess(next_camera_name, 0, 0x11);
    unk250.follow_transform(target, 0);

    if (next_flags & 4)
    {
        unk30.aim_controller(unk308, next_duration);
    }
    else
    {
        unk30.follow_transform(unk308, next_flags);
    }

    if (target)
    {
        set_pixel_aspect(unk308);
        LibCamera* camera = unk308;

        if (camera)
        {
            float near_depth;
            float far_depth;
            far_depth = unk348;
            near_depth = unk344;

            if (!unk370_3)
            {
                s32 half_width = g_display->display_area.width / 2;
                s32 half_height = g_display->display_area.height / 2;
                resident_find_entry(resident_get_entry_table(resident_get_system()), 1);
                camera->screen_min.x = GS_COORDINATE_CENTRE - half_width;
                camera->screen_min.y = GS_COORDINATE_CENTRE - half_height;
                camera->screen_min.z = near_depth;
                camera->screen_min.w = 1.0f;
                camera->screen_max.x = GS_COORDINATE_CENTRE + half_width;
                camera->screen_max.y = GS_COORDINATE_CENTRE + half_height;
                camera->screen_max.z = far_depth;
                camera->screen_max.w = 1.0f;
            }
        }

        float fov = unk334;
        LibCamera* view = unk308;

        if (fov < 1.0f)
        {
            fov = 1.0f;
        }

        if (fov > 44.0f)
        {
            fov = 44.0f;
        }

        view->unk24c = fov;
    }

    set_depth_range(this, unk34c[0] ? unk34c : 0, unk344, unk348);
    unk308->set_depth_range(10, 0xFFFFF0);
    static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager)->set_scene_fog(unk308->fog_enabled);
    show_display(g_display_manager, unk308);
    this->camera->copy_view_and_fog(unk308);
    this->camera->set_translation_vector(&unk308->translation);
    this->camera->set_orientation(&unk308->orientation);
    this->camera->set_scale_vector(&unk308->scale);
    LibTransform* look_at = unk308->look_at_target;
    transform->set_translation_vector(&look_at->translation);
    transform->set_orientation(&look_at->orientation);
    transform->set_scale_vector(&look_at->scale);
}

/**
 * @brief Install the camera on its first update, otherwise follow the targets; then refresh the view distance and ease
 * the field of view.
 */
void FieldCamera::update()
{
    if (unk370_4)
    {
        camera->fog_enabled = 0;
        LibVector4 position;
        set_vector(&position, 10000000.0f, 10000000.0f, 10000000.0f, 10000000.0f);
        camera->set_translation_vector(&position);
        float roll = unk30.unk94;
        LibCamera* view = camera;
        view->roll_angle = roll;
        copy_vector(&position, &LibClass173490Entry(0.0f, 0.0f, 10000000.0f, 1.0f));
        transform->set_translation_vector(&position);
        show_display(g_display_manager, camera);
        unk308 = camera;
        unk370_4 = false;
    }
    else
    {
        switch_to_queued_camera();
    }

    unk250.update_motion();
    unk30.update_motion();
    const FieldVec4A* focus = &unk250.unk10;
    FieldDelta offset = field_delta(unk30.unk10, *focus);
    unk304 = field_length(offset);

    if (!(unk340 <= 0.0f))
    {
        float ticks = g_frame_ticks;
        unk340 -= ticks;
        unk334 += unk33c;

        if (unk340 <= 0.0f)
        {
            unk340 = 0.0f;
            unk334 = unk338;
        }

        LibCamera* view = unk308;

        if (view)
        {
            float angle = unk334;

            if (angle < 1.0f)
            {
                angle = 1.0f;
            }

            if (!(angle <= 44.0f))
            {
                angle = 44.0f;
            }

            view->unk24c = angle;
        }
    }

    if (unk370_2)
    {
        unk370_2 = false;

        LibCamera* view = unk308;

        if (view)
        {
            view->transform_dirty = 1;
            view->matrix_ready = 0;
            view->unk51 = 0;
            static_cast<FieldListLinks*>(g_field_context_ref->context->object_manager)->field_submit_character_entries();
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

    reinterpret_cast<FieldMotionF0*>(&unk30)->delete_eased_value();
}

extern const char D_31A8C0[];

/**
 * @brief Select one of a motion's entries.
 * @param motion Motion to update.
 * @param key Entry to select.
 * @param option Selection option.
 */
/**
 * @brief Reset the camera owner to the default camera: restart both motions, rebind them to the camera, queue a
 *        mode-two callback and drop the depth of field.
 * @param flag Value for bit 1 at offset 0x370.
 */
void FieldCamera::reset_to_default(s32 flag)
{
    unk30.unk70 &= ~0x81;
    unk30.unk184 = 10.0f;
    unk30.unk210_2 = 1;
    u8 previous = unk30.unk210_0_1;
    unk30.unk210_0_1 = false;

    if (previous)
    {
        reinterpret_cast<FieldMotionAngle*>(&unk30)->set_angle_target(0.0f, 30.0f);
    }

    unk250.select_target(0, 0);
    unk30.unk08->clear();
    unk250.unk08->clear();
    memcpy_guess(camera_name, D_31A8C0, 0x10);
    camera_name[0x10] = 0;
    unk370_4 = 1;
    unk30.follow_transform(camera, 0xB);
    unk250.follow_transform(camera->look_at_target, 8);
    mode = 0;
    unk334 = 22.4f;
    FieldClass150630* command = new FieldClass150630;

    if (command)
    {
        command->unk18 = 0;
        command->unk19 = 1;
        command->unk1a = 0;
        command->unk1c = 2;
        g_update_list->append_node(command, -1);
    }

    unk370_0 = 1;
    unk370_1 = flag;

    if (depth_of_field != 0)
    {
        lib_object_detach_owner(depth_of_field);
        depth_of_field->destroy();
        depth_of_field = 0;
    }
}

/**
 * @brief Set bit 4 at offset 0x370 and reattach both motion states to the camera.
 * @param owner Field context owner.
 */
static inline void rebind_motions(FieldCamera* owner)
{
    owner->unk370_4 = 1;
    owner->unk30.follow_transform(owner->camera, 0xB);
    owner->unk250.follow_transform(owner->camera->look_at_target, 8);
}

/**
 * @brief Set bit 4 at offset 0x370 and reattach both motion states to the camera.
 */
void FieldCamera::reattach_motion_states()
{
    rebind_motions(this);
}

/**
 * @brief Create the field camera and its look-at transform if they are missing, reset them to the default view and
 *        show the camera.
 * @param owner Camera controller.
 */
void func_002263B0(FieldCamera* owner)
{
    owner->unk30.unk00 = 0;
    reinterpret_cast<FieldMotionF0*>(&owner->unk30)->create_eased_value();
    owner->unk30.unkB0 = 1.0f;
    owner->unk250.unk00 = 0;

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
    owner->camera->roll_angle = owner->unk30.unk94;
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

    if (!owner->unk370_3)
    {
        s32 half_width = g_display->display_area.width / 2;
        s32 half_height = g_display->display_area.height / 2;
        resident_find_entry(resident_get_entry_table(resident_get_system()), 1);
        camera->screen_min.x = GS_COORDINATE_CENTRE - half_width;
        camera->screen_min.y = GS_COORDINATE_CENTRE - half_height;
        camera->screen_min.z = 40.0f;
        camera->screen_min.w = 1.0f;
        camera->screen_max.x = GS_COORDINATE_CENTRE + half_width;
        camera->screen_max.y = GS_COORDINATE_CENTRE + half_height;
        camera->screen_max.z = 1000000.0f;
        camera->screen_max.w = 1.0f;
    }

    owner->camera->set_depth_range(10, 0xFFE3D0);
    owner->camera->unk3d2 = 1;
    owner->camera->set_centre(2048.0f, 2048.0f);
    owner->camera->width_scale = 1.0f;
    owner->camera->unk270 = 0.25f;
    owner->set_pixel_aspect(owner->camera);
    g_display_manager->append_node(owner->camera, -1);
    rebind_motions(owner);
}

/** @brief Name the default camera and set the default view distances and flags. */
FieldCamera::FieldCamera()
{
    memset_guess(camera_name, 0, sizeof(camera_name));
    memcpy_guess(camera_name, D_31A8C0, 0x10);
    memset_guess(unk34c, 0, sizeof(unk34c));
    next_camera = 0;
    unk308 = 0;
    camera = 0;
    transform = 0;
    depth_of_field = 0;
    mode = 0;
    unk334 = 22.4f;
    unk340 = 0;
    unk370_0 = 1;
    unk370_1 = false;
    unk370_2 = false;
    unk370_3 = false;
    unk344 = 40.0f;
    unk348 = 1000000.0f;
    unk370_4 = false;
}
