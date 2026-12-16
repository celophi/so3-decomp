#include "include_asm.h"
#include "overlays/1067-00/path_motion.h"
#include "overlays/1067-00/shape_channel.h"

/** @brief Destroy the derived shape storage and release its owned base buffer. */
FieldClass154D20::~FieldClass154D20()
{
}

/**
 * @brief Compute the curve's natural cubic spline coefficients into each point's z.
 *
 * The system is tridiagonal, so one forward pass eliminates the lower diagonal and one backward pass solves it.
 * @param object Curve owner with at least three points.
 */
void func_002723E0(FieldClass1514F8* object)
{
    s32 count = object->unk00;
    float* widths = new (0) float[count * 2];
    float* diagonal = widths + count;

    object->unk04[0].z = 0.0f;
    object->unk04[count - 1].z = 0.0f;

    for (s32 i = 0; i < count - 1; i++)
    {
        widths[i] = object->unk04[i + 1].x - object->unk04[i].x;
        diagonal[i + 1] = (object->unk04[i + 1].y - object->unk04[i].y) / widths[i];
    }

    object->unk04[1].z = diagonal[2] - diagonal[1] - widths[0] * object->unk04[0].z;
    diagonal[1] = 2.0f * (object->unk04[2].x - object->unk04[0].x);

    for (s32 i = 1; i < count - 2; i++)
    {
        float ratio = widths[i] / diagonal[i];
        object->unk04[i + 1].z = diagonal[i + 2] - diagonal[i + 1] - object->unk04[i].z * ratio;
        diagonal[i + 1] = 2.0f * (object->unk04[i + 2].x - object->unk04[i].x) - widths[i] * ratio;
    }

    object->unk04[count - 2].z -= widths[count - 2] * object->unk04[count - 1].z;

    for (s32 i = count - 2; i > 0; i--)
    {
        object->unk04[i].z = (object->unk04[i].z - widths[i] * object->unk04[i + 1].z) / diagonal[i];
    }

    delete widths;
}

/**
 * @brief Evaluate the cubic curve using its neighboring stored points.
 * @param curve Curve owner containing the points and coefficients.
 * @param position Input position.
 * @return Curve value, or zero when fewer than two points are stored.
 */
extern "C" float func_00272820(FieldClass1514F8* curve, float position)
{
    s32 count = curve->unk00;

    if (count < 2)
    {
        return 0.0f;
    }

    s32 lower = 0;
    s32 upper = count - 1;

    while (lower < upper)
    {
        s32 middle = (s32)((float)(lower + upper) / 2.0f);

        if (curve->unk04[middle].x < position)
        {
            lower = middle + 1;
        }
        else
        {
            upper = middle;
        }
    }

    if (lower > 0)
    {
        lower--;
    }

    FieldVec4B* point = &curve->unk04[lower];
    float delta = position - point->x;
    float width = point[1].x - point->x;
    return point->y + delta * ((point[1].y - point->y) / width - width * (2.0f * point->z + point[1].z) +
                              delta * (3.0f * point->z + delta * (point[1].z - point->z) / width));
}

/**
 * @brief Append a component pair to the preallocated curve array.
 * @param object Curve owner with space for another point.
 * @param first First component.
 * @param second Second component.
 * @return Index of the appended point.
 */
extern "C" s32 func_00272950(FieldClass1514F8* object, float first, float second)
{
    object->unk04[object->unk00] = FieldVec4A(first, second, 0.0f, 1.0f);
    object->unk00++;
    return object->unk00 - 1;
}
