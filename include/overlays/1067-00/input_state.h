#ifndef SO3_OVERLAYS_1067_00_INPUT_STATE_H
#define SO3_OVERLAYS_1067_00_INPUT_STATE_H

#include "types.h"
#include "overlays/1067-00/CharacterManager.h"

class FieldInputState;

/** Field input object holding both pads' button masks and the first pad's sticks. */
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

    virtual void release();

    /** @brief Update this registered object. */
    virtual void update();

    /**
     * @brief Clear transient button masks.
     * @param unused Unused reset argument.
     */
    void clear(s32 unused);

    u32 held[2];
    u32 held_since_clear[2];
    u32 pressed[2];
    u32 repeated[2];
    s32 right_x;
    s32 right_y;
    s32 left_x;
    s32 left_y;
};

#endif
