#include "include_asm.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/field_random.h"

/**
 * @brief Store the cell the face state's mode, row, expression and blink stage select into its target.
 */
void FieldState5A0::apply_face_cell()
{
    if (target == 0)
    {
        return;
    }

    u8 cell;

    if (mode == 5)
    {
        if (unk0a > 0)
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
        case 3:
            column = unk0a;

            if (column >= 4)
            {
                column = 3;
            }

            columns = 4;
            break;

        case 7:
            column = unk0a;
            columns = 5;
            break;

        case 6:
            if ((unk0a == 0 && stage == 0) || unk0c != unk0a)
            {
                unk0d_0 = 0;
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

                if (unk0a == 0)
                {
                    unk0d_0 = 0;

                    if (stage > 0)
                    {
                        stage--;
                    }

                    timer = 4.0f;
                    unk0c = 0;
                }
                else if (unk0d_0 && unk0c == unk0a)
                {
                    stage--;
                    s8 last = 1;

                    if (unk0d_1)
                    {
                        last = 0;
                    }

                    if (stage <= last)
                    {
                        unk0d_0 = 0;
                        unk0d_1 = (field_random() & 1) != 0;
                    }

                    timer = 4.0f;
                }
                else
                {
                    unk0c = unk0a;
                    stage++;
                    s8 limit = 3;

                    if (unk0a == 1 || unk0a == 2)
                    {
                        limit = 2;
                    }

                    if (stage >= limit)
                    {
                        stage = limit;
                        timer = 6.0f;
                        unk0d_0 = 1;
                    }
                }

                column = stage;
            }

            columns = 4;
            break;
        }

        cell = column + columns * unk09;
    }

    target->cell = cell;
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
