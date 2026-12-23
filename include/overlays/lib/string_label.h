#ifndef SO3_OVERLAYS_LIB_STRING_LABEL_H
#define SO3_OVERLAYS_LIB_STRING_LABEL_H

#include "types.h"
#include "main/main.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/lib/image_animation.h"

class LibImageWidget;
class LibPageWaitIcon;
struct LibStringLabel;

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

/**
 * @brief Draw an image animation's current frame into a packet.
 * @param animation Animation to draw.
 * @param cursor Packet cursor; advanced past what is written.
 * @param origin Origin the animation's position is relative to.
 * @param depth Depth value.
 * @param scale Scale.
 * @param flag Draw flag.
 */
/**
 * Icon a message window shows while it waits for confirm: a centre image with two trails of ten cells orbiting it,
 * fading in and out. Vtable D_175170 in main data.
 */
class LibPageWaitIcon : public LibWidget
{
public:
    inline LibPageWaitIcon();

    /** @brief Refresh the widget's drawing state. */
    virtual void update_widget();

    /** @brief Draw the widget. */
    virtual void draw();

    virtual ~LibPageWaitIcon();

    /**
     * @brief Place the widget and set up its animations: the main one from display chunk 0x43, then two rows of ten
     *        cells from chunk 0x44 in the two row colors.
     * @param x Horizontal position.
     * @param y Vertical position.
     * @return 1 on success, 0 when the drawing storage can't be allocated.
     */
    s32 init(float x, float y);

    LibStorageBlock0C unk40;
    u8 unk4c[4];
    LibImageAnimation centre;
    LibImageAnimation cells[2][10];
    float orbit_angle;
    float trail_scale;
    s32 fading_out;
    s32 fade_state;
    u8 shown;
};

/** Widget that plays an image animation, from a display chunk or from an image source, with vtable D_175110 in main data. */
class LibImageWidget : public LibWidget
{
public:
    /** @brief Initialize the owned storage and drawing state for kind 7. */
    LibImageWidget()
    {
        kind = 7;
    }

    virtual ~LibImageWidget();

    /** @brief Refresh the resource drawing state. */
    virtual void update_widget();

    /** @brief Draw the resource widget. */
    virtual void draw();

    LibStorageBlock0C unk40;
    // The older Field build (1070-00) keeps the animation where it is here, after its larger LibWidget.
#ifndef SO3_FIELD_1070
    u8 unk4c[4];
#endif
    LibImageAnimation animation;
    void* source;
    LibImageFormat format;
    s32 display_chunk;
    u32 start_frame;
    u8 paused;
    u8 reload_pending;
    u8 unkca[2];
};

/**
 * @brief Set the animated image widget up: its position, drawing storage, resource and image format.
 * @param object Widget to set up.
 * @param resource Resource identifier, or negative for none.
 * @param source Image source, or null.
 * @param format Image format to copy, or null to keep the widget's.
 * @param start_frame Frame the animation starts from.
 * @param paused Nonzero to hold the animation on its first frame.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @return One on success, or zero when the drawing storage can't be allocated.
 */
s32 lib_image_widget_init(LibImageWidget* object, s32 resource, void* source, const LibImageFormat* format, u32 start_frame,
                          u8 paused, float x, float y);

/** String-backed drawing widget with MAIN vtable at 0x175140. */
struct LibStringLabel : public LibDrawWidget
{
    /** @brief Initialize the string-backed drawing widget. */
    LibStringLabel()
    {
        kind = 14;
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
        kind = 14;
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
