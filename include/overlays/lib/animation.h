#ifndef SO3_OVERLAYS_LIB_ANIMATION_H
#define SO3_OVERLAYS_LIB_ANIMATION_H

#include "types.h"
#include "main/object.h"
#include "main/packet.h"
#include "main/decode.h"
#include "main/dma_queue.h"
#include "gs.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "main/main.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "overlays/lib/animation_binding.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/lib/shape.h"

#ifdef __cplusplus
struct FieldShapeRecord20;
struct LibAimRecord;
class LibAnimation;
struct LibAnimationEntry14;
class LibAnimationTarget;
struct ResidentResourceHeader;
#else
typedef struct FieldShapeRecord20 FieldShapeRecord20;
typedef struct LibAimRecord LibAimRecord;
typedef struct LibAnimation LibAnimation;
typedef struct LibAnimationEntry14 LibAnimationEntry14;
typedef struct LibAnimationTarget LibAnimationTarget;
typedef struct ResidentResourceHeader ResidentResourceHeader;
#endif

#ifdef __cplusplus

/** Values of LibListObject::object_kind. */
enum
{
    /** Set by LibTransformOwner's constructor. */
    LIB_OBJECT_KIND_TRANSFORM = 2,

    /** Added by LibAnimation's constructor. */
    LIB_OBJECT_KIND_ANIMATION = 4
};
#endif

#ifdef __cplusplus
extern "C" {

/** Entry kinds of a target's pose channels; the axis kinds keep one component per channel. */
enum
{
    LIB_ANIMATION_KIND_TRANSLATION = 0,
    LIB_ANIMATION_KIND_ROTATION = 1,
    LIB_ANIMATION_KIND_SCALE = 2,
    LIB_ANIMATION_KIND_TRANSLATION_AXIS = 3,
    LIB_ANIMATION_KIND_ROTATION_AXIS = 4,
    LIB_ANIMATION_KIND_SCALE_AXIS = 5,

    /** First kind an entry may keep without a target. */
    LIB_ANIMATION_KIND_UNBOUND_FIRST = 0xE0,

    /** Kinds from here on bind to a slot of the binder's slot source instead of a scene entry. */
    LIB_ANIMATION_KIND_SLOT = 0xF0
};

enum
{
    LIB_ANIMATION_AXIS_COUNT = 3,

    /** Entry flag: lib_animation_apply_frame leaves the entry alone. */
    LIB_ANIMATION_ENTRY_SKIP = 0x10,

    /** Entry flag: the entry's channel only restarts, from its track's looped byte. */
    LIB_ANIMATION_ENTRY_RESTART_ONLY = 0x20,

    /** Low nibble of an entry's flags: the axis of a per-axis channel, zero for a whole vector. */
    LIB_ANIMATION_ENTRY_AXIS_MASK = 0xF
};
#endif

/**
 * @brief Find a record of the shape with the given name in bound shape data.
 * @param storage Shape resource storage.
 * @param name Shape name, compared over sixteen characters.
 * @param offset Record offset from the shape's first record.
 * @return The record, or null when the data is not bound, no shape has the name or the shape has no records.
 */
FieldShapeRecord20* func_0045AE10(FieldClass1515D0* storage, const char* name, s32 offset);

/**
 * @brief Find a named entry by searching circularly from the last successful index.
 * @param manager Runtime entry table and source metadata.
 * @param name Entry name; null returns no entry.
 * @param checksum Precomputed signed-byte name sum, or zero to calculate it from up to sixteen characters.
 * @return Matching entry handle, or null.
 */
void* lib_find_named_entry_cached(LibEntryManager* manager, const char* name, s32 checksum);

/**
 * @brief Find an entry by name.
 * @param manager Runtime entry table and source resource header.
 * @param name Name to compare, or null to take the first entry with metadata.
 * @return Handle of the first entry whose name checksum and name match, or null.
 */
void* lib_find_named_entry(const LibEntryManager* manager, const char* name);

/**
 * @brief Set the primary animation link or register a supplemental link in a binding owner.
 * @param owner Binding owner.
 * @param animation Animation handle; null clears the primary link when mode is zero.
 * @param mode Zero selects the primary link; otherwise it is stored for a new supplemental link.
 */
void lib_animation_register_binding(LibAnimationBindingOwner* owner, void* animation, s32 mode);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {

/**
 * @brief Apply every eligible animation entry at a frame.
 * @param object Animation object.
 * @param frame Requested frame; a negative frame leaves the animation marked as restarting.
 * @param mode Nonzero to stop at the first entry that returns a nonzero status.
 * @return Status of the last applied entry, or 0 when the animation has no entries.
 */
s32 lib_animation_apply_frame(LibAnimation* object, float frame, s32 mode);

/**
 * @brief Apply one animation entry.
 * @param object Animation object.
 * @param entry Entry to apply.
 * @param frame Frame to apply it at.
 * @param mode Mode passed to lib_animation_apply_frame.
 * @param status Status so far.
 * @return The new status.
 */
s32 func_004B4840(LibAnimation* object, LibAnimationEntry14* entry, float frame, s32 mode, s32 status);
}

#endif

#ifdef __cplusplus
extern "C" {
#endif
/**
 * @brief Store a float in an indexed array slot.
 * @param values Float array.
 * @param index Slot index.
 * @param value Value to store.
 */
void func_004BD3C0(float* values, s32 index, float value);

/**
 * @brief Copy a vector into the receiver's field at offset 0x10.
 * @param object Receiver to update.
 * @param value Source vector.
 */
void func_004BD360(void* object, const unsigned __int128* value);

/** Return the fixed value 0. */
s32 func_004C3AC0(void* object);

/** Return the fixed value 0. */
s32 func_004C3AD0(void* object);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

extern "C" void lib_animation_release_channels(LibAnimation* object);

/**
 * @brief Return the parent transform's base matrix, updating it first if it isn't ready.
 * @param transform Transform.
 * @return The parent's base matrix, or null without a parent.
 */
extern "C" const LibMatrix44Value* func_004BD420(LibTransform* transform);

/**
 * @brief Build the rotation that turns a record's aim axis towards its target, seen from an origin in a matrix's
 * space, then rolls it about that axis.
 * @param record Record with the aim settings, roll angle and target transform.
 * @param key Unused; the animation passes its frame.
 * @param matrix Matrix whose inverse takes the target's position into the origin's space.
 * @param origin Position the axis turns from.
 * @return Quaternion roll, then flip, then turn; the identity when the axis already points at the target.
 */
extern "C" FieldVec4B func_004C3590(LibAimRecord* record, float key, const LibMatrix44Value* matrix, const FieldVec4B* origin);

/**
 * @brief Set a render channel entry's flag, marking its list dirty when the value changes.
 * @param entry Entry.
 * @param value New flag.
 */
extern "C" void func_004BD380(LibClass1779F0* entry, u8 value);
#endif

#ifdef __cplusplus
extern "C" {

/**
 * @brief Find the channel bound to a target with the requested kind and axis, and cache its entry.
 * @param object Animation object.
 * @param target Bound target to match.
 * @param kind Entry kind.
 * @param axis Axis to match against the entry flags' low nibble.
 * @return Matching channel, or null.
 */
LibClass173180* lib_animation_find_channel(LibAnimation* object, const void* target, u8 kind, u8 axis);

/**
 * @brief Prepare a transition between animation objects.
 * @param object Destination animation.
 * @param target Bound target.
 * @param previous Previous animation.
 * @param duration Transition duration.
 * @return Destination frame selected by the transition.
 */
float func_004BDE00(LibAnimation* object, void* target, LibAnimation* previous, float duration);

/**
 * @brief Build the animation's channels from its 'SAFH' chunk and bind them to the scene's objects.
 * @param object Animation object.
 * @param scene Scene the targets are looked up in, or null.
 * @param slots Source of the slots that kinds 0xF0 to 0xF3 bind to, or null.
 * @return One on success, or zero when the resource is missing or invalid or a channel can't be made.
 */
s32 lib_animation_bind_channels(LibAnimation* object, void* scene, void* slots);

/**
 * @brief Bind populated animation entries whose state names match over up to sixteen characters.
 * @param object Animation object.
 * @param target Vector state to bind.
 * @param name State name to match.
 */
void lib_animation_bind_state(LibAnimation* object, LibAnimationTarget* target, const char* name);

/**
 * @brief Normalize the vector state delta in place.
 * @param object Vector state.
 */
void func_004C2CD0(LibAnimationTarget* object);

/**
 * @brief Read and cache an indexed animation channel matching the entry's low flag nibble.
 * @param object Animation object.
 * @param index Entry index; the caller supplies a valid array index.
 * @param nibble Flag value to match against the entry's low nibble.
 * @return Matching channel, or null.
 */
LibClass173180* lib_animation_channel_at(LibAnimation* object, s32 index, u8 nibble);

/**
 * @brief Replace an animation entry's channel and descriptor when its index is below the entry count.
 * @param object Animation object.
 * @param index Entry index; only the upper bound is checked.
 * @param channel Replacement channel.
 * @param kind Entry kind.
 * @param type Entry type.
 * @param flags Entry flags.
 */
void lib_animation_set_entry_channel(LibAnimation* object, s32 index, LibClass173180* channel, u8 kind, s16 type, u8 flags);

/**
 * @brief Clear populated animation entries' targets and mark their bindings incomplete.
 * @param object Animation object.
 */
void lib_animation_clear_targets(LibAnimation* object);

/**
 * @brief Clear targets for populated animation entries of the requested kind.
 * @param object Animation object.
 * @param kind Entry kind to clear.
 */
void lib_animation_clear_targets_by_kind(LibAnimation* object, u8 kind);

/**
 * @brief Clear populated animation entries referencing a particular target.
 * @param object Animation object.
 * @param target Bound target to remove.
 */
void lib_animation_clear_matching_target(LibAnimation* object, const void* target);

/**
 * @brief Replace the animation data with a decoded resource buffer.
 * @param object Animation object.
 * @param source Resource header to decode.
 */
void lib_animation_load_resource(LibAnimation* object, struct ResidentResourceHeader* source);
/**
 * @brief Delete populated channels and unregister their binding-owner links.
 * @param object Animation object.
 */
void lib_animation_release_channels(LibAnimation* object);
#endif

/**
 * @brief Bind a LibAnimation to a second object.
 * @param object Object to update.
 * @param target Object to bind; FieldClass150EB0 passes its object at offset 0x7C.
 * @return Binding status.
 */
s32 func_004BFE10(void* object, void* target);

/** Return the receiver address at byte offset 0x10. */
const void* func_004BD370(const void* object);

/** Return the receiver address at byte offset 0x570. */
const void* func_004BD3D0(const void* object);

/** Return the receiver address at byte offset 0x40. */
const void* func_004BD4A0(const void* object);

/** Return the receiver address at byte offset 0x20. */
const void* func_004BD4B0(const void* object);
#ifdef __cplusplus
void func_004C3AE0(void* object);

void func_004C3AF0(void* object);

}
#endif

#ifdef __cplusplus

/** Reciprocal of g_frame_ticks, refreshed each frame. */
extern float g_inverse_frame_ticks;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Compare two strings for equality up to a signed character limit.
 * @param first First string.
 * @param second Second string.
 * @param count Maximum characters to compare; nonpositive limits compare none.
 * @return Zero when the compared characters match, otherwise one.
 */
s32 lib_compare_bounded_strings(const char* first, const char* second, s32 count);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/** Morph target, one of a face model's children; object_kind is two for a morph target. */
struct LibMorphTarget : public LibListObject
{
    u8 unk14[4];
    u8 active;
    u8 unk19[0x17];
    LibMorphShape* shape;
    u8 unk34[0xC];
    float clamped_weight;
    u8 unk44[0xC];
    float weight;
    s32 idle_frames;
};

/** Bookkeeping every track keeps after its key storage: counts, the cached lookup and how it extends past its ends. */
struct LibTrackState
{
    s32 cycle_count;
    float span;
    s16 key_count;
    s16 key_capacity;
    s16 search_index;
    s16 segment_lower;
    s16 segment_upper;
    u8 before_mode : 4;
    u8 after_mode : 4;
    u8 extends_segment : 1;
    u8 external_keys : 1;
    u8 pooled : 1;
    u8 unk_3_7 : 5;
};

/** 8-byte key of LibWordTrackBase: a key position followed by a word that holds until the next key. */
struct LibWordTrackKey
{
    /**
     * @brief Copy the key and value.
     * @param other Key to copy.
     * @return This key.
     */
    LibWordTrackKey& operator=(const LibWordTrackKey& other)
    {
        key = other.key;
        value = other.value;
        return *this;
    }

    float key;
    u32 value;
};

/** Key storage and bookkeeping for tracks of 32-bit words (vtable D_1782E0 in main data); keys aren't stored at this level. */
class LibWordTrackBase : public LibClass173180
{
public:
    /** @brief Construct the track. */
    LibWordTrackBase();

    /** @brief Release the key storage. */
    virtual ~LibWordTrackBase();

    virtual void allocate_keys(s32 count);

    virtual void bind_keys(s32 count, void* keys);

    virtual void set_before_mode(u32 mode);

    virtual void set_after_mode(u32 mode);

    virtual s32 get_cycle_count() const;

    virtual bool append_key(const void* value, const void* in_tangent, const void* out_tangent, float key);

    virtual bool replace_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent);

    virtual s32 insert_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent);

    virtual void set_single_key(const void* value, const void* in_tangent, const void* out_tangent, float key);

    virtual s32 has_key(float key) const;

    virtual float wrap_key(float key) const;

    virtual float get_key_span() const;

    virtual void evaluate(float key, void* output);

    virtual s16 get_key_count() const;

    virtual void* get_keys();

    virtual void reset_state();

    virtual s16 get_key_capacity();

    /**
     * @brief Append a key; the base ignores it.
     * @param value Key value.
     * @param in_tangent Unused incoming tangent.
     * @param out_tangent Unused outgoing tangent.
     * @param key Key position.
     * @return Nonzero when the key was stored.
     */
    virtual bool on_append_key(const void* value, const void* in_tangent, const void* out_tangent, float key);

    /**
     * @brief Replace an indexed key; the base ignores it.
     * @param index Key index.
     * @param key Key position.
     * @param value Key value.
     * @return Nonzero when the key was stored.
     */
    virtual bool on_replace_key(s32 index, float key, const void* value);

    /**
     * @brief Insert a key before an index; the base ignores it.
     * @param index Key index.
     * @param key Key position.
     * @param value Key value.
     * @return Nonzero when the key was stored.
     */
    virtual s32 on_insert_key(s32 index, float key, const void* value);

    /**
     * @brief Store the single key; the base ignores it.
     * @param value Key value.
     * @param key Key position.
     */
    virtual void on_set_single_key(const void* value, float key);

    /**
     * @brief Return the value the track settles on.
     * @return Zero in the base.
     */
    virtual u32 get_last_value();

    /**
     * @brief Return the value of the key at a position.
     * @param key Key position.
     * @return Key value, or zero when no key is there.
     */
    virtual u32 find_key_value(float key);

    /**
     * @brief Sample the track.
     * @param key Key position.
     * @return Track value.
     */
    virtual u32 sample(float key) = 0;

    /** @brief Delete the key storage unless it is external, and clear the key pointer. */
    void free_keys();

    /**
     * @brief Wrap a key across the span and store its signed cycle count.
     * @param key Key position.
     * @return Wrapped key, reflected on odd ping-pong cycles.
     */
    float update_cycle_count(float key);

    /**
     * @brief Find the keys around a position, starting from the cached search index.
     * @param key Key position.
     * @param lower Receives the lower key index.
     * @param upper Receives the upper key index.
     * @return One when an end mode extends the first or last segment, otherwise zero.
     */
    u8 find_surrounding_keys(float key, s32* lower, s32* upper);

    LibWordTrackKey* key_array;
    LibWordTrackKey single_key;
    LibTrackState state;
};

/** Word track that stores its keys in the array (vtable D_178250 in main data). */
class LibWordKeyTrack : public LibWordTrackBase
{
public:
    virtual ~LibWordKeyTrack()
    {
    }

    virtual s32 read_key(s32 index, float* key, void* value, void* first, void* second) const;

    virtual bool on_append_key(const void* value, const void* in_tangent, const void* out_tangent, float key);

    virtual bool on_replace_key(s32 index, float key, const void* value);

    virtual s32 on_insert_key(s32 index, float key, const void* value);

    virtual void on_set_single_key(const void* value, float key);
};

/** 0x24-byte word track that holds each key's value until the next key (vtable D_178570 in main data). */
class LibWordTrack : public LibWordKeyTrack
{
public:
    LibWordTrack()
    {
    }

    virtual ~LibWordTrack();

    virtual void get_end_delta(void* output) const;

    virtual void get_value_rate(void* output) const;

    virtual u32 get_last_value();

    virtual u32 sample(float key);
};

/** Second word-track base with the same layout and code as LibWordTrackBase (vtable D_1784E0 in main data). */
class LibClass1784E0 : public LibClass173180
{
public:
    /** @brief Construct the track. */
    LibClass1784E0();

    /** @brief Release the key storage. */
    virtual ~LibClass1784E0();

    virtual void allocate_keys(s32 count);

    virtual void bind_keys(s32 count, void* keys);

    virtual void set_before_mode(u32 mode);

    virtual void set_after_mode(u32 mode);

    virtual s32 get_cycle_count() const;

    virtual bool append_key(const void* value, const void* in_tangent, const void* out_tangent, float key);

    virtual bool replace_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent);

    virtual s32 insert_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent);

    virtual void set_single_key(const void* value, const void* in_tangent, const void* out_tangent, float key);

    virtual s32 has_key(float key) const;

    virtual float wrap_key(float key) const;

    virtual float get_key_span() const;

    virtual void evaluate(float key, void* output);

    virtual s16 get_key_count() const;

    virtual void* get_keys();

    virtual void reset_state();

    virtual s16 get_key_capacity();

    /**
     * @brief Append a key; the base ignores it.
     * @param value Key value.
     * @param in_tangent Unused incoming tangent.
     * @param out_tangent Unused outgoing tangent.
     * @param key Key position.
     * @return Nonzero when the key was stored.
     */
    virtual bool on_append_key(const void* value, const void* in_tangent, const void* out_tangent, float key);

    /**
     * @brief Replace an indexed key; the base ignores it.
     * @param index Key index.
     * @param key Key position.
     * @param value Key value.
     * @return Nonzero when the key was stored.
     */
    virtual bool on_replace_key(s32 index, float key, const void* value);

    /**
     * @brief Insert a key before an index; the base ignores it.
     * @param index Key index.
     * @param key Key position.
     * @param value Key value.
     * @return Nonzero when the key was stored.
     */
    virtual s32 on_insert_key(s32 index, float key, const void* value);

    /**
     * @brief Store the single key; the base ignores it.
     * @param value Key value.
     * @param key Key position.
     */
    virtual void on_set_single_key(const void* value, float key);

    /**
     * @brief Return the value the track settles on.
     * @return Zero in the base.
     */
    virtual u32 get_last_value();

    /**
     * @brief Return the value of the key at a position.
     * @param key Key position.
     * @return Key value, or zero when no key is there.
     */
    virtual u32 find_key_value(float key);

    /**
     * @brief Sample the track.
     * @param key Key position.
     * @return Track value.
     */
    virtual u32 sample(float key) = 0;

    /** @brief Delete the key storage unless it is external, and clear the key pointer. */
    void free_keys();

    /**
     * @brief Wrap a key across the span and store its signed cycle count.
     * @param key Key position.
     * @return Wrapped key, reflected on odd ping-pong cycles.
     */
    float update_cycle_count(float key);

    /**
     * @brief Find the keys around a position, starting from the cached search index.
     * @param key Key position.
     * @param lower Receives the lower key index.
     * @param upper Receives the upper key index.
     * @return One when an end mode extends the first or last segment, otherwise zero.
     */
    u8 find_surrounding_keys(float key, s32* lower, s32* upper);

    LibWordTrackKey* key_array;
    LibWordTrackKey single_key;
    LibTrackState state;
};

/** LibClass1784E0 that stores its keys in the array (vtable D_178450 in main data). */
class LibClass178450 : public LibClass1784E0
{
public:
    virtual ~LibClass178450()
    {
    }

    virtual s32 read_key(s32 index, float* key, void* value, void* first, void* second) const;

    virtual bool on_append_key(const void* value, const void* in_tangent, const void* out_tangent, float key);

    virtual bool on_replace_key(s32 index, float key, const void* value);

    virtual s32 on_insert_key(s32 index, float key, const void* value);

    virtual void on_set_single_key(const void* value, float key);
};

/** 0x2C-byte LibClass178450 whose sample is always zero (vtable D_1783C0 in main data). */
class LibClass1783C0 : public LibClass178450
{
public:
    /** @brief Construct the track with both trailing words cleared. */
    LibClass1783C0();

    virtual ~LibClass1783C0();

    virtual void get_end_delta(void* output) const;

    virtual void get_value_rate(void* output) const;

    virtual u32 get_last_value();

    virtual u32 sample(float key);

    u32 unk24;
    u32 unk28;
};

/** 20-byte animation entry with a channel, target word and state name. */
struct LibAnimationEntry14
{
    s16 type;
    u8 kind;
    u8 flags;
    LibClass173180* channel;
    void* target;
    void* sub_target;
    const char* state_name;
};

/**
 * Partial 0x70-byte Lib animation object, with vtable D_178220 in main data.
 * It holds a data block at offset 0x30 (owned unless the byte at 0x68 is set)
 * and an array at offset 0x40.
 */
class LibAnimation : public LibListObject
{
public:
    /** @brief Construct an empty object. */
    LibAnimation();

    /** @brief Detach the animation, free its resource when owned and release its channels and bindings. */
    virtual ~LibAnimation();

    /** @brief Apply the frame the animation follows, once a frame has elapsed. */
    virtual void update();

    /**
     * @brief Mark or clear the skip flag of every populated entry bound to a target.
     * @param target Bound target to match.
     * @param skip Nonzero to skip the target's entries, zero to apply them again.
     */
    void set_target_skipped(const void* target, s32 skip);

    /** @brief Stop following a frame and leave the update list. */
    void stop();

    /**
     * @brief Follow a frame and join an update list.
     * @param list Update list to join.
     * @param frame Frame to apply on each update.
     */
    void play(LibUpdateList* list, float* frame);

    /**
     * @brief Release the current channels and resource, then play from borrowed data.
     * @param data Animation data the caller keeps.
     */
    void set_resource(void* data)
    {
        if (entries)
        {
            lib_animation_release_channels(this);
            delete[] entries;
        }

        targets_bound = 0;

        if (!resource_is_borrowed)
        {
            operator delete(resource_data);
        }

        resource_is_borrowed = 1;
        resource_data = data;
    }

    u8 unk14[0xC];
    float unk20[4];
    void* resource_data;
    s32 node_count;
    s32 entry_count;
    u32* node_offsets;
    LibAnimationEntry14* entries;
    float* frame;
    LibClass173180* longest_channel;
    float unk4c;
    LibAnimationEntry14* cached_entry;
    void* header;
    LibAnimationBindingOwner* primary_binding_owner;
    LibAnimationBindingOwner* secondary_binding_owner;
    void* unk60;
    float unk64;
    u8 resource_is_borrowed;
    u8 playing;
    u8 started;
    u8 unk6b;
    u8 unk6c;
    u8 unk6d;
    u8 targets_bound;
    u8 unk6f;
};

/**
 * Fields past the transform that animation entries write and func_004BDE00 reads back, by entry type.
 * TODO: Replace with the real target classes once they're identified; the entry types cover several classes, so the
 * vectors here are also written one float at a time.
 */
struct LibBlendTarget : public LibOrientedTransform
{
    u8 unk60[0xC];
    u16 unk6c;
    u8 unk6e[0x192];
    float unk200;
    u8 unk204[4];
    u32 unk208;
    u8 unk20c[4];
    float unk210;
    float unk214;
    u8 unk218[8];
    FieldVec4A unk220;
    FieldVec4A unk230;
    FieldVec4A unk240;
    FieldVec4A unk250;
    FieldVec4A unk260;
    FieldVec4A unk270;
    FieldVec4A unk280;
    FieldVec4A unk290;
    FieldVec4A unk2a0;
    FieldVec4A unk2b0;
    FieldVec4A unk2c0;
    FieldVec4A unk2d0;
    FieldVec4A unk2e0;
    FieldVec4A unk2f0;
    FieldVec4A unk300;
    FieldVec4A unk310;
    FieldVec4A unk320;
    FieldVec4A unk330;
    FieldVec4A unk340;
    FieldVec4A unk350;
    FieldVec4A unk360;
    FieldVec4A unk370;
    FieldVec4A unk380;
    FieldVec4A unk390;
    FieldVec4A unk3a0;
    FieldVec4A unk3b0;
    FieldVec4A unk3c0;
    FieldVec4A unk3d0;
    FieldVec4A unk3e0;
    FieldVec4A unk3f0;
    FieldVec4A unk400;
    FieldVec4A unk410;
    FieldVec4A unk420;
    FieldVec4A unk430;
    FieldVec4A unk440;
    FieldVec4A unk450;
    FieldVec4A unk460;
    FieldVec4A unk470;
    u8 unk480;
    u8 unk481;
    u8 unk482[0x12];
    u8 unk494;
    u8 unk495;
    u8 unk496;
    u8 unk497[0xD9];
    FieldVec4A unk570;
    u8 unk580[0x250];
    FieldVec4A unk7d0;
};

/**
 * Fields func_004BDE00 and func_004B4840 use on an animation entry's sub-target.
 * TODO: Replace with the real sub-target classes once they're identified.
 */
struct LibBlendSubTarget
{
    u8 unk00[0x40];
    float unk40[2];
    s32 unk48;
    u8 unk4c[4];
    float unk50;
    u8 unk54[8];
    float unk5c;
    u8 unk60[0x290];
    s32 unk2f0;
    s32 unk2f4;
};

/** Partial aim settings of a func_004C3590 record. */
struct LibAimSettings
{
    u8 unk00[4];
    s32 positive;
    u8 unk08[4];
    s32 axis;
};

/** Partial record func_004C3590 aims. */
struct LibAimRecord
{
    u8 unk00[4];
    LibAimSettings* settings;
    u8 unk08[0x1C];
    float roll;
    LibTransform* target;
};

/** 0xD0-byte transform that animation channels drive, with vtable D_178370 in main data. It keeps how far each part moved at its last update. */
class LibAnimationTarget : public LibOrientedTransform
{
public:
    /** @brief Construct an empty object. */
    LibAnimationTarget();

    virtual ~LibAnimationTarget();

    /**
     * @brief Set the position, w of one, and keep its change from the previous position.
     * @param x First component.
     * @param y Second component.
     * @param z Third component.
     */
    virtual void set_translation(float x, float y, float z);

    /**
     * @brief Copy the position and keep its change from the previous position.
     * @param value New position.
     */
    virtual void set_translation_vector(const LibVector4* value);

    /**
     * @brief Copy the position and keep its change from the previous position.
     * @param value New position.
     */
    virtual void copy_translation(const LibVector4* value);

    /**
     * @brief Copy the rotation and keep the rotation from the previous one.
     * @param value New rotation quaternion.
     */
    virtual void set_orientation(const LibVector4* value);

    /**
     * @brief Copy the rotation and keep the rotation from the previous one.
     * @param value New rotation quaternion.
     */
    virtual void copy_orientation(const LibVector4* value);

    /**
     * @brief Set the rotation and keep the rotation from the previous one.
     * @param x First quaternion component.
     * @param y Second quaternion component.
     * @param z Third quaternion component.
     * @param w Fourth quaternion component.
     */
    virtual void set_orientation_components(float x, float y, float z, float w);

    /**
     * @brief Set the scale's xyz and keep its change from the previous scale.
     * @param x First component.
     * @param y Second component.
     * @param z Third component.
     */
    virtual void set_scale(float x, float y, float z);

    /**
     * @brief Copy the scale and keep its change from the previous scale.
     * @param value New scale.
     */
    virtual void set_scale_vector(const LibVector4* value);

    /**
     * @brief Copy the scale and keep its change from the previous scale.
     * @param value New scale.
     */
    virtual void copy_scale(const LibVector4* value);

    FieldVec4B translation_delta;
    FieldVec4B orientation_delta;
    FieldVec4B scale_delta;
    FieldVec4B channel_translation;
    FieldVec4B channel_rotation;
    FieldVec4B channel_scale;
    u8 has_translation;
    u8 has_orientation;
    u8 has_scale;
    u8 unkc3[0xD];
};

// Some units include this header inside an extern "C" block, where these overloads wouldn't be allowed.
extern "C++"
{
/**
 * @brief Copy a vector into a FieldVec4B as one 128-bit value, like copy_vector does for LibVector4.
 * @param destination Vector receiving the copy.
 * @param source Vector to copy.
 */
static inline void copy_vector(FieldVec4B* destination, const LibVector4* source)
{
    *(unsigned __int128*)destination = *(const unsigned __int128*)source;
}

/**
 * @brief Copy a FieldVec4B into a vector as one 128-bit value.
 * @param destination Vector receiving the copy.
 * @param source Vector to copy.
 */
static inline void copy_vector(LibVector4* destination, const FieldVec4B* source)
{
    *(unsigned __int128*)destination = *(const unsigned __int128*)source;
}

/**
 * @brief Zero all four components of a FieldVec4B with one 128-bit store.
 * @param vector Vector to clear.
 */
static inline void clear_vector(FieldVec4B* vector)
{
    *(unsigned __int128*)vector = 0;
}
}
#endif

#ifdef __cplusplus
extern "C" {

/**
 * @brief Find the channel bound to a target with the requested kind and axis, and cache its entry.
 * @param object Animation object.
 * @param target Bound target to match.
 * @param kind Entry kind.
 * @param axis Axis to match against the entry flags' low nibble.
 * @return Matching channel, or null.
 */
static inline LibClass173180* lib_animation_find_channel_inline(LibAnimation* object, const void* target, u8 kind, u8 axis)
{
    if (!object->entries)
    {
        return 0;
    }

    s32 count = object->entry_count;

    for (s32 i = 0; i < count; i++)
    {
        if (object->entries[i].channel && object->entries[i].target == target && kind == object->entries[i].kind &&
            axis == (object->entries[i].flags & LIB_ANIMATION_ENTRY_AXIS_MASK))
        {
            object->cached_entry = &object->entries[i];
            return object->cached_entry->channel;
        }
    }

    object->cached_entry = 0;
    return 0;
}
#endif
#ifdef __cplusplus
}
#endif

#endif
