#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "clamp.h"
#include "vu0.h"
#include "overlays/1067-00/curve_tracks.h"

extern FieldTrackPool<FieldPooledHermiteVectorTrack>* g_vector_curve_track_pool;
extern FieldTrackPool<FieldPooledVectorTrack>* g_vector_track_pool;

void field_hermite_vector_track_pool_free(FieldTrackPool<FieldPooledHermiteVectorTrack>* pool, FieldPooledHermiteVectorTrack* track);

void field_vector_track_pool_free(FieldTrackPool<FieldPooledVectorTrack>* pool, FieldPooledVectorTrack* track);

/** Partial receiver with a float at offset 0x4C. */
struct FieldScalarTrackRate
{
    u8 pad[0x4C];
    float value;
};

#include "overlays/lib/vector_inlines.h"

/** 32-byte keyframe of FieldQuaternionTrackBase: a key and a value at offset 0x10. */
struct FieldQuaternionKey
{
    /** @brief Leave the keyframe uninitialized. */
    FieldQuaternionKey();

    float key;
    FieldVec4B value;
};

/** Partial 48-byte keyframe of FieldWideKeyTrackBase with its key first. */
struct FieldWideKey
{
    /** @brief Leave the keyframe uninitialized. */
    FieldWideKey();

    float key;
    u8 unk04[0xC];
    FieldVec4B value;
    u8 unk20[0x10];
};

/** Partial 32-byte keyframe of FieldKeyFirstTrackBase with its key first. */
struct FieldKeyFirstKey
{
    /** @brief Leave the keyframe uninitialized. */
    FieldKeyFirstKey();

    float key;
    u8 unk04[0xC];
    FieldVec4B value;
};

/** 8-byte packed keyframe of FieldPackedTrackBase: three halfword values and a halfword key. */
struct FieldPackedKey
{
    /**
     * @brief Copy the values and key.
     * @param entry Entry to copy.
     * @return This entry.
     */
    FieldPackedKey& operator=(const FieldPackedKey& entry)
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
 * @param object Sequence receiver.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldHermiteVectorKey* entry_1595D0(const FieldSequenceState40* object, s32 index)
{
    return &static_cast<const FieldHermiteVectorKey*>(object->keys)[index];
}

/**
 * @brief Return a FieldVectorTrackBase keyframe.
 * @param object Sequence receiver.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldVectorKey* entry_159780(const FieldSequenceState20* object, s32 index)
{
    return &static_cast<const FieldVectorKey*>(object->keys)[index];
}

/**
 * @brief Return a FieldQuaternionTrackBase keyframe.
 * @param object Sequence receiver.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldQuaternionKey* entry_159810(const FieldSequenceState30* object, s32 index)
{
    return &static_cast<const FieldQuaternionKey*>(object->keys)[index];
}

/**
 * @brief Return a FieldWideKeyTrackBase keyframe.
 * @param object Sequence receiver.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldWideKey* entry_1598A0(const FieldSequenceState40* object, s32 index)
{
    return &static_cast<const FieldWideKey*>(object->keys)[index];
}

/**
 * @brief Return a FieldKeyFirstTrackBase keyframe.
 * @param object Sequence receiver.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldKeyFirstKey* entry_159660(const FieldSequenceState30* object, s32 index)
{
    return &static_cast<const FieldKeyFirstKey*>(object->keys)[index];
}

/**
 * @brief Return a FieldPackedTrackBase keyframe.
 * @param object Sequence receiver.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldPackedKey* entry_159540(const FieldSequenceState10* object, s32 index)
{
    return &static_cast<const FieldPackedKey*>(object->keys)[index];
}

/**
 * @brief Return a FieldPackedTrackBase keyframe's key.
 * @param object Sequence receiver.
 * @param index Entry index.
 * @return Key as a float.
 */
static inline float key_159540(const FieldSequenceState10* object, s32 index)
{
    return entry_159540(object, index)->key;
}

/**
 * @brief Return a FieldScalarTrackBase keyframe.
 * @param object Sequence receiver.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldScalarKey* entry_1596F0(const FieldSequenceState10* object, s32 index)
{
    return &static_cast<const FieldScalarKey*>(object->keys)[index];
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_scalar_track_pool_init(FieldTrackPool<FieldPooledScalarTrack>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (0) FieldPooledScalarTrack[count];

    if (pool->items == 0)
    {
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = true;
    }

    if (!pool->external)
    {
        delete[] pool->used;
    }

    pool->capacity = count;
    pool->words = (u32)(count + 63) >> 6;
    pool->used = new (0) u64[pool->words];
    pool->external = false;
    pool->count = count;
    pool->search_index = 0;
    words = pool->words;

    for (word = 0; word < words; word++)
    {
        pool->used[word] = 0;
    }

    return 1;
}

FieldPooledScalarTrack::~FieldPooledScalarTrack()
{
}

/** @brief Construct the track. */
FieldPooledScalarTrack::FieldPooledScalarTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_scalar_track_pool_clear(FieldTrackPool<FieldPooledScalarTrack>* pool)
{
    s32 count = pool->count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = false;
    }

    delete[] pool->items;

    if (!pool->external)
    {
        delete[] pool->used;
        pool->used = 0;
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
s32 field_vector_track_pool_init(FieldTrackPool<FieldPooledVectorTrack>* pool, s32 count)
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

    if (!pool->external)
    {
        delete[] pool->used;
    }

    pool->capacity = count;
    pool->words = (u32)(count + 63) >> 6;
    pool->used = new (0) u64[pool->words];
    pool->external = false;
    pool->count = count;
    pool->search_index = 0;
    words = pool->words;

    for (word = 0; word < words; word++)
    {
        pool->used[word] = 0;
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
void field_vector_track_pool_clear(FieldTrackPool<FieldPooledVectorTrack>* pool)
{
    s32 count = pool->count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = false;
    }

    delete[] pool->items;

    if (!pool->external)
    {
        delete[] pool->used;
        pool->used = 0;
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
s32 field_quaternion_track_pool_init(FieldTrackPool<FieldPooledQuaternionTrack>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (0) FieldPooledQuaternionTrack[count];

    if (pool->items == 0)
    {
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = true;
    }

    if (!pool->external)
    {
        delete[] pool->used;
    }

    pool->capacity = count;
    pool->words = (u32)(count + 63) >> 6;
    pool->used = new (0) u64[pool->words];
    pool->external = false;
    pool->count = count;
    pool->search_index = 0;
    words = pool->words;

    for (word = 0; word < words; word++)
    {
        pool->used[word] = 0;
    }

    return 1;
}

FieldPooledQuaternionTrack::~FieldPooledQuaternionTrack()
{
}

/** @brief Construct the track. */
FieldPooledQuaternionTrack::FieldPooledQuaternionTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_quaternion_track_pool_clear(FieldTrackPool<FieldPooledQuaternionTrack>* pool)
{
    s32 count = pool->count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = false;
    }

    delete[] pool->items;

    if (!pool->external)
    {
        delete[] pool->used;
        pool->used = 0;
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
s32 field_hermite_track_pool_init(FieldTrackPool<FieldPooledHermiteTrack>* pool, s32 count)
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

    if (!pool->external)
    {
        delete[] pool->used;
    }

    pool->capacity = count;
    pool->words = (u32)(count + 63) >> 6;
    pool->used = new (0) u64[pool->words];
    pool->external = false;
    pool->count = count;
    pool->search_index = 0;
    words = pool->words;

    for (word = 0; word < words; word++)
    {
        pool->used[word] = 0;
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
void field_hermite_track_pool_clear(FieldTrackPool<FieldPooledHermiteTrack>* pool)
{
    s32 count = pool->count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        pool->items[index].pooled = false;
    }

    delete[] pool->items;

    if (!pool->external)
    {
        delete[] pool->used;
        pool->used = 0;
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
s32 field_hermite_vector_track_pool_init(FieldTrackPool<FieldPooledHermiteVectorTrack>* pool, s32 count)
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

    if (!pool->external)
    {
        delete[] pool->used;
    }

    pool->capacity = count;
    pool->words = (u32)(count + 63) >> 6;
    pool->used = new (0) u64[pool->words];
    pool->external = false;
    pool->count = count;
    pool->search_index = 0;
    words = pool->words;

    for (word = 0; word < words; word++)
    {
        pool->used[word] = 0;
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
void field_hermite_vector_track_pool_clear(FieldTrackPool<FieldPooledHermiteVectorTrack>* pool)
{
    s32 count = pool->count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = false;
    }

    delete[] pool->items;

    if (!pool->external)
    {
        delete[] pool->used;
        pool->used = 0;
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
s32 field_key_first_track_pool_init(FieldTrackPool<FieldPooledKeyFirstTrack>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (0) FieldPooledKeyFirstTrack[count];

    if (pool->items == 0)
    {
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = true;
    }

    if (!pool->external)
    {
        delete[] pool->used;
    }

    pool->capacity = count;
    pool->words = (u32)(count + 63) >> 6;
    pool->used = new (0) u64[pool->words];
    pool->external = false;
    pool->count = count;
    pool->search_index = 0;
    words = pool->words;

    for (word = 0; word < words; word++)
    {
        pool->used[word] = 0;
    }

    return 1;
}

FieldPooledKeyFirstTrack::~FieldPooledKeyFirstTrack()
{
}

FieldPooledKeyFirstTrack::FieldPooledKeyFirstTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_key_first_track_pool_clear(FieldTrackPool<FieldPooledKeyFirstTrack>* pool)
{
    s32 count = pool->count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = false;
    }

    delete[] pool->items;

    if (!pool->external)
    {
        delete[] pool->used;
        pool->used = 0;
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
s32 field_wide_key_track_pool_init(FieldTrackPool<FieldPooledWideKeyTrack>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (0) FieldPooledWideKeyTrack[count];

    if (pool->items == 0)
    {
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = true;
    }

    if (!pool->external)
    {
        delete[] pool->used;
    }

    pool->capacity = count;
    pool->words = (u32)(count + 63) >> 6;
    pool->used = new (0) u64[pool->words];
    pool->external = false;
    pool->count = count;
    pool->search_index = 0;
    words = pool->words;

    for (word = 0; word < words; word++)
    {
        pool->used[word] = 0;
    }

    return 1;
}

FieldPooledWideKeyTrack::~FieldPooledWideKeyTrack()
{
}

FieldPooledWideKeyTrack::FieldPooledWideKeyTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_wide_key_track_pool_clear(FieldTrackPool<FieldPooledWideKeyTrack>* pool)
{
    s32 count = pool->count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = false;
    }

    delete[] pool->items;

    if (!pool->external)
    {
        delete[] pool->used;
        pool->used = 0;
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
s32 field_packed_track_pool_init(FieldTrackPool<FieldPooledPackedTrack>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (0) FieldPooledPackedTrack[count];

    if (pool->items == 0)
    {
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = true;
    }

    if (!pool->external)
    {
        delete[] pool->used;
    }

    pool->capacity = count;
    pool->words = (u32)(count + 63) >> 6;
    pool->used = new (0) u64[pool->words];
    pool->external = false;
    pool->count = count;
    pool->search_index = 0;
    words = pool->words;

    for (word = 0; word < words; word++)
    {
        pool->used[word] = 0;
    }

    return 1;
}

FieldPooledPackedTrack::~FieldPooledPackedTrack()
{
}

FieldPooledPackedTrack::FieldPooledPackedTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_packed_track_pool_clear(FieldTrackPool<FieldPooledPackedTrack>* pool)
{
    s32 count = pool->count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = false;
    }

    delete[] pool->items;

    if (!pool->external)
    {
        delete[] pool->used;
        pool->used = 0;
    }

    pool->items = 0;
    pool->count = 0;
}

/**
 * @brief Evaluate the segment at a key.
 * @param key Evaluation key.
 * @return Evaluated vector.
 */
FieldVec4B FieldHermiteVectorEvaluator::evaluate_segment(float key)
{
    return func_4B1640(this, key);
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
    field_hermite_vector_track_free_keys();
    field_hermite_vector_track_pool_free(g_vector_curve_track_pool, this);
}

float FieldHermiteEvaluator::evaluate_segment(float key)
{
    return func_4B16C0(this, key);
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
    field_vector_track_free_keys();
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
        history.add_sample(first->w, reinterpret_cast<const FieldVec4A*>(first));
        s32 last = state.key_count - 1;
        s32 upper_index = upper;

        if (upper_index == last && ((!(key < static_cast<FieldVectorKey*>(keys)[0].value.w) && state.after_mode == LIB_TRACK_END_CYCLE_TO_FIRST) ||
            (key < static_cast<FieldVectorKey*>(keys)[0].value.w && state.before_mode == LIB_TRACK_END_CYCLE_TO_FIRST)))
        {
            FieldVectorKey* entries = static_cast<FieldVectorKey*>(keys);
            FieldVectorKey* second = entries + upper_index;
            history.add_sample(second->value.w, reinterpret_cast<const FieldVec4A*>(&entries[0].value));
        }
        else if (lower < upper_index)
        {
            FieldVectorKey* second = static_cast<FieldVectorKey*>(keys) + upper_index;
            history.add_sample(second->value.w, reinterpret_cast<const FieldVec4A*>(&second->value));
        }
        else
        {
            FieldVectorKey* second = static_cast<FieldVectorKey*>(keys) + last;
            history.add_sample(second->value.w, reinterpret_cast<const FieldVec4A*>(&static_cast<FieldVectorKey*>(keys)[upper_index].value));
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

void FieldVectorTrackRate::field_vector_track_get_rate(FieldVec4B* output)
{
    *output = rate;
}

void FieldScalarTrack::reset()
{
    last_value = 0;
    FieldScalarTrackBase::reset();
}

void FieldScalarTrackSamples::field_scalar_track_get_total_change(float* output)
{
    float* values = this->values;

    if (values != 0)
    {
        *output = values[2 * index - 1] - values[1];
    }
}

void field_scalar_track_get_rate(const FieldScalarTrackRate* object, float* output)
{
    *output = object->value;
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
void FieldVectorHistory::add_sample(float key, const FieldVec4A* value)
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

FieldScalarHistory::FieldScalarHistory()
{
    unk00 = 0;
}

s32 FieldStoredVectorTrack::append_key_impl(const FieldVec4A* value, float key)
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

s32 FieldStoredVectorTrack::set_key_impl(s32 index, float key, const FieldVec4A* value)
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

s32 FieldStoredVectorTrack::read_key(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const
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

void FieldHermiteVectorTrackRate::field_hermite_vector_track_get_rate(FieldVec4B* output)
{
    *output = rate;
}

/**
 * @brief Return the difference between the endpoint vectors.
 * @param output Receives the difference; unchanged when there are no entries.
 */
void FieldSequenceState40::field_hermite_vector_track_get_total_change(FieldVec4B* output) const
{
    if (keys != 0)
    {
        *output = sequence_difference(entry_1595D0(this, state.key_count - 1)->value, entry_1595D0(this, 0)->value);
    }
}

FieldHermiteVectorSegment::FieldHermiteVectorSegment()
{
}

FieldHermiteSegment::FieldHermiteSegment()
{
}

FieldQuaternionHistoryState::FieldQuaternionHistoryState()
{
    clear_samples();
}

void FieldQuaternionHistoryState::clear_samples()
{
    sample_count = 0;
    next_index = 0;
    unk14 = 0;
    unk18 = 0;
}

FieldVectorHistoryState::FieldVectorHistoryState()
{
    clear_samples();
}

void FieldVectorHistoryState::clear_samples()
{
    sample_count = 0;
    next_index = 0;
    unk14 = 0;
    unk18 = 0;
}

FieldScalarHistoryState::FieldScalarHistoryState()
{
    clear_samples();
}

void FieldScalarHistoryState::clear_samples()
{
    sample_count = 0;
    next_index = 0;
    unk08 = 0;
    unk0c = 0;
}

FieldWideKeyTrackBase::~FieldWideKeyTrackBase()
{
    field_wide_key_track_free_keys();
}

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldWideKeyTrackBase::field_wide_key_track_free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldWideKey*>(keys);
    }

    keys = 0;
}

/** @brief Release the track storage. */
FieldQuaternionTrackBase::~FieldQuaternionTrackBase()
{
    // TODO: the key release lives in another unit and is typed for Lib's slerp track, which this class mirrors.
    free_channel_keys(reinterpret_cast<LibClass173180*>(this));
}

void FieldQuaternionTrackBase::set_before_mode(s32 mode)
{
    state.before_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

void FieldQuaternionTrackBase::set_after_mode(s32 mode)
{
    state.after_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

s32 FieldSequenceState30::field_quaternion_track_get_cycle_count()
{
    return state.cycle_count;
}

s16 FieldSequenceState30::field_quaternion_track_get_key_count()
{
    return state.key_count;
}

void FieldResetWords00::field_quaternion_track_get_zero_value()
{
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    words[3] = 0;
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated vector.
 */
void FieldQuaternionTrackBase::evaluate_to(float key, FieldVec4B* output) const
{
    *output = evaluate(key);
}

void* FieldSequenceState30::field_quaternion_track_get_keys()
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
    field_vector_track_free_keys();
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
void FieldSequenceState20::field_vector_track_attach_keys(s32 count, void* entries)
{
    state.external_keys = 1;
    keys = entries;
    state.key_capacity = count;
    state.key_count = count;
    state.span = entry_159780(this, count - 1)->value.w - entry_159780(this, 0)->value.w;
}

void FieldSequenceState20::field_vector_track_set_before_mode(u8 mode)
{
    state.before_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

void FieldSequenceState20::field_vector_track_set_after_mode(u8 mode)
{
    state.after_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

s32 FieldSequenceState20::field_vector_track_get_cycle_count()
{
    return state.cycle_count;
}

s16 FieldSequenceState20::field_vector_track_get_key_count()
{
    return state.key_count;
}

s16 FieldSequenceState20::field_vector_track_get_key_capacity()
{
    return state.key_capacity;
}

/**
 * @brief Test whether the track contains the supplied key.
 * @param key Key to find.
 * @return One when the key exists, otherwise zero.
 */
s32 FieldSequenceState20::field_vector_track_has_key_at(float key) const
{
    s16 count = state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == entry_159780(this, index)->value.w)
        {
            return 1;
        }
    }

    return 0;
}

void FieldResetWords00::field_vector_track_get_zero_value()
{
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    words[3] = 0;
}

/**
 * @brief Return the span between the first and last keys.
 * @return Last key minus first key, or zero with fewer than two entries.
 */
float FieldSequenceState20::field_vector_track_get_span() const
{
    if (state.key_count < 2)
    {
        return 0.0f;
    }

    return entry_159780(this, state.key_count - 1)->value.w - entry_159780(this, 0)->value.w;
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
float FieldSequenceState20::field_vector_track_wrap_key(float key) const
{
    float first = entry_159780(this, 0)->value.w;
    float range = entry_159780(this, state.key_count - 1)->value.w - first;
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

void* FieldSequenceState20::field_vector_track_get_keys()
{
    return keys;
}

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldVectorTrackBase::field_vector_track_free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldVectorKey*>(keys);
    }

    keys = 0;
}

FieldScalarTrackBase::~FieldScalarTrackBase()
{
    field_scalar_track_free_keys();
}

void FieldScalarTrackBase::reset()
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
void FieldSequenceState10::field_scalar_track_allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldScalarKey*>(keys);
    keys = new (0) FieldScalarKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
    }
}

void FieldSequenceState10::field_scalar_track_set_before_mode(u8 mode)
{
    state.before_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

void FieldSequenceState10::field_scalar_track_set_after_mode(u8 mode)
{
    state.after_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

s32 FieldSequenceState10::field_scalar_track_get_cycle_count()
{
    return state.cycle_count;
}

s16 FieldSequenceState10::field_scalar_track_get_key_count()
{
    return state.key_count;
}

s16 FieldSequenceState10::field_scalar_track_get_key_capacity()
{
    return state.key_capacity;
}

float FieldSequenceState10::field_scalar_track_get_zero_value()
{
    return 0.0f;
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated value.
 */
void FieldScalarTrackBase::evaluate_to(float key, float* output)
{
    *output = evaluate(key);
}

void* FieldSequenceState10::field_scalar_track_get_keys()
{
    return keys;
}

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldScalarTrackBase::field_scalar_track_free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldScalarKey*>(keys);
    }

    keys = 0;
}

FieldKeyFirstTrackBase::~FieldKeyFirstTrackBase()
{
    field_key_first_track_free_keys();
}

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldKeyFirstTrackBase::field_key_first_track_free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldKeyFirstKey*>(keys);
    }

    keys = 0;
}

FieldHermiteVectorTrackBase::~FieldHermiteVectorTrackBase()
{
    field_hermite_vector_track_free_keys();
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
void FieldSequenceState40::field_hermite_vector_track_attach_keys(s32 count, void* entries)
{
    state.external_keys = 1;
    keys = entries;
    state.key_capacity = count;
    state.key_count = count;
    state.span = entry_1595D0(this, count - 1)->value.w - entry_1595D0(this, 0)->value.w;
}

void FieldSequenceState40::field_hermite_vector_track_set_before_mode(u8 mode)
{
    state.before_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

void FieldSequenceState40::field_hermite_vector_track_set_after_mode(u8 mode)
{
    state.after_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

s32 FieldSequenceState40::field_hermite_vector_track_get_cycle_count()
{
    return state.cycle_count;
}

s16 FieldSequenceState40::field_hermite_vector_track_get_key_count()
{
    return state.key_count;
}

s16 FieldSequenceState40::field_hermite_vector_track_get_key_capacity()
{
    return state.key_capacity;
}

s32 field_hermite_vector_track_append_key_impl(void* object)
{
    return 0;
}

s32 field_hermite_vector_track_set_key_impl(void* object)
{
    return 0;
}

s32 field_hermite_vector_track_insert_key_impl(void* object)
{
    return 0;
}

void field_hermite_vector_track_add_key_impl(void* object)
{
}

/**
 * @brief Test whether the track contains the supplied key.
 * @param key Key to find.
 * @return One when the key exists, otherwise zero.
 */
s32 FieldSequenceState40::field_hermite_vector_track_has_key_at(float key) const
{
    s16 count = state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == entry_1595D0(this, index)->value.w)
        {
            return 1;
        }
    }

    return 0;
}

void FieldResetWords00::field_hermite_vector_track_get_zero_value()
{
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    words[3] = 0;
}

/**
 * @brief Return the span between the first and last keys.
 * @return Last key minus first key, or zero with fewer than two entries.
 */
float FieldSequenceState40::field_hermite_vector_track_get_span() const
{
    if (state.key_count < 2)
    {
        return 0.0f;
    }

    return entry_1595D0(this, state.key_count - 1)->value.w - entry_1595D0(this, 0)->value.w;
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
float FieldSequenceState40::field_hermite_vector_track_wrap_key(float key) const
{
    float first = entry_1595D0(this, 0)->value.w;
    float range = entry_1595D0(this, state.key_count - 1)->value.w - first;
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

void* FieldSequenceState40::field_hermite_vector_track_get_keys()
{
    return keys;
}

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldHermiteVectorTrackBase::field_hermite_vector_track_free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldHermiteVectorKey*>(keys);
    }

    keys = 0;
}

FieldPackedTrackBase::~FieldPackedTrackBase()
{
    field_packed_track_free_keys();
}

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldPackedTrackBase::field_packed_track_free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldPackedKey*>(keys);
    }

    keys = 0;
}

/**
 * @brief Mark a track's pool slot as free.
 * @param pool Pool that owns the track.
 * @param track Track to release.
 */
void field_vector_track_pool_free(FieldTrackPool<FieldPooledVectorTrack>* pool, FieldPooledVectorTrack* track)
{
    u32 index = ((u32)track - (u32)pool->items) / ((u32)&pool->items[1] - (u32)pool->items);
    pool->used[index >> 6] &= ~((u64)1 << (index & 0x3F));
}

/**
 * @brief Mark a track's pool slot as free.
 * @param pool Pool that owns the track.
 * @param track Track to release.
 */
void field_hermite_vector_track_pool_free(FieldTrackPool<FieldPooledHermiteVectorTrack>* pool, FieldPooledHermiteVectorTrack* track)
{
    u32 index = ((u32)track - (u32)pool->items) / ((u32)&pool->items[1] - (u32)pool->items);
    pool->used[index >> 6] &= ~((u64)1 << (index & 0x3F));
}

FieldPackedTrackBase::FieldPackedTrackBase()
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
void FieldSequenceState40::field_hermite_vector_track_allocate_keys(s32 count)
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

FieldKeyFirstTrackBase::FieldKeyFirstTrackBase()
{
    state.pooled = false;
    reset();
}

/**
 * @brief Wrap a key into the stored key range.
 * @param key Key to wrap.
 * @return The key less a whole number of key spans.
 */
float FieldSequenceState10::field_scalar_track_wrap_key(float key) const
{
    float first = entry_1596F0(this, 0)->key;
    float range = entry_1596F0(this, state.key_count - 1)->key - first;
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
float FieldScalarTrackBase::find_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == keys[index].key)
        {
            FieldScalarKey* entry = keys + index;
            return entry->value;
        }
    }

    return 0.0f;
}

/**
 * @brief Return the span between the first and last keys.
 * @return Last key minus first key, or zero with fewer than two entries.
 */
float FieldSequenceState10::field_scalar_track_get_span() const
{
    if (state.key_count < 2)
    {
        return 0.0f;
    }

    return entry_1596F0(this, state.key_count - 1)->key - entry_1596F0(this, 0)->key;
}

/**
 * @brief Test whether the track contains the supplied key.
 * @param key Key to find.
 * @return One when the key exists, otherwise zero.
 */
s32 FieldSequenceState10::field_scalar_track_has_key_at(float key) const
{
    s16 count = state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == entry_1596F0(this, index)->key)
        {
            return 1;
        }
    }

    return 0;
}

/** @brief Forward a keyframe with a key to slot 0x74. */
void FieldScalarTrackBase::field_scalar_track_add_key(const float* value, float key)
{
    add_key_impl(value, key);
}

void field_scalar_track_add_key_impl(void* object)
{
}

/** @brief Forward an indexed keyframe insertion to slot 0x70. */
s32 FieldScalarTrackBase::field_scalar_track_insert_key(s32 index, float key, const float* value)
{
    return insert_key_impl(index, key, value);
}

s32 field_scalar_track_insert_key_impl(void* object)
{
    return 0;
}

/** @brief Forward an indexed keyframe replacement to slot 0x6C. */
s32 FieldScalarTrackBase::field_scalar_track_set_key(s32 index, float key, const float* value)
{
    return set_key_impl(index, key, value);
}

s32 field_scalar_track_set_key_impl(void* object)
{
    return 0;
}

/** @brief Forward a keyframe with a key to slot 0x68. */
s32 FieldScalarTrackBase::field_scalar_track_append_key(const float* value, float key)
{
    return append_key_impl(value, key);
}

s32 field_scalar_track_append_key_impl(void* object)
{
    return 0;
}

/**
 * @brief Bind an external keyframe array.
 * @param count Keyframe count.
 * @param entries External keyframe storage.
 */
void FieldSequenceState10::field_scalar_track_attach_keys(s32 count, void* entries)
{
    state.external_keys = 1;
    keys = entries;
    state.key_capacity = count;
    state.key_count = count;
    state.span = entry_1596F0(this, count - 1)->key - entry_1596F0(this, 0)->key;
}

FieldScalarTrackBase::FieldScalarTrackBase()
{
    state.pooled = false;
    reset();
}

/** @brief Forward a vector set with a key to slot 0x74. */
void FieldVectorTrackBase::field_vector_track_add_key(const FieldVec4A* value, float key)
{
    add_key_impl(value, key);
}

void field_vector_track_add_key_impl(void* object)
{
}

/** @brief Forward an indexed vector insertion to slot 0x70. */
s32 FieldVectorTrackBase::field_vector_track_insert_key(s32 index, float key, const FieldVec4A* value)
{
    return insert_key_impl(index, key, value);
}

s32 field_vector_track_insert_key_impl(void* object)
{
    return 0;
}

/** @brief Forward an indexed vector replacement to slot 0x6C. */
s32 FieldVectorTrackBase::field_vector_track_set_key(s32 index, float key, const FieldVec4A* value)
{
    return set_key_impl(index, key, value);
}

s32 field_vector_track_set_key_impl(void* object)
{
    return 0;
}

/** @brief Forward a vector set with a key to slot 0x68. */
s32 FieldVectorTrackBase::field_vector_track_append_key(const FieldVec4A* value, float key)
{
    return append_key_impl(value, key);
}

s32 field_vector_track_append_key_impl(void* object)
{
    return 0;
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldSequenceState20::field_vector_track_allocate_keys(s32 count)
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
float FieldSequenceState30::field_quaternion_track_wrap_key(float key) const
{
    float first = entry_159810(this, 0)->key;
    float range = entry_159810(this, state.key_count - 1)->key - first;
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
FieldVec4A FieldQuaternionTrackBase::find_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == static_cast<const FieldQuaternionKey*>(keys)[index].key)
        {
            const FieldQuaternionKey* entry = static_cast<const FieldQuaternionKey*>(keys) + index;
            return *reinterpret_cast<const FieldVec4A*>(&entry->value);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Return the span between the first and last keys.
 * @return Last key minus first key, or zero with fewer than two entries.
 */
float FieldSequenceState30::field_quaternion_track_get_span() const
{
    if (state.key_count < 2)
    {
        return 0.0f;
    }

    return entry_159810(this, state.key_count - 1)->key - entry_159810(this, 0)->key;
}

/**
 * @brief Test whether the track contains the supplied key.
 * @param key Key to find.
 * @return One when the key exists, otherwise zero.
 */
s32 FieldSequenceState30::field_quaternion_track_has_key_at(float key) const
{
    s16 count = state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == entry_159810(this, index)->key)
        {
            return 1;
        }
    }

    return 0;
}

/** @brief Forward a vector set with a key to slot 0x74. */
void FieldQuaternionTrackBase::field_quaternion_track_add_key(const FieldVec4A* value, float key)
{
    add_key_impl(value, key);
}

void field_quaternion_track_add_key_impl(void* object)
{
}

/** @brief Forward an indexed vector insertion to slot 0x70. */
s32 FieldQuaternionTrackBase::field_quaternion_track_insert_key(s32 index, float key, const FieldVec4A* value)
{
    return insert_key_impl(index, key, value);
}

s32 field_quaternion_track_insert_key_impl(void* object)
{
    return 0;
}

/** @brief Forward an indexed vector replacement to slot 0x6C. */
s32 FieldQuaternionTrackBase::field_quaternion_track_set_key(s32 index, float key, const FieldVec4A* value)
{
    return set_key_impl(index, key, value);
}

s32 field_quaternion_track_set_key_impl(void* object)
{
    return 0;
}

/** @brief Forward a vector set with a key to slot 0x68. */
s32 FieldQuaternionTrackBase::field_quaternion_track_append_key(const FieldVec4A* value, float key)
{
    return append_key_impl(value, key);
}

s32 field_quaternion_track_append_key_impl(void* object)
{
    return 0;
}

/**
 * @brief Bind an external keyframe array.
 * @param count Keyframe count.
 * @param entries External keyframe storage.
 */
void FieldSequenceState30::field_quaternion_track_attach_keys(s32 count, void* entries)
{
    state.external_keys = 1;
    keys = entries;
    state.key_capacity = count;
    state.key_count = count;
    state.span = entry_159810(this, count - 1)->key - entry_159810(this, 0)->key;
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldSequenceState30::field_quaternion_track_allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldQuaternionKey*>(keys);
    keys = new (0) FieldQuaternionKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
    }
}

FieldQuaternionKey::FieldQuaternionKey()
{
}

FieldQuaternionTrackBase::FieldQuaternionTrackBase()
{
    state.pooled = false;
    reset();
}

FieldWideKeyTrackBase::FieldWideKeyTrackBase()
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

void FieldStoredScalarTrack::add_key_impl(const float* value, float key)
{
    set_before_mode(6);
    single_key.value = *value;
    single_key.key = key;
}

s32 FieldStoredScalarTrack::read_key(s32 index, float* key, float* value, float* first, float* second) const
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
        const FieldScalarKey* entries = keys;
        *value = entries[index].value;
    }

    return 1;
}

s32 FieldStoredScalarTrack::insert_key_impl(s32 index, float key, const float* value)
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

    FieldScalarKey* entries = keys;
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

s32 FieldStoredScalarTrack::set_key_impl(s32 index, float key, const float* value)
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    FieldScalarKey* entries = keys;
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

s32 FieldStoredScalarTrack::append_key_impl(const float* value, float key)
{
    if (keys == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    FieldScalarKey* entries = keys;
    entries[state.key_count].value = *value;
    keys[state.key_count].key = key;
    state.span = key - keys[0].key;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

void FieldStoredVectorTrack::add_key_impl(const FieldVec4A* value, float key)
{
    set_before_mode(6);
    single_key = *value;
    single_key.w = key;
}

s32 FieldStoredVectorTrack::insert_key_impl(s32 index, float key, const FieldVec4A* value)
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

void FieldStoredQuaternionTrack::add_key_impl(const FieldVec4A* value, float key)
{
    set_before_mode(6);
    single_value = *value;
    single_key = key;
}

s32 FieldStoredQuaternionTrack::read_key(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const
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
        *key = static_cast<const FieldQuaternionKey*>(keys)[index].key;
    }

    if (value)
    {
        *value = static_cast<const FieldQuaternionKey*>(keys)[index].value;
    }

    return 1;
}

s32 FieldStoredQuaternionTrack::insert_key_impl(s32 index, float key, const FieldVec4A* value)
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
        static_cast<FieldQuaternionKey*>(keys)[i] = static_cast<FieldQuaternionKey*>(keys)[i - 1];
    }

    static_cast<FieldQuaternionKey*>(keys)[index].value = *value;
    static_cast<FieldQuaternionKey*>(keys)[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<FieldQuaternionKey*>(keys)[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

s32 FieldStoredQuaternionTrack::set_key_impl(s32 index, float key, const FieldVec4A* value)
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    static_cast<FieldQuaternionKey*>(keys)[index].value = *value;
    static_cast<FieldQuaternionKey*>(keys)[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<FieldQuaternionKey*>(keys)[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    return 1;
}

s32 FieldStoredQuaternionTrack::append_key_impl(const FieldVec4A* value, float key)
{
    if (keys == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    static_cast<FieldQuaternionKey*>(keys)[state.key_count].value = *value;
    static_cast<FieldQuaternionKey*>(keys)[state.key_count].key = key;
    state.span = key - static_cast<FieldQuaternionKey*>(keys)[0].key;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

void FieldScalarTrack::add_zero_key()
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
float FieldScalarTrack::evaluate(float key)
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
        FieldScalarKey* first = lower >= 0 ? keys + lower : &single_key;
        history.sample_count = 0;
        history.next_index = 0;
        history.unk08 = 0;
        history.unk0c = 0;
        history.push_sample(first->key, first->value);
        s32 last = state.key_count - 1;
        // Keep a separate index for the upper key to preserve register allocation.
        s32 upper_index = upper;

        if (upper_index == last && ((!(key < keys[0].key) && state.after_mode == LIB_TRACK_END_CYCLE_TO_FIRST) ||
            (key < keys[0].key && state.before_mode == LIB_TRACK_END_CYCLE_TO_FIRST)))
        {
            FieldScalarKey* entries = keys;
            history.push_sample(entries[upper_index].key, entries[0].value);
        }
        else if (lower < upper_index)
        {
            FieldScalarKey* second = keys + upper_index;
            history.push_sample(second->key, second->value);
        }
        else
        {
            history.push_sample(keys[last].key, keys[upper_index].value);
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

void FieldSequenceState10::field_packed_track_set_before_mode(u8 mode)
{
    state.before_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

void FieldKeyFirstTrackBase::set_before_mode(s32 mode)
{
    state.before_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

void FieldSequenceState40::field_wide_key_track_set_before_mode(u8 mode)
{
    state.before_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

/**
 * @brief Store a value and key in the two-entry history and count it, up to two.
 * @param key Key to store.
 * @param value Value to store.
 */
void FieldQuaternionHistory::add_sample(float key, const FieldVec4A* value)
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
void FieldScalarHistory::add_sample(const float* value, float key)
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

void FieldQuaternionHistoryState::func_002BAE60()
{
}

void FieldVectorHistoryState::func_002BAE70()
{
}

void FieldScalarHistoryState::func_002BAE80()
{
}

void FieldSequenceState40::field_wide_key_track_reset()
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
void FieldSequenceState40::field_wide_key_track_allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldWideKey*>(keys);
    keys = new (0) FieldWideKey[count];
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
void FieldSequenceState40::field_wide_key_track_attach_keys(s32 count, void* entries)
{
    state.external_keys = 1;
    keys = entries;
    state.key_capacity = count;
    state.key_count = count;
    state.span = entry_1598A0(this, count - 1)->key - entry_1598A0(this, 0)->key;
}

void FieldSequenceState40::field_wide_key_track_set_after_mode(u8 mode)
{
    state.after_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

s32 FieldSequenceState40::field_wide_key_track_get_cycle_count()
{
    return state.cycle_count;
}

s16 FieldSequenceState40::field_wide_key_track_get_key_count()
{
    return state.key_count;
}

s16 FieldSequenceState40::field_wide_key_track_get_key_capacity()
{
    return state.key_capacity;
}

s32 field_wide_key_track_append_key_impl(void* object)
{
    return 0;
}

/** @brief Forward a vector set with a key to slot 0x68. */
s32 FieldWideKeyTrackBase::field_wide_key_track_append_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    return append_key_impl(value, first, second, key);
}

s32 field_wide_key_track_set_key_impl(void* object)
{
    return 0;
}

/** @brief Forward an indexed vector replacement to slot 0x6C. */
s32 FieldWideKeyTrackBase::field_wide_key_track_set_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return set_key_impl(index, key, value, first, second);
}

s32 field_wide_key_track_insert_key_impl(void* object)
{
    return 0;
}

/** @brief Forward an indexed vector insertion to slot 0x70. */
s32 FieldWideKeyTrackBase::field_wide_key_track_insert_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return insert_key_impl(index, key, value, first, second);
}

void field_wide_key_track_add_key_impl(void* object)
{
}

/** @brief Forward a vector set with a key to slot 0x74. */
void FieldWideKeyTrackBase::field_wide_key_track_add_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    add_key_impl(value, first, second, key);
}

/**
 * @brief Test whether the track contains the supplied key.
 * @param key Key to find.
 * @return One when the key exists, otherwise zero.
 */
s32 FieldSequenceState40::field_wide_key_track_has_key_at(float key) const
{
    s16 count = state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == entry_1598A0(this, index)->key)
        {
            return 1;
        }
    }

    return 0;
}

void FieldResetWords00::field_wide_key_track_get_zero_value()
{
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    words[3] = 0;
}

/**
 * @brief Return the span between the first and last keys.
 * @return Last key minus first key, or zero with fewer than two entries.
 */
float FieldSequenceState40::field_wide_key_track_get_span() const
{
    if (state.key_count < 2)
    {
        return 0.0f;
    }

    return entry_1598A0(this, state.key_count - 1)->key - entry_1598A0(this, 0)->key;
}

/**
 * @brief Return the value of the first keyframe at exactly a key.
 * @param key Key to find.
 * @return Keyframe value, or a zero vector when no key matches.
 */
FieldVec4A FieldWideKeyTrackBase::find_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == static_cast<const FieldWideKey*>(keys)[index].key)
        {
            const FieldWideKey* entry = static_cast<const FieldWideKey*>(keys) + index;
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
void FieldWideKeyTrackBase::evaluate_to(float key, FieldVec4B* output) const
{
    *output = evaluate(key);
}

/**
 * @brief Wrap a key into the stored key range.
 * @param key Key to wrap.
 * @return The key less a whole number of key spans.
 */
float FieldSequenceState40::field_wide_key_track_wrap_key(float key) const
{
    float first = entry_1598A0(this, 0)->key;
    float range = entry_1598A0(this, state.key_count - 1)->key - first;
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

void* FieldSequenceState40::field_wide_key_track_get_keys()
{
    return keys;
}

/**
 * @brief Wrap a key into the key span and record how many spans it was past the first key.
 * @param key Key to wrap.
 * @return Wrapped key, reflected on odd cycles in ping-pong mode.
 */
float FieldScalarTrackBase::fold_key(float key)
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
            FieldScalarKey* last_entry = keys + last_index;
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
u8 FieldScalarTrackBase::find_segment(float key, s32* lower, s32* upper)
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

void field_key_first_track_reset(LibSlerpQuaternionTrackBase* object)
{
    object->key_array = 0;
    object->state.before_mode = LIB_TRACK_END_CYCLE;
    object->state.after_mode = LIB_TRACK_END_CYCLE;
    object->state.key_capacity = 0;
    object->state.key_count = 0;
    object->state.search_index = -1;
    object->state.cycle_count = 0;
    object->state.segment_lower = -1;
    object->state.segment_upper = -1;
    object->state.extends_segment = 0;
    object->state.external_keys = 0;
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldSequenceState30::field_key_first_track_allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldKeyFirstKey*>(keys);
    keys = new (0) FieldKeyFirstKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
    }
}

void FieldKeyFirstTrackBase::set_after_mode(s32 mode)
{
    state.after_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

s32 FieldSequenceState30::field_key_first_track_get_cycle_count()
{
    return state.cycle_count;
}

s16 FieldSequenceState30::field_key_first_track_get_key_count()
{
    return state.key_count;
}

s16 FieldSequenceState30::field_key_first_track_get_key_capacity()
{
    return state.key_capacity;
}

s32 field_key_first_track_append_key_impl(void* object)
{
    return 0;
}

/** @brief Forward a vector set with a key to slot 0x68. */
s32 FieldKeyFirstTrackBase::field_key_first_track_append_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    return append_key_impl(value, first, second, key);
}

s32 field_key_first_track_set_key_impl(void* object)
{
    return 0;
}

/** @brief Forward an indexed vector replacement to slot 0x6C. */
s32 FieldKeyFirstTrackBase::field_key_first_track_set_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return set_key_impl(index, key, value, first, second);
}

s32 field_key_first_track_insert_key_impl(void* object)
{
    return 0;
}

/** @brief Forward an indexed vector insertion to slot 0x70. */
s32 FieldKeyFirstTrackBase::field_key_first_track_insert_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return insert_key_impl(index, key, value, first, second);
}

void field_key_first_track_add_key_impl(void* object)
{
}

/** @brief Forward a vector set with a key to slot 0x74. */
void FieldKeyFirstTrackBase::field_key_first_track_add_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    add_key_impl(value, first, second, key);
}

void FieldResetWords00::field_key_first_track_get_zero_value()
{
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    words[3] = 0;
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated vector.
 */
void FieldKeyFirstTrackBase::evaluate_to(float key, FieldVec4B* output) const
{
    *output = evaluate(key);
}

void* FieldSequenceState30::field_key_first_track_get_keys()
{
    return keys;
}

/** @brief Forward a vector set with a key to slot 0x68. */
s32 FieldHermiteVectorTrackBase::field_hermite_vector_track_append_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    return append_key_impl(value, first, second, key);
}

/** @brief Forward an indexed vector set with a key to slot 0x6C. */
s32 FieldHermiteVectorTrackBase::field_hermite_vector_track_set_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first,
                                                                    const FieldVec4A* second)
{
    return set_key_impl(index, key, value, first, second);
}

/** @brief Forward an indexed vector set with a key to slot 0x70. */
s32 FieldHermiteVectorTrackBase::field_hermite_vector_track_insert_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first,
                                                                       const FieldVec4A* second)
{
    return insert_key_impl(index, key, value, first, second);
}

/** @brief Forward a vector set with a key to slot 0x74. */
void FieldHermiteVectorTrackBase::field_hermite_vector_track_add_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    add_key_impl(value, first, second, key);
}

void FieldSequenceState10::field_packed_track_reset()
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
void FieldSequenceState10::field_packed_track_allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldPackedKey*>(keys);
    keys = new (0) FieldPackedKey[count];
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
void FieldSequenceState10::field_packed_track_attach_keys(s32 count, void* entries)
{
    state.external_keys = 1;
    keys = entries;
    state.key_capacity = count;
    state.key_count = count;
    state.span = key_159540(this, count - 1) - key_159540(this, 0);
}

void FieldSequenceState10::field_packed_track_set_after_mode(u8 mode)
{
    state.after_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

s32 FieldSequenceState10::field_packed_track_get_cycle_count()
{
    return state.cycle_count;
}

s16 FieldSequenceState10::field_packed_track_get_key_count()
{
    return state.key_count;
}

s16 FieldSequenceState10::field_packed_track_get_key_capacity()
{
    return state.key_capacity;
}

s32 field_packed_track_append_key_impl(void* object)
{
    return 0;
}

/** @brief Forward a vector set with a key to slot 0x68. */
s32 FieldPackedTrackBase::field_packed_track_append_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    return append_key_impl(value, first, second, key);
}

s32 field_packed_track_set_key_impl(void* object)
{
    return 0;
}

/** @brief Forward an indexed vector replacement to slot 0x6C. */
s32 FieldPackedTrackBase::field_packed_track_set_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return set_key_impl(index, key, value, first, second);
}

s32 field_packed_track_insert_key_impl(void* object)
{
    return 0;
}

/** @brief Forward an indexed vector insertion to slot 0x70. */
s32 FieldPackedTrackBase::field_packed_track_insert_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return insert_key_impl(index, key, value, first, second);
}

void field_packed_track_add_key_impl(void* object)
{
}

/** @brief Forward a vector set with a key to slot 0x74. */
void FieldPackedTrackBase::field_packed_track_add_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    add_key_impl(value, first, second, key);
}

/**
 * @brief Test whether the track contains the supplied key.
 * @param key Key to find.
 * @return One when the key exists, otherwise zero.
 */
s32 FieldSequenceState10::field_packed_track_has_key_at(float key) const
{
    s16 count = state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == key_159540(this, index))
        {
            return 1;
        }
    }

    return 0;
}

void FieldResetWords00::field_packed_track_get_zero_value()
{
    words[0] = 0;
    words[1] = 0;
    words[2] = 0;
    words[3] = 0;
}

/**
 * @brief Return the span between the first and last keys.
 * @return Last key minus first key, or zero with fewer than two entries.
 */
float FieldSequenceState10::field_packed_track_get_span() const
{
    if (state.key_count < 2)
    {
        return 0.0f;
    }

    return key_159540(this, state.key_count - 1) - key_159540(this, 0);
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
 * @brief FieldPackedTrackBase's field_packed_track_find_value slot: return the value of the keyframe with the supplied key.
 * @param out Receives the keyframe value, or zero when the key is absent.
 * @param track Track to search.
 * @param key Key to find.
 */
void field_packed_track_find_value(FieldVec4A* out, const FieldPackedTrackBase* track, float key)
{
    s32 index;

    for (index = 0; index < track->state.key_count; index++)
    {
        const FieldPackedKey* entry = static_cast<const FieldPackedKey*>(track->keys) + index;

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
void FieldPackedTrackBase::evaluate_to(float key, FieldVec4B* output) const
{
    *output = evaluate(key);
}

/**
 * @brief Wrap a key into the stored key range.
 * @param key Key to wrap.
 * @return The key less a whole number of key spans.
 */
float FieldSequenceState10::field_packed_track_wrap_key(float key) const
{
    float first = key_159540(this, 0);
    float range = key_159540(this, state.key_count - 1) - first;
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

void* FieldSequenceState10::field_packed_track_get_keys()
{
    return keys;
}

/**
 * @brief Wrap a key into the stored key range.
 * @param key Key to wrap.
 * @return The key less a whole number of key spans.
 */
float FieldSequenceState30::field_key_first_track_wrap_key(float key) const
{
    float first = entry_159660(this, 0)->key;
    float range = entry_159660(this, state.key_count - 1)->key - first;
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
FieldVec4A FieldKeyFirstTrackBase::find_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == static_cast<const FieldKeyFirstKey*>(keys)[index].key)
        {
            const FieldKeyFirstKey* entry = static_cast<const FieldKeyFirstKey*>(keys) + index;
            return *reinterpret_cast<const FieldVec4A*>(&entry->value);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Return the span between the first and last keys.
 * @return Last key minus first key, or zero with fewer than two entries.
 */
float FieldSequenceState30::field_key_first_track_get_span() const
{
    if (state.key_count < 2)
    {
        return 0.0f;
    }

    return entry_159660(this, state.key_count - 1)->key - entry_159660(this, 0)->key;
}

/**
 * @brief Test whether the track contains the supplied key.
 * @param key Key to find.
 * @return One when the key exists, otherwise zero.
 */
s32 FieldSequenceState30::field_key_first_track_has_key_at(float key) const
{
    s16 count = state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == entry_159660(this, index)->key)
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
void FieldSequenceState30::field_key_first_track_attach_keys(s32 count, void* entries)
{
    state.external_keys = 1;
    keys = entries;
    state.key_capacity = count;
    state.key_count = count;
    state.span = entry_159660(this, count - 1)->key - entry_159660(this, 0)->key;
}

FieldKeyFirstKey::FieldKeyFirstKey()
{
}

FieldWideKey::FieldWideKey()
{
}
