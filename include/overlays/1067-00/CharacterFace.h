#ifndef SO3_OVERLAYS_1067_00_CHARACTER_FACE_H
#define SO3_OVERLAYS_1067_00_CHARACTER_FACE_H

#include "types.h"
#include "main/resident_data.h"
#include "overlays/lib/animation_channels.h"

struct LibMorphTarget;

/** Mouth shapes; those above zero are also the numbers of the mouth morphs. */
enum FieldMouthShapes
{
    MOUTH_SHAPE_CLOSED = 0,
    MOUTH_SHAPE_AH = 1,
    MOUTH_SHAPE_EE = 2,
    MOUTH_SHAPE_OO = 3,
    MOUTH_SHAPE_OH = 4
};

/** Mouth drawn as a picture, for actors without mouth morphs. */
struct FieldMouthCells
{
    /** @brief Show the picture for the mouth's row and shape. */
    void apply_mouth_cell();

    /** @brief Open or close a stepped mouth by one picture. */
    void step_stage();

    LibImageSequenceChannel* channel;
    float timer;
    u8 mode;
    u8 row;
    u8 shape;
    u8 stage;
    u8 shown_shape;
    u8 holding : 1;
    u8 close_fully : 1;
};

/** Fade of a morph target's weight toward a goal over a number of frames. */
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
     * @param goal_weight Weight to reach, from 0 to 100.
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

    /** @brief Step the fade by a frame. */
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
     * @param goal_weight Weight to reach, from 0 to 100.
     * @param frames Frames to take, or zero to set the weight at once.
     */
    virtual void start(float goal_weight, float frames);

    /** @brief Step the fade by a frame. */
    virtual void update();
};

/** Fade of a mouth morph. It leaves the mouth alone while an animation is moving it. */
class FieldMouthMorphFade : public FieldMorphFade
{
public:
    /** @brief Start without control of the mouth. */
    FieldMouthMorphFade()
    {
        controls_target = 0;
    }

    /**
     * @brief Start fading toward a weight, unless an animation is moving the mouth.
     * @param goal_weight Weight to reach, from 0 to 100.
     * @param frames Frames to take, or zero to set the weight at once.
     */
    virtual void start(float goal_weight, float frames);

    /** @brief Step the fade, and give up control once the weight is zero. */
    virtual void update();

    u8 controls_target : 1;
};

#endif
