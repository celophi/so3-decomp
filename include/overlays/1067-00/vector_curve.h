#ifndef SO3_OVERLAYS_1067_00_VECTOR_CURVE_H
#define SO3_OVERLAYS_1067_00_VECTOR_CURVE_H

#include "types.h"
#include "overlays/lib/vector.h"

#ifdef __cplusplus
class FieldClass159970;
struct FieldVec4A;
struct FieldVec4B;
#else
typedef struct FieldClass159970 FieldClass159970;
typedef struct FieldVec4A FieldVec4A;
typedef struct FieldVec4B FieldVec4B;
#endif

#ifdef __cplusplus

extern "C" {
/**
 * @brief Lib's Hermite segment evaluation.
 * @param segment Segment to evaluate.
 * @param key Evaluation key.
 * @return Value at the key.
 */
FieldVec4B func_4B1640(FieldClass159970* segment, float key);
}

/**
 * Cubic Hermite segment between two vector keys, with vtable D_159970 in main data. Its vtable
 * pointer follows its data at offset 0x4C; slot 0x0C is pure virtual.
 */
class FieldClass159970
{
public:
    FieldVec4B start_value;
    FieldVec4B end_value;
    FieldVec4B start_tangent;
    FieldVec4B end_tangent;
    float start_key;
    float end_key;
    float key_span;

    FieldClass159970();

    /**
     * @brief Set the segment from the keys, values and tangents at its two ends.
     * @param from_key Key the segment starts at.
     * @param to_key Key the segment ends at.
     * @param from_value Value at the start key.
     * @param from_tangent Tangent at the start key.
     * @param to_value Value at the end key.
     * @param to_tangent Tangent at the end key.
     */
    virtual void func_00239460(float from_key, float to_key, const FieldVec4A* from_value, const FieldVec4A* from_tangent, const FieldVec4A* to_value,
                               const FieldVec4A* to_tangent);

    /**
     * @brief Evaluate the segment at a key.
     * @param key Evaluation key.
     * @return Evaluated vector.
     */
    virtual FieldVec4B func_slot0c(float key) = 0;
};

/** 16-byte keyframe of FieldClass159780; the value's fourth component is its key. */
struct FieldTrackKey159780
{
    FieldTrackKey159780()
    {
    }

    FieldVec4B value;
};

/** 48-byte vector keyframe of FieldClass1595D0: a FieldClass159780 keyframe and its in and out tangents. */
struct FieldTrackKey1595D0 : public FieldTrackKey159780
{
    FieldTrackKey1595D0()
    {
    }

    FieldVec4B in_tangent;
    FieldVec4B out_tangent;
};
#endif

#endif
