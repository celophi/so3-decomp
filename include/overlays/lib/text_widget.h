#ifndef SO3_OVERLAYS_LIB_TEXT_WIDGET_H
#define SO3_OVERLAYS_LIB_TEXT_WIDGET_H

#include "types.h"
#include "main/main.h"
#include "main/decode.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/lib/image_animation.h"

struct LibTextWidget;

/**
 * @brief Configure a text slot and its rectangle.
 * @param object Text widget.
 * @param slot Slot index.
 * @param key Resource key.
 * @param flag Slot state flag.
 * @param x Origin x.
 * @param y Origin y.
 * @param width Rectangle width.
 * @param height Rectangle height.
 * @return Configuration status.
 */
s32 lib_text_init_resource_rectangle(LibTextWidget* object, s32 slot, s32 key, u8 flag, float x, float y, float width, float height);

/**
 * @brief Set the text widget's source and resource key.
 * @param object Text widget.
 * @param slot Resource slot, as returned by lib_load_resource_slot.
 * @param key Resource key.
 * @param flag Resource state flag.
 */
void lib_text_set_resource(LibTextWidget* object, s32 slot, u32 key, u8 flag);

void lib_text_init_rectangle(LibTextWidget* object, float x, float y, float width, float height);

/** One glyph's drawing state in a LibGlyphBatch batch. */
struct LibGlyphDraw6C : public LibDrawState64
{
    /** @brief Initialize the drawing state and clear both trailing words. */
    LibGlyphDraw6C();

    u32 unk64;
    u32 unk68;
};

/** 0x30-byte batch of glyph drawing states a text widget keeps at unkfc, with vtable D_178780 in main data. */
class LibGlyphBatch : public LibListObject
{
public:
    /** @brief Start without storage or glyphs. */
    LibGlyphBatch() : glyphs(0)
    {
    }

    /** @brief Free the glyphs and the drawing storage. */
    virtual ~LibGlyphBatch();

    /**
     * @brief Allocate drawing storage and glyph states for a glyph count.
     * @param count Number of glyphs.
     * @return One on success, or zero when an allocation fails.
     */
    s32 init(s32 count);

    LibStorageBlock0C storage;
    u8 unk20[4];
    LibGlyphDraw6C* glyphs;
    s32 glyph_capacity;
    s32 glyph_count;
};

/** Partial 0x114-byte text widget, with MAIN vtable D_178750. */
struct LibTextWidget : public LibDrawWidget
{
    /** @brief Initialize the text widget with an empty rectangle. */
    LibTextWidget()
    {
        kind = 11;
        lib_text_init_rectangle(this, 0.0f, 0.0f, 0.0f, 0.0f);
    }

    /**
     * @brief Initialize the text widget with a resource string and rectangle.
     * @param slot Resource slot.
     * @param key String key.
     * @param flag Text flag.
     * @param x Left edge.
     * @param y Top edge.
     * @param width Width.
     * @param height Height.
     */
    LibTextWidget(s32 slot, s32 key, u8 flag, float x, float y, float width, float height)
    {
        kind = 11;
        lib_text_init_resource_rectangle(this, slot, key, flag, x, y, width, height);
    }

    /**
     * @brief Initialize the text widget with a rectangle and resource string, through the member initializer.
     * @param x Left edge.
     * @param y Top edge.
     * @param width Width.
     * @param height Height.
     * @param slot Resource slot.
     * @param key String key.
     * @param flag Text flag.
     */
    LibTextWidget(float x, float y, float width, float height, s32 slot, u32 key, u8 flag)
    {
        kind = 11;
        init_resource_rectangle(x, y, width, height, slot, key, flag);
    }

    /** @brief Destroy the text widget. */
    virtual ~LibTextWidget();

    /** @brief Refresh the text widget drawing state. */
    virtual void update_widget();

    /** @brief Draw the text widget. */
    virtual void draw();

    /**
     * @brief Configure a text slot and its rectangle.
     * @param x Origin x.
     * @param y Origin y.
     * @param width Rectangle width.
     * @param height Rectangle height.
     * @param slot Slot index.
     * @param key Resource key.
     * @param flag Slot state flag.
     * @return Configuration status.
     */
    s32 init_resource_rectangle(float x, float y, float width, float height, s32 slot, u32 key, u8 flag);

    /** @brief Finish drawing: lay out and draw the attached unkfc object's text. */
    void func_004C7010();

    /**
     * @brief Point the text widget at a keyed text of one of the runtime's resource slots and lay it out once.
     * @param slot Resource slot index.
     * @param key Key of the text in the slot's index.
     */
    void func_004C67C0(s32 slot, s32 key);

#ifdef SO3_FIELD_1070
    /**
     * @brief Point the text widget at a keyed text of one of the runtime's resource slots.
     * @param slot Resource slot index.
     * @param key Key of the text in the slot's index.
     * @param reset Unclear; zero or one.
     */
    void func_004C67C0(s32 slot, s32 key, u8 reset);
#endif

    /**
     * @brief Set the text widget up for free text: no resource slot, a 1024 by 1024 area and storage for the records.
     * @param capacity Record capacity.
     * @return Nonzero once the storage is allocated.
     */
    s32 func_004C6910(s32 capacity);

    /**
     * @brief Count the glyphs the widget's text lays out, expanding numbers, names and item names.
     * @return Number of glyphs.
     */
    s32 func_004C6A40();

    /**
     * @brief Step the animation of every glyph that is animated and started before the widget's time.
     * @return Whether a glyph was stepped.
     */
    bool func_004C71E0();

    /**
     * @brief Lay the widget's text out line by line into its records, applying the style codes, and restore the style the
     *        text started with.
     */
    void layout_text();

    /**
     * @brief Measure the widget's text.
     * @param object Text widget.
     */
    void func_004C79C0();

    /**
     * @brief Hand the widget's attached object to the resident release queue, then release its drawing storage.
     */
    void func_004C7D00();

    /**
     * @brief Point the text widget at a keyed text of a resource slot: measure it, allocate its drawing storage and its
     *        glyph states. Slot or key zero leaves the widget without text.
     * @param slot Resource slot index.
     * @param key Key of the text in the slot's index.
     * @param flag Nonzero to reset the drawing state first.
     * @return One, or zero when an allocation failed.
     */
    s32 func_004C7D40(s32 slot, u32 key, u8 flag);

    /**
     * @brief Lay out a pad-button glyph as a record at the pen and bind an animated glyph slot of the widget's batch to
     *        it, reusing the slot already bound to this text position.
     * @param text Text position of the glyph code.
     */
    void layout_button_glyph(const u8* text);

    LibListObject* unkfc;
    void* unk100;
    s32 glyph_count;
    u32 source;
    s32 key;
    u8 flag;
    u8 pending;
    u8 unk112[2];
};

/** Text widget that draws its records straight away, with vtable 0x178720 in main data. */
struct LibClass178720 : public LibTextWidget
{
#ifdef SO3_INLINE_TEXT_DESTRUCTOR
    virtual ~LibClass178720()
    {
    }
#else
    virtual ~LibClass178720();
#endif

    /** @brief Lay the text out and draw its records once, waiting for the texture upload when one is queued. */
    virtual void draw();
};

#endif
