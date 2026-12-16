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
s32 FieldClass152410::get_default_list_kind()
{
    return 2;
}

void FieldClass152410::func_001DD7B0()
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
extern "C" void func_00225040(FieldClass152410* owner)
{
    LibCamera* camera = owner->unk308;

    if (camera == 0)
    {
        return;
    }

    float near_depth;
    float far_depth;
    far_depth = owner->unk348;
    near_depth = owner->unk344;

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
}

/**
 * @brief Set the camera's depth range and fill the screen bounds for the display unless they are locked; a zero depth
 * resets the range instead.
 * @param owner Camera controller.
 * @param name Name of the scene camera to set, or null for the controller's own camera.
 * @param near_depth Near depth.
 * @param far_depth Far depth.
 */
void func_00225150(FieldClass152410* owner, const char* name, float near_depth, float far_depth)
{
    if (near_depth == 0.0f || far_depth == 0.0f)
    {
        func_00225420(owner);
        return;
    }

    LibCamera* camera;
    owner->unk344 = near_depth;
    owner->unk348 = far_depth;

    if (name)
    {
        FieldClass150F90* scene = g_field_context_ref->context->unk08->current_object;

        if (scene && scene->unk7c)
        {
            camera =
                static_cast<LibCamera*>(lib_find_named_entry(static_cast<const LibEntryManager*>(scene->unk7c), name));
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
 * @param owner Camera controller.
 * @param camera Camera to update, or null for the controller's own.
 */
extern "C" void func_002252D0(FieldClass152410* owner, LibCamera* camera)
{
    if (!camera)
    {
        camera = owner->unk308;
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
extern "C" void func_00225420(FieldClass152410* owner)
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
 * @param camera Camera owning the effect.
 * @param count Captures to create.
 * @param acceleration Focus acceleration.
 */
void func_00225550(FieldClass152410* camera, u32 count, float acceleration)
{
    if (!camera->depth_of_field)
    {
        camera->depth_of_field = new (0) LibClass1745F0(g_display, g_display_manager);

        if (camera->depth_of_field)
        {
            static_cast<LibUpdateList*>(g_update_list)->append_node(camera->depth_of_field, -1);
        }
        else
        {
            return;
        }
    }

    camera->depth_of_field->focus_acceleration = acceleration;
    camera->depth_of_field->set_capture_count(count);
}

/**
 * @brief Transform a direction by the camera's matrix and reverse it, with negative zeros cleared and w = 1.
 * @param camera Camera whose matrix to use.
 * @param direction Direction to transform.
 * @return The reversed, transformed direction.
 */
extern "C" FieldVec4B func_00225610(FieldClass152410* camera, FieldVec4B direction)
{
    func_00433730(&camera->unk30.unk1D0, &direction, &direction);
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
extern "C" s32 func_00225700(void* object, void* handle, u32 flags, float scale)
{
    if (static_cast<FieldObject225790*>(object)->excluded == handle)
    {
        return 0;
    }

    lib_copy_handle_entry_name(
        static_cast<const LibEntryManager*>(g_field_context_ref->context->unk08->current_object->unk7c), handle,
        static_cast<FieldObject225790*>(object)->name);
    static_cast<FieldObject225790*>(object)->resource = handle;
    static_cast<FieldObject225790*>(object)->flags = flags;
    static_cast<FieldObject225790*>(object)->scale = scale;
    return 1;
}

extern "C" void* func_00258F30(struct FieldClass153CD0* loader, const char* name);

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
        reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08), static_cast<const char*>(source));
    memcpy_guess(static_cast<FieldObject225790*>(object)->name, source, 0x11);
    static_cast<FieldObject225790*>(object)->flags = flags;
    return 1;
}

extern "C" const char D_31A8B0[];

/**
 * @brief Aim a camera controller over a duration.
 * @param object Camera controller.
 * @param source Source passed to the controller's aim handler.
 * @param duration Time the changes take.
 */
extern "C" void func_0020A090(FieldClass1514D0* object, void* source, float duration);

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
 * @param owner Camera owner.
 */
extern "C" void func_00225800(FieldClass152410* owner)
{
    if (owner->unk370_3)
    {
        return;
    }

    if (!owner->next_camera)
    {
        return;
    }

    LibTransform* target = owner->next_camera->look_at_target;

    if (!owner->unk370_1)
    {
        FieldClass150F90* scene = g_field_context_ref->context->unk08->current_object;

        if (scene->unk7c)
        {
            LibCamera* named = static_cast<LibCamera*>(
                lib_find_named_entry(static_cast<const LibEntryManager*>(scene->unk7c), D_31A8B0));

            if (named && named->look_at_target)
            {
                owner->unk370_1 = 1;
                reinterpret_cast<FieldVec4B&>(owner->unk20) =
                    vector_difference(*reinterpret_cast<const FieldVec4B*>(&named->look_at_target->translation),
                                      *reinterpret_cast<const FieldVec4B*>(&named->translation));

                if (owner->unk20.x < 0.001f && owner->unk20.x > -0.001f)
                {
                    owner->unk20.x = 0.0f;
                }

                if (owner->unk20.z < 0.001f && owner->unk20.z > -0.001f)
                {
                    owner->unk20.z = 0.0f;
                }

                owner->unk20.y = 0.0f;
                owner->unk20.w = 1.0f;
                func_004CF640(&owner->unk20.x);
                owner->unk20.w = 1.0f;
            }
        }
    }

    owner->unk308 = owner->next_camera;
    owner->next_camera = 0;
    memcpy_guess(owner->camera_name, owner->next_camera_name, 0x11);
    memset_guess(owner->next_camera_name, 0, 0x11);
    owner->unk250.func_00209160(target, 0);

    if (owner->next_flags & 4)
    {
        func_0020A090(&owner->unk30, owner->unk308, owner->next_duration);
    }
    else
    {
        owner->unk30.func_00209160(owner->unk308, owner->next_flags);
    }

    if (target)
    {
        func_002252D0(owner, owner->unk308);
        LibCamera* camera = owner->unk308;

        if (camera)
        {
            float near_depth;
            float far_depth;
            far_depth = owner->unk348;
            near_depth = owner->unk344;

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
        }

        float fov = owner->unk334;
        LibCamera* view = owner->unk308;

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

    func_00225150(owner, owner->unk34c[0] ? owner->unk34c : 0, owner->unk344, owner->unk348);
    owner->unk308->set_depth_range(10, 0xFFFFF0);
    func_001DE400(static_cast<FieldFlaggedListObject*>(g_field_context_ref->context->unk04),
                  owner->unk308->fog_enabled);
    show_display(g_display_manager, owner->unk308);
    owner->camera->copy_view_and_fog(owner->unk308);
    owner->camera->set_translation_vector(&owner->unk308->translation);
    owner->camera->set_orientation(&owner->unk308->orientation);
    owner->camera->set_scale_vector(&owner->unk308->scale);
    LibTransform* look_at = owner->unk308->look_at_target;
    owner->transform->set_translation_vector(&look_at->translation);
    owner->transform->set_orientation(&look_at->orientation);
    owner->transform->set_scale_vector(&look_at->scale);
}

/**
 * @brief Install the camera on its first update, otherwise follow the targets; then refresh the view distance and ease
 * the field of view.
 */
void FieldClass152410::update()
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
        func_00225800(this);
    }

    unk250.func_00208E60();
    unk30.func_00208E60();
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
            func_001DD5E0(static_cast<FieldClass150060*>(g_field_context_ref->context->unk04));
        }
    }
}

// TODO: The motion destructor is out of line in follow_camera but inlined here, so it's only inline in this unit.
/** @brief Destroy the motion. */
inline FieldClass150D00::~FieldClass150D00()
{
}

/** @brief Destroy the camera and transform, stop the motion, then destroy the members and the list node. */
FieldClass152410::~FieldClass152410()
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

    func_00209640(reinterpret_cast<FieldMotionF0*>(&unk30));
}

extern "C" const char D_31A8C0[];

/**
 * @brief Select one of a motion's entries.
 * @param motion Motion to update.
 * @param key Entry to select.
 * @param option Selection option.
 */
extern "C" void func_001FF5A0(FieldClass150D00* motion, s32 key, u32 option);

/**
 * @brief Reset the camera owner to the default camera: restart both motions, rebind them to the camera, queue a
 *        mode-two callback and drop the depth of field.
 * @param owner Field context owner.
 * @param flag Value for bit 1 at offset 0x370.
 */
extern "C" void func_00226110(FieldClass152410* owner, s32 flag)
{
    owner->unk30.unk70 &= ~0x81;
    owner->unk30.unk184 = 10.0f;
    owner->unk30.unk210_2 = 1;
    u8 previous = owner->unk30.unk210_0_1;
    owner->unk30.unk210_0_1 = false;

    if (previous)
    {
        func_00209CF0(reinterpret_cast<FieldMotionAngle*>(&owner->unk30), 0.0f, 30.0f);
    }

    func_001FF5A0(&owner->unk250, 0, 0);
    owner->unk30.unk08->func_002DDA70();
    owner->unk250.unk08->func_002DDA70();
    memcpy_guess(owner->camera_name, D_31A8C0, 0x10);
    owner->camera_name[0x10] = 0;
    owner->unk370_4 = 1;
    owner->unk30.func_00209160(owner->camera, 0xB);
    owner->unk250.func_00209160(owner->camera->look_at_target, 8);
    owner->unk36e = 0;
    owner->unk334 = 22.4f;
    FieldClass150630* command = new FieldClass150630;

    if (command)
    {
        command->unk18 = 0;
        command->unk19 = 1;
        command->unk1a = 0;
        command->unk1c = 2;
        g_update_list->append_node(command, -1);
    }

    owner->unk370_0 = 1;
    owner->unk370_1 = flag;

    if (owner->depth_of_field != 0)
    {
        lib_object_detach_owner(owner->depth_of_field);
        owner->depth_of_field->destroy();
        owner->depth_of_field = 0;
    }
}

/**
 * @brief Set bit 4 at offset 0x370 and reattach both motion states to the camera.
 * @param owner Field context owner.
 */
static inline void rebind_motions(FieldClass152410* owner)
{
    owner->unk370_4 = 1;
    owner->unk30.func_00209160(owner->camera, 0xB);
    owner->unk250.func_00209160(owner->camera->look_at_target, 8);
}

/**
 * @brief Set bit 4 at offset 0x370 and reattach both motion states to the camera.
 * @param owner Field context owner.
 */
void func_00226340(FieldClass152410* owner)
{
    rebind_motions(owner);
}

/**
 * @brief Create the field camera and its look-at transform if they are missing, reset them to the default view and
 *        show the camera.
 * @param owner Camera controller.
 */
extern "C" void func_002263B0(FieldClass152410* owner)
{
    owner->unk30.unk00 = 0;
    func_002094E0(reinterpret_cast<FieldMotionF0*>(&owner->unk30));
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
    func_002252D0(owner, owner->camera);
    g_display_manager->append_node(owner->camera, -1);
    rebind_motions(owner);
}

/** @brief Name the default camera and set the default view distances and flags. */
FieldClass152410::FieldClass152410()
{
    memset_guess(camera_name, 0, sizeof(camera_name));
    memcpy_guess(camera_name, D_31A8C0, 0x10);
    memset_guess(unk34c, 0, sizeof(unk34c));
    next_camera = 0;
    unk308 = 0;
    camera = 0;
    transform = 0;
    depth_of_field = 0;
    unk36e = 0;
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
