#include "include_asm.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/field_random.h"

/**
 * @brief Store the cell the face state's mode, row, expression and blink stage select into its target.
 * @param face Face state to update; does nothing without a target.
 */
void func_002900A0(FieldState5A0* face)
{
    if (face->target == 0)
    {
        return;
    }

    u8 cell;

    if (face->mode == 5)
    {
        if (face->unk0a > 0)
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

        switch (face->mode)
        {
        case 3:
            column = face->unk0a;

            if (column >= 4)
            {
                column = 3;
            }

            columns = 4;
            break;

        case 7:
            column = face->unk0a;
            columns = 5;
            break;

        case 6:
            if ((face->unk0a == 0 && face->stage == 0) || face->unk0c != face->unk0a)
            {
                face->unk0d_0 = 0;
                face->timer = 0.0f;
            }

            if (face->timer > 0.0f)
            {
                face->timer -= g_frame_ticks;
                column = face->stage;
            }
            else
            {
                face->timer = 0.0f;

                if (face->unk0a == 0)
                {
                    face->unk0d_0 = 0;

                    if (face->stage > 0)
                    {
                        face->stage--;
                    }

                    face->timer = 4.0f;
                    face->unk0c = 0;
                }
                else if (face->unk0d_0 && face->unk0c == face->unk0a)
                {
                    face->stage--;
                    s8 last = 1;

                    if (face->unk0d_1)
                    {
                        last = 0;
                    }

                    if (face->stage <= last)
                    {
                        face->unk0d_0 = 0;
                        face->unk0d_1 = (field_random() & 1) != 0;
                    }

                    face->timer = 4.0f;
                }
                else
                {
                    face->unk0c = face->unk0a;
                    face->stage++;
                    s8 limit = 3;

                    if (face->unk0a == 1 || face->unk0a == 2)
                    {
                        limit = 2;
                    }

                    if (face->stage >= limit)
                    {
                        face->stage = limit;
                        face->timer = 6.0f;
                        face->unk0d_0 = 1;
                    }
                }

                column = face->stage;
            }

            columns = 4;
            break;
        }

        cell = column + columns * face->unk09;
    }

    face->target->cell = cell;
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
