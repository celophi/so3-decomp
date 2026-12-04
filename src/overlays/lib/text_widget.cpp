#include "angle.h"
#include "ee.h"
#include "gs.h"
#include "include_asm.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "overlays/lib/segment_vu0.h"
#include "overlays/lib/box_cull_vu0.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/quaternion_inlines.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/trig_vu0.h"
#include "overlays/lib/vector_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/lib/light_vu0.h"
#include "overlays/lib/render_channel.h"
#include "overlays/lib/scene.h"
#include "main/resident_data.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "clamp.h"
#include "overlays/lib/vector_inlines.h"
#include "main/system.h"
#include "main/utility.h"
#include "overlays/lib/item_allocation.h"

/** Partial text resource fields and the inherited redraw flag. */
typedef struct LibTextResourceState
{
    u8 pad00[0x3C];
    u8 redraw;
    u8 pad3d[0xCB];
    u32 source;
    u32 key;
    u8 flag;
    u8 pending;
} LibTextResourceState;

/** @brief Destroy the list receiver and its sentinel. */
inline LibListReceiver::~LibListReceiver()
{
}

// TODO: The container's destructor inlines LibCallbackTransform's, which text_0044ABE0 keeps out of line, so the base
// destructor is only inline in this unit.
inline LibCallbackTransform::~LibCallbackTransform()
{
}

extern "C" void func_004C74E0(LibTextWidget* object);

/**
 * @brief Point the text widget at a keyed text of one of the runtime's resource slots and lay it out once.
 * @param object Text widget.
 * @param slot Resource slot index.
 * @param key Key of the text in the slot's index.
 */
extern "C" void func_004C67C0(LibTextWidget* object, s32 slot, s32 key)
{
    object->resource_slot = &g_field_runtime->resource_slots[slot];
    object->unk100 = func_00465340(g_field_runtime, slot, key);
    object->unk70 = static_cast<u8*>(::operator new[](0x1000, 0));

    if (object->unk70)
    {
        func_004C74E0(object);
        delete[] object->unk70;
    }

    object->needs_redraw = 1;
}

/** @brief Lay the text out in the scratchpad and draw it, once. */
void LibClass178720::draw()
{
    if (unk100 == 0)
    {
        unk3b = 0;
        return;
    }

    if (!unk3b)
    {
        lib_restore_texture_cache(static_cast<LibRenderer*>(g_renderer));
        unk70 = reinterpret_cast<u8*>(0x70000000);
        func_004C74E0(this);
        draw_records(reinterpret_cast<LibDrawRecord*>(unk70), record_count);
        unk3b = 1;
    }
}

/**
 * @brief Set the text widget up for free text: no resource slot, a 1024 by 1024 area and storage for the records.
 * @param object Text widget.
 * @param capacity Record capacity.
 * @return Nonzero once the storage is allocated.
 */
extern "C" s32 func_004C6910(LibTextWidget* object, s32 capacity)
{
    object->set_rectangle(0.0f, 0.0f, 0.0f, 0.0f);
    object->unkfc = 0;
    object->pending = 0;

    if (!object->allocate_storage(0, capacity, 0, 0))
    {
        return 0;
    }

    object->unk18.unk0c = 1024.0f;
    object->unk18.unk08 = 1024.0f;
    object->resource_slot = 0;
    object->unk100 = 0;
    object->unk39 = 1;
    return 1;
}

typedef struct LibTextBoundsState
{
    u8 pad00[0x70];
    void* drawing;
    u8 pad74[0x40];
    u32 count;
    u8 padb8[0x30];
    LibTextExtent bounds;
    u8 padf8[0x10];
    u32 source;
    u32 key;
    u8 flag;
    u8 pending;
} LibTextBoundsState;

extern "C" s32 func_004C7D40(LibTextWidget* object, s32 source, u32 key, u8 flag);

/**
 * @brief Refresh the text layout and return its measured bounds.
 * @param object Text widget.
 * @return Stored bounds, or null when resource loading or allocation fails.
 */
extern "C" LibTextExtent* lib_text_measure_bounds(LibTextWidget* object)
{
    LibTextBoundsState* state = (LibTextBoundsState*)object;

    if (state->pending)
    {
        if (!func_004C7D40(object, state->source, state->key, state->flag))
        {
            return 0;
        }
    }

    state->drawing = ::operator new[](state->count * 32, 0);

    if (!state->drawing)
    {
        return 0;
    }

    func_004C74E0(object);
    delete[] (u8*)state->drawing;
    return &state->bounds;
}

/**
 * @brief Count the glyphs the widget's text lays out, expanding numbers, names and item names.
 * @param widget Text widget.
 * @return Number of glyphs.
 */
extern "C" s32 func_004C6A40(LibTextWidget* widget)
{
    u16 codes[0x80];
    s32 count = 0;
    const u8* text;

    if (widget->pending)
    {
        text = static_cast<const u8*>(func_00465340(g_field_runtime, widget->source, widget->key));
    }
    else
    {
        text = static_cast<const u8*>(widget->unk100);
    }

    while (*text)
    {
        s32 c = *text++;

        if (c & 0x80)
        {
            s32 code = (c & 0x7F) | (*text++ << 7);

            if (code & 0x4000)
            {
                switch (code)
                {
                case 0x4002:
                case 0x4008:
                case 0x401A:
                case 0x4020:
                    text++;
                    break;
                case 0x4005:
                case 0x4006:
                case 0x400A:
                case 0x400C:
                case 0x400E:
                case 0x4014:
                case 0x4015:
                case 0x401E:
                    text += 4;
                    break;
                case 0x4012:
                    count += widget->format_number_codes(codes, g_field_runtime->message_arguments[*text++]);
                    break;
                case 0x4013:
                case 0x4021:
                {
                    s32 index = *text++;

                    index = code == 0x4013 ? index : g_field_runtime->message_arguments[index];
                    count += func_00464040(widget, codes, func_004642E0(widget, index));
                    break;
                }
                case 0x4022:
                case 0x4023:
                {
                    s32 value = g_field_runtime->message_arguments[*text++];
                    u16 id = 0;
                    s32 variant = 0;

                    if (code == 0x4022)
                    {
                        u16 key = value;
                        bool valid = false;

                        if (key > 0 && key < 0x2EF)
                        {
                            valid = true;
                        }

                        if (valid)
                        {
                            id = value;
                        }
                    }
                    else
                    {
                        LibGameState* state = reinterpret_cast<LibGameState*>(D_001B64F8);
                        s16 identifier = value;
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

                        if (record != 0 && allocation_in_use(record))
                        {
                            id = record->definition_index() + 1;
                            variant = record->modification_number;
                        }
                    }

                    if (id)
                    {
                        count += func_00463E60(widget, codes, id, variant);
                    }

                    break;
                }
                case 0x4011:
                    while (*text)
                    {
                        text++;
                    }

                    text++;
                    break;
                case 0x401C:
                    while (*text)
                    {
                        count++;
                        text++;
                    }

                    text++;
                    break;
                case 0x401D:
                    count++;
                    text++;
                    break;
                }

                continue;
            }
        }

        count++;
    }

    return count;
}

extern "C" void lib_text_set_resource(LibTextWidget* object, s32 slot, u32 key, u8 flag)
{
    LibTextResourceState* state = (LibTextResourceState*)object;
    state->source = slot;
    state->key = key;
    state->flag = flag;
    state->pending = 1;
    state->redraw = 1;
}

/**
 * @brief Lay the text out and draw it, once: in the scratchpad, or in a heap block when it has more than 0x200
 *        glyphs.
 */
void LibTextWidget::draw()
{
    if (unk100 == 0)
    {
        unk3b = 0;
        return;
    }

    if (!unk3b)
    {
        if ((u32)unkb4 > 0x200)
        {
            unk70 = new (0) u8[unkb4 * sizeof(LibDrawRecord)];

            if (unk70 == 0)
            {
                return;
            }
        }
        else
        {
            lib_restore_texture_cache(static_cast<LibRenderer*>(g_renderer));
            unk70 = reinterpret_cast<u8*>(0x70000000);
        }

        func_004C74E0(this);
        draw_records(reinterpret_cast<LibDrawRecord*>(unk70), record_count);
        func_004C7010();

        if ((u32)unkb4 > 0x200)
        {
            delete[] unk70;
        }

        unk3b = 1;
    }
}

/**
 * @brief Step the animation of every glyph that is animated and started before the widget's time.
 * @param object Text widget.
 * @return Whether a glyph was stepped.
 */
static inline bool step_glyphs(LibTextWidget* object)
{
    LibClass178780* batch = static_cast<LibClass178780*>(object->unkfc);
    bool stepped = false;

    if (batch != 0 && batch->glyph_count > 0)
    {
        LibGlyphDraw6C* glyph = batch->glyphs;

        for (s32 i = 0; i < static_cast<LibClass178780*>(object->unkfc)->glyph_capacity; i++, glyph++)
        {
            if (glyph->unk60 && (u32)object->unk74 > glyph->unk64)
            {
                glyph->step();
                stepped = true;
            }
        }
    }

    return stepped;
}

/** @brief Load the pending text resource, then step the glyph animations and redraw when one moved. */
void LibTextWidget::func_00413D20()
{
    if (pending && !func_004C7D40(this, source, key, flag))
    {
        return;
    }

    if (step_glyphs(this))
    {
        needs_redraw = 1;
    }
}

/** Glyph placement record in a text resource: position, then the scale pair the glyph draws with. */
struct LibGlyphSource
{
    float x;
    float y;
    u8 unk08[0xC];
    float unk14;
    float unk18;
};

/**
 * @brief Write the visible glyphs of the widget's batch into its packet storage and chain the storage after the
 *        widget's packet tag.
 */
void LibTextWidget::func_004C7010()
{
    LibClass178780* batch = static_cast<LibClass178780*>(unkfc);

    if (batch != 0 && batch->glyph_count > 0)
    {
        s32 drawn = 0;
        u64* start = reinterpret_cast<u64*>(batch->storage.dma_address);
        u64* cursor = start;
        cursor += 2;
        LibContainer* owner = container;
        LibVector4 origin;
        origin.x = owner->translation.x + unk18.unk00 - unk78;
        origin.y = owner->translation.y + unk18.unk04 - unk7c;
        LibContainer* parent = container;
        u32 depth = parent->unka4 + 5;
        float scale = draw_alpha * container_alpha(parent) / 128.0f;
        LibGlyphDraw6C* glyph = static_cast<LibClass178780*>(unkfc)->glyphs;

        for (s32 i = 0; i < static_cast<LibClass178780*>(unkfc)->glyph_capacity; i++, glyph++)
        {
            if (glyph->unk60 && glyph->unk64 < reinterpret_cast<u32>(unk74))
            {
                const LibGlyphSource* source = reinterpret_cast<const LibGlyphSource*>(glyph->unk64);
                glyph->set_position(source->x, source->y);
                glyph->unk30 = source->unk14;
                glyph->unk34 = source->unk18;
                func_004535B0(glyph, &cursor, &origin, depth, scale, 0);
                drawn++;
            }
        }

        if (drawn > 0)
        {
            s32 address = reinterpret_cast<u32>(start) & 0x0FFFFFFF;
            *packet_tag = DMA_TAG(*reinterpret_cast<u16*>(packet_tag), DMA_TAG_ID_NEXT, address);
            *start = DMA_TAG((reinterpret_cast<u32>(cursor) - reinterpret_cast<u32>(start + 2)) / LIB_DRAW_QWORD_SIZE, DMA_TAG_ID_END, 0);
            packet_tag = start;
        }
    }
}

/**
 * @brief Step the animation of every glyph that is animated and started before the widget's time.
 * @param object Text widget.
 * @return Whether a glyph was stepped.
 */
extern "C" bool func_004C71E0(LibTextWidget* object)
{
    return step_glyphs(object);
}

/**
 * @brief Pick 0x200020 for codes whose low four bits are below 14, else 0x200030.
 * @param code Code.
 * @return Selected value.
 */
extern "C" s32 func_00451B60(s32 code);

/**
 * @brief Lay out a pad-button glyph as a record at the pen and bind an animated glyph slot of the widget's batch to
 *        it, reusing the slot already bound to this text position.
 * @param widget Text widget.
 * @param text Text position of the glyph code.
 */
extern "C" void func_004C7290(LibTextWidget* widget, const u8* text)
{
    LibGlyphDraw6C* candidate;
    LibClass178780* batch;
    LibDrawRecord* record = widget->next_record;
    s32 glyph = func_00464EF0(g_field_runtime, *text);

    record->code = 0x401D;
    record->left = widget->pen_x;
    record->top = widget->pen_y;
    record->unk14.scale = widget->draw_scale;
    record->scale_y = widget->draw_scale_y;
    u32 size = func_00451B60(glyph);
    record->right = widget->pen_x + (float)(size & 0xFFFF) * widget->draw_scale;
    float height = (float)(size >> 16) * widget->draw_scale_y;
    record->bottom = widget->pen_y + height;
    widget->line_height = height;

    if (height < widget->min_height)
    {
        widget->min_height = height;
    }

    if (height > widget->max_height)
    {
        widget->max_height = height;
    }

    widget->pen_x = widget->unk90 + (widget->next_record->right + widget->unk88);
    widget->next_record++;
    widget->record_count++;
    batch = static_cast<LibClass178780*>(widget->unkfc);

    if (batch == 0)
    {
        return;
    }

    LibGlyphDraw6C* slot = 0;
    candidate = batch->glyphs;

    for (s32 i = 0; i < batch->glyph_capacity; i++, candidate++)
    {
        if (candidate->unk60)
        {
            if (candidate->unk68 == reinterpret_cast<u32>(text))
            {
                slot = candidate;
                break;
            }
        }
        else if (slot == 0)
        {
            slot = candidate;
        }
    }

    if (slot == 0)
    {
        return;
    }

    if (!slot->unk60)
    {
        batch->glyph_count++;
        slot->unk60 = 1;
        slot->unk68 = reinterpret_cast<u32>(text);
        slot->set_display_chunk(glyph + 0x22);
        slot->start(0);
    }

    slot->set_position(record->left, record->top);
    slot->unk30 = record->unk14.scale;
    slot->unk34 = record->scale_y;
    slot->unk64 = reinterpret_cast<u32>(record);
}

extern "C" void func_00463DD0(LibDrawWidget* widget, u16 id, s32 variant);

/**
 * @brief Lay the widget's text out line by line into its records, applying the style codes, and restore the style the
 *        text started with.
 * @param widget Text widget.
 */
extern "C" void func_004C74E0(LibTextWidget* widget)
{
    u32 tint = widget->tint;
    float scale = widget->draw_scale;
    float scale_y = widget->draw_scale_y;
    s32 align = widget->horizontal_align;
    float spacing = widget->unk88;
    float line_spacing = widget->unk8c;
    s32 total = 0;
    bool more = true;

    widget->pen_y = 0.0f;
    const u8* text = static_cast<const u8*>(widget->unk100);
    LibDrawRecord* records = reinterpret_cast<LibDrawRecord*>(widget->unk70);

    do
    {
        widget->begin_layout(records, widget->pen_y);

        for (;;)
        {
            s32 code = *text++;

            // TODO: The game sign-extends the code before this test, which a compare with a long zero gives.
            if (code == 0L)
            {
                more = false;
                break;
            }

            if (code & 0x80)
            {
                code = (code & 0x7F) | (*text++ << 7);

                if (code & 0x4000)
                {
                    switch (code)
                    {
                    case 0x4000:
                    case 0x4001:
                        goto line_end;
                    case 0x4002:
                        widget->horizontal_align = *text++;
                        break;
                    case 0x4003:
                        widget->horizontal_align = align;
                        break;
                    case 0x4005:
                    case 0x4006:
                    case 0x4014:
                    case 0x4015:
                    case 0x401E:
                        text += 4;
                        break;
                    case 0x401A:
                    case 0x4020:
                        text++;
                        break;
                    case 0x4008:
                        widget->tint = widget->get_palette_color(*text++);
                        break;
                    case 0x4009:
                        widget->tint = tint;
                        break;
                    case 0x400A:
                    {
                        float factor;
                        u8* bytes = reinterpret_cast<u8*>(&factor);

                        bytes[0] = text[0];
                        bytes[1] = text[1];
                        bytes[2] = text[2];
                        bytes[3] = text[3];
                        text += 4;
                        widget->draw_scale = factor * scale;
                        widget->draw_scale_y = factor * scale_y;
                        break;
                    }
                    case 0x400B:
                        widget->draw_scale = scale;
                        widget->draw_scale_y = scale_y;
                        break;
                    case 0x400C:
                    {
                        u8* bytes = reinterpret_cast<u8*>(&widget->unk88);

                        bytes[0] = text[0];
                        bytes[1] = text[1];
                        bytes[2] = text[2];
                        bytes[3] = text[3];
                        text += 4;
                        break;
                    }
                    case 0x400D:
                        widget->unk88 = spacing;
                        break;
                    case 0x400E:
                    {
                        u8* bytes = reinterpret_cast<u8*>(&widget->unk8c);

                        bytes[0] = text[0];
                        bytes[1] = text[1];
                        bytes[2] = text[2];
                        bytes[3] = text[3];
                        text += 4;
                        break;
                    }
                    case 0x400F:
                        widget->unk8c = line_spacing;
                        break;
                    case 0x4010:
                        widget->begin_run();
                        break;
                    case 0x4011:
                    {
                        const u8* start = text;

                        while (*text)
                        {
                            text++;
                        }

                        widget->end_run(const_cast<u8*>(start), text - start);
                        text++;
                        break;
                    }
                    case 0x4012:
                        widget->add_number(g_field_runtime->message_arguments[*text++]);
                        break;
                    case 0x4013:
                    case 0x4021:
                    {
                        s32 index = *text++;

                        index = code == 0x4013 ? index : g_field_runtime->message_arguments[index];
                        widget->add_text(func_004642E0(widget, index));
                        break;
                    }
                    case 0x4022:
                    case 0x4023:
                    {
                        s32 value = g_field_runtime->message_arguments[*text++];
                        u16 id = 0;
                        s32 variant = 0;

                        if (code == 0x4022)
                        {
                            id = value;
                        }
                        else
                        {
                            LibGameState* state = reinterpret_cast<LibGameState*>(D_001B64F8);
                            s16 identifier = value;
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

                            if (record != 0 && allocation_in_use(record))
                            {
                                id = record->definition_index() + 1;
                                variant = record->modification_number;
                            }
                        }

                        func_00463DD0(widget, id, variant);
                        break;
                    }
                    case 0x401C:
                    {
                        const u8* start = text;

                        while (*text)
                        {
                            text++;
                        }

                        widget->add_number_record(const_cast<u8*>(start), text - start);
                        text++;
                        break;
                    }
                    case 0x401D:
                        func_004C7290(widget, text++);
                        break;
                    }

                    continue;
                }
            }

            widget->add_glyph(code);
        }

    line_end:
        if (widget->record_count > 0)
        {
            widget->func_004637A0(records, widget->record_count);
            records += widget->record_count;
            total += widget->record_count;
        }
    } while (more);

    widget->align_records_vertically(reinterpret_cast<LibDrawRecord*>(widget->unk70), total);
    widget->unk74 = reinterpret_cast<u8*>(records);
    widget->record_count = total;
    widget->tint = tint;
    widget->draw_scale = scale;
    widget->draw_scale_y = scale_y;
    widget->unk88 = spacing;
    widget->unk8c = line_spacing;
    widget->horizontal_align = align;
}

/**
 * @brief Count what the widget's text holds: glyphs found in its resource (or the runtime's first slot) and
 *        missing ones, the space control codes add, line breaks, quoted string bytes and button glyphs.
 * @param widget Text widget.
 */
extern "C" void func_004C79C0(LibTextWidget* widget)
{
    widget->unkb0 = 0;
    widget->unkac = 0;
    widget->unka8 = 0;
    widget->unka4 = 0;
    widget->glyph_count = 0;
    widget->unkb4 = 0;
    const u8* text = static_cast<const u8*>(widget->unk100);

    while (*text)
    {
        s32 code = *text++;

        if (code & 0x80)
        {
            code = (code & 0x7F) | (*text++ << 7);

            if (code & 0x4000)
            {
                switch (code)
                {
                case 0x4002:
                case 0x4008:
                case 0x401A:
                case 0x4020:
                    text++;
                    break;
                case 0x4005:
                case 0x4006:
                case 0x400A:
                case 0x400C:
                case 0x400E:
                case 0x4014:
                case 0x4015:
                case 0x401E:
                    text += 4;
                    break;
                case 0x4012:
                    text++;
                    widget->unka4 += 11;
                    break;
                case 0x4013:
                case 0x4021:
                    text++;
                    widget->unka4 += 0x20;
                    break;
                case 0x4022:
                case 0x4023:
                    text++;
                    widget->unka8 += 0x40;
                    break;
                case 0x4010:
                    widget->unkb4++;
                    widget->unkac++;
                    break;
                case 0x4011:
                    while (*text)
                    {
                        text++;
                        widget->unkb0++;
                    }

                    text++;
                    break;
                case 0x401C:
                    widget->unkb4++;
                    widget->unkac++;

                    while (*text)
                    {
                        text++;
                        widget->unkb0++;
                    }

                    text++;
                    break;
                case 0x401D:
                    text++;
                    widget->unkb4++;
                    widget->glyph_count++;
                    break;
                }

                continue;
            }
        }

        s32 index;
        LibManagedResourceSlot* slot;

        slot = widget->resource_slot;
        index = code - 1;

        if (slot->flag)
        {
            if (code <= 300)
            {
                slot = &g_field_runtime->resource_slots[0];
            }
            else
            {
                index -= 300;
            }
        }

        if (index < slot->loaded)
        {
            widget->unka4++;
        }
        else
        {
            widget->unka8++;
        }
    }

    widget->unkb4 += widget->unka4 + widget->unka8;
}

/**
 * @brief Hand the widget's attached object to the resident release queue, then release its drawing storage.
 * @param widget Widget to clear.
 */
static inline void lib_text_release_glyphs(LibTextWidget* widget)
{
    if (widget->unkfc != 0)
    {
        resident_enqueue_object(g_resident_release_queues, widget->unkfc);
        widget->unkfc = 0;
    }

    widget->release_storage();
}

/**
 * @brief Hand the widget's attached object to the resident release queue, then release its drawing storage.
 * @param widget Widget to clear.
 */
extern "C" void func_004C7D00(LibTextWidget* widget)
{
    lib_text_release_glyphs(widget);
}

/**
 * @brief Allocate a glyph batch's drawing storage and glyph states for a glyph count.
 * @param batch Glyph batch.
 * @param count Number of glyphs.
 * @return Whether both allocations succeeded.
 */
static inline bool lib_glyph_batch_init(LibClass178780* batch, s32 count)
{
    batch->glyph_capacity = count;
    batch->glyph_count = 0;

    if (count > 0)
    {
        if (!lib_allocate_drawing_storage(&batch->storage, (u32)(count * 0x70 + 0x10) / 8))
        {
            return 0;
        }

        batch->glyphs = new (0) LibGlyphDraw6C[count];

        if (batch->glyphs == 0)
        {
            return 0;
        }
    }

    return 1;
}

/**
 * @brief Allocate drawing storage and glyph states for a glyph count.
 * @param count Number of glyphs.
 * @return One on success, or zero when an allocation fails.
 */
s32 LibClass178780::init(s32 count)
{
    glyph_capacity = count;
    glyph_count = 0;

    if (count > 0)
    {
        if (!lib_allocate_drawing_storage(&storage, (u32)(count * 0x70 + 0x10) / 8))
        {
            return 0;
        }

        glyphs = new (0) LibGlyphDraw6C[count];

        if (glyphs == 0)
        {
            return 0;
        }
    }

    return 1;
}

/**
 * @brief Measure the widget's text.
 * @param object Text widget.
 */
extern "C" void func_004C79C0(LibTextWidget* object);

/**
 * @brief Point the text widget at a keyed text of a resource slot: measure it, allocate its drawing storage and its
 *        glyph states. Slot or key zero leaves the widget without text.
 * @param object Text widget.
 * @param slot Resource slot index.
 * @param key Key of the text in the slot's index.
 * @param flag Nonzero to reset the drawing state first.
 * @return One, or zero when an allocation failed.
 */
extern "C" s32 func_004C7D40(LibTextWidget* object, s32 slot, u32 key, u8 flag)
{
    object->unk39 = 0;
    lib_text_release_glyphs(object);

    if (flag)
    {
        object->reset_drawing_state();
    }

    // TODO: The game sign-extends the slot before testing it, which a compare with a long zero gives; I don't know
    // what the original compared against.
    if (slot == 0L || key == 0)
    {
        object->unk100 = 0;
    }
    else
    {
        object->resource_slot = &g_field_runtime->resource_slots[slot];
        object->unk100 = func_00465340(g_field_runtime, slot, key);
        func_004C79C0(object);

        if (!object->allocate_storage(object->unka4, object->unka8, object->unkac, object->unkb0))
        {
            return 0;
        }

        if (object->glyph_count > 0)
        {
            object->unkfc = new (0) LibClass178780;

            if (object->unkfc == 0)
            {
                return 0;
            }

            s32 count = object->glyph_count;

            if (!lib_glyph_batch_init(static_cast<LibClass178780*>(object->unkfc), count))
            {
                return 0;
            }
        }
    }

    object->pending = 0;
    object->unk39 = 1;
    return 1;
}

/** @brief Initialize the drawing state and clear both trailing words. */
LibGlyphDraw6C::LibGlyphDraw6C()
{
    unk64 = 0;
    unk68 = 0;
}

typedef struct LibTextRectangleState
{
    u8 pad00[0xF8];
    u8 flag;
    u8 padf9[3];
    void* allocation;
    u8 pad100[0x11];
    u8 pending;
} LibTextRectangleState;

/**
 * @brief Initialize the text rectangle and clear its allocation and pending flag.
 * @param object Text widget.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Rectangle width.
 * @param height Rectangle height.
 */
extern "C" void lib_text_init_rectangle(LibTextWidget* object, float x, float y, float width, float height)
{
    LibTextRectangleState* state = (LibTextRectangleState*)object;
    object->set_rectangle(x, y, width, height);
    state->allocation = 0;
    state->pending = 0;
}

/**
 * @brief Initialize the text rectangle and immediately load its resource.
 * @param object Text widget.
 * @param slot Resource source word.
 * @param key Text resource key.
 * @param flag Text slot state flag.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Rectangle width.
 * @param height Rectangle height.
 * @return Resource initialization status.
 */
extern "C" s32 lib_text_init_resource_rectangle(LibTextWidget* object, s32 slot, s32 key, u8 flag, float x, float y, float width, float height)
{
    LibTextRectangleState* state = (LibTextRectangleState*)object;
    state->flag = flag;
    object->set_rectangle(x, y, width, height);
    state->allocation = 0;
    state->pending = 0;
    return func_004C7D40(object, slot, key, 0);
}

/** @brief Delete the attached list object, then destroy the drawing widget. */
inline LibTextWidget::~LibTextWidget()
{
    if (unkfc != 0)
    {
        delete unkfc;
        unkfc = 0;
    }
}

/** @brief Destroy the text widget. */
LibClass178720::~LibClass178720()
{
}

/** @brief Free the glyphs and the drawing storage. */
LibClass178780::~LibClass178780()
{
    if (glyphs != 0)
    {
        delete[] glyphs;
        glyphs = 0;
    }
}

// TODO: The light's destructor inlines its base's, which text_0046AE20 keeps out of line, so the base destructor is
// only inline in this unit.
/** @brief Destroy the look-at transform. */
inline LibLookAtTransform::~LibLookAtTransform()
{
}
