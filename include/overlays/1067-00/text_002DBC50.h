#ifndef SO3_OVERLAYS_1067_00_TEXT_002DBC50_H
#define SO3_OVERLAYS_1067_00_TEXT_002DBC50_H

#include "types.h"
#include "overlays/1067-00/text_002DB1D0.h"
#include "overlays/1067-00/text_002AE9E0.h"

struct FieldReset2DCA70;
struct FieldReset2DCA90;
struct FieldFloatState2DCCF0;

#ifdef __cplusplus
class FieldClass15B900;

/** Partial list owner with vtable D_15B950 in main data and three track handlers. */
class FieldClass15B950 : public FieldClass1502A0
{
public:
    /** @brief Clear the owned track and set the component count. */
    FieldClass15B950()
    {
        unk78 = 0;
        unk88 = 4;
    }

    /** @brief Release the owned track, then destroy the list. */
    virtual ~FieldClass15B950();

    /**
     * @brief Append the listed vectors to the track and release their nodes.
     * @param key Running sort value updated for each node.
     */
    virtual void func_002DD7B0(float* key);

    /**
     * @brief Replace the track using the supplied initial component.
     * @param first Initial first component.
     * @param reuse Nonzero allows derived handlers to reuse existing track data.
     */
    virtual void func_002DD870(const float* first, s32 reuse);

    /** @brief Clear the listed nodes and release the owned track. */
    virtual void func_002DDA70();

    /**
     * @brief Advance the track time by one frame and sample the track.
     * @param output Sampled vector.
     * @param unused Unused; callers pass 0.
     * @return One when there is no track or a one-shot track finished, otherwise zero.
     */
    virtual bool func_002DD5F0(FieldVec4B* output, s32 unused);

    FieldClass1595D0* unk78;
    float unk7c;
    float unk80;
    u32 unk84;
    u8 unk88;
    u8 unk89_0 : 1;
    u8 unk89_1_7 : 7;
    u8 unk8a[2];
};

/**
 * @brief Append a keyed node holding three vectors to the list.
 * @param list List to append to.
 * @param first First vector.
 * @param second Second vector.
 * @param third Third vector.
 * @param key Node key.
 */
extern "C" void func_002DD990(FieldClass15B950* list, const FieldVec4A* first, const FieldVec4A* second,
                              const FieldVec4A* third, float key);
#endif

#ifdef __cplusplus
extern "C" {
#endif


/**
 * @brief Detach the object and append it to the resident object queue.
 * @param object Object to detach and queue.
 */
void func_002DCA40(FieldListObject* object);

/**
 * @brief Clear the state at offsets 0x40 through 0x50.
 * @param object State to reset.
 */
void func_002DCA70(FieldReset2DCA70* object);

/**
 * @brief Clear the state at offsets 0x18 through 0x28.
 * @param object State to reset.
 */
void func_002DCA90(FieldReset2DCA90* object);

/**
 * @brief Store a float divisor and ratio, then clear two state words.
 * @param object State to update.
 * @param value_a0 Pointer stored at offset 0xA0.
 * @param value_a4 Value stored at offset 0xA4.
 * @param value_90 Divisor stored at offset 0x90.
 * @param value_98 Numerator used to derive the value at offset 0x98.
 */
void func_002DCCF0(FieldFloatState2DCCF0* object, void* value_a0, s32 value_a4, float value_90, float value_98);

/**
 * @brief Check whether a usable item would do anything.
 * @param allocation Item to use.
 * @param index Party position to use it on, or negative for none.
 * @return Whether any of its effects applies.
 */
bool func_002DDB50(struct ItemCreationAllocationRecord* allocation, s32 index);

#ifdef __cplusplus
}
#endif

#endif
