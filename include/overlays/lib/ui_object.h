#ifndef SO3_LIB_UI_OBJECT_H
#define SO3_LIB_UI_OBJECT_H

#include "types.h"
#include "overlays/lib/clip_region.h"

class LibContainer;
struct LibWidget;

/** Widget rectangle: top-left corner and size. */
typedef struct LibUiRect
{
    float x;
    float y;
    float width;
    float height;
} LibUiRect;
/** Partial 0x40-byte widget base, with MAIN vtable D_178600. */
struct LibWidget : public LibListObject
{
    /** @brief Initialize the widget rectangle and state bytes. */
    LibWidget();

    /** @brief Destroy the widget. */
    virtual ~LibWidget();

    /** @brief Delete the widget through its virtual destructor. */
    virtual void destroy();

    /** @brief Virtual widget slot at 0x1C; its base implementation does no work. */
    virtual void update_widget();

    /** @brief Draw the widget; the base implementation does no work. */
    virtual void draw();

    /**
     * @brief Set the widget rectangle and mark it for redraw.
     * @param x Left edge.
     * @param y Top edge.
     * @param width Rectangle width.
     * @param height Rectangle height.
     */
    void set_rect(float x, float y, float width, float height)
    {
        rect.x = x;
        rect.y = y;
        rect.width = width;
        rect.height = height;
        needs_redraw = 1;
    }

    /**
     * @brief Move the widget and mark it for redraw.
     * @param x Horizontal position.
     * @param y Vertical position.
     */
    void set_position(float x, float y)
    {
        rect.x = x;
        rect.y = y;
        needs_redraw = 1;
    }

    /**
     * @brief Set the widget's width and mark it for redraw.
     * @param width New width.
     */
    void set_width(float width)
    {
        rect.width = width;
        needs_redraw = 1;
    }

#ifdef SO3_FIELD_1070
    // TODO: the older Field build (1070-00) has one more word here; nothing it uses reads it.
    u32 unk14;
#endif
    LibContainer* container;
    LibUiRect rect;
    float draw_alpha;
    u64* packet;
    u64* packet_tag;
    u32 depth_offset;
    u8 kind;
    u8 active;
    u8 released;
    u8 packet_ready;
    u8 needs_redraw;
    u8 enabled;
    u8 update_enabled;
    u8 visible;
};

/** Managed three-word DMA storage, initialized by clearing its allocation. */
class LibStorageBlock0C
{
public:
    /** @brief Clear the owned allocation. */
    LibStorageBlock0C()
    {
        allocation = 0;
    }

    /** @brief Release the owned allocation. */
    ~LibStorageBlock0C();

    void* allocation;
    void* aligned;
    u32 dma_address;
};

#endif
