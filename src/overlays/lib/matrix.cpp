#include "angle.h"
#include "ee.h"
#include "gs.h"
#include "include_asm.h"
#include "overlays/lib/scratchpad_texture_cache.h"
#include "overlays/lib/segment_vu0.h"
#include "overlays/lib/box_cull_vu0.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/quaternion_inlines.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/trig_vu0.h"
#include "overlays/lib/vector_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/lib/light_vu0.h"
#include "overlays/lib/render_channel.h"
#include "overlays/lib/scene.h"
#include "main/resident_data.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "clamp.h"
#include "overlays/lib/vector_inlines.h"
#include "main/system.h"
#include "main/utility.h"
#include "overlays/lib/item_allocation.h"

/** Packed sine-series coefficients, reduction constants, and shared sign scratch. */
struct LibTrigTable
{
    float pi;
    float inverse_pi;
    float coefficient_3;
    float coefficient_5;
    float coefficient_7;
    float coefficient_9;
    float sign;
    union
    {
        float angle;
        float sine_sign;
        float result;
    } phase;
    float half_pi;
    float inverse_half_pi;
    float cosine_offset;
    float scalar_cosine_offset;
    float coefficient_11;
    float coefficient_13;
    float unk38;
    float unk3c;
} __attribute__((aligned(16)));

/** Packed quotient lanes written by VU0 range reduction. */
struct LibTrigQuotients
{
    s32 unk00;
    s32 unk04;
    s32 cosine_half_turns;
    s32 sine_half_turns;
} __attribute__((aligned(16)));

extern "C" LibTrigTable D_0050CC80;
extern "C" LibTrigQuotients D_0050CD10;
extern "C" LibTrigQuotients D_0050CD00;

/** Packed scalar quotient lane written by VU0 range reduction. */
struct LibScalarTrigQuotient
{
    u32 unk00[3];
    s32 half_turns;
} __attribute__((aligned(16)));
extern "C" LibScalarTrigQuotient D_0050CCF0;
extern "C" LibScalarTrigQuotient D_0050CCD0;
extern "C" LibScalarTrigQuotient D_0050CCE0;
extern "C" LibScalarTrigQuotient D_0050CCC0;

/** @brief Destroy the list receiver and its sentinel. */
inline LibListReceiver::~LibListReceiver()
{
}

// TODO: The container's destructor inlines LibCallbackTransform's, which text_0044ABE0 keeps out of line, so the base
// destructor is only inline in this unit.
inline LibCallbackTransform::~LibCallbackTransform()
{
}

/** @brief Delete the attached list object, then destroy the drawing widget. */
inline LibTextWidget::~LibTextWidget()
{
    if (unkfc != 0)
    {
        delete unkfc;
        unkfc = 0;
    }
}

// TODO: The light's destructor inlines its base's, which text_0046AE20 keeps out of line, so the base destructor is
// only inline in this unit.
/** @brief Destroy the look-at transform. */
inline LibLookAtTransform::~LibLookAtTransform()
{
}

#define LIB_FLOAT_BITS_ONE 0x3F800000
#define LIB_FLOAT_BITS_MINUS_ONE 0xBF800000

/**
 * @brief Compute three sines on VU0 and store them.
 * @param output Receives the sines of x, y and z.
 * @param x First angle in radians.
 * @param y Second angle in radians.
 * @param z Third angle in radians.
 */
void func_004CA090(FieldVec4A* output, float x, float y, float z)
{
    // TODO: Same shape as func_004CD2C0 (signs as float bit patterns, `!!` odd tests).
    union
    {
        float angles[4];
        u32 signs[4];
    } values __attribute__((aligned(16)));
    s32 count_words[4] __attribute__((aligned(16)));

    values.angles[0] = x;
    values.angles[1] = y;
    values.angles[2] = z;
    vu0_sines_load(&values);
    u32 negative = LIB_FLOAT_BITS_MINUS_ONE;
    vu0_sines_reduce();
    s32* counts = count_words;
    vu0_sines_store_counts(counts);
    u32 positive = LIB_FLOAT_BITS_ONE;
    vu0_sines_evaluate();

    bool odd_x = !!(counts[0] & 1);
    bool odd_y = !!(counts[1] & 1);
    bool odd_z = !!(counts[2] & 1);

    values.signs[0] = odd_x ? negative : positive;
    values.signs[1] = odd_y ? negative : positive;
    values.signs[2] = odd_z ? negative : positive;
    vu0_sines_apply_signs(&values);
    vu0_sines_store(output);
}

/**
 * @brief Find the squared distance from a point to a segment and the fraction along it of the closest point.
 * @param segment Aligned segment: start, then axis.
 * @param point Aligned point.
 * @param fraction Receives the fraction along the axis, clamped to [0, 1].
 * @return The squared distance.
 */
extern "C" float func_004CA180(const LibVector4* segment, const LibVector4* point, float* fraction)
{
    LibVector4 projection;
    LibVector4 length;

    vu0_segment_project_start(point, segment, segment + 1);
    vu0_segment_store_dot(&projection);

    if (projection.x <= 0.0f)
    {
        projection.x = 0.0f;
        vu0_segment_square_start_offset();
    }
    else
    {
        vu0_segment_start_fraction(&length);

        if (!(projection.x < length.x))
        {
            projection.x = 1.0f;
            vu0_segment_end_offset();
        }
        else
        {
            vu0_segment_inner_offset(&projection);
        }

        vu0_segment_square_offset();
    }

    *fraction = projection.x;
    vu0_segment_store_distance(&projection);
    return projection.x;
}

/**
 * @brief Find the squared distance between two segments and the fractions along them of the closest points.
 * @param first Aligned first segment: start, then axis.
 * @param second Aligned second segment: start, then axis.
 * @param first_fraction Receives the fraction along the first segment.
 * @param second_fraction Receives the fraction along the second segment.
 * @return The squared distance.
 */
extern "C" float func_004CA270(const LibVector4* first, const LibVector4* second, float* first_fraction,
                               float* second_fraction)
{
    LibVector4 offset;

    float a00;
    float a01;
    float a11;
    float b0;
    float det;
    float b1;
    float s;
    float t;
    float c;
    float distance;
    float temp;

    const LibVector4* first_axis = first + 1;
    const LibVector4* second_axis = second + 1;
    vu0_segment_pair_dots(first, second, first_axis, second_axis);
    vu0_segment_pair_store_offset(&offset);
    a00 = vu0_read_vf12_x();
    a01 = vu0_read_vf14_x();
    a11 = vu0_read_vf16_x();
    vu0_segment_pair_offset_second();
    b0 = vu0_read_vf18_x();
    c = vu0_read_vf20_x();
    det = vu0_read_vf21_x();

    if (!(det < 0.00001f))
    {
        vu0_segment_pair_solve();
        b1 = vu0_read_vf23_x();
        t = vu0_read_vf25_x();
        s = vu0_read_vf24_x();

        if (!(s < 0.0f))
        {
            if (s <= det)
            {
                if (!(t < 0.0f))
                {
                    if (t <= det)
                    {
                        float inverse = 1.0f / det;
                        s *= inverse;
                        t *= inverse;
                        distance = s * (a00 * s + a01 * t + 2.0f * b0) + t * (a01 * s + a11 * t + 2.0f * b1) + c;
                    }
                    else
                    {
                        t = 1.0f;
                        temp = a01 + b0;

                        if (!(temp < 0.0f))
                        {
                            s = 0.0f;
                            distance = a11 + 2.0f * b1 + c;
                        }
                        else if (!(-temp < a00))
                        {
                            s = 1.0f;
                            distance = a00 + a11 + c + 2.0f * (b1 + temp);
                        }
                        else
                        {
                            s = -temp / a00;
                            distance = temp * s + a11 + 2.0f * b1 + c;
                        }
                    }
                }
                else
                {
                    t = 0.0f;

                    if (!(b0 < 0.0f))
                    {
                        s = 0.0f;
                        distance = c;
                    }
                    else if (!(-b0 < a00))
                    {
                        s = 1.0f;
                        distance = a00 + 2.0f * b0 + c;
                    }
                    else
                    {
                        s = -b0 / a00;
                        distance = b0 * s + c;
                    }
                }
            }
            else
            {
                if (!(t < 0.0f))
                {
                    if (t <= det)
                    {
                        s = 1.0f;
                        temp = a01 + b1;

                        if (!(temp < 0.0f))
                        {
                            t = 0.0f;
                            distance = a00 + 2.0f * b0 + c;
                        }
                        else if (!(-temp < a11))
                        {
                            t = 1.0f;
                            distance = a00 + a11 + c + 2.0f * (b0 + temp);
                        }
                        else
                        {
                            t = -temp / a11;
                            distance = temp * t + a00 + 2.0f * b0 + c;
                        }
                    }
                    else
                    {
                        temp = a01 + b0;

                        if (-temp <= a00)
                        {
                            t = 1.0f;

                            if (!(temp < 0.0f))
                            {
                                s = 0.0f;
                                distance = a11 + 2.0f * b1 + c;
                            }
                            else
                            {
                                s = -temp / a00;
                                distance = temp * s + a11 + 2.0f * b1 + c;
                            }
                        }
                        else
                        {
                            s = 1.0f;
                            temp = a01 + b1;

                            if (!(temp < 0.0f))
                            {
                                t = 0.0f;
                                distance = a00 + 2.0f * b0 + c;
                            }
                            else if (!(-temp < a11))
                            {
                                t = 1.0f;
                                distance = a00 + a11 + c + 2.0f * (b0 + temp);
                            }
                            else
                            {
                                t = -temp / a11;
                                distance = temp * t + a00 + 2.0f * b0 + c;
                            }
                        }
                    }
                }
                else
                {
                    if (-b0 < a00)
                    {
                        t = 0.0f;

                        if (!(b0 < 0.0f))
                        {
                            s = 0.0f;
                            distance = c;
                        }
                        else
                        {
                            s = -b0 / a00;
                            distance = b0 * s + c;
                        }
                    }
                    else
                    {
                        s = 1.0f;
                        temp = a01 + b1;

                        if (!(temp < 0.0f))
                        {
                            t = 0.0f;
                            distance = a00 + 2.0f * b0 + c;
                        }
                        else if (!(-temp < a11))
                        {
                            t = 1.0f;
                            distance = a00 + a11 + c + 2.0f * (b0 + temp);
                        }
                        else
                        {
                            t = -temp / a11;
                            distance = temp * t + a00 + 2.0f * b0 + c;
                        }
                    }
                }
            }
        }
        else
        {
            if (!(t < 0.0f))
            {
                if (t <= det)
                {
                    s = 0.0f;

                    if (!(b1 < 0.0f))
                    {
                        t = 0.0f;
                        distance = c;
                    }
                    else if (!(-b1 < a11))
                    {
                        t = 1.0f;
                        distance = a11 + 2.0f * b1 + c;
                    }
                    else
                    {
                        t = -b1 / a11;
                        distance = b1 * t + c;
                    }
                }
                else
                {
                    temp = a01 + b0;

                    if (temp < 0.0f)
                    {
                        t = 1.0f;

                        if (!(-temp < a00))
                        {
                            s = 1.0f;
                            distance = a00 + a11 + c + 2.0f * (b1 + temp);
                        }
                        else
                        {
                            s = -temp / a00;
                            distance = temp * s + a11 + 2.0f * b1 + c;
                        }
                    }
                    else
                    {
                        s = 0.0f;

                        if (!(b1 < 0.0f))
                        {
                            t = 0.0f;
                            distance = c;
                        }
                        else if (!(-b1 < a11))
                        {
                            t = 1.0f;
                            distance = a11 + 2.0f * b1 + c;
                        }
                        else
                        {
                            t = -b1 / a11;
                            distance = b1 * t + c;
                        }
                    }
                }
            }
            else
            {
                if (b0 < 0.0f)
                {
                    t = 0.0f;

                    if (!(-b0 < a00))
                    {
                        s = 1.0f;
                        distance = a00 + 2.0f * b0 + c;
                    }
                    else
                    {
                        s = -b0 / a00;
                        distance = b0 * s + c;
                    }
                }
                else
                {
                    s = 0.0f;

                    if (!(b1 < 0.0f))
                    {
                        t = 0.0f;
                        distance = c;
                    }
                    else if (!(-b1 < a11))
                    {
                        t = 1.0f;
                        distance = a11 + 2.0f * b1 + c;
                    }
                    else
                    {
                        t = -b1 / a11;
                        distance = b1 * t + c;
                    }
                }
            }
        }
    }
    else
    {
        if (!(a01 <= 0.0f))
        {
            if (!(b0 < 0.0f))
            {
                s = 0.0f;
                t = 0.0f;
                distance = c;
            }
            else if (-b0 <= a00)
            {
                s = -b0 / a00;
                t = 0.0f;
                distance = b0 * s + c;
            }
            else
            {
                b1 = -(offset.x * second_axis->x + offset.y * second_axis->y + offset.z * second_axis->z);
                s = 1.0f;
                temp = a00 + b0;

                if (!(-temp < a01))
                {
                    t = 1.0f;
                    distance = a00 + a11 + c + 2.0f * (a01 + b0 + b1);
                }
                else
                {
                    t = -temp / a01;
                    distance = a00 + 2.0f * b0 + c + t * (a11 * t + 2.0f * (a01 + b1));
                }
            }
        }
        else
        {
            if (!(-b0 < a00))
            {
                s = 1.0f;
                t = 0.0f;
                distance = a00 + 2.0f * b0 + c;
            }
            else if (b0 <= 0.0f)
            {
                s = -b0 / a00;
                t = 0.0f;
                distance = b0 * s + c;
            }
            else
            {
                b1 = -(offset.x * second_axis->x + offset.y * second_axis->y + offset.z * second_axis->z);
                s = 0.0f;

                if (!(b0 < -a01))
                {
                    t = 1.0f;
                    distance = a11 + 2.0f * b1 + c;
                }
                else
                {
                    t = -b0 / a01;
                    distance = c + t * (2.0f * b1 + a11 * t);
                }
            }
        }
    }

    *first_fraction = s;
    *second_fraction = t;
    return ee_abs(distance);
}

/**
 * @brief Test an oriented box against a projection volume with separating axes: the volume's depth range and side
 *        planes, the box's own axes, and the cross products of both sets of axes.
 * @param volume Projection volume.
 * @param box Oriented box.
 * @return Zero when an axis separates them, else one.
 */
extern "C" s32 func_004CAB20(const LibProjectionVolume* volume, const LibCullBox* box)
{
    LibVector4 rows[4];
    float low;
    float high;
    float limit;

    vu0_box_cull_step0(box, volume);
    vu0_box_cull_step1(box->axes, &box->half_extents);
    vu0_box_cull_step2(&volume->z_axis);
    vu0_box_cull_step3(rows, &volume->x_axis, &volume->near_half_width);
    limit = volume->near_distance;

    if (rows[0].z + rows[1].x < limit || !((high = rows[0].z - rows[1].x) <= volume->far_distance))
    {
        return 0;
    }

    vu0_box_cull_step4();
    limit = volume->unk54;
    vu0_box_cull_step5(rows);

    if (rows[1].x + rows[0].x < limit || !(rows[1].x <= rows[0].x))
    {
        return 0;
    }

    vu0_box_cull_step6();
    vu0_box_cull_step7(rows);

    if (rows[0].x + rows[1].x < limit || !(rows[1].x <= rows[0].x))
    {
        return 0;
    }

    vu0_box_cull_step8(&volume->y_axis);
    limit = volume->unk58;
    vu0_box_cull_step9(rows);

    if (rows[1].y + rows[0].x < limit || !(rows[1].y <= rows[0].x))
    {
        return 0;
    }

    vu0_box_cull_step10();
    vu0_box_cull_step11(rows);

    if (rows[1].x + rows[0].x < limit || !(rows[1].x <= rows[0].x))
    {
        return 0;
    }

    vu0_box_cull_step12();
    vu0_box_cull_step13(rows);
    low = rows[1].x;
    high = rows[2].x;

    if (low < 0.0f)
    {
        low *= volume->far_near_ratio;
    }

    if (!(high <= 0.0f))
    {
        high *= volume->far_near_ratio;
    }

    if (rows[0].x + rows[3].x < low || !(rows[0].x - rows[3].x <= high))
    {
        return 0;
    }

    low = rows[1].y;
    high = rows[2].y;

    if (low < 0.0f)
    {
        low *= volume->far_near_ratio;
    }

    if (!(high <= 0.0f))
    {
        high *= volume->far_near_ratio;
    }

    if (rows[0].y + rows[3].y < low || !(rows[0].y - rows[3].y <= high))
    {
        return 0;
    }

    low = rows[1].z;
    high = rows[2].z;

    if (low < 0.0f)
    {
        low *= volume->far_near_ratio;
    }

    if (!(high <= 0.0f))
    {
        high *= volume->far_near_ratio;
    }

    if (rows[0].z + rows[3].z < low || !(rows[0].z - rows[3].z <= high))
    {
        return 0;
    }

    vu0_box_cull_step14();
    vu0_box_cull_step15(rows);
    low = rows[1].x;
    high = rows[2].x;
    vu0_box_cull_step16(rows);

    if (low < 0.0f)
    {
        low *= volume->far_near_ratio;
    }

    if (!(high <= 0.0f))
    {
        high *= volume->far_near_ratio;
    }

    if (rows[0].x + rows[3].x < low || !(rows[0].x - rows[3].x <= high))
    {
        return 0;
    }

    low = rows[1].y;
    high = rows[2].y;

    if (low < 0.0f)
    {
        low *= volume->far_near_ratio;
    }

    if (!(high <= 0.0f))
    {
        high *= volume->far_near_ratio;
    }

    if (rows[0].y + rows[3].y < low || !(rows[0].y - rows[3].y <= high))
    {
        return 0;
    }

    low = rows[1].z;
    high = rows[2].z;

    if (low < 0.0f)
    {
        low *= volume->far_near_ratio;
    }

    if (!(high <= 0.0f))
    {
        high *= volume->far_near_ratio;
    }

    if (rows[0].z + rows[3].z < low || !(rows[0].z - rows[3].z <= high))
    {
        return 0;
    }

    vu0_box_cull_step17();
    vu0_box_cull_step18(rows);
    low = rows[0].x;
    high = rows[1].x;
    vu0_box_cull_step19(rows);

    if (low < 0.0f)
    {
        low *= volume->far_near_ratio;
    }

    if (!(high <= 0.0f))
    {
        high *= volume->far_near_ratio;
    }

    if (rows[2].x + rows[3].x < low || !(rows[2].x - rows[3].x <= high))
    {
        return 0;
    }

    low = rows[0].y;
    high = rows[1].y;

    if (low < 0.0f)
    {
        low *= volume->far_near_ratio;
    }

    if (!(high <= 0.0f))
    {
        high *= volume->far_near_ratio;
    }

    if (rows[2].y + rows[3].y < low || !(rows[2].y - rows[3].y <= high))
    {
        return 0;
    }

    low = rows[0].z;
    high = rows[1].z;

    if (low < 0.0f)
    {
        low *= volume->far_near_ratio;
    }

    if (!(high <= 0.0f))
    {
        high *= volume->far_near_ratio;
    }

    if (rows[2].z + rows[3].z < low || !(rows[2].z - rows[3].z <= high))
    {
        return 0;
    }

    vu0_box_cull_step20();
    vu0_box_cull_step21(rows);
    low = rows[0].x;
    high = rows[1].x;
    vu0_box_cull_step22(rows);

    if (low < 0.0f)
    {
        low *= volume->far_near_ratio;
    }

    if (!(high <= 0.0f))
    {
        high *= volume->far_near_ratio;
    }

    if (rows[2].x + rows[3].x < low || !(rows[2].x - rows[3].x <= high))
    {
        return 0;
    }

    low = rows[0].y;
    high = rows[1].y;

    if (low < 0.0f)
    {
        low *= volume->far_near_ratio;
    }

    if (!(high <= 0.0f))
    {
        high *= volume->far_near_ratio;
    }

    if (rows[2].y + rows[3].y < low || !(rows[2].y - rows[3].y <= high))
    {
        return 0;
    }

    low = rows[0].z;
    high = rows[1].z;

    if (low < 0.0f)
    {
        low *= volume->far_near_ratio;
    }

    if (!(high <= 0.0f))
    {
        high *= volume->far_near_ratio;
    }

    if (rows[2].z + rows[3].z < low || !(rows[2].z - rows[3].z <= high))
    {
        return 0;
    }

    vu0_box_cull_step23();
    vu0_box_cull_step24(rows);
    low = rows[0].x;
    high = rows[1].x;
    vu0_box_cull_step25(rows);

    if (low < 0.0f)
    {
        low *= volume->far_near_ratio;
    }

    if (!(high <= 0.0f))
    {
        high *= volume->far_near_ratio;
    }

    if (rows[2].x + rows[3].x < low || !(rows[2].x - rows[3].x <= high))
    {
        return 0;
    }

    low = rows[0].y;
    high = rows[1].y;

    if (low < 0.0f)
    {
        low *= volume->far_near_ratio;
    }

    if (!(high <= 0.0f))
    {
        high *= volume->far_near_ratio;
    }

    if (rows[2].y + rows[3].y < low || !(rows[2].y - rows[3].y <= high))
    {
        return 0;
    }

    low = rows[0].z;
    high = rows[1].z;

    if (low < 0.0f)
    {
        low *= volume->far_near_ratio;
    }

    if (!(high <= 0.0f))
    {
        high *= volume->far_near_ratio;
    }

    if (rows[2].z + rows[3].z < low || !(rows[2].z - rows[3].z <= high))
    {
        return 0;
    }

    vu0_box_cull_step26();
    vu0_box_cull_step27(rows);
    low = rows[0].x;
    high = rows[1].x;
    vu0_box_cull_step28(rows);

    if (low < 0.0f)
    {
        low *= volume->far_near_ratio;
    }

    if (!(high <= 0.0f))
    {
        high *= volume->far_near_ratio;
    }

    if (rows[2].x + rows[3].x < low || !(rows[2].x - rows[3].x <= high))
    {
        return 0;
    }

    low = rows[0].y;
    high = rows[1].y;

    if (low < 0.0f)
    {
        low *= volume->far_near_ratio;
    }

    if (!(high <= 0.0f))
    {
        high *= volume->far_near_ratio;
    }

    if (rows[2].y + rows[3].y < low || !(rows[2].y - rows[3].y <= high))
    {
        return 0;
    }

    low = rows[0].z;
    high = rows[1].z;

    if (low < 0.0f)
    {
        low *= volume->far_near_ratio;
    }

    if (!(high <= 0.0f))
    {
        high *= volume->far_near_ratio;
    }

    if (rows[2].z + rows[3].z < low || !(rows[2].z - rows[3].z <= high))
    {
        return 0;
    }

    vu0_box_cull_step29();
    vu0_box_cull_step30(rows);
    low = rows[0].x;
    high = rows[1].x;
    vu0_box_cull_step31(rows);

    if (low < 0.0f)
    {
        low *= volume->far_near_ratio;
    }

    if (!(high <= 0.0f))
    {
        high *= volume->far_near_ratio;
    }

    if (rows[2].x + rows[3].x < low || !(rows[2].x - rows[3].x <= high))
    {
        return 0;
    }

    low = rows[0].y;
    high = rows[1].y;

    if (low < 0.0f)
    {
        low *= volume->far_near_ratio;
    }

    if (!(high <= 0.0f))
    {
        high *= volume->far_near_ratio;
    }

    if (rows[2].y + rows[3].y < low || !(rows[2].y - rows[3].y <= high))
    {
        return 0;
    }

    low = rows[0].z;
    high = rows[1].z;

    if (low < 0.0f)
    {
        low *= volume->far_near_ratio;
    }

    if (!(high <= 0.0f))
    {
        high *= volume->far_near_ratio;
    }

    if (rows[2].z + rows[3].z < low || !(rows[2].z - rows[3].z <= high))
    {
        return 0;
    }

    return 1;
}

/** @brief Recompute the derived perspective-volume coefficients. */
void LibProjectionVolume::update_coefficients()
{
    far_near_ratio = far_distance / near_distance;
    unk54 = (-2.0f * near_half_width) * far_distance;
    unk58 = (-2.0f * near_half_height) * far_distance;
}

/**
 * @brief Point at one row of a matrix.
 * @param matrix Matrix.
 * @param row Row index.
 * @return The row's four components.
 */
static inline const float* lib_matrix_row(const LibMatrix44Value* matrix, s32 row)
{
    return matrix->m[row];
}

/**
 * @brief Convert a rotation matrix to a quaternion.
 * @param output Receives the quaternion.
 * @param input Rotation matrix.
 */
void lib_matrix_to_quaternion(FieldVec4B* output, const LibMatrix44Value* input)
{
    float* q = &output->x;
    float trace = input->m[0][0] + input->m[1][1] + input->m[2][2] + input->m[3][3];

    if (trace >= 1.0f)
    {
        float s = 2.0f * ee_sqrt(trace);
        q[3] = 0.25f * s;
        s = 1.0f / s;
        q[0] = s * (lib_matrix_row(input, 1)[2] - lib_matrix_row(input, 2)[1]);
        q[1] = s * (lib_matrix_row(input, 2)[0] - lib_matrix_row(input, 0)[2]);
        q[2] = s * (lib_matrix_row(input, 0)[1] - lib_matrix_row(input, 1)[0]);
    }
    else
    {
        s32 i = input->m[0][0] > input->m[1][1] ? 0 : 1;

        if (input->m[2][2] > lib_matrix_row(input, i)[i])
        {
            i = 2;
        }

        s32 j = i + 1;
        s32 k = j + 1;

        if (j > 2)
        {
            j -= 3;
        }

        if (k > 2)
        {
            k -= 3;
        }

        float sum = 1.0f + (lib_matrix_row(input, i)[i] - lib_matrix_row(input, j)[j] - lib_matrix_row(input, k)[k]);
        float s = 2.0f * ee_sqrt(sum);
        q[i] = 0.25f * s;
        s = 1.0f / s;
        q[j] = s * (lib_matrix_row(input, i)[j] + lib_matrix_row(input, j)[i]);
        q[k] = s * (lib_matrix_row(input, i)[k] + lib_matrix_row(input, k)[i]);
        q[3] = s * (lib_matrix_row(input, j)[k] - lib_matrix_row(input, k)[j]);
    }
}

/**
 * @brief Scale three components to unit length.
 * @param value Three components, changed in place.
 */
static inline void normalize_vector3(float* value)
{
    float scale = ee_rsqrt(1.0f, value[0] * value[0] + value[1] * value[1] + value[2] * value[2]);
    value[0] *= scale;
    value[1] *= scale;
    value[2] *= scale;
}

/**
 * @brief Set a matrix to the identity, written out in place.
 * @param matrix Matrix to set.
 */
static inline void set_identity_matrix(LibMatrix44Value* matrix)
{
    ((unsigned __int128*)matrix)[0] = 0;
    ((unsigned __int128*)matrix)[1] = 0;
    ((unsigned __int128*)matrix)[2] = 0;
    ((unsigned __int128*)matrix)[3] = 0;
    matrix->m[0][0] = 1.0f;
    matrix->m[1][1] = 1.0f;
    matrix->m[2][2] = 1.0f;
    matrix->m[3][3] = 1.0f;
}

/**
 * @brief Return a matrix row as a vector.
 * @param matrix Matrix to read.
 * @param row Row index.
 * @return The row.
 */
static inline LibVector4* matrix_row_vector(LibMatrix44Value* matrix, s32 row)
{
    return reinterpret_cast<LibVector4*>(matrix->m[row]);
}

/**
 * @brief Cross product of the x, y and z components with w set to one.
 * @param output Receives first cross second.
 * @param first First vector.
 * @param second Second vector.
 */
static inline void cross_vector3_w1(LibVector4* output, const FieldVec4B* first, const LibVector4* second)
{
    output->x = first->y * second->z - first->z * second->y;
    output->y = first->z * second->x - first->x * second->z;
    output->z = first->x * second->y - first->y * second->x;
    output->w = 1.0f;
}

/**
 * @brief Build a camera-style matrix: the z axis along the direction, the x axis from the direction and a down
 *        vector (or one along z when the direction is nearly vertical), the position as translation; then invert it
 *        and roll it about z.
 * @param output Receives the matrix.
 * @param position Translation.
 * @param direction Direction the z axis points along.
 * @param roll Roll angle.
 */
void lib_matrix_look_at(LibMatrix44Value* output, const FieldVec4B* position, const FieldVec4B* direction, float roll)
{
    LibMatrix44Value basis;
    LibVector4 up;
    LibVector4 pair;
    LibMatrix44Value rotation;

    set_identity_matrix(&basis);
    up.y = -1.0f;
    up.w = 1.0f;
    up.x = 0.0f;
    up.z = 0.0f;
    LibVector4* z_axis = reinterpret_cast<LibVector4*>(basis.m[2]);
    *(unsigned __int128*)z_axis = *(const unsigned __int128*)direction;
    normalize_vector3(&z_axis->x);

    // TODO: Read through a row view; plain basis.m[2][1] folds into the reload below and the abs gets its own register.
    if (!(ee_abs(reinterpret_cast<const LibVector4*>(&basis.m[2][0])->y) <= 0.999f))
    {
        up.y = 0.0f;
        up.z = basis.m[2][1];
    }

    cross_vector3_w1(matrix_row_vector(&basis, 0), direction, &up);
    normalize_vector3(&matrix_row_vector(&basis, 0)->x);
    cross_vector3_w1(matrix_row_vector(&basis, 1), reinterpret_cast<const FieldVec4B*>(matrix_row_vector(&basis, 2)),
                     matrix_row_vector(&basis, 0));
    basis.m[0][3] = position->x;
    basis.m[1][3] = position->y;
    basis.m[2][3] = position->z;
    lib_compute_sine_cosine_pair(roll, &pair);
    set_identity_matrix(&rotation);
    rotation.m[0][0] = pair.z;
    rotation.m[1][1] = pair.z;
    rotation.m[0][1] = pair.w;
    rotation.m[1][0] = -pair.w;
    basis = func_004CF0B0(basis);
    vu0_multiply_matrix(output, &basis, &rotation);
}

extern "C" LibTrigQuotients D_0050CD20;

/**
 * @brief Evaluate the degree-nine VU0 tangent: sine over cosine of one angle.
 * @param angle Angle in radians.
 * @return Approximated tangent.
 */
extern "C" float func_004CC070(float angle)
{
    D_0050CC80.phase.angle = angle;
    vu0_sincos_load_degree9(&D_0050CC80);
    vu0_sincos_reduce(&D_0050CD20);
    bool cosine_negative = bool(D_0050CD20.cosine_half_turns & 1);
    bool sine_negative = bool(D_0050CD20.sine_half_turns & 1);
    vu0_sincos_square();
    float cosine_sign;

    if (cosine_negative)
    {
        cosine_sign = -1.0f;
    }
    else
    {
        cosine_sign = 1.0f;
    }

    D_0050CC80.sign = cosine_sign;
    float sine_sign;

    if (sine_negative)
    {
        sine_sign = -1.0f;
    }
    else
    {
        sine_sign = 1.0f;
    }

    D_0050CC80.phase.sine_sign = sine_sign;
    vu0_sincos_begin_evaluate_degree9(&D_0050CC80);
    vu0_sincos_finish_to_table(&D_0050CC80);
    return D_0050CC80.phase.result / D_0050CC80.sign;
}

/**
 * @brief Compute the VU0 sine and cosine approximations for an angle.
 * @param angle Angle in radians.
 * @param output Aligned vector receiving cosine in z and sine in w; x and y retain shared polynomial coefficients.
 */
extern "C" void lib_compute_sine_cosine_pair(float angle, LibVector4* output)
{
    D_0050CC80.phase.angle = angle;
    vu0_sincos_load(&D_0050CC80);
    vu0_sincos_reduce(&D_0050CD10);
    bool cosine_negative = bool(D_0050CD10.cosine_half_turns & 1);
    bool sine_negative = bool(D_0050CD10.sine_half_turns & 1);
    vu0_sincos_square();
    float cosine_sign;

    if (cosine_negative)
    {
        cosine_sign = -1.0f;
    }
    else
    {
        cosine_sign = 1.0f;
    }

    D_0050CC80.sign = cosine_sign;
    float sine_sign;

    if (sine_negative)
    {
        sine_sign = -1.0f;
    }
    else
    {
        sine_sign = 1.0f;
    }

    D_0050CC80.phase.sine_sign = sine_sign;
    vu0_sincos_evaluate(&D_0050CC80);
    vu0_sincos_store(output);
}

/**
 * @brief Compute degree-nine VU0 sine and cosine approximations.
 * @param output Aligned vector receiving cosine in z and sine in w; x and y retain shared polynomial coefficients.
 * @param angle Angle in radians.
 */
extern "C" void lib_compute_sine_cosine_pair_degree9(LibVector4* output, float angle)
{
    D_0050CC80.phase.angle = angle;
    vu0_sincos_load_degree9(&D_0050CC80);
    vu0_sincos_reduce(&D_0050CD00);
    bool cosine_negative = bool(D_0050CD00.cosine_half_turns & 1);
    bool sine_negative = bool(D_0050CD00.sine_half_turns & 1);
    vu0_sincos_square();
    float cosine_sign;

    if (cosine_negative)
    {
        cosine_sign = -1.0f;
    }
    else
    {
        cosine_sign = 1.0f;
    }

    D_0050CC80.sign = cosine_sign;
    float sine_sign;

    if (sine_negative)
    {
        sine_sign = -1.0f;
    }
    else
    {
        sine_sign = 1.0f;
    }

    D_0050CC80.phase.sine_sign = sine_sign;
    vu0_sincos_evaluate_degree9(&D_0050CC80);
    vu0_sincos_store(output);
}

/**
 * @brief Evaluate the degree-thirteen VU0 cosine approximation.
 * @param angle Angle in radians.
 * @return Approximated cosine.
 */
extern "C" float lib_cosine(float angle)
{
    D_0050CC80.phase.angle = angle;
    vu0_cosine_load(&D_0050CC80);
    vu0_cosine_reduce(&D_0050CCF0);
    bool negative = bool(D_0050CCF0.half_turns & 1);
    vu0_trig_square_scalar();
    float sign;

    if (negative)
    {
        sign = -1.0f;
    }
    else
    {
        sign = 1.0f;
    }

    D_0050CC80.sign = sign;
    vu0_cosine_begin_evaluate(&D_0050CC80);
    vu0_trig_finish_evaluate(&D_0050CC80);
    return D_0050CC80.phase.result;
}

/**
 * @brief Evaluate the degree-nine VU0 cosine approximation.
 * @param angle Angle in radians.
 * @return Approximated cosine.
 */
extern "C" float lib_cosine_degree9(float angle)
{
    D_0050CC80.phase.angle = angle;
    vu0_sincos_load_degree9(&D_0050CC80);
    vu0_cosine_reduce(&D_0050CCE0);
    bool negative = bool(D_0050CCE0.half_turns & 1);
    vu0_trig_square_scalar();
    float sign;

    if (negative)
    {
        sign = -1.0f;
    }
    else
    {
        sign = 1.0f;
    }

    D_0050CC80.sign = sign;
    vu0_trig_begin_evaluate_degree9(&D_0050CC80);
    vu0_trig_finish_evaluate_degree9(&D_0050CC80);
    return D_0050CC80.phase.result;
}

/**
 * @brief Evaluate the degree-thirteen VU0 sine approximation.
 * @param angle Angle in radians.
 * @return Approximated sine.
 */
extern "C" float lib_sine(float angle)
{
    D_0050CC80.phase.angle = angle;
    vu0_sine_load(&D_0050CC80);
    vu0_sine_reduce(&D_0050CCD0);
    bool negative = bool(D_0050CCD0.half_turns & 1);
    vu0_trig_square_scalar();
    float sign;

    if (negative)
    {
        sign = -1.0f;
    }
    else
    {
        sign = 1.0f;
    }

    D_0050CC80.sign = sign;
    vu0_sine_begin_evaluate(&D_0050CC80);
    vu0_trig_finish_evaluate(&D_0050CC80);
    return D_0050CC80.phase.result;
}

/**
 * @brief Evaluate the degree-nine VU0 sine approximation.
 * @param angle Angle in radians.
 * @return Approximated sine.
 */
extern "C" float lib_sine_degree9(float angle)
{
    D_0050CC80.phase.angle = angle;
    vu0_sine_load_degree9(&D_0050CC80);
    vu0_sine_reduce(&D_0050CCC0);
    bool negative = bool(D_0050CCC0.half_turns & 1);
    vu0_trig_square_scalar();
    float sign;

    if (negative)
    {
        sign = -1.0f;
    }
    else
    {
        sign = 1.0f;
    }

    D_0050CC80.sign = sign;
    vu0_trig_begin_evaluate_degree9(&D_0050CC80);
    vu0_trig_finish_evaluate_degree9(&D_0050CC80);
    return D_0050CC80.phase.result;
}

/**
 * @brief Compute dot(point - origin, direction) over the xyz components.
 * @param point Aligned point vector.
 * @param direction Aligned vector supplying the dot-product coefficients.
 * @param origin Aligned vector subtracted from point.
 * @return The xyz dot product.
 */
extern "C" float lib_dot_point_offset(const LibVector4* point, const LibVector4* direction, const LibVector4* origin)
{
    LibVector4 result;
    vu0_dot_offset_xyz(&result, point, direction, origin);
    return result.x;
}

/**
 * @brief Build the plane through three points: the normal is the cross product of the normalized directions from the
 *        origin to the other two points, and the fourth component is minus the normal dotted with the origin.
 * @param plane Receives the normal and the distance term.
 * @param origin Point on the plane the two directions start from.
 * @param first Second point.
 * @param second Third point.
 */
extern "C" void func_004CC7A0(float* plane, const float* origin, const float* first, const float* second)
{
    float u[3];
    float v[3];

    u[0] = first[0] - origin[0];
    u[1] = first[1] - origin[1];
    u[2] = first[2] - origin[2];
    normalize_vector3(u);
    v[0] = second[0] - origin[0];
    v[1] = second[1] - origin[1];
    v[2] = second[2] - origin[2];
    normalize_vector3(v);
    plane[0] = u[1] * v[2] - u[2] * v[1];
    plane[1] = -(u[0] * v[2] - u[2] * v[0]);
    plane[2] = u[0] * v[1] - u[1] * v[0];
    plane[3] = -(plane[0] * origin[0] + plane[1] * origin[1] + plane[2] * origin[2]);
}

/**
 * @brief Build a directional shadow projection onto a plane.
 * @param output Projection matrix destination.
 * @param direction Projection direction; its xyz dot product with the plane normal must be nonzero.
 * @param plane Plane equation coefficients (normal.x, normal.y, normal.z, offset).
 */
extern "C" void lib_build_directional_shadow_matrix(LibMatrix44Value* output, const FieldVec4A* direction, const FieldVec4A* plane)
{
    float inverse_dot = 1.0f / (direction->x * plane->x + direction->y * plane->y + direction->z * plane->z);
    float scaled_x = direction->x * inverse_dot;
    float scaled_y = direction->y * inverse_dot;
    float scaled_z = direction->z * inverse_dot;
    FieldVec4A scaled(scaled_x, scaled_y, scaled_z, 0.0f);
    float dot = scaled.x * plane->x + scaled.y * plane->y + scaled.z * plane->z + scaled.w * plane->w;
    output->m[0][0] = dot - scaled.x * plane->x;
    output->m[0][1] = -scaled.x * plane->y;
    output->m[0][2] = -scaled.x * plane->z;
    output->m[0][3] = -scaled.x * plane->w;
    output->m[1][0] = -scaled.y * plane->x;
    output->m[1][1] = dot - scaled.y * plane->y;
    output->m[1][2] = -scaled.y * plane->z;
    output->m[1][3] = -scaled.y * plane->w;
    output->m[2][0] = -scaled.z * plane->x;
    output->m[2][1] = -scaled.z * plane->y;
    output->m[2][2] = dot - scaled.z * plane->z;
    output->m[2][3] = -scaled.z * plane->w;
    output->m[3][0] = 0.0f;
    output->m[3][1] = 0.0f;
    output->m[3][2] = 0.0f;
    output->m[3][3] = 1.0f;
}

/**
 * @brief Build the homogeneous shadow matrix dot(light, plane) * I - light * plane transpose.
 * @param output Projection matrix destination.
 * @param light Homogeneous light vector; w distinguishes a point from a direction.
 * @param plane Plane equation coefficients (normal.x, normal.y, normal.z, offset).
 */
extern "C" void lib_build_projective_shadow_matrix(LibMatrix44Value* output, const FieldVec4A* light, const FieldVec4A* plane)
{
    float x_product = light->x * plane->x;
    float y_product = light->y * plane->y;
    float z_product = light->z * plane->z;
    float w_product = light->w * plane->w;
    float dot = x_product + y_product + z_product + w_product;
    output->m[0][0] = dot - x_product;
    output->m[0][1] = -light->x * plane->y;
    output->m[0][2] = -light->x * plane->z;
    output->m[0][3] = -light->x * plane->w;
    output->m[1][0] = -light->y * plane->x;
    output->m[1][1] = dot - light->y * plane->y;
    output->m[1][2] = -light->y * plane->z;
    output->m[1][3] = -light->y * plane->w;
    output->m[2][0] = -light->z * plane->x;
    output->m[2][1] = -light->z * plane->y;
    output->m[2][2] = dot - light->z * plane->z;
    output->m[2][3] = -light->z * plane->w;
    output->m[3][0] = -light->w * plane->x;
    output->m[3][1] = -light->w * plane->y;
    output->m[3][2] = -light->w * plane->z;
    output->m[3][3] = dot - light->w * plane->w;
}

/**
 * @brief Compute the inverse-rotated positive z direction of a unit quaternion.
 * @param quaternion Unit quaternion to evaluate.
 * @param output Vector receiving the direction in xyz and 1 in w.
 */
extern "C" void lib_quaternion_inverse_z_direction(const FieldVec4B* quaternion, FieldVec4A* output)
{
    float x = quaternion->x;
    float y = quaternion->y;
    output->x = 2.0f * (x * quaternion->z - quaternion->w * y);
    output->y = 2.0f * (quaternion->y * quaternion->z + quaternion->w * quaternion->x);
    output->z = 1.0f - 2.0f * (x * x + y * y);
    output->w = 1.0f;
}

/**
 * @brief Build a quaternion from an origin-to-target direction and supplied z rotation.
 * @param output Four-float quaternion destination.
 * @param target Target position measured from the origin.
 * @param z_angle Rotation about z in radians.
 */
extern "C" void lib_quaternion_from_direction_xz(float* output, const LibVector4* target, float z_angle)
{
    LibVector4 angles;
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = 0.0f;
    angles.w = 1.0f;
    lib_direction_angles_xz(&angles, target, z_angle);
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(output), &angles.x);
}

/**
 * @brief Compute the fog mapping offset + reciprocal_scale / z for perspective fog.
 * @param offset Receives the constant fog coefficient.
 * @param reciprocal_scale Receives the reciprocal-distance fog coefficient.
 * @param far_factor Fog factor at the far distance.
 * @param near_factor Fog factor at the near distance.
 * @param near_plane Near-plane distance; must differ from far_plane.
 * @param far_plane Far-plane distance.
 */
extern "C" void lib_compute_perspective_fog_coefficients(float* offset, float* reciprocal_scale, float far_factor, float near_factor,
                                                        float near_plane, float far_plane)
{
    float plane_span = far_plane - near_plane;
    *offset = 0.5f * (far_factor + near_factor + (far_factor - near_factor) * (far_plane + near_plane) / plane_span);
    *reciprocal_scale = far_plane * near_plane * (near_factor - far_factor) / plane_span;
}

/**
 * @brief Extract a quaternion after mapping each matrix row from (x, y, z) to (x, -z, y).
 * @param source Source matrix.
 * @param output Destination quaternion.
 */
extern "C" void func_004CCCF0(const LibMatrix44Value* source, FieldVec4B* output)
{
    LibMatrix44Value converted;
    ((unsigned __int128*)&converted)[0] = 0;
    ((unsigned __int128*)&converted)[1] = 0;
    ((unsigned __int128*)&converted)[2] = 0;
    ((unsigned __int128*)&converted)[3] = 0;
    FieldVec4A& row1 = matrix_row_vector(converted, 1);
    FieldVec4A& row2 = matrix_row_vector(converted, 2);
    converted.m[0][0] = source->m[0][0];
    row1.x = source->m[1][0];
    row2.x = source->m[2][0];
    converted.m[0][1] = -source->m[0][2];
    row1.y = -source->m[1][2];
    row2.y = -source->m[2][2];
    converted.m[0][2] = source->m[0][1];
    row1.z = source->m[1][1];
    row2.z = source->m[2][1];
    converted.m[3][3] = 1.0f;
    lib_matrix_to_quaternion(output, &converted);
}

/**
 * @brief Evaluate the degree-six Taylor polynomial for exp(value).
 * @param value Polynomial argument.
 * @return Polynomial approximation to exp(value).
 */
extern "C" float func_004CCD90(float value)
{
    float squared = value * value;
    float cubed = squared * value;
    float result = (1.0f + value) + 0.5f * squared;
    result = ((1.0f / 6.0f) * cubed + result) + (1.0f / 24.0f) * (squared * squared);
    float fifth_term = (1.0f / 120.0f) * (cubed * squared);
    return (fifth_term + result) + (1.0f / 720.0f) * (cubed * cubed);
}

extern "C" void func_004CCEE0(FieldVec4B* output, const FieldVec4B* from, const FieldVec4B* to, float t);

/**
 * @brief Interpolate a rotation curve segment: slerp the keys and the control rotations, then slerp those two by
 *        2t(1 - t).
 * @param output Receives the rotation.
 * @param from Rotation at the start of the segment.
 * @param to Rotation at the end of the segment.
 * @param from_control Control rotation of the start key.
 * @param to_control Control rotation of the end key.
 * @param t Position in the segment, zero to one.
 */
extern "C" void func_004CCE10(FieldVec4B* output, const FieldVec4B* from, const FieldVec4B* to, const FieldVec4B* from_control, const FieldVec4B* to_control,
                              float t)
{
    FieldVec4B keys;
    FieldVec4B controls;

    func_004CCEE0(&keys, from, to, t);
    float weight = 2.0f * (1.0f - t) * t;
    vu0_quaternion_norm_finish(&keys);
    func_004CCEE0(&controls, from_control, to_control, t);
    vu0_quaternion_norm_finish(&controls);
    func_004CCEE0(output, &keys, &controls, weight);
    vu0_quaternion_norm_finish(output);
}

/**
 * @brief Start a spherical interpolation between two rotations (linear when they're within about 18 degrees of
 *        parallel); the result is left in vf16 with its normalization pending in Q, for vu0_quaternion_norm_finish.
 * @param output Destination the caller stores into; unused here.
 * @param from Rotation at t = 0.
 * @param to Rotation at t = 1.
 * @param t Interpolation position.
 */
extern "C" void func_004CCEE0(FieldVec4B* output, const FieldVec4B* from, const FieldVec4B* to, float t)
{
    float lower_dot = -0.95f;
    float dot = ((from->x * to->x + from->y * to->y) + from->z * to->z) + from->w * to->w;
    float full_weight = 1.0f;
    float upper_dot = 0.95f;

    if (dot > lower_dot && dot < upper_dot)
    {
        float angle = func_004CD010(dot);
        func_004CD2C0(angle * (full_weight - t), angle * t, angle);
        vu0_quaternion_spherical_positive_wait(from, to);
    }
    else
    {
        FieldVec4A weights;
        weights.y = t;
        weights.x = full_weight - t;
        vu0_quaternion_linear_positive(from, to, &weights);
    }

    vu0_quaternion_norm_begin();
}

extern "C" float D_0050CC40[];
extern "C" float D_0050CC7C[];

/**
 * @brief Evaluate the clamped arc-cosine approximation.
 *
 * fdlibm's acosf on VU0: the table at D_0050CC40 holds the constants, and the argument and result pass through its
 * last lane (D_0050CC7C).
 * @param value Cosine argument.
 * @return Approximated angle in radians.
 */
float func_004CD010(float value)
{
    s32 bits = ee_acos_clear_bits();
    s32 one = 0x3F800000;
    bits = ee_acos_float_bits(value);
    s32 magnitude = bits & 0x7FFFFFFF;

    if (magnitude >= one)
    {
        if (bits > 0)
        {
            return 0.0f;
        }

        return 3.1415927f;
    }

    D_0050CC7C[0] = value;
    vu0_acos_load(D_0050CC40);

    if (magnitude < 0x3F000000)
    {
        if (magnitude < 0x23000001)
        {
            return 1.5707964f;
        }

        vu0_acos_small(D_0050CC40);
        return D_0050CC7C[0];
    }

    if (bits < 0)
    {
        vu0_acos_negative(D_0050CC40);
        return D_0050CC7C[0];
    }

    vu0_acos_positive_begin(D_0050CC40);
    union
    {
        float f;
        s32 i;
    } root;
    root.f = D_0050CC7C[0];
    s32 root_bits = root.i;
    vu0_acos_positive_numerator();
    union
    {
        float f;
        s32 i;
    } truncated;
    truncated.i = root_bits & 0xFFFFF000;
    D_0050CC7C[0] = truncated.f;
    vu0_acos_positive_scale();
    vu0_acos_positive_finish(D_0050CC40);
    return D_0050CC7C[0];
}

/**
 * @brief Start the native three-angle trigonometric approximation, leaving its result in VU0 vf13.
 *
 * The caller must wait for VU0 before consuming the result.
 * @param x First angle in radians.
 * @param y Second angle in radians.
 * @param z Third angle in radians.
 */
void func_004CD2C0(float x, float y, float z)
{
    // TODO: The signs only match as float bit patterns moved through integer registers, and the odd tests only with
    // `!!`, so the original probably built the sign vector some other way.
    union
    {
        float angles[4];
        u32 signs[4];
    } values __attribute__((aligned(16)));
    s32 count_words[4] __attribute__((aligned(16)));

    values.angles[0] = x;
    values.angles[1] = y;
    values.angles[2] = z;
    vu0_sines_load(&values);
    u32 negative = LIB_FLOAT_BITS_MINUS_ONE;
    vu0_sines_reduce();
    s32* counts = count_words;
    vu0_sines_store_counts(counts);
    u32 positive = LIB_FLOAT_BITS_ONE;
    vu0_sines_evaluate();

    bool odd_x = !!(counts[0] & 1);
    bool odd_y = !!(counts[1] & 1);
    bool odd_z = !!(counts[2] & 1);

    values.signs[0] = odd_x ? negative : positive;
    values.signs[1] = odd_y ? negative : positive;
    values.signs[2] = odd_z ? negative : positive;
    vu0_sines_apply_signs(&values);
}
