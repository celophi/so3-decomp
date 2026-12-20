#ifndef SO3_OVERLAYS_1067_00_VECTOR_CURVE_H
#define SO3_OVERLAYS_1067_00_VECTOR_CURVE_H

#include "types.h"
#include "overlays/lib/vector.h"

class FieldHermiteVectorSegment;
struct FieldVec4A;
struct FieldVec4B;

/**
 * @brief Lib's Hermite segment evaluation.
 * @param segment Segment to evaluate.
 * @param key Evaluation key.
 * @return Value at the key.
 */
FieldVec4B lib_vector_segment_interpolate(FieldHermiteVectorSegment* segment, float key);

/**
 * Cubic Hermite segment between two vector keys, with vtable D_159970 in main data. Its vtable
 * pointer follows its data at offset 0x4C; slot 0x0C is pure virtual.
 */
class FieldHermiteVectorSegment
{
public:
    FieldVec4B start_value;
    FieldVec4B end_value;
    FieldVec4B start_tangent;
    FieldVec4B end_tangent;
    float start_key;
    float end_key;
    float key_span;

    FieldHermiteVectorSegment();

    /**
     * @brief Set the segment from the keys, values and tangents at its two ends.
     * @param from_key Key the segment starts at.
     * @param to_key Key the segment ends at.
     * @param from_value Value at the start key.
     * @param from_tangent Tangent at the start key.
     * @param to_value Value at the end key.
     * @param to_tangent Tangent at the end key.
     */
    virtual void set_segment(float from_key, float to_key, const FieldVec4A* from_value, const FieldVec4A* from_tangent, const FieldVec4A* to_value,
                               const FieldVec4A* to_tangent);

    /**
     * @brief Evaluate the segment at a key.
     * @param key Evaluation key.
     * @return Evaluated vector.
     */
    virtual FieldVec4B evaluate_segment(float key) = 0;
};

/** 16-byte keyframe of FieldVectorTrackBase; the value's fourth component is its key. */
struct FieldVectorKey
{
    FieldVectorKey()
    {
    }

    FieldVec4B value;
};

/** 48-byte vector keyframe of FieldHermiteVectorTrackBase: a FieldVectorTrackBase keyframe and its in and out tangents. */
struct FieldHermiteVectorKey : public FieldVectorKey
{
    FieldHermiteVectorKey()
    {
    }

    FieldVec4B in_tangent;
    FieldVec4B out_tangent;
};

#endif
