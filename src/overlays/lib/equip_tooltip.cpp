#include "angle.h"
#include "include_asm.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/look_at_transform_inlines.h"
#include "overlays/lib/equip_tooltip.h"
#include "overlays/lib/camera_vu0.h"
#include "overlays/lib/light_vu0.h"
#include "overlays/lib/model.h"
#include "overlays/lib/height_grid.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/tooltip_frame.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/dma_callbacks_inlines.h"
#include "overlays/lib/display_manager_inlines.h"
#include "main/debug.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "vu0.h"
#include "ee.h"
#include "main/resident_data.h"

typedef struct ByteClearOwnertext_004DD440
{
    u8 unk00[0xCB];
    u8 unkcb;
} ByteClearOwnertext_004DD440;

/** Number of A+D register writes that fill an object after its GIF tag. */
#define LIB_AD_WRITE_COUNT(type) ((sizeof(type) - sizeof(GsGifTag)) / sizeof(unsigned __int128))

/**
 * @brief Body of set_scale, which initialize also inlines.
 * @param unk3C77 Stored at 0x3C77.
 * @param scale_x Horizontal scale.
 * @param scale_y Vertical scale.
 * @param unk3C70 Stored at 0x3C70.
 */
inline void LibCameraContext::apply_scale(u8 unk3C77, float scale_x, float scale_y, s16 unk3C70)
{
    display_area.scale_x = scale_x;
    display_area.scale_y = scale_y;
    display_area.scaled = !(scale_x == 1.0f && scale_y == 1.0f);
    display_area.unk17 = unk3C77;
    unk3E65 = 0;
    unk3E66 = 0;
    unk3E68 = 0;
    display_area.unk10 = unk3C70;

    if (display_area.scaled)
    {
        lib_start_register_list(&buffers[1].environment.gif_tag, LIB_AD_WRITE_COUNT(LibDrawEnvironment));
    }

    resize_display_area();
}

// TODO: The camera's destructor inlines its base's, which text_0046AE20 and other modules keep out of line, so the
// base destructor is only inline in this unit.
inline LibLookAtTransform::~LibLookAtTransform()
{
}

// TODO: The game inlines the frame's destructor into the tooltip's, though the frame's copy is out of line too; a
// scoped auto_inline on its definition, placed first, is the only way I've found to get both.
#pragma push
#pragma auto_inline on
/** @brief Destroy the tooltip and its drawing storage. */
EquipTooltipFrame::~EquipTooltipFrame()
{
}
#pragma pop

/** @brief Destroy the text array, tooltip, and container bases. */
EquipFactorTooltip::~EquipFactorTooltip()
{
}

extern "C" void lib_factor_tooltip_hide(void* object)
{
    ByteClearOwnertext_004DD440* receiver = static_cast<ByteClearOwnertext_004DD440*>(object);
    receiver->unkcb = 0;
}

/**
 * @brief Show the factors of an allocation in the tooltip at a position, unless it's already showing; an invalid
 * allocation, one without the factor flag or one without factors hides it.
 * @param object Factor tooltip.
 * @param identifier One-based allocation ID.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param z Depth.
 */
extern "C" void lib_factor_tooltip_show(EquipFactorTooltip* object, s16 identifier, float x, float y, float z)
{
    if (object->unkab)
    {
        return;
    }

    LibGameState* state = reinterpret_cast<LibGameState*>(D_001B64F8);
    bool valid = false;

    if (identifier > 0 && identifier <= LIB_ALLOCATION_COUNT)
    {
        valid = true;
    }

    ItemCreationAllocationRecord* record;

    if (valid)
    {
        record = reinterpret_cast<ItemCreationAllocationRecord*>(&state->allocations[identifier - 1]);
    }
    else
    {
        record = 0;
    }

    if (record == 0 || !record->allocated)
    {
        object->unkab = 0;
        return;
    }

    u16 factors[8];
    s32 count = 0;
    u16* factor = factors;

    for (s32 i = 0; i < 8; i++)
    {
        u16 value = func_0040D930(record, i);

        if (value > 0 && value != 700)
        {
            *factor++ = value;
            count++;
        }
    }

    if (count == 0)
    {
        object->unkab = 0;
        return;
    }

    u32 base = g_field_runtime->text_banks[1].base_key;
    u16* name = factors;
    s32* id = object->factor_ids;

    for (s32 i = 0; i < 8; i++)
    {
        *id = i < count ? *name - 1 + base : 0;
        name++;
        id++;
    }

    object->position_x = x;
    object->position_y = y;
    object->position_z = z;
    object->unka0c = 1;
    object->unkab = 1;
}

/**
 * @brief Lay the tooltip out on the step after it was shown: size the factor texts to its depth, fit the frame around
 * them and keep it on screen; then fade it in.
 * @param first Unused.
 * @param second Unused.
 * @param third Unused.
 */
void EquipFactorTooltip::func_00412C40(bool first, bool second, bool third)
{
    switch (unka0c)
    {
    case 1:
    {
        s32 slot = g_field_runtime->text_banks[1].resource_slot;
        float width = 0.0f;
        float height = width;
        float scale = position_z / 24.0f;
        float spacing = 2.0f * scale;
        float step = position_z + spacing;
        float y = 6.0f;
        LibTextWidget* text = factor_texts;

        for (s32 i = 0; i < 8; i++, text++)
        {
            if (factor_ids[i])
            {
                lib_text_set_resource(text, slot, factor_ids[i], 0);
                text->unk18.unk04 = y;
                text->unk8c = spacing;
                text->draw_scale_y = scale;
                text->draw_scale = scale;
                text->unk3d = 1;
                LibTextExtent* extent = lib_text_measure_bounds(text);

                if (!(extent->width <= width))
                {
                    width = extent->width;
                }

                height += extent->height + spacing;
            }
            else
            {
                text->unk3d = 0;
            }

            y += step;
        }

        width += 12.0f;
        height += 12.0f;
        frame.unk18.unk08 = width;
        frame.unk18.unk0c = height;
        frame.needs_redraw = 1;
        float x = position_x;
        float top = position_y;
        float right = x + width + 16.0f;

        if (!(right <= g_field_runtime->unk524))
        {
            x -= right - g_field_runtime->unk524;
        }

        float bottom = top + height + 16.0f;

        if (!(bottom <= g_field_runtime->unk528))
        {
            top -= bottom - g_field_runtime->unk528;
        }

        if (top < position_y)
        {
            float above = position_y - 37.0f;

            if (!(above - 16.0f < height))
            {
                top = above - height;
            }
        }

        set_position(x, top);
        unkE0 = 0.0f;
        unka0c++;
        break;
    }

    case 2:
        unkE0 += 32.0f * field_rate(g_field_runtime);

        if (!(unkE0 < 128.0f))
        {
            unkE0 = 128.0f;
            unka0c = 0;
        }

        geometry_dirty = 1;
        break;
    }
}

/**
 * @brief Allocate the frame's drawing storage and mark it ready.
 * @param frame Tooltip frame.
 * @return Whether the storage was allocated.
 */
static inline bool lib_tooltip_frame_init(EquipTooltipFrame* frame)
{
    if (!lib_allocate_drawing_storage(&frame->unk40, 0x12))
    {
        return false;
    }

    frame->unk39 = 1;
    return true;
}

/**
 * @brief Set the tooltip up: an empty container with its frame and eight factor texts, hidden.
 * @param object Factor tooltip.
 * @return One, or zero when a drawing storage can't be allocated.
 */
extern "C" s32 lib_factor_tooltip_init(EquipFactorTooltip* object)
{
    lib_container_init(object, 1, 0.0f, 0.0f, 0, 0.0f, 0);

    if (!lib_tooltip_frame_init(&object->frame))
    {
        return 0;
    }

    lib_container_attach_widget(object, &object->frame);

    LibTextWidget* text = object->factor_texts;

    for (s32 i = 0; i < 8; i++, text++)
    {
        if (!lib_text_init_resource_rectangle(text, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f))
        {
            return 0;
        }

        text->unk18.unk00 = 6.0f;
        text->tint = 0;
        text->unkf9 = 0;
        lib_container_attach_widget(object, text);
    }

    object->unka0c = 0;
    object->unkab = 0;
    return 1;
}

/**
 * @brief Read a container's alpha, which scales its widgets' alpha.
 * @param container Container.
 * @return Alpha, 128 for opaque.
 */
static inline float lib_container_alpha(const LibContainer* container)
{
    return container->unkE0;
}

/**
 * @brief Pack an XYZ2 value.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param z Depth.
 * @return XYZ2 register value.
 */
static inline u64 lib_frame_xyz(s32 x, s32 y, s32 z)
{
    return (u64)z << 32 | ((u64)x | (u64)y << 16);
}

/** @brief Build the packet once: a background inset by two pixels, then a two-pixel border on each side. */
void EquipTooltipFrame::draw()
{
    if (!unk3b)
    {
        LibContainer* owner = container;
        LibCallbackTransform& transform = *owner;
        float alpha = (draw_alpha * lib_container_alpha(owner)) / 128.0f;
        float left = transform.translation.x + unk18.unk00;
        float top = transform.translation.y + unk18.unk04;
        s32 depth = transform.unka4;
        FieldRuntime* runtime = g_field_runtime;
        float scale_x = runtime->screen_scale_x;
        float offset_x = runtime->screen_offset_x;
        float scale_y = runtime->screen_scale_y;
        float offset_y = runtime->screen_offset_y;
        float right = left + unk18.unk08;
        float bottom = top + unk18.unk0c;
        u64 color = (u32)alpha << 24;
        u64* cursor = reinterpret_cast<u64*>(unk40.dma_address);
        packet = packet_tag = cursor;
        cursor[0] = 0x70000008;
        cursor[2] = GIF_TAG_NREG(14) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
        cursor[3] = 0x00F5555555515510;
        cursor[4] = 0x246;
        cursor[5] = color | 0xA0D0D0;
        s32 inner_top = (s32)(offset_y + (2.0f + top) * scale_y);
        s32 outer_top = (s32)(offset_y + top * scale_y);
        s32 inner_left = (s32)(offset_x + (2.0f + left) * scale_x);
        s32 outer_left = (s32)(offset_x + left * scale_x);
        s32 inner_bottom = (s32)(offset_y + scale_y * (bottom - 2.0f));
        s32 outer_bottom = (s32)(offset_y + scale_y * bottom);
        s32 inner_right = (s32)(offset_x + scale_x * (right - 2.0f));
        s32 outer_right = (s32)(offset_x + scale_x * right);
        cursor[6] = lib_frame_xyz(inner_left, inner_top, depth);
        cursor[7] = lib_frame_xyz(inner_right, inner_bottom, depth);
        cursor[8] = color | 0x80808;
        cursor[9] = lib_frame_xyz(outer_left, outer_top, depth);
        cursor[10] = lib_frame_xyz(outer_right, inner_top, depth);
        cursor[11] = lib_frame_xyz(outer_left, inner_top, depth);
        cursor[12] = lib_frame_xyz(inner_left, inner_bottom, depth);
        cursor[13] = lib_frame_xyz(inner_right, inner_top, depth);
        cursor[14] = lib_frame_xyz(outer_right, inner_bottom, depth);
        cursor[15] = lib_frame_xyz(outer_left, inner_bottom, depth);
        cursor[16] = lib_frame_xyz(outer_right, outer_bottom, depth);
        cursor[17] = 0;
        unk3b = 1;
    }
}
