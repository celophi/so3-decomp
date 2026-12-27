#ifndef SO3_OVERLAYS_LIB_SCREEN_TEXT_H
#define SO3_OVERLAYS_LIB_SCREEN_TEXT_H

#include "types.h"
#include "overlays/lib/debug_allocation.h"
#include "overlays/lib/clip_region.h"

#if defined(SO3_FIELD_1070) || defined(SO3_BATTLE_3253)
extern const char g_text_h_name[];

#endif

/** Partial 0x28-byte screen text printer g_screen_text (vtable D_178E90); its data comes before the vptr. */
class LibScreenText
{
public:
    /**
     * @brief Start without a font.
     * @param quadwords Size of the text packet in quadwords.
     */
    LibScreenText(s32 quadwords = 0x2000) : shared_font(0), font_image(0), packet(LIB_NEW(38, g_text_h_name) LibPacketBuffer(quadwords))
    {
        unk18 = 0;
        depth = 0xFFFF;
    }

    /**
     * @brief Print with a font image somebody else owns.
     * @param image Decoded font image.
     */
    void set_font(void* image)
    {
        shared_font = 1;
        font_image = static_cast<u8*>(image);
    }

    /**
     * @brief Set the depth the text is drawn at.
     * @param value New depth.
     */
    void set_depth(s32 value)
    {
        depth = value;
    }

    // TODO: Every caller sets this to one before printing, but I don't know what it's for.
    /**
     * @brief Set the byte at offset 0x18.
     * @param value New value.
     */
    void set_unk18(u8 value)
    {
        unk18 = value;
    }

    /**
     * @brief Set the default colours and cell size for the display's scale, put the cursor at a screen position
     *        and start the text packet with the font's drawing state.
     * @param x Left margin in screen pixels.
     * @param y Top line in screen pixels.
     */
    void begin(u16 x, u16 y);

    /**
     * @brief Load and decode the font unless one is attached, upload it to its VRAM slot and restart the text at
     *        the top-left corner.
     */
    void load_font();

#if defined(SO3_FIELD_1070) || defined(SO3_BATTLE_3253)
    /**
     * @brief Set the text colour and cell size.
     * @param color Text colour.
     * @param width Cell width in pixels, or -1 to keep it.
     * @param height Cell height in pixels, or -1 to keep it.
     */
    void set_style(u32 color, s32 width, s32 height);

    /**
     * @brief Print a string at the cursor.
     * @param string String to print.
     */
    void print(const char* string);

    /**
     * @brief Move the cursor and the left margin to a screen position.
     * @param x Left margin in screen pixels.
     * @param y Line in screen pixels.
     */
    void set_position(u16 x, u16 y);

    /**
     * @brief Measure a string at the current cell size.
     * @param string String to measure.
     * @return Width in pixels.
     */
    s32 measure(const char* string);
#endif

    s16 left;
    s16 cursor_y;
    s16 cursor_x;
    s16 cell_width;
    s16 cell_height;
    u8 unk0a[2];
    u32 depth;
    u32 color;
    u32 shadow_color;
    u8 unk18;
    u8 shared_font;
    u8 unk1a[2];
    u8* font_image;
    LibPacketBuffer* packet;

    /** @brief Destroy the printer. */
    virtual ~LibScreenText();
};

extern LibScreenText* g_screen_text;

#endif
