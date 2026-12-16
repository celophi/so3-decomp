#ifndef SO3_OVERLAYS_1067_00_TEXT_MARKER_H
#define SO3_OVERLAYS_1067_00_TEXT_MARKER_H

#include "types.h"
#include "overlays/lib/marker.h"

#ifdef __cplusplus
struct FieldObject23B850;
struct FieldObject23B950;
struct FieldTarget23B850;
struct LibTextWidget;
#else
typedef struct FieldObject23B850 FieldObject23B850;
typedef struct FieldObject23B950 FieldObject23B950;
typedef struct FieldTarget23B850 FieldTarget23B850;
typedef struct LibTextWidget LibTextWidget;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Store a target and refresh the display receiver's position.
 * @param object Display receiver to update.
 * @param target Target supplying the position, or null.
 */
void func_0023B7E0(FieldObject23B950* object, FieldTarget23B850* target);

/**
 * @brief Set a target and pass its position to the field helper.
 * @param object Receiver that stores the target.
 * @param target Target with the position to pass, or null for zero values.
 * @param color Packed color passed to the final helper.
 */
void func_0023B850(FieldObject23B850* object, FieldTarget23B850* target, u32 color);
#ifdef __cplusplus
}
#endif

/** Partial storage for the field target display receiver. */
struct FieldObject23B950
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
    u8 unk5C;
};
#ifdef __cplusplus
/** Field text marker with primary vtable at 0x153170. */
class FieldClass153170 : public ItemCreationClass172870
{
public:
    /** @brief Initialize the Field target marker. */
    FieldClass153170();

    virtual ~FieldClass153170();

    /**
     * @brief Configure the marker for a text display.
     * @param target Text display used for the marker bounds.
     * @param color Packed marker color.
     */
    void func_0023B850(LibTextWidget* target, u32 color);

    /**
     * @brief Update the marker bounds.
     * @param target Text display to follow.
     */
    void func_0023B7E0(LibTextWidget* target);

    /** @brief Refresh the marker bounds when target tracking is enabled. */
    virtual void func_00413D20();

    void* unk58;
    u8 unk5c;
};
#endif

#endif
