#include "include_asm.h"
#include "main/resident_data.h"
#include "main/main.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/1067-00/screen_drawer.h"
#include "overlays/1067-00/screen_transitions.h"
#include "overlays/1067-00/hp_mp_gauge.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/camera_context.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/experience_table.h"
#include "gs.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1070-00/debug_build.h"

extern const char g_ctopviewimage_cpp_name[];

extern FieldMenuRuntime* g_menu_runtime;

/** @brief Delete the display. */
FieldMenuDisplay::~FieldMenuDisplay()
{
    if (display)
    {
        delete display;
        display = 0;
    }
}

/** @brief Start with no display and every state clear. */
FieldMenuDisplay::FieldMenuDisplay()
{
    display = 0;
    field_camera = 0;
    mode_done = 0;
    menu_display_ready = 0;
    saved_heap = 0;
}

/**
 * @brief Clip the drawing to a rectangle.
 * @param x Left edge.
 * @param y Top edge.
 * @param width Rectangle width.
 * @param height Rectangle height.
 */
void FieldStatusGaugeBuilder::set_scissor(s32 x, s32 y, s32 width, s32 height)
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
void FieldStatusGauges::on_packet_complete(u32 value)
{
    lib_finish_packet(this);
}

/** @brief Mark the window pending and submit its packet for DMA notification. */
void FieldStatusGauges::render()
{
    dma_pending = 1;

    if (FieldStatusGaugeBuilder::gs_packet != 0)
    {
        resident_packet_submit(FieldStatusGaugeBuilder::gs_packet, static_cast<LibDmaCallbacks*>(this));
    }
}

/**
 * @brief Update the transform while open; when its geometry is dirty, move it in front of its container.
 * @param first Nonzero to update.
 * @param second Nonzero marks the geometry dirty.
 * @param third Unused.
 */
void FieldStatusGauges::update_and_draw(bool first, bool second, bool third)
{
    if (closed)
    {
        return;
    }

    packet_built = 0;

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
        draw_depth = 0xFFFFFE - (parent_container->unka0 << 4);
        draw_packet(0, draw_depth, 128.0f);
    }

    packet_built = 1;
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
s32 FieldStatusGauges::init_at_origin(s32 code, u32 first, u32 second, float x, float y, float z)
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
void FieldStatusGauges::destroy()
{
    closed = 1;
    lib_callback_transform_detach(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

// TODO: FieldStatusGauges's destructor inlines this one, yet it still has an out-of-line copy here, so it's only
// inline in this unit.
inline FieldStatusGaugeBuilder::~FieldStatusGaugeBuilder()
{
}

/** @brief Destroy the packet drawer and the transform. */
FieldStatusGauges::~FieldStatusGauges()
{
}

/** @brief Start open, with the packet drawer cleared. */
FieldStatusGauges::FieldStatusGauges()
{
    closed = 0;
}

#define GAUGE_RESERVED_QUADWORDS 33
#define GAUGE_PRIM 0x24C
#define GAUGE_SHADOW_COLOR 0x70101010
#define GAUGE_EMPTY_COLOR 0x80082550

extern const u32 g_gauge_edge_colors[];
extern const u32 g_gauge_fill_colors[][4];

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
 * @brief Get the Z bits of an XYZ2 register value.
 * @param depth Depth.
 * @return Z bits.
 */
static inline s64 field_gauge_z(s32 depth)
{
    return (s64)depth << 32;
}

/**
 * @brief Get the X and Y bits of an XYZ2 register value.
 * @param x Horizontal GS coordinate.
 * @param y Vertical GS coordinate.
 * @return X and Y bits.
 */
static inline u64 field_gauge_xy(s32 x, s32 y)
{
    return (u64)x | (u64)y << 16;
}

/**
 * @brief Build an XYZ2 register value.
 * @param x Horizontal GS coordinate.
 * @param y Vertical GS coordinate.
 * @param depth Depth.
 * @return Packed XYZ2 value.
 */
static inline u64 field_gauge_xyz(s32 x, s32 y, s32 depth)
{
    return field_gauge_z(depth) | field_gauge_xy(x, y);
}

/** @brief Draw the character's HP and MP gauges and, left of the MP gauge, the experience gauge into the packet. */
void FieldStatusGaugeBuilder::draw_gauges()
{
    LibExperienceTable* table = new (260, g_ctopviewimage_cpp_name) LibExperienceTable;
    ResidentPacket* packet = gs_packet;

    if (packet == 0)
    {
        return;
    }

    float last_y = 0.0f;
    float last_x = 0.0f;

    for (s32 row = 0; row < 3; row++)
    {
        s32 x = (s32)(origin.x + parent_container->translation.x);
        s32 y = (s32)(parent_container->translation.y + (origin.y + row_spacing * row));
        s32 depth = draw_depth + 4;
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
        s32 x2_end = (s32)(offset_x + scale_x * (x - 6 + width));
        s32 x3 = (s32)(offset_x + (x - 7) * scale_x);
        s32 x3_end = (s32)(offset_x + scale_x * (x - 7 + width));
        FieldGaugePacket* data = reinterpret_cast<FieldGaugePacket*>(resident_packet_reserve(packet, GAUGE_RESERVED_QUADWORDS));

        if (data == 0)
        {
            debug_report_error(310, g_ctopviewimage_cpp_name, 0xEA90, 0, 0, 0, 0);
        }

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
        strip->vertices[0] = field_gauge_xyz(x0, top, depth);
        strip->vertices[1] = field_gauge_xyz(x1, top, depth);
        strip->vertices[2] = field_gauge_xyz(x2, bottom, depth);
        strip->vertices[3] = field_gauge_xyz(x2_end, bottom, depth);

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
        strip->rgba = g_gauge_edge_colors[row];
        strip->vertices[0] = field_gauge_xyz(x0, top, depth);
        strip->vertices[1] = field_gauge_xyz(x1, top, depth);
        strip->vertices[2] = field_gauge_xyz(x3, bottom, depth);
        strip->vertices[3] = field_gauge_xyz(x3_end, bottom, depth);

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
        strip->vertices[0] = field_gauge_xyz(x0, top, depth);
        strip->vertices[1] = field_gauge_xyz(x1, top, depth);
        strip->vertices[2] = field_gauge_xyz(x2, bottom, depth);
        strip->vertices[3] = field_gauge_xyz(x2_end, bottom, depth);

        *reinterpret_cast<s64*>(&data->bar.tag.tag) = GIF_TAG_NREG(10) | GIF_TAG_FLG_REGLIST | 1;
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

        LibCharacterRecord* entry = party_records;
        LibCharacterRecord* record;

        for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, entry++)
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
            lib_experience_needed(table, level, record, &level_total);
            s32 remaining = lib_experience_needed(table, level + 1, record, &next_total);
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
        data->bar.vertices[0].rgba = g_gauge_fill_colors[row][0];
        data->bar.vertices[0].position = field_gauge_xyz(x0, top, depth);
        data->bar.vertices[1].rgba = g_gauge_fill_colors[row][1];
        data->bar.vertices[1].position = field_gauge_xyz(x0 + pixels, top, depth);
        data->bar.vertices[2].rgba = g_gauge_fill_colors[row][2];
        data->bar.vertices[2].position = field_gauge_xyz(x2, bottom, depth);
        data->bar.vertices[3].rgba = g_gauge_fill_colors[row][3];
        data->bar.vertices[3].position = field_gauge_xyz(x2 + pixels, bottom, depth);
        data->bar.padding = 0;
        resident_packet_align_cursor(packet, reinterpret_cast<u8*>(data + 1));
    }

    if (table)
    {
        delete table;
    }
}

/**
 * @brief Rebuild the packet: the contents, clipped to the scissor rectangle when one is set.
 * @param first Draw flag; unused.
 * @param depth Draw depth; unused.
 * @param value Draw value; unused.
 */
void FieldStatusGaugeBuilder::draw_packet(u32 first, u32 depth, float value)
{
    LibPacketBuffer* packet = gs_packet;

    if (packet == 0)
    {
        return;
    }

    resident_packet_rewind(packet);
    packet->is_blended = 0;
    resident_packet_set_alpha_2(packet, g_normal_blend_alpha[0]);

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
        resident_packet_align_cursor(gs_packet, reinterpret_cast<u8*>(write + 1));
    }

    draw_gauges();

    if (scissor_enabled)
    {
        ResidentGsRegisterWrite* write = reinterpret_cast<ResidentGsRegisterWrite*>(resident_packet_reserve(packet, 0));
        write->tag.tag = GIF_TAG_NREG(1) | 1;
        write->tag.registers = 0;
        write->tag.fields.register0 = GIF_REGISTER_AD;
        write->data = ((u64)448 << 48) | (640 << 16);
        write->address = GS_REGISTER_SCISSOR_2;
        resident_packet_align_cursor(gs_packet, reinterpret_cast<u8*>(write + 1));
    }
}

/**
 * @brief Place the gauges.
 * @param x Left edge of the HP and MP gauges.
 * @param y Top of the HP gauge.
 */
void FieldStatusGaugeBuilder::set_gauge_origin(float x, float y)
{
    origin.x = x;
    origin.y = y;
}

/**
 * @brief Pick the party member whose gauges are drawn and take the screen bounds from the display.
 * @param id Character id; zero is rejected.
 * @param x Unused.
 * @param y Unused.
 * @return True when the character was accepted.
 */
bool FieldStatusGaugeBuilder::set_gauge_character(u16 id, float x, float y)
{
    if (id == 0)
    {
        return false;
    }

    character_id = id;
    party_records = g_menu_runtime->characters;
    LibDisplay* display = g_display;
    screen_left = GS_COORDINATE_CENTRE - display->display_area.width / 2;
    screen_top = GS_COORDINATE_CENTRE - display->display_area.height / 2;
    screen_right = GS_COORDINATE_CENTRE + display->display_area.width / 2;
    screen_bottom = GS_COORDINATE_CENTRE + display->display_area.height / 2;
    return true;
}
