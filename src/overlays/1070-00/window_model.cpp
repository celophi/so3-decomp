#include "include_asm.h"
#include "main/resident_data.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/1067-00/window_model.h"
#include "main/archive.h"
#include "main/decode.h"
#include "main/resource_queue.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1070-00/debug_build.h"

extern const char g_camppolygonmanager_cpp_name[];
extern const char g_root_text_4[];

static const u32 MODEL_REQUEST_TAG = 0x1357F;

/**
 * @brief Start orbiting the preview camera around the window's model.
 * @param speed Orbit speed in radians per second.
 * @param distance Camera distance from the model.
 * @param pitch Vertical view angle.
 * @param side Sideways offset of the look-at point.
 * @param height Vertical offset of the look-at point.
 */
void FieldStatusModelWindow::start_orbit(float speed, float distance, float pitch, float side, float height)
{
    orbiting = 1;
    orbit[0] = speed;
    orbit[1] = distance;
    orbit[2] = pitch;
    orbit[3] = side;
    orbit[4] = height;
}

/**
 * @brief Attach the window's preview camera to the resident display manager.
 */
void FieldStatusModelWindow::attach_display()
{
    g_display_manager->append_node(display, -1);
    g_display_manager->current_display = display;
    display_attached = 1;
}

/**
 * @brief Replace the model preview camera with a copy of the source camera.
 * @param source Camera supplying the view and projection state.
 */
void FieldStatusModelWindow::replace_camera(void* source)
{
    if (display != 0)
    {
        g_display_manager->current_display = previous_display;
        display->destroy();
        display = 0;
    }

    previous_display = g_display_manager->current_display;
    display = new (646, g_camppolygonmanager_cpp_name) LibCamera(g_display);
    ((LibCamera*)display)->copy_camera((const LibCamera*)source);
    ((LibCamera*)display)->look_at_target = &look_at_target;
    rotation = 1.57f;
}

/**
 * @brief Orbit the preview camera around the window's model and aim it at an offset point.
 * @param distance Distance from the model centre along the view direction.
 * @param pitch Vertical view angle, inverted before use.
 * @param yaw Horizontal view angle.
 * @param side Sideways offset of the look-at point.
 * @param height Vertical offset of the look-at point, inverted before use.
 */
void FieldStatusModelWindow::orbit_camera(float distance, float pitch, float yaw, float side, float height)
{
    if (display)
    {
        pitch *= -1.0f;
        height *= -1.0f;
        float forward_x = lib_cosine(yaw) * lib_cosine(pitch);
        float forward_y = lib_sine(pitch);
        float forward_z = lib_sine(yaw) * lib_cosine(pitch);
        float lift = height * lib_sine(pitch);
        float offset_y = height * lib_cosine(pitch);
        float offset_x = side * lib_sine(yaw) - lift * lib_cosine(yaw);
        float offset_z = side * -lib_cosine(yaw) - lift * lib_sine(yaw);
        LibVector4 position;
        position.x = offset_x + (model_position.x + forward_x * distance);
        position.y = offset_y + (model_position.y + forward_y * distance);
        position.z = offset_z + (model_position.z + forward_z * distance);
        look_at_target.set_translation(offset_x, offset_y, offset_z);
        look_at_target.transform_dirty = 1;
        look_at_target.matrix_ready = 0;
        look_at_target.matrix_changed = 0;
        ((LibCamera*)display)->set_translation_vector(&position);
    }
}

/**
 * @brief Return whether the model window is idle.
 * @return Nonzero when no model is loading, shown or being released.
 */
s32 FieldStatusModelWindow::is_idle() const
{
    return status == MODEL_WINDOW_IDLE;
}

/**
 * @brief Apply the current animation set at a frame.
 * @param object Model window.
 * @param frame Frame to apply.
 */
static inline void apply_model_frame(FieldStatusModelWindow* object, float frame)
{
    if (object->animations[object->animation_set])
    {
        lib_animation_apply_frame(object->animations[object->animation_set], frame, 0);
    }

    if (object->animations[object->animation_set + 2])
    {
        lib_animation_apply_frame(object->animations[object->animation_set + 2], frame, 2);
    }
}

/**
 * @brief Wrap a frame into the current animation's length and apply it.
 * @param object Model window.
 * @param frame Frame to wrap and apply.
 * @return One when the animation has no length or the frame wrapped around, otherwise zero.
 */
static inline u8 play_model_frame(FieldStatusModelWindow* object, float frame)
{
    u8 looped = 0;

    if (object->animation_length < 1e-6f)
    {
        return 1;
    }

    while (frame >= object->animation_length)
    {
        frame -= object->animation_length;
        looped = 1;
    }

    apply_model_frame(object, frame);
    return looped;
}

/**
 * @brief Advance the window's model animation; at the end of a loop switch to a random animation set.
 */
void FieldStatusModelWindow::advance_animation()
{
    if (play_model_frame(this, animation_frame += g_frame_ticks))
    {
        play_model_frame(this, animation_frame = switch_animation_set(resident_random_below(2), 2.0f));
    }
}

/**
 * @brief Switch the window's model to one of its two animation sets.
 * @param index Animation set, zero or one.
 * @param blend Blend duration from the previous set, or zero to restart without blending.
 * @return Starting frame after the switch, or zero when nothing changed.
 */
float FieldStatusModelWindow::switch_animation_set(s32 index, float blend)
{
    if (index < 0 || index > 1)
    {
        return 0.0f;
    }

    if (!animations[index])
    {
        return 0.0f;
    }

    s32 previous = animation_set;
    animation_set = index;

    if (animations[animation_set])
    {
        animations[animation_set]->started = 0;
    }

    if (animations[animation_set + 2])
    {
        animations[animation_set + 2]->started = 0;
    }

    if (animations[animation_set])
    {
        animation_length = animations[animation_set]->length;
    }

    if (animations[animation_set + 2] && animation_length < animations[animation_set + 2]->length)
    {
        animation_length = animations[animation_set + 2]->length;
    }

    if (animation_set == previous)
    {
        return 0.0f;
    }

    if (blend == 0.0f)
    {
        animation_frame = 0.0f;
        return 0.0f;
    }

    if (animations[animation_set] && animations[previous])
    {
        animation_frame = lib_animation_prepare_transition(animations[animation_set], scene, animations[previous], blend);
    }

    if (animations[animation_set + 2] && animations[previous + 2])
    {
        lib_animation_prepare_transition(animations[animation_set + 2], linked_scene, animations[previous + 2], blend);
    }

    return animation_frame;
}

/**
 * @brief Release the window's animations, resource buffers, model objects and allocations.
 */
void FieldStatusModelWindow::release_model()
{
    FieldModelRequests* requests = (FieldModelRequests*)this;

    for (s32 index = 0; index < 4; index++)
    {
        if (animations[index])
        {
            animations[index]->destroy();
            animations[index] = 0;
            delete[] animation_data[index];
            animation_data[index] = 0;
        }
    }

    if (scene)
    {
        scene->destroy();
        scene = 0;
        resident_queue_allocation_release(g_resident_release_queues, scene_data);
        scene_data = 0;
    }

    if (linked_scene)
    {
        linked_scene->destroy();
        linked_scene = 0;
        resident_queue_allocation_release(g_resident_release_queues, linked_scene_data);
        linked_scene_data = 0;
    }

    if (requests->first_buffer_address)
    {
        delete[] (u8*)requests->first_buffer_address;
        requests->first_buffer_address = 0;
    }

    if (requests->second_buffer_address)
    {
        delete[] (u8*)requests->second_buffer_address;
        requests->second_buffer_address = 0;
    }

    root_transform = 0;
}

/**
 * @brief Cancel pending model requests or restore and release an attached preview camera.
 */
void FieldStatusModelWindow::cancel_request()
{
    FieldModelRequests* requests = (FieldModelRequests*)this;

    switch (status)
    {
        case MODEL_WINDOW_IDLE:
        case MODEL_WINDOW_RELEASING:
            return;
        case MODEL_WINDOW_LOADING:
            if (requests->first_buffer_address)
            {
                resident_cancel_resource_requests(g_resource_queue, requests->first_key, requests->first_buffer_address, 0, -1, 0);
            }

            if (requests->second_buffer_address)
            {
                resident_cancel_resource_requests(g_resource_queue, requests->second_key, requests->second_buffer_address, 0, -1, 0);
            }

            status = MODEL_WINDOW_CANCELLING;
            return;
        case MODEL_WINDOW_DECODING:
            status = MODEL_WINDOW_FAILED;
            return;
        case MODEL_WINDOW_BUILDING:
        case MODEL_WINDOW_READY:
            status = MODEL_WINDOW_RELEASING;
            return;
        default:
            if (display && display_attached && previous_display)
            {
                display_attached = 0;
                g_display_manager->current_display = previous_display;
                lib_object_detach_owner(display);
                display->destroy();
                display = 0;
            }

            return;
    }
}

/**
 * @brief Allocate aligned buffers and request two model resources for an idle window.
 * @param first_key Resident resource key of the first resource.
 * @param second_key Resident resource key of the second resource.
 * @return One when both requests are accepted, or zero when busy, an allocation fails or a submission fails.
 */
s32 FieldStatusModelWindow::request_resources(s32 first_key, s32 second_key)
{
    FieldModelRequests* state = (FieldModelRequests*)this;

    if (status != MODEL_WINDOW_IDLE)
    {
        return 0;
    }

    state->first_key = first_key;
    state->second_key = second_key;
    state->first_buffer_address = (u32)memalign(64, resident_get_resource_size(g_resource_archive, first_key));

    if (!state->first_buffer_address)
    {
        return 0;
    }

    state->second_buffer_address = (u32)memalign(64, resident_get_resource_size(g_resource_archive, second_key));

    if (!state->second_buffer_address)
    {
        delete[] (u8*)state->first_buffer_address;
        state->first_buffer_address = 0;
        return 0;
    }

    if (!resident_queue_resource_request(g_resource_queue, first_key, (void*)state->first_buffer_address, MODEL_REQUEST_TAG, 1, 0, 0, 0, RESIDENT_REQUEST_READ))
    {
        delete[] (u8*)state->first_buffer_address;
        state->first_buffer_address = 0;
        delete[] (u8*)state->second_buffer_address;
        state->second_buffer_address = 0;
        return 0;
    }

    if (!resident_queue_resource_request(g_resource_queue, second_key, (void*)state->second_buffer_address, MODEL_REQUEST_TAG, 1, 0, 0, 0, RESIDENT_REQUEST_READ))
    {
        delete[] (u8*)state->second_buffer_address;
        state->second_buffer_address = 0;
        resident_cancel_resource_requests(g_resource_queue, first_key, state->first_buffer_address, 0, -1, 0);
        status = MODEL_WINDOW_CANCELLING;
        return 0;
    }

    status = MODEL_WINDOW_LOADING;
    return 1;
}

/**
 * @brief Allocate an aligned byte buffer and request a model resource for an idle window.
 * @param key Resident resource key.
 * @return One when the request is accepted, or zero when busy, allocation fails or submission fails.
 */
s32 FieldStatusModelWindow::request_resource(s32 key)
{
    FieldModelRequests* state = (FieldModelRequests*)this;

    if (status != MODEL_WINDOW_IDLE)
    {
        return 0;
    }

    state->first_key = key;
    state->second_key = 0;
    state->first_buffer_address = (u32)memalign(64, resident_get_resource_size(g_resource_archive, key));

    if (!state->first_buffer_address)
    {
        return 0;
    }

    state->second_buffer_address = 0;

    if (!resident_queue_resource_request(g_resource_queue, key, (void*)state->first_buffer_address, MODEL_REQUEST_TAG, 1, 0, 0, 0, RESIDENT_REQUEST_READ))
    {
        delete[] (u8*)state->first_buffer_address;
        state->first_buffer_address = 0;
        return 0;
    }

    status = MODEL_WINDOW_LOADING;
    return 1;
}

/**
 * @brief Build the window's model scenes and animations from the loaded resources.
 * @return One on success, or zero when an object couldn't be created.
 */
s32 FieldStatusModelWindow::build_scenes()
{
    FieldModelRequests* requests = (FieldModelRequests*)this;
    delete (u8*)requests->first_buffer_address;
    requests->first_buffer_address = 0;
    delete (u8*)requests->second_buffer_address;
    requests->second_buffer_address = 0;

    if (animation_count < 3 && second_animations)
    {
        u8* swap = animation_data[2];
        animation_data[2] = animation_data[1];
        animation_data[1] = swap;
    }

    if (scene_data)
    {
        scene = new (303, g_camppolygonmanager_cpp_name) LibScene;

        if (!scene)
        {
            return 0;
        }

        lib_scene_use_data(scene, (u8*)RESIDENT_ALIGN_RESOURCE(scene_data));
        lib_scene_build_objects(scene, g_display, g_update_list, g_light_list, g_display_manager, static_cast<LibRenderer*>(g_renderer), 0);
        root_transform = static_cast<LibTransformOwner*>(lib_find_transform_entry(scene, g_root_text_4));

        if (!root_transform)
        {
            debug_report_error(309, g_camppolygonmanager_cpp_name, 0x57, 0, 0, 0, 0);
            debug_show_errors(0);
        }

        root_transform->set_translation_vector(&model_position);
        root_transform->set_orientation(&model_orientation);
    }

    if (linked_scene_data && scene)
    {
        linked_scene = new (324, g_camppolygonmanager_cpp_name) LibScene;

        if (!linked_scene)
        {
            return 0;
        }

        linked_scene->linked = scene;
        lib_scene_use_data(linked_scene, (u8*)RESIDENT_ALIGN_RESOURCE(linked_scene_data));
        lib_scene_build_objects(linked_scene, g_display, g_update_list, g_light_list, g_display_manager, static_cast<LibRenderer*>(g_renderer), 0);
    }

    for (s32 index = 0; index < 4; index++)
    {
        if (animation_data[index])
        {
            animations[index] = new (345, g_camppolygonmanager_cpp_name) LibAnimation;

            if (!animations[index])
            {
                return 0;
            }

            animations[index]->set_resource((void*)RESIDENT_ALIGN_RESOURCE(animation_data[index]));

            switch (index)
            {
                case 0:
                    if (!static_cast<u8>(lib_animation_bind_channels(animations[0], scene, 0)))
                    {
                        debug_report_error(351, g_camppolygonmanager_cpp_name, 0x57, 0, 0, 0, 0);
                        debug_show_errors(0);
                    }

                    lib_animation_apply_frame(animations[0], 0.0f, 0);
                    animation_length = animations[0]->length;
                    break;
                case 1:
                    if (!static_cast<u8>(lib_animation_bind_channels(animations[1], scene, 0)))
                    {
                        debug_report_error(357, g_camppolygonmanager_cpp_name, 0x57, 0, 0, 0, 0);
                        debug_show_errors(0);
                    }

                    break;
                case 2:
                    if (!static_cast<u8>(lib_animation_bind_channels(animations[2], linked_scene, 0)))
                    {
                        debug_report_error(361, g_camppolygonmanager_cpp_name, 0x57, 0, 0, 0, 0);
                        debug_show_errors(0);
                    }

                    lib_animation_apply_frame(animations[2], 0.0f, 0);

                    if (animation_length < animations[2]->length)
                    {
                        animation_length = animations[2]->length;
                    }

                    break;
                case 3:
                    if (!static_cast<u8>(lib_animation_bind_channels(animations[3], linked_scene, 0)))
                    {
                        debug_report_error(368, g_camppolygonmanager_cpp_name, 0x57, 0, 0, 0, 0);
                        debug_show_errors(0);
                    }

                    break;
            }
        }
    }

    animation_frame = 0.0f;
    animation_set = 0;
    return 1;
}

/**
 * @brief Decode the next block of the window's loaded model resources.
 */
void FieldStatusModelWindow::decode_next_block()
{
    FieldModelRequests* requests = (FieldModelRequests*)this;

    switch (decode_stage)
    {
        case 0:
            switch (decode_block)
            {
                case 0:
                    scene_data = resident_allocate_decode_buffer(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, 0, 1);

                    if (!scene_data)
                    {
                        status = MODEL_WINDOW_FAILED;
                        return;
                    }

                    resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, (void*)RESIDENT_ALIGN_RESOURCE(scene_data), 0);
                    decode_block++;
                    scene_count++;
                    break;
                case 1:
                    if (resident_find_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, 1))
                    {
                        animation_data[0] = resident_allocate_decode_buffer(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, 1, 1);

                        if (!animation_data[0])
                        {
                            status = MODEL_WINDOW_FAILED;
                        }

                        resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, (void*)RESIDENT_ALIGN_RESOURCE(animation_data[0]), 1);
                        animation_count++;
                        decode_block++;
                        second_animations = 0;
                    }
                    else
                    {
                        decode_stage = 1;
                        decode_block = 0;
                    }

                    break;
                case 2:
                    if (resident_find_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, 2))
                    {
                        animation_data[1] = resident_allocate_decode_buffer(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, 2, 1);

                        if (!animation_data[1])
                        {
                            status = MODEL_WINDOW_FAILED;
                        }

                        resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, (void*)RESIDENT_ALIGN_RESOURCE(animation_data[1]), 2);
                        animation_count++;
                        second_animations = 0;
                    }

                    decode_stage = 1;
                    decode_block = 0;
                    break;
            }

            break;
        case 1:
            if (!requests->second_buffer_address)
            {
                status = MODEL_WINDOW_BUILDING;
                return;
            }

            switch (decode_block)
            {
                case 0:
                    linked_scene_data = resident_allocate_decode_buffer(g_resident_resource_decoder, (ResidentResourceHeader*)requests->second_buffer_address, 0, 1);

                    if (!linked_scene_data)
                    {
                        status = MODEL_WINDOW_FAILED;
                        return;
                    }

                    resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->second_buffer_address, (void*)RESIDENT_ALIGN_RESOURCE(linked_scene_data), 0);
                    decode_block++;
                    scene_count++;
                    break;
                case 1:
                case 2:
                case 3:
                case 4:
                    if (animation_count >= 4)
                    {
                        debug_report_error(252, g_camppolygonmanager_cpp_name, 0x57, 0, 0, 0, 0);
                        debug_show_errors(0);
                    }

                    if (resident_find_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->second_buffer_address, decode_block))
                    {
                        second_animations = 1;
                        animation_data[animation_count] = resident_allocate_decode_buffer(g_resident_resource_decoder, (ResidentResourceHeader*)requests->second_buffer_address, decode_block, 1);

                        if (!animation_data[animation_count])
                        {
                            status = MODEL_WINDOW_FAILED;
                            return;
                        }

                        resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->second_buffer_address, (void*)RESIDENT_ALIGN_RESOURCE(animation_data[animation_count]),
                                                       decode_block);
                        decode_block++;
                        animation_count++;
                    }
                    else
                    {
                        status = MODEL_WINDOW_BUILDING;
                    }

                    break;
                default:
                    status = MODEL_WINDOW_BUILDING;
                    break;
            }

            break;
    }
}

/** @brief Advance the model window: wait for and decode its resources, build and animate the model, or release it. */
void FieldStatusModelWindow::update()
{
    FieldModelRequests* requests = (FieldModelRequests*)this;

    switch (status)
    {
        case MODEL_WINDOW_IDLE:
            break;
        case MODEL_WINDOW_LOADING:
            if (requests->first_buffer_address
                && resident_find_resource_request(g_resource_queue, requests->first_key, requests->first_buffer_address, 0, -1, 0))
            {
                break;
            }

            if (requests->second_buffer_address
                && resident_find_resource_request(g_resource_queue, requests->second_key, requests->second_buffer_address, 0, -1, 0))
            {
                break;
            }

            decode_stage = 0;
            decode_block = 0;
            scene_count = 0;
            animation_count = 0;
            status = MODEL_WINDOW_DECODING;
        case MODEL_WINDOW_DECODING:
            decode_next_block();
            break;
        case MODEL_WINDOW_BUILDING:
            if (build_scenes())
            {
                status = MODEL_WINDOW_READY;
            }
            else
            {
                status = MODEL_WINDOW_RELEASING;
            }

            break;
        case MODEL_WINDOW_READY:
            if (animating)
            {
                advance_animation();
            }

            if (orbiting)
            {
                rotation += orbit[0] * g_frame_seconds;
                orbit_camera(orbit[1], orbit[2], rotation, orbit[3], orbit[4]);
            }

            break;
        case MODEL_WINDOW_RELEASING:
            release_model();

            if (display && display_attached && previous_display)
            {
                display_attached = 0;
                g_display_manager->current_display = previous_display;
                lib_object_detach_owner(display);
                display->destroy();
                display = 0;
            }

            status = MODEL_WINDOW_RELEASED;
            break;
        case MODEL_WINDOW_RELEASED:
            status = MODEL_WINDOW_IDLE;
            break;
        case MODEL_WINDOW_FAILED:
            delete[] scene_data;
            scene_data = 0;
            delete[] linked_scene_data;
            linked_scene_data = 0;
            delete[] animation_data[0];
            animation_data[0] = 0;
            delete[] animation_data[1];
            animation_data[1] = 0;
            delete[] animation_data[2];
            animation_data[2] = 0;
            delete[] animation_data[3];
            animation_data[3] = 0;
            delete (u8*)requests->first_buffer_address;
            requests->first_buffer_address = 0;
            delete (u8*)requests->second_buffer_address;
            requests->second_buffer_address = 0;
            status = MODEL_WINDOW_IDLE;
            break;
        case MODEL_WINDOW_CANCELLING:
            if (requests->first_buffer_address
                && resident_find_resource_request(g_resource_queue, requests->first_key, requests->first_buffer_address, 0, -1, 0))
            {
                break;
            }

            if (requests->second_buffer_address
                && resident_find_resource_request(g_resource_queue, requests->second_key, requests->second_buffer_address, 0, -1, 0))
            {
                break;
            }

            if (resident_update_resource_queue(g_resource_queue))
            {
                break;
            }

            if (g_resource_archive->read_busy)
            {
                break;
            }

            delete[] (u8*)requests->first_buffer_address;
            requests->first_buffer_address = 0;
            delete[] (u8*)requests->second_buffer_address;
            requests->second_buffer_address = 0;
            status = MODEL_WINDOW_IDLE;
            break;
    }
}

/** @brief Restore the previous display, release the auxiliary display, and delete the window. */
void FieldStatusModelWindow::release()
{
    if (status != MODEL_WINDOW_IDLE)
    {
        debug_report_error(88, g_camppolygonmanager_cpp_name, 0x57, 0, 0, 0, 0);
        debug_show_errors(0);
    }

    if (first_buffer_address)
    {
        debug_report_error(89, g_camppolygonmanager_cpp_name, 0x57, 0, 0, 0, 0);
        debug_show_errors(0);
    }

    if (second_buffer_address)
    {
        debug_report_error(90, g_camppolygonmanager_cpp_name, 0x57, 0, 0, 0, 0);
        debug_show_errors(0);
    }

    release_model();

    if (display && display_attached && previous_display)
    {
        display_attached = 0;
        g_display_manager->current_display = previous_display;
        lib_object_detach_owner(display);
        display->destroy();
        display = 0;
    }

    lib_object_detach_owner(this);
    delete this;
}

FieldStatusModelWindow::~FieldStatusModelWindow()
{
}

/** @brief Initialize window state, owned transform storage, and homogeneous vectors. */
FieldStatusModelWindow::FieldStatusModelWindow()
{
    status = MODEL_WINDOW_IDLE;
    first_buffer_address = 0;
    second_buffer_address = 0;
    scene_data = 0;
    linked_scene_data = 0;
    animation_data[0] = 0;
    animation_data[1] = 0;
    animation_data[2] = 0;
    animation_data[3] = 0;
    scene = 0;
    linked_scene = 0;
    animations[0] = 0;
    animations[1] = 0;
    animations[2] = 0;
    animations[3] = 0;
    previous_display = 0;
    second_animations = 0;
    root_transform = 0;
    animating = 0;
    display_attached = 0;
    orbiting = 0;
    display = 0;
    animation_length = 0;
    clear_vector(&model_position);
    model_position.w = 1.0f;
    clear_vector(&model_orientation);
    model_orientation.w = 1.0f;
}
