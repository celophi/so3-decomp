#ifndef SO3_OVERLAYS_1067_00_CHARACTER_MANAGER_H
#define SO3_OVERLAYS_1067_00_CHARACTER_MANAGER_H

#include "types.h"
#include "align.h"
#include "overlays/lib/screen_rect_inlines.h"
#include "main/resident_data.h"
#include "main/object_list.h"

#define FIELD_RESOURCE_READ_TAG 0x80000000
#define FIELD_RESOURCE_PRIORITY 0x34BC0
#define FIELD_ALLOCATION_ATTEMPTS 8

class FieldListLinks;
class FieldActor;
class FieldCharacterActor;
class FieldObject;
class FieldSharedCameraImage;
class FieldListObject;
class FieldResourceLoadTask;
class FieldResourceLoaderList;
struct FieldVec4A;
class LibTransform;
struct LibUpdateList;
struct ResidentResourceHeader;

/** 16-byte entry of the array owned by FieldHermiteTrackBase: a sort value followed by three floats. */
struct FieldHermiteKey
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
};

/** Partial record of four copied floats, a start/end pair and their cached nonzero span. */
struct FieldHermiteCoefficients
{
    float start_value;
    float end_value;
    float start_tangent;
    float end_tangent;
    float start_key;
    float end_key;
    float key_span;
};

/** Resident scale used when caching the change in an evaluated keyframe value. */
extern float g_inverse_frame_ticks;

/**
 * @brief Detach the supplied object and invoke its release handler.
 * @param list First argument; unused by this callee.
 * @param object Object to detach and release.
 */
void field_detach_and_release(void* list, void* object);

/**
 * @brief Switch the player between its shadow models and shadow copies in five seconds, unless keep_shadow_mode is set.
 * @param object Player actor.
 * @param flag Whether the shadow copies are shown when the delay runs out.
 */
void schedule_shadow_switch(void* object, s32 flag);

/**
 * @brief Poll other loaders in reverse snapshot order until one reports released buffers.
 * @param owner Resource-loader list whose registered nodes are inspected.
 * @param excluded Loader whose buffers must be retained.
 * @return One when a loader reports released buffers, otherwise zero.
 */
u8 field_reclaim_loader_buffers(FieldResourceLoaderList* owner, FieldListObject* excluded);

/**
 * @brief Release the character's reflection, if it has one.
 * @param actor Character actor.
 */
void field_character_release_reflection(FieldCharacterActor* actor);

/**
 * @brief Give the character a reflection when it has a scene, the map is outside 699 to 801 and has mirrors.
 * @param actor Character actor.
 */
void field_character_create_reflection(FieldCharacterActor* actor);

/**
 * @brief Queue a request to unload a streamed actor whose load was requested: a loaded actor is unloaded first, one
 * still loading only has its resources released.
 * @param actor Actor to unload.
 * @param flag Nonzero to delay the unload by a random 0 or 1 frames.
 */
void field_character_request_unload(FieldCharacterActor* actor, s32 flag);

#ifdef SO3_FIELD_1070
/**
 * @brief Queue a request to unload a streamed actor whose load was requested, without a delay.
 * @param object Character actor.
 */
void field_character_request_unload(void* object);
#endif

/** Resident Lib list that many Field objects insert themselves into. */
extern LibUpdateList* g_update_list;

/**
 * @brief Append an object to the release rings unless they are full.
 * @param queue FieldReleaseRings receiving the object.
 * @param object Object to append.
 * @return 1 when the object was appended, 0 when the buffer is full.
 */
s32 field_release_queue_push(void* queue, void* object);

extern FieldSharedCameraImage* g_shared_camera_image;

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
     * @brief Pass the renderable entries of each listed character's scene to the g_renderer manager.
     *
     * Inactive characters and characters without a scene are skipped. At most 32
     * entries are collected per character.
     */
    void submit_character_entries();

    /**
     * @brief Put each listed object back in its initial state.
     *
     * Rigid bodies return to their initial pose, type-0x20000 objects are
     * detached and released, and enemies without a parent go back to their
     * spawn position. Afterwards the shared camera image, if any, is destroyed
     * and its user count cleared.
     */
    void reset_object_states();

    /**
     * @brief Show or hide the listed actors and type-0x20000 objects.
     *
     * Suspended objects are skipped. With mode 2 or more, each object's own
     * is_hidden and models_hidden flags are restored and the player's shadow switch is
     * re-armed; otherwise mode and arg are passed to set_visible.
     * @param mode Visibility passed to set_visible, or 2 or more to restore each object's own settings.
     * @param arg Second set_visible argument when mode is below 2.
     */
    void set_actors_visible(s8 mode, s32 arg);

    /**
     * @brief Test the listed shaped objects other than self with collision_hits_segment.
     *
     * Named actor bases without type bit 0x200, inactive actors, actors without
     * collision and actors without a shape channel are skipped.
     * @param self Object to skip; nothing is tested while it passes through objects.
     * @param arg0 First argument passed to collision_hits_segment.
     * @param arg1 Second argument passed to collision_hits_segment.
     * @return 1 when a test succeeds, otherwise 0.
     */
    bool test_listed_shapes(FieldActor* self, void* arg0, void* arg1);

    /**
     * @brief Release listed objects, optionally preserving the focus object and clearing its track.
     * @param preserve_focus Nonzero to clear the focus object's track instead of releasing the object.
     */
    void release_objects(s32 preserve_focus);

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

    /** @brief Detach from the owning list. */
    void detach_owner()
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
    void queue_object_release();

    /**
     * @brief Allocate a 128-byte-aligned buffer, retrying after other listed loaders release storage.
     * @param size Requested buffer size in bytes.
     * @param mode Nonzero for the library allocator, zero for the resident allocator.
     * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
     */
    void* allocate_loader_buffer(u32 size, s32 mode);

    /**
     * @brief Allocate a 128-byte-aligned buffer, retrying after other loaders release storage.
     * @param size Requested buffer size in bytes.
     * @param mode Nonzero for the library allocator, zero for the resident allocator.
     * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
     */
    void* allocate_preload_buffer(u32 size, s32 mode);

    /**
     * @brief Allocate a 128-byte-aligned buffer, retrying after other loaders release storage.
     * @param size Requested size in bytes.
     * @param mode Nonzero for the Lib allocator, zero for the resident allocator.
     * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
     */
    void* allocate_request_buffer(u32 size, s32 mode);

    /**
     * @brief Allocate a 128-byte-aligned buffer, retrying after other loaders release storage.
     * @param size Requested buffer size in bytes.
     * @param mode Nonzero for the library allocator, zero for the resident allocator.
     * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
     */
    void* allocate_scene_buffer(u32 size, s32 mode);

    /**
     * @brief Allocate a 128-byte-aligned buffer, retrying after other listed loaders release storage.
     * @param size Requested buffer size in bytes.
     * @param mode Nonzero for the library allocator, zero for the resident allocator.
     * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
     */
    void* allocate_scene_buffer_copy(u32 size, s32 mode);

    /**
     * @brief Allocate a 128-byte-aligned buffer, retrying after other listed loaders release storage.
     * @param size Requested buffer size in bytes.
     * @param mode Nonzero for the library allocator, zero for the resident allocator.
     * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
     */
    void* allocate_scene_buffer_copy2(u32 size, s32 mode);

    s16 list_kind;
    u8 is_listed;
    u8 list_flags;
    LibUpdateList* owner;
};

/**
 * Partial base class with two virtual handlers, with vtable D_150000 in main
 * data. Slot 1 is named after its lowest known override (on_notify); its
 * own implementation is FieldCallback::on_notify.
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

/**
 * @brief Owner of the field's listed objects: updates them each frame, sorted by height, and runs list-wide queries.
 *
 * Vtable D_14FE30 in main data.
 */
class FieldObjectManager : public LibUpdateList, public FieldListObject, public FieldObjectManagerPadding, public FieldCallback
{
public:
    static void* operator new(u32 size);

    FieldObjectManager();

    // TODO: guessed. An inline first virtual makes every unit that needs the
    // vtable emit it, and the game keeps object_lists' thunk copies.
    /** @brief Detach the FieldListObject base and queue it on the resident object queue. */
    virtual void release();

    /** @brief Detach the root transform, then destroy the object. */
    virtual ~FieldObjectManager();

    static void operator delete(void* object)
    {
        lib_free(object);
    }

    /**
     * @brief Load each listed actor's resource again.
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
     * second entry on by unk464 (rigid bodies) or the height of their position.
     * Unless the loader's current object is still waiting out its activation
     * delay, live items are updated and live actors run step_motion,
     * resolve_collisions and step_physics; every live item runs apply_motion.
     * Nothing happens while the menu is active.
     */
    virtual void update_nodes();

    /**
     * @brief Update the listed objects, then point the context's FieldBattleResourcePreloader at the nearest enemy.
     *
     * Skipped while context flags or the focus object block it. Otherwise runs
     * update_nodes, then finds the enemy with a battle group nearest to the
     * player. The context's FieldBattleResourcePreloader, created on first use,
     * is updated through select_battle when its battle differs from
     * that enemy's.
     */
    virtual void update();

    /**
     * @brief Get the object list's sentinel as the links the listed objects chain from.
     * @return List head; iteration ends when it comes back to it.
     */
    FieldListLinks* list_head()
    {
        return reinterpret_cast<FieldListLinks*>(&sentinel);
    }

    /**
     * @brief Get how many objects are listed.
     * @return Object count.
     */
    u32 object_count() const
    {
        return node_count;
    }

    /** @brief Ask every listed character to unload. */
    void request_character_unloads();

    /** @brief Clear the footprint flags of every listed actor. */
    void clear_actor_footprint_flags();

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

    /** @brief Create the reflection of every listed character. */
    void create_character_reflections();

    /** @brief Release the reflection of every listed character. */
    void release_character_reflections();

    /**
     * @brief Find the first listed shaped object whose shape overlaps the target's shape (collisions_touch).
     *
     * The target itself, named actor bases without type bit 0x200, players still
     * repelling, inactive actors, actors without collision and actors without a
     * shape channel are skipped. When the target is an enemy that ignores player
     * contact, players are skipped; enemies are skipped when they ignore player
     * contact themselves or the target is a player still repelling.
     * @param target In: object whose shape is tested; nothing is tested while it passes through objects. Out: the object found.
     * @return True when an object is found; it is also stored in last_match.
     */
    bool find_overlapping_object(FieldActor** target);

    FieldObject* last_match;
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

/** Loader kinds reported by FieldResourceLoadTask::get_load_kind. */
enum
{
    FIELD_LOAD_KIND_SCRIPT = 0,
    FIELD_LOAD_KIND_CONTEXT = 1,
    FIELD_LOAD_KIND_BATTLE = 2,
    FIELD_LOAD_KIND_SOUND_BANK = 3,
    FIELD_LOAD_KIND_RANGE = 4,
    FIELD_LOAD_KIND_DEFAULT = 5,
    FIELD_LOAD_KIND_MUSIC = 6,
    FIELD_LOAD_KIND_KEYED = 8
};

/** Request states shared by the resource loaders. */
enum
{
    FIELD_REQUEST_IDLE = 0,
    FIELD_REQUEST_READING = 1,
    FIELD_REQUEST_READ = 2,
    FIELD_REQUEST_NEXT_BLOCK = 3,
    FIELD_REQUEST_DECODING = 4,
    FIELD_REQUEST_COMPLETE = 5,
    FIELD_REQUEST_WAITING = 6,
    FIELD_REQUEST_REMOVING = 7,
    FIELD_REQUEST_CANCELLED = 9,
    FIELD_REQUEST_RECLAIMING = 10
};

/** Object id bit set on keyed objects while the field is saved, which keeps them out of the list updates. */
enum
{
    FIELD_OBJECT_ID_SUSPENDED = 0x80000000
};

/** What poll_request_release did with a loader's buffers. */
enum
{
    FIELD_RELEASE_NOTHING_HELD = 0,
    FIELD_RELEASE_FREED = 1,
    FIELD_RELEASE_STILL_HELD = 2
};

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
    /** @brief Start with the default load kind and an idle request state. */
    FieldResourceLoadTask()
    {
        load_kind = FIELD_LOAD_KIND_DEFAULT;
        request_state = FIELD_REQUEST_IDLE;
    }

    virtual ~FieldResourceLoadTask()
    {
    }

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
#ifdef SO3_FIELD_1070
    virtual s32 get_default_list_kind()
    {
        return 3;
    }
#else
    virtual s32 get_default_list_kind();
#endif

    /** @brief Detach the object and queue it on the resident object queue. */
#ifdef SO3_FIELD_1070
    virtual void release()
    {
        lib_object_detach_owner(this);
        resident_enqueue_object(g_resident_release_queues, this);
    }
#else
    virtual void release();
#endif

    /**
     * @brief Move the reads on, or drop them while another loader goes first.
     * @param must_wait One while another loader goes first, which drops a running read; zero to go on.
     */
    virtual void update_requests(s32 must_wait) = 0;

    /**
     * @brief Poll cancellation and release request buffers when cleanup can proceed.
     * @return A FIELD_RELEASE value.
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
#ifdef SO3_FIELD_1070
    virtual u8 get_load_kind()
    {
        return load_kind;
    }
#else
    virtual u8 get_load_kind();
#endif

    u8 load_kind;
    u8 request_state;
};

/** Seven-float interpolation state followed by vtable D_159960. */
class FieldHermiteSegment : public FieldHermiteCoefficients
{
public:
    FieldHermiteSegment();

    /**
     * @brief Copy the segment's end values and tangents and cache its key range, using 1.0f when the range is empty.
     * @param from_value Start value.
     * @param from_tangent Start tangent.
     * @param to_value End value.
     * @param to_tangent End tangent.
     * @param start Start key.
     * @param end End key.
     */
    virtual void set_segment(const float* from_value, const float* from_tangent, const float* to_value,
                             const float* to_tangent, float start, float end);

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

    // TODO: These four are the root's defaults for its key slots. The track bases declare those slots with typed
    // keys instead of Lib's void* ones, so they can't be virtual here without moving every base's slots.

    /**
     * @brief Append a keyframe; the root ignores it.
     * @param value Keyframe value; unused.
     * @param first First tangent; unused.
     * @param second Second tangent; unused.
     * @param key Sort key; unused.
     * @return Always zero.
     */
    s32 append_key(const void* value, const void* first, const void* second, float key) const;

    /**
     * @brief Replace an indexed keyframe; the root ignores it.
     * @param index Keyframe index; unused.
     * @param key Sort key; unused.
     * @param value Keyframe value; unused.
     * @param first First tangent; unused.
     * @param second Second tangent; unused.
     * @return Always zero.
     */
    s32 set_key(s32 index, float key, const void* value, const void* first, const void* second) const;

    /**
     * @brief Insert a keyframe at an index; the root ignores it.
     * @param index Keyframe index; unused.
     * @param key Sort key; unused.
     * @param value Keyframe value; unused.
     * @param first First tangent; unused.
     * @param second Second tangent; unused.
     * @return Always zero.
     */
    s32 insert_key(s32 index, float key, const void* value, const void* first, const void* second) const;

    /**
     * @brief Store the single keyframe that applies before the key array; the root ignores it.
     * @param value Keyframe value; unused.
     * @param first First tangent; unused.
     * @param second Second tangent; unused.
     * @param key Sort key; unused.
     */
    void add_key(const void* value, const void* first, const void* second, float key);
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
     * @brief Store the end mode used before the first key, then set extends_segment when either end mode is
     *        LIB_TRACK_END_EXTEND_SEGMENT.
     * @param value End mode; only its low four bits are stored.
     */
    virtual void set_before_mode(s32 value);

    /**
     * @brief Store the end mode used after the last key, then set extends_segment when either end mode is
     *        LIB_TRACK_END_EXTEND_SEGMENT.
     * @param value End mode; only its low four bits are stored.
     */
    virtual void set_after_mode(s32 value);

    /**
     * @brief Read the number of spans the last evaluated key was wrapped by.
     * @return The cycle count.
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

    /**
     * @brief Append a keyframe from an unpacked record; the base ignores it.
     * @param record Keyframe record in the track's own layout.
     */
    virtual void append_key_record(const void* record);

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
     * @brief Read the number of keys in use.
     * @return The key count.
     */
    virtual s16 get_key_count() const;

    /** @brief Delete the object through its virtual destructor. */
    virtual void release_track();

    /**
     * @brief Read the key array.
     * @return The key array, possibly null.
     */
    virtual FieldHermiteKey* get_keys() const;

    /**
     * @brief Reset the entry array pointer, counters, indices, nibbles and ownership flags.
     */
    virtual void reset();

    // The older Field build (1070-00) has no key capacity slot.
#ifndef SO3_FIELD_1070
#ifndef SO3_BATTLE_3253
    /**
     * @brief Read the number of keys the array can hold.
     * @return The key capacity.
     */
    virtual s16 get_key_capacity() const;
#endif
#endif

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

#ifdef SO3_FIELD_1070
    // The older Field build (1070-00) gives the tangent add its slot here.
    virtual void add_tangent_key(const float* x, const float* y, const float* z, float key) = 0;
#endif

#ifdef SO3_FIELD_1070
    // The older Field build (1070-00) has the insert slot first and the append slot last.
    virtual s32 insert_tangent_key(s32 index, float key, const float* x, const float* y, const float* z) = 0;
#else
    /**
     * @brief Pure virtual append slot 31.
     * @param x First component.
     * @param y Second component.
     * @param z Third component.
     * @param key Sort value.
     * @return A status value.
     */
    virtual s32 append_tangent_key(const float* x, const float* y, const float* z, float key) = 0;
#endif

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

#ifdef SO3_FIELD_1070
    virtual s32 append_tangent_key(const float* x, const float* y, const float* z, float key) = 0;
#else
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
#endif

    /** @brief Free the key array unless it is external. */
    void free_keys();

    /**
     * @brief Wrap a key into the entry span, recording the whole number of spans in cycle_count.
     * @param key Key to wrap.
     * @return key minus the recorded number of spans; mirrored back from the last entry on odd counts
     *         when the end mode on that side is LIB_TRACK_END_PING_PONG. key unchanged when the count is zero.
     */
    float fold_key(float key);

    /**
     * @brief Find the segment containing a key, or select endpoint extrapolation.
     * @param key Sort value.
     * @param lower Receives the lower entry index.
     * @param upper Receives the upper entry index.
     * @return Nonzero when the key requires endpoint extrapolation.
     */
    u8 find_segment(float key, s32* lower, s32* upper);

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
     * @param index Entry index; rejected unless below the key capacity.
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
     * @brief Store the difference between the last and first key values.
     * @param out Destination for the difference; unchanged when the array pointer is null.
     */
    virtual void get_total_change(float* out) const;

    /**
     * @brief Copy the rate of change of the last evaluated value to the output.
     * @param out Destination for the rate.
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
     * @param index Entry index; rejected unless below the key capacity.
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
     * @brief Return the buffer address, aligned to 128 bytes unless the buffer
     *        is borrowed or marked unaligned.
     * @return The raw or aligned buffer address.
     */
    u32 buffer_address() const
    {
        if (borrows_buffer || is_unaligned)
        {
            return buffer_base;
        }

        return ALIGN_128(buffer_base);
    }

    /**
     * @brief Get the loaded resource file at the buffer address.
     * @return The file's header.
     */
    ResidentResourceHeader* resource_header() const
    {
        return reinterpret_cast<ResidentResourceHeader*>(buffer_address());
    }

    /**
     * @brief Set the record's byte capacity, rounded up to whole disc sectors.
     * @param capacity Requested capacity in bytes.
     */
    void set_capacity(u32 capacity)
    {
        byte_capacity = round_up_to_sector(capacity);
    }

    /**
     * @brief Free the buffer when this request owns it.
     * @return One if the buffer was freed, otherwise zero.
     */
    // The older Field build (1070-00) gives requests no vtable.
#ifdef SO3_FIELD_1070
    s32 release_buffer();
#else
    virtual s32 release_buffer();
#endif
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

#ifdef SO3_FIELD_1070
    /** @brief Clear the completion flag, then reset the base request. */
    void reset_request()
    {
        read_complete = 0;
        FieldResourceRequest::reset_request();
    }
#else
    /**
     * @brief Clear the preload flags and release the request's buffer.
     * @return The base request's release result.
     */
    virtual s32 release_buffer();
#endif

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

    /**
     * @brief Test whether the request callback is ready.
     * @return True when ready.
     */
    bool request_ready() const
    {
        return callback_ready;
    }

    /** @brief Free the record array, then destroy the object. */
    virtual ~FieldResourcePreloader();

    /**
     * @brief Advance resource reads or wait for their cancellation and cleanup.
     * @param must_wait One while another loader goes first, which drops a running read; zero to go on.
     */
    virtual void update_requests(s32 must_wait);

    /**
     * @brief Poll cancellation and release the requests when cleanup can proceed.
     *
     * While reading, cancels the reads of every record that does not borrow its buffer and
     * moves to FIELD_REQUEST_RECLAIMING, which only reports. FIELD_REQUEST_CANCELLED waits while
     * resource_reads_busy() reports a running read; otherwise, like any other state, it notes whether a record still has a
     * nonzero buffer address, releases all request_capacity records,
     * and resets the state and current request index.
     * @return 1 if that scan found such a record, otherwise 2 if a record still has a
     *         nonzero buffer address, otherwise 0.
     */
    virtual s32 poll_request_release();

    /**
     * @brief Cancel pending reads or queue the preloader for removal.
     *
     * While reading, cancels the reads of records that do not borrow their
     * buffers and enters FIELD_REQUEST_REMOVING, as do the cancelled and
     * reclaiming states. That state waits for update_requests to finish the
     * reads and queue removal; other states queue the object at once through
     * release.
     * @return One after queuing the preloader for removal, otherwise zero.
     */
    virtual s32 request_removal();

    /**
     * @brief Queue a read into the current request's buffer.
     *
     * A missing buffer leaves the request unchanged. Otherwise keeps the resident
     * queue slot in request_address, enters FIELD_REQUEST_READING and clears callback_ready.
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
     * @brief Free the last buffer that isn't being read into, to make room; the first request keeps its buffer.
     * @return One when a buffer was freed, otherwise zero.
     */
    s32 free_last_request_buffer();

    /**
     * @brief Cancel pending reads or queue the preloader for removal.
     *
     * While reading, cancels the reads of records that do not borrow their
     * buffers and enters FIELD_REQUEST_REMOVING, as do the cancelled and
     * reclaiming states. That state waits for update_requests to finish the
     * reads and queue removal; other states queue the object at once through
     * release.
     * @return One after queuing the preloader for removal, otherwise zero.
     */
    s32 request_removal_copy();

    /**
     * @brief Queue a read into the current request's buffer.
     *
     * A missing buffer leaves the request unchanged. Otherwise keeps the resident
     * queue slot in request_address, enters FIELD_REQUEST_READING and clears callback_ready.
     */
    void start_current_read_copy();

    /**
     * @brief Cancel pending reads or queue the preloader for removal.
     *
     * While reading, cancels the reads of records that do not borrow their
     * buffers and enters FIELD_REQUEST_REMOVING, as do the cancelled and
     * reclaiming states. That state waits for update_requests to finish the
     * reads and queue removal; other states queue the object at once through
     * release.
     * @return One after queuing the preloader for removal, otherwise zero.
     */
    s32 request_removal_copy2();

    /**
     * @brief Cancel the reads, or release the buffers once no read is pending.
     * @return A FIELD_RELEASE value.
     */
    s32 poll_request_release_copy();

    /**
     * @brief Advance resource reads or wait for their cancellation and cleanup.
     * @param must_wait One while another loader goes first, which drops a running read; zero to go on.
     */
    void update_requests_copy(s32 must_wait);

    /**
     * @brief Advance past the completed read and skip requests marked as finished.
     */
    void advance_requests_copy();

    FieldPreloadRequest* requests;
    u32 completion_callback;
    s32 request_capacity;
    s32 request_priority;
#ifdef SO3_FIELD_1070
    s32 debug_watch;
#endif
    u8 unk2c;
    u8 request_count;
    u8 current_request;
    u8 keep_buffer;
#ifdef SO3_FIELD_1070
    u8 callback_ready : 1;
    u8 unk34_1_7 : 7;
#else
    u8 uses_current_heap : 1;
    u8 callback_ready : 1;
    u8 unk30_2_7 : 6;
#endif
};

#endif
