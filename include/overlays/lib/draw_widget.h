#ifndef SO3_OVERLAYS_LIB_DRAW_WIDGET_H
#define SO3_OVERLAYS_LIB_DRAW_WIDGET_H

#include "types.h"
#include "main/item_category.h"
#include "overlays/lib/label_widgets.h"

struct LibDrawWidget;
struct LibNumberWidget;

#define LIB_DRAW_RECORD_CONTROL 0x4000
#define LIB_DRAW_RECORD_RUN 0x4010
#define LIB_DRAW_RECORD_NUMBER 0x401C

enum
{
    DRAWING_STORAGE_ALIGNMENT = 128,
    DRAWING_STORAGE_PREFIX = 64,
    DRAWING_STORAGE_DMA_ADDRESS_TAG = 0x30000000
};

/**
 * @brief Read the five-bit unk14 field of a g_factor_records factor record.
 * @param id One-based record ID, below 0x2C0.
 * @return The field, or zero for an invalid ID.
 */
s32 func_0040B2F0(s32 id);

/**
 * @brief Lay the numeric widget's number out off screen and measure it.
 * @param object Numeric widget to measure.
 * @return Extent of the laid-out number.
 */
LibTextExtent* lib_measure_number_widget(LibNumberWidget* object);

/**
 * @brief Initialize the numeric widget rectangle, resource slot, and displayed value.
 * @param object Numeric widget.
 * @param value Initial numeric value.
 * @param slot Runtime resource slot index.
 * @param flag Slot state flag.
 * @param x Rectangle origin x.
 * @param y Rectangle origin y.
 * @param width Rectangle width.
 * @param height Rectangle height.
 * @return Configuration status.
 */
s32 lib_numeric_widget_init_rectangle(LibNumberWidget* object, u32 value, s32 slot, u8 flag, float x, float y, float width, float height);

char* func_004642E0(void* context, s32 index);

/** One 0x20-byte record a drawing widget lays out: a glyph, or the head of a run of glyphs. */
struct LibDrawRecord
{
    float left;
    float top;
    float right;
    float bottom;
    void* unk10;

    union
    {
        s32 width;
        float scale;
        LibDrawRecord* end;
    } unk14;

    union
    {
        u32 color;
        float scale_y;
        s16 values[2];
        u8 value;
    };

    u16 code;
    u16 glyph;
};

/** Partial 0xFC-byte drawing widget, with vtable D_174EF0 in main data. */
struct LibDrawWidget : public LibWidget
{
    /** @brief Initialize the drawing widget. */
    LibDrawWidget();

    /** @brief Destroy the drawing widget. */
    virtual ~LibDrawWidget();

    /**
     * @brief Set the display rectangle; a zero width or height selects 1024.
     * @param x Left edge.
     * @param y Top edge.
     * @param width Width.
     * @param height Height.
     */
    void set_rectangle(float x, float y, float width, float height);

    /** @brief Hand the drawing storage to the resident release queue. */
    void release_storage();

    /**
     * @brief Size and allocate the drawing storage.
     * @param first First entry count.
     * @param capacity Second entry count.
     * @param second Third entry count.
     * @param third Fourth entry count.
     * @return One on success, or zero when nothing could be allocated.
     */
    s32 allocate_storage(s32 first, s32 capacity, s32 second, s32 third);

    /** @brief Clear the storage and restore the default scale, colours and alignment. */
    void reset_drawing_state();

    /**
     * @brief Start laying out records at the left edge of a line.
     * @param records First record to fill.
     * @param y Vertical pen position; zero also resets the measured extent.
     */
    void begin_layout(LibDrawRecord* records, float y);

    /**
     * @brief Lay out a number as one record.
     * @param value Value stored in the record.
     * @param digits Number of digits.
     */
    void add_number_record(void* value, s32 digits);

    /**
     * @brief Close the current run of records.
     * @param value Value stored in the run's head record.
     * @param count Value stored as the run's glyph index.
     */
    void end_run(void* value, s32 count);

    /** @brief Start a run of records at the pen position. */
    void begin_run();

    /**
     * @brief Format a number as character codes: one plus the digit for digits, 11 for anything else.
     * @param codes Receives the codes and a terminating zero.
     * @param value Number to format.
     * @return Number of codes written before the terminator.
     */
    s32 format_number_codes(u16* codes, s32 value);

    /**
     * @brief Convert text to character codes.
     *
     * Digits, letters and the symbols in the symbol table map to their own codes, half-width katakana (with a following
     * voiced or semi-voiced mark folded in) map to katakana, or to hiragana after an odd number of '~', and anything
     * else maps to 0xF1.
     * @param codes Receives the codes and a terminating zero.
     * @param text Text to convert; null gives no codes.
     * @return Number of codes written before the terminator.
     */
    s32 decode_text(u16* codes, const char* text);

    /**
     * @brief Lay out text glyph by glyph.
     * @param text Text to lay out.
     */
    void add_text(const char* text);

    /**
     * @brief Lay out a number glyph by glyph.
     * @param value Number to lay out.
     */
    void add_number(s32 value);

    /**
     * @brief Look up one of the eleven text palette colours.
     * @param index Palette index; larger values select the last colour.
     * @return Packed colour.
     */
    u32 get_palette_color(u8 index);

    /**
     * @brief Shift laid-out records to the horizontal alignment.
     * @param records Records to shift.
     * @param count Number of records.
     */
    void func_004637A0(LibDrawRecord* records, s32 count);

    /**
     * @brief Shift laid-out records to the vertical alignment and finish the extent.
     * @param records Records to shift.
     * @param count Number of records.
     */
    void align_records_vertically(LibDrawRecord* records, s32 count);

    /**
     * @brief Build the drawing packet for laid-out records.
     * @param records Records to draw.
     * @param count Number of records.
     */
    void draw_records(LibDrawRecord* records, s32 count);

    /**
     * @brief Start the drawing packet.
     * @param records Records to draw.
     * @param count Number of records.
     */
    void func_00463500(LibDrawRecord* records, s32 count);

    /** @brief Close the drawing packet. */
    void func_004623F0();

    /**
     * @brief Draw a glyph record.
     * @param record Record to draw.
     */
    void func_004624E0(LibDrawRecord* record);

    /**
     * @brief Draw a number record.
     * @param record Record to draw.
     */
    void func_00462C70(LibDrawRecord* record);

    /**
     * @brief Draw the head record of a run.
     * @param record Record to draw.
     */
    void func_00462FC0(LibDrawRecord* record);

    /**
     * @brief Lay out one glyph and advance the pen.
     * @param code Character code.
     */
    void add_glyph(s32 code);

    /**
     * @brief Count the glyphs a text lays out, expanding numbers, names and item names, up to its end code.
     * @param source Encoded text.
     * @return Number of glyphs.
     */
    s32 func_0045FE90(const u8* source);

    /**
     * @brief Work out the extra spacing that spreads a run of draw records to the widget's width.
     * @param first First record of the run.
     * @param last Last record of the run.
     * @return Extra spacing per glyph record, at most three, or zero when the run already fills the width.
     */
    float func_004601F0(LibDrawRecord* first, LibDrawRecord* last);

    /**
     * @brief Lay out the text for a 16-bit ID glyph by glyph.
     * @param id ID passed to the code lookup.
     * @param variant Second lookup argument.
     */
    void func_00463C00(s32 id, u8 variant);

    /**
     * @brief Convert the second text bank's text for an ID to glyph codes, with the item's count box appended on request.
     * @param codes Receives the codes and a terminating zero.
     * @param id One-based text ID, below 0x2C0.
     * @param variant Whether to append the count box when func_0040B2F0 gives a count for the ID.
     * @return Number of codes written before the terminator, or zero.
     */
    s32 func_00463C90(u16* codes, s32 id, u8 variant);

    /**
     * @brief Convert the first text bank's text for an ID to glyph codes, with a number appended when one is given.
     * @param codes Receives the codes and a terminating zero.
     * @param id One-based text ID, below 0x2EF.
     * @param variant Number to append after a separator, or zero for none.
     * @return Number of codes written before the terminator, or zero.
     */
    s32 func_00463E60(u16* codes, u16 id, s32 variant);

    /**
     * @brief Convert ASCII and half-width katakana text to glyph codes. A '~' switches between hiragana and katakana;
     *        a following dakuten or handakuten mark is merged into the kana.
     * @param codes Receives the glyph codes, ending with zero.
     * @param text Text to convert.
     * @return Number of glyphs written.
     */
    s32 func_00464040(u16* codes, const char* text);

    void* allocation;
    void* aligned;
    u32 unk48;
    u32 unk4c;
    u32 unk50;
    u32 dma_address;
    u64* packet_cursor;
    u8* unk5c;
    u8* unk60;
    u8* unk64;
    u8* unk68;
    LibManagedResourceSlot* resource_slot;
    u8* unk70;
    u8* unk74;

    float unk78;
    float unk7c;
    float draw_scale;
    float draw_scale_y;
    float unk88;
    float unk8c;
    float unk90;
    u32 tint;
    u32 draw_color;
    s32 horizontal_align;
    s32 vertical_align;
    s32 unka4;
    s32 unka8;
    s32 unkac;
    s32 unkb0;
    s32 unkb4;
    s32 record_count;
    LibDrawRecord* run_head;
    LibDrawRecord* next_record;
    float pen_x;
    float pen_y;
    float line_height;
    float min_height;
    float max_height;
    s32 unkd8;
    s32 unkdc;
    s32 unke0;
    s32 unke4;
    LibTextExtent extent;
    u8 unkf8;
    u8 unkf9;
    u8 unkfa;
    u8 unkfb;

    /**
     * @brief Set the display scale.
     * @param x Horizontal scale.
     * @param y Vertical scale.
     */
    void set_scale(float x, float y)
    {
        draw_scale_y = y;
        draw_scale = x;
        needs_redraw = 1;
    }

    /**
     * @brief Set the draw colour and mark the widget for redraw.
     * @param color Packed colour.
     */
    void set_color(u32 color)
    {
        draw_color = color;
        needs_redraw = 1;
    }

    /**
     * @brief Set the scale and mark the widget for redraw.
     * @param scale Horizontal scale.
     */
    void set_scale(float scale)
    {
        draw_scale = scale;
        needs_redraw = 1;
    }

    /**
     * @brief Set the vertical drawing scale.
     * @param scale Vertical scale.
     */
    void set_scale_y(float scale)
    {
        draw_scale_y = scale;
        needs_redraw = 1;
    }

    /**
     * @brief Set the spacing added between glyphs and mark the widget for redraw.
     * @param spacing Spacing added between glyphs before horizontal scaling.
     */
    void set_glyph_spacing(float spacing)
    {
        unk88 = spacing;
        needs_redraw = 1;
    }

    /**
     * @brief Set the alpha and mark the widget for redraw.
     * @param alpha Alpha.
     */
    void set_alpha(float alpha)
    {
        draw_alpha = alpha;
        needs_redraw = 1;
    }

    /**
     * @brief Set the colour the widget is modulated by and mark it for redraw.
     * @param color Packed colour.
     */
    void set_tint(u32 color)
    {
        tint = color;
        needs_redraw = 1;
    }

    /**
     * @brief Select vertical alignment within the display rectangle.
     * @param alignment Zero uses the origin; one centers; other values align to the end.
     */
    void set_vertical_align(s32 alignment)
    {
        vertical_align = alignment;
        needs_redraw = 1;
    }

    /**
     * @brief Set the horizontal alignment and mark the widget for redraw.
     * @param align Alignment.
     */
    void set_horizontal_align(s32 align)
    {
        horizontal_align = align;
        needs_redraw = 1;
    }

    /**
     * @brief Lay out the text for a 16-bit ID glyph by glyph.
     * @param id ID passed to the code lookup.
     * @param variant Second lookup argument.
     */
    void layout_code(u16 id, s32 variant);
};

/** Partial 0x100-byte numeric widget, with MAIN vtable D_174F20. */
struct LibNumberWidget : public LibDrawWidget
{
    /** @brief Initialize the numeric widget and select widget kind 13. */
    LibNumberWidget()
    {
        kind = 13;
    }

#ifdef SO3_FIELD_1070
    virtual ~LibNumberWidget()
    {
    }
#else
    virtual ~LibNumberWidget();
#endif

    /** @brief Draw the numeric widget. */
    virtual void draw();

    /**
     * @brief Configure the numeric widget and its rectangle.
     * @param x Rectangle origin x.
     * @param y Rectangle origin y.
     * @param width Rectangle width.
     * @param height Rectangle height.
     * @param value Numeric value.
     * @param slot Slot argument.
     * @param flag Flag argument.
     * @return Configuration status.
     */
    s32 init_numeric_resource_rectangle(float x, float y, float width, float height, u32 value, s32 slot, u8 flag);

    /**
     * @brief Lay the number out off screen and measure it.
     * @return Extent of the laid-out number.
     */
    LibTextExtent* measure();

    /**
     * @brief Set the number shown and mark the widget for redraw.
     * @param value Number to show.
     */
    void set_value(u32 value)
    {
        numeric_value = value;
        needs_redraw = 1;
    }

    u32 numeric_value;
};

#endif
