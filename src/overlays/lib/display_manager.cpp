#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_00137290.h"
#include "main/heap.h"
#include "main/dma_queue.h"
#include "overlays/lib/semaphore.h"
#include "sdk/main/libdma_0012B2C8.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "sdk/main/libkernl_00121940.h"
#include "main/stream_thread.h"
#include "overlays/lib/image_capture.h"
#include "overlays/lib/palette_blend_channel.h"
#include "overlays/lib/occluder.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/matrix_vu0.h"
#include "vu0.h"
#include "overlays/lib/cull_vu0.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/direction_vu0.h"
#include "overlays/lib/quaternion_inlines.h"
#include "ee.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "clamp.h"
#include "main/resident_data.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "include_asm.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/render_channel.h"
#include "overlays/lib/model.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/palette_blend_vu0.h"
#include "overlays/lib/display_manager_inlines.h"

// TODO: The renderer's destructor inlines this member's destructor, so it's inline here; its out-of-line copy still
// comes from the vtable.
/** @brief Destroy the list. */
inline LibClass178B30::~LibClass178B30()
{
}

// TODO: The target unrolls the recursion eight calls deep and calls the node count getter's out-of-line copy (kept
// in text_0046AE20) at the last level, so the getter is inline in this unit and auto inlining runs at depth eight.
#pragma push
#pragma auto_inline on
#pragma inline_depth(8)

/**
 * @brief Return how many nodes the list holds.
 * @return Node count.
 */
inline u32 LibListReceiver::get_node_count() const
{
    return node_count;
}
#pragma pop

/** @brief Destroy the list receiver and its sentinel. */
inline LibListReceiver::~LibListReceiver()
{
}

/**
 * @brief Return the list kind.
 * @return Eight.
 */
s32 LibClass178F30::get_default_list_kind()
{
    return 8;
}

/**
 * @brief Turn the display's effect on or off and pick its level.
 * @param display Display the effect applies to.
 * @param enabled Nonzero to turn the effect on.
 * @param first_flag Passed to the display unchanged.
 * @param second_flag Passed to the display and kept here.
 * @param level Effect level; it picks the two scales passed to the display.
 * @param mask Passed to the display unchanged.
 */
void LibDisplayManager::set_display_effect(LibCameraContext* display, bool enabled, bool first_flag, bool second_flag, s32 level, u32 mask)
{
    float first_scale;
    float second_scale;

    effect_enabled = enabled;

    if (effect_enabled)
    {
        if (level == 1)
        {
            first_scale = 1.0f;
            second_scale = 1.0f;
        }
        else if (level == 2)
        {
            first_scale = 0.5f;
            second_scale = 2.0f;
        }
        else if (level == 3)
        {
            first_scale = 0.2f;
            second_scale = 4.0f;
        }
        else if (level < 9)
        {
            first_scale = 0.15f;
            second_scale = 6.0f;
        }
        else
        {
            first_scale = 0.1f;
            second_scale = 12.0f;
        }

        effect_display = display;
        unk96 = second_flag;
        effect_level = level;
        func_004DCDE0(display, true, first_flag, second_flag, level, mask, first_scale, second_scale);
        func_004DE500(display);
    }
    else
    {
        effect_display = 0;
    }
}

/** @brief Run LibCamera::func_004E1E70 on the current camera, if there is one. */
void LibDisplayManager::func_004DB0F0()
{
    if (current_display != 0)
    {
        static_cast<LibCamera*>(current_display)->func_004E1E70();
    }
}

/** @brief Queue the current camera, if there is one, for VIF1 DMA. */
void LibDisplayManager::submit_camera()
{
    if (current_display != 0)
    {
        static_cast<LibCamera*>(current_display)->enqueue_submission();
    }
}

/** @brief Set unk94 and write the current camera's matrices, if there is one. */
void LibDisplayManager::prepare_camera()
{
    unk94 = 1;

    if (current_display != 0)
    {
        static_cast<LibCamera*>(current_display)->func_004E2120();
    }
}

/**
 * @brief Update the nodes and, with the depth effect on, project each level's far and near distances through the
 *        current camera into the effect display's depths, then rebuild its effect packets.
 */
void LibClass178F30::update()
{
    s32 i;

    unk94 = 0;
    update_nodes();

    if (effect_enabled)
    {
        LibCamera* camera = static_cast<LibCamera*>(current_display);
        float half_width = (camera->screen_max.x - camera->screen_min.x) / 2.0f;
        float distance = half_width / func_00141EC0(0.34906584f);
        float scale = camera->unk244 / distance;
        float step = 200.0f * (camera->unk24c * (camera->unk24c * (scale * (scale * (distance * distance / (camera->projection_distance * camera->projection_distance))))));
        vu0_start_microprogram_1f0_vf5_vf8(&camera->projection_matrix);
        s32 level = effect_level;

        for (i = 0; i < level; i++)
        {
            FieldVec4A far_point(0.0f, 0.0f, camera->unk244 + step * (1.0f + i), 1.0f);

            if (!(far_point.z <= camera->screen_max.z))
            {
                far_point.z = camera->screen_max.z;
            }

            vu0_start_microprogram_vf5(&far_point);
            vu0_wait_microprogram();
            vu0_read_vf6(&far_point);
            effect_display->set_effect_first_depth(i, (s32)far_point.z);

            if (unk96)
            {
                FieldVec4A near_point(0.0f, 0.0f, camera->unk244 - 0.2f * step * (1.0f + i), 1.0f);

                if (near_point.z < 10.0f)
                {
                    near_point.z = 10.0f;
                }

                vu0_start_microprogram_vf5(&near_point);
                vu0_wait_microprogram();
                vu0_read_vf6(&near_point);
                effect_display->set_effect_second_depth(i, (s32)near_point.z);
            }
        }

        func_004DE500(effect_display);
    }
}
void func_004DCDE0(LibCameraContext* display, bool enabled, bool first_flag, bool second_flag, s32 level, u32 mask, float first_scale, float second_scale);
