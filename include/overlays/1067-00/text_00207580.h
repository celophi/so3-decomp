#ifndef SO3_OVERLAYS_1067_00_TEXT_00207580_H
#define SO3_OVERLAYS_1067_00_TEXT_00207580_H

#include "types.h"
#include "overlays/1067-00/text_00202240.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Reset two words, store a float value and set a bit.
 * @param object Receiver to update.
 * @param value Integer converted to the float value.
 */
void func_002077B0(FieldState2C* object, int value);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "overlays/1067-00/field_list.h"
#include "overlays/lib/animation.h"

/** Field list object that owns a node list and plays one animation, with vtable D_151260 in main data. */
class FieldClass151260 : public FieldListObject, public FieldClass1502A0
{
public:
    /** @brief Stop and destroy the animation, then release the listed nodes. */
    virtual ~FieldClass151260();

    /**
     * @brief Report this object's default list kind.
     * @return Always 4.
     */
    virtual s32 get_default_list_kind();

    /** @brief Update the listed nodes, then advance the animation frame. */
    virtual void update();

    LibAnimation* animation;
    float frame;
};
#endif

#endif
