#include "include_asm.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "vu0.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/multiline_text.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/panel.h"
#include "main/resident_data.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/vector_inlines.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/character_names.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/model_packet.h"
#include "overlays/lib/grid_bounds_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/widget_aggregate.h"
#include "overlays/lib/message_window.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/widget_aggregate_inlines.h"
#include "overlays/lib/label_widgets_inlines.h"
#include "overlays/lib/string_label_inlines.h"
#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/lib/indicators_inlines.h"
#include "overlays/lib/marker_inlines.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/text_widget.h"

/** Partial text resource fields and the inherited redraw flag. */
struct LibMultilineResourceState
{
    u8 pad00[0x3C];
    u8 redraw;
    u8 pad3d[0xCB];
    u32 source;
    u32 key;
    u8 flag;
    u8 pending;
    u8 pad112[0x432];
    u32 mode;
};

void notify_restart(void* object);

void notify_end(void* object);

void notify_voice_code(void* object);

void notify_event_code(void* object);

void notify_event_wait_code(void* object);

void notify_page_wait(void* object);

s32 func_00451B90(s32 code);

/**
 * @brief Test whether the speaker's mouth should move: mouth movement is on (text code 0x4020 turns it off) and
 *        func_00451B90 accepts the last character code laid out.
 * @return The func_00451B90 result, or zero while mouth movement is off.
 */
s32 LibMultilineText::is_speaking()
{
    s32 result = 0;

    if (unk57a)
    {
        result = func_00451B90(unk564);
    }

    return result;
}

void lib_multiline_text_set_resource(LibMultilineText* object, u32 source, s32 key, u32 mode, u32 flag)
{
    LibMultilineResourceState* state = (LibMultilineResourceState*)object;
    state->source = source;
    state->key = key;
    state->mode = mode;
    state->flag = flag;
    state->pending = 1;
    state->redraw = 1;
}

/** @brief Draw the laid-out records once, then finish the text widget's drawing. */
void LibMultilineText::draw()
{
    if (!packet_ready)
    {
        s32 count = (u32)(unk74 - unk70) / sizeof(LibDrawRecord);

        if (count > 0)
        {
            draw_records(reinterpret_cast<LibDrawRecord*>(unk70), count);
            func_004C7010();
            packet_ready = 1;
        }
    }
}

/** @brief Read records and run their control codes, until a glyph's delay, a control code or the text's end stops it. */
inline void LibMultilineText::show_next_records()
{
    for (;;)
    {
        u8 fast = (mode & 1) || unk575;
        LibDrawRecord* record = reinterpret_cast<LibDrawRecord*>(unk74);
        // TODO: The game sign-extends the code to 64 bits before testing it; this cast is the only spelling I've found.
        s32 end = record->code;

        if ((s64)end == 0)
        {
            unk564 = 0;
            unk550 = -1;
            notify_end();
            return;
        }

        unk74 = reinterpret_cast<u8*>(record + 1);
        u16 code = record->code;

        if (code & 0x4000)
        {
            switch (code)
            {
            case 0x4000:
            {
                func_00460750();

                if (++line_index >= 0x100)
                {
                    continue;
                }

                line_bottom += line_heights[line_index];
                float overflow = line_bottom - unk7c - rect.height;

                if (overflow <= 0.0f)
                {
                    continue;
                }

                scroll_target = unk7c + overflow;
                scroll_speed = overflow / 10.0;
                unk550 = 2;
                return;
            }
            case 0x4001:
                unk118 = record->unk10;
                unk568 = 0;
                unk550 = 5;
                return;
            case 0x4004:
                if (!fast)
                {
                    unk564 = 0;

                    LibPageWaitIcon* icon = wait_icon;

                    if (icon)
                    {
                        icon->fading_out = 0;
                        icon->fade_state = 1;
                    }

                    if (!(mode & 2))
                    {
                        unk550 = 3;
                        return;
                    }

                    notify_page_wait();
                    waiting = 1;
                    unk550 = 4;
                    return;
                }

                wait_time = 60.0f * unk528;
                unk55c = 1;
                unk550 = 1;
                return;
            case 0x4005:
                if (mode & 0x10)
                {
                    continue;
                }

                wait_time = 60.0f * record->unk14.scale;
                unk55c = 1;
                unk550 = 1;
                return;
            case 0x4006:
                if (mode & 4)
                {
                    continue;
                }

                char_delay = base_char_delay / 4.0f / 0.05f * (record->unk14.scale / 4.0f);
                continue;
            case 0x4007:
                if (mode & 4)
                {
                    continue;
                }

                char_delay = base_char_delay / 4.0f;
                continue;
            case 0x4014:
                notify_event_code(record->color);
                continue;
            case 0x4015:
                notify_event_wait_code(record->color);
                waiting = 1;
                unk550 = 4;
                return;
            case 0x4016:
                unk575 = 1;
                continue;
            case 0x4017:
                unk575 = 0;
                continue;
            case 0x401E:
                notify_voice_code(record->values[0], record->values[1], record->glyph);
                continue;
            case 0x4020:
                unk57a = record->value;
                continue;
            }
        }
        else
        {
            unk564 = code;

            if (!fast && unk577)
            {
                continue;
            }

            if (char_delay <= 0.0f)
            {
                continue;
            }

            wait_time = 60.0f * char_delay;
            unk55c = 1;
            unk550 = 1;
            return;
        }
    }
}

/**
 * @brief Run the text one frame: finish a pending resource load, track the advance button, run the current wait or
 *        scroll, then show the next records unless it still waits.
 */
void LibMultilineText::update_widget()
{
    if (pending && func_004614E0(source, key, resource_mode, flag) == 0)
    {
        return;
    }

    func_004C71E0();
    FieldRuntime* runtime = g_field_runtime;
    u16 confirm = runtime->button_map->buttons[0] | runtime->button_map->buttons[1];
    u16 held = runtime->inputs[pad_index].held;
    u16 pressed = runtime->inputs[pad_index].pressed;

    switch (unk568)
    {
    case 0:
        unk577 = 0;
        unk570 = 0.0f;
        unk56c = 0;
        unk568++;
    case 1:
        if (pressed & confirm)
        {
            if (!(mode & 0x20) && unk570 < 12.0f && unk56c > 0)
            {
                unk577 = 1;
            }

            unk56c++;
            unk570 = 0.0f;
            unk568++;
        }

        break;
    case 2:
        if (!(held & confirm))
        {
            unk577 = 0;
            unk570 = 0.0f;
            unk568--;
        }

        break;
    }

    unk570 += field_rate(g_field_runtime);

    switch (unk550)
    {
    case 5:
        unk548 = 0;
        func_00460750();
        unk74 = unk70;
        line_index = 0;
        unk564 = 0;
        line_bottom = line_heights[0];
        unk7c = 0.0f;
        unk550 = 0;
        notify_restart();
        break;
    case 1:
    {
        // TODO: Written this way round for the target's movn into the pressed register.
        pressed = unk55c == 0 ? pressed : held;

        if ((mode & 0x21) || unk575 || !(pressed & confirm))
        {
            wait_time -= field_rate(g_field_runtime);
        }
        else
        {
            wait_time = 0.0f;
        }

        if (wait_time <= 0.0f)
        {
            if (!unk55c)
            {
                unk577 = 0;
            }

            unk550 = 0;
        }

        break;
    }
    case 3:
        if (pressed & confirm)
        {
            LibPageWaitIcon* icon = wait_icon;

            if (icon)
            {
                icon->fading_out = 1;
                icon->fade_state = 1;
            }

            unk577 = 0;
            unk550 = 0;
        }

        break;
    case 2:
    {
        float step = scroll_speed * field_rate(g_field_runtime);

        if (unk577)
        {
            step *= 2.0f;
        }

        unk7c += step;

        if (!(unk7c < scroll_target))
        {
            unk7c = scroll_target;
            unk550 = 0;
        }

        break;
    }
    case 4:
        if (!waiting)
        {
            LibPageWaitIcon* icon = wait_icon;

            if (icon)
            {
                icon->fading_out = 1;
                icon->fade_state = 1;
            }

            unk577 = 0;
            unk550 = 0;
        }

        break;
    }

    if (unk550 == 0)
    {
        show_next_records();
    }

    needs_redraw = 1;
}

extern LibGameState* g_game_state;

/**
 * @brief Count the glyphs a text lays out, expanding numbers, names and item names, up to its end code.
 * @param source Encoded text.
 * @return Number of glyphs.
 */
s32 LibDrawWidget::func_0045FE90(const u8* source)
{
    u16 codes[64];
    s32 count = 0;
    const u8* text = source;

    for (;;)
    {
        s32 c = *text++;

        if (c & 0x80)
        {
            u16 code = (c & 0x7F) | (*text++ << 7);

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
                    text += 4;
                    break;
                case 0x4011:
                    while (*text)
                    {
                        text++;
                    }

                    text++;
                    break;
                case 0x4012:
                    count += format_number_codes(codes, g_field_runtime->message_arguments[*text++]);
                    break;
                case 0x4013:
                case 0x4021:
                {
                    s32 index = *text++;

                    index = code == 0x4013 ? index : g_field_runtime->message_arguments[index];

                    count += func_00464040(codes, func_004642E0(this, index));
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
                        LibGameState* state = reinterpret_cast<LibGameState*>(g_game_state);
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

                    count += func_00463E60(codes, id, variant);
                    break;
                }
                case 0x401C:
                    while (*text)
                    {
                        text++;
                    }

                    text++;
                    count++;
                    break;
                case 0x401D:
                    text++;
                    count++;
                    break;
                case 0x401F:
                    // TODO: A goto out of the switch is what puts the shared count++ block before the return like the game.
                    goto end;
                }

                continue;
            }
        }

        count++;
    }

end:
    return count;
}

/**
 * @brief Work out the extra spacing that spreads a run of draw records to the widget's width.
 * @param first First record of the run.
 * @param last Last record of the run.
 * @return Extra spacing per glyph record, at most three, or zero when the run already fills the width.
 */
float LibDrawWidget::func_004601F0(LibDrawRecord* first, LibDrawRecord* last)
{
    float spacing = 0.0f;
    s32 count = 0;
    float right = 0.0f;

    for (LibDrawRecord* record = first; record <= last; record++)
    {
        if (!(record->code & 0x4000))
        {
            right = record->right;
            count++;
        }
        else if (record->code == 0x401C)
        {
            right = record->right;
        }
    }

    if (right > 0.0f && count > 0)
    {
        float extra = rect.width - right;

        if (extra > 0.0f)
        {
            spacing = extra / count;

            if (spacing > 3.0f)
            {
                spacing = 3.0f;
            }
        }
    }

    return spacing;
}

/**
 * @brief Find where a laid-out line may break: walk back from the last record while the glyph classes on either side
 *        must stay together.
 * @param first First record of the line.
 * @param last Record the line would break at.
 * @return Record to break at.
 */
LibDrawRecord* LibMultilineText::func_004602B0(LibDrawRecord* first, LibDrawRecord* last)
{
    s32 next = 0;
    bool joined = false;
    s32 count = 0;
    LibDrawRecord* record = last;

    for (;; count++, record--)
    {
        if (record == first)
        {
            return last;
        }

        s32 kind;
        s32 code = record->code;

        if (code & 0x4000)
        {
            if (code == 0xFFFF)
            {
                kind = 9;
            }
            else if (code == 0x401C)
            {
                kind = 14;
            }
            else if (code == 0x401D)
            {
                kind = 15;
            }
            else
            {
                if (code == 0x4019)
                {
                    break;
                }

                if (code == 0x4018)
                {
                    joined = true;
                }

                continue;
            }
        }
        else if (code == 11)
        {
            kind = 0;
        }
        else if (code == 12)
        {
            kind = 1;
        }
        else if (code > 0 && code < 11)
        {
            kind = 2;
        }
        else if (code >= 13 && code < 0x42)
        {
            kind = 3;
        }
        else if (code == 0x42)
        {
            kind = 10;
        }
        else if (code == 0x9D || code == 0x11B)
        {
            kind = 4;
        }
        else if (code >= 0x43 && code < 0x4D)
        {
            kind = 5;
        }
        else if (code >= 0x4D && code < 0x93)
        {
            kind = 6;
        }
        else if (code >= 0x94 && code < 0x9D)
        {
            kind = 7;
        }
        else if (code >= 0x93 && code < 0xE5)
        {
            kind = 8;
        }
        else if (code == 0xE8 || code == 0xE9)
        {
            kind = 9;
        }
        else if (code == 0x102)
        {
            kind = 3;
        }
        else if (code >= 0xEA && code < 0x107)
        {
            kind = 10;
        }
        else if (code >= 0x107 && code < 0x114)
        {
            kind = 11;
        }
        else if (code == 0x114)
        {
            kind = 16;
        }
        else if (code >= 0x114 && code < 0x125)
        {
            kind = 12;
        }
        else
        {
            kind = 13;
        }

        if (count == 0 && kind == 9)
        {
            return record + 1;
        }

        if (count == 0 || kind == 11 || joined)
        {
            next = kind;
            joined = false;
            continue;
        }

        if (kind == next)
        {
            if (kind == 6)
            {
                return record + 1;
            }

            continue;
        }

        switch (next)
        {
        case 0:
        case 1:
            if (kind == 2 || kind == 3)
            {
                next = kind;
                continue;
            }

            break;
        case 2:
            if (kind == 0 || kind == 1)
            {
                next = kind;
                continue;
            }

            break;
        case 4:
        case 5:
        case 7:
        case 10:
            next = kind;
            continue;
        case 6:
            switch (kind)
            {
            case 4:
            case 5:
                next = kind;
                continue;
            case 13:
                if (unk558 < 2)
                {
                    break;
                }

                next = kind;
                continue;
            }

            break;
        case 8:
            switch (kind)
            {
            case 4:
            case 7:
                next = kind;
                continue;
            case 13:
                if (unk558 < 2)
                {
                    break;
                }

                next = kind;
                continue;
            }

            break;
        case 13:
            if (unk558 < 2)
            {
                break;
            }

            if (kind == 2)
            {
                next = kind;
                continue;
            }

            if (kind == 6 && (code == 0x51 || code == 0x7E))
            {
                continue;
            }

            break;
        case 14:
            next = kind;
            continue;
        case 16:
            switch (kind)
            {
            case 1:
            case 3:
                next = kind;
                continue;
            }

            break;
        case 3:
            if (kind == 16)
            {
                next = kind;
                continue;
            }

            break;
        }

        return record + 1;

    }

    return record;
}

/** A decoded text code in the scratchpad: the code, a count or length, and its argument. */
struct LibTextRecord
{
    u16 code;
    u16 extra;

    union
    {
        u32 value;
        float number;
        const u8* text;
        u8 bytes[4];
    };
};

#define LIB_TEXT_RECORDS reinterpret_cast<LibTextRecord*>(0x70000000)
#define LIB_TEXT_RECORDS_END reinterpret_cast<LibTextRecord*>(0x70000C78)

/**
 * @brief Test a one-based allocation ID against the allocation count.
 * @param identifier One-based allocation ID.
 * @return Nonzero when the ID is in range.
 */
static inline s32 allocation_identifier_valid(s16 identifier)
{
    // TODO: Returned as s32 from a bool local, which gives the game's extra andi before the test.
    bool valid = false;

    if (identifier > 0 && identifier <= LIB_ALLOCATION_COUNT)
    {
        valid = true;
    }

    return valid;
}

/**
 * @brief Walk back from a record to the start of its run.
 * @param record Record inside a run.
 * @return The run's LIB_DRAW_RECORD_RUN record.
 */
static inline LibDrawRecord* run_start(LibDrawRecord* record)
{
    for (;;)
    {
        if (record->code == LIB_DRAW_RECORD_RUN)
        {
            break;
        }

        record--;
    }

    return record;
}

/**
 * @brief Decode records into the scratchpad until the page or the text ends, or no record is left.
 * @param text Encoded text; left after the last decoded code.
 * @return The record that ends the page.
 */
inline LibTextRecord* LibMultilineText::decode_page(const u8*& text)
{
    u16 codes[64];
    LibTextRecord* record = LIB_TEXT_RECORDS;

    for (;;)
    {
        u16 code = *text++;

        // TODO: The game compares the code as 64-bit here; I haven't found a cleaner spelling.
        if ((s64)(s32)code == 0)
        {
            record->code = 0;
            return record;
        }

        if (code & 0x80)
        {
            code = (code & 0x7F) | (*text++ << 7);

            if (code & 0x4000)
            {
                switch (code)
                {
                case 0x4002:
                case 0x401A:
                case 0x4020:
                    record->value = *text++;
                    break;
                case 0x4005:
                case 0x4006:
                case 0x400A:
                case 0x400C:
                case 0x400E:
                case 0x4014:
                case 0x4015:
                {
                    u8* bytes = record->bytes;

                    for (s32 i = 0; i < 4; i++)
                    {
                        *bytes++ = *text++;
                    }

                    break;
                }
                case 0x4000:
                    if (this->mode & 8)
                    {
                        continue;
                    }

                    record->code = 0x4000;
                    return record;
                case 0x4001:
                    record->code = 0x4001;
                    record->text = text;
                    return record;
                case 0x4003:
                    record->value = 0;
                    code = 0x4002;
                    break;
                case 0x4008:
                    record->value = this->get_palette_color(*text++);
                    break;
                case 0x4009:
                    record->value = 0x808080;
                    code = 0x4008;
                    break;
                case 0x400B:
                    code = 0x400A;
                    record->number = 1.0f;
                    break;
                case 0x400D:
                    record->value = 0;
                    code = 0x400C;
                    break;
                case 0x400F:
                    code = 0x400E;
                    record->number = 2.0f;
                    break;
                case 0x4011:
                case 0x401C:
                    record->text = text;

                    while (*text)
                    {
                        text++;
                    }

                    record->extra = text - record->text;
                    text++;
                    break;
                case 0x4012:
                {
                    this->format_number_codes(codes, g_field_runtime->message_arguments[*text++]);

                    for (u16* glyph = codes; *glyph; glyph++)
                    {
                        record->code = *glyph;
                        record++;

                        if (record == LIB_TEXT_RECORDS_END)
                        {
                            record->code = 0x4001;
                            record->text = text;
                            return record;
                        }
                    }

                    continue;
                }
                case 0x4013:
                case 0x4021:
                {
                    s32 index = *text++;

                    index = code == 0x4013 ? index : g_field_runtime->message_arguments[index];

                    func_00464040(codes, func_004642E0(this, index));
                    u16* glyph = codes;
                    s32 spacer = 0;

                    while (*glyph)
                    {
                        if (!spacer)
                        {
                            record->code = *glyph++;
                        }
                        else
                        {
                            record->code = 0x4018;
                        }

                        record++;

                        if (record == LIB_TEXT_RECORDS_END)
                        {
                            record->code = 0x4001;
                            record->text = text;
                            return record;
                        }

                        spacer ^= 1;
                    }

                    continue;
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
                        LibGameState* state = reinterpret_cast<LibGameState*>(g_game_state);
                        ItemCreationAllocationRecord* allocation;

                        if (allocation_identifier_valid(value))
                        {
                            allocation = reinterpret_cast<ItemCreationAllocationRecord*>(&state->allocations[(s16)value - 1]);
                        }
                        else
                        {
                            allocation = 0;
                        }

                        if (allocation != 0 && allocation_in_use(allocation))
                        {
                            u16 stored = allocation->checksum;
                            u16 index;

                            if (stored != allocation->calculate_checksum())
                            {
                                index = 0;
                            }
                            else
                            {
                                index = allocation->definition_factors.bits.definition_index;
                            }

                            id = index + 1;
                            variant = allocation->modification_number;
                        }
                    }

                    func_00463E60(codes, id, variant);

                    for (u16* glyph = codes; *glyph; glyph++)
                    {
                        record->code = *glyph;
                        record++;

                        if (record == LIB_TEXT_RECORDS_END)
                        {
                            record->code = 0x4001;
                            record->text = text;
                            return record;
                        }
                    }

                    continue;
                }
                case 0x401B:
                    record->value = this->unk554;
                    code = 0x401A;
                    break;
                case 0x401D:
                    record->text = text;
                    text++;
                    break;
                case 0x401E:
                {
                    u8* bytes = record->bytes;

                    for (s32 i = 0; i < 4; i++)
                    {
                        *bytes++ = *text++;
                    }

                    record->extra = func_0045FE90(text);
                    break;
                }
                }
            }
        }

        record->code = code;
        record++;

        if (record == LIB_TEXT_RECORDS_END)
        {
            record->code = 0x4001;
            record->text = text;
            return record;
        }
    }
}

/**
 * @brief Decode the next page of text into scratchpad records, then lay them out line by line, wrapping a line
 *        that runs past the widget's width at the start of its run or the break func_004602B0 picks. Up to 12 lines
 *        wrap; each laid-out line's height goes into line_heights.
 */
void LibMultilineText::func_00460750()
{
    if (this->unk548 < 0)
    {
        return;
    }

    if (this->unk548 == 0)
    {
        if (unkfc != 0)
        {
            LibGlyphDraw6C* glyph = static_cast<LibGlyphBatch*>(unkfc)->glyphs;

            for (s32 i = 0; i < static_cast<LibGlyphBatch*>(unkfc)->glyph_capacity; i++, glyph++)
            {
                glyph->lib_draw_state_init();
            }
        }

        this->text_cursor = static_cast<const u8*>(unk118);
        this->record_cursor = reinterpret_cast<LibDrawRecord*>(unk70);
        this->pen_y = 0.0f;
        this->line_count = 0;
        this->unk548++;
    }

    lib_restore_texture_cache(static_cast<LibRenderer*>(g_renderer));

    const u8* text = this->text_cursor;
    LibTextRecord* record = decode_page(text);
    this->text_cursor = text;

    if (record->code != 0x4000)
    {
        this->unk548 = -1;
    }

    // TODO: Declaring source first and assigning it later is what keeps records in s4 and source in s5.
    LibTextRecord* source;
    LibDrawRecord* records = this->record_cursor;
    s32 total = 0;
    s32 lines = 0;
    source = LIB_TEXT_RECORDS;
    bool more = true;

    while (more)
    {
        LibTextRecord* line_start = source;
        s32 align = this->horizontal_align;
        u32 tint = this->tint;
        LibDrawRecord* wrap = 0;
        float scale = this->draw_scale;
        float scale_y = this->draw_scale_y;
        float spacing = this->unk88;
        float leading = this->unk8c;
        this->unk90 = 0.0f;

    retry:
        this->begin_layout(records, this->pen_y);
        u8 going = 1;
        u8 in_run = 0;

        while (going)
        {
            if (!in_run && this->next_record == wrap)
            {
                lines++;
                this->next_record->code = 0x4000;
                this->next_record++;
                this->record_count++;
                break;
            }

            s32 code = source->code;

            if ((s64)code == 0)
            {
                this->next_record->code = 0;
                going = more = 0;
                this->next_record++;
                this->record_count++;
            }
            else if (code < 0x4000 || code == 0x401C || code == 0x401D)
            {
                LibDrawRecord* glyph = this->next_record;
                float pen_x = this->pen_x;

                switch (source->code)
                {
                case 0x401C:
                    this->add_number_record(const_cast<u8*>(source->text), source->extra);
                    break;
                case 0x401D:
                    layout_button_glyph(source->text);
                    break;
                default:
                    this->add_glyph(source->code);
                    break;
                }

                if (wrap == 0 && lines < 12 && !(pen_x + (glyph->right - glyph->left) <= this->rect.width))
                {
                    if (in_run)
                    {
                        wrap = run_start(glyph);
                    }
                    else if (source->code >= 0x4000 || static_cast<LibManagedResourceSlot*>(glyph->unk10)->flag)
                    {
                        wrap = func_004602B0(records, glyph);
                    }
                    else
                    {
                        wrap = glyph;
                    }

                    if (this->unk558 & 1)
                    {
                        this->unk90 = func_004601F0(records, wrap - 1);
                    }

                    this->horizontal_align = align;
                    this->tint = tint;
                    source = line_start;
                    this->draw_scale = scale;
                    this->draw_scale_y = scale_y;
                    this->unk88 = spacing;
                    this->unk8c = leading;
                    goto retry;
                }
            }
            else
            {
                switch (code)
                {
                case 0x4000:
                    this->next_record->code = 0x4000;
                    going = more = 0;
                    this->next_record++;
                    this->record_count++;
                    break;
                case 0x4001:
                    this->next_record->code = 0x4001;
                    going = more = 0;
                    this->next_record->unk10 = const_cast<u8*>(source->text);
                    this->next_record++;
                    this->record_count++;
                    break;
                case 0x4002:
                    this->horizontal_align = source->value;
                    break;
                case 0x4008:
                    this->tint = source->value;
                    break;
                case 0x400A:
                    this->draw_scale = this->draw_scale_y = source->number;
                    break;
                case 0x400C:
                    this->unk88 = source->number;
                    break;
                case 0x400E:
                    this->unk8c = source->number;
                    break;
                case 0x4010:
                    this->begin_run();
                    in_run = 1;
                    break;
                case 0x4011:
                    this->end_run(const_cast<u8*>(source->text), source->extra);
                    in_run = 0;
                    break;
                case 0x401A:
                    this->unk558 = source->value;
                    break;
                default:
                    this->next_record->code = code;
                    this->next_record->glyph = source->extra;
                    this->next_record->unk10 = reinterpret_cast<void*>(source->value);
                    this->next_record->unk14.scale = source->number;
                    this->next_record->color = source->value;
                    this->next_record++;
                    this->record_count++;
                    break;
                }
            }

            source++;
        }

        if (this->record_count > 0)
        {
            this->func_004637A0(records, this->record_count);
            records += this->record_count;
            total += this->record_count;

            if (this->line_count < 256)
            {
                this->line_heights[this->line_count] = this->max_height + this->unk8c;
            }

            this->line_count++;
        }
    }

    this->record_count = total;
    this->record_cursor += this->record_count;
}

/**
 * @brief Measure the widget's text page by page: per page, count the glyphs found in its resource (or the runtime's
 *        first slot) and missing ones, the space control codes add, line breaks, quoted string bytes and button
 *        glyphs, and keep the largest page's counts.
 */
void LibMultilineText::func_00461230()
{
    this->unkb0 = 0;
    this->unkac = 0;
    this->unka8 = 0;
    this->unka4 = 0;
    this->glyph_count = 0;
    this->unkb4 = 0;
    const u8* text = static_cast<const u8*>(unk100);
    bool more = true;

    do
    {
        s32 lines = 0;
        s32 buttons = 0;
        s32 found = 0;
        s32 missing = 0;
        s32 breaks = 0;
        s32 quoted = 0;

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
                    case 0x4004:
                    case 0x4007:
                    case 0x4016:
                    case 0x4017:
                    case 0x4018:
                    case 0x4019:
                    case 0x401F:
                        lines++;
                        break;
                    case 0x4001:
                        lines++;
                        goto page_end;
                    case 0x4020:
                        lines++;
                        text++;
                        break;
                    case 0x4002:
                    case 0x4008:
                    case 0x401A:
                        text++;
                        break;
                    case 0x4005:
                    case 0x4006:
                    case 0x4014:
                    case 0x4015:
                    case 0x401E:
                        lines++;
                        text += 4;
                        break;
                    case 0x400A:
                    case 0x400C:
                    case 0x400E:
                        text += 4;
                        break;
                    case 0x4012:
                        found += 11;
                        text++;
                        break;
                    case 0x4013:
                    case 0x4021:
                        found += 0x20;
                        text++;
                        break;
                    case 0x4022:
                    case 0x4023:
                        missing += 0x40;
                        text++;
                        break;
                    case 0x4010:
                        lines++;
                        breaks++;
                        break;
                    case 0x4011:
                        while (*text)
                        {
                            quoted++;
                            text++;
                        }

                        text++;
                        break;
                    case 0x401C:
                        lines++;
                        breaks++;

                        while (*text)
                        {
                            text++;
                            quoted++;
                        }

                        text++;
                        break;
                    case 0x401D:
                        lines++;
                        buttons++;
                        text++;
                        break;
                    }

                    continue;
                }
            }

            s32 index;
            LibManagedResourceSlot* slot;

            slot = this->resource_slot;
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
                found++;
            }
            else
            {
                missing++;
            }
        }

    page_end:
        lines += found + missing;

        if (this->unkb4 < lines)
        {
            this->unkb4 = lines;
        }

        if (this->glyph_count < buttons)
        {
            this->glyph_count = buttons;
        }

        if (this->unka4 < found)
        {
            this->unka4 = found;
        }

        if (this->unka8 < missing)
        {
            this->unka8 = missing;
        }

        if (this->unkac < breaks)
        {
            this->unkac = breaks;
        }

        if (this->unkb0 < quoted)
        {
            this->unkb0 = quoted;
        }
    } while (more);

    this->unkb4 += 0x80;
}

/**
 * @brief Point the multiline widget at a keyed text of a resource slot: measure it and allocate its drawing storage,
 *        glyph states and line table.
 * @param slot Resource slot index.
 * @param key Key of the text in the slot's index.
 * @param mode Drawing mode mask.
 * @param flag Nonzero to reset the drawing state and the scroll speed first.
 * @return One, or zero when an allocation failed.
 */
s32 LibMultilineText::func_004614E0(s32 slot, s32 key, u32 mode, u8 flag)
{
    active = 0;

    if (unk70)
    {
        resident_queue_allocation_release(g_resident_release_queues, unk70);
        unk70 = 0;
    }

    func_004C7D00();

    if (flag)
    {
        reset_drawing_state();
    }

    resource_slot = &g_field_runtime->resource_slots[slot];
    unk100 = g_field_runtime->func_00465340(slot, key);
    func_00461230();

    if (!allocate_storage(unka4, unka8, unkac, unkb0))
    {
        return 0;
    }

    if (glyph_count > 0)
    {
        unkfc = new (0) LibGlyphBatch;

        if (unkfc == 0)
        {
            return 0;
        }

        if (!static_cast<LibGlyphBatch*>(unkfc)->init(glyph_count))
        {
            return 0;
        }
    }

    unk70 = static_cast<u8*>(::operator new[](unkb4 * 32, 0));

    if (unk70 == 0)
    {
        return 0;
    }

    if (flag)
    {
        char_delay = base_char_delay;
        unk558 = unk554;
    }

    this->mode = mode;
    unk118 = unk100;
    unk568 = 0;
    unk550 = 5;
    unk575 = 0;
    unk577 = 0;
    pending = 0;
    unk57a = 1;
    active = 1;
    return 1;
}

struct LibMultilineRectangleState
{
    u8 pad00[0x70];
    void* display;
    u8 pad74[0x84];
    u8 flag;
    u8 padf9[0x1B];
    void* allocation;
    u8 pad118[0x40C];
    float unk524;
    float unk528;
    u8 pad52c[0x28];
    u32 unk554;
    u8 pad558[0xC];
    u32 unk564;
    u8 pad568[0xC];
    u8 unk574;
};

/**
 * @brief Initialize the text rectangle and reset the multiline drawing state.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Rectangle width.
 * @param height Rectangle height.
 */
void LibMultilineText::lib_multiline_text_init_rectangle(float x, float y, float width, float height)
{
    LibMultilineRectangleState* state = (LibMultilineRectangleState*)this;
    lib_text_init_rectangle((LibTextWidget*)this, x, y, width, height);
    state->allocation = 0;
    state->display = 0;
    state->unk524 = 0.05f;
    state->unk528 = 1.5f;
    state->unk554 = 2;
    state->unk564 = 0;
    state->unk574 = 0;
}

/**
 * @brief Initialize the multiline text rectangle and load its resource.
 * @param object Multiline text widget.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Rectangle width.
 * @param height Rectangle height.
 * @param slot Resource source word.
 * @param key Text resource key.
 * @param mode Drawing mode mask.
 * @param flag Slot state flag whose low byte is stored.
 * @return Resource initialization status.
 */
s32 lib_multiline_text_init_resource_rectangle(LibMultilineText* object, float x, float y, float width, float height, s32 slot, s32 key, u32 mode, bool flag)
{
    LibMultilineRectangleState* state = (LibMultilineRectangleState*)object;
    state->flag = flag;
    lib_text_init_rectangle((LibTextWidget*)object, x, y, width, height);
    state->allocation = 0;
    state->display = 0;
    state->unk524 = 0.05f;
    state->unk528 = 1.5f;
    state->unk554 = 2;
    state->unk564 = 0;
    state->unk574 = 0;
    return object->func_004614E0(slot, key, mode, 1);
}

/** @brief Release the multiline allocation and destroy the text widget. */
LibMultilineText::~LibMultilineText()
{
    if (unk70 != 0)
    {
        delete[] unk70;
        unk70 = 0;
    }
}

/**
 * @brief Queue an embedded packet's data for sending, with a DMA submission to call when it's done.
 * @param embedded Packet embedded in its owner.
 * @param adjusted Owner's DMA submission, or null.
 */
void func_00461830(void* embedded, void* adjusted)
{
    g_packet_queue->enqueue(LIB_PACKET_SEND_CHAIN, 0, static_cast<ResidentPacket*>(embedded)->unk04, 0, adjusted);
}

/**
 * @brief Allocate aligned drawing storage for an empty block and flush the data cache.
 * @param storage Storage block to initialize.
 * @param word_count Number of 64-bit drawing words requested.
 * @return One on success, or zero if storage exists or allocation fails.
 */
s32 lib_allocate_drawing_storage(LibStorageBlock0C* storage, s32 word_count)
{
    if (storage->allocation != 0)
    {
        return 0;
    }

    storage->allocation = new (0) u8[word_count * sizeof(u64) + DRAWING_STORAGE_PREFIX + DRAWING_STORAGE_ALIGNMENT];

    if (storage->allocation == 0)
    {
        return 0;
    }

    u8* buffer = static_cast<u8*>(storage->allocation) + DRAWING_STORAGE_PREFIX;
    storage->aligned = reinterpret_cast<void*>((reinterpret_cast<u32>(buffer) + DRAWING_STORAGE_ALIGNMENT - 1) & ~(DRAWING_STORAGE_ALIGNMENT - 1u));
    storage->dma_address = reinterpret_cast<u32>(storage->aligned) | DRAWING_STORAGE_DMA_ADDRESS_TAG;
    FlushCache(0);
    return 1;
}

/** @brief Free the owned byte array and clear its allocation pointer. */
LibStorageBlock0C::~LibStorageBlock0C()
{
    if (allocation)
    {
        delete[] (u8*)allocation;
        allocation = 0;
    }
}

