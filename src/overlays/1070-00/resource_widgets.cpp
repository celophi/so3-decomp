#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/string_label.h"
#include "overlays/1067-00/resource_widgets.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/tooltip_frame.h"
#include "gs.h"
#include "overlays/1070-00/debug_build.h"

extern const char g_cwinimage_cpp_name[];

/**
 * @brief Resize the panel's fill quad, if it has one, and mark it for redraw.
 * @param object Panel to resize.
 * @param width New fill width.
 * @param height New fill height.
 */
void set_bevel_panel_fill_size(FieldBevelPanel* object, float width, float height)
{
    LibWidget* fill = object->fill;

    if (fill != 0)
    {
        fill->rect.width = width;
        fill->rect.height = height;
        fill->needs_redraw = 1;
    }
}

/** Partial LibWidget widget with vtable D_15B210 in main data. */
class FieldColourQuad : public LibWidget
{
public:
    /** @brief Release the widget storage and destroy its base. */
    virtual ~FieldColourQuad();

    /** @brief Mark the widget for redraw. */
    virtual void update_widget();

    /** @brief Write the four-colour quad into the drawing packet once. */
    virtual void draw();

    LibStorageBlock0C storage;
    u8 unk4c[4];
    u32 colors[4];
    float unk60;
};

/** Four packed quad colors copied as one aligned block. */
union FieldQuadColors
{
    unsigned __int128 packed;
    LibPanelColors colors;
} __attribute__((aligned(16)));

extern const FieldQuadColors g_default_quad_colours;

/**
 * @brief Set the quad's four colors from their low 24 bits and mark it for redraw.
 * @param quad Quad to color.
 * @param colors Packed colors.
 */
static inline void set_quad_colors(FieldColourQuad* quad, const LibPanelColors* colors)
{
    quad->colors[0] = colors->values[0] & 0xFFFFFF;
    quad->colors[1] = colors->values[1] & 0xFFFFFF;
    quad->colors[2] = colors->values[2] & 0xFFFFFF;
    quad->colors[3] = colors->values[3] & 0xFFFFFF;
    quad->needs_redraw = 1;
}

/**
 * @brief Give the quad the default colors and a rectangle, and allocate its drawing storage.
 * @param quad Quad to set up.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Rectangle width.
 * @param height Rectangle height.
 * @return One on success, or zero when the storage can't be allocated.
 */
static inline s32 init_quad(FieldColourQuad* quad, float x, float y, float width, float height)
{
    quad->unk60 = 128.0f;
    FieldQuadColors colors;
    // TODO: copying the defaults through a pointer keeps the copy addressed from a register, as the game has it.
    FieldQuadColors* defaults = &colors;
    *defaults = g_default_quad_colours;
    set_quad_colors(quad, &defaults->colors);
    quad->rect.x = x;
    quad->rect.y = y;
    quad->rect.width = width;
    quad->rect.height = height;

    if (!lib_allocate_drawing_storage(&quad->storage, 22))
    {
        return 0;
    }

    quad->depth_offset = 2;
    quad->active = 1;
    return 1;
}

static const float BEVEL_EDGE_WIDTH = 2.0f;

/** Edges of a bevelled panel, in the order they are created; the bottom and right ones use the dark level. */
enum FieldBevelEdge
{
    BEVEL_EDGE_BOTTOM = 0,
    BEVEL_EDGE_TOP = 1,
    BEVEL_EDGE_RIGHT = 2,
    BEVEL_EDGE_LEFT = 3,
    BEVEL_EDGE_COUNT = 4
};

/**
 * @brief Pack one grey level into all three colour channels.
 * @param level Grey level.
 * @return Packed colour.
 */
static inline u32 gray(u8 level)
{
    return ((u64)level << 16) | ((u64)level | ((u64)level << 8));
}

/**
 * @brief Store the panel's rectangle and edge levels, create its fill quad and, when bevelled, its four edges.
 * @param object Panel; nothing is created without a container.
 * @param light_level Grey level of the top and left edges.
 * @param dark_level Grey level of the bottom and right edges.
 * @param colors Four packed fill colours.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Panel width.
 * @param height Panel height.
 * @return One once the panel is set up, or zero without a container.
 */
s32 create_coloured_panel(FieldBevelPanel* object, u8 light_level, u8 dark_level, const LibPanelColors* colors,
                             float x, float y, float width, float height)
{
    if (object->container == 0)
    {
        return 0;
    }

    object->x = x;
    object->y = y;
    object->width = width;
    object->height = height;
    object->light_level = light_level;
    object->dark_level = dark_level;
    object->fill = new (417, g_cwinimage_cpp_name) FieldColourQuad;
    init_quad(static_cast<FieldColourQuad*>(object->fill), x, y, width, height);
    set_quad_colors(static_cast<FieldColourQuad*>(object->fill), colors);
    lib_container_attach_widget(object->container, object->fill);

    if (object->bevelled)
    {
        for (s32 i = 0; i < BEVEL_EDGE_COUNT; i++)
        {
            FieldColourQuad* edge = new (425, g_cwinimage_cpp_name) FieldColourQuad;

            switch (i)
            {
            case BEVEL_EDGE_BOTTOM:
                object->edge_colors.values[0] = gray(object->dark_level);
                object->edge_colors.values[1] = gray(object->dark_level);
                object->edge_colors.values[2] = gray(object->dark_level);
                object->edge_colors.values[3] = gray(object->dark_level);
                init_quad(edge, x, y + height - BEVEL_EDGE_WIDTH, width, BEVEL_EDGE_WIDTH);
                break;
            case BEVEL_EDGE_TOP:
                object->edge_colors.values[0] = gray(object->light_level);
                object->edge_colors.values[1] = gray(object->light_level);
                object->edge_colors.values[2] = gray(object->light_level);
                object->edge_colors.values[3] = gray(object->light_level);
                init_quad(edge, x, y, width - 1.0f, BEVEL_EDGE_WIDTH);
                break;
            case BEVEL_EDGE_RIGHT:
                object->edge_colors.values[0] = gray(object->dark_level);
                object->edge_colors.values[1] = gray(object->dark_level);
                object->edge_colors.values[2] = gray(object->dark_level);
                object->edge_colors.values[3] = gray(object->dark_level);
                // TODO: two steps and a no-op cast keep the right edge's x out of the loop's hoisted values and
                // in the game's operand order.
                float left = width - BEVEL_EDGE_WIDTH;
                left = x + (float)left;
                init_quad(edge, left, y, BEVEL_EDGE_WIDTH, height - BEVEL_EDGE_WIDTH);
                break;
            case BEVEL_EDGE_LEFT:
                object->edge_colors.values[0] = gray(object->light_level);
                object->edge_colors.values[1] = gray(object->light_level);
                object->edge_colors.values[2] = gray(object->light_level);
                object->edge_colors.values[3] = gray(object->light_level);
                init_quad(edge, x, BEVEL_EDGE_WIDTH + y, BEVEL_EDGE_WIDTH, height - BEVEL_EDGE_WIDTH);
                break;
            }

            set_quad_colors(edge, &object->edge_colors);
            edge->draw_alpha = object->edge_alpha;
            edge->needs_redraw = 1;
            lib_container_attach_widget(object->container, edge);
        }
    }

    return 1;
}

/** @brief Destroy the panel. */
FieldBevelPanel::~FieldBevelPanel()
{
}

/**
 * @brief Start the panel empty in a container.
 * @param parent Container the panel draws in.
 * @param with_bevel Nonzero to draw the bevel edges.
 */
FieldBevelPanel::FieldBevelPanel(LibContainer* parent, u8 with_bevel)
{
    height = 0;
    width = 0;
    y = 0;
    x = 0;
    // TODO: The container is cleared before it is set; maybe the first five words were a cleared block of their own.
    container = 0;
    container = parent;
    fill = 0;
    light_level = 0;
    dark_level = 0;
    edge_colors.values[0] = 0;
    edge_colors.values[1] = 0;
    edge_colors.values[2] = 0;
    edge_colors.values[3] = 0;
    bevelled = with_bevel;
    edge_alpha = 40.0f;
}

/** @brief Write the four-colour quad into the drawing packet once. */
void FieldColourQuad::draw()
{
    if (!packet_ready)
    {
        LibContainer* owner = container;
        float x = owner->translation.x + rect.x;
        float y = owner->translation.y + rect.y;
        float alpha = (draw_alpha * lib_widget_container_alpha(owner)) / 128.0f;
        FieldRuntime* runtime = g_field_runtime;
        s32 left = (s32)(runtime->screen_offset_x + x * runtime->screen_scale_x);
        s32 top = (s32)(runtime->screen_offset_y + y * runtime->screen_scale_y);
        s32 right = (s32)(runtime->screen_offset_x + runtime->screen_scale_x * (x + rect.width));
        s32 bottom = (s32)(runtime->screen_offset_y + runtime->screen_scale_y * (y + rect.height));
        s32 depth = owner->depth + depth_offset;
        u32 shifted = (u32)alpha << 24;
        u32 tints[4];

        for (s32 i = 0; i < 4; i++)
        {
            tints[i] = colors[i] | shifted;
        }

        s64* cursor = reinterpret_cast<s64*>(storage.dma_address);
        packet_tag = reinterpret_cast<u64*>(cursor);
        packet = reinterpret_cast<u64*>(cursor);
        cursor[2] = GIF_TAG_NREG(10) | GIF_TAG_FLG_REGLIST | 1;
        cursor[3] = 0x000000F515151510;
        cursor[4] = 0x24C;
        cursor[5] = tints[0];
        cursor[6] = lib_frame_xyz(left, top, depth);
        cursor[7] = tints[3];
        cursor[8] = lib_frame_xyz(right, top, depth);
        cursor[9] = tints[1];
        cursor[10] = lib_frame_xyz(left, bottom, depth);
        cursor[11] = tints[2];
        cursor[12] = lib_frame_xyz(right, bottom, depth);
        cursor[13] = 0;
        *packet_tag = DMA_TAG((reinterpret_cast<u32>(cursor + 14) - reinterpret_cast<u32>(packet_tag) - LIB_DRAW_QWORD_SIZE) / LIB_DRAW_QWORD_SIZE, DMA_TAG_ID_END, 0);
        packet_ready = 1;
    }
}

/** @brief Mark the widget for redraw. */
void FieldColourQuad::update_widget()
{
    needs_redraw = 1;
}

/**
 * @brief Set the resource record and optionally its texture layout, then request a refresh.
 * @param object Resource drawing widget.
 * @param record Resource record to store.
 * @param format Texture layout to copy, or null to keep the current one.
 */
static inline void set_resource_record(LibImageWidget* object, LibResourceChunkHeader* record,
                                      const LibImageFormat* format)
{
    object->source = record;

    if (format != 0)
    {
        object->format.texture_base = format->texture_base;
        object->format.clut_base = format->clut_base;
        object->format.buffer_width = format->buffer_width;
        object->format.pixel_format = format->pixel_format;
        object->format.width_log2 = format->width_log2;
        object->format.height_log2 = format->height_log2;
    }

    object->start_frame = 0;
    object->reload_pending = 1;
    object->needs_redraw = 1;
}

/**
 * @brief Replace the image, record and slot that are given, then flag the image as changed.
 * @param image Image allocation, or null to keep the current one.
 * @param record Resource record, or null to keep the current one.
 * @param slot Allocation slot, or zero to keep the current one.
 */
void FieldImageResourceWidget::replace_image(void* image, LibResourceChunkHeader* record, u32 slot)
{
    if (image != 0)
    {
        image_buffer = image;
    }

    if (record != 0)
    {
        resource_record = record;
    }

    if (slot != 0)
    {
        image_slot = slot;
    }

    if (image_buffer != 0 && record != 0)
    {
        set_resource_record(this, resource_record, &loaded_format);
    }

    image_changed = 1;
}

/** @brief Load the resource image's texture and palette, then draw the animation frame from them once. */
void FieldImageResourceWidget::draw()
{
    if (image_buffer != 0 && !packet_ready)
    {
        animation.set_position(rect.x, rect.y);
        animation.alpha = draw_alpha;
        LibImageHeader* header = reinterpret_cast<LibImageHeader*>(reinterpret_cast<u8*>(image_buffer) + 0x10);
        LibImageInfo* image = reinterpret_cast<LibImageInfo*>(reinterpret_cast<u8*>(header) + header->image_offset);

        if (g_texture_cache->find_texture(image,
                                          *reinterpret_cast<u32*>(header->name), header->id, 0, header->flags, 1,
                                          0) == 1)
        {
            g_texture_cache->release_unstamped();

            if (g_texture_cache->find_texture(image,
                                              *reinterpret_cast<u32*>(header->name), header->id, 0, header->flags, 1,
                                              0) == 1)
            {
                return;
            }
        }

        if (header->unk02)
        {
            g_texture_cache->acquire_clut(header, 0, 1);
        }

        LibTextureCache* cache = g_texture_cache;
        u64 tex0 = cache->entries[cache->slot_entries[0]].tex0;
        u64 clut = cache->cluts[cache->clut_slot_entries[0]].tex0;
        loaded_format.buffer_width = (tex0 >> 14) & 0x3F;
        loaded_format.pixel_format = (tex0 >> 20) & 0x3F;
        loaded_format.width_log2 = (tex0 >> 26) & 0xF;
        loaded_format.height_log2 = (tex0 >> 30) & 0xF;
        loaded_format.texture_base = tex0 & 0x3FFF;
        loaded_format.clut_base = (clut >> 37) & 0x3FFF;
        u16 texture_address = loaded_format.texture_base;
        u16 clut_address = loaded_format.clut_base;

        if (image_changed)
        {
            image_changed = 0;
        }

        animation.set_resource(resource_record, &loaded_format);
        LibImagePalette* palette =
            reinterpret_cast<LibImagePalette*>(reinterpret_cast<u8*>(header) + header->palette_offset);
        s32 palette_blocks = (header->palette_size + 15) / 16;
        u64* start = reinterpret_cast<u64*>(unk40.dma_address);
        u64* cursor = start;
        packet = start;
        *cursor = DMA_TAG(6, DMA_TAG_ID_CNT, 0);
        cursor += 2;
        *cursor = GIF_TAG_NREG(1) | 4;
        cursor++;
        *cursor = GIF_REGISTER_AD;
        cursor++;
        *cursor = ((u64)header->palette_format << 56) |
                  (((u64)clut_address << 32) | (((palette->bitbltbuf >> 48) & 0x3F) << 48));
        cursor++;
        *cursor = GS_REGISTER_BITBLTBUF;
        cursor++;
        *cursor = 0;
        cursor++;
        *cursor = GS_REGISTER_TRXPOS;
        cursor++;
        *cursor = (palette->trxreg & 0xFFF) | (((palette->trxreg >> 32) & 0xFFF) << 32);
        cursor++;
        *cursor = GS_REGISTER_TRXREG;
        cursor++;
        *cursor = 0;
        cursor++;
        *cursor = GS_REGISTER_TRXDIR;
        cursor++;
        *cursor = (s64)palette_blocks | (GIF_TAG_FLG_IMAGE | GIF_TAG_EOP);
        cursor++;
        *cursor = 0;
        cursor++;
        *cursor = (s64)palette_blocks | DMA_TAG_ID_REF |
                  (((u64)reinterpret_cast<u32>(palette->colors) & 0x0FFFFFFF) << 32);
        cursor += 2;
        s32 size = image->data_size;
        s32 width = image->width;
        LibImagePalette* pixels =
            reinterpret_cast<LibImagePalette*>(reinterpret_cast<u8*>(header) + image->pixel_offset);
        s32 pixel_blocks = (size + 15) / 16;
        *cursor = DMA_TAG(6, DMA_TAG_ID_CNT, 0);
        cursor += 2;
        *cursor = GIF_TAG_NREG(1) | 4;
        cursor++;
        *cursor = GIF_REGISTER_AD;
        cursor++;
        s32 code = (header->flags & LIB_IMAGE_SWIZZLED) ? 0 : image->psm;
        u64 buffer = ((u64)texture_address << 32) | (((pixels->bitbltbuf >> 48) & 0x3F) << 48);
        *cursor = buffer | ((s64)code << 56);
        cursor++;
        *cursor = GS_REGISTER_BITBLTBUF;
        cursor++;
        *cursor = 0;
        cursor++;
        *cursor = GS_REGISTER_TRXPOS;
        cursor++;
        *cursor = (s64)width | ((u64)image->height << 32);
        cursor++;
        *cursor = GS_REGISTER_TRXREG;
        cursor++;
        *cursor = 0;
        cursor++;
        *cursor = GS_REGISTER_TRXDIR;
        cursor++;
        *cursor = (s64)pixel_blocks | (GIF_TAG_FLG_IMAGE | GIF_TAG_EOP);
        cursor++;
        *cursor = 0;
        cursor++;
        *cursor = (s64)pixel_blocks | DMA_TAG_ID_REF |
                  (((u64)reinterpret_cast<u32>(pixels->colors) & 0x0FFFFFFF) << 32);
        cursor += 2;
        *cursor = DMA_TAG(2, DMA_TAG_ID_CNT, 0);
        cursor += 2;
        *cursor = GIF_TAG_NREG(1) | GIF_TAG_EOP | 1;
        cursor++;
        *cursor = GIF_REGISTER_AD;
        cursor++;
        *cursor = 0;
        cursor++;
        *cursor = GS_REGISTER_TEXFLUSH;
        cursor++;
        packet_tag = cursor;
        *cursor = DMA_TAG(7, DMA_TAG_ID_END, 0);
        cursor += 2;
        LibContainer* owner = container;
        LibCallbackTransform& transform = *owner;
        lib_write_animation_quad(&animation, &cursor, &transform.translation, transform.depth + depth_offset, owner->alpha);
        packet_ready = 1;
    }
}

/** @brief Mark the widget for redraw and refresh its base drawing state. */
void FieldImageResourceWidget::update_widget()
{
    needs_redraw = 1;
    LibImageWidget::update_widget();
}

/** @brief Clear the image, record, slot and texture layout. */
void FieldImageResourceWidget::clear_resources()
{
    image_buffer = 0;
    image_slot = 0;
    resource_record = 0;
    loaded_format.texture_base = 0;
    loaded_format.clut_base = 0;
    loaded_format.buffer_width = 0;
    loaded_format.pixel_format = 0;
    loaded_format.width_log2 = 0;
    loaded_format.height_log2 = 0;
    image_changed = 0;
}

/**
 * @brief Initialize the resource drawing storage, record and position.
 * @param x Horizontal coordinate.
 * @param y Vertical coordinate.
 * @param record Resource record to display.
 * @return One on success, or zero if the drawing storage cannot be initialized.
 */
s32 FieldImageResourceWidget::init_image_display(float x, float y, LibResourceChunkHeader* record)
{
    rect.x = x;
    rect.y = y;

    if (lib_allocate_drawing_storage(&unk40, 56) == 0)
    {
        debug_report_error(35, g_cwinimage_cpp_name, 0xff98, 0, 0, 0, 0);
        return 0;
    }

    display_chunk = 0;
    resource_record = record;
    source = record;
    format.texture_base = loaded_format.texture_base;
    format.clut_base = loaded_format.clut_base;
    format.buffer_width = loaded_format.buffer_width;
    format.pixel_format = loaded_format.pixel_format;
    format.width_log2 = loaded_format.width_log2;
    format.height_log2 = loaded_format.height_log2;
    reload_pending = 1;
    depth_offset = 6;
    active = 1;

    if (image_buffer == 0 && record == 0)
    {
        packet_ready = 0;
    }
    else
    {
        set_resource_record(this, resource_record, &loaded_format);
        packet_ready = 1;
    }

    return 1;
}

/** @brief Release the widget storage and destroy its base. */
FieldColourQuad::~FieldColourQuad()
{
}

// TODO: The base widget's destructor is out of line in other units but inlined here, so it is only inline in this unit.
/** @brief Destroy the widget. */
inline LibImageWidget::~LibImageWidget()
{
}

/** @brief Destroy the resource widget. */
FieldImageResourceWidget::~FieldImageResourceWidget()
{
}
