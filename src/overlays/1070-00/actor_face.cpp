#include "include_asm.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/field_random.h"

#define MOUTH_FLAP_UPDATES 16
#define MOUTH_ROW_CELLS 4
#define MOUTH_5_SHAPES_ROW_CELLS 5
#define MOUTH_WIDEST_STAGE 3
#define MOUTH_WIDEST_STAGE_AH_EE 2
#define MOUTH_HOLD_TICKS 6.0f
#define MOUTH_CLOSE_TICKS 4.0f

/** @brief Open or close a stepped mouth by one picture. */
inline void FieldMouthCells::step_stage()
{
    timer = 0.0f;

    if (shape == MOUTH_SHAPE_CLOSED)
    {
        holding = 0;

        if (stage > 0)
        {
            stage--;
        }

        timer = MOUTH_CLOSE_TICKS;
        shown_shape = MOUTH_SHAPE_CLOSED;
    }
    else if (holding && shown_shape == shape)
    {
        stage--;
        s8 last = 1;

        if (close_fully)
        {
            last = 0;
        }

        if (stage <= last)
        {
            holding = 0;
            close_fully = (field_random() & 1) != 0;
        }

        timer = MOUTH_CLOSE_TICKS;
    }
    else
    {
        shown_shape = shape;
        stage++;
        s8 widest = MOUTH_WIDEST_STAGE;

        if (shape == MOUTH_SHAPE_AH || shape == MOUTH_SHAPE_EE)
        {
            widest = MOUTH_WIDEST_STAGE_AH_EE;
        }

        if (stage >= widest)
        {
            stage = widest;
            timer = MOUTH_HOLD_TICKS;
            holding = 1;
        }
    }
}

/** @brief Show the picture for the mouth's row and shape. */
void FieldMouthCells::apply_mouth_cell()
{
    if (channel == 0)
    {
        return;
    }

    u8 cell;

    if (mode == FACE_CHANNEL_MOUTH_FLAP)
    {
        if (shape > MOUTH_SHAPE_CLOSED)
        {
            cell = (g_field_context_ref->context->update_count & (2 * MOUTH_FLAP_UPDATES - 1)) / MOUTH_FLAP_UPDATES;
        }
        else
        {
            cell = 0;
        }
    }
    else
    {
        s8 columns;
        u8 column;

        switch (mode)
        {
        case FACE_CHANNEL_MOUTH_4_SHAPES:
            column = shape;

            if (column >= MOUTH_ROW_CELLS)
            {
                column = MOUTH_ROW_CELLS - 1;
            }

            columns = MOUTH_ROW_CELLS;
            break;

        case FACE_CHANNEL_MOUTH_5_SHAPES:
            column = shape;
            columns = MOUTH_5_SHAPES_ROW_CELLS;
            break;

        case FACE_CHANNEL_MOUTH_STEPPED:
            if ((shape == MOUTH_SHAPE_CLOSED && stage == 0) || shown_shape != shape)
            {
                holding = 0;
                timer = 0.0f;
            }

            if (timer > 0.0f)
            {
                timer -= g_frame_ticks;
                column = stage;
            }
            else
            {
                step_stage();
                column = stage;
            }

            columns = MOUTH_ROW_CELLS;
            break;
        }

        cell = column + columns * row;
    }

    channel->frame = cell;
}

/** @brief Step the fade, and give up control once the weight is zero. */
void FieldMouthMorphFade::update()
{
    step_fade();

    if (controls_target && target->weight <= 0.0f)
    {
        controls_target = 0;
    }
}

/**
 * @brief Start fading toward a weight, unless an animation is moving the mouth.
 * @param goal_weight Weight to reach, from 0 to 100.
 * @param frames Frames to take, or zero to set the weight at once.
 */
void FieldMouthMorphFade::start(float goal_weight, float frames)
{
    if (controls_target || g_frame_ticks == 0.0f || target->weight <= 0.0f)
    {
        controls_target = 1;
        begin_fade(goal_weight, frames);
    }
}

/** @brief Step the fade by a frame. */
void FieldMorphFade::update()
{
    step_fade();
}

/**
 * @brief Start fading toward a weight; does nothing while the game is paused.
 * @param goal_weight Weight to reach, from 0 to 100.
 * @param frames Frames to take, or zero to set the weight at once.
 */
void FieldMorphFade::start(float goal_weight, float frames)
{
    begin_fade(goal_weight, frames);
}
