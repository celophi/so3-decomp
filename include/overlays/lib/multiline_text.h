#ifndef SO3_OVERLAYS_LIB_MULTILINE_TEXT_H
#define SO3_OVERLAYS_LIB_MULTILINE_TEXT_H

#include "types.h"
#include "main/decode.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/text_widget.h"

struct LibMultilineText;

/**
 * @brief Select the multiline text resource and drawing mode, then request a redraw.
 * @param object Multiline text widget.
 * @param source Resource source word.
 * @param key Text resource key.
 * @param mode Drawing mode.
 * @param flag Resource state flag.
 */
void lib_multiline_text_set_resource(LibMultilineText* object, u32 source, s32 key, u32 mode, u32 flag);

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
s32 lib_multiline_text_init_resource_rectangle(LibMultilineText* object, float x, float y, float width, float height, s32 slot, s32 key, u32 mode, bool flag);

void notify_restart(void* object);

void notify_end(void* object);

void notify_voice_code(void* object);

void notify_event_code(void* object);

void notify_event_wait_code(void* object);

void notify_page_wait(void* object);

struct LibDrawRecord;
struct LibTextRecord;

/** 0x57C-byte multiline text widget with trailing scroll state. */
struct LibMultilineText : public LibTextWidget
{
    /** @brief Initialize the multiline text widget with an empty rectangle. */
    LibMultilineText()
    {
        kind = 12;
        lib_multiline_text_init_rectangle(0.0f, 0.0f, 0.0f, 0.0f);
    }

    /** @brief Release the multiline allocation and destroy the text widget. */
    virtual ~LibMultilineText();

    /** @brief Advance and refresh the multiline text state. */
    virtual void update_widget();

    /**
     * @brief Decode records into the scratchpad until the page or the text ends, or no record is left.
     * @param text Encoded text; left after the last decoded code.
     * @return The record that ends the page.
     */
    inline LibTextRecord* decode_page(const u8*& text);

    /** @brief Read records and run their control codes, until a glyph's delay, a control code or the text's end stops it. */
    inline void show_next_records();

    /** @brief Draw the multiline text widget. */
    virtual void draw();

    /** @brief Hook run when the text restarts; the base implementation does nothing. */
    virtual void notify_restart();

    /** @brief Hook run at the end of the text; the base implementation does nothing. */
    virtual void notify_end();

    /**
     * @brief Hook for a text control code with three values; the base implementation does nothing.
     * @param first First value.
     * @param second Second value.
     * @param third Third value.
     */
    virtual void notify_voice_code(s16 first, s16 second, u32 third);

    /**
     * @brief Hook for a text control code with one value; the base implementation does nothing.
     * @param value Control value.
     */
    virtual void notify_event_code(u32 value);

    /**
     * @brief Hook for a text control code with one value; the base implementation does nothing.
     * @param value Control value.
     */
    virtual void notify_event_wait_code(u32 value);

    /** @brief Hook for a text control code; the base implementation does nothing. */
    virtual void notify_page_wait();

    /**
     * @brief Configure the multiline text resource, rectangle, and drawing mode.
     * @param x Rectangle origin x.
     * @param y Rectangle origin y.
     * @param width Rectangle width.
     * @param height Rectangle height.
     * @param slot Resource slot index.
     * @param key Resource key.
     * @param mode Drawing mode mask.
     * @param flag Flag whose low byte is stored by the widget.
     * @return One on successful setup, otherwise zero.
     */
    s32 init_multiline_resource_rectangle(float x, float y, float width, float height, s32 slot, s32 key, u32 mode, u32 flag);

    class LibPageWaitIcon* wait_icon;
    void* unk118;
    const u8* text_cursor;
    LibDrawRecord* record_cursor;
    float line_heights[256];
    float base_char_delay;
    float unk528;
    float char_delay;
    float wait_time;
    float scroll_target;
    float scroll_speed;
    float line_bottom;
    u32 mode;
    u32 resource_mode;
    s32 unk548;
    s32 line_count;
    s32 unk550;
    s32 unk554;
    s32 unk558;
    s32 unk55c;
    s32 line_index;
    s32 unk564;
    s32 unk568;
    s32 unk56c;
    float unk570;
    u8 pad_index;
    u8 unk575;
    u8 unk576;
    u8 unk577;
    u8 unk578;
    u8 waiting;
    u8 unk57a;
    u8 unk57b;

    /**
     * @brief Test whether the speaker's mouth should move: mouth movement is on (text code 0x4020 turns it off) and
     *        func_00451B90 accepts the last character code laid out.
     * @return The func_00451B90 result, or zero while mouth movement is off.
     */
    s32 is_speaking();

    /**
     * @brief Find where a laid-out line may break: walk back from the last record while the glyph classes on either side
     *        must stay together.
     * @param first First record of the line.
     * @param last Record the line would break at.
     * @return Record to break at.
     */
    LibDrawRecord* func_004602B0(LibDrawRecord* first, LibDrawRecord* last);

    /**
     * @brief Decode the next page of text into scratchpad records, then lay them out line by line, wrapping a line
     *        that runs past the widget's width at the start of its run or the break func_004602B0 picks. Up to 12 lines
     *        wrap; each laid-out line's height goes into line_heights.
     */
    void func_00460750();

    /**
     * @brief Measure the widget's text page by page: per page, count the glyphs found in its resource (or the runtime's
     *        first slot) and missing ones, the space control codes add, line breaks, quoted string bytes and button
     *        glyphs, and keep the largest page's counts.
     */
    void func_00461230();

    /**
     * @brief Point the multiline widget at a keyed text of a resource slot: measure it and allocate its drawing storage,
     *        glyph states and line table.
     * @param slot Resource slot index.
     * @param key Key of the text in the slot's index.
     * @param mode Drawing mode mask.
     * @param flag Nonzero to reset the drawing state and the scroll speed first.
     * @return One, or zero when an allocation failed.
     */
    s32 func_004614E0(s32 slot, s32 key, u32 mode, u8 flag);

    /**
     * @brief Reset the multiline widget rectangle, allocation, and scrolling state.
     * @param x Rectangle origin x.
     * @param y Rectangle origin y.
     * @param width Rectangle width.
     * @param height Rectangle height.
     */
    void lib_multiline_text_init_rectangle(float x, float y, float width, float height);

    /**
     * @brief Test whether the text has run to its end.
     * @return One when it has, otherwise zero.
     */
    u8 text_finished() const
    {
        return unk550 < 0;
    }
};

#endif
