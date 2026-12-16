#include "include_asm.h"
#include "main/resident_data.h"
#include "main/main.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/render_channels.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/camera_context.h"
#include "overlays/lib/lib.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/camera.h"
#include "gs.h"
#include "ee.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/menu_screen.h"

struct FieldGlobal643C
{
    u8 unk00[4];
    s32 unk04;
    u8 unk08[4];
    void* unk0c;
};

extern "C" FieldGlobal643C* D_001B643C;

FieldClass159A80::~FieldClass159A80()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 9.
 */
s32 FieldClass159A80::get_default_list_kind()
{
    return 9;
}

/** @brief Queue the object for release instead of deleting it. */
void FieldClass159A80::func_001DD7B0()
{
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Reset the attached object's mode, then release this object. */
void FieldClass159A80::update()
{
    func_002BC650(unk14, unk18);
    func_001DD7B0();
}

bool func_002BC610(void* object, bool enabled)
{
    if (g_display == 0)
    {
        return false;
    }

    g_display->set_output(enabled, false);
    return true;
}

extern "C" u8 func_002BC8B0(FieldClass159AA0* owner);

extern "C" void func_00262500(void* owner);

/**
 * @brief Enter or leave the display mode: mode 0 starts it and opens the menu runtime; mode 1 releases the display and
 * the screen text, reloads the field resources and points the runtime back at the script's character names.
 * @param object FieldClass159AA0 owner.
 * @param mode 0 to start, 1 to finish.
 */
void func_002BC650(void* object, u16 mode)
{
    FieldClass159AA0* owner = static_cast<FieldClass159AA0*>(object);

    switch (mode)
    {
    case 0:
        owner->unk08 = func_002BC8B0(owner);

        if (owner->unk08)
        {
            owner->unk09 = 1;
        }

        func_00262500(D_001B643C->unk0c);
        break;
    case 1:
        if (owner->display)
        {
            delete owner->display;
            owner->display = 0;
        }

        if (g_screen_text)
        {
            delete g_screen_text;
            g_screen_text = 0;
        }

        void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->unk70);
        func_002B0D80(g_field_context_ref->context, 0, 0x7F000000);
        resident_exchange_allocation_heap(heap);
        owner->unk08 = 1;

        if (g_field_context_ref->context->unk38)
        {
            g_field_runtime->character_names =
                static_cast<FieldCharacterNames*>(reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38));
        }

        break;
    }
}

/**
 * @brief Clear the used VRAM to black, one 256x256 32-bit block per 0x40 pages, waiting for each upload.
 * @param owner Unused.
 */
extern "C" void func_002BC790(FieldClass159AA0* owner)
{
    GsLoadImage image;

    sceGsSyncPath(0, 0);
    u8* pixels = new (0) u8[0x40080];

    if (pixels)
    {
        memset_guess(pixels, 0, 0x40000);
        s32 count = (g_display->vram_free_page >> 5) + 1;

        for (s32 i = 0; i < count; i++)
        {
            sceGsSetDefLoadImage(&image, (i * 0x10000) / 64, 4, 1, 0, 0, 0x100, 0x100);
            FlushCache(0);
            sceGsExecLoadImage(&image, pixels);
            sceGsSyncPath(0, 0);
        }

        if (pixels)
        {
            delete[] pixels;
        }

        FlushCache(0);
    }
}

extern "C" void func_004DD310(LibCameraContext* display, s32 index, u8 red, u8 green, u8 blue, u8 alpha);

extern "C" void func_004E02C0(LibCameraContext* display, float alpha);

extern "C" s32 func_002BCE60(void* object, u16 mode);

extern LibCamera* g_scene_camera;
extern LibDebugListener* g_display_callbacks;

/**
 * @brief Replace the field display with a 640x224 one for the menu screen, then rebuild the texture cache, the field
 *        runtime, the scene camera's screen bounds and the screen text.
 * @param owner Owner that keeps the display.
 * @return One on success, zero when the display cannot be created or the context has no character names.
 */
extern "C" u8 func_002BC8B0(FieldClass159AA0* owner)
{
    ResidentContext* context = g_field_context_ref->context;
    delete context->unk0c;
    context->unk0c = 0;
    owner->display = new (0) LibCameraContext;

    if (!owner->display)
    {
        return 0;
    }

    owner->display->initialize(2);
    owner->display->vram_base_page = 0;
    owner->display->set_scale(1, 1.0f, 2.0f, -1);
    owner->display->configure_screen(0, 1, 0, 0, 1, 0, 1, 1, 640, 224);
    owner->display->configure_screen(1, 1, 0, 0, 1, 1, 0, 1, 640, 224);
    owner->display->configure_screen(2, 0, 0, 0, 0, 0, 0, 0, 640, 224);
    owner->display->configure_screen(3, 0, 0, 0, 0, 0, 0, 0, 640, 224);
    func_004DD310(owner->display, 0, 0, 0, 0, 0x80);
    func_004DD310(owner->display, 1, 0, 0, 0, 0x80);
    owner->display->configure_buffers(GS_PSMCT32, 640, 224, GS_DEPTH_TEST_GEQUAL, GS_PSMZ24);
    owner->display->configure_display(GS_PSMCT24, 640, 224);
    LibDisplayArea* area = &owner->display->display_area;
    owner->display->set_screen_view(0, 0, 0, area->width, area->height);
    owner->display->set_screen_view(1, 0, 0, area->width, area->height);
    owner->display->set_clear_color(0, 0, 0, 0x7F);
    func_004E02C0(owner->display, 0.2f);
    owner->display->refresh_scaled_packets();
    g_display = owner->display;
    LibCameraContext* display = owner->display;
    LibRenderer* renderer = static_cast<LibRenderer*>(g_renderer);
    renderer->set_display(display);
    g_display_manager->effect_display = owner->display;
    g_display_callbacks->display = owner->display;
    resident_input_attach_display(g_input_system, owner->display, 1);
    lib_vram_reset(g_vram_allocator, owner->display->vram_free_page);

    if (g_texture_cache)
    {
        if (g_texture_cache != reinterpret_cast<LibTextureCache*>(EE_SCRATCHPAD))
        {
            ::operator delete(g_texture_cache);
        }

        g_texture_cache = 0;
    }

    g_texture_cache = new (0) LibTextureCache(0x26A00, 0x20);
    g_texture_cache->reset();

    if (g_field_runtime)
    {
        delete g_field_runtime;
        g_field_runtime = 0;
    }

    g_field_runtime = new (0) FieldRuntime(640.0f, 480.0f, 0, 0, 1.8f);
    g_field_runtime->rate = g_frame_ticks;

    if (!g_field_context_ref->context->unk38)
    {
        return 0;
    }

    g_field_runtime->character_names =
        static_cast<FieldCharacterNames*>(reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38));
    s32 half_height = owner->display->display_area.height / 2;
    s32 half_width = owner->display->display_area.width / 2;
    LibCamera* camera = g_scene_camera;
    camera->screen_min.x = GS_COORDINATE_CENTRE - half_width;
    camera->screen_min.y = GS_COORDINATE_CENTRE - half_height;
    camera->screen_min.z = 100.0f;
    camera->screen_min.w = 1.0f;
    camera->screen_max.x = GS_COORDINATE_CENTRE + half_width;
    camera->screen_max.y = GS_COORDINATE_CENTRE + half_height;
    camera->screen_max.z = 1800.0f;
    camera->screen_max.w = 1.0f;
    g_scene_camera->pixel_aspect = (1.3333334f * (1.0714285f * (float)owner->display->display_area.height)) /
                                   (float)owner->display->display_area.width;
    g_scene_camera->set_depth_range(0xFFFF96, 0xFFFFFA);
    lib_set_color_fade_area(LibScreenRect(0, 0, 640, 224), 0xFFFFFA);
    func_004DC7F0(g_vram_allocator);

    if (g_display)
    {
        g_display->set_output(false, false);
    }

    func_002BC790(owner);

    for (; resident_input_wait_vblank(g_input_system, 0) == 0;)
    {
    }

    func_002BCE60(owner, 0);
    return 1;
}

/** @brief Start without a font, with a 0x2000-quadword text packet. */
inline FieldPacketDrawer::FieldPacketDrawer() : shared_font(0), font_image(0), packet(new (0) FieldClass1525F0(0x2000))
{
    unk18 = 0;
    depth = 0xFFFF;
}

/** @brief Delete the screen text printer and clear the pointer when there is one. */
static inline void release_screen_text()
{
    if (g_screen_text != 0)
    {
        delete g_screen_text;
        g_screen_text = 0;
    }
}

/**
 * @brief Rebuild the screen text printer with the field's shared SYS font (mode 0); mode 1 does nothing.
 * @param object Unused.
 * @param mode Rebuild mode.
 * @return Always 1.
 */
extern "C" s32 func_002BCE60(void* object, u16 mode)
{
    switch (mode)
    {
    case 0:
        if (g_screen_text != 0)
        {
            release_screen_text();
        }

        {
            void* font = func_00201EA0(g_field_context_ref->context->unk2c, 0x535953, 1, 0);

            if (g_screen_text == 0)
            {
                g_screen_text = new (0) FieldPacketDrawer;
            }

            FieldPacketDrawer* text = g_screen_text;
            text->shared_font = 1;
            text->font_image = static_cast<u8*>(font);
            g_screen_text->depth = D_001B6694;
            g_screen_text->unk18 = 1;
            g_screen_text->load_font();
        }

        break;
    case 1:
        break;
    }

    return 1;
}
