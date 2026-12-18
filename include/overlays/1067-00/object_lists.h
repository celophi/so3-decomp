#ifndef SO3_OVERLAYS_1067_00_OBJECT_LISTS_H
#define SO3_OVERLAYS_1067_00_OBJECT_LISTS_H

#include "types.h"
#include "overlays/lib/screen_rect_inlines.h"
#include "main/resident_data.h"
#include "main/object_list.h"

class FieldListLinks;
struct FieldClass1515D0;
class FieldActor;
class FieldCharacterActor;
class FieldObject;
struct FieldHeldObject20;
class FieldListObject;
class FieldListOwner94;
class FieldResourceLoadTask;
class FieldResourceLoaderList;
struct FieldVec4A;
class LibTransform;
struct LibUpdateList;
struct ResidentContext;

/** 16-byte entry of the array owned by FieldHermiteTrackData: a sort value followed by three floats. */
typedef struct FieldHermiteKey
{
    /**
     * @brief Copy the key and three values.
     * @param entry Entry to copy.
     * @return This entry.
     */
    FieldHermiteKey& operator=(const FieldHermiteKey& entry)
    {
        key = entry.key;
        value = entry.value;
        in_tangent = entry.in_tangent;
        out_tangent = entry.out_tangent;
        return *this;
    }

    float key;
    float value;
    float in_tangent;
    float out_tangent;
} FieldHermiteKey;

/** Partial object owning a counted array of 16-byte entries, with index, nibble and flag state. */
typedef struct FieldHermiteTrackData
{
    /**
     * @brief Wrap a key into the entry span, recording the whole number of spans at offset 0x18.
     * @param key Key to wrap.
     * @return key minus the recorded number of spans; mirrored back from the last entry on odd counts
     *         when the low nibble at 0x2A is 3 and the count is negative, or the high nibble is 3 and
     *         the count is positive. key unchanged when the count is zero.
     */
    float field_hermite_track_fold_key(float key);

    /**
     * @brief Find the segment containing a key, or select endpoint extrapolation.
     * @param key Sort value.
     * @param lower Receives the lower entry index.
     * @param upper Receives the upper entry index.
     * @return Nonzero when the key requires endpoint extrapolation.
     */
    u8 field_hermite_track_find_segment(float key, s32* lower, s32* upper);

    u8 unk00[4];
    FieldHermiteKey* keys;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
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
    u8 unk2b_3_7 : 5;
    u8 unk2c[0x20];
    u32 unk4c;
    float unk50;
} FieldHermiteTrackData;

/** Partial record of four copied floats, a start/end pair and their cached nonzero span. */
typedef struct FieldHermiteCoefficients
{
    float start_value;
    float end_value;
    float start_tangent;
    float end_tangent;
    float start_key;
    float end_key;
    float key_span;
} FieldHermiteCoefficients;

/** Partial holder of a shared image object and the hit box it lends it, reached through D_001B645C. */
typedef struct FieldHeldObject20
{
    void func_00280AF0();

    /**
     * @brief Drop one reference and release the attached object when none remain.
     */
    void release_reference();

    /**
     * @brief Take a reference on the shared image object, creating and registering it on the first one.
     */
    void acquire_image_reference();

    /**
     * @brief Detach and release the object at offset 0x20 through its virtual handler at vtable offset 0x10, then clear the pointer.
     */
    void field_held_object_release();

    /**
     * @brief Clear the receiver's held object state, detach it, and queue it.
     */
    void func_001FC980();

    u8 unk00[0x20];
    ResidentImageObject* unk20;
    u8 unk24[0xC];
    ResidentHitBox unk30;
    s32 unk250;
} FieldHeldObject20;

/** Partial target with two state bits at offset 0x34. */
typedef struct FieldStateTarget
{
    u8 unk00[0x34];
    u8 first : 1;
    u8 second : 1;
    u8 rest : 6;
} FieldStateTarget;

/** Partial receiver with an optional state target at offset 0x20. */
typedef struct FieldStateTargetOwner
{
    /**
     * @brief Test the two low state bits of the optional target.
     * @return True when either bit is set; false when both are clear or the target is absent.
     */
    bool field_is_state_target_active();

    u8 unk00[0x20];
    FieldStateTarget* target;
} FieldStateTargetOwner;

/** Resident scale used when caching the change in an evaluated keyframe value. */
extern float g_inverse_frame_ticks;

/**
 * @brief Report the fixed value 0 for this receiver class.
 * @param object Receiver of the virtual call.
 * @return Always 0.
 */
s32 func_001DF2B0(const void* object);

/**
 * @brief Report the fixed value 0 for this receiver class.
 * @param object Receiver of the virtual call.
 * @return Always 0.
 */
s32 func_001DF2C0(const void* object);

/**
 * @brief Report the fixed value 0 for this receiver class.
 * @param object Receiver of the virtual call.
 * @return Always 0.
 */
s32 func_001DF2D0(const void* object);

/**
 * @brief Default virtual handler that performs no work.
 * @param object Receiver of the virtual call.
 */
void func_001DF2F0(void* object);

/**
 * @brief Detach the supplied object and invoke its release handler.
 * @param list First argument; unused by this callee.
 * @param object Object to detach and release.
 */
void field_detach_and_release(void* list, void* object);

/**
 * @brief Invoke the receiver's virtual handler at vtable offset 0x20, passing its word at offset 0x74.
 * @param object Receiver of the virtual call.
 */
void field_object_reload_resource(void* object);

/**
 * @brief Set two state bits and a float when the receiver allows the update.
 * @param object Receiver with state bytes at offsets 0x6D2 and 0x6D3.
 * @param flag Value stored in bit 7 at offset 0x6D2.
 */
void func_00220150(void* object, s32 flag);

/**
 * @brief Poll other loaders in reverse snapshot order until one reports released buffers.
 * @param owner Resource-loader list whose registered nodes are inspected.
 * @param excluded Loader whose buffers must be retained.
 * @return One when a loader reports released buffers, otherwise zero.
 */
u8 field_reclaim_loader_buffers(FieldResourceLoaderList* owner, FieldListObject* excluded);

/**
 * @brief Release the object stored at offset 0x548 through its virtual handler at vtable offset 0x10, then clear the field.
 * @param object Receiver owning the stored object.
 */
void field_character_release_shadow(void* object);

/**
 * @brief Create and register the object stored at offset 0x548 when the current state permits it.
 * @param object Receiver owning the stored object.
 */
void field_character_create_shadow(void* object);

/**
 * @brief Submit a newly allocated request for the actor when its state bits permit, then update those bits.
 * @param actor Actor whose state bits are checked and updated.
 * @param flag Nonzero to give the request a pseudo-random bit.
 */
void field_character_request_unload(FieldCharacterActor* actor, s32 flag);

/** Resident Lib list that many Field objects insert themselves into. */
extern LibUpdateList* g_update_list;

/**
 * @brief Append an object to the ring buffer at offset 0x220 unless it is full.
 * @param queue Receiver owning the ring buffer.
 * @param object Object to append.
 * @return 1 when the object was appended, 0 when the buffer is full.
 */
s32 field_release_queue_push(void* queue, void* object);

extern FieldHeldObject20* D_001B645C;

/** Root of the FieldListObject hierarchy, with vtable D_150050 in main data. */
class FieldObjectRoot
{
public:
    virtual ~FieldObjectRoot()
    {
    }
};

/** Intermediate base with two list links, with vtable D_150060 in main data. */
class FieldListLinks : public FieldObjectRoot
{
public:
    /**
     * @brief Remove every command with a code from a command list and release it.
     * @param code Command code to remove.
     */
    void remove_commands_with_code(u32 code);

    /**
     * @brief Pass the table entries of each listed type-0x8 object to the g_renderer manager.
     *
     * Objects whose is_active check fails or that have no table at offset 0x7C
     * are skipped. At most 32 entries are collected per object.
     */
    void field_submit_character_entries();

    /**
     * @brief Run each listed object's type-specific update.
     *
     * Type-0x400 objects run slot 37 with 1; type-0x20000 objects are detached and
     * released; type-0x20 objects without an object at offset 0x148 copy the vector
     * at offset 0x670 through slot 15. Afterwards the D_001B645C holder, if any,
     * releases its attached object and clears its word at offset 0x250.
     */
    void field_reset_object_states();

    /**
     * @brief Update the type-0x2 and type-0x20000 objects in a list through slots 12 and 14.
     *
     * Objects whose word at offset 0x70 has its sign bit set are skipped. With mode
     * 2 or more, each object's own bits 5 and 6 at offset 0x8C select the settings
     * and type-0x10 objects are also passed to func_00220150; otherwise mode and arg
     * are passed to slot 12.
     * @param mode Setting passed to slot 12, or 2 or more to use each object's own settings.
     * @param arg Update argument passed to slot 12 when mode is below 2.
     */
    void field_set_actors_visible(s8 mode, s32 arg);

    /**
     * @brief Test the listed type-0x1 objects other than self with func_0045BD20.
     *
     * Objects with type bit 0x10000 but not 0x200, failing is_active, with bit 3
     * at offset 0x204 set, or without an object at offset 0xA8 are skipped.
     * @param self Object to skip; nothing is tested when bit 22 at its offset 0x204 is set.
     * @param arg0 First argument passed to func_0045BD20.
     * @param arg1 Second argument passed to func_0045BD20.
     * @return 1 when a test succeeds, otherwise 0.
     */
    s32 field_test_listed_shapes(FieldActor* self, void* arg0, void* arg1);

    /**
     * @brief Test listed conditional shapes and dispatch their events.
     * @param list Circular shape sentinel.
     * @param actor Query receiver.
     * @param mask Condition selection mask.
     * @return One when an event was dispatched, otherwise zero.
     */
    s32 test_conditional_shapes(FieldActor* actor, u32 mask);

    /**
     * @brief Release listed objects, optionally preserving the focus object and clearing its track.
     * @param preserve_focus Nonzero to clear the focus object's track instead of releasing the object.
     */
    void field_release_objects(s32 preserve_focus);

    /** @brief Clear the link words. */
    FieldListLinks()
    {
        previous = 0;
        next = 0;
    }

    virtual ~FieldListLinks()
    {
    }

    FieldListLinks* previous;
    FieldListLinks* next;
};

/**
 * @brief Field object registered with a Lib intrusive list.
 *
 * The owner points to the Lib list subobject, which can sit inside a larger
 * list object. Registration and node updates use the shared list interface.
 */
class FieldListObject : public FieldListLinks
{
public:
    /** @brief Clear the registration flag, state byte and list owner. */
    FieldListObject()
    {
        is_listed = 0;
        list_flags = 0;
        owner = 0;
    }

    /** @brief Detach from the owning list, then destroy the node. */
    virtual ~FieldListObject()
    {
        lib_object_detach_owner(this);
    }

    /**
     * @brief Report the list kind used when registration requests the default.
     *
     * This is separate from list_kind, which records the kind chosen by the
     * owner. An explicit insertion kind or later kind change can differ.
     * @return Three in the base implementation.
     */
    virtual s32 get_default_list_kind();

    /** @brief Delete the object through its virtual destructor. */
    virtual void release();

    /**
     * @brief Advance this registered object's state.
     *
     * Called during the owning list's update pass. The base does no work;
     * overrides can detach this node or queue it for release.
     */
    virtual void update();

    /** @brief Default handler that performs no work. */
    virtual void reserved_slot_5();

    /**
     * @brief Detach the object and queue it for release.
     */
    void field_queue_object_release();

    /**
     * @brief Allocate a 128-byte-aligned buffer, retrying after other listed loaders release storage.
     * @param size Requested buffer size in bytes.
     * @param mode Nonzero for the library allocator, zero for the resident allocator.
     * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
     */
    void* func_00292C30(u32 size, s32 mode);

    /**
     * @brief Clear this object's active state and attached resources.
     */
    void func_002D9730();

    /**
     * @brief Allocate a 128-byte-aligned buffer, retrying after other loaders release storage.
     * @param size Requested buffer size in bytes.
     * @param mode Nonzero for the library allocator, zero for the resident allocator.
     * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
     */
    void* field_allocate_preload_buffer(u32 size, s32 mode);

    /**
     * @brief Allocate a 128-byte-aligned buffer, retrying after other loaders release storage.
     * @param size Requested size in bytes.
     * @param mode Nonzero for the Lib allocator, zero for the resident allocator.
     * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
     */
    void* field_allocate_request_buffer(u32 size, s32 mode);

    /**
     * @brief Allocate a 128-byte-aligned buffer, retrying after other loaders release storage.
     * @param size Requested buffer size in bytes.
     * @param mode Nonzero for the library allocator, zero for the resident allocator.
     * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
     */
    void* field_allocate_scene_buffer(u32 size, s32 mode);

    /**
     * @brief Allocate a 128-byte-aligned buffer, retrying after other listed loaders release storage.
     * @param size Requested buffer size in bytes.
     * @param mode Nonzero for the library allocator, zero for the resident allocator.
     * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
     */
    void* func_002605B0(u32 size, s32 mode);

    /**
     * @brief Allocate a 128-byte-aligned buffer, retrying after other listed loaders release storage.
     * @param size Requested buffer size in bytes.
     * @param mode Nonzero for the library allocator, zero for the resident allocator.
     * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
     */
    void* func_00260690(u32 size, s32 mode);

    s16 list_kind;
    u8 is_listed;
    u8 list_flags;
    LibUpdateList* owner;
};

/**
 * Partial base class with two virtual handlers, with vtable D_150000 in main
 * data. Slot 1 is named after its lowest known override (on_notify); its
 * own implementation is func_001DF370.
 */
class FieldCallback
{
public:
    /** @brief Default handler that performs no work. */
    virtual void reserved_callback();

    /**
     * @brief Default handler that performs no work.
     * @param arg Pointer argument; the FieldResourcePreloader state machine passes null and
     *        FieldResourceRequestHandler's override reads its word at offset 0x1C.
     */
    virtual void on_notify(void* arg);
};

// TODO: guessed. Something keeps the FieldCallback base at 0x90, and an
// 8-byte-aligned intermediate base adds a vtable store the constructor doesn't have.
struct FieldObjectManagerPadding
{
    u32 padding;
};

/** Partial class with bases at offsets 0x78 and 0x90 and a Lib member at 0xA0, with vtable D_14FE30 in main data. */
class FieldObjectManager : public LibUpdateList, public FieldListObject, public FieldObjectManagerPadding, public FieldCallback
{
public:
    static void* operator new(u32 size);

    FieldObjectManager();

    // TODO: guessed. An inline first virtual makes every unit that needs the
    // vtable emit it, and the game keeps object_lists' thunk copies.
    /** @brief Detach the FieldListObject base and queue it on the resident object queue. */
    virtual void release();

    /** @brief Detach the member at offset 0xA0, then destroy the object. */
    virtual ~FieldObjectManager();

    /**
     * @brief Release the object's storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object)
    {
        func_004DB570(object);
    }

    /**
     * @brief Call field_object_reload_resource for each listed object whose flag bit 1 is set.
     * @param arg Unused interface argument.
     */
    virtual void on_notify(void* arg);

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /**
     * @brief Sort the list items by height, then run their per-frame handlers.
     *
     * Items are collected into a temporary array and bubble-sorted from the
     * second entry on by unk464 (type-0x400 objects) or the y component of
     * unk20. Unless the context object at offset 0x8 has a positive float at
     * offset 0x90, live type-0x2 items then run slots 21, 23 and 24; every live
     * item runs slot 13. Nothing happens when bit 7 at context offset 0xDD is set.
     */
    virtual void update_nodes();

    /**
     * @brief Point the context's FieldBattleResourcePreloader at the nearest live type-0x20 list item.
     *
     * Skipped while context flags or the focus object block it. Otherwise runs
     * the per-frame list handler, then finds the type-0x20 item nearest to the
     * context object at offset 0x18 among those with a valid word at offset
     * 0x690. The context's FieldBattleResourcePreloader, created on first use, is updated
     * through set_resource_selection when its settings differ from that item's.
     */
    virtual void update();

    /** @brief Ask every listed character to unload. */
    void request_character_unloads();

    /** @brief Clear the tint flags of every listed actor. */
    void clear_actor_tint_flags();

    /**
     * @brief Find a listed object, not a copy, that has a resource's scene loaded.
     * @param key Resource key.
     * @return The first matching object, or null if none matches.
     */
    FieldObject* find_loaded_object_by_resource(s32 key);

    /**
     * @brief Turn fog on or off in the scene of every listed object that has one.
     * @param flag Nonzero for fog.
     */
    void set_scene_fog(s32 flag);

    /**
     * @brief Queue listed objects for release on the field context's rings.
     * @param only_keyed Nonzero to skip objects whose id is zero.
     */
    void queue_object_releases(s32 only_keyed);

    /**
     * @brief Find a listed object by id among the types in a mask.
     * @param key Object id.
     * @param mask Type flags; the object must have at least one of them.
     * @return The first matching object, or null if none matches.
     */
    FieldObject* find_object_by_id(s32 key, u32 mask);

    /** @brief Create the shadow of every listed character. */
    void create_character_shadows();

    /** @brief Release the shadow of every listed character. */
    void release_character_shadows();

    u32 unk94;
    u64 unk98;
    LibTransform root_transform;
};

/** @brief Detach the FieldListObject base and queue it on the resident object queue. */
inline void FieldObjectManager::release()
{
    FieldListObject& base = *this;
    lib_object_detach_owner(&base);
    resident_enqueue_object(g_resident_release_queues, static_cast<FieldListObject*>(this));
}

/**
 * @brief Shared lifecycle for resource loaders registered with the field context.
 *
 * Derived loaders advance reads, release request buffers and schedule their
 * own removal. The 24-byte base keeps the load kind and current state; its
 * vtable at 0x150010 leaves the three lifecycle operations pure virtual.
 */
class FieldResourceLoadTask : public FieldListObject
{
public:
    /** @brief Initialize load kind 5 and the idle request state. */
    FieldResourceLoadTask()
    {
        load_kind = 5;
        request_state = 0;
    }

    virtual ~FieldResourceLoadTask()
    {
    }

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and queue it on the resident object queue. */
    virtual void release();

    /**
     * @brief Advance resource reads or handle a cancellation request.
     * @param cancel_request One requests cancellation; zero advances loading.
     */
    virtual void update_requests(s32 cancel_request) = 0;

    /**
     * @brief Poll cancellation and release request buffers when cleanup can proceed.
     * @return One if a buffer was present before cleanup, two if a buffer remains pending, otherwise zero.
     */
    virtual s32 poll_request_release() = 0;

    /**
     * @brief Cancel pending reads or queue the loader for removal.
     * @return One after queuing the loader for removal, otherwise zero while reads finish.
     */
    virtual s32 request_removal() = 0;

    /**
     * @brief Read the loader kind used when coordinating resource requests.
     * @return The stored load kind.
     */
    virtual u8 get_load_kind();

    u8 load_kind;
    u8 request_state;
};

/** Seven-float interpolation state followed by vtable D_159960. */
class FieldHermiteSegment : public FieldHermiteCoefficients
{
public:
    FieldHermiteSegment();

    /**
     * @brief Copy four coefficients and cache the segment's key range, using 1.0f when the range is empty.
     * @param a First coefficient, stored at offset 0.
     * @param b Second coefficient, stored at offset 8.
     * @param c Third coefficient, stored at offset 4.
     * @param d Fourth coefficient, stored at offset 0xC.
     * @param start First key, stored at offset 0x10.
     * @param end Last key, stored at offset 0x14.
     */
    virtual void set_segment(const float* a, const float* b, const float* c, const float* d, float start, float end);

    /**
     * @brief Evaluate the interpolation state.
     * @param key Sort value.
     * @return Interpolated value.
     */
    virtual float evaluate_segment(float key) = 0;
};

/** Interpolation state with vtable D_1591D0, installed by the keyframe constructor. */
class FieldHermiteEvaluator : public FieldHermiteSegment
{
public:
    /**
     * @brief Evaluate the four cached coefficients through the resident interpolation routine.
     * @param key Sort value.
     * @return Interpolated value.
     */
    virtual float evaluate_segment(float key);
};

/** Root of the keyframe classes, with only a destructor, with vtable D_14FF50 in main data. */
class FieldTrackRoot
{
public:
    virtual ~FieldTrackRoot()
    {
    }
};

/**
 * Partial keyframe base with a counted array of 16-byte entries, with vtable
 * D_150090 in main data. Slots 14, 16 and 30-33 are pure virtual. Slots are
 * named after the first implementation.
 */
class FieldHermiteTrackBase : public FieldTrackRoot
{
public:
    /** @brief Clear the pooled flag and reset the keyframe state. */
    FieldHermiteTrackBase();

    /** @brief Free the entry array, then destroy the object. */
    virtual ~FieldHermiteTrackBase();

    /**
     * @brief Replace the entry array with count new entries.
     * @param count Number of entries.
     */
    virtual void allocate_keys(s32 count);

    /**
     * @brief Install an entry array, set both counts, mark the array as installed and cache its span.
     * @param count Number of entries; must be at least one.
     * @param entries Entry array to install.
     */
    virtual void attach_keys(s32 count, FieldHermiteKey* entries);

    /**
     * @brief Store the low nibble at offset 0x2A, then set flag bit 0 at offset 0x2B when either nibble is 4.
     * @param value Value whose low four bits are stored.
     */
    virtual void set_before_mode(s32 value);

    /**
     * @brief Store the high nibble at offset 0x2A, then set flag bit 0 at offset 0x2B when either nibble is 4.
     * @param value Value whose low four bits are stored.
     */
    virtual void set_after_mode(s32 value);

    /**
     * @brief Read the signed cycle count at offset 0x18.
     * @return The stored count.
     */
    virtual s32 get_cycle_count() const;

    /**
     * @brief Append an entry through slot 24.
     * @param x First component, or null.
     * @param y Second component, or null.
     * @param z Third component, or null.
     * @param key Sort value.
     * @return The result of slot 24.
     */
    virtual s32 append_key(const float* x, const float* y, const float* z, float key);

    /** @brief Default virtual handler that performs no work. */
    virtual void func_001DF220();

    /**
     * @brief Set an entry through slot 25.
     * @param index Entry index.
     * @param key Sort value.
     * @param x First component, or null.
     * @param y Second component, or null.
     * @param z Third component, or null.
     * @return The result of slot 25.
     */
    virtual s32 set_key(s32 index, float key, const float* x, const float* y, const float* z);

    /**
     * @brief Insert an entry through slot 26.
     * @param index Entry index.
     * @param key Sort value.
     * @param x First component, or null.
     * @param y Second component, or null.
     * @param z Third component, or null.
     * @return The result of slot 26.
     */
    virtual s32 insert_key(s32 index, float key, const float* x, const float* y, const float* z);

    /**
     * @brief Default entry reader that returns zero.
     * @param index Entry index.
     * @param key Receives the sort value, or null.
     * @param x Receives the first component, or null.
     * @param y Receives the second component, or null.
     * @param z Receives the third component, or null.
     * @return Always 0.
     */
    virtual s32 read_key(s32 index, float* key, float* x, float* y, float* z) const;

    /**
     * @brief Add an entry through slot 27.
     * @param x First component, or null.
     * @param y Second component, or null.
     * @param z Third component, or null.
     * @param key Sort value.
     */
    virtual void add_key(const float* x, const float* y, const float* z, float key);

    /** @brief Default virtual handler that performs no work. */
    virtual void add_zero_key();

    /**
     * @brief Test whether an entry has exactly the given sort value.
     * @param key Sort value to find.
     * @return 1 when a matching entry exists, otherwise 0.
     */
    virtual s32 has_key_at(float key) const;

    /**
     * @brief Pure virtual handler slot 14.
     * @param out Receives a value.
     */
    virtual void get_total_change(float* out) const = 0;

    /**
     * @brief Wrap a value into the span between the first and last entry sort values.
     * @param value Value to wrap.
     * @return value reduced by a whole number of spans, or value unchanged when that number is zero.
     */
    virtual float wrap_key(float value) const;

    /**
     * @brief Pure virtual handler slot 16.
     * @param out Receives a value.
     */
    virtual void get_rate(float* out) const = 0;

    /**
     * @brief Compute the span between the first and last entry sort values.
     * @return The span, or 0.0f when fewer than two entries exist.
     */
    virtual float get_span() const;

    /**
     * @brief Store slot 30's value for a sort value.
     * @param key Sort value.
     * @param out Receives the value.
     */
    virtual void evaluate_to(float key, float* out);

    /**
     * @brief Read the signed entry count at offset 0x20.
     * @return The stored count.
     */
    virtual s16 get_key_count() const;

    /** @brief Delete the object through its virtual destructor. */
    virtual void release_track();

    /**
     * @brief Read the entry array pointer at offset 4.
     * @return The stored entry array, possibly null.
     */
    virtual FieldHermiteKey* get_keys() const;

    /**
     * @brief Reset the entry array pointer, counters, indices, nibbles and ownership flags.
     */
    virtual void reset();

    /**
     * @brief Read the signed halfword at offset 0x22.
     * @return The stored halfword.
     */
    virtual s16 get_key_capacity() const;

    /**
     * @brief Default append handler.
     * @param x First component, or null.
     * @param y Second component, or null.
     * @param z Third component, or null.
     * @param key Sort value.
     * @return Always 0.
     */
    virtual s32 append_key_impl(const float* x, const float* y, const float* z, float key);

    /**
     * @brief Default set handler.
     * @param index Entry index.
     * @param key Sort value.
     * @param x First component, or null.
     * @param y Second component, or null.
     * @param z Third component, or null.
     * @return Always 0.
     */
    virtual s32 set_key_impl(s32 index, float key, const float* x, const float* y, const float* z);

    /**
     * @brief Default insert handler.
     * @param index Entry index.
     * @param key Sort value.
     * @param x First component, or null.
     * @param y Second component, or null.
     * @param z Third component, or null.
     * @return Always 0.
     */
    virtual s32 insert_key_impl(s32 index, float key, const float* x, const float* y, const float* z);

    /**
     * @brief Default add handler.
     * @param x First component, or null.
     * @param y Second component, or null.
     * @param z Third component, or null.
     * @param key Sort value.
     */
    virtual void add_key_impl(const float* x, const float* y, const float* z, float key);

    /**
     * @brief Report a fixed zero value for this receiver class.
     * @return Always 0.0f.
     */
    virtual float get_zero_value() const;

    /**
     * @brief Find the first entry with the requested sort value.
     * @param key Sort value to find.
     * @return The entry's first component, or zero when no entry matches.
     */
    virtual float find_value(float key);

    /**
     * @brief Pure virtual evaluation slot 30.
     * @param key Sort value.
     * @return The value for key.
     */
    virtual float evaluate(float key) = 0;

    /**
     * @brief Pure virtual append slot 31.
     * @param x First component.
     * @param y Second component.
     * @param z Third component.
     * @param key Sort value.
     * @return A status value.
     */
    virtual s32 append_tangent_key(const float* x, const float* y, const float* z, float key) = 0;

    /**
     * @brief Pure virtual set slot 32.
     * @param index Entry index.
     * @param key Sort value.
     * @param x First component.
     * @param y Second component.
     * @param z Third component.
     * @return A status value.
     */
    virtual s32 set_tangent_key(s32 index, float key, const float* x, const float* y, const float* z) = 0;

    /**
     * @brief Pure virtual insert slot 33.
     * @param index Entry index.
     * @param key Sort value.
     * @param x First component.
     * @param y Second component.
     * @param z Third component.
     * @return A status value.
     */
    virtual s32 insert_tangent_key(s32 index, float key, const float* x, const float* y, const float* z) = 0;

    /** @brief Free the entry array unless bit 1 at offset 0x2B marks it as external. */
    void free_keys();

    FieldHermiteKey* keys;
    FieldHermiteKey single_key;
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
    u8 unk2b_3_7 : 5;
};

/** Partial three-component keyframe class, with vtable D_14FEB0 in main data. */
class FieldHermiteTrack : public FieldHermiteTrackBase
{
public:
    /**
     * @brief Copy one entry's sort value and floats to the optional outputs.
     * @param index Entry index; rejected unless below the halfword at offset 0x22.
     * @param key Optional destination for the sort value.
     * @param x Optional destination for the first float.
     * @param y Optional destination for the second float.
     * @param z Optional destination for the third float.
     * @return 1 when the entry was read, or 0 when the array is null or the index is rejected.
     */
    virtual s32 read_key(s32 index, float* key, float* x, float* y, float* z) const;

    /** @brief Clear the cached change and reset the entry array state. */
    virtual void reset();

    /**
     * @brief Evaluate the keyframe track, applying its wrap and extrapolation modes.
     * @param key Sort value.
     * @return Evaluated value; also updates the cached value and scaled change.
     */
    virtual float evaluate(float key);

    virtual ~FieldHermiteTrack()
    {
    }

    /**
     * @brief Append an entry, using 0 for a missing second or third component.
     * @param x First component.
     * @param y Second component, or null.
     * @param z Third component, or null.
     * @param key Sort value.
     * @return The result of slot 31.
     */
    virtual s32 append_key(const float* x, const float* y, const float* z, float key);

    /**
     * @brief Set an entry, using 0 for a missing second or third component.
     * @param index Entry index.
     * @param key Sort value.
     * @param x First component.
     * @param y Second component, or null.
     * @param z Third component, or null.
     * @return The result of slot 32.
     */
    virtual s32 set_key(s32 index, float key, const float* x, const float* y, const float* z);

    /**
     * @brief Insert an entry, using 0 for a missing second or third component.
     * @param index Entry index.
     * @param key Sort value.
     * @param x First component.
     * @param y Second component, or null.
     * @param z Third component, or null.
     * @return The result of slot 33.
     */
    virtual s32 insert_key(s32 index, float key, const float* x, const float* y, const float* z);

    /**
     * @brief Add an entry, using 0 for a missing second or third component.
     * @param x First component.
     * @param y Second component, or null.
     * @param z Third component, or null.
     * @param key Sort value.
     */
    virtual void add_key(const float* x, const float* y, const float* z, float key);

    /** @brief Add an all-zero entry with sort value 0 through slot 11. */
    virtual void add_zero_key();

    /**
     * @brief Virtual handler slot 34.
     * @param x First component.
     * @param y Second component.
     * @param z Third component.
     * @param key Sort value.
     */
    virtual void add_tangent_key(const float* x, const float* y, const float* z, float key);

    /**
     * @brief Store the difference between the float at offset 4 of the last and first entries.
     * @param out Destination for the difference; unchanged when the array pointer is null.
     */
    virtual void get_total_change(float* out) const;

    /**
     * @brief Copy the float at offset 0x50 to the output.
     * @param out Destination for the float.
     */
    virtual void get_rate(float* out) const;

    /**
     * @brief Append an entry after the active ones and refresh the cached span.
     * @param x First float to store.
     * @param y Second float to store.
     * @param z Third float to store.
     * @param key Sort value to store.
     * @return 1 when the entry was appended, or 0 when the array is null or full.
     */
    virtual s32 append_tangent_key(const float* x, const float* y, const float* z, float key);

    /**
     * @brief Write one entry, refreshing the cached span when it is the last active entry.
     * @param index Entry index; rejected unless below the halfword at offset 0x22.
     * @param key Sort value to store.
     * @param x First float to store.
     * @param y Second float to store.
     * @param z Third float to store.
     * @return 1 when the entry was written, or 0 when the array is null or the index is rejected.
     */
    virtual s32 set_tangent_key(s32 index, float key, const float* x, const float* y, const float* z);

    /**
     * @brief Insert an entry before the given active index, shifting later entries up by one.
     * @param index Insertion index; rejected unless below the active count.
     * @param key Sort value to store.
     * @param x First float to store.
     * @param y Second float to store.
     * @param z Third float to store.
     * @return 1 when the entry was inserted, or 0 when the array is null, full or the index is rejected.
     */
    virtual s32 insert_tangent_key(s32 index, float key, const float* x, const float* y, const float* z);

    FieldHermiteEvaluator segment;
    float last_value;
    float rate;
};

/**
 * Partial 28-byte resource request, with vtable D_1530C0 in main data. Its
 * vtable pointer follows its data at offset 0x18.
 */
class FieldResourceRequest
{
public:
    /** @brief Clear request state without releasing storage or changing the capacity. */
    void reset_request()
    {
        file_key = -1;
        buffer_base = 0;
        request_address = 0;
        is_loaded = 0;
        release_when_done = 1;
        borrows_buffer = 0;
        is_unaligned = 0;
        slot_index = 0;
        kind = 0;
    }

    /** @brief Reset request state with buffer ownership enabled. */
    FieldResourceRequest()
    {
        reset_request();
    }

    u32 byte_capacity;
    u32 buffer_base;
    u8 borrows_buffer : 1;
    u8 unk08_1_7 : 7;
    u8 unk09[3];
    s32 file_key;
    u32 request_address;
    u8 slot_index;
    u8 kind;
    u8 is_loaded : 1;
    u8 release_when_done : 1;
    u8 is_unaligned : 1;
    u8 unk16_3_7 : 5;
    u8 unk17;

    /** @brief Release the buffer through its virtual handler, then reset the request. */
    void release()
    {
        release_buffer();
        reset_request();
    }

    /**
     * @brief Return the buffer address, aligned to 128 bytes unless bit 0
     *        at offset 8 or bit 2 at offset 0x16 is set.
     * @return The raw or aligned buffer address.
     */
    u32 buffer_address() const
    {
        if (borrows_buffer || is_unaligned)
        {
            return buffer_base;
        }

        return (buffer_base + 0x7F) & ~0x7F;
    }

    /**
     * @brief Set the record's byte capacity, rounded up to a 2048-byte block.
     * @param capacity Requested capacity in bytes.
     */
    void set_capacity(u32 capacity)
    {
        byte_capacity = (capacity + 0x7FF) & ~0x7FF;
    }

    /**
     * @brief Free the buffer when this request owns it.
     * @return One if the buffer was freed, otherwise zero.
     */
    virtual s32 release_buffer();
};

/**
 * @brief Resource request with completion and cancellation flags for preloading.
 *
 * The 32-byte record retains the base's vtable pointer at offset 0x18.
 */
class FieldPreloadRequest : public FieldResourceRequest
{
public:
    /** @brief Initialize a request with neither completion nor cancellation pending. */
    FieldPreloadRequest();

    /**
     * @brief Clear the preload flags and release the request's buffer.
     * @return The base request's release result.
     */
    virtual s32 release_buffer();

    u8 read_complete : 1;
    u8 cancel_pending : 1;
    u8 unk1c_2_7 : 6;
    u8 unk1d[3];
};

/**
 * @brief Preload a counted array of resources through the resident request queue.
 *
 * The 52-byte object has its completion callback base at offset 0x18.
 * Its primary vtable is at 0x14FFB0; the callback part follows at 0x14FFDC.
 */
class FieldResourcePreloader : public FieldResourceLoadTask, public FieldCallback
{
public:
    /** @brief Clear the record array and state, set the defaults, then reset the records. */
    FieldResourcePreloader();

    /** @brief Free the record array, then destroy the object. */
    virtual ~FieldResourcePreloader();

    /**
     * @brief Advance resource reads or wait for their cancellation and cleanup.
     * @param flag One to request cancellation, zero to continue loading.
     */
    virtual void update_requests(s32 flag);

    /**
     * @brief Poll cancellation and release the requests when cleanup can proceed.
     *
     * State 1 releases every record not flagged by bit 0 at its offset 0x08 and moves to
     * state 10. State 10 only reports. State 9 waits while field_records_blocked() reports
     * a block; otherwise, like any other state, it notes whether a record still has a
     * nonzero buffer address, releases all request_capacity records,
     * and resets the state and current request index.
     * @return 1 if that scan found such a record, otherwise 2 if a record still has a
     *         nonzero buffer address, otherwise 0.
     */
    virtual s32 poll_request_release();

    /**
     * @brief Cancel pending reads or queue the preloader for removal.
     *
     * State 1 cancels reads for records that do not borrow their buffers and
     * enters state 7. States 9 and 10 also enter state 7. That state waits for
     * update_requests to finish the reads and queue removal; other states
     * queue the object immediately through release.
     * @return One after queuing the preloader for removal, otherwise zero.
     */
    virtual s32 request_removal();

    /**
     * @brief Queue a read into the current request's buffer.
     *
     * A missing buffer leaves the request unchanged. Otherwise keeps the resident
     * queue slot in request_address, enters state 1 and clears callback_ready.
     */
    virtual void start_current_read();

    /** @brief Advance past the completed read and skip requests marked as finished. */
    virtual void advance_requests();

    /** @brief Reset the request records, counts and current index without freeing buffers. */
    virtual void reset_requests();

    /** @brief Release the buffer of every allocated request record. */
    virtual void release_requests();

    /**
     * @brief Flush the cache and mark the current read ready for completion handling.
     * @param arg Unused callback argument.
     */
    virtual void on_notify(void* arg);

    /**
     * @brief Replace the record array with count newly constructed records.
     * @param count Number of records to allocate.
     */
    void allocate_requests(s32 count);

    /**
     * @brief Free the buffer of the last request record, other than the current one, that can release it.
     * @return 1 when a record was freed and reset, otherwise 0.
     */
    s32 free_last_request_buffer();

    /**
     * @brief Cancel pending reads or queue the preloader for removal.
     *
     * State 1 cancels reads for records that do not borrow their buffers and
     * enters state 7. States 9 and 10 also enter state 7. That state waits for
     * update_requests to finish the reads and queue removal; other states
     * queue the object immediately through release.
     * @return One after queuing the preloader for removal, otherwise zero.
     */
    s32 func_0025EBC0();

    /**
     * @brief Queue a read into the current request's buffer.
     *
     * A missing buffer leaves the request unchanged. Otherwise keeps the resident
     * queue slot in request_address, enters state 1 and clears callback_ready.
     */
    void func_0025EDD0();

    /**
     * @brief Cancel pending reads or queue the preloader for removal.
     *
     * State 1 cancels reads for records that do not borrow their buffers and
     * enters state 7. States 9 and 10 also enter state 7. That state waits for
     * update_requests to finish the reads and queue removal; other states
     * queue the object immediately through release.
     * @return One after queuing the preloader for removal, otherwise zero.
     */
    s32 func_0025F030();

    /**
     * @brief Finish or cancel pending record requests and report their remaining state.
     * @return One when cancelled storage remains, two when requests remain, or zero otherwise.
     */
    s32 func_0025FC50();

    /**
     * @brief Advance resource reads or wait for their cancellation and cleanup.
     * @param flag One to request cancellation, zero to continue loading.
     */
    void func_0025FF00(s32 flag);

    /**
     * @brief Advance past the completed read and skip requests marked as finished.
     */
    void func_00260410();

    FieldPreloadRequest* requests;
    u32 unk20;
    s32 request_capacity;
    s32 request_priority;
    u8 unk2c;
    u8 request_count;
    u8 current_request;
    u8 unk2f;
    u8 uses_current_heap : 1;
    u8 callback_ready : 1;
    u8 unk30_2_7 : 6;
};

/**
 * Partial list head reached through a listed object's owner pointer at offset
 * 0x10, recording the last object found by field_find_overlapping_object.
 */
class FieldListOwner94 : public FieldListLinks
{
public:
    /**
     * @brief Find the first listed type-0x1 object whose shape passes func_0045F5A0 against the target's shape.
     *
     * Objects equal to the target, with type bit 0x10000 but not 0x200, type-0x10
     * objects with a positive float at offset 0x638, objects failing
     * is_active, with bit 3 at offset 0x204 set, or without an object at offset
     * 0xA8 are skipped. When the target is a type-0x20 object with bit 0 at offset
     * 0x69F set, type-0x10 objects are skipped; type-0x20 objects are skipped when
     * their own bit 0 at offset 0x69F is set or the target is a type-0x10 object
     * with a positive float at offset 0x638.
     * @param target In: object whose shape is tested; nothing is tested when bit 22 at its offset 0x204 is set. Out: the object found.
     * @return True when an object is found; it is also stored at the list's offset 0x94.
     */
    bool field_find_overlapping_object(FieldActor** target);

    u8 unk0c[0x88];
    FieldListLinks* last_match;
};

#endif
