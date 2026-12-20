#include "include_asm.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/tracks.h"
#include "clamp.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/particle_history.h"
#include "overlays/lib/row_fill.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/particle_grid.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "vu0.h"
#include "ee.h"
#include "overlays/lib/blend_transform.h"
#include "overlays/lib/model.h"
#include "main/resident_data.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/grid_emission.h"
#include "overlays/lib/particle_step_vu0.h"
#include "overlays/lib/dma_callbacks_inlines.h"
#include "overlays/lib/ripple_vu0.h"
#include "overlays/lib/env_map_vu0.h"
#include "overlays/lib/link_vu0.h"
#include "overlays/lib/uv_scroll_vu0.h"
#include "overlays/lib/color_tint_vu0.h"
#include "angle.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/render_buffer.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libdma_0012B2C8.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/image_header.h"
#include "overlays/lib/image_capture.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transform_inlines.h"
#include "main/system.h"
#include "main/utility.h"
#include "main/dma_queue.h"
#include "overlays/lib/model_packet.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/screen_strip_vu0.h"

/** @brief Leave the matrix uninitialized. */
inline LibModelPacketMatrix::LibModelPacketMatrix()
{
}

/** @brief Draw in bucket 8. */
void LibClass174570::set_default_draw_bucket()
{
    draw_bucket = 8;
}

/**
 * @brief Return a bounding sphere at the origin with a huge radius, so the object is never culled.
 * @return Bounding sphere; it lives on this function's stack.
 */
const LibVector4* LibClass174570::get_bounding_sphere()
{
    s32 stack[4];
    s32* result;
    stack[0] = 0;
    stack[3] = 0x7149F2CA;
    stack[1] = 0;
    result = stack;
    stack[2] = 0;
    return reinterpret_cast<const LibVector4*>(result);
}

LibClass174570::~LibClass174570()
{
}

/**
 * @brief Promote the effect display's pending packet to the ready one when the effect is on.
 * @param matrix Unused.
 * @param context Unused.
 */
void LibClass174570::build_packet(const void* matrix, void* context)
{
    if (manager->effect_enabled)
    {
        LibDisplay* display = manager->effect_display;
        display->ready_index = display->unk3CB0;
        display->ready_packets[display->unk3CB0] = display->unk3CA8[display->unk3CB0];
        display->unk3CA8[display->unk3CB0] = 0;
        display->ready_sizes[display->unk3CB0] = display->unk3C90[display->unk3CB0];
        packet_built = 1;
    }
    else
    {
        packet_built = 0;
    }
}

/** @brief Send the effect display's ready packet and finish this object's packet. */
void LibClass174570::render()
{
    manager->effect_display->send_ready_packet();
    lib_finish_packet(this);
}

s32 func_0044A5E0(void* object)
{
    return 14;
}

/**
 * @brief Read back an 8 by 8 depth block at each capture position, then ease the camera's focus depth towards the
 *        nearest-to-far depth found, through the inverse projection.
 */
void LibVramCaptureList::update()
{
    LibDisplayArea* area = &display->display_area;
    s32 width = display->display_area.width;

    for (s32 i = 0; i < capture_count; i++)
    {
        if (captures[i])
        {
            s32 x = (s32)((float)(area->width / 2) + positions[i].x - 4.0f);
            float center_y = (float)(area->height / 2) + positions[i].y;
            u32 zbuf = *reinterpret_cast<const u32*>(&display->buffers[0].environment.context1.depth_buffer);
            s32 y = (s32)(center_y - 4.0f);
            lib_image_capture_store(captures[i], strips[i], (zbuf & 0x1FF) << 5, width / 64, area->depth_format, x, y, 8, 8);
        }
    }

    if (recreated)
    {
        recreated = 0;
        return;
    }

    LibCamera* camera = static_cast<LibCamera*>(static_cast<LibDisplayManager*>(unk78)->current_display);

    if (camera == 0)
    {
        return;
    }

    LibMatrix44Value inverse = camera->projection_matrix;
    lib_invert_matrix(&inverse, &inverse);
    vu0_start_microprogram_1f0_vf5_vf8(&inverse);
    u32 farthest = 0;

    switch (area->depth_format)
    {
    case GS_PSMZ32:
        for (s32 i = 0; i < capture_count; i++)
        {
            u32* words = strips[i];

            for (s32 j = 0; j < LIB_CLASS_1745F0_STRIP_WORDS; j++)
            {
                if (farthest < words[j])
                {
                    farthest = words[j];
                }
            }
        }

        break;

    case GS_PSMZ24:
        for (s32 i = 0; i < capture_count; i++)
        {
            u8* bytes = reinterpret_cast<u8*>(strips[i]);

            for (s32 j = 0; j < LIB_CLASS_1745F0_STRIP_WORDS; j++)
            {
                u32 value = bytes[0] | bytes[1] << 8 | bytes[2] << 16;
                bytes += 3;

                if (farthest < value)
                {
                    farthest = value;
                }
            }
        }

        break;

    case GS_PSMZ16:
    case GS_PSMZ16S:
        for (s32 i = 0; i < capture_count; i++)
        {
            u16* halves = reinterpret_cast<u16*>(strips[i]);

            for (s32 j = 0; j < LIB_CLASS_1745F0_STRIP_WORDS; j++)
            {
                if (farthest < halves[j])
                {
                    farthest = halves[j];
                }
            }
        }

        break;
    }

    LibVector4 point;
    point.x = 0.0f;
    point.y = 0.0f;
    point.z = farthest;
    point.w = 1.0f;
    vu0_start_microprogram_vf5(&point);
    vu0_wait_microprogram();
    vu0_read_vf6(&point);

    if (!(point.z <= 50000.0f))
    {
        point.z = 500000.0f;
    }

    if (point.z < 0.0f)
    {
        point.z = 0.0f;
    }

    if (unk88)
    {
        unk88 = 0;

        if (point.z < 0.0f)
        {
            point.z = 0.0f;
        }

        focus = point.z;
        focus_velocity = 0.0f;
    }
    else
    {
        float difference;
        float distance;
        float speed;
        float velocity;

        velocity = focus_velocity;
        speed = ee_abs(velocity);
        difference = focus - point.z;
        distance = ee_abs(difference);

        if (distance < 2.0f * speed)
        {
            if (!(speed <= velocity))
            {
                if (!(velocity <= 0.0f))
                {
                    focus_velocity = velocity - focus_acceleration;
                }
                else
                {
                    focus_velocity = velocity + focus_acceleration;
                }
            }
        }
        else if (speed < 5000.0f)
        {
            if (!(focus <= point.z))
            {
                focus_velocity = velocity - focus_acceleration;
            }
            else if (focus < point.z)
            {
                focus_velocity = velocity + focus_acceleration;
            }
        }

        if (!(focus <= point.z))
        {
            focus = focus + 60.0f * (focus_velocity * g_frame_seconds);

            if (focus <= point.z)
            {
                focus = point.z;
                focus_velocity = 0.0f;
            }
        }
        else
        {
            focus = focus + 60.0f * (focus_velocity * g_frame_seconds);

            if (!(focus < point.z))
            {
                focus = point.z;
                focus_velocity = 0.0f;
            }
        }
    }

    camera->track_focus_distance = 0;
    camera->focus_distance = focus;
}

class LibDisplay;

/**
 * @brief Destroy the current captures and create new ones, registering each with the renderer.
 * @param count Captures to create.
 */
void LibVramCaptureList::set_capture_count(s32 count)
{
    capture_count = count;
    release_captures();

    for (s32 i = 0; i < count; i++)
    {
        captures[i] = new (0) LibImageCapture;

        if (captures[i])
        {
            ((LibUpdateList*)g_renderer)->append_node(captures[i], -1);
        }
    }

    recreated = 1;
}

/** @brief Destroy the captures, then queue the object for release. */
void LibVramCaptureList::destroy()
{
    release_captures();
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Destroy the captures, then the list object. */
LibVramCaptureList::~LibVramCaptureList()
{
    release_captures();
}

/**
 * @brief Set up the capture positions and one capture.
 * @param display Display the captures read from.
 * @param unk78 Object whose transform the update reads.
 */
LibVramCaptureList::LibVramCaptureList(LibDisplay* display, void* unk78)
{
    positions[0] = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    positions[1] = FieldVec4A(160.0f, 0.0f, 0.0f, 1.0f);
    positions[2] = FieldVec4A(-160.0f, 0.0f, 0.0f, 1.0f);
    positions[3] = FieldVec4A(80.0f, 0.0f, 0.0f, 1.0f);
    positions[4] = FieldVec4A(-80.0f, 0.0f, 0.0f, 1.0f);
    this->display = display;
    this->unk78 = unk78;
    unk88 = 1;
    recreated = 1;
    focus_acceleration = 10.0f;

    for (s32 i = 0; i < LIB_CLASS_1745F0_CAPTURE_COUNT; i++)
    {
        captures[i] = 0;

        for (s32 j = 0; j < LIB_CLASS_1745F0_STRIP_WORDS; j++)
        {
            strips[i][j] = 0;
        }
    }

    set_capture_count(1);
}

#pragma inline_depth(7)

// TODO: The resource widget's destructor inlines its base's, which other modules keep out of line, so the base
// destructor is only inline in this unit.
inline LibImageWidget::~LibImageWidget()
{
}
