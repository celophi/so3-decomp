#ifndef SO3_OVERLAYS_1067_00_RESOURCE_WIDGETS_H
#define SO3_OVERLAYS_1067_00_RESOURCE_WIDGETS_H

#include "types.h"
#include "overlays/1067-00/buffer_slots.h"

class FieldBevelPanel;
struct ItemCreationOptionResourceDisplay;
class LibContainer;

/**
 * @brief Resize the panel's fill quad, if it has one, and mark it for redraw.
 * @param object Panel to resize.
 * @param width New fill width.
 * @param height New fill height.
 */
void set_bevel_panel_fill_size(FieldBevelPanel* object, float width, float height);

/**
 * @brief Store the panel's rectangle and edge levels, create its fill quad and, when bevelled, its four edges.
 * @param object Panel; nothing is created without a container.
 * @param light_level Grey level of the top and left edges.
 * @param dark_level Grey level of the bottom and right edges.
 * @param colors Four packed fill colours.
 * @param x Horizontal position.
 * @param y Vertical position.
 * @param width Panel width.
 * @param height Panel height.
 * @return One once the panel is set up, or zero without a container.
 */
s32 create_coloured_panel(FieldBevelPanel* object, u8 light_level, u8 dark_level, const LibWidgetColors4C5590* colors,
                             float x, float y, float width, float height);

/**
 * @brief Replace the image, record and slot that are given, then flag the image as changed.
 * @param object Image display to update.
 * @param image Image allocation, or null to keep the current one.
 * @param record Resource record, or null to keep the current one.
 * @param slot Allocation slot, or zero to keep the current one.
 */
void replace_image(ItemCreationOptionResourceDisplay* object, void* image, FieldResourceRecord* record, u32 slot);

/**
 * @brief Allocate the display's drawing storage and set its record and position.
 * @param object Image display to update.
 * @param x Horizontal coordinate.
 * @param y Vertical coordinate.
 * @param record Resource record to display.
 * @return One on success, or zero when allocation fails.
 */
s32 init_image_display(ItemCreationOptionResourceDisplay* object, float x, float y, FieldResourceRecord* record);

/** Filled panel with optional light and dark bevel edges; MAIN vtable at 0x15B200. */
class FieldBevelPanel
{
public:
    LibContainer* container;
    float x;
    float y;
    float width;
    float height;
    u8 light_level;
    u8 dark_level;
    u8 unk16[2];
    LibWidgetColors4C5590 edge_colors;
    u8 bevelled;
    u8 unk29[3];
    float edge_alpha;
    LibWidget* fill;

    /**
     * @brief Start the panel empty in a container.
     * @param parent Container the panel draws in.
     * @param with_bevel Nonzero to draw the bevel edges.
     */
    FieldBevelPanel(LibContainer* parent, u8 with_bevel);

    virtual ~FieldBevelPanel();
};

/** Widget that uploads an image resource's texture and palette and draws a frame of it; resident table 0x15B240. */
struct ItemCreationOptionResourceDisplay : public ItemCreationClass175110
{
    /** @brief Initialize the resource widget and clear its trailing state. */
    ItemCreationOptionResourceDisplay()
    {
        unk124 = 0;
        unk120 = 0;
        unk11c = 0;
        unk118 = 0;
        clear_resources();
    }

    /**
     * @brief Replace the image, record and slot that are given, then flag the image as changed.
     * @param image Image allocation, or null to keep the current one.
     * @param record Resource record, or null to keep the current one.
     * @param slot Allocation slot, or zero to keep the current one.
     */
    void replace_image(void* image, FieldResourceRecord* record, u32 slot);

    /** @brief Clear the image, record, slot and texture layout. */
    void clear_resources();

    /**
     * @brief Allocate the resource drawing storage and set its record and position.
     * @param x Horizontal coordinate.
     * @param y Vertical coordinate.
     * @param record Resource record to display.
     * @return One on success, or zero if drawing-storage allocation fails.
     */
    s32 init_image_display(float x, float y, FieldResourceRecord* record);

    virtual ~ItemCreationOptionResourceDisplay();

    /** @brief Mark the widget for redraw and refresh its base drawing state. */
    virtual void func_00413D20();

    /** @brief Upload the image's texture and palette, then draw the animation frame from them once. */
    virtual void draw();

    void* image_buffer;
    u8 image_slot;
    u8 unkd1[0x37];
    FieldResourceRecord* resource_record;
    u16 texture_base;
    u16 clut_base;
    u8 buffer_width;
    u8 pixel_format;
    u8 width_log2;
    u8 height_log2;
    u8 image_changed;
    u8 unk115[3];
    u32 unk118;
    u32 unk11c;
    u32 unk120;
    u32 unk124;
};

#endif
