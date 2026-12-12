#ifndef SO3_OVERLAYS_LIB_TEXT_WIDGET_H
#define SO3_OVERLAYS_LIB_TEXT_WIDGET_H

#include "types.h"
#include "main/main.h"
#include "main/decode.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/lib/image_animation.h"

#ifdef __cplusplus
struct LibTextWidget;
#else
typedef struct LibTextWidget LibTextWidget;
#endif

#ifdef __cplusplus
extern "C" {
#endif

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
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/**
 * @brief Hand the widget's attached object to the resident release queue, then release its drawing storage.
 * @param widget Widget to clear.
 */
extern "C" void func_004C7D00(LibTextWidget* widget);
#endif

/**
 * @brief Turn a button glyph code into the glyph of the pad button the player has mapped to it.
 * @param runtime Runtime holding the button map.
 * @param code Glyph code.
 * @return Glyph index.
 */
extern "C" s32 func_00464EF0(FieldRuntime* runtime, s32 code);
#ifdef __cplusplus

/** One glyph's drawing state in a LibClass178780 batch. */
struct LibGlyphDraw6C : public LibDrawState64
{
    /** @brief Initialize the drawing state and clear both trailing words. */
    LibGlyphDraw6C();

    u32 unk64;
    u32 unk68;
};

/** 0x30-byte batch of glyph drawing states a text widget keeps at unkfc, with vtable D_178780 in main data. */
class LibClass178780 : public LibListObject
{
public:
    /** @brief Start without storage or glyphs. */
    LibClass178780() : glyphs(0)
    {
    }

    /** @brief Free the glyphs and the drawing storage. */
    virtual ~LibClass178780();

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
        unk38 = 11;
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
        unk38 = 11;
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
        unk38 = 11;
        init_resource_rectangle(x, y, width, height, slot, key, flag);
    }

    /** @brief Destroy the text widget. */
    virtual ~LibTextWidget();

    /** @brief Refresh the text widget drawing state. */
    virtual void func_00413D20();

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
    virtual ~LibClass178720();

    /** @brief Lay the text out and draw its records once, waiting for the texture upload when one is queued. */
    virtual void draw();
};
#endif

#endif
