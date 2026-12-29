#ifndef SO3_OVERLAYS_1067_00_CURVE_H
#define SO3_OVERLAYS_1067_00_CURVE_H

#include "types.h"
#include "overlays/lib/vector.h"
#ifdef SO3_FIELD_1070
#include "overlays/lib/debug_allocation.h"

extern const char g_spline_controller_h_name[];
extern const char g_spline_controller_h_name_2[];
#endif

class FieldComponentCurve;

/**
 * Natural cubic spline through points added in increasing position order, with vtable D_1514F8 in main data. Each
 * point holds its position in x, its value in y and, once built, its spline coefficient in z.
 */
class FieldComponentCurve
{
public:
    /**
     * @brief Solve the spline coefficients of the added points; needs at least three.
     */
    void build_spline();

    /**
     * @brief Evaluate the spline.
     * @param position Position to evaluate at.
     * @return Interpolated value, or zero when the curve has fewer than two points.
     */
    float evaluate(float position);

    /**
     * @brief Drop all points and allocate room for new ones.
     * @param capacity Number of points that will be added.
     */
    void allocate_points(s32 capacity)
    {
        count = 0;
        delete[] points;
        points = 0;
#ifdef SO3_FIELD_1070
        points = new (37, g_spline_controller_h_name_2) FieldVec4B[capacity];

        if (!points)
        {
            debug_report_error(40, g_spline_controller_h_name, 0xA11E, 0, 0, 0, 0);
        }
#else
        points = new (0) FieldVec4B[capacity];
#endif
    }

    /**
     * @brief Add a point to the array made by allocate_points.
     * @param first Position of the point, after every point added so far.
     * @param second Value at that position.
     * @return Index of the new point.
     */
    s32 add_point(float first, float second);

    s32 count;
    FieldVec4B* points;

    /** @brief Start with no points. */
    FieldComponentCurve()
    {
        points = 0;
        count = 0;
    }

    /** @brief Release the point array. */
    virtual ~FieldComponentCurve()
    {
        if (points)
        {
            delete[] points;
            points = 0;
        }
    }
};

#endif
