#include "include_asm.h"
#include "main/resident_data.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/1067-00/window_model.h"
#include "main/archive.h"
#include "main/decode.h"
#include "main/resource_queue.h"
#include "overlays/lib/animation_channels.h"

extern "C" void func_002FD1B0(FieldFloatState5C* object, float first, float second, float third, float fourth, float fifth)
{
    object->enabled = 1;
    object->values[0] = first;
    object->values[1] = second;
    object->values[2] = third;
    object->values[3] = fourth;
    object->values[4] = fifth;
}

/**
 * @brief Attach the window's auxiliary display to the resident display manager.
 * @param object Window containing the display.
 */
extern "C" void field_attach_model_display(FieldStatus14* object)
{
    g_display_manager->append_node(object->display, -1);
    g_display_manager->current_display = object->display;
    object->display_attached = 1;
}

extern "C" void field_replace_model_camera(FieldStatus14* object, void* attached)
{
    if (object->display != 0)
    {
        g_display_manager->current_display = object->previous_display;
        object->display->destroy();
        object->display = 0;
    }

    object->previous_display = g_display_manager->current_display;
    object->display = new (0) LibCamera(g_display);
    ((LibCamera*)object->display)->copy_camera((const LibCamera*)attached);
    ((LibCamera*)object->display)->look_at_target = &object->member;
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
extern "C" void func_002FD2E0(FieldStatus14* object, float distance, float pitch, float yaw, float side, float height)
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
        position.x = offset_x + (object->unk80.x + forward_x * distance);
        position.y = offset_y + (object->unk80.y + forward_y * distance);
        position.z = offset_z + (object->unk80.z + forward_z * distance);
        object->member.set_translation(offset_x, offset_y, offset_z);
        object->member.transform_dirty = 1;
        object->member.matrix_ready = 0;
        object->member.unk51 = 0;
        ((LibCamera*)object->display)->set_translation_vector(&position);
    }
}

extern "C" s32 func_002FD480(const FieldStatus14* object)
{
    return object->status == 0;
}

/**
 * @brief Apply the current animation set at a frame.
 * @param object Model window.
 * @param frame Frame to apply.
 */
static inline void apply_model_frame(FieldStatus14* object, float frame)
{
    if (object->unk44[object->unk2c0])
    {
        lib_animation_apply_frame(object->unk44[object->unk2c0], frame, 0);
    }

    if (object->unk44[object->unk2c0 + 2])
    {
        lib_animation_apply_frame(object->unk44[object->unk2c0 + 2], frame, 2);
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

    if (object->unk78 < 1e-6f)
    {
        return 1;
    }

    while (frame >= object->unk78)
    {
        frame -= object->unk78;
        looped = 1;
    }

    apply_model_frame(object, frame);
    return looped;
}

/**
 * @brief Advance the window's model animation; at the end of a loop switch to a random animation set.
 * @param object Model window.
 */
extern "C" void func_002FD490(FieldStatus14* object)
{
    if (play_model_frame(object, object->unk2c4 += g_frame_ticks))
    {
        play_model_frame(object, object->unk2c4 = func_002FD640(object, resident_random_below(2), 0.0f));
    }
}

/**
 * @brief Switch the window's model to one of its two animation sets.
 * @param object Model window.
 * @param index Animation set, zero or one.
 * @param blend Blend duration from the previous set, or zero to restart without blending.
 * @return Starting frame after the switch, or zero when nothing changed.
 */
extern "C" float func_002FD640(FieldStatus14* object, s32 index, float blend)
{
    if (index < 0 || index > 1)
    {
        return 0.0f;
    }

    if (!object->unk44[index])
    {
        return 0.0f;
    }

    s32 previous = object->unk2c0;
    object->unk2c0 = index;

    if (object->unk44[object->unk2c0])
    {
        object->unk44[object->unk2c0]->started = 0;
    }

    if (object->unk44[object->unk2c0 + 2])
    {
        object->unk44[object->unk2c0 + 2]->started = 0;
    }

    if (object->unk44[object->unk2c0])
    {
        object->unk78 = object->unk44[object->unk2c0]->unk64;
    }

    if (object->unk44[object->unk2c0 + 2] && object->unk78 < object->unk44[object->unk2c0 + 2]->unk64)
    {
        object->unk78 = object->unk44[object->unk2c0 + 2]->unk64;
    }

    if (object->unk2c0 == previous)
    {
        return 0.0f;
    }

    if (blend == 0.0f)
    {
        object->unk2c4 = 0.0f;
        return 0.0f;
    }

    if (object->unk44[object->unk2c0] && object->unk44[previous])
    {
        object->unk2c4 = func_004BDE00(object->unk44[object->unk2c0], object->unk3c, object->unk44[previous], blend);
    }

    if (object->unk44[object->unk2c0 + 2] && object->unk44[previous + 2])
    {
        func_004BDE00(object->unk44[object->unk2c0 + 2], object->unk40, object->unk44[previous + 2], blend);
    }

    return object->unk2c4;
}

/**
 * @brief Release the window's animations, resource buffers, model objects and allocations.
 * @param object Model window.
 */
extern "C" void func_002FD800(FieldStatus14* object)
{
    FieldModelRequests* requests = (FieldModelRequests*)object;

    for (s32 index = 0; index < 4; index++)
    {
        if (object->unk44[index])
        {
            object->unk44[index]->destroy();
            object->unk44[index] = 0;
        }
    }

    for (s32 index = 0; index < 4; index++)
    {
        if (object->unk2c[index])
        {
            delete[] object->unk2c[index];
            object->unk2c[index] = 0;
        }
    }

    if (object->unk3c)
    {
        object->unk3c->destroy();
        object->unk3c = 0;
    }

    if (object->unk24)
    {
        resident_queue_allocation_release(g_resident_release_queues, object->unk24);
        object->unk24 = 0;
    }

    if (object->unk40)
    {
        object->unk40->destroy();
        object->unk40 = 0;
    }

    if (object->unk28)
    {
        resident_queue_allocation_release(g_resident_release_queues, object->unk28);
        object->unk28 = 0;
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

    object->unk54 = 0;
}

/**
 * @brief Cancel pending model requests or restore and release an attached display.
 * @param object Model window containing the request state and auxiliary display.
 */
void field_cancel_model_request(FieldStatus14* object)
{
    FieldModelRequests* requests = (FieldModelRequests*)object;

    switch (object->status)
    {
        case 0:
        case 5:
            return;
        case 1:
            if (requests->first_buffer_address)
            {
                resident_cancel_resource_requests(g_resource_queue, requests->first_key, requests->first_buffer_address, 0, -1, 0);
            }

            if (requests->second_buffer_address)
            {
                resident_cancel_resource_requests(g_resource_queue, requests->second_key, requests->second_buffer_address, 0, -1, 0);
            }

            object->status = 8;
            return;
        case 2:
            object->status = 7;
            return;
        case 3:
        case 4:
            object->status = 5;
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
extern "C" s32 func_002FDA70(FieldStatus14* object, s32 first_key, s32 second_key)
{
    FieldModelRequests* state = (FieldModelRequests*)object;

    if (object->status != 0)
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

    if (!resident_queue_resource_request(g_resource_queue, first_key, (void*)state->first_buffer_address, 0x1357F, 1, 0, 0, 0, 1))
    {
        delete[] (u8*)state->first_buffer_address;
        state->first_buffer_address = 0;
        delete[] (u8*)state->second_buffer_address;
        state->second_buffer_address = 0;
        return 0;
    }

    if (!resident_queue_resource_request(g_resource_queue, second_key, (void*)state->second_buffer_address, 0x1357F, 1, 0, 0, 0, 1))
    {
        delete[] (u8*)state->second_buffer_address;
        state->second_buffer_address = 0;
        resident_cancel_resource_requests(g_resource_queue, first_key, state->first_buffer_address, 0, -1, 0);
        object->status = 8;
        return 0;
    }

    object->status = 1;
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

    if (object->status != 0)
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

    if (!resident_queue_resource_request(g_resource_queue, key, (void*)state->first_buffer_address, 0x1357F, 1, 0, 0, 0, 1))
    {
        delete[] (u8*)state->first_buffer_address;
        state->first_buffer_address = 0;
        return 0;
    }

    object->status = 1;
    return 1;
}

/**
 * @brief Build the window's model scenes and animations from the loaded resources.
 * @param object Model window whose resources finished loading.
 * @return One on success, or zero when an object couldn't be created.
 */
extern "C" s32 func_002FDCD0(FieldStatus14* object)
{
    FieldModelRequests* requests = (FieldModelRequests*)object;
    delete (u8*)requests->first_buffer_address;
    requests->first_buffer_address = 0;
    delete (u8*)requests->second_buffer_address;
    requests->second_buffer_address = 0;

    if (object->unk5a < 3 && object->unk58)
    {
        u8* swap = object->unk2c[2];
        object->unk2c[2] = object->unk2c[1];
        object->unk2c[1] = swap;
    }

    if (object->unk24)
    {
        object->unk3c = new (0) LibScene;

        if (!object->unk3c)
        {
            return 0;
        }

        lib_scene_use_data(object->unk3c, (u8*)RESIDENT_ALIGN_RESOURCE(object->unk24));
        FlushCache(0);
        lib_scene_build_objects(object->unk3c, g_display, g_update_list, g_light_list, g_display_manager, static_cast<LibRenderer*>(g_renderer), 0);
        static const char root_name[] = "Root";
        object->unk54 = static_cast<LibTransformOwner*>(lib_find_transform_entry(object->unk3c, root_name));
        object->unk54->set_translation_vector(&object->unk80);
        object->unk54->set_orientation(&object->unk90);
    }

    if (object->unk28 && object->unk3c)
    {
        object->unk40 = new (0) LibScene;

        if (!object->unk40)
        {
            return 0;
        }

        object->unk40->linked = object->unk3c;
        lib_scene_use_data(object->unk40, (u8*)RESIDENT_ALIGN_RESOURCE(object->unk28));
        FlushCache(0);
        lib_scene_build_objects(object->unk40, g_display, g_update_list, g_light_list, g_display_manager, static_cast<LibRenderer*>(g_renderer), 0);
    }

    for (s32 index = 0; index < 4; index++)
    {
        if (object->unk2c[index])
        {
            object->unk44[index] = new (0) LibAnimation;

            if (!object->unk44[index])
            {
                return 0;
            }

            object->unk44[index]->set_resource((void*)RESIDENT_ALIGN_RESOURCE(object->unk2c[index]));

            switch (index)
            {
                case 0:
                    lib_animation_bind_channels(object->unk44[0], object->unk3c, 0);
                    lib_animation_apply_frame(object->unk44[0], 0.0f, 0);
                    object->unk78 = object->unk44[0]->unk64;
                    break;
                case 1:
                    lib_animation_bind_channels(object->unk44[1], object->unk3c, 0);
                    break;
                case 2:
                    lib_animation_bind_channels(object->unk44[2], object->unk40, 0);
                    lib_animation_apply_frame(object->unk44[2], 0.0f, 0);

                    if (object->unk78 < object->unk44[2]->unk64)
                    {
                        object->unk78 = object->unk44[2]->unk64;
                    }

                    break;
                case 3:
                    lib_animation_bind_channels(object->unk44[3], object->unk40, 0);
                    break;
            }
        }
    }

    object->unk2c4 = 0.0f;
    object->unk2c0 = 0;
    return 1;
}

/**
 * @brief Decode the next block of the window's loaded model resources.
 * @param object Model window whose resources are being decoded.
 */
extern "C" void func_002FE020(FieldStatus14* object)
{
    FieldModelRequests* requests = (FieldModelRequests*)object;

    switch (object->unk16)
    {
        case 0:
            switch (object->unk17)
            {
                case 0:
                    object->unk24 = resident_allocate_decode_buffer(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, 0, 1);

                    if (!object->unk24)
                    {
                        object->status = 7;
                        return;
                    }

                    resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, (void*)RESIDENT_ALIGN_RESOURCE(object->unk24), 0);
                    object->unk17++;
                    object->unk59++;
                    break;
                case 1:
                    if (resident_find_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, 1))
                    {
                        object->unk2c[0] = resident_allocate_decode_buffer(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, 1, 1);

                        if (!object->unk2c[0])
                        {
                            object->status = 7;
                        }

                        resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, (void*)RESIDENT_ALIGN_RESOURCE(object->unk2c[0]), 1);
                        object->unk5a++;
                        object->unk17++;
                        object->unk58 = 0;
                    }
                    else
                    {
                        object->unk16 = 1;
                        object->unk17 = 0;
                    }

                    break;
                case 2:
                    if (resident_find_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, 2))
                    {
                        object->unk2c[1] = resident_allocate_decode_buffer(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, 2, 1);

                        if (!object->unk2c[1])
                        {
                            object->status = 7;
                        }

                        resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->first_buffer_address, (void*)RESIDENT_ALIGN_RESOURCE(object->unk2c[1]), 2);
                        object->unk5a++;
                        object->unk58 = 0;
                    }

                    object->unk16 = 1;
                    object->unk17 = 0;
                    break;
            }

            break;
        case 1:
            if (!requests->second_buffer_address)
            {
                object->status = 3;
                return;
            }

            switch (object->unk17)
            {
                case 0:
                    object->unk28 = resident_allocate_decode_buffer(g_resident_resource_decoder, (ResidentResourceHeader*)requests->second_buffer_address, 0, 1);

                    if (!object->unk28)
                    {
                        object->status = 7;
                        return;
                    }

                    resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->second_buffer_address, (void*)RESIDENT_ALIGN_RESOURCE(object->unk28), 0);
                    object->unk17++;
                    object->unk59++;
                    break;
                case 1:
                case 2:
                case 3:
                case 4:
                    if (resident_find_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->second_buffer_address, object->unk17))
                    {
                        object->unk58 = 1;
                        object->unk2c[object->unk5a] = resident_allocate_decode_buffer(g_resident_resource_decoder, (ResidentResourceHeader*)requests->second_buffer_address, object->unk17, 1);

                        if (!object->unk2c[object->unk5a])
                        {
                            object->status = 7;
                            return;
                        }

                        resident_decode_resource_block(g_resident_resource_decoder, (ResidentResourceHeader*)requests->second_buffer_address, (void*)RESIDENT_ALIGN_RESOURCE(object->unk2c[object->unk5a]),
                                                       object->unk17);
                        object->unk17++;
                        object->unk5a++;
                    }
                    else
                    {
                        object->status = 3;
                    }

                    break;
                default:
                    object->status = 3;
                    break;
            }

            break;
    }
}
