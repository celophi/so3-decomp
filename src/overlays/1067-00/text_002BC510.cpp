#include "include_asm.h"
#include "main/resident_data.h"
#include "main/main.h"
#include "overlays/1067-00/text_00200710.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/1067-00/text_002BC510.h"
#include "overlays/1067-00/text_002AE9E0.h"
#include "overlays/1067-00/hp_mp_gauge.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/disc_effects.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/1067-00/text_0020E4B0.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/camera_context.h"
#include "overlays/lib/lib.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/experience_table.h"
#include "overlays/lib/display_manager.h"
#include "gs.h"
#include "ee.h"

struct FieldGlobal643C
{
    u8 unk00[4];
    s32 unk04;
    u8 unk08[4];
    void* unk0c;
};

extern "C" FieldGlobal643C* D_001B643C;


extern "C" void func_44B210(void* object);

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

/** @brief Delete the display. */
FieldClass159AA0::~FieldClass159AA0()
{
    if (display)
    {
        delete display;
        display = 0;
    }
}

/** @brief Start with no display and every state clear. */
FieldClass159AA0::FieldClass159AA0()
{
    display = 0;
    unk04 = 0;
    unk08 = 0;
    unk09 = 0;
    unk0c = 0;
}

/**
 * @brief Clip the drawing to a rectangle.
 * @param x Left edge.
 * @param y Top edge.
 * @param width Rectangle width.
 * @param height Rectangle height.
 */
void FieldClass159B50::set_scissor(s32 x, s32 y, s32 width, s32 height)
{
    scissor_enabled = 1;
    scissor_x = x;
    scissor_y = y;
    scissor_width = width;
    scissor_height = height;
}

/**
 * @brief Finish the transform's packet.
 * @param value Notification value; unused.
 */
void FieldClass159AB0::on_packet_complete(u32 value)
{
    lib_finish_packet(this);
}

/** @brief Mark the window pending and submit its packet for DMA notification. */
void FieldClass159AB0::render()
{
    dma_pending = 1;

    if (FieldClass159B50::unk08 != 0)
    {
        resident_packet_submit(FieldClass159B50::unk08, static_cast<LibDmaCallbacks*>(this));
    }
}

/**
 * @brief Update the transform while open; when its geometry is dirty, move it in front of its container.
 * @param first Nonzero to update.
 * @param second Nonzero marks the geometry dirty.
 * @param third Unused.
 */
void FieldClass159AB0::func_0044B100(bool first, bool second, bool third)
{
    if (closed)
    {
        return;
    }

    unk63 = 0;

    if (!first)
    {
        return;
    }

    if (second)
    {
        geometry_dirty = 1;
    }

    if (geometry_dirty)
    {
        unk00 = 0xFFFFFE - (unk04->unka0 << 4);
        func_002BC4F0(0, unk00, 128.0f);
    }

    unk63 = 1;
}

/**
 * @brief Initialize the transform at the origin with its codes and depth.
 * @param code Transform code.
 * @param first First transform value.
 * @param second Second transform value.
 * @param x Unused first coordinate.
 * @param y Unused second coordinate.
 * @param z Third coordinate.
 * @return One.
 */
s32 FieldClass159AB0::func_002BD190(s32 code, u32 first, u32 second, float x, float y, float z)
{
    type_id = 0x6002;
    translation.x = 0.0f;
    translation.y = 0.0f;
    translation.z = 0.0f;
    translation.w = 1.0f;
    set_codes_and_z(code, first, z, second, 0);
    unkb4 = 0;
    unkb8 = 0;
    return 1;
}

/** @brief Mark the transform closed, then queue it for release. */
void FieldClass159AB0::destroy()
{
    closed = 1;
    func_44B210(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

// TODO: FieldClass159AB0's destructor inlines this one, yet it still has an out-of-line copy here, so it's only
// inline in this unit.
inline FieldClass159B50::~FieldClass159B50()
{
}

/** @brief Destroy the packet drawer and the transform. */
FieldClass159AB0::~FieldClass159AB0()
{
}

/** @brief Start open, with the packet drawer cleared. */
FieldClass159AB0::FieldClass159AB0()
{
    closed = 0;
}

#define GAUGE_RESERVED_QUADWORDS 33
#define GAUGE_PRIM 0x24C
#define GAUGE_SHADOW_COLOR 0x70101010
#define GAUGE_EMPTY_COLOR 0x80082550

extern const u32 D_30E9C8[];
extern const u32 D_30E9E0[][4];

/** One corner of a gauge's filled part: RGBAQ, then XYZ2. */
struct FieldGaugeVertex
{
    u32 rgba;
    u32 q;
    u64 position;
};

/** Packed GIF tag, PRIM and four coloured vertices drawing a gauge's filled part, padded to whole quadwords. */
struct FieldGaugeBarPacket
{
    GsGifTag tag;
    u64 prim;
    FieldGaugeVertex vertices[4];
    u64 padding;
};

/** One gauge's drawing data: the shadow, edge and empty strips, then the filled part. */
struct FieldGaugePacket
{
    ResidentRectanglePacket strips[3];
    FieldGaugeBarPacket bar;
};

/**
 * @brief Build an XYZ2 register value.
 * @param x Horizontal GS coordinate.
 * @param y Vertical GS coordinate.
 * @param z_bits Depth, already shifted into place.
 * @return Packed XYZ2 value.
 */
static inline u64 field_gauge_xyz(s32 x, s32 y, u64 z_bits)
{
    return z_bits | ((s64)x | (s64)y << 16);
}

#pragma push
#pragma optimization_level 4
// TODO: Only matches at optimization level 4; I don't know what the rest of the file does differently.
/** @brief Draw the character's HP, MP and level progress gauges into the packet. */
void FieldClass159B50::func_002BD370()
{
    LibExperienceTable* table = new (0) LibExperienceTable;
    ResidentPacket* packet = unk08;

    if (packet == 0)
    {
        return;
    }

    u64 z_bits;
    float last_y = 0.0f;
    float last_x = 0.0f;

    for (s32 row = 0; row < 3; row++)
    {
        s32 x = (s32)(origin.x + unk04->translation.x);
        s32 y = (s32)(unk04->translation.y + (origin.y + row_spacing * row));
        s32 depth = unk00 + 4;
        s32 width = row == 2 ? 0x72 : 0x84;

        if (row == 1)
        {
            last_x = x;
            last_y = y;
        }

        if (row == 2)
        {
            width = 100;
            x = (s32)(last_x - 140.0f);
            y = (s32)last_y;
        }

        FieldRuntime* runtime = g_field_runtime;
        float scale_x = runtime->screen_scale_x;
        float scale_y = runtime->screen_scale_y;
        float offset_x = runtime->screen_offset_x;
        float offset_y = runtime->screen_offset_y;
        s32 x0 = (s32)(offset_x + x * scale_x);
        s32 top = (s32)(offset_y + y * scale_y);
        s32 x1 = (s32)(offset_x + scale_x * (x + width));
        s32 x2 = (s32)(offset_x + (x - 6) * scale_x);
        s32 bottom = (s32)(offset_y + scale_y * (y + 6));
        FieldGaugePacket* data = reinterpret_cast<FieldGaugePacket*>(resident_packet_reserve(packet, GAUGE_RESERVED_QUADWORDS));
        z_bits = (u64)depth << 32;
        ResidentRectanglePacket* strip = &data->strips[0];
        strip->tag.tag = GIF_TAG_NREG(6) | GIF_TAG_FLG_REGLIST | 1;
        strip->tag.registers = 0;
        strip->tag.fields.register0 = GIF_REGISTER_PRIM;
        strip->tag.fields.register1 = GIF_REGISTER_RGBAQ;
        strip->tag.fields.register2 = GIF_REGISTER_XYZ2;
        strip->tag.fields.register3 = GIF_REGISTER_XYZ2;
        strip->tag.fields.register4 = GIF_REGISTER_XYZ2;
        strip->tag.fields.register5 = GIF_REGISTER_XYZ2;
        strip->prim = GAUGE_PRIM;
        strip->rgba = GAUGE_SHADOW_COLOR;
        strip->vertices[0] = field_gauge_xyz(x0, top, z_bits);
        strip->vertices[1] = field_gauge_xyz(x1, top, z_bits);
        strip->vertices[2] = field_gauge_xyz(x2, bottom, z_bits);
        strip->vertices[3] = field_gauge_xyz((s32)(offset_x + scale_x * (x - 6 + width)), bottom, z_bits);

        strip = &data->strips[1];
        strip->tag.tag = GIF_TAG_NREG(6) | GIF_TAG_FLG_REGLIST | 1;
        strip->tag.registers = 0;
        strip->tag.fields.register0 = GIF_REGISTER_PRIM;
        strip->tag.fields.register1 = GIF_REGISTER_RGBAQ;
        strip->tag.fields.register2 = GIF_REGISTER_XYZ2;
        strip->tag.fields.register3 = GIF_REGISTER_XYZ2;
        strip->tag.fields.register4 = GIF_REGISTER_XYZ2;
        strip->tag.fields.register5 = GIF_REGISTER_XYZ2;
        strip->prim = GAUGE_PRIM;
        strip->rgba = D_30E9C8[row];
        strip->vertices[0] = field_gauge_xyz(x0, top, z_bits);
        strip->vertices[1] = field_gauge_xyz(x1, top, z_bits);
        strip->vertices[2] = field_gauge_xyz((s32)(offset_x + (x - 7) * scale_x), bottom, z_bits);
        strip->vertices[3] = field_gauge_xyz((s32)(offset_x + scale_x * (x - 7 + width)), bottom, z_bits);

        strip = &data->strips[2];
        strip->tag.tag = GIF_TAG_NREG(6) | GIF_TAG_FLG_REGLIST | 1;
        strip->tag.registers = 0;
        strip->tag.fields.register0 = GIF_REGISTER_PRIM;
        strip->tag.fields.register1 = GIF_REGISTER_RGBAQ;
        strip->tag.fields.register2 = GIF_REGISTER_XYZ2;
        strip->tag.fields.register3 = GIF_REGISTER_XYZ2;
        strip->tag.fields.register4 = GIF_REGISTER_XYZ2;
        strip->tag.fields.register5 = GIF_REGISTER_XYZ2;
        strip->prim = GAUGE_PRIM;
        strip->rgba = GAUGE_EMPTY_COLOR;
        strip->vertices[0] = field_gauge_xyz(x0, top, z_bits);
        strip->vertices[1] = field_gauge_xyz(x1, top, z_bits);
        strip->vertices[2] = field_gauge_xyz(x2, bottom, z_bits);
        strip->vertices[3] = field_gauge_xyz((s32)(offset_x + scale_x * (x - 6 + width)), bottom, z_bits);

        data->bar.tag.tag = GIF_TAG_NREG(10) | GIF_TAG_FLG_REGLIST | 1;
        data->bar.tag.registers = 0;
        data->bar.tag.fields.register0 = GIF_REGISTER_PRIM;
        data->bar.tag.fields.register1 = GIF_REGISTER_RGBAQ;
        data->bar.tag.fields.register2 = GIF_REGISTER_XYZ2;
        data->bar.tag.fields.register3 = GIF_REGISTER_RGBAQ;
        data->bar.tag.fields.register4 = GIF_REGISTER_XYZ2;
        data->bar.tag.fields.register5 = GIF_REGISTER_RGBAQ;
        data->bar.tag.fields.register6 = GIF_REGISTER_XYZ2;
        data->bar.tag.fields.register7 = GIF_REGISTER_RGBAQ;
        data->bar.tag.fields.register8 = GIF_REGISTER_XYZ2;
        data->bar.tag.fields.register9 = GIF_REGISTER_NOP;

        LibCharacterRecord* entry = reinterpret_cast<LibCharacterRecord*>(characters);
        LibCharacterRecord* record;

        for (s32 i = 0; i < 8; i++, entry++)
        {
            record = entry;

            if (entry->character_id == character_id)
            {
                break;
            }
        }

        s32 current;
        s32 maximum;
        s32 level_total = 0;
        s32 next_total = 0;

        if (row == 0)
        {
            current = character_hp(record);
            maximum = character_max_hp(record);
        }
        else if (row == 1)
        {
            current = character_mp(record);
            maximum = character_max_mp(record);
        }
        else
        {
            s32 level = lib_character_level(record);
            func_004028C0(table, level, record, &level_total);
            s32 remaining = func_004028C0(table, level + 1, record, &next_total);
            maximum = next_total - level_total;
            current = maximum - remaining;

            if (level == 255)
            {
                current = 0;
            }
        }

        float span = (float)(x1 - x0);
        float filled;

        if (row == 2)
        {
            if (maximum == 0)
            {
                maximum = 1;
            }

            filled = span * ((float)current / (float)maximum);
        }
        else
        {
            if (maximum == 0)
            {
                maximum = 1;
            }

            filled = span * (float)current / (float)maximum;
        }

        s32 pixels = (s32)filled;
        data->bar.prim = GAUGE_PRIM;
        data->bar.vertices[0].rgba = D_30E9E0[row][0];
        data->bar.vertices[0].position = field_gauge_xyz(x0, top, z_bits);
        data->bar.vertices[1].rgba = D_30E9E0[row][1];
        data->bar.vertices[1].position = field_gauge_xyz(x0 + pixels, top, z_bits);
        data->bar.vertices[2].rgba = D_30E9E0[row][2];
        data->bar.vertices[2].position = field_gauge_xyz(x2, bottom, z_bits);
        data->bar.vertices[3].rgba = D_30E9E0[row][3];
        data->bar.vertices[3].position = field_gauge_xyz(x2 + pixels, bottom, z_bits);
        data->bar.padding = 0;
        resident_packet_align_cursor(packet, reinterpret_cast<u8*>(data + 1));
    }

    if (table)
    {
        delete table;
    }
}
#pragma pop

extern "C" u64 D_4ED330[];

/**
 * @brief Rebuild the packet: the contents, clipped to the scissor rectangle when one is set.
 * @param first Draw flag; unused.
 * @param depth Draw depth; unused.
 * @param value Draw value; unused.
 */
void FieldClass159B50::func_002BC4F0(u32 first, u32 depth, float value)
{
    FieldClass1525F0* packet = unk08;

    if (packet == 0)
    {
        return;
    }

    resident_packet_rewind(packet);
    packet->unk15 = 0;
    resident_packet_set_alpha_2(packet, D_4ED330[0]);

    if (scissor_enabled)
    {
        ResidentGsRegisterWrite* write = reinterpret_cast<ResidentGsRegisterWrite*>(resident_packet_reserve(packet, 0));
        write->tag.tag = GIF_TAG_NREG(1) | 1;
        write->tag.registers = 0;
        write->tag.fields.register0 = GIF_REGISTER_AD;
        FieldRuntime* runtime = g_field_runtime;
        // TODO: Only the separate divide gets the 16.0f after the scale load; I don't know why scale_y doesn't
        // need it too.
        float scale_x = runtime->screen_scale_x;
        scale_x /= 16.0f;
        s32 x = scissor_x;
        s32 y = scissor_y;
        s32 x1 = scale_x * (x + scissor_width);
        s32 x0 = scale_x * x;
        float scale_y = runtime->screen_scale_y / 16.0f;
        s32 y0 = scale_y * y;
        s32 y1 = scale_y * (y + scissor_height);
        write->data = (s64)(x0 | (x1 << 16)) | ((s64)y0 << 32) | ((s64)y1 << 48);
        write->address = GS_REGISTER_SCISSOR_2;
        resident_packet_align_cursor(unk08, reinterpret_cast<u8*>(write + 1));
    }

    func_002BD370();

    if (scissor_enabled)
    {
        ResidentGsRegisterWrite* write = reinterpret_cast<ResidentGsRegisterWrite*>(resident_packet_reserve(packet, 0));
        write->tag.tag = GIF_TAG_NREG(1) | 1;
        write->tag.registers = 0;
        write->tag.fields.register0 = GIF_REGISTER_AD;
        write->data = ((u64)448 << 48) | (640 << 16);
        write->address = GS_REGISTER_SCISSOR_2;
        resident_packet_align_cursor(unk08, reinterpret_cast<u8*>(write + 1));
    }
}

/**
 * @brief Store two float values.
 * @param first First float.
 * @param second Second float.
 */
void FieldClass159B50::func_002BDF60(float first, float second)
{
    origin.x = first;
    origin.y = second;
}

/**
 * @brief Store a value and the display's centred bounds.
 * @param value Stored halfword; zero leaves the state unchanged.
 * @param x Unused.
 * @param y Unused.
 * @return True when the value was accepted.
 */
bool FieldClass159B50::func_002BDF70(u16 value, float x, float y)
{
    if (value == 0)
    {
        return false;
    }

    character_id = value;
    characters = D_001B643C->unk04;
    LibCameraContext* display = g_display;
    unk1c = GS_COORDINATE_CENTRE - display->display_area.width / 2;
    unk20 = GS_COORDINATE_CENTRE - display->display_area.height / 2;
    unk24 = GS_COORDINATE_CENTRE + display->display_area.width / 2;
    unk28 = GS_COORDINATE_CENTRE + display->display_area.height / 2;
    return true;
}
