#ifndef SO3_OVERLAYS_1067_00_CURVE_H
#define SO3_OVERLAYS_1067_00_CURVE_H

#include "types.h"

class FieldComponentCurve;
struct FieldVec4B;

/** Twelve-byte owner of a counted vector array, with table D_1514F8. */
class FieldComponentCurve
{
public:
    /**
     * @brief Compute coefficients for the owner's component curve.
     */
    void field_component_curve_build();

    /**
     * @brief Evaluate the curve at a floating-point position.
     * @param position Input position.
     * @return Interpolated value, or zero when the curve has fewer than two points.
     */
    float field_component_curve_evaluate(float position);

    /**
     * @brief Append a pair of components to the owner's vector array.
     * @param first First component.
     * @param second Second component.
     * @return Index of the appended pair.
     */
    s32 field_component_curve_append(float first, float second);

    s32 count;
    FieldVec4B* points;

    /** @brief Initialize an empty vector array. */
    FieldComponentCurve()
    {
        points = 0;
        count = 0;
    }

    /** @brief Release the owned vector array. */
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
