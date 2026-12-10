#ifndef SO3_OVERLAYS_1067_00_FIELD_CLASS_154C10_H
#define SO3_OVERLAYS_1067_00_FIELD_CLASS_154C10_H

#include "types.h"
#include "overlays/1067-00/text_00207AF0.h"
#include "overlays/lib/height_grid.h"

#ifdef __cplusplus
/** Height grid with the vertical band it covers. */
struct FieldHeightEntry
{
    /**
     * @brief Copy the grid and its band.
     * @param other Entry to copy.
     * @return This entry.
     */
    FieldHeightEntry& operator=(const FieldHeightEntry& other);

    LibClass175530* grid;
    s16 top;
    s16 bottom;
};

/** Partial FieldClass151510 with vtable D_154C10 in main data, an owned child at offset 0xD8 and two node lists. */
/** Area a height grid covers on the ground plane. */
struct FieldHeightBounds
{
    FieldHeightBounds()
    {
        max_z = 0.0f;
        max_x = 0.0f;
        min_z = 0.0f;
        min_x = 0.0f;
    }

    float min_x;
    float min_z;
    float max_x;
    float max_z;
};

class FieldClass154C10 : public FieldClass151510
{
public:
    FieldClass154C10();

    /** @brief Destroy the object. */
    virtual ~FieldClass154C10();

    /** @brief Detach and delete the child, release the base object and notify the field context. */
    virtual void func_001DD7B0();

    /** @brief Apply a pending scene show request once the gate allows it, then update the actor and both lists. */
    virtual void update();

    /** @brief Under the field heap, re-add the child, rebuild its scene data, reset the actor and its shapes, and refresh. */
    virtual void func_00204210();

    /**
     * @brief Hand the scene over to a fader that releases it in two frames, restore the camera, then run the base reset.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void func_00204E40(s32 value);

    /**
     * @brief Test the inherited gate while the field context permits it.
     * @return False when context flag bit 5 at offset 0xF5 is clear, context
     *         bit 7 at offset 0xDD is set, or context bit 1 at offset 0xDE is set;
     *         otherwise the inherited gate result.
     */
    virtual bool func_00204420();

    FieldVec4A unkc0;
    FieldHeightEntry* height_entries;
    s32 height_entry_count;
    FieldListObject* unkd8;
    FieldClass1502A0 unkdc;
    FieldClass1502A0 unk154;
    u32 unk1cc;
    u32 unk1d0;
    void* unk1d4;
    u32 unk1d8;
    u32 unk1dc;
    u32 unk1e0;
    FieldHeightBounds cell_bounds;
    u32* cell_masks;
    s8 cell_columns;
    s8 cell_rows;
    u8 unk1fa_0 : 1;
    u8 unk1fa_1 : 1;
    u8 unk1fa_2 : 1;
    u8 unk1fa_3 : 1;
    u8 unk1fa_4_7 : 4;
};

extern "C" {

/**
 * @brief Query a height entry's grid at a point inside its band.
 * @param entry Entry to query.
 * @param point Point to query.
 * @param height Receives the grid height.
 * @param range Margin added to the band; zero skips the band test.
 * @return One with the height written, or zero outside the band or the grid.
 */
bool func_0026EEE0(FieldHeightEntry* entry, const FieldVec4A* point, float* height, s16 range);

/**
 * @brief Point a height entry at a grid and work out its band: the heights of the grid's highest and lowest cells,
 *        holes skipped, in world space.
 * @param entry Entry to fill.
 * @param grid Grid transform.
 */
void func_0026EFA0(FieldHeightEntry* entry, LibClass175530* grid);

/**
 * @brief Reset the actor and release its child, both node lists, its height entries and the buffer at 0x1F4.
 * @param object Actor to release.
 */
void func_0026F3A0(FieldClass154C10* object);
}
#endif

#endif
