#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/widget_aggregate.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/1067-00/row_containers.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/lib/marker_inlines.h"
#include "overlays/lib/indicators_inlines.h"
#include "overlays/lib/label_widgets_inlines.h"

/** Registry of the live text banners and fading row containers. */
struct FieldContainerRegistry
{
    u8 unk00[0x20];
    LibContainer* banners[32];
};

extern FieldContainerRegistry* g_container_registry;

/** Scrolling row container that can fade, registered with the text banners. */
class FieldFadingRowContainer : public LibRowContainer
{
public:
    /** @brief Initialize the row container and add it to the registry. */
    FieldFadingRowContainer();

    /** @brief Destroy the row container. */
    virtual ~FieldFadingRowContainer();

    /**
     * @brief Called when the selected index changes; does nothing here.
     * @param index Selected index.
     */
    virtual void notify_index(s32 index);

    /** @brief Called when the selection is cancelled; does nothing here. */
    virtual void notify_cancel();

    /**
     * @brief Apply controller input to the selection and scrolling state.
     * @return True when the selection or scrolling state changes.
     */
    virtual bool handle_list_input();

    /** @brief Remove the container from the registry and queue it for release. */
    virtual void destroy();

    /**
     * @brief Step the running fade by 16 alpha per frame tick and apply the new alpha.
     * @return One while a fade is running, otherwise zero.
     */
    s32 step_fade();

    float fade_alpha;
    float target_alpha;
    u8 fading_to_target : 1;
    u8 fading_in : 1;
    u8 fading_out : 1;
    u8 unused_bits : 5;
    u32 options;
};

struct LibTextWidget;

/** FieldFadingRowContainer option bits. */
enum
{
    ROW_WRAP = 0x1
};

/** Container with a panel that can be fitted around a line of text (a banner); it runs its own alpha fade. */
class FieldTextBanner : public LibContainer
{
public:
    /** @brief Initialize the container and its panel, add the banner to the registry and clear the fade. */
    FieldTextBanner();

    /** @brief Destroy the panel and the container. */
    virtual ~FieldTextBanner();

    /** @brief Remove the banner from the registry and queue it for release. */
    virtual void destroy();

    /**
     * @brief Place the container and create its panel, then store the supplied value.
     * @param value Word to store after panel setup succeeds.
     * @param mode Signed byte passed to the container transform setup.
     * @param transform Third transform setup argument.
     * @param x Container horizontal position.
     * @param y Container vertical position.
     * @param width Panel width.
     * @param height Panel height.
     * @return One on panel setup success, otherwise zero.
     */
    s32 init_banner(u32 value, s8 mode, s32 transform, float x, float y, float width, float height);

    /**
     * @brief Step the running fade by 16 alpha per frame tick and apply the new alpha.
     * @return One while a fade is running, otherwise zero.
     */
    s32 step_fade();

    LibPanel panel;
    u32 unk184;
    float fade_alpha;
    float target_alpha;
    u8 fading_to_target : 1;
    u8 fading_in : 1;
    u8 fading_out : 1;
    u8 unused_bits : 5;
};

/** @brief Destroy the frame panel. */
inline LibAggregateFrame::~LibAggregateFrame()
{
}

// TODO: The base widget's destructor is out of line in other units but inlined here, so it is only inline in this unit.
/** @brief Destroy the widget. */
inline LibImageWidget::~LibImageWidget()
{
}

/**
 * @brief Called when the selected index changes; does nothing here.
 * @param index Selected index; unused.
 */
void FieldFadingRowContainer::notify_index(s32 index)
{
}

/** @brief Called when the selection is cancelled; does nothing here. */
void FieldFadingRowContainer::notify_cancel()
{
}

/** @brief Destroy the row container. */
FieldFadingRowContainer::~FieldFadingRowContainer()
{
}

/**
 * @brief Apply controller input to the selection and scrolling state.
 * @return True when the selection or scrolling state changes.
 */
bool FieldFadingRowContainer::handle_list_input()
{
    bool changed = false;
    s32 selection = cursor_cell;
    s32 row_step = 0;
    u16 buttons = g_field_runtime->inputs[pad_port].repeated;
    s32 page_step = 0;

    if (buttons & PAD_UP)
    {
        if (selection < columns)
        {
            row_step--;
        }
        else
        {
            selection -= columns;
        }
    }
    else if (buttons & PAD_DOWN)
    {
        if (selection >= columns * (visible_rows - 1))
        {
            row_step++;
        }
        else
        {
            selection += columns;
        }
    }
    else if (buttons & PAD_LEFT)
    {
        if (columns > 1)
        {
            if (selection == 0)
            {
                selection = columns - 1;
                row_step--;
            }
            else
            {
                selection--;
            }
        }
    }
    else if (buttons & PAD_RIGHT)
    {
        if (columns > 1)
        {
            if (selection == columns * visible_rows - 1)
            {
                row_step++;
                selection = columns * (visible_rows - 1);
            }
            else
            {
                selection++;
            }
        }
    }
    else if (buttons & PAD_L1)
    {
        if (top_row > 0)
        {
            page_step--;
        }
        else
        {
            selection %= columns;
        }
    }
    else if (buttons & PAD_R1)
    {
        if (top_row < max_scroll)
        {
            page_step++;
        }
        else
        {
            selection = selection % columns + columns * (visible_rows - 1);
        }
    }

    if (options & ROW_WRAP)
    {
        bool wrapped = false;

        if (row_step < 0 && top_row <= 0)
        {
            top_row = max_scroll;
            selection = selection % columns + columns * (visible_rows - 1);
            wrapped = true;
        }
        else if (row_step > 0 && top_row >= max_scroll)
        {
            top_row = 0;
            selection %= columns;
            wrapped = true;
        }

        if (wrapped)
        {
            refresh_rows(top_row);
            (&static_cast<LibWidgetAggregate&>(*this))->update_indicator();
            changed = true;
        }
    }

    if (selection != cursor_cell)
    {
        cursor_cell = selection;
        float duration;

        if (row_step != 0)
        {
            duration = scroll_frames / 60.0f;
        }
        else
        {
            duration = 0.05f;
        }

        list_cursor.set_move_target(cursor_origin_x + column_width * (selection % columns), cursor_origin_y + row_height * (selection / columns), duration);
        changed = true;
    }

    if ((row_step < 0 && top_row > 0) || (row_step > 0 && top_row < max_scroll))
    {
        scroll_step = row_step;
        scroll_state = 1;
        changed = true;
    }

    if (page_step != 0)
    {
        if (page_step < 0)
        {
            top_row -= visible_rows;

            if (top_row < 0)
            {
                top_row = 0;
            }
        }
        else
        {
            top_row += visible_rows;

            if (top_row > max_scroll)
            {
                top_row = max_scroll;
            }
        }

        refresh_rows(top_row);
        (&static_cast<LibWidgetAggregate&>(*this))->update_indicator();
        changed = true;
    }

    if (changed)
    {
        resident_sound_play(g_sound, 0, 0, 0, 127, 64, 0);
    }

    return changed;
}

/**
 * @brief Step the running fade by 16 alpha per frame tick and apply the new alpha.
 * @return One while a fade is running, otherwise zero.
 */
s32 FieldFadingRowContainer::step_fade()
{
    if (fading_to_target)
    {
        fade_alpha -= 16.0f * g_frame_ticks;

        if (fade_alpha <= target_alpha)
        {
            fade_alpha = target_alpha;
            fading_to_target = 0;

            if (target_alpha == 0.0f)
            {
                visible = 0;
            }
        }

        alpha = fade_alpha;
        geometry_dirty = 1;
        return 1;
    }

    if (fading_in)
    {
        fade_alpha += 16.0f * g_frame_ticks;

        if (!(fade_alpha < 128.0f))
        {
            fade_alpha = 128.0f;
            fading_in = 0;
        }

        alpha = fade_alpha;
        geometry_dirty = 1;
        return 1;
    }

    if (fading_out)
    {
        fade_alpha -= 16.0f * g_frame_ticks;

        if (fade_alpha <= 0.0f)
        {
            fade_alpha = 0.0f;
            destroy();
        }

        alpha = fade_alpha;
        geometry_dirty = 1;
        return 1;
    }

    return 0;
}

/** @brief Remove the container from the registry and queue it for release. */
void FieldFadingRowContainer::destroy()
{
    FieldContainerRegistry* registry = g_container_registry;

    if (registry != 0)
    {
        for (s32 i = 0; i < 32; i++)
        {
            if (registry->banners[i] == this)
            {
                registry->banners[i] = 0;
                break;
            }
        }
    }

    LibCallbackTransform::destroy();
}

// TODO: Other units call this constructor; here it is inlined, so it is only inline in this unit.
/** @brief Initialize the aggregate container. */
inline LibRowContainer::LibRowContainer()
{
}

/** @brief Initialize the row container and add it to the registry. */
FieldFadingRowContainer::FieldFadingRowContainer()
{
    type_id = 0x400E;
    FieldContainerRegistry* registry = g_container_registry;

    if (registry != 0)
    {
        for (s32 i = 0; i < 32; i++)
        {
            if (registry->banners[i] == 0)
            {
                registry->banners[i] = this;
                break;
            }
        }
    }

    fading_to_target = 0;
    fading_in = 0;
    fading_out = 0;
    target_alpha = 0;
    options = 0;
    mute_confirm = 0;
    mute_cancel = 0;
}

// TODO: This one stops at one level of inlining, unlike the aggregate's own copy further down.
#pragma push
#pragma inline_depth(1)
/** @brief Destroy the aggregate and the container. */
LibAggregateContainer::~LibAggregateContainer()
{
}
#pragma pop

/** @brief Initialize the container and the widget aggregate. */
LibAggregateContainer::LibAggregateContainer()
{
}

#include "overlays/lib/list_indicator_inlines.h"

/**
 * @brief Step the running fade by 16 alpha per frame tick and apply the new alpha.
 * @return One while a fade is running, otherwise zero.
 */
s32 FieldTextBanner::step_fade()
{
    if (fading_to_target)
    {
        fade_alpha -= 16.0f * g_frame_ticks;

        if (fade_alpha <= target_alpha)
        {
            fade_alpha = target_alpha;
            fading_to_target = 0;

            if (target_alpha == 0.0f)
            {
                visible = 0;
            }
        }

        alpha = fade_alpha;
        geometry_dirty = 1;
        return 1;
    }

    if (fading_in)
    {
        fade_alpha += 16.0f * g_frame_ticks;

        if (!(fade_alpha < 128.0f))
        {
            fade_alpha = 128.0f;
            fading_in = 0;
        }

        alpha = fade_alpha;
        geometry_dirty = 1;
        return 1;
    }

    if (fading_out)
    {
        fade_alpha -= 16.0f * g_frame_ticks;

        if (fade_alpha <= 0.0f)
        {
            fade_alpha = 0.0f;
            destroy();
        }

        alpha = fade_alpha;
        geometry_dirty = 1;
        return 1;
    }

    return 0;
}

/** @brief Remove the banner from the registry and queue it for release. */
void FieldTextBanner::destroy()
{
    FieldContainerRegistry* registry = g_container_registry;

    if (registry != 0)
    {
        for (s32 i = 0; i < 32; i++)
        {
            if (registry->banners[i] == this)
            {
                registry->banners[i] = 0;
                break;
            }
        }
    }

    LibCallbackTransform::destroy();
}

/** @brief Initialize the container and its panel, add the banner to the registry and clear the fade. */
FieldTextBanner::FieldTextBanner()
{
    type_id = 0x400E;
    FieldContainerRegistry* registry = g_container_registry;

    if (registry != 0)
    {
        for (s32 i = 0; i < 32; i++)
        {
            if (registry->banners[i] == 0)
            {
                registry->banners[i] = this;
                break;
            }
        }
    }

    fading_to_target = 0;
    fading_in = 0;
    fading_out = 0;
    target_alpha = 0;
}

/**
 * @brief Place the container and create its panel, then store the supplied value.
 * @param value Word to store after panel setup succeeds.
 * @param mode Signed byte passed to the container transform setup.
 * @param transform Third transform setup argument.
 * @param x Container horizontal position.
 * @param y Container vertical position.
 * @param width Panel width.
 * @param height Panel height.
 * @return One on panel setup success, otherwise zero.
 */
s32 FieldTextBanner::init_banner(u32 value, s8 mode, s32 transform, float x, float y, float width, float height)
{
    lib_container_init(this, x, y, mode, 9, 0.0f, transform);
    type_id = 0x400E;

    if (lib_panel_init_rectangle(&panel, 0, 0.0f, 0.0f, width, height, 88.0f) == 0)
    {
        return 0;
    }

    panel.enabled = 1;
    lib_container_attach_widget(this, &panel);
    unk184 = value;
    return 1;
}

/** Resource widget with vtable D_15B740 in main data, with a hook that can add to its packet. Partial. */
class FieldHookedImageWidget : public LibImageWidget
{
public:
    /** @brief Destroy the resource widget. */
    virtual ~FieldHookedImageWidget();

    /** @brief Draw the resource image, then let the hook add to the packet. */
    virtual void draw();

    /**
     * @brief Add to the widget's packet after the image.
     * @param cursor Packet cursor.
     * @param depth Drawing depth.
     */
    virtual void draw_extra(u64** cursor, u32 depth);
};

/** @brief Draw the resource image, then let the hook add to the packet. */
void FieldHookedImageWidget::draw()
{
    if (packet_ready)
    {
        return;
    }

    animation.set_position(rect.x, rect.y);
    animation.alpha = draw_alpha;
    u64* start = reinterpret_cast<u64*>(unk40.dma_address);
    u64* cursor = start;
    packet_tag = start;
    packet = start;
    cursor += 2;
    LibContainer* owner = container;
    LibCallbackTransform& transform = *owner;

    lib_write_animation_quad(&animation, &cursor, &transform.translation, transform.depth + depth_offset, owner->alpha);
    draw_extra(&cursor, container->depth + depth_offset);
    *packet_tag = DMA_TAG((reinterpret_cast<u32>(cursor) - reinterpret_cast<u32>(packet_tag) - LIB_DRAW_QWORD_SIZE) / LIB_DRAW_QWORD_SIZE, DMA_TAG_ID_END, 0);
    packet_ready = 1;
}

/**
 * @brief Add nothing to the packet.
 * @param cursor Packet cursor; unused.
 * @param depth Drawing depth; unused.
 */
void FieldHookedImageWidget::draw_extra(u64** cursor, u32 depth)
{
}

/**
 * @brief Read back an image's texture layout once the batch has been drawn.
 * @param index Image slot.
 * @param output Receives the texture layout.
 * @return One when the batch has been drawn, otherwise zero.
 */
s32 FieldImageUploadBatch::unpack_entry(s32 index, LibImageFormat* output)
{
    if (!drawn)
    {
        return 0;
    }

    u64 first = entries[index].tex0;
    u64 second = entries[index].clut_tex0;
    output->buffer_width = (first >> 14) & 0x3F;
    output->pixel_format = (first >> 20) & 0x3F;
    output->width_log2 = (first >> 26) & 0xF;
    output->height_log2 = (first >> 30) & 0xF;
    output->texture_base = first & 0x3FFF;
    output->clut_base = (second >> 37) & 0x3FFF;
    return 1;
}

/**
 * @brief Add an image file to the first empty slot.
 * @param image_buffer Image file buffer.
 * @param hook Optional FieldImageBatchHook called after the image's uploads, or null.
 * @return Slot index, or -1 when the table is full.
 */
s32 FieldImageUploadBatch::store_in_empty_slot(void* image_buffer, void* hook)
{
    for (s32 index = 0; index < FIELD_IMAGE_BATCH_SIZE; index++)
    {
        if (entries[index].image_buffer == 0)
        {
            entries[index].image_buffer = image_buffer;
            entries[index].hook = hook;
            return index;
        }
    }

    return -1;
}

/**
 * @brief Mark the batch drawn and finish its packet.
 * @param argument Unused.
 */
void FieldImageUploadBatch::on_notify(void* argument)
{
    drawn = 1;
    lib_finish_packet(this);
}

/** @brief Queue the prepared packets, with the completion callback on the last one. */
void FieldImageUploadBatch::render()
{
    dma_pending = 1;

    for (s32 index = 0; index < packet_count; index++)
    {
        FieldCallback* completion = index == packet_count - 1 ? static_cast<FieldCallback*>(this) : 0;
        g_packet_queue->enqueue(LIB_PACKET_SEND_CHAIN, 0, reinterpret_cast<const void*>(packet_addresses[index]), 0, completion);
    }
}

/**
 * @brief Upload the loaded images' textures and palettes and build one DMA chain for each.
 * @param matrix Unused.
 * @param context Unused.
 */
void FieldImageUploadBatch::build_packet(const void* matrix, void* context)
{
    packet_built = 0;
    dma_pending = 0;
    s32 count = 0;

    for (s32 index = 0; index < FIELD_IMAGE_BATCH_SIZE; index++)
    {
        if (entries[index].image_buffer)
        {
            count++;
        }
    }

    if (!count)
    {
        return;
    }

    packet_cursor = reinterpret_cast<u64*>(reinterpret_cast<u32>(packet_buffer) | UNCACHED_SEGMENT);
    packet_count = 0;

    if (stamp_textures_1)
    {
        g_texture_cache->stamp = 1;
    }

    if (stamp_textures_2)
    {
        g_texture_cache->stamp = 2;
    }

    for (s32 index = 0; index < FIELD_IMAGE_BATCH_SIZE; index++)
    {
        if (entries[index].image_buffer)
        {
            FieldImageFile* file = reinterpret_cast<FieldImageFile*>(
                (reinterpret_cast<u32>(entries[index].image_buffer) + 0x7F) & ~0x7F);
            s32 slot = index + 2;
            LibImageHeader* header = &file->header;
            LibImageInfo* image = reinterpret_cast<LibImageInfo*>(reinterpret_cast<u8*>(header) + header->image_offset);
            u32 texture = g_texture_cache->find_texture(image,
                                                        *reinterpret_cast<u32*>(header->name), header->id, slot,
                                                        header->flags, 1, 0);

            if (texture < 2)
            {
                g_texture_cache->release_unstamped();
                texture = g_texture_cache->find_texture(image,
                                                        *reinterpret_cast<u32*>(header->name), header->id, slot,
                                                        header->flags, 1, 0);
            }

            if (texture <= 1)
            {
                return;
            }

            LibImagePalette* pixels = reinterpret_cast<LibImagePalette*>(reinterpret_cast<u8*>(header) + image->pixel_offset);
            u32 upload = reinterpret_cast<u32>(lib_ring_push_packet(
                g_texture_upload_ring, reinterpret_cast<const LibRingPacket*>(pixels),
                ((s64)pixels->bitbltbuf & ~((s64)0x3FFF << 32)) | (((u64)texture >> 6) << 32)));
            s32 blocks = (s32)(image->data_size + 15) / 16;
            *packet_cursor = DMA_TAG(7, DMA_TAG_ID_REF, upload + 0x10);
            packet_cursor += 2;
            *packet_cursor = DMA_TAG(blocks, DMA_TAG_ID_REF, pixels->colors);
            packet_cursor += 2;
            *packet_cursor = DMA_TAG(0, DMA_TAG_ID_END, 0);
            packet_cursor += 2;
            packet_addresses[packet_count] = reinterpret_cast<u32>(packet_cursor - 6) & 0x0FFFFFFF;
            packet_count++;
            entries[index].tex0 = g_texture_cache->entries[g_texture_cache->slot_entries[slot]].tex0;

            if (header->unk02)
            {
                s32 clut_slot = 0x3E - index;
                LibImagePalette* palette =
                    reinterpret_cast<LibImagePalette*>(reinterpret_cast<u8*>(header) + header->palette_offset);
                u32 clut = g_texture_cache->acquire_clut(header, clut_slot, 1);

                if (clut)
                {
                    upload = reinterpret_cast<u32>(lib_ring_push_packet(
                        g_texture_upload_ring, reinterpret_cast<const LibRingPacket*>(palette),
                        ((s64)palette->bitbltbuf & ~((s64)0x3FFF << 32)) | (((u64)clut >> 6) << 32)));
                    blocks = (header->palette_size + 15) / 16;
                    *packet_cursor = DMA_TAG(7, DMA_TAG_ID_REF, upload + 0x10);
                    packet_cursor += 2;
                    *packet_cursor = DMA_TAG(blocks, DMA_TAG_ID_REF, palette->colors);
                    packet_cursor += 2;
                    *packet_cursor = DMA_TAG(0, DMA_TAG_ID_END, 0);
                    packet_cursor += 2;
                    packet_addresses[packet_count] = reinterpret_cast<u32>(packet_cursor - 6) & 0x0FFFFFFF;
                    packet_count++;
                    entries[index].clut_tex0 =
                        g_texture_cache->cluts[g_texture_cache->clut_slot_entries[(s16)clut_slot]].tex0;
                }
            }

            if (entries[index].hook)
            {
                static_cast<FieldImageBatchHook*>(entries[index].hook)->build(this);
            }
        }
    }

    if (stamp_textures_1 || stamp_textures_2)
    {
        g_texture_cache->stamp = 0;
    }

    packet_built = 1;
}

// TODO: The next three are this overlay's own copies of Lib's empty aggregate slots, used only by its
// copy of the aggregate container vtable. The overlay's calls still link to Lib's members, so these can't take
// the member names.

/**
 * @brief Fill the visible rows with the entries from a scroll row on; the base has no rows.
 * @param aggregate Aggregate; unused.
 * @param index First entry row shown; unused.
 */
void aggregate_refresh_rows(LibWidgetAggregate* aggregate, s32 index)
{
}

/**
 * @brief Lay the rows out from a scroll offset; the base has no rows.
 * @param aggregate Aggregate; unused.
 * @param value Scroll offset of the first row; unused.
 */
void aggregate_arrange_rows(LibWidgetAggregate* aggregate, float value)
{
}

/**
 * @brief Report the width the selection markers take when they have none of their own.
 * @param aggregate Aggregate; unused.
 * @return Zero in the base.
 */
float aggregate_get_selected_width(LibWidgetAggregate* aggregate)
{
    return 0.0f;
}

/** @brief Destroy the panel and the container. */
FieldTextBanner::~FieldTextBanner()
{
}

/** @brief Destroy the resource widget. */
FieldHookedImageWidget::~FieldHookedImageWidget()
{
}

// TODO: The target inlines all seven base destructors, more levels than the default depth allows.
#pragma push
#pragma inline_depth(7)

/** @brief Release the textures of the loaded images. */
FieldImageUploadBatch::~FieldImageUploadBatch()
{
    for (s32 index = 0; index < FIELD_IMAGE_BATCH_SIZE; index++)
    {
        if (entries[index].image_buffer != 0)
        {
            FieldImageFile* file = reinterpret_cast<FieldImageFile*>(
                (reinterpret_cast<u32>(entries[index].image_buffer) + 0x7F) & ~0x7F);
            const u32* key = reinterpret_cast<const u32*>(file->header.name);
            g_texture_cache->release_texture(key[0], key[1]);
        }
    }
}
#pragma pop

/**
 * @brief Report this object's default list kind.
 * @return Always 5.
 */
s32 FieldImageUploadBatch::get_default_list_kind()
{
    return 5;
}

/** @brief Draw in bucket 9. */
void FieldImageUploadBatch::set_default_draw_bucket()
{
    draw_bucket = 9;
}
