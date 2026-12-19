#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/status_window.h"
#include "main/resource_queue.h"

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
            decode_next_block(this);
            break;
        case MODEL_WINDOW_BUILDING:
            if (build_model_scenes(this))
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
                orbit_model_camera(this, orbit[1], orbit[2], rotation, orbit[3], orbit[4]);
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
