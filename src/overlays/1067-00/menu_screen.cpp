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
#include "overlays/1067-00/menu_runtime.h"

struct FieldMenuRuntimeView
{
    u8 unk00[4];
    s32 unk04;
    u8 unk08[4];
    void* unk0c;
};

extern FieldMenuRuntimeView* D_001B643C;

FieldDisplayModeRequest::~FieldDisplayModeRequest()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 9.
 */
s32 FieldDisplayModeRequest::get_default_list_kind()
{
    return 9;
}

/** @brief Queue the object for release instead of deleting it. */
void FieldDisplayModeRequest::release()
{
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Switch the menu display's mode, then release this request. */
void FieldDisplayModeRequest::update()
{
    set_display_mode(menu_display, mode);
    release();
}

/**
 * @brief Turn the display's video output on or off.
 * @param object Unused.
 * @param enabled Nonzero to show the picture.
 * @return False when there is no display.
 */
bool set_display_output(void* object, bool enabled)
{
    if (g_display == 0)
    {
        return false;
    }

    g_display->set_output(enabled, false);
    return true;
}

/**
 * @brief Enter or leave the display mode: mode 0 starts it and opens the menu runtime; mode 1 releases the display and
 * the screen text, reloads the field resources and points the runtime back at the script's character names.
 * @param object FieldMenuDisplay owner.
 * @param mode 0 to start, 1 to finish.
 */
void set_display_mode(void* object, u16 mode)
{
    FieldMenuDisplay* owner = static_cast<FieldMenuDisplay*>(object);

    switch (mode)
    {
    case 0:
        owner->mode_done = owner->enter_menu_display();

        if (owner->mode_done)
        {
            owner->menu_display_ready = 1;
        }

        static_cast<FieldMenuOwner*>(D_001B643C->unk0c)->fit_display();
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

        void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->resident_heap);
        rebuild_field_display(g_field_context_ref->context, 0, 0x7F000000);
        resident_exchange_allocation_heap(heap);
        owner->mode_done = 1;

        if (g_field_context_ref->context->script)
        {
            g_field_runtime->character_names =
                static_cast<FieldCharacterNames*>(reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script));
        }

        break;
    }
}

/**
 * @brief Clear the used VRAM to black, one 256x256 32-bit block per 0x40 pages, waiting for each upload.
 */
void FieldMenuDisplay::clear_vram()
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

void func_004DD310(LibCameraContext* display, s32 index, u8 red, u8 green, u8 blue, u8 alpha);

void func_004E02C0(LibCameraContext* display, float alpha);

s32 rebuild_screen_text(void* object, u16 mode);

extern LibCamera* g_scene_camera;
extern LibDebugListener* g_display_callbacks;

/**
 * @brief Replace the field display with a 640x224 one for the menu screen, then rebuild the texture cache, the field
 *        runtime, the scene camera's screen bounds and the screen text.
 * @return One on success, zero when the display cannot be created or the context has no character names.
 */
u8 FieldMenuDisplay::enter_menu_display()
{
    ResidentContext* context = g_field_context_ref->context;
    delete context->display;
    context->display = 0;
    this->display = new (0) LibCameraContext;

    if (!this->display)
    {
        return 0;
    }

    this->display->initialize(2);
    this->display->vram_base_page = 0;
    this->display->set_scale(1, 1.0f, 2.0f, -1);
    this->display->configure_screen(0, 1, 0, 0, 1, 0, 1, 1, 640, 224);
    this->display->configure_screen(1, 1, 0, 0, 1, 1, 0, 1, 640, 224);
    this->display->configure_screen(2, 0, 0, 0, 0, 0, 0, 0, 640, 224);
    this->display->configure_screen(3, 0, 0, 0, 0, 0, 0, 0, 640, 224);
    func_004DD310(this->display, 0, 0, 0, 0, 0x80);
    func_004DD310(this->display, 1, 0, 0, 0, 0x80);
    this->display->configure_buffers(GS_PSMCT32, 640, 224, GS_DEPTH_TEST_GEQUAL, GS_PSMZ24);
    this->display->configure_display(GS_PSMCT24, 640, 224);
    LibDisplayArea* area = &this->display->display_area;
    this->display->set_screen_view(0, 0, 0, area->width, area->height);
    this->display->set_screen_view(1, 0, 0, area->width, area->height);
    this->display->set_clear_color(0, 0, 0, 0x7F);
    func_004E02C0(this->display, 0.2f);
    this->display->refresh_scaled_packets();
    g_display = this->display;
    LibCameraContext* display = this->display;
    LibRenderer* renderer = static_cast<LibRenderer*>(g_renderer);
    renderer->set_display(display);
    g_display_manager->effect_display = this->display;
    g_display_callbacks->display = this->display;
    resident_input_attach_display(g_input_system, this->display, 1);
    lib_vram_reset(g_vram_allocator, this->display->vram_free_page);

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

    if (!g_field_context_ref->context->script)
    {
        return 0;
    }

    g_field_runtime->character_names =
        static_cast<FieldCharacterNames*>(reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script));
    s32 half_height = this->display->display_area.height / 2;
    s32 half_width = this->display->display_area.width / 2;
    LibCamera* camera = g_scene_camera;
    camera->screen_min.x = GS_COORDINATE_CENTRE - half_width;
    camera->screen_min.y = GS_COORDINATE_CENTRE - half_height;
    camera->screen_min.z = 100.0f;
    camera->screen_min.w = 1.0f;
    camera->screen_max.x = GS_COORDINATE_CENTRE + half_width;
    camera->screen_max.y = GS_COORDINATE_CENTRE + half_height;
    camera->screen_max.z = 1800.0f;
    camera->screen_max.w = 1.0f;
    g_scene_camera->pixel_aspect = (1.3333334f * (1.0714285f * (float)this->display->display_area.height)) /
                                   (float)this->display->display_area.width;
    g_scene_camera->set_depth_range(0xFFFF96, 0xFFFFFA);
    lib_set_color_fade_area(LibScreenRect(0, 0, 640, 224), 0xFFFFFA);
    func_004DC7F0(g_vram_allocator);

    if (g_display)
    {
        g_display->set_output(false, false);
    }

    clear_vram();

    for (; resident_input_wait_vblank(g_input_system, 0) == 0;)
    {
    }

    rebuild_screen_text(this, 0);
    return 1;
}

/** @brief Start without a font, with a 0x2000-quadword text packet. */
inline FieldPacketDrawer::FieldPacketDrawer() : shared_font(0), font_image(0), packet(new (0) FieldGsPacket(0x2000))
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
s32 rebuild_screen_text(void* object, u16 mode)
{
    switch (mode)
    {
    case 0:
        if (g_screen_text != 0)
        {
            release_screen_text();
        }

        {
            void* font = g_field_context_ref->context->archives->find_entry_data('SYS', 1, 0);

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
