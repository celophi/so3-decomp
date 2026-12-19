#ifndef SO3_OVERLAYS_1067_00_CURVE_TRACKS_H
#define SO3_OVERLAYS_1067_00_CURVE_TRACKS_H

#include "types.h"
#include "overlays/lib/tracks.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/vector_curve.h"

struct FieldScalarTrackRate;
struct FieldVec4A;
struct FieldVec4B;
class LibClass173180;

/** Partial receiver with a signed halfword at offset 0x3A. */
typedef struct FieldHalfword3A
{
    s16 field_quaternion_track_get_key_capacity() const;

    u8 unk00[0x3A];
    s16 unk3a;
} FieldHalfword3A;

/** Partial receiver containing sequence state at offset 0x10. */
typedef struct FieldSequenceState10
{
    void field_scalar_track_set_before_mode(u8 mode);

    void field_scalar_track_set_after_mode(u8 mode);

    s32 field_scalar_track_get_cycle_count();

    s16 field_scalar_track_get_key_count();

    s16 field_scalar_track_get_key_capacity();

    void* field_scalar_track_get_keys();

    void field_packed_track_set_before_mode(u8 mode);

    void field_packed_track_reset();

    void field_packed_track_set_after_mode(u8 mode);

    s32 field_packed_track_get_cycle_count();

    s16 field_packed_track_get_key_count();

    s16 field_packed_track_get_key_capacity();

    void* field_packed_track_get_keys();

    /**
     * @brief Allocate storage for the requested keyframe count.
     * @param count Requested keyframe count.
     */
    void field_scalar_track_allocate_keys(s32 count);

    /**
     * @brief Return the default floating-point value.
     * @return Always 0.0f.
     */
    float field_scalar_track_get_zero_value();

    /**
     * @brief Wrap a key into the stored key range.
     * @param key Key to wrap.
     * @return The key less a whole number of key spans.
     */
    float field_scalar_track_wrap_key(float key) const;

    /**
     * @brief Return the span between the first and last keys.
     * @return Last key minus first key, or zero with fewer than two entries.
     */
    float field_scalar_track_get_span() const;

    /**
     * @brief Test whether the track contains the supplied key.
     * @param key Key to find.
     * @return One when the key exists, otherwise zero.
     */
    s32 field_scalar_track_has_key_at(float key) const;

    /**
     * @brief Bind an external keyframe array.
     * @param count Keyframe count.
     * @param entries External keyframe storage.
     */
    void field_scalar_track_attach_keys(s32 count, void* entries);

    /**
     * @brief Allocate storage for the requested keyframe count.
     * @param count Requested keyframe count.
     */
    void field_packed_track_allocate_keys(s32 count);

    /**
     * @brief Bind an external keyframe array.
     * @param count Keyframe count.
     * @param entries External keyframe storage.
     */
    void field_packed_track_attach_keys(s32 count, void* entries);

    /**
     * @brief Test whether the track contains the supplied key.
     * @param key Key to find.
     * @return One when the key exists, otherwise zero.
     */
    s32 field_packed_track_has_key_at(float key) const;

    /**
     * @brief Return the span between the first and last keys.
     * @return Last key minus first key, or zero with fewer than two entries.
     */
    float field_packed_track_get_span() const;

    /**
     * @brief Wrap a key into the stored key range.
     * @param key Key to wrap.
     * @return The key less a whole number of key spans.
     */
    float field_packed_track_wrap_key(float key) const;

    u8 unk00[4];
    void* keys;
    u8 unk08[0x8];
    LibTrackState state;
} FieldSequenceState10;

/** Partial receiver containing sequence state at offset 0x20. */
typedef struct FieldSequenceState20
{
    void field_vector_track_set_before_mode(u8 mode);

    void field_vector_track_set_after_mode(u8 mode);

    s32 field_vector_track_get_cycle_count();

    s16 field_vector_track_get_key_count();

    s16 field_vector_track_get_key_capacity();

    void* field_vector_track_get_keys();

    /**
     * @brief Bind an external keyframe array.
     * @param count Keyframe count.
     * @param entries External keyframe storage.
     */
    void field_vector_track_attach_keys(s32 count, void* entries);

    /**
     * @brief Test whether the track contains the supplied key.
     * @param key Key to find.
     * @return One when the key exists, otherwise zero.
     */
    s32 field_vector_track_has_key_at(float key) const;

    /**
     * @brief Return the span between the first and last keys.
     * @return Last key minus first key, or zero with fewer than two entries.
     */
    float field_vector_track_get_span() const;

    /**
     * @brief Wrap a key into the stored key range.
     * @param key Key to wrap.
     * @return The key less a whole number of key spans.
     */
    float field_vector_track_wrap_key(float key) const;

    /**
     * @brief Allocate storage for the requested keyframe count.
     * @param count Requested keyframe count.
     */
    void field_vector_track_allocate_keys(s32 count);

    u8 unk00[4];
    void* keys;
    u8 unk08[0x18];
    LibTrackState state;
} FieldSequenceState20;

/** Partial receiver containing sequence state at offset 0x40. */
typedef struct FieldSequenceState40
{
    void field_hermite_vector_track_set_before_mode(u8 mode);

    void field_hermite_vector_track_set_after_mode(u8 mode);

    s32 field_hermite_vector_track_get_cycle_count();

    s16 field_hermite_vector_track_get_key_count();

    s16 field_hermite_vector_track_get_key_capacity();

    void* field_hermite_vector_track_get_keys();

    void field_wide_key_track_set_before_mode(u8 mode);

    void field_wide_key_track_reset();

    void field_wide_key_track_set_after_mode(u8 mode);

    s32 field_wide_key_track_get_cycle_count();

    s16 field_wide_key_track_get_key_count();

    s16 field_wide_key_track_get_key_capacity();

    void* field_wide_key_track_get_keys();

    /**
     * @brief Return the difference between the endpoint vectors.
     * @param output Receives the difference; unchanged when there are no entries.
     */
    void field_hermite_vector_track_get_total_change(FieldVec4B* output) const;

    /**
     * @brief Bind an external keyframe array.
     * @param count Keyframe count.
     * @param entries External keyframe storage.
     */
    void field_hermite_vector_track_attach_keys(s32 count, void* entries);

    /**
     * @brief Test whether the track contains the supplied key.
     * @param key Key to find.
     * @return One when the key exists, otherwise zero.
     */
    s32 field_hermite_vector_track_has_key_at(float key) const;

    /**
     * @brief Return the span between the first and last keys.
     * @return Last key minus first key, or zero with fewer than two entries.
     */
    float field_hermite_vector_track_get_span() const;

    /**
     * @brief Wrap a key into the stored key range.
     * @param key Key to wrap.
     * @return The key less a whole number of key spans.
     */
    float field_hermite_vector_track_wrap_key(float key) const;

    /**
     * @brief Allocate storage for the requested keyframe count.
     * @param count Requested keyframe count.
     */
    void field_hermite_vector_track_allocate_keys(s32 count);

    /**
     * @brief Allocate storage for the requested keyframe count.
     * @param count Requested keyframe count.
     */
    void field_wide_key_track_allocate_keys(s32 count);

    /**
     * @brief Bind an external keyframe array.
     * @param count Keyframe count.
     * @param entries External keyframe storage.
     */
    void field_wide_key_track_attach_keys(s32 count, void* entries);

    /**
     * @brief Test whether the track contains the supplied key.
     * @param key Key to find.
     * @return One when the key exists, otherwise zero.
     */
    s32 field_wide_key_track_has_key_at(float key) const;

    /**
     * @brief Return the span between the first and last keys.
     * @return Last key minus first key, or zero with fewer than two entries.
     */
    float field_wide_key_track_get_span() const;

    /**
     * @brief Wrap a key into the stored key range.
     * @param key Key to wrap.
     * @return The key less a whole number of key spans.
     */
    float field_wide_key_track_wrap_key(float key) const;

    u8 unk00[4];
    void* keys;
    u8 unk08[0x38];
    LibTrackState state;
} FieldSequenceState40;

/** Partial receiver containing sequence state at offset 0x30. */
typedef struct FieldSequenceState30
{
    s32 field_quaternion_track_get_cycle_count();

    s16 field_quaternion_track_get_key_count();

    void* field_quaternion_track_get_keys();

    s32 field_key_first_track_get_cycle_count();

    s16 field_key_first_track_get_key_count();

    s16 field_key_first_track_get_key_capacity();

    void* field_key_first_track_get_keys();

    /**
     * @brief Wrap a key into the stored key range.
     * @param key Key to wrap.
     * @return The key less a whole number of key spans.
     */
    float field_quaternion_track_wrap_key(float key) const;

    /**
     * @brief Return the span between the first and last keys.
     * @return Last key minus first key, or zero with fewer than two entries.
     */
    float field_quaternion_track_get_span() const;

    /**
     * @brief Test whether the track contains the supplied key.
     * @param key Key to find.
     * @return One when the key exists, otherwise zero.
     */
    s32 field_quaternion_track_has_key_at(float key) const;

    /**
     * @brief Bind an external keyframe array.
     * @param count Keyframe count.
     * @param entries External keyframe storage.
     */
    void field_quaternion_track_attach_keys(s32 count, void* entries);

    /**
     * @brief Allocate storage for the requested keyframe count.
     * @param count Requested keyframe count.
     */
    void field_quaternion_track_allocate_keys(s32 count);

    /**
     * @brief Allocate storage for the requested keyframe count.
     * @param count Requested keyframe count.
     */
    void field_key_first_track_allocate_keys(s32 count);

    /**
     * @brief Wrap a key into the stored key range.
     * @param key Key to wrap.
     * @return The key less a whole number of key spans.
     */
    float field_key_first_track_wrap_key(float key) const;

    /**
     * @brief Return the span between the first and last keys.
     * @return Last key minus first key, or zero with fewer than two entries.
     */
    float field_key_first_track_get_span() const;

    /**
     * @brief Test whether the track contains the supplied key.
     * @param key Key to find.
     * @return One when the key exists, otherwise zero.
     */
    s32 field_key_first_track_has_key_at(float key) const;

    /**
     * @brief Bind an external keyframe array.
     * @param count Keyframe count.
     * @param entries External keyframe storage.
     */
    void field_key_first_track_attach_keys(s32 count, void* entries);

    u8 unk00[4];
    void* keys;
    u8 unk08[0x28];
    LibTrackState state;
} FieldSequenceState30;

/** Four words reset together by several sequence callbacks. */
typedef struct FieldResetWords00
{
    void field_quaternion_track_get_zero_value();

    void field_vector_track_get_zero_value();

    void field_hermite_vector_track_get_zero_value();

    void field_wide_key_track_get_zero_value();

    void field_key_first_track_get_zero_value();

    void field_packed_track_get_zero_value();

    u32 words[4];
} FieldResetWords00;

/** Partial receiver with a value array and signed selector. */
typedef struct FieldScalarTrackSamples
{
    void field_scalar_track_get_total_change(float* output);

    u8 unk00[4];
    float* values;
    u8 unk08[0x10];
    s16 index;
} FieldScalarTrackSamples;
/** Partial sequence receiver containing a vector at offset 0xA0. */
typedef struct FieldVectorTrackRate
{
    void field_vector_track_get_rate(FieldVec4B* output);

    u8 unk00[0xA0];
    FieldVec4A rate;
} FieldVectorTrackRate;

/** Partial sequence receiver containing a vector at offset 0xC0. */
typedef struct FieldHermiteVectorTrackRate
{
    void field_hermite_vector_track_get_rate(FieldVec4B* output);

    u8 unk00[0xC0];
    FieldVec4A rate;
} FieldHermiteVectorTrackRate;

/**
 * @brief Release a vector channel's owned entry array and clear its array pointer.
 * @param channel Vector channel.
 */
void free_channel_keys(LibClass173180* channel);

/**
 * @brief Clear the entry array pointer, counters and flags, and set both nibbles and the three halfword indices to their initial values.
 * @param object Receiver to reset.
 */
void field_quaternion_track_reset(LibSlerpQuaternionTrackBase* object);

/**
 * @brief Copy the receiver's float at offset 0x4C to an output location.
 * @param object Receiver containing the float.
 * @param output Destination for the value.
 */
void field_scalar_track_get_rate(const FieldScalarTrackRate* object, float* output);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 field_hermite_vector_track_append_key_impl(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 field_hermite_vector_track_set_key_impl(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 field_hermite_vector_track_insert_key_impl(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void field_hermite_vector_track_add_key_impl(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void field_scalar_track_add_key_impl(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 field_scalar_track_insert_key_impl(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 field_scalar_track_set_key_impl(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 field_scalar_track_append_key_impl(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void field_vector_track_add_key_impl(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 field_vector_track_insert_key_impl(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 field_vector_track_set_key_impl(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 field_vector_track_append_key_impl(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void field_quaternion_track_add_key_impl(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 field_quaternion_track_insert_key_impl(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 field_quaternion_track_set_key_impl(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 field_quaternion_track_append_key_impl(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 field_wide_key_track_append_key_impl(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 field_wide_key_track_set_key_impl(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 field_wide_key_track_insert_key_impl(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void field_wide_key_track_add_key_impl(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 field_key_first_track_append_key_impl(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 field_key_first_track_set_key_impl(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 field_key_first_track_insert_key_impl(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void field_key_first_track_add_key_impl(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 field_packed_track_append_key_impl(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 field_packed_track_set_key_impl(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 field_packed_track_insert_key_impl(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void field_packed_track_add_key_impl(void* object);

/**
 * Partial keyframe class sharing vtable D_177C70 with the resident library.
 * The Field array constructor installs FieldHermiteTrack before this table;
 * its additional virtual handlers are not declared yet.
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
};

/** Partial fixed pool of tracks with a bitmap of used slots. */
template <class T>
struct FieldTrackPool
{
    /**
     * @brief Take a free track, searching round from the slot handed out last.
     * @return The track with its state reset, or null when every slot is used.
     */
    T* allocate()
    {
        s32 index = search_index;
        s32 track_count = count;

        if (index >= track_count)
        {
            index = 0;
        }

        for (s32 i = 0; i < track_count; i++)
        {
            if (!((used[(u32)index >> 6] >> (index & 0x3F)) & 1))
            {
                search_index = index;
                reset_pooled_track(items[index]);
                used[(u32)index >> 6] |= 1LL << (index & 0x3F);
                return &items[index];
            }

            if (++index >= track_count)
            {
                index = 0;
            }
        }

        return 0;
    }

    s32 count;
    s32 search_index;
    T* items;
    s32 capacity;
    s32 words;
    u64* used;
    bool external;
};

/** Partial object with vtable D_159950 in main data; its vtable pointer follows its data at offset 0x1C. */
class FieldQuaternionHistoryState
{
public:
    FieldVec4B unk00;
    s16 sample_count;
    s16 next_index;
    u32 unk14;
    u32 unk18;

    /** @brief Construct the object with its state cleared. */
    FieldQuaternionHistoryState();

    /** @brief Forget the stored samples. */
    void clear_samples();

    /** @brief Default handler that performs no work. */
    virtual void func_002BAE60();
};

/** Two-sample quaternion history with vtable D_1599C0 in main data; how it blends is left to the derived class. */
class FieldQuaternionHistory : public FieldQuaternionHistoryState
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
    virtual void add_sample(float key, const FieldVec4A* value);

    FieldVec4B values[2];
    float keys[2];
};

/** FieldQuaternionHistory that slerps, with vtable D_1781C0 in main data; its methods are lib's. */
class FieldSlerpHistory : public FieldQuaternionHistory
{
public:
    FieldSlerpHistory()
    {
    }

    /** @brief Lib's empty slot 8 handler. */
    virtual void func_002BAE60();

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
    virtual void add_sample(float key, const FieldVec4A* value);

    /**
     * @brief Slerp the two stored quaternions at a key and report the blend.
     * @param key Evaluation key.
     * @param blend Receives the blend factor when not null.
     * @return Interpolated quaternion.
     */
    virtual FieldVec4B sample_with_blend(float key, float* blend);
};

/** Partial object with vtable D_159940 in main data; its vtable pointer follows its data at offset 0x1C. */
class FieldVectorHistoryState
{
public:
    FieldVec4B unk00;
    s16 sample_count;
    s16 next_index;
    u32 unk14;
    u32 unk18;

    /** @brief Construct the object with its state cleared. */
    FieldVectorHistoryState();

    /** @brief Forget the stored samples. */
    void clear_samples();

    /** @brief Default handler that performs no work. */
    virtual void func_002BAE70();
};

/** Two-sample vector history with vtable D_1599A0 in main data; how it blends is left to the derived class. */
class FieldVectorHistory : public FieldVectorHistoryState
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
    virtual void add_sample(float key, const FieldVec4A* value);

    FieldVec4B values[2];
    float keys[2];
};

/** FieldVectorHistory that blends xyz linearly, with vtable D_1781E0 in main data; its methods are lib's. */
class FieldLinearVectorHistory : public FieldVectorHistory
{
public:
    FieldLinearVectorHistory()
    {
    }

    /** @brief Lib's empty slot 8 handler. */
    virtual void func_002BAE70();

    /**
     * @brief Blend the two stored vectors' xyz linearly at a key.
     * @param key Evaluation key.
     * @return Blended vector.
     */
    virtual FieldVec4B sample(float key);
};

/** Partial object with vtable D_159930 in main data; its vtable pointer follows its data at offset 0x10. */
class FieldScalarHistoryState
{
public:
    s32 unk00;
    s16 sample_count;
    s16 next_index;
    u32 unk08;
    u32 unk0c;

    /** @brief Construct the object with its state cleared. */
    FieldScalarHistoryState();

    /** @brief Forget the stored samples. */
    void clear_samples();

    /** @brief Default handler that performs no work. */
    virtual void func_002BAE80();
};

/** Two-sample scalar history with vtable D_159980 in main data; how it blends is left to the derived class. */
class FieldScalarHistory : public FieldScalarHistoryState
{
public:
    /** @brief Construct the object and clear the word at offset 0. */
    FieldScalarHistory();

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
    virtual void add_sample(const float* value, float key);

    float values[2];
    float keys[2];
};

/** FieldScalarHistory that blends linearly, with vtable D_178200 in main data; its methods are lib's. */
class FieldLinearScalarHistory : public FieldScalarHistory
{
public:
    FieldLinearScalarHistory()
    {
    }

    /** @brief Lib's empty slot 8 handler. */
    virtual void func_002BAE80();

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
    virtual void push_sample(float key, float value);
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

/** Partial vector-keyframe base with root table D_1595D0, derived directly from FieldTrackRoot. */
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
     * @brief Run the default track hook.
     */
    virtual void func_001DF220();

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

    virtual s16 get_key_capacity();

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

    /**
     * @brief Append a keyframe.
     * @param value Keyframe value.
     * @param first First auxiliary vector.
     * @param second Second auxiliary vector.
     * @param key Sort key.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 append_tangent_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key) = 0;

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
    void field_hermite_vector_track_free_keys();

    /** @brief Forward a vector set with a key to slot 0x68. */
    s32 field_hermite_vector_track_append_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /** @brief Forward an indexed vector set with a key to slot 0x6C. */
    s32 field_hermite_vector_track_set_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /** @brief Forward an indexed vector set with a key to slot 0x70. */
    s32 field_hermite_vector_track_insert_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /** @brief Forward a vector set with a key to slot 0x74. */
    void field_hermite_vector_track_add_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    void* keys;
    u8 unk08[8];
    FieldHermiteVectorKey single_key;
    LibTrackState state;
};

/**
 * Partial FieldHermiteVectorTrackBase with vtable D_159090 in main data. It caches vectors
 * at offsets 0xB0 and 0xC0; its overrides are not declared yet.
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

/** Partial FieldHermiteVectorTrack with vtable D_159130 in main data, allocated from a pool. */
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
 * Partial vector-keyframe base with root table D_159780, derived directly from
 * FieldTrackRoot. Its slots mirror FieldHermiteVectorTrackBase's, with 16-byte entries with the key in the fourth component, and sequence state at offset 0x20.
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
     * @brief Run the default track hook.
     */
    virtual void func_001DF220();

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

    virtual s16 get_key_capacity();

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
    void field_vector_track_free_keys();

    /** @brief Forward a vector set with a key to slot 0x74. */
    void field_vector_track_add_key(const FieldVec4A* value, float key);

    /** @brief Forward an indexed vector insertion to slot 0x70. */
    s32 field_vector_track_insert_key(s32 index, float key, const FieldVec4A* value);

    /** @brief Forward an indexed vector replacement to slot 0x6C. */
    s32 field_vector_track_set_key(s32 index, float key, const FieldVec4A* value);

    /** @brief Forward a vector set with a key to slot 0x68. */
    s32 field_vector_track_append_key(const FieldVec4A* value, float key);

    void* keys;
    u8 unk08[8];
    FieldVec4B single_key;
    LibTrackState state;
};

/**
 * Partial FieldVectorTrackBase with vtable D_159270 in main data. It stores the
 * keyframes itself and resets the cached segment indices on each change.
 */
class FieldStoredVectorTrack : public FieldVectorTrackBase
{
public:
    virtual ~FieldStoredVectorTrack()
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

/** Partial FieldStoredVectorTrack with vtable D_159300 in main data and cached vectors at offsets 0x90 and 0xA0. */
class FieldVectorTrack : public FieldStoredVectorTrack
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

/** Partial FieldVectorTrack with vtable D_159390 in main data, allocated from a pool. */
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
 * Partial vector-keyframe base with root table D_159810, derived directly from
 * FieldTrackRoot. Its slots mirror FieldHermiteVectorTrackBase's, with 32-byte entries with the key first, and sequence state at offset 0x30.
 */
class FieldQuaternionTrackBase : public FieldTrackRoot
{
public:
    /** @brief Clear the pooled flag and reset the sequence. */
    FieldQuaternionTrackBase();

    /**
     * @brief Release the track storage.
     */
    virtual ~FieldQuaternionTrackBase();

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
     * @brief Run the default track hook.
     */
    virtual void func_001DF220();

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

    virtual void reset();

    virtual s16 get_key_capacity();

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

    /** @brief Forward a vector set with a key to slot 0x74. */
    void field_quaternion_track_add_key(const FieldVec4A* value, float key);

    /** @brief Forward an indexed vector insertion to slot 0x70. */
    s32 field_quaternion_track_insert_key(s32 index, float key, const FieldVec4A* value);

    /** @brief Forward an indexed vector replacement to slot 0x6C. */
    s32 field_quaternion_track_set_key(s32 index, float key, const FieldVec4A* value);

    /** @brief Forward a vector set with a key to slot 0x68. */
    s32 field_quaternion_track_append_key(const FieldVec4A* value, float key);

    void* keys;
    u8 unk08[8];
    float single_key;
    u8 unk14[0xC];
    FieldVec4B single_value;
    LibTrackState state;
};

/**
 * Partial FieldQuaternionTrackBase with vtable D_1591E0 in main data. It stores the
 * keyframes itself and resets the cached segment indices on each change.
 */
class FieldStoredQuaternionTrack : public FieldQuaternionTrackBase
{
public:
    virtual ~FieldStoredQuaternionTrack()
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
 * Partial vector-keyframe base with root table D_1598A0, derived directly from
 * FieldTrackRoot. Its slots mirror FieldHermiteVectorTrackBase's, with 48-byte entries with the key first, and sequence state at offset 0x40.
 */
class FieldWideKeyTrackBase : public FieldTrackRoot
{
public:
    /** @brief Clear the pooled flag and reset the sequence. */
    FieldWideKeyTrackBase();

    /**
     * @brief Release the track storage.
     */
    virtual ~FieldWideKeyTrackBase();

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
     * @brief Run the default track hook.
     */
    virtual void func_001DF220();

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

    virtual s16 get_key_capacity();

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
    void field_wide_key_track_free_keys();

    /** @brief Forward a vector set with a key to slot 0x68. */
    s32 field_wide_key_track_append_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /** @brief Forward an indexed vector replacement to slot 0x6C. */
    s32 field_wide_key_track_set_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /** @brief Forward an indexed vector insertion to slot 0x70. */
    s32 field_wide_key_track_insert_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /** @brief Forward a vector set with a key to slot 0x74. */
    void field_wide_key_track_add_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    void* keys;
    u8 unk08[0x38];
    LibTrackState state;
};

/**
 * Partial vector-keyframe base with root table D_159540, derived directly from
 * FieldTrackRoot. Its slots mirror FieldHermiteVectorTrackBase's, with 8-byte compressed entries with a halfword key at offset 6, and sequence state at offset
 * 0x10.
 */
class FieldPackedTrackBase : public FieldTrackRoot
{
public:
    /** @brief Clear the pooled flag and reset the sequence. */
    FieldPackedTrackBase();

    /**
     * @brief Release the track storage.
     */
    virtual ~FieldPackedTrackBase();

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
     * @brief Run the default track hook.
     */
    virtual void func_001DF220();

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

    virtual s16 get_key_capacity();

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
    void field_packed_track_free_keys();

    /** @brief Forward a vector set with a key to slot 0x68. */
    s32 field_packed_track_append_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /** @brief Forward an indexed vector replacement to slot 0x6C. */
    s32 field_packed_track_set_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /** @brief Forward an indexed vector insertion to slot 0x70. */
    s32 field_packed_track_insert_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /** @brief Forward a vector set with a key to slot 0x74. */
    void field_packed_track_add_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    void* keys;
    u8 unk08[0x8];
    LibTrackState state;
};

/**
 * Partial vector-keyframe base with root table D_159660, derived directly from
 * FieldTrackRoot. Its slots mirror FieldHermiteVectorTrackBase's, with 32-byte entries with the key first, and sequence state at offset 0x30.
 */
class FieldKeyFirstTrackBase : public FieldTrackRoot
{
public:
    /** @brief Clear the pooled flag and reset the sequence. */
    FieldKeyFirstTrackBase();

    /**
     * @brief Release the track storage.
     */
    virtual ~FieldKeyFirstTrackBase();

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
     * @brief Run the default track hook.
     */
    virtual void func_001DF220();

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

    virtual s16 get_key_capacity();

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
    void field_key_first_track_free_keys();

    /** @brief Forward a vector set with a key to slot 0x68. */
    s32 field_key_first_track_append_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /** @brief Forward an indexed vector replacement to slot 0x6C. */
    s32 field_key_first_track_set_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /** @brief Forward an indexed vector insertion to slot 0x70. */
    s32 field_key_first_track_insert_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /** @brief Forward a vector set with a key to slot 0x74. */
    void field_key_first_track_add_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    void* keys;
    u8 unk08[0x28];
    LibTrackState state;
};

/** 8-byte scalar keyframe of FieldScalarTrackBase: a key followed by its value. */
struct FieldScalarKey
{
    /**
     * @brief Copy the key and value.
     * @param entry Entry to copy.
     * @return This entry.
     */
    FieldScalarKey& operator=(const FieldScalarKey& entry)
    {
        key = entry.key;
        value = entry.value;
        return *this;
    }

    float key;
    float value;
};

/**
 * Partial scalar-keyframe base with root table D_1596F0, derived directly from
 * FieldTrackRoot. Its slots mirror FieldHermiteVectorTrackBase's, with 8-byte {key, value}
 * entries and float values; D_159420 derives from it.
 */
class FieldScalarTrackBase : public FieldTrackRoot
{
public:
    /** @brief Clear the pooled flag and reset the sequence. */
    FieldScalarTrackBase();

    /** @brief Release the track storage. */
    virtual ~FieldScalarTrackBase();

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
     * @brief Append a keyframe.
     * @param value Keyframe value.
     * @param key Sort key.
     * @return Append status.
     */
    virtual s32 append_key(const float* value, float key);

    /** @brief Run the default track hook. */
    virtual void func_001DF220();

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

    virtual s16 get_key_capacity();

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
    void field_scalar_track_free_keys();

    /** @brief Forward a keyframe with a key to slot 0x74. */
    void field_scalar_track_add_key(const float* value, float key);

    /** @brief Forward an indexed keyframe insertion to slot 0x70. */
    s32 field_scalar_track_insert_key(s32 index, float key, const float* value);

    /** @brief Forward an indexed keyframe replacement to slot 0x6C. */
    s32 field_scalar_track_set_key(s32 index, float key, const float* value);

    /** @brief Forward a keyframe with a key to slot 0x68. */
    s32 field_scalar_track_append_key(const float* value, float key);

    FieldScalarKey* keys;
    FieldScalarKey single_key;
    LibTrackState state;
};

/**
 * Partial FieldScalarTrackBase with vtable D_159420 in main data. It stores the
 * keyframes itself and resets the cached segment indices on each change.
 */
class FieldStoredScalarTrack : public FieldScalarTrackBase
{
public:
    virtual ~FieldStoredScalarTrack()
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

/** Partial FieldStoredScalarTrack with vtable D_1594B0 in main data and a cached value at offset 0x4C. */
class FieldScalarTrack : public FieldStoredScalarTrack
{
public:
    virtual ~FieldScalarTrack()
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

    FieldLinearScalarHistory history;
    float last_value;
    float rate;
};

/** Partial FieldScalarTrack with vtable D_177F70 in main data; its other slots are Lib functions. */
class FieldPooledScalarTrack : public FieldScalarTrack
{
public:
    FieldPooledScalarTrack();

    virtual ~FieldPooledScalarTrack();

    // Slots implemented by Lib functions; only their positions are known.
    virtual void return_to_pool();
};

/** Partial FieldStoredQuaternionTrack with vtable D_177EE0 in main data; its other slots are Lib functions. */
class FieldPooledQuaternionTrack : public FieldStoredQuaternionTrack
{
public:
    FieldPooledQuaternionTrack();

    virtual ~FieldPooledQuaternionTrack();

    // Slots implemented by Lib functions; only their positions are known.
    virtual void get_total_change(FieldVec4B* output) const;

    virtual void get_rate(FieldVec4B* output) const;

    virtual FieldVec4A evaluate(float key) const;

    virtual void return_to_pool();

    FieldSlerpHistory history;
    u8 unkA0[0x20];
};

/** Partial FieldWideKeyTrackBase with vtable D_174440 in main data; its other slots are Lib functions. */
class FieldPooledWideKeyTrack : public FieldWideKeyTrackBase
{
public:
    FieldPooledWideKeyTrack();

    virtual ~FieldPooledWideKeyTrack();

    // Slots implemented by Lib functions; only their positions are known.
    virtual void get_total_change(FieldVec4B* output) const;

    virtual void get_rate(FieldVec4B* output) const;

    virtual FieldVec4A evaluate(float key) const;

    virtual void return_to_pool();

    u8 unk54[0x3C];
};

/** Partial FieldPackedTrackBase with vtable D_1730F0 in main data; its other slots are Lib functions. */
class FieldPooledPackedTrack : public FieldPackedTrackBase
{
public:
    FieldPooledPackedTrack();

    virtual ~FieldPooledPackedTrack();

    // Slots implemented by Lib functions; only their positions are known.
    virtual void get_total_change(FieldVec4B* output) const;

    virtual void get_rate(FieldVec4B* output) const;

    virtual FieldVec4A evaluate(float key) const;

    virtual void return_to_pool();

    u8 unk24[8];
};

/** Partial FieldKeyFirstTrackBase with vtable D_177BE0 in main data; its other slots are Lib functions. */
class FieldPooledKeyFirstTrack : public FieldKeyFirstTrackBase
{
public:
    FieldPooledKeyFirstTrack();

    virtual ~FieldPooledKeyFirstTrack();

    // Slots implemented by Lib functions; only their positions are known.
    virtual void get_total_change(FieldVec4B* output) const;

    virtual void get_rate(FieldVec4B* output) const;

    virtual FieldVec4A evaluate(float key) const;

    virtual void return_to_pool();

    u8 unk44[0x3C];
};

/** Release every track and the pool's owned storage. */
void field_scalar_track_pool_clear(FieldTrackPool<FieldPooledScalarTrack>* pool);

/** Release every track and the pool's owned storage. */
void field_vector_track_pool_clear(FieldTrackPool<FieldPooledVectorTrack>* pool);

/** Release every track and the pool's owned storage. */
void field_quaternion_track_pool_clear(FieldTrackPool<FieldPooledQuaternionTrack>* pool);

/** Release every track and the pool's owned storage. */
void field_hermite_track_pool_clear(FieldTrackPool<FieldPooledHermiteTrack>* pool);

/** Release every track and the pool's owned storage. */
void field_hermite_vector_track_pool_clear(FieldTrackPool<FieldPooledHermiteVectorTrack>* pool);

/** Release every track and the pool's owned storage. */
void field_key_first_track_pool_clear(FieldTrackPool<FieldPooledKeyFirstTrack>* pool);

/** Release every track and the pool's owned storage. */
void field_wide_key_track_pool_clear(FieldTrackPool<FieldPooledWideKeyTrack>* pool);

/** Release every track and the pool's owned storage. */
void field_packed_track_pool_clear(FieldTrackPool<FieldPooledPackedTrack>* pool);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_scalar_track_pool_init(FieldTrackPool<FieldPooledScalarTrack>* pool, s32 count);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_hermite_track_pool_init(FieldTrackPool<FieldPooledHermiteTrack>* pool, s32 count);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_wide_key_track_pool_init(FieldTrackPool<FieldPooledWideKeyTrack>* pool, s32 count);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_vector_track_pool_init(FieldTrackPool<FieldPooledVectorTrack>* pool, s32 count);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_quaternion_track_pool_init(FieldTrackPool<FieldPooledQuaternionTrack>* pool, s32 count);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_hermite_vector_track_pool_init(FieldTrackPool<FieldPooledHermiteVectorTrack>* pool, s32 count);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_key_first_track_pool_init(FieldTrackPool<FieldPooledKeyFirstTrack>* pool, s32 count);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_packed_track_pool_init(FieldTrackPool<FieldPooledPackedTrack>* pool, s32 count);

#endif
