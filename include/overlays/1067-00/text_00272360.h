#ifndef SO3_OVERLAYS_1067_00_TEXT_00272360_H
#define SO3_OVERLAYS_1067_00_TEXT_00272360_H

#include "types.h"
#include "overlays/1067-00/curve.h"

#ifdef __cplusplus
#include "overlays/1067-00/text_001DD3C0.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/grid_emitter.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/image_animation.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/lib.h"
#include "overlays/lib/light_glare.h"
#include "overlays/lib/object_registry.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/tracks.h"

class FieldClass154EF0;

/** 0x90-byte field list with its secondary list base at offset 0x14. */
class FieldClass154E90 : public FieldListObject, public FieldClass1502A0
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object)
    {
        func_004DB570(object);
    }

    FieldClass154E90()
    {
    }

    virtual ~FieldClass154E90();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /** @brief Release the listed objects, detach this node and queue it for release. */
    virtual void func_001DD7B0();

    /** @brief Advance the list's objects when their update conditions hold. */
    virtual void update();

    /** @brief Run every listed object's slot 0x2C handler. */
    void reset_objects();

    /** @brief Run every listed object's slot 0x38 handler. */
    void clear_objects();

    /** @brief Release every listed object: flagged ones through slot 0x28, the rest through their release handler. */
    void release_objects();

    /**
     * @brief Pass a flag to every listed object's slot 0x3C handler.
     * @param enabled Flag to pass.
     */
    void enable_objects(s32 enabled);

    /**
     * @brief Find the next listed object with a key.
     * @param key Key to look for.
     * @param after Object to continue after, or null to search from the start.
     * @return The object found, or null.
     */
    FieldClass154EF0* find_object(u32 key, FieldClass154EF0* after);

    u8 unk8c[4];
};

extern "C" {
#endif

/**
 * @brief Compute coefficients for the owner's component curve.
 * @param object Component-curve owner.
 */
void func_002723E0(FieldClass1514F8* object);

/** Release the auxiliary state at 0x5A4, then clean up the receiver. */
void func_00272B50(void* object);

/**
 * @brief Append a pair of components to the owner's vector array.
 * @param object Component-curve owner.
 * @param first First component.
 * @param second Second component.
 * @return Index of the appended pair.
 */
s32 func_00272950(FieldClass1514F8* object, float first, float second);

/**
 * @brief Evaluate the curve at a floating-point position.
 * @param curve Curve records and count.
 * @param position Input position.
 * @return Interpolated value, or zero when the curve has fewer than two points.
 */
float func_00272820(FieldClass1514F8* curve, float position);

#ifdef __cplusplus
}
#endif

#endif
