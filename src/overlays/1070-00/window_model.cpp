#include "include_asm.h"
#include "overlays/1070-00/text_00315E30.h"
#include "overlays/1067-00/window_model.h"
#include "overlays/1067-00/object_slots.h"
#include "overlays/lib/object_registry.h"
#include "overlays/1067-00/credits.h"
#include "main/resident_data.h"
#include "sdk/main/libc_guess_00137290.h"
#include "main/archive.h"
#include "main/decode.h"
#include "main/resource_queue.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/workshop.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_script.h"
#include "overlays/1067-00/shop.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/game_state.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/status_window.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/1067-00/save_data.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/dma_queue.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transitions.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1070-00/debug_build.h"

extern const char D_344730[];

void func_0031A780(void* object, float first, float second, float third, float fourth, float fifth)
{
    u8* bytes = (u8*)object;
    bytes[0x5C] = 1;
    *(float*)(bytes + 0x64) = first;
    *(float*)(bytes + 0x68) = second;
    *(float*)(bytes + 0x6C) = third;
    *(float*)(bytes + 0x70) = fourth;
    *(float*)(bytes + 0x74) = fifth;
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
    display = new (646, D_344730) LibCamera(g_display);
    ((LibCamera*)display)->copy_camera((const LibCamera*)source);
    ((LibCamera*)display)->look_at_target = &look_at_target;
    rotation = 1.57f;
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
void func_0031A8C0(FieldStatusModelWindow* object, float distance, float pitch, float yaw, float side, float height)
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

s32 func_0031AA60(const FieldSignedHalfAt14* object)
{
    return object->unk14 == 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/window_model", func_0031AA70);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/window_model", func_0031ADE0);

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

static const u32 MODEL_REQUEST_TAG = 0x1357F;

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

    if (!resident_queue_resource_request(g_resource_queue, key, (void*)state->first_buffer_address, MODEL_REQUEST_TAG, 1, 0, 0, 0, 1))
    {
        delete[] (u8*)state->first_buffer_address;
        state->first_buffer_address = 0;
        return 0;
    }

    status = MODEL_WINDOW_LOADING;
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/window_model", func_0031B280);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/window_model", func_0031B6F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/window_model", update__22FieldStatusModelWindowFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/window_model", func_0031BD50);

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
