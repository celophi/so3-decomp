#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "clamp.h"
#include "vu0.h"
#include "overlays/1067-00/curve_tracks.h"

extern LibTrackPool<FieldPooledHermiteVectorTrack>* g_vector_curve_track_pool;
extern LibTrackPool<FieldPooledVectorTrack>* g_vector_track_pool;

void field_hermite_vector_track_pool_free(LibTrackPool<FieldPooledHermiteVectorTrack>* pool, FieldPooledHermiteVectorTrack* track);

void field_vector_track_pool_free(LibTrackPool<FieldPooledVectorTrack>* pool, FieldPooledVectorTrack* track);

#include "overlays/lib/vector_inlines.h"

/** 32-byte keyframe of FieldSlerpQuaternionTrackBase: a key and a value at offset 0x10. */
struct FieldSlerpQuaternionKey
{
    /** @brief Leave the keyframe uninitialized. */
    FieldSlerpQuaternionKey();

    float key;
    FieldVec4B value;
};

/** 48-byte keyframe of FieldQuaternionCurveTrackBase: a key, a rotation and its control rotation. */
struct FieldQuaternionCurveKey
{
    /** @brief Leave the keyframe uninitialized. */
    FieldQuaternionCurveKey();

    float key;
    FieldVec4B value;
    FieldVec4B control;
};

/** 32-byte keyframe of FieldFloatQuaternionTrackBase: a key, two extra values and a rotation quaternion at offset 0x10. */
struct FieldFloatQuaternionKey
{
    /** @brief Leave the keyframe uninitialized. */
    FieldFloatQuaternionKey();

    float key;
    float first;
    float second;
    FieldVec4B value;
};

/** 8-byte packed keyframe of FieldPackedQuaternionTrackBase: three halfword values and a halfword key. */
struct FieldPackedQuaternionKey
{
    /**
     * @brief Copy the values and key.
     * @param entry Entry to copy.
     * @return This entry.
     */
    FieldPackedQuaternionKey& operator=(const FieldPackedQuaternionKey& entry)
    {
        values[0] = entry.values[0];
        values[1] = entry.values[1];
        values[2] = entry.values[2];
        key = entry.key;
        return *this;
    }

    s16 values[3];
    s16 key;
};

/**
 * @brief Subtract the first three components.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return Difference, keeping the left vector's fourth component.
 */
static inline FieldVec4A sequence_difference(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4A value;
    *(unsigned __int128*)&value = *(const unsigned __int128*)&left;
    value.x -= right.x;
    value.y -= right.y;
    value.z -= right.z;
    return value;
}

/**
 * @brief Subtract the first three components of one vector from another.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return left minus right, keeping left's fourth component.
 */
static inline FieldVec4B track_vector_difference(const FieldVec4B& left, const FieldVec4B& right)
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
static inline FieldVec4B track_vector_scaled(float scale, const FieldVec4B& vector)
{
    FieldVec4B value(vector);
    return value *= scale;
}

/**
 * @brief Return a FieldHermiteVectorTrackBase keyframe.
 * @param object Track.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldHermiteVectorKey* track_entry(const FieldHermiteVectorTrackBase* object, s32 index)
{
    return &static_cast<const FieldHermiteVectorKey*>(object->keys)[index];
}

/**
 * @brief Return a FieldVectorTrackBase keyframe.
 * @param object Track.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldVectorKey* track_entry(const FieldVectorTrackBase* object, s32 index)
{
    return &static_cast<const FieldVectorKey*>(object->keys)[index];
}

/**
 * @brief Return a FieldSlerpQuaternionTrackBase keyframe.
 * @param object Track.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldSlerpQuaternionKey* track_entry(const FieldSlerpQuaternionTrackBase* object, s32 index)
{
    return &static_cast<const FieldSlerpQuaternionKey*>(object->keys)[index];
}

/**
 * @brief Return a FieldQuaternionCurveTrackBase keyframe.
 * @param object Track.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldQuaternionCurveKey* track_entry(const FieldQuaternionCurveTrackBase* object, s32 index)
{
    return &static_cast<const FieldQuaternionCurveKey*>(object->keys)[index];
}

/**
 * @brief Return a FieldFloatQuaternionTrackBase keyframe.
 * @param object Track.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldFloatQuaternionKey* track_entry(const FieldFloatQuaternionTrackBase* object, s32 index)
{
    return &static_cast<const FieldFloatQuaternionKey*>(object->keys)[index];
}

/**
 * @brief Return a FieldPackedQuaternionTrackBase keyframe.
 * @param object Track.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldPackedQuaternionKey* track_entry(const FieldPackedQuaternionTrackBase* object, s32 index)
{
    return &static_cast<const FieldPackedQuaternionKey*>(object->keys)[index];
}

/**
 * @brief Return a FieldPackedQuaternionTrackBase keyframe's key.
 * @param object Track.
 * @param index Entry index.
 * @return Key as a float.
 */
static inline float track_entry_key(const FieldPackedQuaternionTrackBase* object, s32 index)
{
    return track_entry(object, index)->key;
}

/**
 * @brief Return a FieldFloatTrackBase keyframe.
 * @param object Track.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldFloatKey* track_entry(const FieldFloatTrackBase* object, s32 index)
{
    return &static_cast<const FieldFloatKey*>(object->keys)[index];
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_float_track_pool_init(LibTrackPool<FieldPooledFloatTrack>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (0) FieldPooledFloatTrack[count];

    if (pool->items == 0)
    {
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = true;
    }

    if (!pool->slots.borrowed)
    {
        delete[] pool->slots.bits;
    }

    pool->slots.count = count;
    pool->slots.words = (u32)(count + 63) >> 6;
    pool->slots.bits = new (0) u64[pool->slots.words];
    pool->slots.borrowed = false;
    pool->count = count;
    pool->search_index = 0;
    words = pool->slots.words;

    for (word = 0; word < words; word++)
    {
        pool->slots.bits[word] = 0;
    }

    return 1;
}

FieldPooledFloatTrack::~FieldPooledFloatTrack()
{
}

/** @brief Construct the track. */
FieldPooledFloatTrack::FieldPooledFloatTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_float_track_pool_clear(LibTrackPool<FieldPooledFloatTrack>* pool)
{
    pool->release();
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_vector_track_pool_init(LibTrackPool<FieldPooledVectorTrack>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (0) FieldPooledVectorTrack[count];

    if (pool->items == 0)
    {
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = true;
    }

    if (!pool->slots.borrowed)
    {
        delete[] pool->slots.bits;
    }

    pool->slots.count = count;
    pool->slots.words = (u32)(count + 63) >> 6;
    pool->slots.bits = new (0) u64[pool->slots.words];
    pool->slots.borrowed = false;
    pool->count = count;
    pool->search_index = 0;
    words = pool->slots.words;

    for (word = 0; word < words; word++)
    {
        pool->slots.bits[word] = 0;
    }

    return 1;
}

FieldPooledVectorTrack::~FieldPooledVectorTrack()
{
}

/** @brief Construct the track. */
FieldPooledVectorTrack::FieldPooledVectorTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_vector_track_pool_clear(LibTrackPool<FieldPooledVectorTrack>* pool)
{
    pool->release();
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_slerp_quaternion_track_pool_init(LibTrackPool<FieldPooledSlerpQuaternionTrack>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (0) FieldPooledSlerpQuaternionTrack[count];

    if (pool->items == 0)
    {
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = true;
    }

    if (!pool->slots.borrowed)
    {
        delete[] pool->slots.bits;
    }

    pool->slots.count = count;
    pool->slots.words = (u32)(count + 63) >> 6;
    pool->slots.bits = new (0) u64[pool->slots.words];
    pool->slots.borrowed = false;
    pool->count = count;
    pool->search_index = 0;
    words = pool->slots.words;

    for (word = 0; word < words; word++)
    {
        pool->slots.bits[word] = 0;
    }

    return 1;
}

FieldPooledSlerpQuaternionTrack::~FieldPooledSlerpQuaternionTrack()
{
}

/** @brief Construct the track. */
FieldPooledSlerpQuaternionTrack::FieldPooledSlerpQuaternionTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_slerp_quaternion_track_pool_clear(LibTrackPool<FieldPooledSlerpQuaternionTrack>* pool)
{
    pool->release();
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_hermite_track_pool_init(LibTrackPool<FieldPooledHermiteTrack>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (0) FieldPooledHermiteTrack[count];

    if (pool->items == 0)
    {
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].pooled = true;
    }

    if (!pool->slots.borrowed)
    {
        delete[] pool->slots.bits;
    }

    pool->slots.count = count;
    pool->slots.words = (u32)(count + 63) >> 6;
    pool->slots.bits = new (0) u64[pool->slots.words];
    pool->slots.borrowed = false;
    pool->count = count;
    pool->search_index = 0;
    words = pool->slots.words;

    for (word = 0; word < words; word++)
    {
        pool->slots.bits[word] = 0;
    }

    return 1;
}

/** @brief Construct the keyframe object. */
FieldPooledHermiteTrack::FieldPooledHermiteTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_hermite_track_pool_clear(LibTrackPool<FieldPooledHermiteTrack>* pool)
{
    s32 count = pool->count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        pool->items[index].pooled = false;
    }

    delete[] pool->items;

    if (!pool->slots.borrowed)
    {
        delete[] pool->slots.bits;
        pool->slots.bits = 0;
    }

    pool->items = 0;
    pool->count = 0;
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_hermite_vector_track_pool_init(LibTrackPool<FieldPooledHermiteVectorTrack>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (0) FieldPooledHermiteVectorTrack[count];

    if (pool->items == 0)
    {
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = true;
    }

    if (!pool->slots.borrowed)
    {
        delete[] pool->slots.bits;
    }

    pool->slots.count = count;
    pool->slots.words = (u32)(count + 63) >> 6;
    pool->slots.bits = new (0) u64[pool->slots.words];
    pool->slots.borrowed = false;
    pool->count = count;
    pool->search_index = 0;
    words = pool->slots.words;

    for (word = 0; word < words; word++)
    {
        pool->slots.bits[word] = 0;
    }

    return 1;
}

FieldPooledHermiteVectorTrack::~FieldPooledHermiteVectorTrack()
{
}

/** @brief Construct the track. */
FieldPooledHermiteVectorTrack::FieldPooledHermiteVectorTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_hermite_vector_track_pool_clear(LibTrackPool<FieldPooledHermiteVectorTrack>* pool)
{
    pool->release();
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_float_quaternion_track_pool_init(LibTrackPool<FieldPooledFloatQuaternionTrack>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (0) FieldPooledFloatQuaternionTrack[count];

    if (pool->items == 0)
    {
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = true;
    }

    if (!pool->slots.borrowed)
    {
        delete[] pool->slots.bits;
    }

    pool->slots.count = count;
    pool->slots.words = (u32)(count + 63) >> 6;
    pool->slots.bits = new (0) u64[pool->slots.words];
    pool->slots.borrowed = false;
    pool->count = count;
    pool->search_index = 0;
    words = pool->slots.words;

    for (word = 0; word < words; word++)
    {
        pool->slots.bits[word] = 0;
    }

    return 1;
}

FieldPooledFloatQuaternionTrack::~FieldPooledFloatQuaternionTrack()
{
}

FieldPooledFloatQuaternionTrack::FieldPooledFloatQuaternionTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_float_quaternion_track_pool_clear(LibTrackPool<FieldPooledFloatQuaternionTrack>* pool)
{
    pool->release();
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_quaternion_curve_track_pool_init(LibTrackPool<FieldPooledQuaternionCurveTrack>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (0) FieldPooledQuaternionCurveTrack[count];

    if (pool->items == 0)
    {
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = true;
    }

    if (!pool->slots.borrowed)
    {
        delete[] pool->slots.bits;
    }

    pool->slots.count = count;
    pool->slots.words = (u32)(count + 63) >> 6;
    pool->slots.bits = new (0) u64[pool->slots.words];
    pool->slots.borrowed = false;
    pool->count = count;
    pool->search_index = 0;
    words = pool->slots.words;

    for (word = 0; word < words; word++)
    {
        pool->slots.bits[word] = 0;
    }

    return 1;
}

FieldPooledQuaternionCurveTrack::~FieldPooledQuaternionCurveTrack()
{
}

FieldPooledQuaternionCurveTrack::FieldPooledQuaternionCurveTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_quaternion_curve_track_pool_clear(LibTrackPool<FieldPooledQuaternionCurveTrack>* pool)
{
    pool->release();
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_packed_quaternion_track_pool_init(LibTrackPool<FieldPooledPackedQuaternionTrack>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (0) FieldPooledPackedQuaternionTrack[count];

    if (pool->items == 0)
    {
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = true;
    }

    if (!pool->slots.borrowed)
    {
        delete[] pool->slots.bits;
    }

    pool->slots.count = count;
    pool->slots.words = (u32)(count + 63) >> 6;
    pool->slots.bits = new (0) u64[pool->slots.words];
    pool->slots.borrowed = false;
    pool->count = count;
    pool->search_index = 0;
    words = pool->slots.words;

    for (word = 0; word < words; word++)
    {
        pool->slots.bits[word] = 0;
    }

    return 1;
}

FieldPooledPackedQuaternionTrack::~FieldPooledPackedQuaternionTrack()
{
}

FieldPooledPackedQuaternionTrack::FieldPooledPackedQuaternionTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_packed_quaternion_track_pool_clear(LibTrackPool<FieldPooledPackedQuaternionTrack>* pool)
{
    pool->release();
}

/**
 * @brief Evaluate the segment at a key.
 * @param key Evaluation key.
 * @return Evaluated vector.
 */
FieldVec4B FieldHermiteVectorEvaluator::evaluate_segment(float key)
{
    return lib_vector_segment_interpolate(this, key);
}

void FieldPooledHermiteVectorTrack::release_track()
{
    if (this != 0)
    {
        if (state.pooled)
        {
            return_to_pool();
        }
        else
        {
            delete this;
        }
    }
}

void FieldPooledHermiteVectorTrack::return_to_pool()
{
    free_keys();
    field_hermite_vector_track_pool_free(g_vector_curve_track_pool, this);
}

float FieldHermiteEvaluator::evaluate_segment(float key)
{
    return lib_float_segment_interpolate(this, key);
}

void FieldPooledVectorTrack::release_track()
{
    if (this != 0)
    {
        if (state.pooled)
        {
            return_to_pool();
        }
        else
        {
            delete this;
        }
    }
}

void FieldPooledVectorTrack::return_to_pool()
{
    free_keys();
    field_vector_track_pool_free(g_vector_track_pool, this);
}

void FieldVectorTrack::reset()
{
    last_value = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    FieldVectorTrackBase::reset();
}

/**
 * @brief Evaluate the track at a key and cache the value and its change per second.
 * @param key Evaluation key.
 * @return Evaluated vector.
 */
FieldVec4A FieldVectorTrack::evaluate(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    u8 extrapolate;

    if (!keys || !state.key_count)
    {
        return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    if (state.search_index >= state.key_capacity)
    {
        state.search_index = 0;
    }

    if (state.key_count == 1 && (!(key < static_cast<FieldVectorKey*>(keys)[0].value.w) || state.before_mode != LIB_TRACK_END_USE_PRE_START_KEY))
    {
        return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldVectorKey*>(keys)[0].value);
    }

    if (key < static_cast<FieldVectorKey*>(keys)[0].value.w && state.before_mode == LIB_TRACK_END_USE_PRE_START_KEY)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = fold_key(key);

        if (state.before_mode == LIB_TRACK_END_HOLD && state.cycle_count < 0)
        {
            return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldVectorKey*>(keys)[0].value);
        }

        if (state.after_mode == LIB_TRACK_END_HOLD && state.cycle_count > 0)
        {
            return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldVectorKey*>(keys)[state.key_count - 1].value);
        }

        extrapolate = find_segment(wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (state.segment_lower != lower || state.segment_upper != upper)
    {
        state.segment_lower = lower;
        state.segment_upper = upper;
        FieldVec4B* first = lower >= 0 ? &static_cast<FieldVectorKey*>(keys)[lower].value : &single_key;
        history.clear_samples();
        history.push_sample(first->w, reinterpret_cast<const FieldVec4A*>(first));
        s32 last = state.key_count - 1;
        s32 upper_index = upper;

        if (upper_index == last && ((!(key < static_cast<FieldVectorKey*>(keys)[0].value.w) && state.after_mode == LIB_TRACK_END_CYCLE_TO_FIRST) ||
            (key < static_cast<FieldVectorKey*>(keys)[0].value.w && state.before_mode == LIB_TRACK_END_CYCLE_TO_FIRST)))
        {
            FieldVectorKey* entries = static_cast<FieldVectorKey*>(keys);
            FieldVectorKey* second = entries + upper_index;
            history.push_sample(second->value.w, reinterpret_cast<const FieldVec4A*>(&entries[0].value));
        }
        else if (lower < upper_index)
        {
            FieldVectorKey* second = static_cast<FieldVectorKey*>(keys) + upper_index;
            history.push_sample(second->value.w, reinterpret_cast<const FieldVec4A*>(&second->value));
        }
        else
        {
            FieldVectorKey* second = static_cast<FieldVectorKey*>(keys) + last;
            history.push_sample(second->value.w, reinterpret_cast<const FieldVec4A*>(&static_cast<FieldVectorKey*>(keys)[upper_index].value));
        }
    }

    FieldVec4B result = history.sample(wrapped_key);

    if ((state.before_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count < 0) || (state.after_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count > 0))
    {
        FieldVec4B delta = track_vector_difference(static_cast<FieldVectorKey*>(keys)[state.key_count - 1].value, static_cast<FieldVectorKey*>(keys)[0].value);
        result += track_vector_scaled((float)state.cycle_count, delta);
    }

    rate = track_vector_scaled(1.0f / g_frame_ticks, track_vector_difference(result, last_value));
    last_value = result;
    return *reinterpret_cast<FieldVec4A*>(&result);
}

void FieldVectorTrack::get_total_change(FieldVec4B* output) const
{
    if (keys != 0)
    {
        *output = sequence_difference(static_cast<const FieldVectorKey*>(keys)[state.key_count - 1].value, static_cast<const FieldVectorKey*>(keys)[0].value);
    }
}

void FieldVectorTrack::get_rate(FieldVec4B* output) const
{
    *output = rate;
}

void FieldFloatTrack::reset()
{
    last_value = 0;
    FieldFloatTrackBase::reset();
}

void FieldFloatTrack::get_total_change(float* output) const
{
    if (keys != 0)
    {
        *output = keys[state.key_count - 1].value - keys[0].value;
    }
}

void FieldFloatTrack::get_rate(float* output) const
{
    *output = rate;
}

FieldQuaternionHistory::FieldQuaternionHistory()
{
    unk00 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

FieldVectorHistory::FieldVectorHistory()
{
    unk00 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Store a value and key in the two-entry history and count it, up to two.
 * @param key Key to store.
 * @param value Value to store.
 */
void FieldVectorHistory::push_sample(float key, const FieldVec4A* value)
{
    values[next_index] = *value;
    keys[next_index] = key;

    if (++next_index >= 2)
    {
        next_index = 0;
    }

    if (++sample_count > 2)
    {
        sample_count = 2;
    }
}

FieldFloatHistory::FieldFloatHistory()
{
    unk00 = 0;
}

s32 FieldVectorKeyTrack::append_key_impl(const FieldVec4A* value, float key)
{
    if (keys == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    static_cast<FieldVectorKey*>(keys)[state.key_count].value = *value;
    static_cast<FieldVectorKey*>(keys)[state.key_count].value.w = key;
    state.span = key - static_cast<FieldVectorKey*>(keys)[0].value.w;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

s32 FieldVectorKeyTrack::set_key_impl(s32 index, float key, const FieldVec4A* value)
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    static_cast<FieldVectorKey*>(keys)[index].value = *value;
    static_cast<FieldVectorKey*>(keys)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<FieldVectorKey*>(keys)[0].value.w;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    return 1;
}

s32 FieldVectorKeyTrack::read_key(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = static_cast<FieldVectorKey*>(keys)[index].value.w;
    }

    if (value)
    {
        *value = static_cast<const FieldVectorKey*>(keys)[index].value;
    }

    return 1;
}

void FieldHermiteVectorTrack::reset()
{
    last_value = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    FieldHermiteVectorTrackBase::reset();
}

s32 FieldHermiteVectorTrack::append_tangent_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    if (keys == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    static_cast<FieldHermiteVectorKey*>(keys)[state.key_count].value = *value;
    static_cast<FieldHermiteVectorKey*>(keys)[state.key_count].in_tangent = *first;
    static_cast<FieldHermiteVectorKey*>(keys)[state.key_count].out_tangent = *second;
    static_cast<FieldHermiteVectorKey*>(keys)[state.key_count].value.w = key;
    state.span = key - static_cast<FieldHermiteVectorKey*>(keys)[0].value.w;
    state.key_count++;
    return 1;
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

s32 FieldHermiteVectorTrack::append_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    FieldVec4A zero_first;
    FieldVec4A zero_second;
    second = track_vector(second, &zero_second);
    first = track_vector(first, &zero_first);
    return append_tangent_key(value, first, second, key);
}

s32 FieldHermiteVectorTrack::set_tangent_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    static_cast<FieldHermiteVectorKey*>(keys)[index].value = *value;
    static_cast<FieldHermiteVectorKey*>(keys)[index].in_tangent = *first;
    static_cast<FieldHermiteVectorKey*>(keys)[index].out_tangent = *second;
    static_cast<FieldHermiteVectorKey*>(keys)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<FieldHermiteVectorKey*>(keys)[0].value.w;
    }

    return 1;
}

s32 FieldHermiteVectorTrack::set_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    FieldVec4A zero_first;
    FieldVec4A zero_second;
    second = track_vector(second, &zero_second);
    first = track_vector(first, &zero_first);
    return set_tangent_key(index, key, value, first, second);
}

s32 FieldHermiteVectorTrack::insert_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    FieldVec4A zero_first;
    FieldVec4A zero_second;
    second = track_vector(second, &zero_second);
    first = track_vector(first, &zero_first);
    return insert_tangent_key(index, key, value, first, second);
}

void FieldHermiteVectorTrack::add_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    FieldVec4A zero_first;
    FieldVec4A zero_second;
    second = track_vector(second, &zero_second);
    first = track_vector(first, &zero_first);
    add_tangent_key(value, first, second, key);
}

s32 FieldHermiteVectorTrack::read_key(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = static_cast<const FieldHermiteVectorKey*>(keys)[index].value.w;
    }

    if (value)
    {
        *value = static_cast<const FieldHermiteVectorKey*>(keys)[index].value;
    }

    if (first)
    {
        *first = static_cast<const FieldHermiteVectorKey*>(keys)[index].in_tangent;
    }

    if (second)
    {
        *second = static_cast<const FieldHermiteVectorKey*>(keys)[index].out_tangent;
    }

    return 1;
}

void FieldHermiteVectorTrack::add_zero_key()
{
    FieldVec4A zero(0.0f, 0.0f, 0.0f, 0.0f);
    add_key(&zero, &zero, &zero, 0.0f);
}

void FieldHermiteVectorTrack::get_rate(FieldVec4B* output) const
{
    *output = rate;
}

/**
 * @brief Return the difference between the endpoint vectors.
 * @param output Receives the difference; unchanged when there are no entries.
 */
void FieldHermiteVectorTrackBase::get_total_change(FieldVec4B* output) const
{
    if (keys != 0)
    {
        *output = sequence_difference(track_entry(this, state.key_count - 1)->value, track_entry(this, 0)->value);
    }
}

FieldHermiteVectorSegment::FieldHermiteVectorSegment()
{
}

FieldHermiteSegment::FieldHermiteSegment()
{
}

FieldQuaternionHistoryBase::FieldQuaternionHistoryBase()
{
    clear_samples();
}

void FieldQuaternionHistoryBase::clear_samples()
{
    sample_count = 0;
    next_index = 0;
    unk14 = 0;
    unk18 = 0;
}

FieldVectorHistoryBase::FieldVectorHistoryBase()
{
    clear_samples();
}

void FieldVectorHistoryBase::clear_samples()
{
    sample_count = 0;
    next_index = 0;
    unk14 = 0;
    unk18 = 0;
}

FieldFloatHistoryBase::FieldFloatHistoryBase()
{
    clear_samples();
}

void FieldFloatHistoryBase::clear_samples()
{
    sample_count = 0;
    next_index = 0;
    unk08 = 0;
    unk0c = 0;
}

FieldQuaternionCurveTrackBase::~FieldQuaternionCurveTrackBase()
{
    free_keys();
}

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldQuaternionCurveTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldQuaternionCurveKey*>(keys);
    }

    keys = 0;
}

/** @brief Release the track storage. */
FieldSlerpQuaternionTrackBase::~FieldSlerpQuaternionTrackBase()
{
    // TODO: the key release lives in another unit and is typed for Lib's slerp track, which this class mirrors.
    free_channel_keys(reinterpret_cast<LibTrackRoot*>(this));
}

void FieldSlerpQuaternionTrackBase::set_before_mode(s32 mode)
{
    state.before_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

void FieldSlerpQuaternionTrackBase::set_after_mode(s32 mode)
{
    state.after_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

/**
 * @brief Report how many whole key spans the last evaluated key was past the first key.
 * @return Cycle count, negative before the first key.
 */
s32 FieldSlerpQuaternionTrackBase::get_cycle_count() const
{
    return state.cycle_count;
}

/**
 * @brief Return the stored keyframe count.
 * @return Keyframe count.
 */
s16 FieldSlerpQuaternionTrackBase::get_key_count() const
{
    return state.key_count;
}

/**
 * @brief Return the zero vector.
 * @return Zero vector.
 */
FieldVec4A FieldSlerpQuaternionTrackBase::get_zero_value() const
{
    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated vector.
 */
void FieldSlerpQuaternionTrackBase::evaluate_to(float key, FieldVec4B* output) const
{
    *output = evaluate(key);
}

void* FieldSlerpQuaternionTrackBase::get_keys()
{
    return keys;
}

/**
 * @brief Wrap a key into the key span and record how many spans it was past the first key.
 * @param key Key to wrap.
 * @return Wrapped key, reflected on odd cycles in ping-pong mode.
 */
float FieldVectorTrackBase::fold_key(float key)
{
    FieldVectorKey* keys = static_cast<FieldVectorKey*>(this->keys);
    float first = keys[0].value.w;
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
            FieldVectorKey* last_entry = static_cast<FieldVectorKey*>(this->keys) + last_index;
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
u8 FieldVectorTrackBase::find_segment(float key, s32* lower, s32* upper)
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

    while (index > 0 && key < static_cast<FieldVectorKey*>(keys)[index].value.w)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < static_cast<FieldVectorKey*>(keys)[next].value.w))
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

FieldVectorTrackBase::~FieldVectorTrackBase()
{
    free_keys();
}

void FieldVectorTrackBase::reset()
{
    keys = 0;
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
 * @brief Bind an external keyframe array.
 * @param count Keyframe count.
 * @param entries External keyframe storage.
 */
void FieldVectorTrackBase::attach_keys(s32 count, void* entries)
{
    state.external_keys = 1;
    keys = entries;
    state.key_capacity = count;
    state.key_count = count;
    state.span = track_entry(this, count - 1)->value.w - track_entry(this, 0)->value.w;
}

/**
 * @brief Set the lower mode nibble.
 * @param mode Mode value.
 */
void FieldVectorTrackBase::set_before_mode(u8 mode)
{
    state.before_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

/**
 * @brief Set the upper mode nibble.
 * @param mode Mode value.
 */
void FieldVectorTrackBase::set_after_mode(u8 mode)
{
    state.after_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

/**
 * @brief Report how many whole key spans the last evaluated key was past the first key.
 * @return Cycle count, negative before the first key.
 */
s32 FieldVectorTrackBase::get_cycle_count() const
{
    return state.cycle_count;
}

/**
 * @brief Return the stored keyframe count.
 * @return Keyframe count.
 */
s16 FieldVectorTrackBase::get_key_count() const
{
    return state.key_count;
}

s16 FieldVectorTrackBase::get_key_capacity()
{
    return state.key_capacity;
}

/**
 * @brief Test whether the track contains the supplied key.
 * @param key Key to find.
 * @return One when the key exists, otherwise zero.
 */
s32 FieldVectorTrackBase::has_key_at(float key) const
{
    s16 count = state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == track_entry(this, index)->value.w)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Return the zero vector.
 * @return Zero vector.
 */
FieldVec4A FieldVectorTrackBase::get_zero_value() const
{
    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Return the span between the first and last keys.
 * @return Last key minus first key, or zero with fewer than two entries.
 */
float FieldVectorTrackBase::get_span() const
{
    if (state.key_count < 2)
    {
        return 0.0f;
    }

    return track_entry(this, state.key_count - 1)->value.w - track_entry(this, 0)->value.w;
}

/**
 * @brief Return the value of the first keyframe at exactly a key.
 * @param key Key to find.
 * @return Keyframe value, or a zero vector when no key matches.
 */
FieldVec4A FieldVectorTrackBase::find_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == static_cast<FieldVectorKey*>(keys)[index].value.w)
        {
            const FieldVectorKey* entry = static_cast<const FieldVectorKey*>(keys) + index;
            return *reinterpret_cast<const FieldVec4A*>(&entry->value);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated vector.
 */
void FieldVectorTrackBase::evaluate_to(float key, FieldVec4B* output)
{
    *output = evaluate(key);
}

/**
 * @brief Wrap a key into the stored key range.
 * @param key Key to wrap.
 * @return The key less a whole number of key spans.
 */
float FieldVectorTrackBase::wrap_key(float key) const
{
    float first = track_entry(this, 0)->value.w;
    float range = track_entry(this, state.key_count - 1)->value.w - first;
    float position = (key - first) / range;
    s32 spans;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    spans = (s32)position;

    if (spans != 0)
    {
        return key - spans * range;
    }

    return key;
}

void* FieldVectorTrackBase::get_keys()
{
    return keys;
}

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldVectorTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldVectorKey*>(keys);
    }

    keys = 0;
}

FieldFloatTrackBase::~FieldFloatTrackBase()
{
    free_keys();
}

void FieldFloatTrackBase::reset()
{
    keys = 0;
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
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldFloatTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldFloatKey*>(keys);
    keys = new (0) FieldFloatKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
    }
}

/**
 * @brief Set the lower mode nibble.
 * @param mode Mode value.
 */
void FieldFloatTrackBase::set_before_mode(u8 mode)
{
    state.before_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

/**
 * @brief Set the upper mode nibble.
 * @param mode Mode value.
 */
void FieldFloatTrackBase::set_after_mode(u8 mode)
{
    state.after_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

/**
 * @brief Report how many whole key spans the last evaluated key was past the first key.
 * @return Cycle count, negative before the first key.
 */
s32 FieldFloatTrackBase::get_cycle_count() const
{
    return state.cycle_count;
}

/**
 * @brief Return the stored keyframe count.
 * @return Keyframe count.
 */
s16 FieldFloatTrackBase::get_key_count() const
{
    return state.key_count;
}

s16 FieldFloatTrackBase::get_key_capacity()
{
    return state.key_capacity;
}

/**
 * @brief Return zero.
 * @return Zero.
 */
float FieldFloatTrackBase::get_zero_value() const
{
    return 0.0f;
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated value.
 */
void FieldFloatTrackBase::evaluate_to(float key, float* output)
{
    *output = evaluate(key);
}

void* FieldFloatTrackBase::get_keys()
{
    return keys;
}

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldFloatTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldFloatKey*>(keys);
    }

    keys = 0;
}

FieldFloatQuaternionTrackBase::~FieldFloatQuaternionTrackBase()
{
    free_keys();
}

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldFloatQuaternionTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldFloatQuaternionKey*>(keys);
    }

    keys = 0;
}

FieldHermiteVectorTrackBase::~FieldHermiteVectorTrackBase()
{
    free_keys();
}

void FieldHermiteVectorTrackBase::reset()
{
    keys = 0;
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
 * @brief Bind an external keyframe array.
 * @param count Keyframe count.
 * @param entries External keyframe storage.
 */
void FieldHermiteVectorTrackBase::attach_keys(s32 count, void* entries)
{
    state.external_keys = 1;
    keys = entries;
    state.key_capacity = count;
    state.key_count = count;
    state.span = track_entry(this, count - 1)->value.w - track_entry(this, 0)->value.w;
}

/**
 * @brief Set the lower mode nibble.
 * @param mode Mode value.
 */
void FieldHermiteVectorTrackBase::set_before_mode(u8 mode)
{
    state.before_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

/**
 * @brief Set the upper mode nibble.
 * @param mode Mode value.
 */
void FieldHermiteVectorTrackBase::set_after_mode(u8 mode)
{
    state.after_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

/**
 * @brief Report how many whole key spans the last evaluated key was past the first key.
 * @return Cycle count, negative before the first key.
 */
s32 FieldHermiteVectorTrackBase::get_cycle_count() const
{
    return state.cycle_count;
}

/**
 * @brief Return the stored keyframe count.
 * @return Keyframe count.
 */
s16 FieldHermiteVectorTrackBase::get_key_count() const
{
    return state.key_count;
}

s16 FieldHermiteVectorTrackBase::get_key_capacity()
{
    return state.key_capacity;
}

/**
 * @brief Handle a vector set with a key; the base implementation ignores it.
 * @return Handler result.
 */
s32 FieldHermiteVectorTrackBase::append_key_impl(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    return 0;
}

/**
 * @brief Handle an indexed vector set with a key; the base implementation ignores it.
 * @return Handler result.
 */
s32 FieldHermiteVectorTrackBase::set_key_impl(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return 0;
}

/**
 * @brief Handle an indexed vector set with a key; the base implementation ignores it.
 * @return Handler result.
 */
s32 FieldHermiteVectorTrackBase::insert_key_impl(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return 0;
}

/** @brief Handle a vector set with a key; the base implementation ignores it. */
void FieldHermiteVectorTrackBase::add_key_impl(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
}

/**
 * @brief Test whether the track contains the supplied key.
 * @param key Key to find.
 * @return One when the key exists, otherwise zero.
 */
s32 FieldHermiteVectorTrackBase::has_key_at(float key) const
{
    s16 count = state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == track_entry(this, index)->value.w)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Return the zero vector.
 * @return Zero vector.
 */
FieldVec4A FieldHermiteVectorTrackBase::get_zero_value() const
{
    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Return the span between the first and last keys.
 * @return Last key minus first key, or zero with fewer than two entries.
 */
float FieldHermiteVectorTrackBase::get_span() const
{
    if (state.key_count < 2)
    {
        return 0.0f;
    }

    return track_entry(this, state.key_count - 1)->value.w - track_entry(this, 0)->value.w;
}

/**
 * @brief Return the value of the first keyframe at exactly a key.
 * @param key Key to find.
 * @return Keyframe value, or a zero vector when no key matches.
 */
FieldVec4A FieldHermiteVectorTrackBase::find_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == static_cast<const FieldHermiteVectorKey*>(keys)[index].value.w)
        {
            const FieldHermiteVectorKey* entry = static_cast<const FieldHermiteVectorKey*>(keys) + index;
            return *reinterpret_cast<const FieldVec4A*>(&entry->value);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated vector.
 */
void FieldHermiteVectorTrackBase::evaluate_to(float key, FieldVec4B* output)
{
    *output = evaluate(key);
}

/**
 * @brief Wrap a key into the stored key range.
 * @param key Key to wrap.
 * @return The key less a whole number of key spans.
 */
float FieldHermiteVectorTrackBase::wrap_key(float key) const
{
    float first = track_entry(this, 0)->value.w;
    float range = track_entry(this, state.key_count - 1)->value.w - first;
    float position = (key - first) / range;
    s32 spans;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    spans = (s32)position;

    if (spans != 0)
    {
        return key - spans * range;
    }

    return key;
}

void* FieldHermiteVectorTrackBase::get_keys()
{
    return keys;
}

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldHermiteVectorTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldHermiteVectorKey*>(keys);
    }

    keys = 0;
}

FieldPackedQuaternionTrackBase::~FieldPackedQuaternionTrackBase()
{
    free_keys();
}

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldPackedQuaternionTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldPackedQuaternionKey*>(keys);
    }

    keys = 0;
}

/**
 * @brief Mark a track's pool slot as free.
 * @param pool Pool that owns the track.
 * @param track Track to release.
 */
void field_vector_track_pool_free(LibTrackPool<FieldPooledVectorTrack>* pool, FieldPooledVectorTrack* track)
{
    pool->free(track);
}

/**
 * @brief Mark a track's pool slot as free.
 * @param pool Pool that owns the track.
 * @param track Track to release.
 */
void field_hermite_vector_track_pool_free(LibTrackPool<FieldPooledHermiteVectorTrack>* pool, FieldPooledHermiteVectorTrack* track)
{
    pool->free(track);
}

FieldPackedQuaternionTrackBase::FieldPackedQuaternionTrackBase()
{
    state.pooled = false;
    reset();
}

/** @brief Clear the pooled flag and reset the keyframe state. */
FieldHermiteTrackBase::FieldHermiteTrackBase()
{
    pooled = false;
    reset();
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldHermiteVectorTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldHermiteVectorKey*>(keys);
    keys = new (0) FieldHermiteVectorKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
    }
}

FieldHermiteVectorTrackBase::FieldHermiteVectorTrackBase()
{
    state.pooled = false;
    reset();
}

FieldFloatQuaternionTrackBase::FieldFloatQuaternionTrackBase()
{
    state.pooled = false;
    reset();
}

/**
 * @brief Wrap a key into the stored key range.
 * @param key Key to wrap.
 * @return The key less a whole number of key spans.
 */
float FieldFloatTrackBase::wrap_key(float key) const
{
    float first = track_entry(this, 0)->key;
    float range = track_entry(this, state.key_count - 1)->key - first;
    float position = (key - first) / range;
    s32 spans;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    spans = (s32)position;

    if (spans != 0)
    {
        return key - spans * range;
    }

    return key;
}

/**
 * @brief Return the value of the first keyframe at exactly a key.
 * @param key Key to find.
 * @return Keyframe value, or zero when no key matches.
 */
float FieldFloatTrackBase::find_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == keys[index].key)
        {
            FieldFloatKey* entry = keys + index;
            return entry->value;
        }
    }

    return 0.0f;
}

/**
 * @brief Return the span between the first and last keys.
 * @return Last key minus first key, or zero with fewer than two entries.
 */
float FieldFloatTrackBase::get_span() const
{
    if (state.key_count < 2)
    {
        return 0.0f;
    }

    return track_entry(this, state.key_count - 1)->key - track_entry(this, 0)->key;
}

/**
 * @brief Test whether the track contains the supplied key.
 * @param key Key to find.
 * @return One when the key exists, otherwise zero.
 */
s32 FieldFloatTrackBase::has_key_at(float key) const
{
    s16 count = state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == track_entry(this, index)->key)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Add a keyframe through the track implementation.
 * @param value Keyframe value.
 * @param key Sort key.
 */
void FieldFloatTrackBase::add_key(const float* value, float key)
{
    add_key_impl(value, key);
}

/** @brief Handle a keyframe with a key; the base implementation ignores it. */
void FieldFloatTrackBase::add_key_impl(const float* value, float key)
{
}

/**
 * @brief Insert an indexed keyframe.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @return Insertion status.
 */
s32 FieldFloatTrackBase::insert_key(s32 index, float key, const float* value)
{
    return insert_key_impl(index, key, value);
}

/**
 * @brief Handle an indexed keyframe with a key; the base implementation ignores it.
 * @return Handler result.
 */
s32 FieldFloatTrackBase::insert_key_impl(s32 index, float key, const float* value)
{
    return 0;
}

/**
 * @brief Replace an indexed keyframe.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @return Replacement status.
 */
s32 FieldFloatTrackBase::set_key(s32 index, float key, const float* value)
{
    return set_key_impl(index, key, value);
}

/**
 * @brief Handle an indexed keyframe with a key; the base implementation ignores it.
 * @return Handler result.
 */
s32 FieldFloatTrackBase::set_key_impl(s32 index, float key, const float* value)
{
    return 0;
}

/**
 * @brief Append a keyframe.
 * @param value Keyframe value.
 * @param key Sort key.
 * @return Append status.
 */
s32 FieldFloatTrackBase::append_key(const float* value, float key)
{
    return append_key_impl(value, key);
}

/**
 * @brief Handle a keyframe with a key; the base implementation ignores it.
 * @return Handler result.
 */
s32 FieldFloatTrackBase::append_key_impl(const float* value, float key)
{
    return 0;
}

/**
 * @brief Bind an external keyframe array.
 * @param count Keyframe count.
 * @param entries External keyframe storage.
 */
void FieldFloatTrackBase::attach_keys(s32 count, void* entries)
{
    state.external_keys = 1;
    keys = static_cast<FieldFloatKey*>(entries);
    state.key_capacity = count;
    state.key_count = count;
    state.span = track_entry(this, count - 1)->key - track_entry(this, 0)->key;
}

FieldFloatTrackBase::FieldFloatTrackBase()
{
    state.pooled = false;
    reset();
}

/**
 * @brief Add a vector keyframe through the track implementation.
 * @param value Keyframe value.
 * @param key Sort key.
 */
void FieldVectorTrackBase::add_key(const FieldVec4A* value, float key)
{
    add_key_impl(value, key);
}

/** @brief Handle a vector set with a key; the base implementation ignores it. */
void FieldVectorTrackBase::add_key_impl(const FieldVec4A* value, float key)
{
}

/**
 * @brief Insert an indexed vector keyframe.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @return Insertion status.
 */
s32 FieldVectorTrackBase::insert_key(s32 index, float key, const FieldVec4A* value)
{
    return insert_key_impl(index, key, value);
}

/**
 * @brief Handle an indexed vector set with a key; the base implementation ignores it.
 * @return Handler result.
 */
s32 FieldVectorTrackBase::insert_key_impl(s32 index, float key, const FieldVec4A* value)
{
    return 0;
}

/**
 * @brief Replace an indexed vector keyframe.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @return Replacement status.
 */
s32 FieldVectorTrackBase::set_key(s32 index, float key, const FieldVec4A* value)
{
    return set_key_impl(index, key, value);
}

/**
 * @brief Handle an indexed vector set with a key; the base implementation ignores it.
 * @return Handler result.
 */
s32 FieldVectorTrackBase::set_key_impl(s32 index, float key, const FieldVec4A* value)
{
    return 0;
}

/**
 * @brief Append a vector keyframe.
 * @param value Keyframe value.
 * @param key Sort key.
 * @return Append status.
 */
s32 FieldVectorTrackBase::append_key(const FieldVec4A* value, float key)
{
    return append_key_impl(value, key);
}

/**
 * @brief Handle a vector set with a key; the base implementation ignores it.
 * @return Handler result.
 */
s32 FieldVectorTrackBase::append_key_impl(const FieldVec4A* value, float key)
{
    return 0;
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldVectorTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldVectorKey*>(keys);
    keys = new (0) FieldVectorKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
    }
}

FieldVectorTrackBase::FieldVectorTrackBase()
{
    state.pooled = false;
    reset();
}

/**
 * @brief Wrap a key into the stored key range.
 * @param key Key to wrap.
 * @return The key less a whole number of key spans.
 */
float FieldSlerpQuaternionTrackBase::wrap_key(float key) const
{
    float first = track_entry(this, 0)->key;
    float range = track_entry(this, state.key_count - 1)->key - first;
    float position = (key - first) / range;
    s32 spans;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    spans = (s32)position;

    if (spans != 0)
    {
        return key - spans * range;
    }

    return key;
}

/**
 * @brief Return the value of the first keyframe at exactly a key.
 * @param key Key to find.
 * @return Keyframe value, or a zero vector when no key matches.
 */
FieldVec4A FieldSlerpQuaternionTrackBase::find_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == static_cast<const FieldSlerpQuaternionKey*>(keys)[index].key)
        {
            const FieldSlerpQuaternionKey* entry = static_cast<const FieldSlerpQuaternionKey*>(keys) + index;
            return *reinterpret_cast<const FieldVec4A*>(&entry->value);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Return the span between the first and last keys.
 * @return Last key minus first key, or zero with fewer than two entries.
 */
float FieldSlerpQuaternionTrackBase::get_span() const
{
    if (state.key_count < 2)
    {
        return 0.0f;
    }

    return track_entry(this, state.key_count - 1)->key - track_entry(this, 0)->key;
}

/**
 * @brief Test whether the track contains the supplied key.
 * @param key Key to find.
 * @return One when the key exists, otherwise zero.
 */
s32 FieldSlerpQuaternionTrackBase::has_key_at(float key) const
{
    s16 count = state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == track_entry(this, index)->key)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Add a vector keyframe through the track implementation.
 * @param value Keyframe value.
 * @param key Sort key.
 */
void FieldSlerpQuaternionTrackBase::add_key(const FieldVec4A* value, float key)
{
    add_key_impl(value, key);
}

/** @brief Handle a vector set with a key; the base implementation ignores it. */
void FieldSlerpQuaternionTrackBase::add_key_impl(const FieldVec4A* value, float key)
{
}

/**
 * @brief Insert an indexed vector keyframe.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @return Insertion status.
 */
s32 FieldSlerpQuaternionTrackBase::insert_key(s32 index, float key, const FieldVec4A* value)
{
    return insert_key_impl(index, key, value);
}

/**
 * @brief Handle an indexed vector set with a key; the base implementation ignores it.
 * @return Handler result.
 */
s32 FieldSlerpQuaternionTrackBase::insert_key_impl(s32 index, float key, const FieldVec4A* value)
{
    return 0;
}

/**
 * @brief Replace an indexed vector keyframe.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @return Replacement status.
 */
s32 FieldSlerpQuaternionTrackBase::set_key(s32 index, float key, const FieldVec4A* value)
{
    return set_key_impl(index, key, value);
}

/**
 * @brief Handle an indexed vector set with a key; the base implementation ignores it.
 * @return Handler result.
 */
s32 FieldSlerpQuaternionTrackBase::set_key_impl(s32 index, float key, const FieldVec4A* value)
{
    return 0;
}

/**
 * @brief Append a vector keyframe.
 * @param value Keyframe value.
 * @param key Sort key.
 * @return Append status.
 */
s32 FieldSlerpQuaternionTrackBase::append_key(const FieldVec4A* value, float key)
{
    return append_key_impl(value, key);
}

/**
 * @brief Handle a vector set with a key; the base implementation ignores it.
 * @return Handler result.
 */
s32 FieldSlerpQuaternionTrackBase::append_key_impl(const FieldVec4A* value, float key)
{
    return 0;
}

/**
 * @brief Bind an external keyframe array.
 * @param count Keyframe count.
 * @param entries External keyframe storage.
 */
void FieldSlerpQuaternionTrackBase::attach_keys(s32 count, void* entries)
{
    state.external_keys = 1;
    keys = entries;
    state.key_capacity = count;
    state.key_count = count;
    state.span = track_entry(this, count - 1)->key - track_entry(this, 0)->key;
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldSlerpQuaternionTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldSlerpQuaternionKey*>(keys);
    keys = new (0) FieldSlerpQuaternionKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
    }
}

FieldSlerpQuaternionKey::FieldSlerpQuaternionKey()
{
}

FieldSlerpQuaternionTrackBase::FieldSlerpQuaternionTrackBase()
{
    state.pooled = false;
    reset();
}

FieldQuaternionCurveTrackBase::FieldQuaternionCurveTrackBase()
{
    state.pooled = false;
    reset();
}

void FieldHermiteVectorTrack::add_tangent_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    set_before_mode(6);
    single_key.value = *value;
    single_key.in_tangent = *first;
    single_key.out_tangent = *second;
    single_key.value.w = key;
}

s32 FieldHermiteVectorTrack::insert_tangent_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    s32 count;
    s32 i;

    if (keys == 0)
    {
        return 0;
    }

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
        static_cast<FieldHermiteVectorKey*>(keys)[i] = static_cast<FieldHermiteVectorKey*>(keys)[i - 1];
    }

    static_cast<FieldHermiteVectorKey*>(keys)[index].value = *value;
    static_cast<FieldHermiteVectorKey*>(keys)[index].in_tangent = *first;
    static_cast<FieldHermiteVectorKey*>(keys)[index].out_tangent = *second;
    static_cast<FieldHermiteVectorKey*>(keys)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<FieldHermiteVectorKey*>(keys)[0].value.w;
    }

    state.key_count++;
    return 1;
}

void FieldFloatKeyTrack::add_key_impl(const float* value, float key)
{
    set_before_mode(6);
    single_key.value = *value;
    single_key.key = key;
}

s32 FieldFloatKeyTrack::read_key(s32 index, float* key, float* value, float* first, float* second) const
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = keys[index].key;
    }

    if (value)
    {
        const FieldFloatKey* entries = keys;
        *value = entries[index].value;
    }

    return 1;
}

s32 FieldFloatKeyTrack::insert_key_impl(s32 index, float key, const float* value)
{
    s32 count;
    s32 i;

    if (keys == 0)
    {
        return 0;
    }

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
        keys[i] = keys[i - 1];
    }

    FieldFloatKey* entries = keys;
    entries[index].value = *value;
    keys[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - keys[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

s32 FieldFloatKeyTrack::set_key_impl(s32 index, float key, const float* value)
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    FieldFloatKey* entries = keys;
    entries[index].value = *value;
    keys[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - keys[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    return 1;
}

s32 FieldFloatKeyTrack::append_key_impl(const float* value, float key)
{
    if (keys == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    FieldFloatKey* entries = keys;
    entries[state.key_count].value = *value;
    keys[state.key_count].key = key;
    state.span = key - keys[0].key;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

void FieldVectorKeyTrack::add_key_impl(const FieldVec4A* value, float key)
{
    set_before_mode(6);
    single_key = *value;
    single_key.w = key;
}

s32 FieldVectorKeyTrack::insert_key_impl(s32 index, float key, const FieldVec4A* value)
{
    s32 count;
    s32 i;

    if (keys == 0)
    {
        return 0;
    }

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
        static_cast<FieldVectorKey*>(keys)[i] = static_cast<FieldVectorKey*>(keys)[i - 1];
    }

    static_cast<FieldVectorKey*>(keys)[index].value = *value;
    static_cast<FieldVectorKey*>(keys)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<FieldVectorKey*>(keys)[0].value.w;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

void FieldSlerpQuaternionKeyTrack::add_key_impl(const FieldVec4A* value, float key)
{
    set_before_mode(6);
    single_value = *value;
    single_key = key;
}

s32 FieldSlerpQuaternionKeyTrack::read_key(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = static_cast<const FieldSlerpQuaternionKey*>(keys)[index].key;
    }

    if (value)
    {
        *value = static_cast<const FieldSlerpQuaternionKey*>(keys)[index].value;
    }

    return 1;
}

s32 FieldSlerpQuaternionKeyTrack::insert_key_impl(s32 index, float key, const FieldVec4A* value)
{
    s32 count;
    s32 i;

    if (keys == 0)
    {
        return 0;
    }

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
        static_cast<FieldSlerpQuaternionKey*>(keys)[i] = static_cast<FieldSlerpQuaternionKey*>(keys)[i - 1];
    }

    static_cast<FieldSlerpQuaternionKey*>(keys)[index].value = *value;
    static_cast<FieldSlerpQuaternionKey*>(keys)[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<FieldSlerpQuaternionKey*>(keys)[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

s32 FieldSlerpQuaternionKeyTrack::set_key_impl(s32 index, float key, const FieldVec4A* value)
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    static_cast<FieldSlerpQuaternionKey*>(keys)[index].value = *value;
    static_cast<FieldSlerpQuaternionKey*>(keys)[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<FieldSlerpQuaternionKey*>(keys)[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    return 1;
}

s32 FieldSlerpQuaternionKeyTrack::append_key_impl(const FieldVec4A* value, float key)
{
    if (keys == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    static_cast<FieldSlerpQuaternionKey*>(keys)[state.key_count].value = *value;
    static_cast<FieldSlerpQuaternionKey*>(keys)[state.key_count].key = key;
    state.span = key - static_cast<FieldSlerpQuaternionKey*>(keys)[0].key;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

void FieldFloatTrack::add_zero_key()
{
    float zero = 0.0f;
    add_key_impl(&zero, 0.0f);
    set_before_mode(1);
}

/**
 * @brief Evaluate the track at a key and cache the value and its change per second.
 * @param key Evaluation key.
 * @return Evaluated value.
 */
float FieldFloatTrack::evaluate(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    float result;
    u8 extrapolate;

    if (!keys || !state.key_count)
    {
        return 0.0f;
    }

    if (state.search_index >= state.key_capacity)
    {
        state.search_index = 0;
    }

    if (state.key_count == 1 && (!(key < keys[0].key) || state.before_mode != LIB_TRACK_END_USE_PRE_START_KEY))
    {
        return keys[0].value;
    }

    if (key < keys[0].key && state.before_mode == LIB_TRACK_END_USE_PRE_START_KEY)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = fold_key(key);

        if (state.before_mode == LIB_TRACK_END_HOLD && state.cycle_count < 0)
        {
            return keys[0].value;
        }

        if (state.after_mode == LIB_TRACK_END_HOLD && state.cycle_count > 0)
        {
            return keys[state.key_count - 1].value;
        }

        extrapolate = find_segment(wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (state.segment_lower != lower || state.segment_upper != upper)
    {
        state.segment_lower = lower;
        state.segment_upper = upper;
        FieldFloatKey* first = lower >= 0 ? keys + lower : &single_key;
        history.sample_count = 0;
        history.next_index = 0;
        history.unk08 = 0;
        history.unk0c = 0;
        history.add_sample(first->key, first->value);
        s32 last = state.key_count - 1;
        // Keep a separate index for the upper key to preserve register allocation.
        s32 upper_index = upper;

        if (upper_index == last && ((!(key < keys[0].key) && state.after_mode == LIB_TRACK_END_CYCLE_TO_FIRST) ||
            (key < keys[0].key && state.before_mode == LIB_TRACK_END_CYCLE_TO_FIRST)))
        {
            FieldFloatKey* entries = keys;
            history.add_sample(entries[upper_index].key, entries[0].value);
        }
        else if (lower < upper_index)
        {
            FieldFloatKey* second = keys + upper_index;
            history.add_sample(second->key, second->value);
        }
        else
        {
            history.add_sample(keys[last].key, keys[upper_index].value);
        }
    }

    result = history.sample(wrapped_key);

    if ((state.before_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count < 0) ||
        (state.after_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count > 0))
    {
        float delta = keys[state.key_count - 1].value - keys[0].value;
        result += delta * state.cycle_count;
    }

    rate = (result - last_value) / g_frame_ticks;
    last_value = result;
    return result;
}

void FieldVectorTrack::add_zero_key()
{
    FieldVec4A zero(0.0f, 0.0f, 0.0f, 0.0f);
    add_key_impl(&zero, 0.0f);
    set_before_mode(1);
}

/**
 * @brief Set the lower mode nibble.
 * @param mode Mode value.
 */
void FieldPackedQuaternionTrackBase::set_before_mode(u8 mode)
{
    state.before_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

void FieldFloatQuaternionTrackBase::set_before_mode(s32 mode)
{
    state.before_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

/**
 * @brief Set the lower mode nibble.
 * @param mode Mode value.
 */
void FieldQuaternionCurveTrackBase::set_before_mode(u8 mode)
{
    state.before_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

/**
 * @brief Store a value and key in the two-entry history and count it, up to two.
 * @param key Key to store.
 * @param value Value to store.
 */
void FieldQuaternionHistory::push_sample(float key, const FieldVec4A* value)
{
    values[next_index] = *value;
    keys[next_index] = key;

    if (++next_index >= 2)
    {
        next_index = 0;
    }

    if (++sample_count > 2)
    {
        sample_count = 2;
    }
}

/**
 * @brief Store a value and key in the two-entry history and count it, up to two.
 * @param value Value to store.
 * @param key Key to store.
 */
void FieldFloatHistory::push_sample(const float* value, float key)
{
    values[next_index] = *value;
    keys[next_index] = key;

    if (++next_index >= 2)
    {
        next_index = 0;
    }

    if (++sample_count > 2)
    {
        sample_count = 2;
    }
}

void FieldQuaternionHistoryBase::func_slot08()
{
}

void FieldVectorHistoryBase::func_slot08()
{
}

void FieldFloatHistoryBase::func_slot08()
{
}

void FieldQuaternionCurveTrackBase::reset()
{
    keys = 0;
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
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldQuaternionCurveTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldQuaternionCurveKey*>(keys);
    keys = new (0) FieldQuaternionCurveKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
    }
}

/**
 * @brief Bind an external keyframe array.
 * @param count Keyframe count.
 * @param entries External keyframe storage.
 */
void FieldQuaternionCurveTrackBase::attach_keys(s32 count, void* entries)
{
    state.external_keys = 1;
    keys = entries;
    state.key_capacity = count;
    state.key_count = count;
    state.span = track_entry(this, count - 1)->key - track_entry(this, 0)->key;
}

/**
 * @brief Set the upper mode nibble.
 * @param mode Mode value.
 */
void FieldQuaternionCurveTrackBase::set_after_mode(u8 mode)
{
    state.after_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

/**
 * @brief Report how many whole key spans the last evaluated key was past the first key.
 * @return Cycle count, negative before the first key.
 */
s32 FieldQuaternionCurveTrackBase::get_cycle_count() const
{
    return state.cycle_count;
}

/**
 * @brief Return the stored keyframe count.
 * @return Keyframe count.
 */
s16 FieldQuaternionCurveTrackBase::get_key_count() const
{
    return state.key_count;
}

s16 FieldQuaternionCurveTrackBase::get_key_capacity()
{
    return state.key_capacity;
}

/**
 * @brief Handle a vector set with a key; the base implementation ignores it.
 * @return Handler result.
 */
s32 FieldQuaternionCurveTrackBase::append_key_impl(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    return 0;
}

/**
 * @brief Append a vector keyframe.
 * @param value Keyframe value.
 * @param first Optional first auxiliary vector.
 * @param second Optional second auxiliary vector.
 * @param key Sort key.
 * @return Append status.
 */
s32 FieldQuaternionCurveTrackBase::append_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    return append_key_impl(value, first, second, key);
}

/**
 * @brief Handle an indexed vector set with a key; the base implementation ignores it.
 * @return Handler result.
 */
s32 FieldQuaternionCurveTrackBase::set_key_impl(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return 0;
}

/**
 * @brief Replace an indexed vector keyframe.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param first Optional first auxiliary vector.
 * @param second Optional second auxiliary vector.
 * @return Replacement status.
 */
s32 FieldQuaternionCurveTrackBase::set_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return set_key_impl(index, key, value, first, second);
}

/**
 * @brief Handle an indexed vector set with a key; the base implementation ignores it.
 * @return Handler result.
 */
s32 FieldQuaternionCurveTrackBase::insert_key_impl(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return 0;
}

/**
 * @brief Insert an indexed vector keyframe.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param first Optional first auxiliary vector.
 * @param second Optional second auxiliary vector.
 * @return Insertion status.
 */
s32 FieldQuaternionCurveTrackBase::insert_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return insert_key_impl(index, key, value, first, second);
}

/** @brief Handle a vector set with a key; the base implementation ignores it. */
void FieldQuaternionCurveTrackBase::add_key_impl(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
}

/**
 * @brief Add a vector keyframe through the track implementation.
 * @param value Keyframe value.
 * @param first Optional first auxiliary vector.
 * @param second Optional second auxiliary vector.
 * @param key Sort key.
 */
void FieldQuaternionCurveTrackBase::add_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    add_key_impl(value, first, second, key);
}

/**
 * @brief Test whether the track contains the supplied key.
 * @param key Key to find.
 * @return One when the key exists, otherwise zero.
 */
s32 FieldQuaternionCurveTrackBase::has_key_at(float key) const
{
    s16 count = state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == track_entry(this, index)->key)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Return the zero vector.
 * @return Zero vector.
 */
FieldVec4A FieldQuaternionCurveTrackBase::get_zero_value() const
{
    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Return the span between the first and last keys.
 * @return Last key minus first key, or zero with fewer than two entries.
 */
float FieldQuaternionCurveTrackBase::get_span() const
{
    if (state.key_count < 2)
    {
        return 0.0f;
    }

    return track_entry(this, state.key_count - 1)->key - track_entry(this, 0)->key;
}

/**
 * @brief Return the value of the first keyframe at exactly a key.
 * @param key Key to find.
 * @return Keyframe value, or a zero vector when no key matches.
 */
FieldVec4A FieldQuaternionCurveTrackBase::find_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == static_cast<const FieldQuaternionCurveKey*>(keys)[index].key)
        {
            const FieldQuaternionCurveKey* entry = static_cast<const FieldQuaternionCurveKey*>(keys) + index;
            return *reinterpret_cast<const FieldVec4A*>(&entry->value);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated vector.
 */
void FieldQuaternionCurveTrackBase::evaluate_to(float key, FieldVec4B* output) const
{
    *output = evaluate(key);
}

/**
 * @brief Wrap a key into the stored key range.
 * @param key Key to wrap.
 * @return The key less a whole number of key spans.
 */
float FieldQuaternionCurveTrackBase::wrap_key(float key) const
{
    float first = track_entry(this, 0)->key;
    float range = track_entry(this, state.key_count - 1)->key - first;
    float position = (key - first) / range;
    s32 spans;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    spans = (s32)position;

    if (spans != 0)
    {
        return key - spans * range;
    }

    return key;
}

void* FieldQuaternionCurveTrackBase::get_keys()
{
    return keys;
}

/**
 * @brief Wrap a key into the key span and record how many spans it was past the first key.
 * @param key Key to wrap.
 * @return Wrapped key, reflected on odd cycles in ping-pong mode.
 */
float FieldFloatTrackBase::fold_key(float key)
{
    float first = keys[0].key;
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
            FieldFloatKey* last_entry = keys + last_index;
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
 * @brief Find the keys around a key, starting from the cached search index.
 * @param key Key to place.
 * @param lower Receives the lower key index.
 * @param upper Receives the upper key index.
 * @return One when an end mode extends the first or last segment, otherwise zero.
 */
u8 FieldFloatTrackBase::find_segment(float key, s32* lower, s32* upper)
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

    while (index > 0 && key < keys[index].key)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < keys[next].key))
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

/** @brief Reset the sequence: no keys, both end modes cycling, the search indices cleared. */
void FieldFloatQuaternionTrackBase::reset()
{
    keys = 0;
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
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldFloatQuaternionTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldFloatQuaternionKey*>(keys);
    keys = new (0) FieldFloatQuaternionKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
    }
}

void FieldFloatQuaternionTrackBase::set_after_mode(s32 mode)
{
    state.after_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

/**
 * @brief Report how many whole key spans the last evaluated key was past the first key.
 * @return Cycle count, negative before the first key.
 */
s32 FieldFloatQuaternionTrackBase::get_cycle_count() const
{
    return state.cycle_count;
}

/**
 * @brief Return the stored keyframe count.
 * @return Keyframe count.
 */
s16 FieldFloatQuaternionTrackBase::get_key_count() const
{
    return state.key_count;
}

s16 FieldFloatQuaternionTrackBase::get_key_capacity()
{
    return state.key_capacity;
}

/**
 * @brief Handle a vector set with a key; the base implementation ignores it.
 * @return Handler result.
 */
s32 FieldFloatQuaternionTrackBase::append_key_impl(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    return 0;
}

/**
 * @brief Append a vector keyframe.
 * @param value Keyframe value.
 * @param first Optional first auxiliary vector.
 * @param second Optional second auxiliary vector.
 * @param key Sort key.
 * @return Append status.
 */
s32 FieldFloatQuaternionTrackBase::append_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    return append_key_impl(value, first, second, key);
}

/**
 * @brief Handle an indexed vector set with a key; the base implementation ignores it.
 * @return Handler result.
 */
s32 FieldFloatQuaternionTrackBase::set_key_impl(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return 0;
}

/**
 * @brief Replace an indexed vector keyframe.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param first Optional first auxiliary vector.
 * @param second Optional second auxiliary vector.
 * @return Replacement status.
 */
s32 FieldFloatQuaternionTrackBase::set_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return set_key_impl(index, key, value, first, second);
}

/**
 * @brief Handle an indexed vector set with a key; the base implementation ignores it.
 * @return Handler result.
 */
s32 FieldFloatQuaternionTrackBase::insert_key_impl(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return 0;
}

/**
 * @brief Insert an indexed vector keyframe.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param first Optional first auxiliary vector.
 * @param second Optional second auxiliary vector.
 * @return Insertion status.
 */
s32 FieldFloatQuaternionTrackBase::insert_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return insert_key_impl(index, key, value, first, second);
}

/** @brief Handle a vector set with a key; the base implementation ignores it. */
void FieldFloatQuaternionTrackBase::add_key_impl(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
}

/**
 * @brief Add a vector keyframe through the track implementation.
 * @param value Keyframe value.
 * @param first Optional first auxiliary vector.
 * @param second Optional second auxiliary vector.
 * @param key Sort key.
 */
void FieldFloatQuaternionTrackBase::add_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    add_key_impl(value, first, second, key);
}

/**
 * @brief Return the zero vector.
 * @return Zero vector.
 */
FieldVec4A FieldFloatQuaternionTrackBase::get_zero_value() const
{
    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated vector.
 */
void FieldFloatQuaternionTrackBase::evaluate_to(float key, FieldVec4B* output) const
{
    *output = evaluate(key);
}

void* FieldFloatQuaternionTrackBase::get_keys()
{
    return keys;
}

/**
 * @brief Append a vector keyframe.
 * @param value Keyframe value.
 * @param first Optional first auxiliary vector.
 * @param second Optional second auxiliary vector.
 * @param key Sort key.
 * @return Append status.
 */
s32 FieldHermiteVectorTrackBase::append_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    return append_key_impl(value, first, second, key);
}

/**
 * @brief Replace an indexed vector keyframe.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param first Optional first auxiliary vector.
 * @param second Optional second auxiliary vector.
 * @return Replacement status.
 */
s32 FieldHermiteVectorTrackBase::set_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first,
                                                                    const FieldVec4A* second)
{
    return set_key_impl(index, key, value, first, second);
}

/**
 * @brief Insert an indexed vector keyframe.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param first Optional first auxiliary vector.
 * @param second Optional second auxiliary vector.
 * @return Insertion status.
 */
s32 FieldHermiteVectorTrackBase::insert_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first,
                                                                       const FieldVec4A* second)
{
    return insert_key_impl(index, key, value, first, second);
}

/**
 * @brief Add a vector keyframe through the track implementation.
 * @param value Keyframe value.
 * @param first Optional first auxiliary vector.
 * @param second Optional second auxiliary vector.
 * @param key Sort key.
 */
void FieldHermiteVectorTrackBase::add_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    add_key_impl(value, first, second, key);
}

void FieldPackedQuaternionTrackBase::reset()
{
    keys = 0;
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
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldPackedQuaternionTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldPackedQuaternionKey*>(keys);
    keys = new (0) FieldPackedQuaternionKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
    }
}

/**
 * @brief Bind an external keyframe array.
 * @param count Keyframe count.
 * @param entries External keyframe storage.
 */
void FieldPackedQuaternionTrackBase::attach_keys(s32 count, void* entries)
{
    state.external_keys = 1;
    keys = entries;
    state.key_capacity = count;
    state.key_count = count;
    state.span = track_entry_key(this, count - 1) - track_entry_key(this, 0);
}

/**
 * @brief Set the upper mode nibble.
 * @param mode Mode value.
 */
void FieldPackedQuaternionTrackBase::set_after_mode(u8 mode)
{
    state.after_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

/**
 * @brief Report how many whole key spans the last evaluated key was past the first key.
 * @return Cycle count, negative before the first key.
 */
s32 FieldPackedQuaternionTrackBase::get_cycle_count() const
{
    return state.cycle_count;
}

/**
 * @brief Return the stored keyframe count.
 * @return Keyframe count.
 */
s16 FieldPackedQuaternionTrackBase::get_key_count() const
{
    return state.key_count;
}

s16 FieldPackedQuaternionTrackBase::get_key_capacity()
{
    return state.key_capacity;
}

/**
 * @brief Handle a vector set with a key; the base implementation ignores it.
 * @return Handler result.
 */
s32 FieldPackedQuaternionTrackBase::append_key_impl(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    return 0;
}

/**
 * @brief Append a vector keyframe.
 * @param value Keyframe value.
 * @param first Optional first auxiliary vector.
 * @param second Optional second auxiliary vector.
 * @param key Sort key.
 * @return Append status.
 */
s32 FieldPackedQuaternionTrackBase::append_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    return append_key_impl(value, first, second, key);
}

/**
 * @brief Handle an indexed vector set with a key; the base implementation ignores it.
 * @return Handler result.
 */
s32 FieldPackedQuaternionTrackBase::set_key_impl(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return 0;
}

/**
 * @brief Replace an indexed vector keyframe.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param first Optional first auxiliary vector.
 * @param second Optional second auxiliary vector.
 * @return Replacement status.
 */
s32 FieldPackedQuaternionTrackBase::set_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return set_key_impl(index, key, value, first, second);
}

/**
 * @brief Handle an indexed vector set with a key; the base implementation ignores it.
 * @return Handler result.
 */
s32 FieldPackedQuaternionTrackBase::insert_key_impl(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return 0;
}

/**
 * @brief Insert an indexed vector keyframe.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param first Optional first auxiliary vector.
 * @param second Optional second auxiliary vector.
 * @return Insertion status.
 */
s32 FieldPackedQuaternionTrackBase::insert_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return insert_key_impl(index, key, value, first, second);
}

/** @brief Handle a vector set with a key; the base implementation ignores it. */
void FieldPackedQuaternionTrackBase::add_key_impl(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
}

/**
 * @brief Add a vector keyframe through the track implementation.
 * @param value Keyframe value.
 * @param first Optional first auxiliary vector.
 * @param second Optional second auxiliary vector.
 * @param key Sort key.
 */
void FieldPackedQuaternionTrackBase::add_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    add_key_impl(value, first, second, key);
}

/**
 * @brief Test whether the track contains the supplied key.
 * @param key Key to find.
 * @return One when the key exists, otherwise zero.
 */
s32 FieldPackedQuaternionTrackBase::has_key_at(float key) const
{
    s16 count = state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == track_entry_key(this, index))
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Return the zero vector.
 * @return Zero vector.
 */
FieldVec4A FieldPackedQuaternionTrackBase::get_zero_value() const
{
    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Return the span between the first and last keys.
 * @return Last key minus first key, or zero with fewer than two entries.
 */
float FieldPackedQuaternionTrackBase::get_span() const
{
    if (state.key_count < 2)
    {
        return 0.0f;
    }

    return track_entry_key(this, state.key_count - 1) - track_entry_key(this, 0);
}

/**
 * @brief Read the result pointer back after the copy, as the game does.
 * @param out Result pointer.
 */
static inline void reread_result(FieldVec4A*& out)
{
    // TODO: The game reads the result pointer back through its address after the copy and never uses it. Every
    // non-volatile form I tried gets optimised away, so I'm not sure yet what the original wrote here.
    FieldVec4A* volatile* slot = &out;
    (void)*slot;
}

/**
 * @brief FieldPackedQuaternionTrackBase's field_packed_track_find_value slot: return the value of the keyframe with the supplied key.
 * @param out Receives the keyframe value, or zero when the key is absent.
 * @param track Track to search.
 * @param key Key to find.
 */
void field_packed_track_find_value(FieldVec4A* out, const FieldPackedQuaternionTrackBase* track, float key)
{
    s32 index;

    for (index = 0; index < track->state.key_count; index++)
    {
        const FieldPackedQuaternionKey* entry = static_cast<const FieldPackedQuaternionKey*>(track->keys) + index;

        if (key == entry->key)
        {
            FieldVec4A value;
            vu0_decode_short_quaternion(entry);
            vu0_store_decoded_quaternion(&value);
            *out = value;
            reread_result(out);
            return;
        }
    }

    FieldVec4A* result = out;
    result->x = 0.0f;
    result->y = 0.0f;
    result->z = 0.0f;
    result->w = 0.0f;
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated vector.
 */
void FieldPackedQuaternionTrackBase::evaluate_to(float key, FieldVec4B* output) const
{
    *output = evaluate(key);
}

/**
 * @brief Wrap a key into the stored key range.
 * @param key Key to wrap.
 * @return The key less a whole number of key spans.
 */
float FieldPackedQuaternionTrackBase::wrap_key(float key) const
{
    float first = track_entry_key(this, 0);
    float range = track_entry_key(this, state.key_count - 1) - first;
    float position = (key - first) / range;
    s32 spans;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    spans = (s32)position;

    if (spans != 0)
    {
        return key - spans * range;
    }

    return key;
}

void* FieldPackedQuaternionTrackBase::get_keys()
{
    return keys;
}

/**
 * @brief Wrap a key into the stored key range.
 * @param key Key to wrap.
 * @return The key less a whole number of key spans.
 */
float FieldFloatQuaternionTrackBase::wrap_key(float key) const
{
    float first = track_entry(this, 0)->key;
    float range = track_entry(this, state.key_count - 1)->key - first;
    float position = (key - first) / range;
    s32 spans;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    spans = (s32)position;

    if (spans != 0)
    {
        return key - spans * range;
    }

    return key;
}

/**
 * @brief Return the value of the first keyframe at exactly a key.
 * @param key Key to find.
 * @return Keyframe value, or a zero vector when no key matches.
 */
FieldVec4A FieldFloatQuaternionTrackBase::find_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == static_cast<const FieldFloatQuaternionKey*>(keys)[index].key)
        {
            const FieldFloatQuaternionKey* entry = static_cast<const FieldFloatQuaternionKey*>(keys) + index;
            return *reinterpret_cast<const FieldVec4A*>(&entry->value);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Return the span between the first and last keys.
 * @return Last key minus first key, or zero with fewer than two entries.
 */
float FieldFloatQuaternionTrackBase::get_span() const
{
    if (state.key_count < 2)
    {
        return 0.0f;
    }

    return track_entry(this, state.key_count - 1)->key - track_entry(this, 0)->key;
}

/**
 * @brief Test whether the track contains the supplied key.
 * @param key Key to find.
 * @return One when the key exists, otherwise zero.
 */
s32 FieldFloatQuaternionTrackBase::has_key_at(float key) const
{
    s16 count = state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == track_entry(this, index)->key)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Bind an external keyframe array.
 * @param count Keyframe count.
 * @param entries External keyframe storage.
 */
void FieldFloatQuaternionTrackBase::attach_keys(s32 count, void* entries)
{
    state.external_keys = 1;
    keys = entries;
    state.key_capacity = count;
    state.key_count = count;
    state.span = track_entry(this, count - 1)->key - track_entry(this, 0)->key;
}

FieldFloatQuaternionKey::FieldFloatQuaternionKey()
{
}

FieldQuaternionCurveKey::FieldQuaternionCurveKey()
{
}
