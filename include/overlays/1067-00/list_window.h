#ifndef SO3_OVERLAYS_1067_00_LIST_WINDOW_H
#define SO3_OVERLAYS_1067_00_LIST_WINDOW_H

#include "types.h"
#include "overlays/1067-00/window_base.h"

struct FieldObjectCE8D0;
struct LibDrawWidget;

/** Field list parameters preceding the callback base. */
typedef struct FieldStateCE420
{
    struct LibWidget* unk00;
    struct LibWidget* unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    u16 unk18;
    u16 unk1a;
    u16 unk1c;
    u16 unk1e;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u8 unk26;
    u8 unk27;
    u8 unk28;
    u8 pad29[2];
    u8 unk2b;
    u32 unk2c;
    u8 pad30[4];
    float unk34;
    float unk38;
    u8 unk3c;
    u8 unk3d[3];
} FieldStateCE420;

/**
 * @brief Store two byte values and two halfwords, copy the current floats, and clear related state.
 * @param object Receiver to update.
 * @param first First byte value.
 * @param second Value whose low byte is stored.
 * @param third First halfword value.
 * @param fourth Second halfword value.
 */
void func_002CE420(FieldStateCE420* object, u8 first, u32 second, u16 third, u16 fourth);

/**
 * @brief Recompute the selected index and test the runtime input mask against two input words.
 * @param object List state.
 * @return 1 when the first word matches, 0xFFFF (index set to -1) when only the second does, otherwise 0.
 */
u16 func_002CDFB0(FieldStateCE420* object);

/**
 * @brief Return the fixed value one.
 * @param object Receiver of the call.
 * @return One.
 */
int func_002CD9E0(void* object);

class FieldClass15AE60 : public FieldStateCE420
{
public:
    /**
     * @brief Refresh the visible record rows.
     * @param start First record index.
     */
    virtual void refresh_rows(s32 start);

    /**
     * @brief Position the row displays.
     * @param start Base vertical coordinate.
     */
    virtual void set_scroll_position(float start);

    /**
     * @brief Configure the list extent, selected cell, and scroll indicator.
     * @param count Number of records; stored as a halfword.
     * @param start Initial scroll row; stored as a signed halfword.
     * @param selected Relative selection index; stored as a byte.
     */
    void configure_selection(s32 count, s32 start, s32 selected);

    /**
     * @brief Move the list selection with the direction buttons and page with the shoulder buttons.
     * @return True when the selection, scroll or page changed (a cursor sound is played).
     */
    bool handle_navigation();

    /**
     * @brief Step the list's row scroll and move the scroll indicator with it.
     */
    void step_scroll();

    FieldClass153170* selection_marker;
    LibWidget* unk48[15];
    u8 unk84;
    u8 unk85;
    u8 unk86[2];
    s32 unk88;
    u8 unk8c;
    u8 unk8d[3];
};

/** Field list window with its callback base at offset 0xA8. */
class FieldClass15AD40 : public FieldClass15AE70, public FieldClass15AE60
{
public:
    /** @brief Initialize list state and all fifteen display slots. */
    FieldClass15AD40();

    virtual ~FieldClass15AD40();

    /** @brief Process list selection input and refresh pending rows. */
    virtual void func_slot5c();

    /**
     * @brief Update the list marker target, color, and visibility.
     * @param target Display to mark, or null to hide the marker.
     * @param color Packed marker color.
     */
    void set_selection_marker(LibDrawWidget* target, u32 color);

    virtual s32 func_slot104(u32 associated);

    /**
     * @brief Refresh the list for a category.
     * @param category Category byte supplied by the associated state.
     */
    virtual void func_slot108(u8 category);

    /**
     * @brief Set the paired display flags and update auxiliary displays.
     * @param value Low byte stored in each paired display flag.
     * @param alternate Auxiliary flag value; its full value selects the height.
     */
    virtual void func_slot10c(u32 value, u32 alternate);

    /**
     * @brief Set the list flag.
     * @param value Flag value to store.
     */
    virtual void func_slot110(u8 value);
};

#endif
