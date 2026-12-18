#include "include_asm.h"
#include "overlays/1067-00/path_motion.h"
#include "overlays/1067-00/shape_channel.h"

/** @brief Destroy the derived shape storage and release its owned base buffer. */
FieldShapeChannel::~FieldShapeChannel()
{
}

/**
 * @brief Compute the curve's natural cubic spline coefficients into each point's z.
 *
 * The system is tridiagonal, so one forward pass eliminates the lower diagonal and one backward pass solves it.
 */
void FieldComponentCurve::field_component_curve_build()
{
    s32 count = this->count;
    float* widths = new (0) float[count * 2];
    float* diagonal = widths + count;

    points[0].z = 0.0f;
    points[count - 1].z = 0.0f;

    for (s32 i = 0; i < count - 1; i++)
    {
        widths[i] = points[i + 1].x - points[i].x;
        diagonal[i + 1] = (points[i + 1].y - points[i].y) / widths[i];
    }

    points[1].z = diagonal[2] - diagonal[1] - widths[0] * points[0].z;
    diagonal[1] = 2.0f * (points[2].x - points[0].x);

    for (s32 i = 1; i < count - 2; i++)
    {
        float ratio = widths[i] / diagonal[i];
        points[i + 1].z = diagonal[i + 2] - diagonal[i + 1] - points[i].z * ratio;
        diagonal[i + 1] = 2.0f * (points[i + 2].x - points[i].x) - widths[i] * ratio;
    }

    points[count - 2].z -= widths[count - 2] * points[count - 1].z;

    for (s32 i = count - 2; i > 0; i--)
    {
        points[i].z = (points[i].z - widths[i] * points[i + 1].z) / diagonal[i];
    }

    delete widths;
}

/**
 * @brief Evaluate the cubic curve using its neighboring stored points.
 * @param position Input position.
 * @return Curve value, or zero when fewer than two points are stored.
 */
float FieldComponentCurve::field_component_curve_evaluate(float position)
{
    s32 count = this->count;

    if (count < 2)
    {
        return 0.0f;
    }

    s32 lower = 0;
    s32 upper = count - 1;

    while (lower < upper)
    {
        s32 middle = (s32)((float)(lower + upper) / 2.0f);

        if (points[middle].x < position)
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

    FieldVec4B* point = &points[lower];
    float delta = position - point->x;
    float width = point[1].x - point->x;
    return point->y + delta * ((point[1].y - point->y) / width - width * (2.0f * point->z + point[1].z) +
                              delta * (3.0f * point->z + delta * (point[1].z - point->z) / width));
}

/**
 * @brief Append a component pair to the preallocated curve array.
 * @param first First component.
 * @param second Second component.
 * @return Index of the appended point.
 */
s32 FieldComponentCurve::field_component_curve_append(float first, float second)
{
    points[count] = FieldVec4A(first, second, 0.0f, 1.0f);
    count++;
    return count - 1;
}
