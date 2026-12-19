#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/shutdown_sequence.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/lib.h"
#include "overlays/lib/render_buffer.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/shadow_caster.h"
#include "main/packet.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "ee.h"
#include "overlays/lib/field_runtime.h"

/** @brief Destroy the shutdown sequence. */
FieldShutdownSequence::~FieldShutdownSequence()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 9.
 */
s32 FieldShutdownSequence::get_default_list_kind()
{
    return 9;
}

/** @brief Run the next stage, then request exit and remove the node after stage three. */
void FieldShutdownSequence::update()
{
    field_run_shutdown_stage(g_field_context_ref->context, stage);
    stage++;

    if (stage >= 4)
    {
        g_field_context_ref->context->exit_requested = 1;
        g_program_running = 0;
        lib_object_detach_owner(this);
        release();
    }
}

/**
 * @brief Test whether the disc notice is showing either of its notices.
 * @return True when either notice bit is set; false when both are clear or there is no disc notice.
 */
bool FieldDiscNoticeContext::field_is_disc_notice_shown()
{
    FieldDiscNoticeFlags* target = this->disc_notice;

    if (target == 0)
    {
        return false;
    }

    return target->first || target->second;
}

/** Object whose display context sizes the VRAM fill. */
struct FieldVramClearOwner
{
    /**
     * @brief Fill the used VRAM with one byte value, one 256x256 32-bit block per 0x40 pages, waiting for each upload.
     * @param value Byte to fill with.
     */
    void fill_vram(u8 value);

    u8 unk00[0xC];
    ResidentDisplayContext* display;
};

extern GsLoadImage g_vram_fill_image;

/**
 * @brief Fill the used VRAM with one byte value, one 256x256 32-bit block per 0x40 pages, waiting for each upload.
 * @param value Byte to fill with.
 */
void FieldVramClearOwner::fill_vram(u8 value)
{
    sceGsSyncPath(0, 0);
    ResidentDisplayContext* display = this->display;
    s32 half_height = display->viewport_height / 2;
    s32 half_width = display->viewport_width / 2;
    s32 size = (half_width + half_width) * (half_height + half_height) * 8 + 0x118000;
    u8* pixels = static_cast<u8*>(memalign(0x80, 0x40000));

    if (pixels)
    {
        memset_guess(pixels, value, 0x40000);
        s32 count = size / 0x40000 + 1;

        for (s32 i = 0; i < count; i++)
        {
            sceGsSetDefLoadImage(&g_vram_fill_image, (i * 0x10000) / 64, 4, 1, 0, 0, 0x100, 0x100);
            FlushCache(0);
            sceGsExecLoadImage(&g_vram_fill_image, pixels);
            sceGsSyncPath(0, 0);
        }

        lib_upload_default_palette();
        delete[] pixels;
    }
}

void func_004DD310(LibCameraContext* display, s32 index, u8 red, u8 green, u8 blue, u8 alpha);

extern LibCamera* g_scene_camera;
extern LibDebugListener* g_display_callbacks;

/**
 * @brief Rebuild the field display at 640x224, then the texture cache, the field runtime and the scene camera's
 *        screen bounds, and fill the VRAM.
 * @param context Resident context that keeps the display.
 * @param full_scale Nonzero for the full-height scale, the given clear colour and a smaller texture cache.
 * @param clear_color Clear colour as 0xAABBGGRR; its low byte also fills the VRAM.
 */
void rebuild_field_display(ResidentContext* context, s32 full_scale, u32 clear_color)
{
    delete context->display;
    context->display = 0;

    if (g_texture_cache != reinterpret_cast<LibTextureCache*>(EE_SCRATCHPAD))
    {
        ::operator delete(g_texture_cache);
    }

    g_texture_cache = 0;
    delete g_screen_text;
    g_screen_text = 0;
    func_00433AA0();
    context->display = new (0) LibCameraContext;
    context->display->initialize(2);
    context->display->vram_base_page = 0;

    if (full_scale)
    {
        context->display->set_scale(1, 1.0f, 2.0f, -1);
    }
    else
    {
        context->display->set_scale(1, 0.9f, 1.8f, -1);
    }

    context->display->configure_screen(0, 1, 0, 0, 1, 0, 1, 1, 640, 224);
    context->display->configure_screen(1, 1, 0, 0, 1, 1, 0, 1, 640, 224);
    context->display->configure_screen(2, 0, 0, 0, 0, 0, 0, 0, 640, 224);
    context->display->configure_screen(3, 0, 0, 0, 0, 0, 0, 0, 640, 224);

    if (full_scale)
    {
        u32 blue = (clear_color >> 16) & 0xFF;
        u32 green = (clear_color >> 8) & 0xFF;
        u32 red = clear_color & 0xFF;
        func_004DD310(context->display, 0, red, green, blue, 0x7F);
        func_004DD310(context->display, 1, red, green, blue, 0x7F);
    }
    else
    {
        func_004DD310(context->display, 0, 0, 0, 0, 0x7F);
        func_004DD310(context->display, 1, 0, 0, 0, 0x7F);
    }

    context->display->configure_buffers(GS_PSMCT32, 640, 224, GS_DEPTH_TEST_GEQUAL, GS_PSMZ24);
    context->display->configure_display(GS_PSMCT24, 640, 224);
    LibDisplayArea* area = &context->display->display_area;
    context->display->set_screen_view(0, 0, 0, area->width, area->height);
    context->display->set_screen_view(1, 0, 0, area->width, area->height);

    if (full_scale)
    {
        context->display->set_clear_color(clear_color, clear_color >> 8, clear_color >> 16, 0x7F);
    }
    else
    {
        context->display->set_clear_color(0, 0, 0, 0x7F);
    }

    context->display->refresh_scaled_packets();
    s32 size = full_scale ? 0x20000 : 0x3D000;
    g_display = context->display;
    LibCameraContext* display = context->display;
    LibRenderer* renderer = static_cast<LibRenderer*>(g_renderer);
    renderer->set_display(display);
    g_display_manager->effect_display = context->display;
    g_display_callbacks->display = context->display;
    resident_input_attach_display(g_input_system, context->display, 1);
    lib_vram_reset(g_vram_allocator, context->display->vram_free_page);
    g_texture_cache = new (0) LibTextureCache(size, 0x20);
    FieldDisplayScript* script = reinterpret_cast<FieldDisplayScript*>(context->script);

    if (script && static_cast<s32>(script->resource_slot) > 0)
    {
        lib_release_resource_slot(g_field_runtime, script->resource_slot);
        script->resource_slot = 0;
    }

    delete g_field_runtime;
    g_field_runtime = 0;
    g_field_runtime = new (0) FieldRuntime(640.0f, 480.0f, 0, 0, 1.8f);
    g_field_runtime->rate = g_frame_ticks;
    script = reinterpret_cast<FieldDisplayScript*>(context->script);

    if (script)
    {
        if (script->script_data && static_cast<s32>(script->resource_slot) <= 0)
        {
            u32 offset = static_cast<u32*>(script->script_data)[1];

            if (offset)
            {
                script->resource_slot = lib_load_resource_slot(g_field_runtime, static_cast<u8*>(script->script_data) + offset);
            }
            else if (script->use_fallback_resources && script->fallback_resources)
            {
                script->resource_slot = lib_load_resource_slot(g_field_runtime, script->fallback_resources);
            }
        }

        g_field_runtime->character_names =
            static_cast<FieldCharacterNames*>(reinterpret_cast<FieldDisplayScript*>(context->script));
    }

    g_display_manager->set_display_effect(context->display, false, true, false, 2, 0xFFFFFF);

    if (context->camera)
    {
        queue_named_camera_switch(context->camera, static_cast<u8*>(context->camera) + 0x35D, 0);
    }

    s32 half_height = context->display->display_area.height / 2;
    s32 half_width = context->display->display_area.width / 2;
    LibCamera* camera = g_scene_camera;
    camera->screen_min.x = GS_COORDINATE_CENTRE - half_width;
    camera->screen_min.y = GS_COORDINATE_CENTRE - half_height;
    camera->screen_min.z = 100.0f;
    camera->screen_min.w = 1.0f;
    camera->screen_max.x = GS_COORDINATE_CENTRE + half_width;
    camera->screen_max.y = GS_COORDINATE_CENTRE + half_height;
    camera->screen_max.z = 1800.0f;
    camera->screen_max.w = 1.0f;
    g_scene_camera->pixel_aspect = (1.3333334f * (1.0714285f * (float)context->display->display_area.height)) /
                                   (float)context->display->display_area.width;
    g_scene_camera->set_depth_range(0xFFFF96, 0xFFFFFA);
    lib_set_color_fade_area(LibScreenRect(0, 0, 640, 224), 0xFFFFFA);
    FieldVramClearOwner* owner = reinterpret_cast<FieldVramClearOwner*>(context);

    if (!full_scale)
    {
        owner->fill_vram(0);
    }
    else
    {
        owner->fill_vram(clear_color);
    }

    for (; resident_input_wait_vblank(g_input_system, 0) == 0;)
    {
    }
}
