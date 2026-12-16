#include "include_asm.h"
#include "clamp.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/vector_curve.h"

/**
 * @brief Subtract the first three components of one vector from another.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return left minus right, keeping left's fourth component.
 */
static inline FieldVec4B difference(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B value(left);
    value.x -= right.x;
    value.y -= right.y;
    value.z -= right.z;
    return value;
}

/**
 * @brief Scale all four components of a vector.
 * @param scale Factor to multiply by.
 * @param vector Vector to scale.
 * @return The scaled vector.
 */
static inline FieldVec4B scaled(float scale, const FieldVec4B& vector)
{
    FieldVec4B value(vector);
    return value *= scale;
}

/**
 * @brief Add the first three components of two vectors.
 * @param left First vector.
 * @param right Vector to add.
 * @return left plus right, keeping left's fourth component.
 */
static inline FieldVec4B sum(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B value(left);
    value.x += right.x;
    value.y += right.y;
    value.z += right.z;
    return value;
}

/**
 * @brief Return a track's last keyframe.
 * @param track Track with at least one keyframe.
 * @return The last keyframe.
 */
static inline FieldTrackKey1595D0& last_entry(FieldClass1595D0* track)
{
    return static_cast<FieldTrackKey1595D0*>(track->unk04)[track->state.key_count - 1];
}

/**
 * @brief Return a keyframe's key.
 * @param entry Keyframe.
 * @return The key, stored in the value's fourth component.
 */
static inline float key_of(const FieldTrackKey1595D0* entry)
{
    return entry->value.w;
}

/**
 * @brief Evaluate the track at a key, extrapolating past either end, and cache the value and its change per frame.
 * @param key Evaluation key.
 * @return Evaluated vector.
 */
FieldVec4A FieldClass159090::func_slot80(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    u8 extrapolate;
    FieldVec4B result;

    if (!unk04 || !state.key_count)
    {
        return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    if (state.search_index >= state.key_capacity)
    {
        state.search_index = 0;
    }

    if (state.key_count == 1 && (!(key < static_cast<FieldTrackKey1595D0*>(unk04)[0].value.w) || state.before_mode != 6))
    {
        return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldTrackKey1595D0*>(unk04)[0].value);
    }

    extrapolate = 0;

    if (key < static_cast<FieldTrackKey1595D0*>(unk04)[0].value.w && state.before_mode == 6)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = func_002394C0(key);

        if (state.cycle_count)
        {
            if (state.before_mode == 0 && state.cycle_count < 0)
            {
                return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldTrackKey1595D0*>(unk04)[0].value);
            }

            if (state.after_mode == 0 && state.cycle_count > 0)
            {
                return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldTrackKey1595D0*>(unk04)[state.key_count - 1].value);
            }
        }

        extrapolate = func_002395B0(wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (!extrapolate)
    {
        if (state.segment_lower != lower || state.segment_upper != upper)
        {
            state.segment_lower = lower;
            state.segment_upper = upper;
            FieldTrackKey1595D0* first = lower >= 0 ? static_cast<FieldTrackKey1595D0*>(unk04) + lower : &single_key;
            s32 last = state.key_count - 1;

            if (upper == last && ((!(key < static_cast<FieldTrackKey1595D0*>(unk04)[0].value.w) && state.after_mode == 2) ||
                                  (key < static_cast<FieldTrackKey1595D0*>(unk04)[0].value.w && state.before_mode == 2)))
            {
                FieldTrackKey1595D0* entries = static_cast<FieldTrackKey1595D0*>(unk04);
                FieldTrackKey1595D0* second = entries + upper;
                segment.func_00239460(first->value.w, second->value.w, reinterpret_cast<const FieldVec4A*>(&first->value),
                                      reinterpret_cast<const FieldVec4A*>(&first->out_tangent), reinterpret_cast<const FieldVec4A*>(&entries[0].value),
                                      reinterpret_cast<const FieldVec4A*>(&entries[0].in_tangent));
            }
            else if (lower < upper)
            {
                FieldTrackKey1595D0* second = static_cast<FieldTrackKey1595D0*>(unk04) + upper;
                segment.func_00239460(first->value.w, second->value.w, reinterpret_cast<const FieldVec4A*>(&first->value),
                                      reinterpret_cast<const FieldVec4A*>(&first->out_tangent), reinterpret_cast<const FieldVec4A*>(&second->value),
                                      reinterpret_cast<const FieldVec4A*>(&second->in_tangent));
            }
            else
            {
                FieldTrackKey1595D0* second = static_cast<FieldTrackKey1595D0*>(unk04) + last;
                segment.func_00239460(first->value.w, second->value.w, reinterpret_cast<const FieldVec4A*>(&first->value),
                                      reinterpret_cast<const FieldVec4A*>(&first->out_tangent), reinterpret_cast<const FieldVec4A*>(&second->value),
                                      reinterpret_cast<const FieldVec4A*>(&second->in_tangent));
            }
        }

        result = func_4B1640(&segment, wrapped_key);

        if (state.cycle_count && ((state.before_mode == 5 && state.cycle_count < 0) ||
            (state.after_mode == 5 && state.cycle_count > 0)))
        {
            FieldVec4B delta = difference(static_cast<FieldTrackKey1595D0*>(unk04)[state.key_count - 1].value, static_cast<FieldTrackKey1595D0*>(unk04)[0].value);
            result += scaled((float)state.cycle_count, delta);
        }
    }
    else
    {
        FieldVec4B slope;

        if (wrapped_key < key)
        {
            slope = scaled(1.0f / (last_entry(this).value.w - key_of(static_cast<FieldTrackKey1595D0*>(unk04) + (state.key_count - 2))), static_cast<FieldTrackKey1595D0*>(unk04)[state.key_count - 1].in_tangent);
            result = sum(static_cast<FieldTrackKey1595D0*>(unk04)[state.key_count - 1].value, scaled(key - last_entry(this).value.w, slope));
        }
        else
        {
            slope = scaled(1.0f / (key_of(static_cast<FieldTrackKey1595D0*>(unk04) + 1) - key_of(static_cast<FieldTrackKey1595D0*>(unk04))), static_cast<FieldTrackKey1595D0*>(unk04)[0].out_tangent);
            result = sum(static_cast<FieldTrackKey1595D0*>(unk04)[0].value, scaled(key - static_cast<FieldTrackKey1595D0*>(unk04)[0].value.w, slope));
        }
    }

    unkC0 = scaled(g_inverse_frame_ticks, difference(result, unkB0));
    unkB0 = result;
    return *reinterpret_cast<FieldVec4A*>(&result);
}

/**
 * @brief Set the segment from the keys, values and tangents at its two ends.
 * @param from_key Key the segment starts at.
 * @param to_key Key the segment ends at.
 * @param from_value Value at the start key.
 * @param from_tangent Tangent at the start key.
 * @param to_value Value at the end key.
 * @param to_tangent Tangent at the end key.
 */
void FieldClass159970::func_00239460(float from_key, float to_key, const FieldVec4A* from_value, const FieldVec4A* from_tangent, const FieldVec4A* to_value,
                                     const FieldVec4A* to_tangent)
{
    start_value = *from_value;
    start_key = from_key;
    start_tangent = *from_tangent;
    end_value = *to_value;
    end_key = to_key;
    end_tangent = *to_tangent;
    key_span = to_key - from_key;

    if (key_span == 0.0f)
    {
        key_span = 1.0f;
    }
}

/**
 * @brief Wrap a key into the key span and record how many spans it was past the first key.
 * @param key Key to wrap.
 * @return Wrapped key, reflected on odd cycles in ping-pong mode.
 */
float FieldClass1595D0::func_002394C0(float key)
{
    float first = static_cast<FieldTrackKey1595D0*>(unk04)[0].value.w;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == 3 && state.cycle_count < 0) || (state.after_mode == 3 && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            FieldTrackKey1595D0* last_entry = static_cast<FieldTrackKey1595D0*>(unk04) + last_index;
            float last = last_entry->value.w;

            if (state.cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}

/**
 * @brief Find the keys around a key, starting from the cached search index.
 * @param key Key to place.
 * @param lower Receives the lower key index.
 * @param upper Receives the upper key index.
 * @return One when an end mode extends the first or last segment, otherwise zero.
 */
u8 FieldClass1595D0::func_002395B0(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == 4 && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == 4 && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < static_cast<FieldTrackKey1595D0*>(unk04)[index].value.w)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < static_cast<FieldTrackKey1595D0*>(unk04)[next].value.w))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    state.search_index = index;
    return 0;
}
