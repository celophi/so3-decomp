#include "include_asm.h"
#include "overlays/lib/movie_player.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/lib.h"
#include "overlays/lib/light_glare.h"
#include "main/resident_data.h"
#include "ee.h"
#include "overlays/lib/image_capture.h"
#include "vu0.h"
#include "clamp.h"
#include "angle.h"
#include "main/utility.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/link_vu0.h"
#include "overlays/lib/link_system_vu0.h"
#include "overlays/lib/light_random.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/direction_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/blend_transform.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/particle_grid.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/light_vu0.h"
#include "overlays/lib/memory_card.h"
#include "overlays/lib/occluder_vu0.h"
#include "overlays/lib/ripple_vu0.h"
#include "sdk/main/libmc_0012BB10.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "main/sound_set.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_0013C6D0.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/resource_queue.h"

typedef struct PackedModePair
{
    u8 lowMode : 4;
    u8 highMode : 4;
    u8 hasModeFour : 1;
    u8 unk01_1_7 : 7;
} PackedModePair;

typedef struct PackedModesOwner
{
    u8 unk00[0x22];
    PackedModePair at22;
} PackedModesOwner;

/** @brief Detach and destroy the image capture, if there is one. */
inline void LibClass1728A0::release_capture()
{
    if (capture)
    {
        lib_object_detach_owner(capture);
        capture->destroy();
        capture = 0;
    }
}

/** @brief Destroy the list receiver and its embedded sentinel. */
inline LibListReceiver::~LibListReceiver()
{
}

/**
 * @brief Decode a packed keyframe rotation, rebuilding w.
 * @param entry Keyframe.
 * @return Rotation.
 */
static inline FieldVec4B decoded_rotation(const LibQuaternionTrackKey* entry)
{
    FieldVec4A value;
    vu0_decode_short_quaternion(entry);
    vu0_store_decoded_quaternion(&value);
    return value;
}

/**
 * @brief Subtract two rotations, all four components.
 * @param left Rotation to subtract from.
 * @param right Rotation to subtract.
 * @return left - right.
 */
static inline FieldVec4B rotation_difference(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B value;
    value.x = left.x - right.x;
    value.y = left.y - right.y;
    value.z = left.z - right.z;
    value.w = left.w - right.w;
    return value;
}

/**
 * @brief Pack a unit rotation's x, y and z into 1.15 fixed point, negated when w is negative so w can be rebuilt.
 * @param value Rotation.
 * @param x Receives the packed x.
 * @param y Receives the packed y.
 * @param z Receives the packed z.
 */
static inline void pack_rotation(const FieldVec4A* value, s32& x, s32& y, s32& z)
{
    x = value->x * 32768.0f;
    y = value->y * 32768.0f;
    z = value->z * 32768.0f;

    if (value->w < 0.0f)
    {
        x = -x;
        y = -y;
        z = -z;
    }

    x = clamp_high(x, 0x7FFF);
    y = clamp_high(y, 0x7FFF);
    z = clamp_high(z, 0x7FFF);
    x = clamp_low(x, -0x8000);
    y = clamp_low(y, -0x8000);
    z = clamp_low(z, -0x8000);
}

/**
 * @brief Append a keyframe through append_rotation.
 * @param value Keyframe rotation.
 * @param first Unused.
 * @param second Unused.
 * @param key Sort key.
 * @return Nonzero when the keyframe was stored.
 */
bool LibPooledQuaternionTrack::append_key(const void* value, const void* first, const void* second, float key)
{
    return append_rotation(static_cast<const FieldVec4A*>(value), key);
}

/**
 * @brief Replace a keyframe through replace_rotation.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe rotation.
 * @param first Unused.
 * @param second Unused.
 * @return Nonzero when the keyframe was stored.
 */
bool LibPooledQuaternionTrack::replace_key(s32 index, float key, const void* value, const void* first, const void* second)
{
    return replace_rotation(index, key, static_cast<const FieldVec4A*>(value));
}

/**
 * @brief Insert a keyframe through insert_rotation.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe rotation.
 * @param first Unused.
 * @param second Unused.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibPooledQuaternionTrack::insert_key(s32 index, float key, const void* value, const void* first, const void* second)
{
    return insert_rotation(index, key, static_cast<const FieldVec4A*>(value));
}

/**
 * @brief Store a single keyframe through on_set_single_key.
 * @param value Keyframe rotation.
 * @param first Unused.
 * @param second Unused.
 * @param key Sort key.
 */
void LibPooledQuaternionTrack::set_single_key(const void* value, const void* first, const void* second, float key)
{
    on_set_single_key(static_cast<const FieldVec4A*>(value), key);
}

/**
 * @brief Report how fast the sampled rotation was changing; this track always reports zero.
 * @param output Receives the rate.
 */
void LibPooledQuaternionTrack::get_value_rate(void* output) const
{
    *(unsigned __int128*)output = 0;
}

/** @brief Give the track back to g_quaternion_track_pool when it came from one, otherwise delete it. */
void LibPooledQuaternionTrack::release()
{
    if (this != 0)
    {
        if (state.pooled)
        {
            LibQuaternionTrackBase::free_keys();
            quaternion_track_pool_free(g_quaternion_track_pool, this);
        }
        else
        {
            delete this;
        }
    }
}

/** @brief Cycle past the ends, then reset to a single zero keyframe at key zero. */
void LibPooledQuaternionTrack::reset_keys()
{
    set_before_mode(LIB_TRACK_END_CYCLE);
    FieldVec4A zero(0.0f, 0.0f, 0.0f, 0.0f);
    on_set_single_key(&zero, 0.0f);
}

/** @brief Destroy the track. */
LibPooledQuaternionTrack::~LibPooledQuaternionTrack()
{
}

/** Set the low packed mode at 0x22 and record whether either mode equals four. */
void func_004297F0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at22.lowMode = mode;
    receiver->at22.hasModeFour = receiver->at22.lowMode == 4 || receiver->at22.highMode == 4;
}

void func_00429850(void* object)
{
}

/**
 * @brief Write the difference between the last and first key rotations, all four components.
 * @param output Receives the difference.
 */
void LibPooledQuaternionTrack::get_end_delta(void* output) const
{
    *static_cast<FieldVec4B*>(output) = rotation_difference(decoded_rotation(&key_array[state.key_count - 1]), decoded_rotation(key_array));
}

/**
 * @brief Pack a rotation into the cached single key, and use it before the first key.
 * @param value Keyframe rotation.
 * @param key Sort key.
 */
void LibPooledQuaternionTrack::on_set_single_key(const FieldVec4A* value, float key)
{
    s32 x;
    s32 y;
    s32 z;

    set_before_mode(LIB_TRACK_END_USE_PRE_START_KEY);
    pack_rotation(value, x, y, z);
    single_key.packed_rotation[0] = x;
    single_key.packed_rotation[1] = y;
    single_key.packed_rotation[2] = z;
    single_key.key = key;
}

/** @brief Leave the element uninitialized. */
inline LibClass173490Entry::LibClass173490Entry()
{
}

/**
 * @brief Read an indexed keyframe, unpacking its rotation.
 * @param index Keyframe index.
 * @param key Receives the sort key, or null.
 * @param value Receives the rotation, or null; w is rebuilt from x, y and z.
 * @param first Unused.
 * @param second Unused.
 * @return One when the index is within the capacity, otherwise zero.
 */
s32 LibPooledQuaternionTrack::read_key(s32 index, float* key, void* value, void* first, void* second) const
{
    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = key_array[index].get_key();
    }

    if (value)
    {
        FieldVec4A* rotation = static_cast<FieldVec4A*>(value);
        rotation->x = (1.0f / 32768.0f) * key_array[index].packed_rotation[0];
        rotation->y = (1.0f / 32768.0f) * key_array[index].packed_rotation[1];
        rotation->z = (1.0f / 32768.0f) * key_array[index].packed_rotation[2];
        float y = rotation->y;
        float x = rotation->x;
        float z = rotation->z;
        y *= y;
        x *= x;
        float w_squared = 1.0f - (x + y + z * z);
        rotation->w = __sqrt(w_squared, w_squared);
    }

    return 1;
}

/**
 * @brief Shift the later keyframes up and pack a rotation at an index.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe rotation.
 * @return One when the index is a stored key and there was room, otherwise zero.
 */
s32 LibPooledQuaternionTrack::insert_rotation(s32 index, float key, const FieldVec4A* value)
{
    s32 i;

    if (index >= state.key_count)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    for (i = state.key_count; i > index; i--)
    {
        key_array[i] = key_array[i - 1];
    }

    s32 x = 32768.0f * value->x;
    s32 y = 32768.0f * value->y;
    s32 z = 32768.0f * value->z;

    if (value->w < 0.0f)
    {
        x = -x;
        y = -y;
        z = -z;
    }

    x = clamp_high(x, 32767);
    y = clamp_high(y, 32767);
    z = clamp_high(z, 32767);
    x = clamp_low(x, -32768);
    y = clamp_low(y, -32768);
    z = clamp_low(z, -32768);
    key_array[index].packed_rotation[0] = x;
    key_array[index].packed_rotation[1] = y;
    key_array[index].packed_rotation[2] = z;
    key_array[index].set_key(key);

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].get_key();
    }

    state.key_count++;
    return 1;
}

/**
 * @brief Pack a rotation into an existing keyframe.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe rotation.
 * @return True when the index is within the capacity.
 */
bool LibPooledQuaternionTrack::replace_rotation(s32 index, float key, const FieldVec4A* value)
{
    if (index >= state.key_capacity)
    {
        return false;
    }

    s32 x = 32768.0f * value->x;
    s32 y = 32768.0f * value->y;
    s32 z = 32768.0f * value->z;

    if (value->w < 0.0f)
    {
        x = -x;
        y = -y;
        z = -z;
    }

    x = clamp_high(x, 32767);
    y = clamp_high(y, 32767);
    z = clamp_high(z, 32767);
    x = clamp_low(x, -32768);
    y = clamp_low(y, -32768);
    z = clamp_low(z, -32768);
    key_array[index].packed_rotation[0] = x;
    key_array[index].packed_rotation[1] = y;
    key_array[index].packed_rotation[2] = z;
    key_array[index].set_key(key);

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].get_key();
    }

    return true;
}

/**
 * @brief Pack a rotation and append it after the last keyframe.
 * @param value Keyframe rotation.
 * @param key Sort key.
 * @return True when there was room.
 */
bool LibPooledQuaternionTrack::append_rotation(const FieldVec4A* value, float key)
{
    if (state.key_count >= state.key_capacity)
    {
        return false;
    }

    s32 x = 32768.0f * value->x;
    s32 y = 32768.0f * value->y;
    s32 z = 32768.0f * value->z;

    if (value->w < 0.0f)
    {
        x = -x;
        y = -y;
        z = -z;
    }

    x = clamp_high(x, 32767);
    y = clamp_high(y, 32767);
    z = clamp_high(z, 32767);
    x = clamp_low(x, -32768);
    y = clamp_low(y, -32768);
    z = clamp_low(z, -32768);
    key_array[state.key_count].packed_rotation[0] = x;
    key_array[state.key_count].packed_rotation[1] = y;
    key_array[state.key_count].packed_rotation[2] = z;
    key_array[state.key_count].set_key(key);
    state.span = key - key_array[0].get_key();
    state.key_count++;
    return true;
}

/** @brief Reset the cached sampling state. */
void LibPooledQuaternionTrack::reset_state()
{
    LibQuaternionTrackBase::reset_state();
}

/** @brief Free the keys, then destroy the track. */
LibQuaternionTrackBase::~LibQuaternionTrackBase()
{
    free_keys();
}

/** @brief Reset the keys, counts, modes and cached indices. */
void LibQuaternionTrackBase::reset_state()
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
 * @brief Allocate storage for a number of keyframes, dropping any keys the track owned.
 * @param count Keyframes to hold.
 */
void LibQuaternionTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] key_array;
    key_array = new (0) LibQuaternionTrackKey[count];
    state.key_capacity = count;

    if (!key_array)
    {
        state.key_capacity = 0;
    }
}

/**
 * @brief Bind an external keyframe array and cache its first-to-last key span.
 * @param count Keyframe count.
 * @param keys External keyframe storage.
 */
void LibQuaternionTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibQuaternionTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibQuaternionTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = key_array + last_index;
    state.span = (float)last->key - (float)key_array[0].key;
}

/**
 * @brief Set what the track does after its last key, and whether either end extends a segment.
 * @param mode LibTrackEndMode.
 */
void LibQuaternionTrackBase::set_after_mode(u32 mode)
{
    state.after_mode = mode;
    state.extends_segment = state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

/**
 * @brief Return how many key spans the last wrapped key was past the first key.
 * @return Signed cycle count.
 */
s32 LibQuaternionTrackBase::get_cycle_count() const
{
    return state.cycle_count;
}

/**
 * @brief Return the number of stored keys.
 * @return Key count.
 */
s16 LibQuaternionTrackBase::get_key_count() const
{
    return state.key_count;
}

/**
 * @brief Return the number of keys the storage can hold.
 * @return Key capacity.
 */
s16 LibQuaternionTrackBase::get_key_capacity()
{
    return state.key_capacity;
}

/**
 * @brief Ignore the keyframe; the tracks that store keys override this.
 * @param value Keyframe value.
 * @param first First auxiliary value.
 * @param second Second auxiliary value.
 * @param key Sort key.
 * @return Zero.
 */
bool LibQuaternionTrackBase::on_append_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    return 0;
}

/**
 * @brief Ignore the keyframe; the tracks that store keys override this.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param first First auxiliary value.
 * @param second Second auxiliary value.
 * @return Zero.
 */
bool LibQuaternionTrackBase::on_replace_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return 0;
}

/**
 * @brief Ignore the keyframe; the tracks that store keys override this.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param first First auxiliary value.
 * @param second Second auxiliary value.
 * @return Zero.
 */
s32 LibQuaternionTrackBase::on_insert_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    return 0;
}

/**
 * @brief Test whether the track has a keyframe at a key.
 * @param key Key to find.
 * @return One when a keyframe sits at the key, otherwise zero.
 */
s32 LibQuaternionTrackBase::has_key(float key) const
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
 * @brief Return a zero quaternion; the track's value when it has no keys.
 * @return Zero vector.
 */
FieldVec4A LibQuaternionTrackBase::get_zero_value() const
{
    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Return the span between the first and last keys.
 * @return Key span, or zero when fewer than two keys are stored.
 */
float LibQuaternionTrackBase::get_key_span() const
{
    s32 last_index;
    LibQuaternionTrackKey* last;

    if (state.key_count < 2)
    {
        return 0.0f;
    }

    last_index = state.key_count - 1;
    last = key_array + last_index;
    return (float)last->key - (float)key_array[0].key;
}

/**
 * @brief Read the result pointer back after the copy.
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
 * @brief LibQuaternionTrackBase's find_key_value (slot 0x7C): find the keyframe with a key and decode its rotation.
 * @param out Receives the rotation, or zero when the key is absent.
 * @param track Track to search.
 * @param key Key to find.
 */
void quaternion_track_find_key_value(FieldVec4A* out, LibQuaternionTrackBase* track, float key)
{
    s32 index;

    for (index = 0; index < track->state.key_count; index++)
    {
        LibQuaternionTrackKey* entry = track->key_array + index;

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
 * @param output Receives the rotation.
 */
void LibQuaternionTrackBase::evaluate(float key, void* output)
{
    *static_cast<FieldVec4B*>(output) = sample(key);
}

/**
 * @brief Wrap a key by whole spans between the first and last keys.
 * @param key Key position.
 * @return Wrapped key.
 */
float LibQuaternionTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    LibQuaternionTrackKey* entries = key_array;
    LibQuaternionTrackKey* last = entries + last_index;
    float first = entries[0].key;
    float span = last->key - first;
    float position = (key - first) / span;
    s32 cycles;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    cycles = (s32)position;

    if (cycles != 0)
    {
        return key - cycles * span;
    }

    return key;
}

/**
 * @brief Return the key storage.
 * @return Key array, or null.
 */
void* LibQuaternionTrackBase::get_keys()
{
    return key_array;
}

/** @brief Delete the key storage unless it is external, and clear the key pointer. */
void LibQuaternionTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] key_array;
    }

    key_array = 0;
}

/**
 * @brief Mark a track's g_quaternion_track_pool slot as free.
 * @param pool Pool that owns the track.
 * @param track Track to release.
 */
void quaternion_track_pool_free(LibTrackPool<LibPooledQuaternionTrack>* pool, LibPooledQuaternionTrack* track)
{
    pool->free(track);
}

/**
 * @brief Ignore the keyframe; the root has no key storage.
 * @param value Keyframe value.
 * @param in_tangent Incoming tangent.
 * @param out_tangent Outgoing tangent.
 * @param key Sort key.
 * @return Zero.
 */
bool LibClass173180::append_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    return 0;
}

/**
 * @brief Ignore the keyframe; the root has no key storage.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent Incoming tangent.
 * @param out_tangent Outgoing tangent.
 * @return Zero.
 */
bool LibClass173180::replace_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    return 0;
}

/**
 * @brief Ignore the keyframe; the root has no key storage.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent Incoming tangent.
 * @param out_tangent Outgoing tangent.
 * @return Zero.
 */
s32 LibClass173180::insert_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    return 0;
}

/**
 * @brief Report that the root has no keyframes to read.
 * @param index Keyframe index.
 * @param key Receives the sort key.
 * @param value Receives the value.
 * @param first Receives the first auxiliary value.
 * @param second Receives the second auxiliary value.
 * @return Zero.
 */
s32 LibClass173180::read_key(s32 index, float* key, void* value, void* first, void* second) const
{
    return 0;
}

/**
 * @brief Ignore the keyframe; the root has no key storage.
 * @param value Keyframe value.
 * @param in_tangent Incoming tangent.
 * @param out_tangent Outgoing tangent.
 * @param key Sort key.
 */
void LibClass173180::set_single_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
}

/** @brief Do nothing; the root caches no sample. */
void LibClass173180::reset_keys()
{
}

/** @brief Delete the track through its virtual destructor. */
void LibClass173180::release()
{
    delete this;
}

/**
 * @brief Append a keyframe through on_append_key.
 * @param value Keyframe value.
 * @param in_tangent First auxiliary value.
 * @param out_tangent Second auxiliary value.
 * @param key Sort key.
 * @return Nonzero when the keyframe was stored.
 */
bool LibQuaternionTrackBase::append_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    return on_append_key(static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent), key);
}

/**
 * @brief Replace a keyframe through on_replace_key.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent First auxiliary value.
 * @param out_tangent Second auxiliary value.
 * @return Nonzero when the keyframe was stored.
 */
bool LibQuaternionTrackBase::replace_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    return on_replace_key(index, key, static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent));
}

/**
 * @brief Insert a keyframe through on_insert_key.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent First auxiliary value.
 * @param out_tangent Second auxiliary value.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibQuaternionTrackBase::insert_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    return on_insert_key(index, key, static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent));
}

/**
 * @brief Ignore the keyframe; the tracks that store keys override this.
 * @param value Keyframe rotation.
 * @param key Sort key.
 */
void LibQuaternionTrackBase::on_set_single_key(const FieldVec4A* value, float key)
{
}

/**
 * @brief Store a single keyframe through on_set_single_key.
 * @param value Keyframe rotation.
 * @param in_tangent Unused.
 * @param out_tangent Unused.
 * @param key Sort key.
 */
void LibQuaternionTrackBase::set_single_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    on_set_single_key(static_cast<const FieldVec4A*>(value), key);
}
