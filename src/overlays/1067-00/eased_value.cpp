#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/eased_value.h"

/** @brief Delete the object through its virtual destructor. */
void FieldObject1573D0::release()
{
    delete this;
}

/**
 * @brief Report the list kind this object goes in.
 * @return Always 4.
 */
s32 FieldObject1573D0::get_default_list_kind()
{
    return 4;
}

/**
 * @brief Start a transition.
 * @param start Value at the start of the transition.
 * @param target Value at the end of the transition.
 * @param duration Transition length in frame ticks.
 */
void FieldObject1573D0::start(float start, float target, float duration)
{
    this->target = target;
    origin = start;
    range = this->target - origin;
    this->duration = duration;
    elapsed = 0.0f;
    value = 1.0f;
    running = 1;
    finished = 0;
}

/** @brief Advance the transition while it runs, easing the value along the curve. */
void FieldObject1573D0::update()
{
    if (running && !finished)
    {
        elapsed += g_frame_ticks;

        if (elapsed >= duration)
        {
            value = target;
            finished = 1;
        }
        else
        {
            value = origin + range * (&curve())->field_component_curve_evaluate(elapsed / duration);
        }
    }
}
