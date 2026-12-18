#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/status_window.h"
#include "main/resource_queue.h"

/** @brief Advance the model window: wait for and decode its resources, build and animate the model, then release it. */
void FieldStatusModelWindow::update()
{
    FieldModelRequests* requests = (FieldModelRequests*)this;

    switch (status)
    {
        case 0:
            break;
        case 1:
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

            unk16 = 0;
            unk17 = 0;
            unk59 = 0;
            unk5a = 0;
            status = 2;
        case 2:
            decode_next_block(this);
            break;
        case 3:
            if (build_model_scenes(this))
            {
                status = 4;
            }
            else
            {
                status = 5;
            }

            break;
        case 4:
            if (unk5b)
            {
                advance_animation();
            }

            if (unk5c)
            {
                rotation += values[0] * g_frame_seconds;
                func_002FD2E0(this, values[1], values[2], rotation, values[3], values[4]);
            }

            break;
        case 5:
            release_model();

            if (display && display_attached && previous_display)
            {
                display_attached = 0;
                g_display_manager->current_display = previous_display;
                lib_object_detach_owner(display);
                display->destroy();
                display = 0;
            }

            status = 6;
            break;
        case 6:
            status = 0;
            break;
        case 7:
            delete[] unk24;
            unk24 = 0;
            delete[] unk28;
            unk28 = 0;
            delete[] unk2c[0];
            unk2c[0] = 0;
            delete[] unk2c[1];
            unk2c[1] = 0;
            delete[] unk2c[2];
            unk2c[2] = 0;
            delete[] unk2c[3];
            unk2c[3] = 0;
            delete (u8*)requests->first_buffer_address;
            requests->first_buffer_address = 0;
            delete (u8*)requests->second_buffer_address;
            requests->second_buffer_address = 0;
            status = 0;
            break;
        case 8:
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
            status = 0;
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
    status = 0;
    unk1c = 0;
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    unk2c[0] = 0;
    unk2c[1] = 0;
    unk2c[2] = 0;
    unk2c[3] = 0;
    unk3c = 0;
    unk40 = 0;
    unk44[0] = 0;
    unk44[1] = 0;
    unk44[2] = 0;
    unk44[3] = 0;
    previous_display = 0;
    unk58 = 0;
    unk54 = 0;
    unk5b = 0;
    display_attached = 0;
    unk5c = 0;
    display = 0;
    unk78 = 0;
    clear_vector(&unk80);
    unk80.w = 1.0f;
    clear_vector(&unk90);
    unk90.w = 1.0f;
}
