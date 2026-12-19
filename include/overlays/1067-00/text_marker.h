#ifndef SO3_OVERLAYS_1067_00_TEXT_MARKER_H
#define SO3_OVERLAYS_1067_00_TEXT_MARKER_H

#include "types.h"
#include "overlays/lib/marker.h"

struct FieldUnderlineInitView;
struct FieldTextUnderlineView;
struct FieldTextBoundsView;
struct LibTextWidget;

/**
 * @brief Set the marker's target text and move the marker over it.
 * @param object Marker to update.
 * @param target Text to follow, or null.
 */
void set_underline_target(FieldTextUnderlineView* object, FieldTextBoundsView* target);

/**
 * @brief Attach the marker to a target text and place it there.
 * @param object Marker to attach.
 * @param target Text to follow, or null to place the marker at the origin with no size.
 * @param color Packed marker color.
 */
void init_text_underline(FieldUnderlineInitView* object, FieldTextBoundsView* target, u32 color);

/** Partial layout of FieldTextUnderline as the underline helpers see it. */
struct FieldTextUnderlineView
{
    void** table;
    u8 unk04[0x24];
    u32 unk28;
    u8 unk2C[0xC];
    u8 state;
    u8 unk39[3];
    u8 flag3C;
    u8 unk3D[2];
    u8 flag3F;
    u32 unk40;
    u8 unk44[0x14];
    void* target;
    u8 tracking;
};

/** Underline that follows a text widget, with vtable D_153170 in main data. */
class FieldTextUnderline : public ItemCreationClass172870
{
public:
    /** @brief Start with no target and tracking off. */
    FieldTextUnderline();

    virtual ~FieldTextUnderline();

    /**
     * @brief Configure the marker for a text display.
     * @param target Text display used for the marker bounds.
     * @param color Packed marker color.
     */
    void init_text_underline(LibTextWidget* target, u32 color);

    /**
     * @brief Update the marker bounds.
     * @param target Text display to follow.
     */
    void set_underline_target(LibTextWidget* target);

    /** @brief Refresh the marker bounds when target tracking is enabled. */
    virtual void func_00413D20();

    void* target;
    u8 tracking;
};

#endif
