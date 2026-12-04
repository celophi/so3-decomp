#ifndef SO3_OVERLAYS_LIB_QUATERNION_TRACK_H
#define SO3_OVERLAYS_LIB_QUATERNION_TRACK_H

#include "types.h"
#include "main/decode.h"

#ifdef __cplusplus

/** How a track evaluates keys outside its first and last keyframes. */
enum
{
    /** Keep the first or last value outside the key span. */
    LIB_TRACK_END_HOLD = 0,

    /** Wrap the key into the stored span. */
    LIB_TRACK_END_CYCLE = 1,

    /** Use the first value at the last segment's endpoint. */
    LIB_TRACK_END_CYCLE_TO_FIRST = 2,

    /** Reflect the key on odd cycles. */
    LIB_TRACK_END_PING_PONG = 3,

    /** Continue evaluating the first or last segment outside the span. */
    LIB_TRACK_END_EXTEND_SEGMENT = 4,

    /** Wrap the key and add the endpoint difference for each cycle. */
    LIB_TRACK_END_OFFSET_CYCLE = 5,

    /** Interpolate from the stored single key before the first array key. */
    LIB_TRACK_END_USE_PRE_START_KEY = 6
};
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00429850(void* object);
#ifdef __cplusplus
/** Set the low packed mode at its target field and record whether either mode equals four. */
void func_004297F0(void* object, u8 mode);

}
#endif

#ifdef __cplusplus

/**
 * Root of Lib's keyframe tracks, with vtable D_173180 in main data. Unlike Boot's copy, the root declares the whole
 * interface, so the float, vector and curve families share it; values travel as untyped pointers.
 */
class LibClass173180
{
public:
    virtual ~LibClass173180()
    {
    }

    /**
     * @brief Allocate storage for the requested keyframe count.
     * @param count Requested keyframe count.
     */
    virtual void allocate_keys(s32 count) = 0;

    /**
     * @brief Bind an external keyframe array.
     * @param count Keyframe count.
     * @param keys External keyframe storage.
     */
    virtual void bind_keys(s32 count, void* keys) = 0;

    /**
     * @brief Set what the track does before its first key.
     * @param mode LibTrackEndMode.
     */
    virtual void set_before_mode(u32 mode) = 0;

    /**
     * @brief Set what the track does after its last key.
     * @param mode LibTrackEndMode.
     */
    virtual void set_after_mode(u32 mode) = 0;

    /**
     * @brief Return how many key spans the last wrapped key was past the first key.
     * @return Signed cycle count.
     */
    virtual s32 get_cycle_count() const = 0;

    /**
     * @brief Append a keyframe; the root ignores it.
     * @param value Keyframe value.
     * @param in_tangent Incoming tangent, for curve tracks.
     * @param out_tangent Outgoing tangent, for curve tracks.
     * @param key Sort key.
     * @return Nonzero when the keyframe was stored.
     */
    virtual bool append_key(const void* value, const void* in_tangent, const void* out_tangent, float key);

    /**
     * @brief Append a keyframe from an unpacked record; the root ignores it.
     * @param record Keyframe record in the track's own layout.
     */
    virtual void append_key_record(const void* record);

    /**
     * @brief Replace an indexed keyframe; the root ignores it.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param in_tangent Incoming tangent, for curve tracks.
     * @param out_tangent Outgoing tangent, for curve tracks.
     * @return Nonzero when the keyframe was stored.
     */
    virtual bool replace_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent);

    /**
     * @brief Insert a keyframe at an index; the root ignores it.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param in_tangent Incoming tangent, for curve tracks.
     * @param out_tangent Outgoing tangent, for curve tracks.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 insert_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent);

    /**
     * @brief Read an indexed keyframe; the root has none.
     * @param index Keyframe index.
     * @param key Receives the sort key.
     * @param value Receives the value.
     * @param first Receives the first auxiliary value.
     * @param second Receives the second auxiliary value.
     * @return Nonzero when the keyframe is available.
     */
    virtual s32 read_key(s32 index, float* key, void* value, void* first, void* second) const;

    /**
     * @brief Store a single keyframe that applies before the key array; the root ignores it.
     * @param value Keyframe value.
     * @param in_tangent Incoming tangent, for curve tracks.
     * @param out_tangent Outgoing tangent, for curve tracks.
     * @param key Sort key.
     */
    virtual void set_single_key(const void* value, const void* in_tangent, const void* out_tangent, float key);

    /** @brief Forget the cached sample; the root has none. */
    virtual void reset_keys();

    /**
     * @brief Test whether the track has a keyframe at a key.
     * @param key Key to find.
     * @return Nonzero when the key exists.
     */
    virtual s32 has_key(float key) const = 0;

    /**
     * @brief Write the difference between the last and first key values.
     * @param output Receives the difference.
     */
    virtual void get_end_delta(void* output) const = 0;

    /**
     * @brief Wrap a key into the stored key range.
     * @param key Key to wrap.
     * @return Wrapped key.
     */
    virtual float wrap_key(float key) const = 0;

    /**
     * @brief Write how fast the value changed at the last sample, per second.
     * @param output Receives the rate.
     */
    virtual void get_value_rate(void* output) const = 0;

    /**
     * @brief Return the span between the first and last keys.
     * @return Key span, or zero when fewer than two keys are stored.
     */
    virtual float get_key_span() const = 0;

    /**
     * @brief Evaluate the track at a key.
     * @param key Evaluation key.
     * @param output Receives the value.
     */
    virtual void evaluate(float key, void* output) = 0;

    /**
     * @brief Return the stored keyframe count.
     * @return Keyframe count.
     */
    virtual s16 get_key_count() const = 0;

    /** @brief Delete the track through its virtual destructor; pooled tracks return to their pool instead. */
    virtual void release();

    /**
     * @brief Return the key storage.
     * @return Key array, or null.
     */
    virtual void* get_keys() = 0;

    /** @brief Clear the key storage, counts, modes and cached indices. */
    virtual void reset_state() = 0;

    /**
     * @brief Return the number of keys the storage can hold.
     * @return Key capacity.
     */
    virtual s16 get_key_capacity() = 0;
};
#endif

#endif
