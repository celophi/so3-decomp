#include "include_asm.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/tracks.h"
#include "clamp.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/particle_history.h"
#include "overlays/lib/row_fill.h"
#include "overlays/lib/particle_grid.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "vu0.h"
#include "ee.h"
#include "overlays/lib/blend_transform.h"
#include "overlays/lib/model.h"
#include "main/resident_data.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/grid_emission.h"
#include "overlays/lib/particle_step_vu0.h"

extern LibTrackPool<LibPooledQuaternionCurveTrack>* g_quaternion_curve_track_pool;

/**
 * @brief Mark a track's g_quaternion_curve_track_pool slot as free.
 * @param pool Pool that owns the track.
 * @param track Track to release.
 */
void quaternion_curve_track_pool_free(LibTrackPool<LibPooledQuaternionCurveTrack>* pool, LibPooledQuaternionCurveTrack* track);

/**
 * @brief Subtract all four components of one rotation from another.
 * @param left Rotation to subtract from.
 * @param right Rotation to subtract.
 * @return left minus right.
 */
static inline FieldVec4B quaternion_difference(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B value;
    value.x = left.x - right.x;
    value.y = left.y - right.y;
    value.z = left.z - right.z;
    value.w = left.w - right.w;
    return value;
}

/**
 * @brief Scale all four components of a rotation.
 * @param scale Factor to multiply by.
 * @param vector Rotation to scale.
 * @return The scaled rotation.
 */
static inline FieldVec4B quaternion_scaled(float scale, const FieldVec4B& vector)
{
    FieldVec4B value;
    value.x = vector.x * scale;
    value.y = vector.y * scale;
    value.z = vector.z * scale;
    value.w = vector.w * scale;
    return value;
}

/**
 * @brief Return a vector, or a zeroed fallback when it is missing.
 * @param vector Optional vector.
 * @param zero Storage for the zero vector.
 * @return The vector, or zero after clearing it.
 */
static inline const FieldVec4A* track_vector(const FieldVec4A* vector, FieldVec4A* zero)
{
    if (!vector)
    {
        zero->x = 0.0f;
        zero->y = 0.0f;
        zero->z = 0.0f;
        zero->w = 0.0f;
        return zero;
    }

    return vector;
}

/** @brief Leave the matrix uninitialized. */
inline LibModelPacketMatrix::LibModelPacketMatrix()
{
}

/**
 * @brief Append a keyframe through append_curve_key, with a zero control rotation when none is given.
 * @param value Keyframe rotation.
 * @param in_tangent Control rotation, or null.
 * @param out_tangent Passed on unchanged.
 * @param key Sort key.
 * @return Nonzero when the keyframe was stored.
 */
bool LibPooledQuaternionCurveTrack::append_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    FieldVec4A zero;
    in_tangent = track_vector(static_cast<const FieldVec4A*>(in_tangent), &zero);
    return append_curve_key(static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent), key);
}

/**
 * @brief Replace a keyframe through replace_curve_key, with a zero control rotation when none is given.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe rotation.
 * @param in_tangent Control rotation, or null.
 * @param out_tangent Passed on unchanged.
 * @return Nonzero when the keyframe was stored.
 */
bool LibPooledQuaternionCurveTrack::replace_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    FieldVec4A zero;
    in_tangent = track_vector(static_cast<const FieldVec4A*>(in_tangent), &zero);
    return replace_curve_key(index, key, static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent));
}

/**
 * @brief Insert a keyframe through insert_curve_key, with a zero control rotation when none is given.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe rotation.
 * @param in_tangent Control rotation, or null.
 * @param out_tangent Passed on unchanged.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibPooledQuaternionCurveTrack::insert_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    FieldVec4A zero;
    in_tangent = track_vector(static_cast<const FieldVec4A*>(in_tangent), &zero);
    return insert_curve_key(index, key, static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent));
}

/**
 * @brief Store a single keyframe through set_single_curve_key, with a zero control rotation when none is given.
 * @param value Keyframe rotation.
 * @param in_tangent Control rotation, or null.
 * @param out_tangent Passed on unchanged.
 * @param key Sort key.
 */
void LibPooledQuaternionCurveTrack::set_single_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    FieldVec4A zero;
    in_tangent = track_vector(static_cast<const FieldVec4A*>(in_tangent), &zero);
    set_single_curve_key(static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent), key);
}

/**
 * @brief Write how fast the rotation changed at the last sample, per second.
 * @param output Receives the rate.
 */
void LibPooledQuaternionCurveTrack::get_value_rate(void* output) const
{
    *static_cast<FieldVec4B*>(output) = value_rate;
}

/** @brief Return a pooled track to its pool, or delete an ordinary track. */
void LibPooledQuaternionCurveTrack::release()
{
    if (this != 0)
    {
        if (state.pooled)
        {
            free_keys();
            quaternion_curve_track_pool_free(g_quaternion_curve_track_pool, this);
        }
        else
        {
            delete this;
        }
    }
}

/** @brief Select the cycle end mode, then reset to a single zero keyframe at key zero. */
void LibPooledQuaternionCurveTrack::reset_keys()
{
    set_before_mode(LIB_TRACK_END_CYCLE);
    FieldVec4A zero(0.0f, 0.0f, 0.0f, 0.0f);
    set_single_key(&zero, &zero, &zero, 0.0f);
}

/** @brief Destroy the track. */
LibPooledQuaternionCurveTrack::~LibPooledQuaternionCurveTrack()
{
}

/**
 * @brief Set the low packed value and flag whether either packed value is 4.
 * @param mode LIB_TRACK_END_* mode.
 */
void LibQuaternionCurveTrackBase::set_before_mode(u32 mode)
{
    state.before_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

/**
 * @brief Find the key at or before a time measured back from the last sampled key.
 * @param offset Time before the last sampled key.
 * @return Key, or null when the time comes before the first key.
 */
LibQuaternionCurveTrackKey* LibPooledQuaternionCurveTrack::find_key_before(float offset)
{
    s32 lower;
    s32 upper;
    float key = update_cycle_count(last_key - offset);
    find_surrounding_keys(key, &lower, &upper);
    LibQuaternionCurveTrackKey* entry = &key_array[lower];

    if (entry->key > key)
    {
        return 0;
    }

    return entry;
}

/**
 * @brief Write the difference between the last and first key rotations, all four components.
 * @param output Receives the difference.
 */
void LibPooledQuaternionCurveTrack::get_end_delta(void* output) const
{
    const LibQuaternionCurveTrackKey* last = &key_array[state.key_count - 1];
    *static_cast<FieldVec4B*>(output) = quaternion_difference(last->value, key_array[0].value);
}

/**
 * @brief Store a single keyframe and its control rotation in the cached key, and use it before the first key.
 * @param value Keyframe rotation.
 * @param control Control rotation.
 * @param unused Unused.
 * @param key Sort key.
 */
void LibPooledQuaternionCurveTrack::set_single_curve_key(const FieldVec4A* value, const FieldVec4A* control, const FieldVec4A* unused, float key)
{
    set_before_mode(LIB_TRACK_END_USE_PRE_START_KEY);
    *reinterpret_cast<FieldVec4A*>(&single_key.value) = *value;
    *reinterpret_cast<FieldVec4A*>(&single_key.control) = *control;
    single_key.key = key;
}

/**
 * @brief Read an indexed keyframe.
 * @param index Keyframe index.
 * @param key Receives the sort key, or null.
 * @param value Receives the rotation, or null.
 * @param first Receives the control rotation, or null.
 * @param second Unused.
 * @return One when the index is within the capacity, otherwise zero.
 */
s32 LibPooledQuaternionCurveTrack::read_key(s32 index, float* key, void* value, void* first, void* second) const
{
    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = key_array[index].key;
    }

    if (value)
    {
        *static_cast<FieldVec4B*>(value) = key_array[index].value;
    }

    if (first)
    {
        *static_cast<FieldVec4B*>(first) = key_array[index].control;
    }

    return 1;
}

// Every instruction matches; the two vector copies in the shift loop use each other's stack slots.
/**
 * @brief Insert a keyframe with its control rotation, moving the later keys up.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe rotation.
 * @param control Control rotation.
 * @param unused Unused.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibPooledQuaternionCurveTrack::insert_curve_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* control, const FieldVec4A* unused)
{
    s32 count;
    s32 i;

    count = state.key_count;

    if (index >= count)
    {
        return 0;
    }

    if (count >= state.key_capacity)
    {
        return 0;
    }

    for (i = count; i > index; i--)
    {
        key_array[i] = key_array[i - 1];
    }

    key_array[index].value = *value;
    key_array[index].control = *control;
    key_array[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].key;
    }

    state.key_count++;
    return 1;
}

/**
 * @brief Replace an indexed keyframe and its control rotation.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe rotation.
 * @param control Control rotation.
 * @param unused Unused.
 * @return Nonzero when the keyframe was stored.
 */
bool LibPooledQuaternionCurveTrack::replace_curve_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* control, const FieldVec4A* unused)
{
    if (index >= state.key_capacity)
    {
        return 0;
    }

    key_array[index].value = *value;
    key_array[index].control = *control;
    key_array[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].key;
    }

    return 1;
}

/**
 * @brief Append a keyframe with its control rotation.
 * @param value Keyframe rotation.
 * @param control Control rotation.
 * @param unused Unused.
 * @param key Sort key.
 * @return Nonzero when the keyframe was stored.
 */
bool LibPooledQuaternionCurveTrack::append_curve_key(const FieldVec4A* value, const FieldVec4A* control, const FieldVec4A* unused, float key)
{
    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    key_array[state.key_count].value = *value;
    key_array[state.key_count].control = *control;
    key_array[state.key_count].key = key;
    state.span = key - key_array[0].key;
    state.key_count++;
    return 1;
}

/**
 * @brief Evaluate the track at a key without wrapping or extrapolating, and cache the rotation and its change per frame.
 *
 * At or past the last key it returns the last key's rotation and sets the cycle count to one; before the first key it
 * samples normally.
 * @param key Evaluation key.
 * @return Evaluated rotation.
 */
FieldVec4A LibPooledQuaternionCurveTrack::sample_once(float key)
{
    FieldVec4B result;

    if (!key_array)
    {
        return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    if (state.key_count == 1)
    {
        return *reinterpret_cast<FieldVec4A*>(&key_array[0].value);
    }

    if (!(key < key_at(state.key_count - 1)))
    {
        state.cycle_count = 1;
        state.search_index = 0;
        return *reinterpret_cast<FieldVec4A*>(&key_array[state.key_count - 1].value);
    }

    if (key < key_at(0))
    {
        return sample(key);
    }

    state.cycle_count = 0;

    while (state.search_index > 0 && key < key_at(state.search_index))
    {
        state.search_index--;
    }

    if (state.search_index < 0)
    {
        state.search_index = 0;
    }

    while (state.search_index + 1 < state.key_count && !(key < key_at(state.search_index + 1)))
    {
        state.search_index++;
    }

    if (state.search_index >= state.key_count - 1)
    {
        state.search_index = state.key_count - 2;
    }

    if (state.segment_lower != state.search_index)
    {
        state.segment_lower = state.search_index;
        lower_key = &key_array[state.search_index];
        upper_key = &key_array[state.search_index + 1];
    }

    LibQuaternionCurveTrackKey* upper;
    LibQuaternionCurveTrackKey* lower;

    lower = lower_key;
    upper = upper_key;
    func_004CCE10(&result, &lower->value, &upper->value, &lower->control, &upper->control, (key - lower->key) / (upper->key - lower->key));
    last_key = key;
    value_rate = quaternion_scaled(g_inverse_frame_ticks, quaternion_difference(result, last_value));
    last_value = result;
    return *reinterpret_cast<FieldVec4A*>(&result);
}

/**
 * @brief Interpolate the track at a key and cache the rotation and its change per second.
 * @param key Evaluation key.
 * @return Rotation at the key.
 */
FieldVec4A LibPooledQuaternionCurveTrack::sample(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    u8 extrapolate;
    FieldVec4B result;

    if (!key_array || !state.key_count)
    {
        return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    if (state.search_index >= state.key_capacity)
    {
        state.search_index = 0;
    }

    if (state.key_count == 1 && (!(key < key_array[0].key) || state.before_mode != LIB_TRACK_END_USE_PRE_START_KEY))
    {
        return *reinterpret_cast<FieldVec4A*>(&key_array[0].value);
    }

    extrapolate = 0;

    if (key < key_array[0].key && state.before_mode == LIB_TRACK_END_USE_PRE_START_KEY)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = update_cycle_count(key);

        if (state.cycle_count != 0)
        {
            if (state.before_mode == LIB_TRACK_END_HOLD && state.cycle_count < 0)
            {
                return *reinterpret_cast<FieldVec4A*>(&key_array[0].value);
            }

            if (state.after_mode == LIB_TRACK_END_HOLD && state.cycle_count > 0)
            {
                return *reinterpret_cast<FieldVec4A*>(&key_array[state.key_count - 1].value);
            }
        }

        extrapolate = find_surrounding_keys(wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (!extrapolate)
    {
        LibQuaternionCurveTrackKey* first = lower >= 0 ? key_array + lower : &single_key;
        LibQuaternionCurveTrackKey* second;
        s32 last = state.key_count - 1;

        if (upper == last && ((!(key < key_array[0].key) && state.after_mode == LIB_TRACK_END_CYCLE_TO_FIRST) ||
            (key < key_array[0].key && state.before_mode == LIB_TRACK_END_CYCLE_TO_FIRST)))
        {
            second = key_array;
        }
        else if (lower < upper)
        {
            second = key_array + upper;
        }
        else
        {
            second = key_array + last;
        }

        func_004CCE10(&result, &first->value, &second->value, &first->control, &second->control, (wrapped_key - first->key) / (second->key - first->key));

        if (state.cycle_count != 0 && ((state.before_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count < 0) ||
                                       (state.after_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count > 0)))
        {
            FieldVec4B delta = quaternion_difference(key_array[state.key_count - 1].value, key_array[0].value);
            lib_quaternion_add_assign(result, quaternion_scaled((float)state.cycle_count, delta));
        }
    }
    else if (wrapped_key < key)
    {
        LibQuaternionCurveTrackKey* first = &key_array[state.key_count - 2];
        LibQuaternionCurveTrackKey* second = &key_array[state.key_count - 1];
        func_004CCE10(&result, &first->value, &second->value, &first->control, &second->control, (wrapped_key - first->key) / (second->key - first->key));
    }
    else
    {
        func_004CCE10(&result, &key_array[0].value, &key_array[1].value, &key_array[0].control, &key_array[1].control,
                      (wrapped_key - key_array[0].key) / (key_array[1].key - key_array[0].key));
    }

    last_key = key;
    value_rate = quaternion_scaled(g_inverse_frame_ticks, quaternion_difference(result, last_value));
    last_value = result;
    return *reinterpret_cast<FieldVec4A*>(&result);
}

/** @brief Clear the last sampled rotation, then reset the key state. */
void LibPooledQuaternionCurveTrack::reset_state()
{
    last_value = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    LibQuaternionCurveTrackBase::reset_state();
}

/**
 * @brief Normalize a key across the cached span and store its signed period count.
 * @param key Key whose period count is representable as a signed 32-bit integer.
 * @return Normalized key, with odd-period reflection selected by the control fields.
 */
float LibQuaternionCurveTrackBase::update_cycle_count(float key)
{
    float first = static_cast<LibQuaternionCurveTrackKey*>(key_array)[0].key;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == LIB_TRACK_END_PING_PONG && state.cycle_count < 0) || (state.after_mode == LIB_TRACK_END_PING_PONG && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            LibQuaternionCurveTrackKey* last_entry = static_cast<LibQuaternionCurveTrackKey*>(key_array) + last_index;
            float last = last_entry->key;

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
 * @brief Find the entries around a key, starting from the cached cursor.
 * @param key Key to place.
 * @param lower Receives the lower entry index.
 * @param upper Receives the upper entry index.
 * @return One when the active end mode extends the first or last segment, otherwise zero.
 */
u8 LibQuaternionCurveTrackBase::find_surrounding_keys(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < static_cast<LibQuaternionCurveTrackKey*>(key_array)[index].key)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < static_cast<LibQuaternionCurveTrackKey*>(key_array)[next].key))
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

/** @brief Release the keyframe storage. */
LibQuaternionCurveTrackBase::~LibQuaternionCurveTrackBase()
{
    free_keys();
}

/**
 * @brief Reset 48-byte record storage, counts, packed controls, and cached indices.
 */
void LibQuaternionCurveTrackBase::reset_state()
{
    key_array = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}

/**
 * @brief Bind external 48-byte records and cache their first-to-last key span.
 * @param count Positive entry count representable in the receiver count fields.
 * @param keys External storage containing the specified number of entries.
 */
void LibQuaternionCurveTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibQuaternionCurveTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibQuaternionCurveTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = key_array + last_index;
    state.span = last->key - key_array[0].key;
}

/**
 * @brief Set the high packed value and flag whether either packed value is 4.
 * @param mode LIB_TRACK_END_* mode.
 */
void LibQuaternionCurveTrackBase::set_after_mode(u32 mode)
{
    state.after_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

/**
 * @brief Return how many key spans the last wrapped key was past the first key.
 * @return Signed cycle count.
 */
s32 LibQuaternionCurveTrackBase::get_cycle_count() const
{
    return state.cycle_count;
}

/**
 * @brief Return the number of stored keys.
 * @return Key count.
 */
s16 LibQuaternionCurveTrackBase::get_key_count() const
{
    return state.key_count;
}

/**
 * @brief Return the number of keys the storage can hold.
 * @return Key capacity.
 */
s16 LibQuaternionCurveTrackBase::get_key_capacity()
{
    return state.key_capacity;
}

/**
 * @brief Ignore the keyframe; the tracks that store keys override this.
 * @param value Key value.
 * @param first First auxiliary vector.
 * @param second Second auxiliary vector.
 * @param key Key the keyframe sits at.
 * @return Zero.
 */
bool LibQuaternionCurveTrackBase::on_append_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    return 0;
}

/**
 * @brief Ignore the keyframe; the tracks that store keys override this.
 * @param index Key index.
 * @param key Key the keyframe sits at.
 * @param value Key value.
 * @param first First auxiliary vector.
 * @param second Second auxiliary vector.
 * @return Zero.
 */
bool LibQuaternionCurveTrackBase::on_replace_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return 0;
}

/**
 * @brief Ignore the keyframe; the tracks that store keys override this.
 * @param index Key index.
 * @param key Key the keyframe sits at.
 * @param value Key value.
 * @param first First auxiliary vector.
 * @param second Second auxiliary vector.
 * @return Zero.
 */
s32 LibQuaternionCurveTrackBase::on_insert_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return 0;
}

/**
 * @brief Ignore the keyframe; the tracks that store keys override this.
 * @param value Key value.
 * @param first First auxiliary vector.
 * @param second Second auxiliary vector.
 * @param key Key the keyframe sits at.
 */
void LibQuaternionCurveTrackBase::on_set_single_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
}

/**
 * @brief Test whether the 48-byte record array contains an exactly equal key.
 * @param key Scalar key to find.
 * @return One for an equal key, or zero when none is present.
 */
s32 LibQuaternionCurveTrackBase::has_key(float key) const
{
    s16 count = state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == key_array[index].key)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Return a zero vector; the track's value when it has no keys.
 * @return Zero vector.
 */
FieldVec4A LibQuaternionCurveTrackBase::get_zero_value() const
{
    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Return the last-to-first key difference, or zero below two records.
 * @return Difference between the last and first scalar keys, or zero.
 */
float LibQuaternionCurveTrackBase::get_key_span() const
{
    s32 last_index;
    LibQuaternionCurveTrackKey* last_entry;

    if (state.key_count < 2)
    {
        return 0.0f;
    }

    last_index = state.key_count - 1;
    last_entry = key_array + last_index;
    return last_entry->key - key_array[0].key;
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated value.
 */
void LibQuaternionCurveTrackBase::evaluate(float key, void* output)
{
    *static_cast<FieldVec4B*>(output) = sample(key);
}

/**
 * @brief Adjust a scalar key by whole spans determined from the endpoint records.
 * @param key Scalar key whose normalized span quotient must fit in a signed word.
 * @return Key minus the computed number of endpoint spans, or the key for zero spans.
 */
float LibQuaternionCurveTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    LibQuaternionCurveTrackKey* entries = key_array;
    LibQuaternionCurveTrackKey* last = entries + last_index;
    float first = entries[0].key;
    float span = last->key - first;
    float quotient = (key - first) / span;
    s32 periods;

    if (quotient < 0.0f)
    {
        quotient -= 1.0f;
    }

    periods = quotient;

    if (periods != 0)
    {
        return key - (float)periods * span;
    }

    return key;
}

/**
 * @brief Return the key storage.
 * @return Key array, or null.
 */
void* LibQuaternionCurveTrackBase::get_keys()
{
    return key_array;
}

/** @brief Delete the key storage unless it is external, and clear the key pointer. */
void LibQuaternionCurveTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] key_array;
    }

    key_array = 0;
}

/**
 * @brief Mark a track's g_quaternion_curve_track_pool slot as free.
 * @param pool Pool that owns the track.
 * @param track Track to release.
 */
void quaternion_curve_track_pool_free(LibTrackPool<LibPooledQuaternionCurveTrack>* pool, LibPooledQuaternionCurveTrack* track)
{
    pool->free(track);
}

/**
 * @brief Read the vector value associated with the first exactly equal key.
 * @param key Key to find.
 * @return Associated value, or a zero vector when no key matches.
 */
FieldVec4A LibQuaternionCurveTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == key_array[index].key)
        {
            LibQuaternionCurveTrackKey* entry = key_array + index;
            return *reinterpret_cast<const FieldVec4A*>(&entry->value);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void LibQuaternionCurveTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] key_array;
    key_array = new (0) LibQuaternionCurveTrackKey[count];
    state.key_capacity = count;

    if (!key_array)
    {
        state.key_capacity = 0;
    }
}

/** @brief Leave the keyframe uninitialized. */
LibQuaternionCurveTrackKey::LibQuaternionCurveTrackKey()
{
}

/**
 * @brief Forward to slot 0x68.
 * @param value Key value.
 * @param in_tangent First auxiliary vector.
 * @param out_tangent Second auxiliary vector.
 * @param key Key the keyframe sits at.
 * @return Nonzero when the keyframe was stored.
 */
bool LibQuaternionCurveTrackBase::append_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    return on_append_key(static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent), key);
}

/**
 * @brief Forward to slot 0x6C.
 * @param index Key index.
 * @param key Key the keyframe sits at.
 * @param value Key value.
 * @param in_tangent First auxiliary vector.
 * @param out_tangent Second auxiliary vector.
 * @return Nonzero when the keyframe was stored.
 */
bool LibQuaternionCurveTrackBase::replace_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    return on_replace_key(index, key, static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent));
}

/**
 * @brief Forward to slot 0x70.
 * @param index Key index.
 * @param key Key the keyframe sits at.
 * @param value Key value.
 * @param in_tangent First auxiliary vector.
 * @param out_tangent Second auxiliary vector.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibQuaternionCurveTrackBase::insert_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    return on_insert_key(index, key, static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent));
}

/**
 * @brief Forward to slot 0x74.
 * @param value Key value.
 * @param in_tangent First auxiliary vector.
 * @param out_tangent Second auxiliary vector.
 * @param key Key the keyframe sits at.
 */
void LibQuaternionCurveTrackBase::set_single_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    on_set_single_key(static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent), key);
}
