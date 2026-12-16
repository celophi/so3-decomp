#ifndef SO3_OVERLAYS_1067_00_ACTOR_FACE_H
#define SO3_OVERLAYS_1067_00_ACTOR_FACE_H

#include "types.h"
#include "main/resident_data.h"
#include "overlays/lib/animation_channels.h"

#ifdef __cplusplus
struct LibMorphTarget;
#else
typedef struct LibMorphTarget LibMorphTarget;
#endif

#ifdef __cplusplus

/** Fade of a morph target's weight toward a goal over a number of frames, with vtable D_1570C0; the vtable follows the data. */
class FieldMorphFade
{
public:
    /** @brief Start with no target and a zero weight, not fading. */
    FieldMorphFade()
    {
        target = 0;
        weight = 0.0f;
        remaining = 0.0f;
    }

    LibMorphTarget* target;
    float weight;
    float goal;
    float rate;
    float remaining;

    /**
     * @brief Start fading toward a weight; does nothing while the game is paused.
     * @param goal_weight Weight to reach.
     * @param frames Frames to take, or zero to set the weight at once.
     */
    void begin_fade(float goal_weight, float frames)
    {
        if (g_frame_ticks != 0.0f)
        {
            goal = goal_weight;

            if (frames == 0.0f)
            {
                lib_morph_target_set_weight(target, goal_weight);
                weight = goal_weight;
                remaining = 0.0f;
            }
            else
            {
                remaining = frames;
                rate = (goal - weight) / remaining;
            }
        }
    }

    /** @brief Step the fade by a frame and apply the weight while it is positive. */
    void step_fade()
    {
        if (remaining > 0.0f)
        {
            remaining -= g_frame_ticks;

            if (remaining <= 0.0f)
            {
                weight = goal;
                lib_morph_target_set_weight(target, weight);
                remaining = 0.0f;
            }
            else
            {
                weight += rate * g_frame_ticks;
            }
        }

        if (weight > 0.0f)
        {
            lib_morph_target_set_weight(target, weight);
        }
    }

    /**
     * @brief Start fading toward a weight; does nothing while the game is paused.
     * @param goal_weight Weight to reach.
     * @param frames Frames to take, or zero to set the weight at once.
     */
    virtual void start(float goal_weight, float frames);

    /** @brief Step the fade by a frame and apply the weight while it is positive. */
    virtual void update();
};

/** Morph fade that latches once started and only restarts after the target's weight has dropped to zero, with vtable D_1570B0. */
class FieldLatchedMorphFade : public FieldMorphFade
{
public:
    /** @brief Start unlatched. */
    FieldLatchedMorphFade()
    {
        latched = 0;
    }

    /**
     * @brief Start fading toward a weight unless a fade is latched and the target's weight is still positive.
     * @param goal_weight Weight to reach.
     * @param frames Frames to take, or zero to set the weight at once.
     */
    virtual void start(float goal_weight, float frames);

    /** @brief Step the fade, then release the latch once the target's weight is zero or less. */
    virtual void update();

    u8 latched : 1;
    u8 unk18_1_7 : 7;
};
#endif

#endif
