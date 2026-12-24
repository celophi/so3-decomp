#include "include_asm.h"
#include "overlays/1070-00/text_002C55D0.h"
#include "overlays/1070-00/text_002D55D0.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/1070-00/text_00244310.h"
#include "overlays/lib/vector.h"
#include "overlays/1067-00/triangle_overlap_vu0.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/1067-00/rigid_body.h"
#include "overlays/1067-00/shutdown_sequence.h"
#include "overlays/1067-00/field_context.h"
#include "main/resident_data.h"
#include "main/object.h"
#include "overlays/lib/model_entries.h"
#include "overlays/1067-00/point_velocity_vu0.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/1067-00/corner_boxes.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/lib/counted_list.h"
#include "vu0.h"
#include "overlays/lib/transform.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/plane_intersect_vu0.h"
#include "overlays/1067-00/project_triangle_vu0.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/vector_inlines.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/1067-00/triangle_plane_vu0.h"
#include "ee.h"
#include "overlays/1067-00/ray_sphere_vu0.h"
#include "overlays/1067-00/segment_closest_vu0.h"
#include "overlays/lib/quaternion.h"
#include "overlays/1067-00/tangent_vu0.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/rigid_step_vu0.h"
#include "overlays/1067-00/segment_midpoint_vu0.h"
#include "overlays/1067-00/contact_impulse_vu0.h"
#include "overlays/1067-00/rigid_integrate_vu0.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/item_panel.h"
#include "sdk/main/libc_0013CA60.h"
#include "overlays/lib/light_random.h"
#include "main/entry_table.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/animation.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/status_camera.h"
#include "overlays/1067-00/transform_list.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/lib.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "clamp.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "main/packet.h"
#include "main/dma_queue.h"
#include "main/sound_set.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/curve_tracks.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/window_base.h"
#include "overlays/1067-00/screen_transitions.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/quaternion_inlines.h"
#include "overlays/lib/light_list.h"
#include "overlays/1067-00/field_light.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/shadow_caster.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1070-00/debug_build.h"

extern const char D_336090[];

/** Partial callback interface with a method at offset 0x10. */
class FieldCallbackDispatch10
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void callback();
};

/** Partial Lib receiver with primary vtable at 0x17C610. */
class LibClass17C610 : public LibReceiver4DD1F0
{
public:
    LibClass17C610();

    virtual ~LibClass17C610();

    u32 unk210;
    u32 unk214;
};

extern FieldMenuRuntime* g_menu_runtime;

/** Makes a display current a few frames after it was created, then releases itself. */
class FieldDelayedDisplaySwitch : public LibListObject
{
public:
    /** @brief Destroy the object. */
    virtual ~FieldDelayedDisplaySwitch();

    /**
     * @brief Report this object's default list kind.
     * @return Always 2.
     */
    virtual s32 get_default_list_kind();

    /** @brief Count frames; on the fourth, make the stored display current and queue this object for release. */
    virtual void update();

    /**
     * @brief Create the object for a display.
     * @param display Display to make current.
     */
    FieldDelayedDisplaySwitch(LibListObject* display) : display(display), frames(0)
    {
    }

    LibListObject* display;
    u8 frames;
};

FieldDelayedDisplaySwitch::~FieldDelayedDisplaySwitch()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 2.
 */
s32 FieldDelayedDisplaySwitch::get_default_list_kind()
{
    return 2;
}

/** @brief Count frames; on the fourth, make the stored display current and queue this object for release. */
void FieldDelayedDisplaySwitch::update()
{
    if (3 < ++frames)
    {
        g_display_manager->current_display = display;
        lib_object_detach_owner(this);
        resident_enqueue_object(g_resident_release_queues, this);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_runtime", update__22FieldMenuDisplayCameraFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_runtime", step_glide__22FieldMenuDisplayCameraFv);

/**
 * @brief Add the first three components of a point to a transformed vector.
 * @param value Transformed vector.
 * @param point Point to add.
 * @return The sum, with value's fourth component.
 */
static inline FieldVec4B translate(const FieldVec4A& value, const FieldVec4B& point)
{
    FieldVec4B result(value);
    result.x += point.x;
    result.y += point.y;
    result.z += point.z;
    return result;
}

/**
 * @brief Build a unit quaternion from an axis and angle.
 * @param rotation Receives the quaternion.
 * @param axis_angle Axis in x, y and z, angle in radians in w.
 */
static inline void axis_rotation(FieldVec4B* rotation, const FieldVec4B& axis_angle)
{
    const LibVector4* axis = reinterpret_cast<const LibVector4*>(&axis_angle);
    lib_quaternion_from_axis_angle(rotation, axis);
    lib_normalize_quaternion(rotation);
}

extern float g_menu_spin_degrees;

/** FieldMenuDisplayCamera::view_angle_fade: raise or lower the orbit tilt by one step this frame, then go idle. */
enum FieldMenuViewAngleFade
{
    MENU_VIEW_ANGLE_INCREASE = 0,
    MENU_VIEW_ANGLE_DECREASE = 1,
    MENU_VIEW_ANGLE_IDLE = 0x80
};

/** FieldMenuDisplayCamera::move: the camera move update runs each frame. */
enum FieldMenuCameraMove
{
    MENU_CAMERA_MOVE_NONE = 0,
    MENU_CAMERA_MOVE_GLIDE = 1,
    MENU_CAMERA_MOVE_ORBIT = 2,
    MENU_CAMERA_MOVE_TURN = 3
};

/**
 * Menu camera that eases towards target positions and orientations: moves glide to a position, orbit the look-at point
 * or turn around it by a set of angles.
 */
class FieldMenuDisplayCamera : public LibCamera
{
public:
    /**
     * @brief Create the camera with no move, no target orientation and the view angle fade idle.
     * @param context Display context.
     */
    FieldMenuDisplayCamera(void* context) : LibCamera(context)
    {
        target_orientation = FieldVec4C(0.0f);
        target_translation.clear();
        look_at_point.clear();
        orbit_start.clear();
        move = MENU_CAMERA_MOVE_NONE;
        move_elapsed = 0.0f;
        move_time = 0.0f;
        turn_angles.clear();
        unk8ec = 0.0f;
        unk8e8 = 0.0f;
        view_angle_fade = MENU_VIEW_ANGLE_IDLE;
        view_angle = 0.0f;
    }

    /** @brief Destroy the camera. */
    virtual ~FieldMenuDisplayCamera();

    /** @brief Fade the view angle, run the current camera move, face the look-at point and update the camera. */
    virtual void update();

    /**
     * @brief Move the camera and its target position.
     * @param value New position.
     */
    virtual void set_translation_vector(const LibVector4* value);

    /**
     * @brief Move the camera and its target position.
     * @param value New position.
     */
    virtual void copy_translation(const LibVector4* value);

    /**
     * @brief Turn the camera and its target orientation.
     * @param value New orientation.
     */
    virtual void set_orientation(const LibVector4* value);

    /**
     * @brief Turn the camera and its target orientation.
     * @param value New orientation.
     */
    virtual void copy_orientation(const LibVector4* value);

    /**
     * @brief Report the camera kind.
     * @return Always 2.
     */
    virtual s32 get_camera_kind();

    /** @brief Keep a copy of the screen bounds. */
    void save_screen_bounds();

    /** @brief Glide the position towards the target position. */
    void step_glide();

    /** @brief Orbit the look-at point, spinning by the shared orbit angle and tilted by the view angle. */
    void step_orbit();

    /** @brief Turn around the look-at point by a share of the turn angles each frame, easing the position towards the result. */
    void step_turn();

    /**
     * @brief Turn the camera to face a point.
     * @param point Point to face.
     * @param roll Roll angle in radians.
     * @param apply Nonzero to turn the camera now; zero only sets the target orientation.
     */
    void look_at(const FieldVec4B* point, float roll, s32 apply);

    /**
     * @brief Move a value towards its target over the move's remaining time.
     * @param value Value to move.
     * @param target Target value.
     * @param snap Distance per second under which the value jumps to the target.
     * @return One while the value is still moving, otherwise zero.
     */
    s32 approach(float* value, const float* target, float snap);

    FieldVec4C target_orientation;
    FieldVec4B target_translation;
    FieldVec4B look_at_point;
    FieldVec4B orbit_start;
    u8 move;
    u8 unk8c1[0xF];
    FieldVec4B turn_angles;
    float move_time;
    float move_elapsed;
    float unk8e8;
    float unk8ec;
    FieldVec4B saved_screen_min;
    FieldVec4B saved_screen_max;
    float view_angle;
    u8 view_angle_fade;
    u8 unk915[0x2B];
};

/** @brief Orbit the look-at point, spinning by the shared orbit angle and tilted by the view angle. */
void FieldMenuDisplayCamera::step_orbit()
{
    if (move_time <= 0.0f)
    {
        return;
    }

    if (move_time <= move_elapsed)
    {
        move = MENU_CAMERA_MOVE_NONE;
        return;
    }

    FieldVec4B offset = orbit_start - look_at_point;
    FieldVec4B rotation;
    FieldVec4B tilt;
    FieldVec4B spin;
    g_menu_spin_degrees += 0.4f;
    axis_rotation(&tilt, FieldVec4B(1.0f, 0.0f, 0.0f, view_angle));
    axis_rotation(&spin, FieldVec4B(0.0f, 1.0f, 0.0f, 0.017453292f * g_menu_spin_degrees));
    rotation = multiply_rotations(spin, tilt);
    lib_normalize_quaternion(&rotation);
    LibMatrix44Value matrix = lib_quaternion_to_scaled_matrix(rotation);
    lib_transpose_matrix(matrix);
    vu0_start_microprogram_830_matrix(&matrix);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&matrix);
    offset = translate(lib_multiply_vector_matrix(offset, matrix), look_at_point);
    transform_dirty = 1;
    copy_vector(&translation, &offset);

    if (g_menu_spin_degrees >= 360.0f)
    {
        g_menu_spin_degrees = 0.0f;
    }
}

/** @brief Turn around the look-at point by a share of the turn angles each frame, easing the position towards the result. */
void FieldMenuDisplayCamera::step_turn()
{
    if (move_time <= 0.0f)
    {
        return;
    }

    if (move_time <= this->move_elapsed)
    {
        move = MENU_CAMERA_MOVE_NONE;
        return;
    }

    FieldVec4B offset = orbit_start - look_at_point;
    FieldVec4B angles = turn_angles * (1.0f / move_time) * move_elapsed;
    FieldVec4B rotation;
    move_elapsed += 1.0f;
    lib_quaternion_from_euler(&rotation, &angles.x);
    LibMatrix44Value matrix = lib_quaternion_to_scaled_matrix(rotation);
    lib_transpose_matrix(matrix);
    vu0_start_microprogram_830_matrix(&matrix);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&matrix);
    offset = translate(lib_multiply_vector_matrix(offset, matrix), look_at_point);
    target_translation.set(offset);
    target_orientation.set(rotation);
    approach(&offset.x, &target_translation.x, 0.1f);
    approach(&offset.y, &target_translation.y, 0.1f);
    approach(&offset.z, &target_translation.z, 0.1f);
    transform_dirty = 1;
    copy_vector(&translation, &offset);
}

void func_002CB620(void* object)
{
    u8* bytes = (u8*)object;
    *(FieldVec4B*)(bytes + 0x8F0) = *(const FieldVec4A*)(bytes + 0x290);
    *(FieldVec4B*)(bytes + 0x900) = *(const FieldVec4A*)(bytes + 0x2A0);
}

/**
 * @brief Turn the camera to face a point.
 * @param point Point to face.
 * @param roll Roll angle in radians.
 * @param apply Nonzero to turn the camera now; zero only sets the target orientation.
 */
void FieldMenuDisplayCamera::look_at(const FieldVec4B* point, float roll, s32 apply)
{
    FieldVec4B position(*reinterpret_cast<const FieldVec4B*>(&translation));
    FieldVec4B direction = *point - position;
    LibMatrix44Value matrix;
    lib_matrix_look_at(&matrix, &position, &direction, roll);
    FieldVec4B rotation;
    lib_matrix_to_quaternion(&rotation, &matrix);

    if (apply)
    {
        target_orientation.set(rotation);
        transform_dirty = 1;
        copy_vector(&orientation, reinterpret_cast<const LibVector4*>(&rotation));
    }
    else
    {
        target_orientation.set(rotation);
    }
}

/**
 * @brief Move a value towards its target over the move's remaining time.
 * @param value Value to move.
 * @param target Target value.
 * @param snap Distance per second under which the value jumps to the target.
 * @return One while the value is still moving, otherwise zero.
 */
s32 FieldMenuDisplayCamera::approach(float* value, const float* target, float snap)
{
    float delta;
    float size;
    float step;

    if (move_time <= 0.0f)
    {
        return 0;
    }

    delta = *target - *value;

    if (delta == 0.0f)
    {
        return 0;
    }

    step = delta / move_time * field_frame_ticks();
    size = ee_abs(step);

    if (size < snap / move_time * field_frame_ticks())
    {
        *value = *target;
        return 0;
    }

    *value = *value + step;
    return 1;
}

/**
 * @brief Invoke the callback at offset 0x10 on the receiver's field at 0x4C.
 * @param object Receiver containing the callback interface at offset 0x4C.
 */
void func_002CB7A0(void* object)
{
    FieldCallbackDispatch10* callback = *(FieldCallbackDispatch10**)((u8*)object + 0x4C);
    callback->callback();
}

/**
 * @brief Ask the active menu window to close without fading the field back in.
 * @param object Unused.
 * @return Zero when no menu is open, one otherwise.
 */
s32 field_close_menu_without_fade(void* object)
{
    if (!g_menu_runtime)
    {
        return 0;
    }

    static_cast<FieldMenuWindow*>(g_menu_runtime->manager->controller->get_focus_window())->set_state(FIELD_MENU_CLOSE, FIELD_MENU_CLOSE_WITHOUT_FADE);
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_runtime", func_002CB840);

void func_002CB980(FieldLinkedState* object, void* receiver, u32 value)
{
    object->unk24 = receiver;
    object->unk28 = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_runtime", func_002CB990);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_runtime", func_002CBA50);

s32 field_menu_heap_has_room(void* owner);

/**
 * @brief Report whether every preloader and scene loader has finished, freeing preload buffers for the owner while it
 * still needs room.
 * @param owner Owner passed to field_menu_heap_has_room.
 * @return 1 when the loaders are done or the owner was satisfied, 0 while one is still busy.
 */
u8 field_free_preloads_for_menu(void* owner)
{
    FieldResourceLoaderList* manager = g_field_context_ref->context->loader_list;
    FieldListLinks* node = manager->list_head();
    u8 done = 1;

    while (true)
    {
        node = node->next;

        if (manager->list_head() == node)
        {
            break;
        }

        FieldResourceLoadTask* task = static_cast<FieldResourceLoadTask*>(node);

        if (task->get_load_kind() == FIELD_LOAD_KIND_CONTEXT || task->get_load_kind() == FIELD_LOAD_KIND_BATTLE)
        {
            if (task->get_load_kind() == FIELD_LOAD_KIND_BATTLE)
            {
                while (true)
                {
                    if (!static_cast<FieldResourcePreloader*>(task)->free_last_request_buffer())
                    {
                        break;
                    }

                    if (field_menu_heap_has_room(owner))
                    {
                        return 1;
                    }
                }
            }

            if (task->poll_request_release() == 1)
            {
                done = 1;
            }
            else
            {
                done = 0;
            }
        }
    }

    return done;
}

/**
 * @brief Report whether the heap has room: one 4000 KiB block, two 2000 KiB blocks, or one 2000 KiB block and two
 * thirds of 2000 KiB twice. Every probe block is freed again.
 * @param owner Unused.
 * @return 1 when one of the layouts fits.
 */
s32 func_002CC000(void* owner)
{
    void* third;
    void* second;
    void* first;
    void* whole = malloc(0x3E8000);

    if (whole)
    {
        free(whole);
        return 1;
    }

    first = malloc(0x1F4000);
    second = malloc(0x1F4000);

    if (first && second)
    {
        free(first);
        free(second);
        return 1;
    }

    if (first)
    {
        free(first);
    }

    if (second)
    {
        free(second);
    }

    first = malloc(0x1F4000);
    second = malloc(0x14D555);
    third = malloc(0x14D555);

    if (first && second && third)
    {
        free(first);
        free(second);
        free(third);
        return 1;
    }

    if (first)
    {
        free(first);
    }

    if (second)
    {
        free(second);
    }

    if (third)
    {
        free(third);
    }

    return 0;
}

/** @brief Make the scene's display current again and destroy the owner's display. */
void FieldMenuOwner::restore_scene_display()
{
    g_display_manager->current_display = g_field_context_ref->context->camera->active_camera;

    if (display)
    {
        display->destroy();
        display = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_runtime", func_002CC1C0);

#pragma push
#pragma inline_bottom_up on
#pragma inline_max_total_size(500)
/** @brief Create the owner's camera, aimed through a new transform, fit it to the screen and make it current. */
void FieldMenuOwner::create_display()
{
    LibDisplay* context = g_display;

    if (!context)
    {
        func_115C20(555, D_336090, 0xea75, 0, 0, 0, 0);
        return;
    }

    this->display = new (557, D_336090) FieldMenuDisplayCamera(context);
    look_at = new (559, D_336090) LibTransform;
    this->display->look_at_target = look_at;
    FieldVec4B position(400.0f, -400.0f, 500.0f, 1.0f);
    this->display->set_translation_vector(reinterpret_cast<LibVector4*>(&position));
    this->display->roll_angle = 0.0f;
    position = FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
    look_at->set_translation_vector(reinterpret_cast<LibVector4*>(&position));
    s32 half_height = context->display_area.height / 2;
    s32 half_width = context->display_area.width / 2;
    FieldMenuDisplayCamera* camera = this->display;
    camera->screen_min.x = GS_COORDINATE_CENTRE - half_width;
    camera->screen_min.y = GS_COORDINATE_CENTRE - half_height;
    camera->screen_min.z = 10.0f;
    camera->screen_min.w = 1.0f;
    camera->screen_max.x = GS_COORDINATE_CENTRE + half_width;
    camera->screen_max.y = GS_COORDINATE_CENTRE + half_height;
    camera->screen_max.z = 10000.0f;
    camera->screen_max.w = 1.0f;
    // TODO: Passing the far depth through a float local keeps its int conversion at run time, as the game does; a
    // literal gets folded.
    float far_depth = 16777000.0f;
    this->display->set_depth_range(10, far_depth);
    this->display->horizontal_fov = 0.76794493f;
    this->display->near_from_projection = 1;
    this->display->set_centre(2048.0f, 2048.0f);
    this->display->width_scale = 1.0f;
    this->display->centre_depth_scale = 0.5f;
    set_pixel_aspect(this->display);
    this->display->save_screen_bounds();
    g_display_manager->append_node(this->display, -1);

    if (g_menu_runtime)
    {
        g_menu_runtime->camera = this->display;
    }

    this->display_switch = new (588, D_336090) FieldDelayedDisplaySwitch(this->display);
    g_update_list->append_node(this->display_switch, -1);
}
#pragma pop

void func_002CC6B0(FieldVectorSlots880* object, const unsigned __int128* value)
{
    object->unk890 = *value;
    object->unk50 = 1;
    object->unk20 = *value;
}

void func_002CC6D0(unsigned __int128* vector)
{
    *vector = 0;
}

void func_002CC6E0(unsigned __int128* first, unsigned __int128* second, const unsigned __int128* source)
{
    unsigned __int128 value = *source;
    *second = value;
    *first = value;
}

FieldVector* func_002CC6F0(FieldVector* vector, float value)
{
    vector->x = value;
    vector->y = value;
    vector->z = value;
    vector->w = value;
    return vector;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_runtime", fit_display__14FieldMenuOwnerFv);

/** @brief Give the renderer back the light list the owner replaced, and release the owner's scene light. */
void FieldMenuOwner::restore_light_list()
{
    g_light_list = previous_lights;
    static_cast<LibRenderer*>(g_renderer)->light_list = g_light_list;
    g_light_list->manager = g_display_manager;
    resident_enqueue_object(g_resident_release_queues, light);
    light = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_runtime", func_002CC850);

void func_002CCB50(FieldVectorBits* value)
{
    value->bits = 0;
    value->vector.w = 1.0f;
}

/** Construct the receiver and clear its two observed fields. */
LibClass17C610::LibClass17C610()
{
    unk210 = 0;
    unk214 = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_runtime", func_002CCBA0);

/**
 * @brief Report whether the menu window has closed; on closing, start the field fade-in unless the window asked
 * to skip it.
 * @return Zero while the window is open, otherwise one.
 */
u8 FieldMenuOwner::is_window_closed()
{
    u8 state = static_cast<FieldMenuWindow*>(this->menu_manager->controller->get_focus_window())->get_next_menu();

    if (state != FIELD_MENU_CLOSE)
    {
        return 0;
    }

    // TODO: This second test can never fail, but the game tests the state twice and dropping it changes the
    // branches.
    if (state == FIELD_MENU_CLOSE)
    {
        u8 flags = static_cast<FieldMenuWindow*>(this->menu_manager->controller->get_focus_window())->get_menu_argument();

        if (!(flags & FIELD_MENU_CLOSE_WITHOUT_FADE))
        {
            start_screen_transition(g_field_context_ref->context->script, 0, 0, 0x80000000, 0, 0, 0, 8.0f, 0.0f, 0.0f);
            FieldColorTransition* transition;
            (transition = g_field_context_ref->context->script->effects.transition)->depth = g_screen_overlay_depth;
            transition->draw_bucket_default = 10;
            this->close_delay = 8.0f;
        }
    }

    return 1;
}

extern u8 g_single_payload_lists;

extern LibGameState* g_game_state;

/**
 * @brief Clear the new item flags when asked, free the owner's buffer, display and light list, queue the owner for
 * release and restore the context's flag bit.
 */
void FieldMenuOwner::close_menu()
{
    lib_update_party_auras();

    if (clear_new_items)
    {
        LibGameState* state = g_game_state;
        ItemCreationAllocationRecord* allocation = reinterpret_cast<ItemCreationAllocationRecord*>(state);

        for (s32 i = 0; i < 3000; i++)
        {
            allocation->new_item = 0;
            allocation++;
        }

        ItemCreationCategoryRecord* item_type = state->item_types;

        for (s32 i = 0; i < ITEM_TYPE_COUNT; i++)
        {
            item_type->flags &= ~1;
            item_type++;
        }
    }

    if (buffer)
    {
        delete[] reinterpret_cast<u8*>(buffer);
        buffer = 0;
    }

    if (display)
    {
        delete display;
        display = 0;
    }

    if (lights)
    {
        lights->detach_owner();

        if (lights)
        {
            delete lights;
            lights = 0;
        }
    }

    resident_enqueue_object(g_resident_release_queues, this);
    ResidentContext* context = g_field_context_ref->context;
    context->single_payload_lists = saved_single_payload;
    g_single_payload_lists = context->single_payload_lists != 0;
}

/** @brief Destroy the camera. */
FieldMenuDisplayCamera::~FieldMenuDisplayCamera()
{
}

/** @brief Release the request handler, the menu manager, the buffer slots and the menu runtime. */
void FieldMenuOwner::release_systems()
{
    if (request_handler)
    {
        lib_object_detach_owner(request_handler);
        request_handler->release();
        request_handler = 0;
    }

    if (menu_manager)
    {
        lib_object_detach_owner(menu_manager);
        menu_manager->release();
        menu_manager = 0;
    }

    if (buffers)
    {
        buffers->release();
        buffers = 0;
    }

    if (g_menu_runtime)
    {
        if (g_menu_runtime)
        {
            delete g_menu_runtime;
            g_menu_runtime = 0;
        }
    }
}

/** @brief Destroy the runtime. */
FieldMenuRuntime::~FieldMenuRuntime()
{
}

/**
 * @brief Create the request handler, the menu manager, the buffer slots and the menu runtime.
 * @return True when all four were created.
 */
u8 FieldMenuOwner::create_systems()
{
    if (create_request_handler() == false)
    {
        return false;
    }

    if (create_menu_manager() == false)
    {
        return false;
    }

    if (create_buffer_slots() == false)
    {
        return false;
    }

    if (create_runtime() == false)
    {
        return false;
    }

    request_handler->unk24 = (u32)menu_manager;
    request_handler->buffer_slots = buffers;
    return true;
}

/**
 * @brief Create the buffer slots and add them to the update list.
 * @return True when they were created.
 */
u8 FieldMenuOwner::create_buffer_slots()
{
    buffers = new (344, D_336090) FieldBufferSlots;

    if (!buffers)
    {
        return false;
    }

    g_update_list->append_node(buffers, -1);
    return true;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_runtime", func_002CD390);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_runtime", func_002CD4E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/menu_runtime", func_002CD5C0);

/** @brief Destroy the menu owner. */
FieldMenuOwner::~FieldMenuOwner()
{
}

/** Steps of FieldMenuOwner::heap_step: make room on the heap before creating the menu systems. */
enum FieldMenuHeapStep
{
    MENU_HEAP_FREE_PRELOADS = 0,
    MENU_HEAP_UNLOAD_CHARACTERS = 1,
    MENU_HEAP_WAIT = 2,
    MENU_HEAP_CREATE_SYSTEMS = 3
};

/** FieldMenuOwner::step once the menu systems exist: open the menu display, run the menu, then give the field back. */
enum FieldMenuOwnerStep
{
    MENU_OWNER_WAIT_TRANSITION = 0,
    MENU_OWNER_START_DISPLAY = 1,
    MENU_OWNER_WAIT_DISPLAY = 2,
    MENU_OWNER_ENABLE_OUTPUT = 3,
    MENU_OWNER_WAIT_WINDOW = 4,
    MENU_OWNER_WAIT_MANAGER = 5,
    MENU_OWNER_CLOSE_DELAY = 6,
    MENU_OWNER_LEAVE_DISPLAY = 7,
    MENU_OWNER_WAIT_LEAVE = 8,
    MENU_OWNER_RESTORE_OUTPUT = 9,
    MENU_OWNER_DELETE_DISPLAY = 10,
    MENU_OWNER_FINISH = 11
};

/**
 * @brief Reset the owner for a menu: save the allocation heap and the context's single-payload flag, then create
 *        the menu display.
 * @param requested_menu FieldMenuId to open.
 * @param argument Menu argument.
 */
void FieldMenuOwner::prepare(s32 requested_menu, u32 argument)
{
    first_selection = 1;
    lib_update_party_auras();
    saved_heap = 0;
    saved_heap = reinterpret_cast<u32>(resident_exchange_allocation_heap(0));
    request_handler = 0;
    menu_manager = 0;
    menu = requested_menu;
    menu_argument = argument;
    result_callback = 0;
    result_value = 0;
    unk2c = 1;
    field_hidden = 0;
    module_key = -1;
    menu_resource_key = -1;
    step = MENU_OWNER_WAIT_TRANSITION;
    menu_display = 0;
    closed_without_fade = 0;
    display_owner = 0;
    close_delay = 0;
    look_at = 0;
    display = 0;
    display_switch = 0;
    previous_lights = 0;
    lights = 0;
    light = 0;
    saved_single_payload = g_field_context_ref->context->single_payload_lists != 0;
    ResidentContext* context = g_field_context_ref->context;
    context->single_payload_lists = 1;
    g_single_payload_lists = context->single_payload_lists != 0;
    unk6d = 0;
    started = 0;
    refresh_characters = 0;
    unk7c = 0;
    unk80 = 0;
    unk84 = 0;
    unk74 = 0;
    unk78 = -1;
    systems_created = 0;
    heap_step = MENU_HEAP_FREE_PRELOADS;
    heap_wait_frames = 0;
    clear_new_items = 0;
    game_loaded = 0;
    cancelled = 0;
    record_cancelled = 0;
    keep_black = 0;
    unk88 = 0;
    unk8c = 0;
    unk90 = 0;
    unk92 = 0;
    buffer = 0;
    open_delay = 0.0f;

    if (resident_get_system()->progressive)
    {
        open_delay = 2.0f;
    }

    create_menu_display();
}

/**
 * @brief Look up the resident save section, note whether this is the main menu, then prepare the owner.
 * @param requested_menu FieldMenuId to open; FIELD_MENU_MAIN sets is_main_menu.
 * @param argument Menu argument.
 */
FieldMenuOwner::FieldMenuOwner(s32 requested_menu, u32 argument)
{
    resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    if (requested_menu == FIELD_MENU_MAIN)
    {
        is_main_menu = 1;
    }
    else
    {
        is_main_menu = 0;
    }

    prepare(requested_menu, argument);
}

s32 func_002CD940(void* object)
{
    return 2;
}

void func_002CD950(FieldVectorSlots880* object, const unsigned __int128* value)
{
    object->unk880 = *value;
    object->unk50 = 1;
    object->unk30 = *value;
}

void func_002CD970(FieldVectorSlots880* object, const unsigned __int128* value)
{
    object->unk880 = *value;
    object->unk50 = 1;
    object->unk30 = *value;
}

void func_002CD990(FieldVectorSlots880* object, const unsigned __int128* value)
{
    object->unk890 = *value;
    object->unk50 = 1;
    object->unk20 = *value;
}

s32 func_002CD9B0(void* object)
{
    return 3;
}
