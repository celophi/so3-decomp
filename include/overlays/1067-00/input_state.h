#ifndef SO3_OVERLAYS_1067_00_INPUT_STATE_H
#define SO3_OVERLAYS_1067_00_INPUT_STATE_H

#include "types.h"
#include "overlays/1067-00/object_lists.h"

#ifdef __cplusplus
class FieldInputState;
#else
typedef struct FieldInputState FieldInputState;
#endif

#ifdef __cplusplus

/** Field input object with eight transient control words. */
class FieldInputState : public FieldListObject
{
public:
    FieldInputState()
    {
    }

    virtual ~FieldInputState();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    virtual void func_001DD7B0();

    /** @brief Update this registered object. */
    virtual void update();

    /**
     * @brief Clear transient button masks.
     * @param unused Unused reset argument.
     */
    void clear(s32 unused);

    u32 button_masks[8];
    s32 axes[4];
};
#endif

#endif
