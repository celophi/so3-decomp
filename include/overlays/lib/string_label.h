#ifndef SO3_OVERLAYS_LIB_STRING_LABEL_H
#define SO3_OVERLAYS_LIB_STRING_LABEL_H

#include "types.h"
#include "main/main.h"
#include "include_asm.h"
#include "vu0.h"
#include "main/resident_data.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/lib/image_animation.h"

#ifdef __cplusplus
class ItemCreationClass175110;
class LibClass175170;
struct LibStringLabel;
#else
typedef struct ItemCreationClass175110 ItemCreationClass175110;
typedef struct LibClass175170 LibClass175170;
typedef struct LibStringLabel LibStringLabel;
#endif

#ifdef __cplusplus
typedef ItemCreationClass175110 LibClass175110;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Refresh the record widget and return its measured bounds.
 * @param object Record widget holding the display data.
 * @return Four bounds components stored at offset 0xE8.
 */
LibTextExtent* func_00467950(LibStringLabel* object);

/**
 * @brief Count glyphs in the widget's current text.
 * @param object String-backed widget.
 * @return Converted glyph count.
 */
s32 func_004679B0(LibStringLabel* object);
#ifdef __cplusplus
}
#endif

extern "C" s32 func_00468230(LibClass175170* object, float x, float y);
#ifdef __cplusplus

/**
 * @brief Draw an image animation's current frame into a packet.
 * @param animation Animation to draw.
 * @param cursor Packet cursor; advanced past what is written.
 * @param origin Origin the animation's position is relative to.
 * @param depth Depth value.
 * @param scale Scale.
 * @param flag Draw flag.
 */
/** Partial Lib widget with vtable D_175170 in main data. */
class LibClass175170 : public LibWidget
{
public:
    /** @brief Refresh the widget's drawing state. */
    virtual void func_00413D20();

    /** @brief Draw the widget. */
    virtual void draw();

    virtual ~LibClass175170();

    LibStorageBlock0C unk40;
    u8 unk4c[4];
    LibImageAnimation unk50;
    LibImageAnimation cells[2][10];
    float unk884;
    float unk888;
    s32 unk88c;
    s32 unk890;
    u8 unk894;
};

/** Partial widget with resident vtable at 0x175110. */
class ItemCreationClass175110 : public LibWidget
{
public:
    /** @brief Initialize the owned storage and drawing state for kind 7. */
    ItemCreationClass175110()
    {
        unk38 = 7;
    }

    virtual ~ItemCreationClass175110();

    /** @brief Refresh the resource drawing state. */
    virtual void func_00413D20();

    /** @brief Draw the resource widget. */
    virtual void draw();

    LibStorageBlock0C unk40;
    u8 unk4c[4];
    LibImageAnimation unk50;
    void* unkb4;
    LibImageFormat unkb8;
    s32 unkc0;
    u32 unkc4;
    u8 unkc8;
    u8 unkc9;
    u8 unkca[2];
};

/** String-backed drawing widget with MAIN vtable at 0x175140. */
struct LibStringLabel : public LibDrawWidget
{
    /** @brief Initialize the string-backed drawing widget. */
    LibStringLabel()
    {
        unk38 = 14;
    }

    /**
     * @brief Initialize the label with its string and rectangle.
     * @param value String to draw.
     * @param flag Text flag.
     * @param x Left edge.
     * @param y Top edge.
     * @param width Width.
     * @param height Height.
     */
    LibStringLabel(const char* value, u8 flag, float x, float y, float width, float height)
    {
        unk38 = 14;
        init_text_rectangle(x, y, width, height, value, flag);
    }

    /**
     * @brief Change the string and mark the label for redraw.
     * @param value New string.
     */
    void set_text(const char* value)
    {
        text = value;
        needs_redraw = 1;
    }

    virtual ~LibStringLabel();

    /** @brief Draw the string-backed widget. */
    virtual void draw();

    /**
     * @brief Lay the string out off screen and measure it.
     * @return Extent of the laid-out string.
     */
    LibTextExtent* measure();

    /**
     * @brief Count the character codes in the string.
     * @return Number of codes.
     */
    s32 count_codes();

    /**
     * @brief Configure the drawing rectangle and string.
     * @param x Horizontal position.
     * @param y Vertical position.
     * @param width Drawing width.
     * @param height Drawing height.
     * @param value String to draw.
     * @param flag Drawing flag.
     * @return One on success, or zero when the drawing storage couldn't be set up.
     */
    s32 init_text_rectangle(float x, float y, float width, float height, const char* value, u8 flag);

    const char* text;
};
#endif

#endif
