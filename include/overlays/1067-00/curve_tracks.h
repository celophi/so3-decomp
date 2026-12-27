#ifndef SO3_OVERLAYS_1067_00_CURVE_TRACKS_H
#define SO3_OVERLAYS_1067_00_CURVE_TRACKS_H

#include "types.h"
#include "overlays/lib/tracks.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/vector_curve.h"

struct FieldVec4A;
struct FieldVec4B;
class LibTrackRoot;

/**
 * @brief Release a vector channel's owned entry array and clear its array pointer.
 * @param channel Vector channel.
 */
void free_channel_keys(LibTrackRoot* channel);

/**
 * FieldHermiteTrack allocated from g_float_curve_track_pool, with Lib's vtable D_177C70 (LibPooledFloatCurveTrack's).
 * Its other slots are Lib functions and aren't declared.
 */
class FieldPooledHermiteTrack : public FieldHermiteTrack
{
public:
    FieldPooledHermiteTrack();

    virtual ~FieldPooledHermiteTrack();

    /**
     * @brief Append a keyframe from plain floats.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param in_tangent Incoming tangent.
     * @param out_tangent Outgoing tangent.
     */
    virtual void append_float_curve_key(float key, float value, float in_tangent, float out_tangent);

    /** @brief Forget the keys and the cached segment: no keys, no search position and cycle zero. */
    void reset_cursor();
};

/** Base of the two-sample quaternion history, with vtable D_159950 in main data; its data comes before the vptr. */
class FieldQuaternionHistoryBase
{
public:
    FieldVec4B unk00;
    s16 sample_count;
    s16 next_index;
    u32 unk14;
    u32 unk18;

    /** @brief Construct the object with its state cleared. */
    FieldQuaternionHistoryBase();

    /** @brief Forget the stored samples. */
    void clear_samples();

    /** @brief Default handler that performs no work. */
    virtual void func_slot08();
};

/** Two-sample quaternion history with vtable D_1599C0 in main data; how it blends is left to the derived class. */
class FieldQuaternionHistory : public FieldQuaternionHistoryBase
{
public:
    /** @brief Construct the history with its state cleared. */
    FieldQuaternionHistory();

    /**
     * @brief Blend the two stored quaternions at a key.
     * @param key Evaluation key.
     * @return Blended quaternion.
     */
    virtual FieldVec4B sample(float key) = 0;

    /**
     * @brief Store a value and key in the two-entry history and count it, up to two.
     * @param key Key to store.
     * @param value Value to store.
     */
    virtual void push_sample(float key, const FieldVec4A* value);

    FieldVec4B values[2];
    float keys[2];
};

/** FieldQuaternionHistory that slerps, with Lib's vtable D_1781C0 (LibSlerpQuaternionHistory's). */
class FieldSlerpQuaternionHistory : public FieldQuaternionHistory
{
public:
    FieldSlerpQuaternionHistory()
    {
    }

    /** @brief Lib's empty slot 8 handler. */
    virtual void func_slot08();

    /**
     * @brief Slerp the two stored quaternions at a key.
     * @param key Evaluation key.
     * @return Interpolated quaternion.
     */
    virtual FieldVec4B sample(float key);

    /**
     * @brief Lib's copy of the history store.
     * @param key Key to store.
     * @param value Value to store.
     */
    virtual void push_sample(float key, const FieldVec4A* value);

    /**
     * @brief Slerp the two stored quaternions at a key and report the blend.
     * @param key Evaluation key.
     * @param blend Receives the blend factor when not null.
     * @return Interpolated quaternion.
     */
    virtual FieldVec4B sample_with_blend(float key, float* blend);
};

/** Base of the two-sample vector history, with vtable D_159940 in main data; its data comes before the vptr. */
class FieldVectorHistoryBase
{
public:
    FieldVec4B unk00;
    s16 sample_count;
    s16 next_index;
    u32 unk14;
    u32 unk18;

    /** @brief Construct the object with its state cleared. */
    FieldVectorHistoryBase();

    /** @brief Forget the stored samples. */
    void clear_samples();

    /** @brief Default handler that performs no work. */
    virtual void func_slot08();
};

/** Two-sample vector history with vtable D_1599A0 in main data; how it blends is left to the derived class. */
class FieldVectorHistory : public FieldVectorHistoryBase
{
public:
    /** @brief Construct the history with its state cleared. */
    FieldVectorHistory();

    /**
     * @brief Blend the two stored vectors at a key.
     * @param key Evaluation key.
     * @return Blended vector.
     */
    virtual FieldVec4B sample(float key) = 0;

    /**
     * @brief Store a value and key in the two-entry history and count it, up to two.
     * @param key Key to store.
     * @param value Value to store.
     */
    virtual void push_sample(float key, const FieldVec4A* value);

    FieldVec4B values[2];
    float keys[2];
};

/** FieldVectorHistory that blends xyz linearly, with Lib's vtable D_1781E0 (LibLinearVectorHistory's). */
class FieldLinearVectorHistory : public FieldVectorHistory
{
public:
    FieldLinearVectorHistory()
    {
    }

    /** @brief Lib's empty slot 8 handler. */
    virtual void func_slot08();

    /**
     * @brief Blend the two stored vectors' xyz linearly at a key.
     * @param key Evaluation key.
     * @return Blended vector.
     */
    virtual FieldVec4B sample(float key);
};

/** Base of the two-sample float history, with vtable D_159930 in main data; its data comes before the vptr. */
class FieldFloatHistoryBase
{
public:
    s32 unk00;
    s16 sample_count;
    s16 next_index;
    u32 unk08;
    u32 unk0c;

    /** @brief Construct the object with its state cleared. */
    FieldFloatHistoryBase();

    /** @brief Forget the stored samples. */
    void clear_samples();

    /** @brief Default handler that performs no work. */
    virtual void func_slot08();
};

/** Two-sample scalar history with vtable D_159980 in main data; how it blends is left to the derived class. */
class FieldFloatHistory : public FieldFloatHistoryBase
{
public:
    /** @brief Construct the object and clear the word at offset 0. */
    FieldFloatHistory();

    /**
     * @brief Blend the two stored values at a key.
     * @param key Evaluation key.
     * @return Blended value.
     */
    virtual float sample(float key) const = 0;

    /**
     * @brief Store a value and key in the two-entry history and count it, up to two.
     * @param value Value to store.
     * @param key Key to store.
     */
    virtual void push_sample(const float* value, float key);

    float values[2];
    float keys[2];
};

/** FieldFloatHistory that blends linearly, with Lib's vtable D_178200 (LibLinearFloatHistory's). */
class FieldLinearFloatHistory : public FieldFloatHistory
{
public:
    FieldLinearFloatHistory()
    {
    }

    /** @brief Lib's empty slot 8 handler. */
    virtual void func_slot08();

    /**
     * @brief Blend the two stored values linearly at a key.
     * @param key Evaluation key.
     * @return Blended value.
     */
    virtual float sample(float key) const;

    /**
     * @brief Store a key and value in the history.
     * @param key Key to store.
     * @param value Value to store.
     */
    virtual void add_sample(float key, float value);
};

/** FieldHermiteVectorSegment with vtable D_159080 in main data that evaluates through lib's segment interpolation. */
class FieldHermiteVectorEvaluator : public FieldHermiteVectorSegment
{
public:
    FieldHermiteVectorEvaluator()
    {
    }

    /**
     * @brief Evaluate the segment at a key.
     * @param key Evaluation key.
     * @return Evaluated vector.
     */
    virtual FieldVec4B evaluate_segment(float key);
};

/**
 * Key storage for vector tracks whose keys carry two tangents, with vtable D_1595D0 in main data; Field's copy of
 * LibVectorCurveTrackBase.
 */
class FieldHermiteVectorTrackBase : public FieldTrackRoot
{
public:
    /** @brief Clear the pooled flag and reset the sequence. */
    FieldHermiteVectorTrackBase();

    /**
     * @brief Release the track storage.
     */
    virtual ~FieldHermiteVectorTrackBase();

    /**
     * @brief Allocate storage for the requested keyframe count.
     * @param count Requested keyframe count.
     */
    virtual void allocate_keys(s32 count);

    /**
     * @brief Bind an external keyframe array.
     * @param count Keyframe count.
     * @param entries External keyframe storage.
     */
    virtual void attach_keys(s32 count, void* entries);

    /**
     * @brief Set the lower mode nibble.
     * @param mode Mode value.
     */
    virtual void set_before_mode(u8 mode);

    /**
     * @brief Set the upper mode nibble.
     * @param mode Mode value.
     */
    virtual void set_after_mode(u8 mode);

    /**
     * @brief Report how many whole key spans the last evaluated key was past the first key.
     * @return Cycle count, negative before the first key.
     */
    virtual s32 get_cycle_count() const;

    /**
     * @brief Append a vector keyframe.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @param key Sort key.
     * @return Append status.
     */
    virtual s32 append_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Append a keyframe from an unpacked record; the base ignores it.
     * @param record Keyframe record in the track's own layout.
     */
    virtual void append_key_record(const void* record);

    /**
     * @brief Replace an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @return Replacement status.
     */
    virtual s32 set_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Insert an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @return Insertion status.
     */
    virtual s32 insert_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Read an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Receives the sort key.
     * @param value Receives the value.
     * @param first Receives the first auxiliary vector.
     * @param second Receives the second auxiliary vector.
     * @return Nonzero when the keyframe is available.
     */
    virtual s32 read_key(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const;

    /**
     * @brief Add a vector keyframe through the track implementation.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @param key Sort key.
     */
    virtual void add_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Run the default update hook.
     */
    virtual void add_zero_key();

    /**
     * @brief Test whether the track contains the supplied key.
     * @param key Key to find.
     * @return Nonzero when the key exists.
     */
    virtual s32 has_key_at(float key) const;

    /**
     * @brief Return the difference between the endpoint vectors.
     * @param output Receives the vector difference.
     */
    virtual void get_total_change(FieldVec4B* output) const = 0;

    /**
     * @brief Wrap a key into the stored key range.
     * @param key Key to wrap.
     * @return Wrapped key.
     */
    virtual float wrap_key(float key) const;

    /**
     * @brief Return the cached vector.
     * @param output Receives the cached vector.
     */
    virtual void get_rate(FieldVec4B* output) const = 0;

    /**
     * @brief Return the span between the first and last keys.
     * @return Key span, or zero when fewer than two keys are stored.
     */
    virtual float get_span() const;

    /**
     * @brief Evaluate the vector track at a key.
     * @param key Evaluation key.
     * @param output Receives the evaluated vector.
     */
    virtual void evaluate_to(float key, FieldVec4B* output);

    /**
     * @brief Return the stored keyframe count.
     * @return Keyframe count.
     */
    virtual s16 get_key_count() const;

    /**
     * @brief Return a pooled track or delete an ordinary track.
     */
    virtual void release_track();

    // Slots 0x5C-0x64 in vtable order; only their positions are known.
    virtual void* get_keys();

    /** @brief Reset the sequence fields and set both modes to one. */
    virtual void reset();

    // The older Field build (1070-00) has no key capacity slot.
#ifndef SO3_FIELD_1070
#ifndef SO3_BATTLE_3253
    virtual s16 get_key_capacity();
#endif
#endif

    /**
     * @brief Handle a vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 append_key_impl(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Handle an indexed vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 set_key_impl(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Handle an indexed vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 insert_key_impl(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /** @brief Handle a vector set with a key; the base implementation ignores it. */
    virtual void add_key_impl(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Return a zero vector.
     * @return Zero vector.
     */
    virtual FieldVec4A get_zero_value() const;

    /**
     * @brief Return the value of the keyframe with the supplied key.
     * @param key Key to find.
     * @return Keyframe value, or zero when the key is absent.
     */
    virtual FieldVec4A find_value(float key);

    /**
     * @brief Evaluate the track at a key.
     * @param key Evaluation key.
     * @return Evaluated vector.
     */
    virtual FieldVec4A evaluate(float key) = 0;

#ifdef SO3_FIELD_1070
    // The older Field build (1070-00) orders these slots add, insert, set, append.
    virtual void add_tangent_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key) = 0;
#endif

#ifdef SO3_FIELD_1070
    /**
     * @brief Insert a keyframe at an index.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first First auxiliary vector.
     * @param second Second auxiliary vector.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 insert_tangent_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second) = 0;
#else
    /**
     * @brief Append a keyframe.
     * @param value Keyframe value.
     * @param first First auxiliary vector.
     * @param second Second auxiliary vector.
     * @param key Sort key.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 append_tangent_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key) = 0;
#endif

    /**
     * @brief Replace an indexed keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first First auxiliary vector.
     * @param second Second auxiliary vector.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 set_tangent_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second) = 0;

#ifdef SO3_FIELD_1070
    /**
     * @brief Append a keyframe.
     * @param value Keyframe value.
     * @param first First auxiliary vector.
     * @param second Second auxiliary vector.
     * @param key Sort key.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 append_tangent_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key) = 0;
#else
    /**
     * @brief Insert a keyframe at an index.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first First auxiliary vector.
     * @param second Second auxiliary vector.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 insert_tangent_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second) = 0;
#endif

    /**
     * @brief Wrap a key into the key span and record how many spans it was past the first key.
     * @param key Key to wrap.
     * @return Wrapped key, reflected on odd cycles in ping-pong mode.
     */
    float update_cycle_count(float key);

    /**
     * @brief Find the keys around a key, starting from the cached search index.
     * @param key Key to place.
     * @param lower Receives the lower key index.
     * @param upper Receives the upper key index.
     * @return One when an end mode extends the first or last segment, otherwise zero.
     */
    u8 find_surrounding_keys(float key, s32* lower, s32* upper);

    /**
     * @brief Release owned keyframe storage and clear the keyframe pointer.
     */
    void free_keys();

    /** @brief Forget the keys and the cached segment: no keys, no search position and cycle zero. */
    void reset_cursor();

    void* keys;
    u8 unk08[8];
    FieldHermiteVectorKey single_key;
    LibTrackState state;
};

/**
 * Vector curve track that stores and samples its keys and caches the value and its rate, with vtable D_159090 in main
 * data; Field's copy of LibVectorCurveTrack.
 */
class FieldHermiteVectorTrack : public FieldHermiteVectorTrackBase
{
public:
    virtual ~FieldHermiteVectorTrack()
    {
    }

    /**
     * @brief Append a keyframe, using zero vectors for missing auxiliary vectors.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @param key Sort key.
     * @return Append status.
     */
    virtual s32 append_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Replace an indexed keyframe, using zero vectors for missing auxiliary vectors.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @return Replacement status.
     */
    virtual s32 set_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Insert an indexed keyframe, using zero vectors for missing auxiliary vectors.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @return Insertion status.
     */
    virtual s32 insert_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Read an indexed keyframe.
     * @param index Keyframe index.
     * @param key Optional; receives the sort key.
     * @param value Optional; receives the value.
     * @param first Optional; receives the first auxiliary vector.
     * @param second Optional; receives the second auxiliary vector.
     * @return One when the index is within the capacity, otherwise zero.
     */
    virtual s32 read_key(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const;

    /**
     * @brief Store a single keyframe, using zero vectors for missing auxiliary vectors.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @param key Sort key.
     */
    virtual void add_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /** @brief Reset to a single zero keyframe at key zero. */
    virtual void add_zero_key();

    /** @brief Clear the cached value and reset the key cursor. */
    virtual void reset();

    /**
     * @brief Append a keyframe.
     * @param value Keyframe value.
     * @param first First auxiliary vector.
     * @param second Second auxiliary vector.
     * @param key Sort key.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 append_tangent_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Replace an indexed keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first First auxiliary vector.
     * @param second Second auxiliary vector.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 set_tangent_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Insert a keyframe at an index.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first First auxiliary vector.
     * @param second Second auxiliary vector.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 insert_tangent_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Return the difference between the endpoint vectors.
     * @param output Receives the difference.
     */
    virtual void get_total_change(FieldVec4B* output) const;

    /**
     * @brief Report the value\'s change per second at the last evaluated key.
     * @param output Receives the rate.
     */
    virtual void get_rate(FieldVec4B* output) const;

    /**
     * @brief Evaluate the track at a key.
     * @param key Evaluation key.
     * @return Evaluated vector.
     */
    virtual FieldVec4A evaluate(float key);

    /**
     * @brief Store a single keyframe in the cached vectors.
     * @param value Keyframe value.
     * @param first First auxiliary vector.
     * @param second Second auxiliary vector.
     * @param key Key, stored in the value's fourth component.
     */
    virtual void add_tangent_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /** @brief Return the track to its pool. */
    virtual void return_to_pool() = 0;

    FieldHermiteVectorEvaluator segment;
    FieldVec4B last_value;
    FieldVec4B rate;
};

/** FieldHermiteVectorTrack allocated from g_vector_curve_track_pool, with vtable D_159130 in main data. */
class FieldPooledHermiteVectorTrack : public FieldHermiteVectorTrack
{
public:
    FieldPooledHermiteVectorTrack();

    virtual ~FieldPooledHermiteVectorTrack();

    /** @brief Return a pooled track to its pool, or delete an ordinary track. */
    virtual void release_track();

    /** @brief Release the keyframe storage and free this track's pool slot. */
    virtual void return_to_pool();
};

/**
 * Key storage for tracks of xyz vectors whose w holds the key, with vtable D_159780 in main data; Field's copy of
 * LibVectorTrackBase.
 */
class FieldVectorTrackBase : public FieldTrackRoot
{
public:
    /** @brief Clear the pooled flag and reset the sequence. */
    FieldVectorTrackBase();

    /**
     * @brief Release the track storage.
     */
    virtual ~FieldVectorTrackBase();

    /**
     * @brief Allocate storage for the requested keyframe count.
     * @param count Requested keyframe count.
     */
    virtual void allocate_keys(s32 count);

    /**
     * @brief Bind an external keyframe array.
     * @param count Keyframe count.
     * @param entries External keyframe storage.
     */
    virtual void attach_keys(s32 count, void* entries);

    /**
     * @brief Set the lower mode nibble.
     * @param mode Mode value.
     */
    virtual void set_before_mode(u8 mode);

    /**
     * @brief Set the upper mode nibble.
     * @param mode Mode value.
     */
    virtual void set_after_mode(u8 mode);

    /**
     * @brief Report how many whole key spans the last evaluated key was past the first key.
     * @return Cycle count, negative before the first key.
     */
    virtual s32 get_cycle_count() const;

    /**
     * @brief Append a vector keyframe.
     * @param value Keyframe value.
     * @param key Sort key.
     * @return Append status.
     */
    virtual s32 append_key(const FieldVec4A* value, float key);

    /**
     * @brief Append a keyframe from an unpacked record; the base ignores it.
     * @param record Keyframe record in the track's own layout.
     */
    virtual void append_key_record(const void* record);

    /**
     * @brief Replace an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @return Replacement status.
     */
    virtual s32 set_key(s32 index, float key, const FieldVec4A* value);

    /**
     * @brief Insert an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @return Insertion status.
     */
    virtual s32 insert_key(s32 index, float key, const FieldVec4A* value);

    /**
     * @brief Read an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Receives the sort key.
     * @param value Receives the value.
     * @param first Receives the first auxiliary vector.
     * @param second Receives the second auxiliary vector.
     * @return Nonzero when the keyframe is available.
     */
    virtual s32 read_key(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const;

    /**
     * @brief Add a vector keyframe through the track implementation.
     * @param value Keyframe value.
     * @param key Sort key.
     */
    virtual void add_key(const FieldVec4A* value, float key);

    /**
     * @brief Run the default update hook.
     */
    virtual void add_zero_key();

    /**
     * @brief Test whether the track contains the supplied key.
     * @param key Key to find.
     * @return Nonzero when the key exists.
     */
    virtual s32 has_key_at(float key) const;

    /**
     * @brief Return the difference between the endpoint vectors.
     * @param output Receives the vector difference.
     */
    virtual void get_total_change(FieldVec4B* output) const = 0;

    /**
     * @brief Wrap a key into the stored key range.
     * @param key Key to wrap.
     * @return Wrapped key.
     */
    virtual float wrap_key(float key) const;

    /**
     * @brief Return the cached vector.
     * @param output Receives the cached vector.
     */
    virtual void get_rate(FieldVec4B* output) const = 0;

    /**
     * @brief Return the span between the first and last keys.
     * @return Key span, or zero when fewer than two keys are stored.
     */
    virtual float get_span() const;

    /**
     * @brief Evaluate the vector track at a key.
     * @param key Evaluation key.
     * @param output Receives the evaluated vector.
     */
    virtual void evaluate_to(float key, FieldVec4B* output);

    /**
     * @brief Return the stored keyframe count.
     * @return Keyframe count.
     */
    virtual s16 get_key_count() const;

    /**
     * @brief Return a pooled track or delete an ordinary track.
     */
    virtual void release_track();

    // Slots 0x5C-0x64 in vtable order; only their positions are known.
    virtual void* get_keys();

    /** @brief Reset the sequence fields and set both modes to one. */
    virtual void reset();

    // The older Field build (1070-00) has no key capacity slot.
#ifndef SO3_FIELD_1070
#ifndef SO3_BATTLE_3253
    virtual s16 get_key_capacity();
#endif
#endif

    /**
     * @brief Handle a vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 append_key_impl(const FieldVec4A* value, float key);

    /**
     * @brief Handle an indexed vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 set_key_impl(s32 index, float key, const FieldVec4A* value);

    /**
     * @brief Handle an indexed vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 insert_key_impl(s32 index, float key, const FieldVec4A* value);

    /** @brief Handle a vector set with a key; the base implementation ignores it. */
    virtual void add_key_impl(const FieldVec4A* value, float key);

    /**
     * @brief Return a zero vector.
     * @return Zero vector.
     */
    virtual FieldVec4A get_zero_value() const;

    /**
     * @brief Return the value of the keyframe with the supplied key.
     * @param key Key to find.
     * @return Keyframe value, or zero when the key is absent.
     */
    virtual FieldVec4A find_value(float key);

    /**
     * @brief Evaluate the track at a key.
     * @param key Evaluation key.
     * @return Evaluated vector.
     */
    virtual FieldVec4A evaluate(float key) = 0;

    /** @brief Return the track to its pool. */
    virtual void return_to_pool() = 0;

    /**
     * @brief Wrap a key into the key span and record how many spans it was past the first key.
     * @param key Key to wrap.
     * @return Wrapped key, reflected on odd cycles in ping-pong mode.
     */
    float fold_key(float key);

    /**
     * @brief Find the keys around a key, starting from the cached search index.
     * @param key Key to place.
     * @param lower Receives the lower key index.
     * @param upper Receives the upper key index.
     * @return One when an end mode extends the first or last segment, otherwise zero.
     */
    u8 find_segment(float key, s32* lower, s32* upper);

    /**
     * @brief Release owned keyframe storage and clear the keyframe pointer.
     */
    void free_keys();

    void* keys;
    u8 unk08[8];
    FieldVec4B single_key;
    LibTrackState state;
};

/**
 * FieldVectorTrackBase that stores its keys and resets the cached segment indices on each change, with vtable D_159270
 * in main data; Field's copy of LibVectorKeyTrack.
 */
class FieldVectorKeyTrack : public FieldVectorTrackBase
{
public:
    virtual ~FieldVectorKeyTrack()
    {
    }

    /**
     * @brief Read an indexed keyframe.
     * @param index Keyframe index.
     * @param key Optional; receives the sort key.
     * @param value Optional; receives the value.
     * @param first Unused.
     * @param second Unused.
     * @return One when the index is within the capacity, otherwise zero.
     */
    virtual s32 read_key(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const;

    /**
     * @brief Append a keyframe.
     * @param value Keyframe value.
     * @param key Sort key.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 append_key_impl(const FieldVec4A* value, float key);

    /**
     * @brief Replace an indexed keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 set_key_impl(s32 index, float key, const FieldVec4A* value);

    /**
     * @brief Insert a keyframe at an index.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 insert_key_impl(s32 index, float key, const FieldVec4A* value);

    /**
     * @brief Store a single keyframe in the cached vector.
     * @param value Keyframe value.
     * @param key Sort key.
     */
    virtual void add_key_impl(const FieldVec4A* value, float key);
};

/** Vector track that samples its keys and caches the value and its rate, with vtable D_159300 in main data. */
class FieldVectorTrack : public FieldVectorKeyTrack
{
public:
    virtual ~FieldVectorTrack()
    {
    }

    /** @brief Reset to a single zero keyframe at key zero, then set the lower mode to one. */
    virtual void add_zero_key();

    /**
     * @brief Return the difference between the endpoint vectors.
     * @param output Receives the difference; unchanged when there are no entries.
     */
    virtual void get_total_change(FieldVec4B* output) const;

    /** @brief Clear the cached value and reset the key cursor. */
    virtual void reset();

    /**
     * @brief Report the value\'s change per second at the last evaluated key.
     * @param output Receives the rate.
     */
    virtual void get_rate(FieldVec4B* output) const;

    /**
     * @brief Evaluate the track at a key.
     * @param key Evaluation key.
     * @return Evaluated vector.
     */
    virtual FieldVec4A evaluate(float key);

    FieldLinearVectorHistory history;
    FieldVec4B last_value;
    FieldVec4B rate;
};

/** FieldVectorTrack allocated from g_vector_track_pool, with vtable D_159390 in main data. */
class FieldPooledVectorTrack : public FieldVectorTrack
{
public:
    FieldPooledVectorTrack();

    virtual ~FieldPooledVectorTrack();

    /** @brief Return a pooled track to its pool, or delete an ordinary track. */
    virtual void release_track();

    /** @brief Release the keyframe storage and free this track's pool slot. */
    virtual void return_to_pool();
};

/**
 * Key storage for rotation tracks with plain (key, quaternion) keys, with vtable D_159810 in main data; Field's copy of
 * LibSlerpQuaternionTrackBase.
 */
class FieldSlerpQuaternionTrackBase : public FieldTrackRoot
{
public:
    /** @brief Clear the pooled flag and reset the sequence. */
    FieldSlerpQuaternionTrackBase();

    /**
     * @brief Release the track storage.
     */
    virtual ~FieldSlerpQuaternionTrackBase();

    /**
     * @brief Allocate storage for the requested keyframe count.
     * @param count Requested keyframe count.
     */
    virtual void allocate_keys(s32 count);

    /**
     * @brief Bind an external keyframe array.
     * @param count Keyframe count.
     * @param entries External keyframe storage.
     */
    virtual void attach_keys(s32 count, void* entries);

    /**
     * @brief Set the lower mode nibble.
     * @param mode Mode value.
     */
    virtual void set_before_mode(s32 mode);

    /**
     * @brief Set the upper mode nibble.
     * @param mode Mode value.
     */
    virtual void set_after_mode(s32 mode);

    /**
     * @brief Report how many whole key spans the last evaluated key was past the first key.
     * @return Cycle count, negative before the first key.
     */
    virtual s32 get_cycle_count() const;

    /**
     * @brief Append a vector keyframe.
     * @param value Keyframe value.
     * @param key Sort key.
     * @return Append status.
     */
    virtual s32 append_key(const FieldVec4A* value, float key);

    /**
     * @brief Append a keyframe from an unpacked record; the base ignores it.
     * @param record Keyframe record in the track's own layout.
     */
    virtual void append_key_record(const void* record);

    /**
     * @brief Replace an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @return Replacement status.
     */
    virtual s32 set_key(s32 index, float key, const FieldVec4A* value);

    /**
     * @brief Insert an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @return Insertion status.
     */
    virtual s32 insert_key(s32 index, float key, const FieldVec4A* value);

    /**
     * @brief Read an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Receives the sort key.
     * @param value Receives the value.
     * @param first Receives the first auxiliary vector.
     * @param second Receives the second auxiliary vector.
     * @return Nonzero when the keyframe is available.
     */
    virtual s32 read_key(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const;

    /**
     * @brief Add a vector keyframe through the track implementation.
     * @param value Keyframe value.
     * @param key Sort key.
     */
    virtual void add_key(const FieldVec4A* value, float key);

    /**
     * @brief Run the default update hook.
     */
    virtual void add_zero_key();

    /**
     * @brief Test whether the track contains the supplied key.
     * @param key Key to find.
     * @return Nonzero when the key exists.
     */
    virtual s32 has_key_at(float key) const;

    /**
     * @brief Return the difference between the endpoint vectors.
     * @param output Receives the vector difference.
     */
    virtual void get_total_change(FieldVec4B* output) const = 0;

    /**
     * @brief Wrap a key into the stored key range.
     * @param key Key to wrap.
     * @return Wrapped key.
     */
    virtual float wrap_key(float key) const;

    /**
     * @brief Return the cached vector.
     * @param output Receives the cached vector.
     */
    virtual void get_rate(FieldVec4B* output) const = 0;

    /**
     * @brief Return the span between the first and last keys.
     * @return Key span, or zero when fewer than two keys are stored.
     */
    virtual float get_span() const;

    /**
     * @brief Evaluate the vector track at a key.
     * @param key Evaluation key.
     * @param output Receives the evaluated vector.
     */
    virtual void evaluate_to(float key, FieldVec4B* output) const;

    /**
     * @brief Return the stored keyframe count.
     * @return Keyframe count.
     */
    virtual s16 get_key_count() const;

    /**
     * @brief Return a pooled track or delete an ordinary track.
     */
    virtual void release_track();

    // Slots 0x5C-0x64 in vtable order; only their positions are known.
    virtual void* get_keys();

    /** @brief Reset the sequence: no keys, both end modes cycling, the search indices cleared. */
    virtual void reset();

    // The older Field build (1070-00) has no key capacity slot.
#ifndef SO3_FIELD_1070
#ifndef SO3_BATTLE_3253
    virtual s16 get_key_capacity();
#endif
#endif

    /**
     * @brief Handle a vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 append_key_impl(const FieldVec4A* value, float key);

    /**
     * @brief Handle an indexed vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 set_key_impl(s32 index, float key, const FieldVec4A* value);

    /**
     * @brief Handle an indexed vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 insert_key_impl(s32 index, float key, const FieldVec4A* value);

    /** @brief Handle a vector set with a key; the base implementation ignores it. */
    virtual void add_key_impl(const FieldVec4A* value, float key);

    /**
     * @brief Return a zero vector.
     * @return Zero vector.
     */
    virtual FieldVec4A get_zero_value() const;

    /**
     * @brief Return the value of the keyframe with the supplied key.
     * @param key Key to find.
     * @return Keyframe value, or zero when the key is absent.
     */
    virtual FieldVec4A find_value(float key);

    /**
     * @brief Evaluate the track at a key.
     * @param key Evaluation key.
     * @return Evaluated vector.
     */
    virtual FieldVec4A evaluate(float key) const = 0;

    // Pure virtual slot 0x84; only its position is known.
    virtual void return_to_pool() = 0;

    void* keys;
    u8 unk08[8];
    float single_key;
    u8 unk14[0xC];
    FieldVec4B single_value;
    LibTrackState state;
};

/**
 * FieldSlerpQuaternionTrackBase that stores its keys and resets the cached segment indices on each change, with vtable
 * D_1591E0 in main data; Field's copy of LibSlerpQuaternionKeyTrack.
 */
class FieldSlerpQuaternionKeyTrack : public FieldSlerpQuaternionTrackBase
{
public:
    virtual ~FieldSlerpQuaternionKeyTrack()
    {
    }

    /**
     * @brief Read an indexed keyframe.
     * @param index Keyframe index.
     * @param key Optional; receives the sort key.
     * @param value Optional; receives the value.
     * @param first Unused.
     * @param second Unused.
     * @return One when the index is within the capacity, otherwise zero.
     */
    virtual s32 read_key(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const;

    /**
     * @brief Append a keyframe.
     * @param value Keyframe value.
     * @param key Sort key.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 append_key_impl(const FieldVec4A* value, float key);

    /**
     * @brief Replace an indexed keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 set_key_impl(s32 index, float key, const FieldVec4A* value);

    /**
     * @brief Insert a keyframe at an index.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 insert_key_impl(s32 index, float key, const FieldVec4A* value);

    /**
     * @brief Store a single keyframe in the cached entry.
     * @param value Keyframe value.
     * @param key Sort key.
     */
    virtual void add_key_impl(const FieldVec4A* value, float key);
};

/**
 * Key storage for rotation curve tracks (48-byte keys, key first), with vtable D_1598A0 in main data; Field's copy of
 * LibQuaternionCurveTrackBase.
 */
class FieldQuaternionCurveTrackBase : public FieldTrackRoot
{
public:
    /** @brief Clear the pooled flag and reset the sequence. */
    FieldQuaternionCurveTrackBase();

    /**
     * @brief Release the track storage.
     */
    virtual ~FieldQuaternionCurveTrackBase();

    /**
     * @brief Allocate storage for the requested keyframe count.
     * @param count Requested keyframe count.
     */
    virtual void allocate_keys(s32 count);

    /**
     * @brief Bind an external keyframe array.
     * @param count Keyframe count.
     * @param entries External keyframe storage.
     */
    virtual void attach_keys(s32 count, void* entries);

    /**
     * @brief Set the lower mode nibble.
     * @param mode Mode value.
     */
    virtual void set_before_mode(u8 mode);

    /**
     * @brief Set the upper mode nibble.
     * @param mode Mode value.
     */
    virtual void set_after_mode(u8 mode);

    /**
     * @brief Report how many whole key spans the last evaluated key was past the first key.
     * @return Cycle count, negative before the first key.
     */
    virtual s32 get_cycle_count() const;

    /**
     * @brief Append a vector keyframe.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @param key Sort key.
     * @return Append status.
     */
    virtual s32 append_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Append a keyframe from an unpacked record; the base ignores it.
     * @param record Keyframe record in the track's own layout.
     */
    virtual void append_key_record(const void* record);

    /**
     * @brief Replace an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @return Replacement status.
     */
    virtual s32 set_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Insert an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @return Insertion status.
     */
    virtual s32 insert_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Read an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Receives the sort key.
     * @param value Receives the value.
     * @param first Receives the first auxiliary vector.
     * @param second Receives the second auxiliary vector.
     * @return Nonzero when the keyframe is available.
     */
    virtual s32 read_key(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const;

    /**
     * @brief Add a vector keyframe through the track implementation.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @param key Sort key.
     */
    virtual void add_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Run the default update hook.
     */
    virtual void add_zero_key();

    /**
     * @brief Test whether the track contains the supplied key.
     * @param key Key to find.
     * @return Nonzero when the key exists.
     */
    virtual s32 has_key_at(float key) const;

    /**
     * @brief Return the difference between the endpoint vectors.
     * @param output Receives the vector difference.
     */
    virtual void get_total_change(FieldVec4B* output) const = 0;

    /**
     * @brief Wrap a key into the stored key range.
     * @param key Key to wrap.
     * @return Wrapped key.
     */
    virtual float wrap_key(float key) const;

    /**
     * @brief Return the cached vector.
     * @param output Receives the cached vector.
     */
    virtual void get_rate(FieldVec4B* output) const = 0;

    /**
     * @brief Return the span between the first and last keys.
     * @return Key span, or zero when fewer than two keys are stored.
     */
    virtual float get_span() const;

    /**
     * @brief Evaluate the vector track at a key.
     * @param key Evaluation key.
     * @param output Receives the evaluated vector.
     */
    virtual void evaluate_to(float key, FieldVec4B* output) const;

    /**
     * @brief Return the stored keyframe count.
     * @return Keyframe count.
     */
    virtual s16 get_key_count() const;

    /**
     * @brief Return a pooled track or delete an ordinary track.
     */
    virtual void release_track();

    // Slots 0x5C-0x64 in vtable order; only their positions are known.
    virtual void* get_keys();

    virtual void reset();

    // The older Field build (1070-00) has no key capacity slot.
#ifndef SO3_FIELD_1070
#ifndef SO3_BATTLE_3253
    virtual s16 get_key_capacity();
#endif
#endif

    /**
     * @brief Handle a vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 append_key_impl(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Handle an indexed vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 set_key_impl(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Handle an indexed vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 insert_key_impl(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /** @brief Handle a vector set with a key; the base implementation ignores it. */
    virtual void add_key_impl(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Return a zero vector.
     * @return Zero vector.
     */
    virtual FieldVec4A get_zero_value() const;

    /**
     * @brief Return the value of the keyframe with the supplied key.
     * @param key Key to find.
     * @return Keyframe value, or zero when the key is absent.
     */
    virtual FieldVec4A find_value(float key);

    /**
     * @brief Evaluate the track at a key.
     * @param key Evaluation key.
     * @return Evaluated vector.
     */
    virtual FieldVec4A evaluate(float key) const = 0;

    // Pure virtual slot 0x84; only its position is known.
    virtual void return_to_pool() = 0;

    /**
     * @brief Release owned keyframe storage and clear the keyframe pointer.
     */
    void free_keys();

    void* keys;
    u8 unk08[0x38];
    LibTrackState state;
};

/**
 * Key storage for rotation tracks with quaternions packed as three halfwords and a halfword key, with vtable D_159540
 * in main data; Field's copy of LibQuaternionTrackBase.
 */
class FieldPackedQuaternionTrackBase : public FieldTrackRoot
{
public:
    /** @brief Clear the pooled flag and reset the sequence. */
    FieldPackedQuaternionTrackBase();

    /**
     * @brief Release the track storage.
     */
    virtual ~FieldPackedQuaternionTrackBase();

    /**
     * @brief Allocate storage for the requested keyframe count.
     * @param count Requested keyframe count.
     */
    virtual void allocate_keys(s32 count);

    /**
     * @brief Bind an external keyframe array.
     * @param count Keyframe count.
     * @param entries External keyframe storage.
     */
    virtual void attach_keys(s32 count, void* entries);

    /**
     * @brief Set the lower mode nibble.
     * @param mode Mode value.
     */
    virtual void set_before_mode(u8 mode);

    /**
     * @brief Set the upper mode nibble.
     * @param mode Mode value.
     */
    virtual void set_after_mode(u8 mode);

    /**
     * @brief Report how many whole key spans the last evaluated key was past the first key.
     * @return Cycle count, negative before the first key.
     */
    virtual s32 get_cycle_count() const;

    /**
     * @brief Append a vector keyframe.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @param key Sort key.
     * @return Append status.
     */
    virtual s32 append_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Append a keyframe from an unpacked record; the base ignores it.
     * @param record Keyframe record in the track's own layout.
     */
    virtual void append_key_record(const void* record);

    /**
     * @brief Replace an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @return Replacement status.
     */
    virtual s32 set_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Insert an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @return Insertion status.
     */
    virtual s32 insert_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Read an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Receives the sort key.
     * @param value Receives the value.
     * @param first Receives the first auxiliary vector.
     * @param second Receives the second auxiliary vector.
     * @return Nonzero when the keyframe is available.
     */
    virtual s32 read_key(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const;

    /**
     * @brief Add a vector keyframe through the track implementation.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @param key Sort key.
     */
    virtual void add_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Run the default update hook.
     */
    virtual void add_zero_key();

    /**
     * @brief Test whether the track contains the supplied key.
     * @param key Key to find.
     * @return Nonzero when the key exists.
     */
    virtual s32 has_key_at(float key) const;

    /**
     * @brief Return the difference between the endpoint vectors.
     * @param output Receives the vector difference.
     */
    virtual void get_total_change(FieldVec4B* output) const = 0;

    /**
     * @brief Wrap a key into the stored key range.
     * @param key Key to wrap.
     * @return Wrapped key.
     */
    virtual float wrap_key(float key) const;

    /**
     * @brief Return the cached vector.
     * @param output Receives the cached vector.
     */
    virtual void get_rate(FieldVec4B* output) const = 0;

    /**
     * @brief Return the span between the first and last keys.
     * @return Key span, or zero when fewer than two keys are stored.
     */
    virtual float get_span() const;

    /**
     * @brief Evaluate the vector track at a key.
     * @param key Evaluation key.
     * @param output Receives the evaluated vector.
     */
    virtual void evaluate_to(float key, FieldVec4B* output) const;

    /**
     * @brief Return the stored keyframe count.
     * @return Keyframe count.
     */
    virtual s16 get_key_count() const;

    /**
     * @brief Return a pooled track or delete an ordinary track.
     */
    virtual void release_track();

    // Slots 0x5C-0x64 in vtable order; only their positions are known.
    virtual void* get_keys();

    virtual void reset();

    // The older Field build (1070-00) has no key capacity slot.
#ifndef SO3_FIELD_1070
#ifndef SO3_BATTLE_3253
    virtual s16 get_key_capacity();
#endif
#endif

    /**
     * @brief Handle a vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 append_key_impl(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Handle an indexed vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 set_key_impl(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Handle an indexed vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 insert_key_impl(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /** @brief Handle a vector set with a key; the base implementation ignores it. */
    virtual void add_key_impl(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Return a zero vector.
     * @return Zero vector.
     */
    virtual FieldVec4A get_zero_value() const;

    /**
     * @brief Return the value of the keyframe with the supplied key.
     * @param key Key to find.
     * @return Keyframe value, or zero when the key is absent.
     */
    virtual FieldVec4A find_value(float key) const;

    /**
     * @brief Evaluate the track at a key.
     * @param key Evaluation key.
     * @return Evaluated vector.
     */
    virtual FieldVec4A evaluate(float key) const = 0;

    // Pure virtual slot 0x84; only its position is known.
    virtual void return_to_pool() = 0;

    /**
     * @brief Release owned keyframe storage and clear the keyframe pointer.
     */
    void free_keys();

    void* keys;
    u8 unk08[0x8];
    LibTrackState state;
};

/**
 * Key storage for rotation tracks with full float quaternions (32-byte keys, key first), with vtable D_159660 in main
 * data; Field's copy of LibFloatQuaternionTrackBase.
 */
class FieldFloatQuaternionTrackBase : public FieldTrackRoot
{
public:
    /** @brief Clear the pooled flag and reset the sequence. */
    FieldFloatQuaternionTrackBase();

    /**
     * @brief Release the track storage.
     */
    virtual ~FieldFloatQuaternionTrackBase();

    /**
     * @brief Allocate storage for the requested keyframe count.
     * @param count Requested keyframe count.
     */
    virtual void allocate_keys(s32 count);

    /**
     * @brief Bind an external keyframe array.
     * @param count Keyframe count.
     * @param entries External keyframe storage.
     */
    virtual void attach_keys(s32 count, void* entries);

    /**
     * @brief Set the lower mode nibble.
     * @param mode Mode value.
     */
    virtual void set_before_mode(s32 mode);

    /**
     * @brief Set the upper mode nibble.
     * @param mode Mode value.
     */
    virtual void set_after_mode(s32 mode);

    /**
     * @brief Report how many whole key spans the last evaluated key was past the first key.
     * @return Cycle count, negative before the first key.
     */
    virtual s32 get_cycle_count() const;

    /**
     * @brief Append a vector keyframe.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @param key Sort key.
     * @return Append status.
     */
    virtual s32 append_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Append a keyframe from an unpacked record; the base ignores it.
     * @param record Keyframe record in the track's own layout.
     */
    virtual void append_key_record(const void* record);

    /**
     * @brief Replace an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @return Replacement status.
     */
    virtual s32 set_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Insert an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @return Insertion status.
     */
    virtual s32 insert_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Read an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Receives the sort key.
     * @param value Receives the value.
     * @param first Receives the first auxiliary vector.
     * @param second Receives the second auxiliary vector.
     * @return Nonzero when the keyframe is available.
     */
    virtual s32 read_key(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const;

    /**
     * @brief Add a vector keyframe through the track implementation.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @param key Sort key.
     */
    virtual void add_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Run the default update hook.
     */
    virtual void add_zero_key();

    /**
     * @brief Test whether the track contains the supplied key.
     * @param key Key to find.
     * @return Nonzero when the key exists.
     */
    virtual s32 has_key_at(float key) const;

    /**
     * @brief Return the difference between the endpoint vectors.
     * @param output Receives the vector difference.
     */
    virtual void get_total_change(FieldVec4B* output) const = 0;

    /**
     * @brief Wrap a key into the stored key range.
     * @param key Key to wrap.
     * @return Wrapped key.
     */
    virtual float wrap_key(float key) const;

    /**
     * @brief Return the cached vector.
     * @param output Receives the cached vector.
     */
    virtual void get_rate(FieldVec4B* output) const = 0;

    /**
     * @brief Return the span between the first and last keys.
     * @return Key span, or zero when fewer than two keys are stored.
     */
    virtual float get_span() const;

    /**
     * @brief Evaluate the vector track at a key.
     * @param key Evaluation key.
     * @param output Receives the evaluated vector.
     */
    virtual void evaluate_to(float key, FieldVec4B* output) const;

    /**
     * @brief Return the stored keyframe count.
     * @return Keyframe count.
     */
    virtual s16 get_key_count() const;

    /**
     * @brief Return a pooled track or delete an ordinary track.
     */
    virtual void release_track();

    // Slots 0x5C-0x64 in vtable order; only their positions are known.
    virtual void* get_keys();

    /** @brief Reset the sequence: no keys, both end modes cycling, the search indices cleared. */
    virtual void reset();

    // The older Field build (1070-00) has no key capacity slot.
#ifndef SO3_FIELD_1070
#ifndef SO3_BATTLE_3253
    virtual s16 get_key_capacity();
#endif
#endif

    /**
     * @brief Handle a vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 append_key_impl(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Handle an indexed vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 set_key_impl(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Handle an indexed vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 insert_key_impl(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /** @brief Handle a vector set with a key; the base implementation ignores it. */
    virtual void add_key_impl(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Return a zero vector.
     * @return Zero vector.
     */
    virtual FieldVec4A get_zero_value() const;

    /**
     * @brief Return the value of the keyframe with the supplied key.
     * @param key Key to find.
     * @return Keyframe value, or zero when the key is absent.
     */
    virtual FieldVec4A find_value(float key);

    /**
     * @brief Evaluate the track at a key.
     * @param key Evaluation key.
     * @return Evaluated vector.
     */
    virtual FieldVec4A evaluate(float key) const = 0;

    // Pure virtual slot 0x84; only its position is known.
    virtual void return_to_pool() = 0;

    /**
     * @brief Release owned keyframe storage and clear the keyframe pointer.
     */
    void free_keys();

    void* keys;
    u8 unk08[0x28];
    LibTrackState state;
};

/** 8-byte scalar keyframe of FieldFloatTrackBase: a key followed by its value. */
struct FieldFloatKey
{
    /**
     * @brief Copy the key and value.
     * @param entry Entry to copy.
     * @return This entry.
     */
    FieldFloatKey& operator=(const FieldFloatKey& entry)
    {
        key = entry.key;
        value = entry.value;
        return *this;
    }

    float key;
    float value;
};

/**
 * Key storage for tracks of single float values, with vtable D_1596F0 in main data; Field's copy of LibFloatTrackBase.
 */
class FieldFloatTrackBase : public FieldTrackRoot
{
public:
    /** @brief Clear the pooled flag and reset the sequence. */
    FieldFloatTrackBase();

    /** @brief Release the track storage. */
    virtual ~FieldFloatTrackBase();

    /**
     * @brief Allocate storage for the requested keyframe count.
     * @param count Requested keyframe count.
     */
    virtual void allocate_keys(s32 count);

    /**
     * @brief Bind an external keyframe array.
     * @param count Keyframe count.
     * @param entries External keyframe storage.
     */
    virtual void attach_keys(s32 count, void* entries);

    /**
     * @brief Set the lower mode nibble.
     * @param mode Mode value.
     */
    virtual void set_before_mode(u8 mode);

    /**
     * @brief Set the upper mode nibble.
     * @param mode Mode value.
     */
    virtual void set_after_mode(u8 mode);

    /**
     * @brief Report how many whole key spans the last evaluated key was past the first key.
     * @return Cycle count, negative before the first key.
     */
    virtual s32 get_cycle_count() const;

    /**
     * @brief Append a keyframe.
     * @param value Keyframe value.
     * @param key Sort key.
     * @return Append status.
     */
    virtual s32 append_key(const float* value, float key);

    /**
     * @brief Append a keyframe from an unpacked record; the base ignores it.
     * @param record Keyframe record in the track's own layout.
     */
    virtual void append_key_record(const void* record);

    /**
     * @brief Replace an indexed keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @return Replacement status.
     */
    virtual s32 set_key(s32 index, float key, const float* value);

    /**
     * @brief Insert an indexed keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @return Insertion status.
     */
    virtual s32 insert_key(s32 index, float key, const float* value);

    /**
     * @brief Read an indexed keyframe.
     * @param index Keyframe index.
     * @param key Receives the sort key.
     * @param value Receives the value.
     * @param first Receives the first auxiliary value.
     * @param second Receives the second auxiliary value.
     * @return Nonzero when the keyframe is available.
     */
    virtual s32 read_key(s32 index, float* key, float* value, float* first, float* second) const;

    /**
     * @brief Add a keyframe through the track implementation.
     * @param value Keyframe value.
     * @param key Sort key.
     */
    virtual void add_key(const float* value, float key);

    /** @brief Run the default update hook. */
    virtual void add_zero_key();

    /**
     * @brief Test whether the track contains the supplied key.
     * @param key Key to find.
     * @return Nonzero when the key exists.
     */
    virtual s32 has_key_at(float key) const;

    /**
     * @brief Return the difference between the endpoint values.
     * @param output Receives the difference.
     */
    virtual void get_total_change(float* output) const = 0;

    /**
     * @brief Wrap a key into the stored key range.
     * @param key Key to wrap.
     * @return Wrapped key.
     */
    virtual float wrap_key(float key) const;

    /**
     * @brief Return the cached value.
     * @param output Receives the cached value.
     */
    virtual void get_rate(float* output) const = 0;

    /**
     * @brief Return the span between the first and last keys.
     * @return Key span, or zero when fewer than two keys are stored.
     */
    virtual float get_span() const;

    /**
     * @brief Evaluate the track at a key.
     * @param key Evaluation key.
     * @param output Receives the evaluated value.
     */
    virtual void evaluate_to(float key, float* output);

    /**
     * @brief Return the stored keyframe count.
     * @return Keyframe count.
     */
    virtual s16 get_key_count() const;

    /** @brief Return a pooled track or delete an ordinary track. */
    virtual void release_track();

    // Slots 0x5C-0x64 in vtable order; only their positions are known.
    virtual void* get_keys();

    /** @brief Reset the sequence fields and set both modes to one. */
    virtual void reset();

    // The older Field build (1070-00) has no key capacity slot.
#ifndef SO3_FIELD_1070
#ifndef SO3_BATTLE_3253
    virtual s16 get_key_capacity();
#endif
#endif

    /**
     * @brief Handle a keyframe with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 append_key_impl(const float* value, float key);

    /**
     * @brief Handle an indexed keyframe with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 set_key_impl(s32 index, float key, const float* value);

    /**
     * @brief Handle an indexed keyframe with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 insert_key_impl(s32 index, float key, const float* value);

    /** @brief Handle a keyframe with a key; the base implementation ignores it. */
    virtual void add_key_impl(const float* value, float key);

    /**
     * @brief Return zero.
     * @return Zero.
     */
    virtual float get_zero_value() const;

    /**
     * @brief Return the value of the keyframe with the supplied key.
     * @param key Key to find.
     * @return Keyframe value, or zero when the key is absent.
     */
    virtual float find_value(float key);

    /**
     * @brief Evaluate the track at a key.
     * @param key Evaluation key.
     * @return Evaluated value.
     */
    virtual float evaluate(float key) = 0;

    // Pure virtual slot 0x84; only its position is known.
    virtual void return_to_pool() = 0;

    /**
     * @brief Wrap a key into the key span and record how many spans it was past the first key.
     * @param key Key to wrap.
     * @return Wrapped key, reflected on odd cycles in ping-pong mode.
     */
    float fold_key(float key);

    /**
     * @brief Find the keys around a key, starting from the cached search index.
     * @param key Key to place.
     * @param lower Receives the lower key index.
     * @param upper Receives the upper key index.
     * @return One when an end mode extends the first or last segment, otherwise zero.
     */
    u8 find_segment(float key, s32* lower, s32* upper);

    /**
     * @brief Release owned keyframe storage and clear the keyframe pointer.
     */
    void free_keys();

    FieldFloatKey* keys;
    FieldFloatKey single_key;
    LibTrackState state;
};

/**
 * FieldFloatTrackBase that stores its keys and resets the cached segment indices on each change, with vtable D_159420
 * in main data; Field's copy of LibFloatKeyTrack.
 */
class FieldFloatKeyTrack : public FieldFloatTrackBase
{
public:
    virtual ~FieldFloatKeyTrack()
    {
    }

    /**
     * @brief Read an indexed keyframe.
     * @param index Keyframe index.
     * @param key Optional; receives the sort key.
     * @param value Optional; receives the value.
     * @param first Unused.
     * @param second Unused.
     * @return One when the index is within the capacity, otherwise zero.
     */
    virtual s32 read_key(s32 index, float* key, float* value, float* first, float* second) const;

    /**
     * @brief Append a keyframe.
     * @param value Keyframe value.
     * @param key Sort key.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 append_key_impl(const float* value, float key);

    /**
     * @brief Replace an indexed keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 set_key_impl(s32 index, float key, const float* value);

    /**
     * @brief Insert a keyframe at an index.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 insert_key_impl(s32 index, float key, const float* value);

    /**
     * @brief Store a single keyframe in the cached key and value.
     * @param value Keyframe value.
     * @param key Sort key.
     */
    virtual void add_key_impl(const float* value, float key);
};

/** Float track that samples its keys and caches the value and its rate, with vtable D_1594B0 in main data. */
class FieldFloatTrack : public FieldFloatKeyTrack
{
public:
    virtual ~FieldFloatTrack()
    {
    }

    /** @brief Reset to a single zero keyframe at key zero, then set the lower mode to one. */
    virtual void add_zero_key();

    /** @brief Clear the word at offset 0x48 and reset the sequence. */
    virtual void reset();

    /**
     * @brief Return the difference between the endpoint values.
     * @param output Receives the difference.
     */
    virtual void get_total_change(float* output) const;

    /**
     * @brief Return the cached value.
     * @param output Receives the cached value.
     */
    virtual void get_rate(float* output) const;

    /**
     * @brief Evaluate the track at a key.
     * @param key Evaluation key.
     * @return Evaluated value.
     */
    virtual float evaluate(float key);

    FieldLinearFloatHistory history;
    float last_value;
    float rate;
};

/** FieldFloatTrack allocated from g_float_track_pool, with Lib's vtable D_177F70 (LibPooledFloatTrack's). */
class FieldPooledFloatTrack : public FieldFloatTrack
{
public:
    FieldPooledFloatTrack();

    virtual ~FieldPooledFloatTrack();

    // Slots implemented by Lib functions; only their positions are known.
    virtual void return_to_pool();
};

/**
 * FieldSlerpQuaternionKeyTrack allocated from g_slerp_quaternion_track_pool, with Lib's vtable D_177EE0
 * (LibPooledSlerpQuaternionTrack's).
 */
class FieldPooledSlerpQuaternionTrack : public FieldSlerpQuaternionKeyTrack
{
public:
    FieldPooledSlerpQuaternionTrack();

    virtual ~FieldPooledSlerpQuaternionTrack();

    // Slots implemented by Lib functions; only their positions are known.
    virtual void get_total_change(FieldVec4B* output) const;

    virtual void get_rate(FieldVec4B* output) const;

    virtual FieldVec4A evaluate(float key) const;

    virtual void return_to_pool();

    FieldSlerpQuaternionHistory history;
    u8 unkA0[0x20];
};

/**
 * FieldQuaternionCurveTrackBase allocated from g_quaternion_curve_track_pool, with Lib's vtable D_174440
 * (LibPooledQuaternionCurveTrack's).
 */
class FieldPooledQuaternionCurveTrack : public FieldQuaternionCurveTrackBase
{
public:
    FieldPooledQuaternionCurveTrack();

    virtual ~FieldPooledQuaternionCurveTrack();

    // Slots implemented by Lib functions; only their positions are known.
    virtual void get_total_change(FieldVec4B* output) const;

    virtual void get_rate(FieldVec4B* output) const;

    virtual FieldVec4A evaluate(float key) const;

    virtual void return_to_pool();

    u8 unk54[0x3C];
};

/**
 * FieldPackedQuaternionTrackBase allocated from g_quaternion_track_pool, with Lib's vtable D_1730F0 (LibPooledQuaternionTrack's).
 */
class FieldPooledPackedQuaternionTrack : public FieldPackedQuaternionTrackBase
{
public:
    FieldPooledPackedQuaternionTrack();

    virtual ~FieldPooledPackedQuaternionTrack();

    // Slots implemented by Lib functions; only their positions are known.
    virtual void get_total_change(FieldVec4B* output) const;

    virtual void get_rate(FieldVec4B* output) const;

    virtual FieldVec4A evaluate(float key) const;

    virtual void return_to_pool();

    u8 unk24[8];
};

/**
 * FieldFloatQuaternionTrackBase allocated from g_float_quaternion_track_pool, with Lib's vtable D_177BE0
 * (LibPooledFloatQuaternionTrack's).
 */
class FieldPooledFloatQuaternionTrack : public FieldFloatQuaternionTrackBase
{
public:
    FieldPooledFloatQuaternionTrack();

    virtual ~FieldPooledFloatQuaternionTrack();

    // Slots implemented by Lib functions; only their positions are known.
    virtual void get_total_change(FieldVec4B* output) const;

    virtual void get_rate(FieldVec4B* output) const;

    virtual FieldVec4A evaluate(float key) const;

    virtual void return_to_pool();

    u8 unk44[0x3C];
};

/** Release every track and the pool's owned storage. */
void field_float_track_pool_clear(LibTrackPool<FieldPooledFloatTrack>* pool);

/** Release every track and the pool's owned storage. */
void field_vector_track_pool_clear(LibTrackPool<FieldPooledVectorTrack>* pool);

/** Release every track and the pool's owned storage. */
void field_slerp_quaternion_track_pool_clear(LibTrackPool<FieldPooledSlerpQuaternionTrack>* pool);

/** Release every track and the pool's owned storage. */
void field_hermite_track_pool_clear(LibTrackPool<FieldPooledHermiteTrack>* pool);

/** Release every track and the pool's owned storage. */
void field_hermite_vector_track_pool_clear(LibTrackPool<FieldPooledHermiteVectorTrack>* pool);

/** Release every track and the pool's owned storage. */
void field_float_quaternion_track_pool_clear(LibTrackPool<FieldPooledFloatQuaternionTrack>* pool);

/** Release every track and the pool's owned storage. */
void field_quaternion_curve_track_pool_clear(LibTrackPool<FieldPooledQuaternionCurveTrack>* pool);

/** Release every track and the pool's owned storage. */
void field_packed_quaternion_track_pool_clear(LibTrackPool<FieldPooledPackedQuaternionTrack>* pool);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_float_track_pool_init(LibTrackPool<FieldPooledFloatTrack>* pool, s32 count);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_hermite_track_pool_init(LibTrackPool<FieldPooledHermiteTrack>* pool, s32 count);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_quaternion_curve_track_pool_init(LibTrackPool<FieldPooledQuaternionCurveTrack>* pool, s32 count);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_vector_track_pool_init(LibTrackPool<FieldPooledVectorTrack>* pool, s32 count);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_slerp_quaternion_track_pool_init(LibTrackPool<FieldPooledSlerpQuaternionTrack>* pool, s32 count);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_hermite_vector_track_pool_init(LibTrackPool<FieldPooledHermiteVectorTrack>* pool, s32 count);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_float_quaternion_track_pool_init(LibTrackPool<FieldPooledFloatQuaternionTrack>* pool, s32 count);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_packed_quaternion_track_pool_init(LibTrackPool<FieldPooledPackedQuaternionTrack>* pool, s32 count);

/** 32-byte keyframe of FieldSlerpQuaternionTrackBase: a key and a value at offset 0x10. */
struct FieldSlerpQuaternionKey
{
    FieldSlerpQuaternionKey();

    float key;
    FieldVec4B value;
};

/** 48-byte keyframe of FieldQuaternionCurveTrackBase: a key, a rotation and its control rotation. */
struct FieldQuaternionCurveKey
{
    FieldQuaternionCurveKey();

    float key;
    FieldVec4B value;
    FieldVec4B control;
};

/** 32-byte keyframe of FieldFloatQuaternionTrackBase: a key, two extra values and a rotation quaternion at offset 0x10. */
struct FieldFloatQuaternionKey
{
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

#endif
