#include "include_asm.h"
#include "main/resident_data.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/1067-00/window_model.h"
#include "main/archive.h"
#include "main/decode.h"
#include "main/resource_queue.h"
#include "overlays/lib/animation_channels.h"

static const u32 MODEL_REQUEST_TAG = 0x1357F;

/**
 * @brief Start orbiting the preview camera around the window's model.
 * @param object Model window.
 * @param speed Orbit speed in radians per second.
 * @param distance Camera distance from the model.
 * @param pitch Vertical view angle.
 * @param side Sideways offset of the look-at point.
 * @param height Vertical offset of the look-at point.
 */
void start_model_orbit(FieldFloatState5C* object, float speed, float distance, float pitch, float side, float height)
{
    object->orbiting = 1;
    object->orbit[0] = speed;
    object->orbit[1] = distance;
    object->orbit[2] = pitch;
    object->orbit[3] = side;
    object->orbit[4] = height;
}

/**
 * @brief Attach the window's preview camera to the resident display manager.
 * @param object Model window containing the camera.
 */
void field_attach_model_display(FieldStatus14* object)
{
    g_display_manager->append_node(object->display, -1);
    g_display_manager->current_display = object->display;
    object->display_attached = 1;
}

/**
 * @brief Replace the model preview camera with a copy of the source camera.
 * @param object Model window containing the camera.
 * @param source Camera supplying the view and projection state.
 */
void field_replace_model_camera(FieldStatus14* object, void* source)
{
    if (object->display != 0)
    {
        g_display_manager->current_display = object->previous_display;
        object->display->destroy();
        object->display = 0;
    }

    object->previous_display = g_display_manager->current_display;
    object->display = new (0) LibCamera(g_display);
    ((LibCamera*)object->display)->copy_camera((const LibCamera*)source);
    ((LibCamera*)object->display)->look_at_target = &object->look_at_target;
    object->rotation = 1.57f;
}

/**
 * @brief Orbit the preview camera around the window's model and aim it at an offset point.
 * @param object Model window containing the camera and its look-at transform.
 * @param distance Distance from the model centre along the view direction.
 * @param pitch Vertical view angle, inverted before use.
 * @param yaw Horizontal view angle.
 * @param side Sideways offset of the look-at point.
 * @param height Vertical offset of the look-at point, inverted before use.
 */
void orbit_model_camera(FieldStatus14* object, float distance, float pitch, float yaw, float side, float height)
{
    if (object->display)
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
        position.x = offset_x + (object->model_position.x + forward_x * distance);
        position.y = offset_y + (object->model_position.y + forward_y * distance);
        position.z = offset_z + (object->model_position.z + forward_z * distance);
        object->look_at_target.set_translation(offset_x, offset_y, offset_z);
        object->look_at_target.transform_dirty = 1;
        object->look_at_target.matrix_ready = 0;
        object->look_at_target.unk51 = 0;
        ((LibCamera*)object->display)->set_translation_vector(&position);
    }
}

/**
 * @brief Return whether the model window is idle.
 * @param object Model window.
 * @return Nonzero when no model is loading, shown or being released.
 */
s32 is_model_idle(const FieldStatus14* object)
{
    return object->status == MODEL_WINDOW_IDLE;
}

/**
 * @brief Apply the current animation set at a frame.
 * @param object Model window.
 * @param frame Frame to apply.
 */
static inline void apply_model_frame(FieldStatus14* object, float frame)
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
static inline u8 play_model_frame(FieldStatus14* object, float frame)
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
        play_model_frame(this, animation_frame = switch_animation_set(resident_random_below(2), 0.0f));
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
        animation_length = animations[animation_set]->unk64;
    }

    if (animations[animation_set + 2] && animation_length < animations[animation_set + 2]->unk64)
    {
        animation_length = animations[animation_set + 2]->unk64;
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
        animation_frame = func_004BDE00(animations[animation_set], scene, animations[previous], blend);
    }

    if (animations[animation_set + 2] && animations[previous + 2])
    {
        func_004BDE00(animations[animation_set + 2], linked_scene, animations[previous + 2], blend);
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
        }
    }

    for (s32 index = 0; index < 4; index++)
    {
        if (animation_data[index])
        {
            delete[] animation_data[index];
            animation_data[index] = 0;
        }
    }

    if (scene)
    {
        scene->destroy();
        scene = 0;
    }

    if (scene_data)
    {
        resident_queue_allocation_release(g_resident_release_queues, scene_data);
        scene_data = 0;
    }

    if (linked_scene)
    {
        linked_scene->destroy();
        linked_scene = 0;
    }

    if (linked_scene_data)
    {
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
 * @param object Model window.
 */
void field_cancel_model_request(FieldStatus14* object)
{
    FieldModelRequests* requests = (FieldModelRequests*)object;

    switch (object->status)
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

            object->status = MODEL_WINDOW_CANCELLING;
            return;
        case MODEL_WINDOW_DECODING:
            object->status = MODEL_WINDOW_FAILED;
            return;
        case MODEL_WINDOW_BUILDING:
        case MODEL_WINDOW_READY:
            object->status = MODEL_WINDOW_RELEASING;
            return;
        default:
            if (object->display && object->display_attached && object->previous_display)
            {
                object->display_attached = 0;
                g_display_manager->current_display = object->previous_display;
                lib_object_detach_owner(object->display);
                object->display->destroy();
                object->display = 0;
            }

            return;
    }
}

/**
 * @brief Allocate aligned buffers and request two model resources for an idle window.
 * @param object Model window receiving the resources.
 * @param first_key Resident resource key of the first resource.
 * @param second_key Resident resource key of the second resource.
 * @return One when both requests are accepted, or zero when busy, an allocation fails or a submission fails.
 */
s32 field_request_model_resources(FieldStatus14* object, s32 first_key, s32 second_key)
{
    FieldModelRequests* state = (FieldModelRequests*)object;

    if (object->status != MODEL_WINDOW_IDLE)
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

    if (!resident_queue_resource_request(g_resource_queue, first_key, (void*)state->first_buffer_address, MODEL_REQUEST_TAG, 1, 0, 0, 0, 1))
    {
        delete[] (u8*)state->first_buffer_address;
        state->first_buffer_address = 0;
        delete[] (u8*)state->second_buffer_address;
        state->second_buffer_address = 0;
        return 0;
    }

    if (!resident_queue_resource_request(g_resource_queue, second_key, (void*)state->second_buffer_address, MODEL_REQUEST_TAG, 1, 0, 0, 0, 1))
    {
        delete[] (u8*)state->second_buffer_address;
        state->second_buffer_address = 0;
        resident_cancel_resource_requests(g_resource_queue, first_key, state->first_buffer_address, 0, -1, 0);
        object->status = MODEL_WINDOW_CANCELLING;
        return 0;
    }

    object->status = MODEL_WINDOW_LOADING;
    return 1;
}

/**
 * @brief Allocate an aligned byte buffer and request a model resource for an idle window.
 * @param object Model window receiving the resource.
 * @param key Resident resource key.
 * @return One when the request is accepted, or zero when busy, allocation fails or submission fails.
 */
s32 field_request_model_resource(FieldStatus14* object, s32 key)
{
    FieldModelRequests* state = (FieldModelRequests*)object;

    if (object->status != MODEL_WINDOW_IDLE)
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

    if (!resident_queue_resource_request(g_resource_queue, key, (void*)state->first_buffer_address, MODEL_REQUEST_TAG, 1, 0, 0, 0, 1))
    {
        delete[] (u8*)state->first_buffer_address;
        state->first_buffer_address = 0;
        return 0;
    }

    object->status = MODEL_WINDOW_LOADING;
    return 1;
}

/**
 * @brief Build the window's model scenes and animations from the loaded resources.
 * @param object Model window whose resources finished loading.
 * @return One on success, or zero when an object couldn't be created.
 */
s32 build_model_scenes(FieldStatus14* object)
{
    FieldModelRequests* requests = (FieldModelRequests*)object;
    delete (u8*)requests->first_buffer_address;
    requests->first_buffer_address = 0;
    delete (u8*)requests->second_buffer_address;
    requests->second_buffer_address = 0;

    if (object->animation_count < 3 && object->second_animations)
    {
        u8* swap = object->animation_data[2];
        object->animation_data[2] = object->animation_data[1];
        object->animation_data[1] = swap;
    }

    if (object->scene_data)
    {
        object->scene = new (0) LibScene;

        if (!object->scene)
        {
            return 0;
        }

        lib_scene_use_data(object->scene, (u8*)RESIDENT_ALIGN_RESOURCE(object->scene_data));
        FlushCache(0);
        lib_scene_build_objects(object->scene, g_display, g_update_list, g_light_list, g_display_manager, static_cast<LibRenderer*>(g_renderer), 0);
        static const char root_name[] = "Root";
        object->root_transform = static_cast<LibTransformOwner*>(lib_find_transform_entry(object->scene, root_name));
        object->root_transform->set_translation_vector(&object->model_position);
        object->root_transform->set_orientation(&object->model_orientation);
    }

    if (object->linked_scene_data && object->scene)
    {
        object->linked_scene = new (0) LibScene;

        if (!object->linked_scene)
        {
            return 0;
        }

        object->linked_scene->linked = object->scene;
        lib_scene_use_data(object->linked_scene, (u8*)RESIDENT_ALIGN_RESOURCE(object->linked_scene_data));
        FlushCache(0);
        lib_scene_build_objects(object->linked_scene, g_display, g_update_list, g_light_list, g_display_manager, static_cast<LibRenderer*>(g_renderer), 0);
    }

    for (s32 index = 0; index < 4; index++)
    {
        if (object->animation_data[index])
        {
            object->animations[index] = new (0) LibAnimation;

            if (!object->animations[index])
            {
                return 0;
            }

            object->animations[index]->set_resource((void*)RESIDENT_ALIGN_RESOURCE(object->animation_data[index]));

            switch (index)
            {
                case 0:
                    lib_animation_bind_channels(object->animations[0], object->scene, 0);
                    lib_animation_apply_frame(object->animations[0], 0.0f, 0);
                    object->animation_length = object->animations[0]->unk64;
                    break;
                case 1:
                    lib_animation_bind_channels(object->animations[1], object->scene, 0);
                    break;
                case 2:
                    lib_animation_bind_channels(object->animations[2], object->linked_scene, 0);
                    lib_animation_apply_frame(object->animations[2], 0.0f, 0);

                    if (object->animation_length < object->animations[2]->unk64)
                    {
                        object->animation_length = object->animations[2]->unk64;
                    }

                    break;
                case 3:
                    lib_animation_bind_channels(object->animations[3], object->linked_scene, 0);
                    break;
            }
        }
    }

    object->animation_frame = 0.0f;
    object->animation_set = 0;
    return 1;
}

/**
 * @brief Decode the next block of the window's loaded model resources.
 * @param object Model window whose resources are being decoded.
 */
void decode_next_block(FieldStatus14* object)
{
    FieldModelRequests* requests = (FieldModelRequests*)object;

    switch (object->decode_stage)
    {
        case 0:
            switch (object->decode_block)
            {
                case 0:
                    object->scene_data = resident_allocate_decode_buffer(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, 0, 1);

                    if (!object->scene_data)
                    {
                        object->status = MODEL_WINDOW_FAILED;
                        return;
                    }

                    resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, (void*)RESIDENT_ALIGN_RESOURCE(object->scene_data), 0);
                    object->decode_block++;
                    object->scene_count++;
                    break;
                case 1:
                    if (resident_find_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, 1))
                    {
                        object->animation_data[0] = resident_allocate_decode_buffer(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, 1, 1);

                        if (!object->animation_data[0])
                        {
                            object->status = MODEL_WINDOW_FAILED;
                        }

                        resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, (void*)RESIDENT_ALIGN_RESOURCE(object->animation_data[0]), 1);
                        object->animation_count++;
                        object->decode_block++;
                        object->second_animations = 0;
                    }
                    else
                    {
                        object->decode_stage = 1;
                        object->decode_block = 0;
                    }

                    break;
                case 2:
                    if (resident_find_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, 2))
                    {
                        object->animation_data[1] = resident_allocate_decode_buffer(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, 2, 1);

                        if (!object->animation_data[1])
                        {
                            object->status = MODEL_WINDOW_FAILED;
                        }

                        resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, (void*)RESIDENT_ALIGN_RESOURCE(object->animation_data[1]), 2);
                        object->animation_count++;
                        object->second_animations = 0;
                    }

                    object->decode_stage = 1;
                    object->decode_block = 0;
                    break;
            }

            break;
        case 1:
            if (!requests->second_buffer_address)
            {
                object->status = MODEL_WINDOW_BUILDING;
                return;
            }

            switch (object->decode_block)
            {
                case 0:
                    object->linked_scene_data = resident_allocate_decode_buffer(g_resident_resource_decoder, (ResidentResourceHeader*)requests->second_buffer_address, 0, 1);

                    if (!object->linked_scene_data)
                    {
                        object->status = MODEL_WINDOW_FAILED;
                        return;
                    }

                    resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->second_buffer_address, (void*)RESIDENT_ALIGN_RESOURCE(object->linked_scene_data), 0);
                    object->decode_block++;
                    object->scene_count++;
                    break;
                case 1:
                case 2:
                case 3:
                case 4:
                    if (resident_find_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->second_buffer_address, object->decode_block))
                    {
                        object->second_animations = 1;
                        object->animation_data[object->animation_count] = resident_allocate_decode_buffer(g_resident_resource_decoder, (ResidentResourceHeader*)requests->second_buffer_address, object->decode_block, 1);

                        if (!object->animation_data[object->animation_count])
                        {
                            object->status = MODEL_WINDOW_FAILED;
                            return;
                        }

                        resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->second_buffer_address, (void*)RESIDENT_ALIGN_RESOURCE(object->animation_data[object->animation_count]),
                                                       object->decode_block);
                        object->decode_block++;
                        object->animation_count++;
                    }
                    else
                    {
                        object->status = MODEL_WINDOW_BUILDING;
                    }

                    break;
                default:
                    object->status = MODEL_WINDOW_BUILDING;
                    break;
            }

            break;
    }
}
