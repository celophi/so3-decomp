#ifndef SO3_OVERLAYS_1067_00_TEXT_002934A0_H
#define SO3_OVERLAYS_1067_00_TEXT_002934A0_H

#include "types.h"
#include "overlays/1067-00/curve.h"
#include "overlays/1067-00/text_001DD3C0.h"

/** Listed field object that eases a value along its curve, with vtable D_1573D0 in main data. */
class FieldObject1573D0 : public FieldListObject, public FieldClass1514F8
{
public:
    /** @brief Start with no transition running. */
    FieldObject1573D0()
    {
        running = 0;
    }

    virtual ~FieldObject1573D0()
    {
    }

    /**
     * @brief Report the list kind this object goes in.
     * @return Always 4.
     */
    virtual s32 get_default_list_kind();

    /** @brief Delete the object through its virtual destructor. */
    virtual void func_001DD7B0();

    /** @brief Advance the transition while it runs, easing the value along the curve. */
    virtual void update();

    /**
     * @brief Start a transition.
     * @param start Value at the start of the transition.
     * @param target Value at the end of the transition.
     * @param duration Transition length in frame ticks.
     */
    void start(float start, float target, float duration);

    /**
     * @brief Get the curve the transition eases along.
     * @return The curve base.
     */
    FieldClass1514F8& curve()
    {
        return *this;
    }

    float target;
    float origin;
    float range;
    float duration;
    float elapsed;
    float value;
    u8 running : 1;
    u8 finished : 1;
};

#endif
