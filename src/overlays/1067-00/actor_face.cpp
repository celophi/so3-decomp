#include "include_asm.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/field_random.h"

/**
 * @brief Pick the mouth's cell from its row and shape and show it: one kind flaps between two cells
 * while a shape is set, another steps toward the shape a few frames at a time and back.
 */
void FieldMouthCells::apply_mouth_cell()
{
    if (channel == 0)
    {
        return;
    }

    u8 cell;

    if (mode == FACE_CHANNEL_MOUTH_FLAP)
    {
        if (shape > 0)
        {
            cell = (g_field_context_ref->context->update_count & 0x1F) / 16;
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

            if (column >= 4)
            {
                column = 3;
            }

            columns = 4;
            break;

        case FACE_CHANNEL_MOUTH_5_SHAPES:
            column = shape;
            columns = 5;
            break;

        case FACE_CHANNEL_MOUTH_STEPPED:
            if ((shape == 0 && stage == 0) || shown_shape != shape)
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
                timer = 0.0f;

                if (shape == 0)
                {
                    holding = 0;

                    if (stage > 0)
                    {
                        stage--;
                    }

                    timer = 4.0f;
                    shown_shape = 0;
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

                    timer = 4.0f;
                }
                else
                {
                    shown_shape = shape;
                    stage++;
                    s8 limit = 3;

                    if (shape == 1 || shape == 2)
                    {
                        limit = 2;
                    }

                    if (stage >= limit)
                    {
                        stage = limit;
                        timer = 6.0f;
                        holding = 1;
                    }
                }

                column = stage;
            }

            columns = 4;
            break;
        }

        cell = column + columns * row;
    }

    channel->frame = cell;
}

/** @brief Step the fade, then release the latch once the target's weight is zero or less. */
void FieldLatchedMorphFade::update()
{
    step_fade();

    if (latched && target->weight <= 0.0f)
    {
        latched = 0;
    }
}

/**
 * @brief Start fading toward a weight unless a fade is latched and the target's weight is still positive.
 * @param goal_weight Weight to reach.
 * @param frames Frames to take, or zero to set the weight at once.
 */
void FieldLatchedMorphFade::start(float goal_weight, float frames)
{
    if (latched || g_frame_ticks == 0.0f || target->weight <= 0.0f)
    {
        latched = 1;
        begin_fade(goal_weight, frames);
    }
}

/** @brief Step the fade by a frame and apply the weight while it is positive. */
void FieldMorphFade::update()
{
    step_fade();
}

/**
 * @brief Start fading toward a weight; does nothing while the game is paused.
 * @param goal_weight Weight to reach.
 * @param frames Frames to take, or zero to set the weight at once.
 */
void FieldMorphFade::start(float goal_weight, float frames)
{
    begin_fade(goal_weight, frames);
}
