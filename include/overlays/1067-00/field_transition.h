#ifndef SO3_OVERLAYS_1067_00_FIELD_TRANSITION_H
#define SO3_OVERLAYS_1067_00_FIELD_TRANSITION_H

#include "types.h"
#include "overlays/1067-00/glow_effects.h"

/**
 * Sends the player back to the field's return point (kept in FieldDisplayScript) after a delay, with vtable D_155540
 * in main data.
 */
class FieldReturnTransition : public FieldListObject
{
public:
    /** @brief Start with a 50-tick delay, the fade not started and no glow burst. */
    FieldReturnTransition()
    {
        timer = 50.0f;
        fade_started = 0;
        glow_burst = 0;
    }

    virtual ~FieldReturnTransition();

    /**
     * @brief Report the list this object joins by default.
     * @return Always 4.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and add it to the resident release queue. */
    virtual void release();

    /**
     * @brief Count down the delay and fade out; then put the player and the camera back at the field's return point
     * and fade in.
     */
    virtual void update();

    FieldGlowBurst* glow_burst;
    float timer;
    u8 saved_camera_mode;
    u8 fade_started : 1;
    u8 unk1d_1_7 : 7;
};

#endif
