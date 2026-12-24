#ifndef SO3_OVERLAYS_1067_00_SCRIPT_ACTOR_COMMANDS_H
#define SO3_OVERLAYS_1067_00_SCRIPT_ACTOR_COMMANDS_H

#include "types.h"
#include "overlays/1067-00/object_lists.h"

class FieldScriptAttachment;
class FieldActor;
class FieldCharacterActor;
class FieldSceneResourceLoader;
class FieldSceneResourceRequest;
struct FieldVec4A;

/** Four aligned floating-point components; C++ copies them as one 128-bit word. */
typedef FieldVec4A FieldVector2624;

/** Header of a field script's data: the offsets of its resource data and its record table; the code follows at 0x20. */
typedef struct FieldScriptData
{
    u32 unk00;
    u32 resource_offset;
    u32 record_offset;
} FieldScriptData;

/**
 * @brief Read a transform's additional local translation; the field transforms' vtables share this copy.
 * @param transform Transform to read.
 * @return Stored translation.
 */
const LibVector4* transform_offset_translation(const LibTransform* transform);

/**
 * @brief Read a transform's additional local rotation; the field transforms' vtables share this copy.
 * @param transform Transform to read.
 * @return Stored quaternion in x, y, z, w order.
 */
const LibVector4* transform_offset_rotation(const LibTransform* transform);

/**
 * @brief Read a transform's additional local scale; the field transforms' vtables share this copy.
 * @param transform Transform to read.
 * @return Stored scale vector.
 */
const LibVector4* transform_offset_scale(const LibTransform* transform);

/**
 * @brief Set the actor's rotation, aim its facing along the rotated z axis, and optionally interpolate the turn.
 * @param object Actor to update.
 * @param vector New rotation.
 * @param duration Interpolation duration; zero updates immediately.
 */
void set_rotation_and_facing(void* object, const FieldVector2624* vector, float duration);

/**
 * @brief Update the actor heading, optionally interpolating it.
 * @param actor Actor whose orientation to update.
 * @param heading Heading in radians.
 * @param duration Interpolation duration; zero updates immediately.
 */
void update_heading(struct FieldActor* actor, float heading, float duration);

/**
 * @brief Release the actor's attached resources.
 * @param actor Actor to update.
 */
void release_attached_resources(FieldCharacterActor* actor);

/**
 * @brief Load one of the actor's alternative models from its 'CHAR' resource and add its node to the actor's list.
 * @param actor Actor to update.
 * @param key Resource key.
 */
void load_alternative_model(FieldCharacterActor* actor, u32 key);

/**
 * @brief Clamp a signed byte to 4, store it, and set the adjacent active bit.
 * @param object Receiver holding the byte and flag.
 * @param value Signed byte to store.
 */
void set_dangling_slot_count(FieldCharacterActor* object, s8 value);

/**
 * @brief Create and register the field's singleton effect objects that don't exist yet.
 * @return Always one.
 */
s32 create_singleton_effects(void);

/** Common scene-resource loader with request slots and a completion callback. */
class FieldSceneResourceLoader : public FieldResourceLoadTask, public FieldCallback
{
public:
    /** @brief Initialize the common resource-loader state. */
    FieldSceneResourceLoader()
    {
        unk2c = 0x80;
        request_capacity = 0;
        request_priority = FIELD_RESOURCE_PRIORITY;
        requests = 0;
        callback_ready = 0;
#ifdef SO3_FIELD_1070
        debug_watch = -1;
#else
        uses_current_heap = 0;
#endif
        reset_requests();
    }

    /**
     * @brief Test whether the request callback is ready.
     * @return True when ready.
     */
    bool request_ready() const
    {
        return callback_ready;
    }

    /** @brief Destroy the common resource-loader state. */
    virtual ~FieldSceneResourceLoader();

    /**
     * @brief Advance reads or handle cancellation.
     * @param cancel_request One requests cancellation; zero advances reads.
     */
    virtual void update_requests(s32 cancel_request);

    /**
     * @brief Poll cancellation and release request buffers once reads finish.
     * @return One if a buffer was present before cleanup, two if a buffer remains pending, otherwise zero.
     */
    virtual s32 poll_request_release();

    /**
     * @brief Cancel pending reads or queue the loader for removal, according to its state.
     * @return One after queuing the loader for removal, otherwise zero.
     */
    virtual s32 request_removal();

    /** @brief Start a read for the current request when it has a buffer. */
    virtual void start_current_read();

    /** @brief Consume completion, skip available requests, and select the next request. */
    virtual void advance_requests();

    /**
     * @brief Reset request slots, counts, and the completion callback.
     * Existing buffer addresses are cleared without freeing their storage.
     */
    virtual void reset_requests();

    /** @brief Release resources in every allocated request slot. */
    virtual void release_requests();

    /**
     * @brief Mark the pending request ready.
     * @param arg Unused callback argument.
     */
    virtual void on_notify(void* arg);

    /**
     * @brief Start the request for the current record when its buffer address is nonzero.
     */
    void start_current_read_copy2();

    /**
     * @brief Advance the current request and skip marked records after it finishes.
     */
    void advance_requests_copy2();

    /**
     * @brief Release the request records, run the base destructors and free the loader when asked.
     * @param flags Positive to free the storage.
     * @return The loader.
     */
    FieldSceneResourceLoader* deleting_destructor_copy(s16 flags);

    /**
     * @brief Advance record requests or handle a requested cancellation.
     * @param cancel_request One requests cancellation; zero advances reads.
     */
    void update_requests_copy2(s32 cancel_request);

    /**
     * @brief Finish or cancel pending records.
     * @return One if a buffer was present before cleanup, two if a buffer remains pending, otherwise zero.
     */
    s32 poll_request_release_copy2();

    /**
     * @brief Cancel pending reads or queue the loader for removal.
     *
     * State 1 cancels reads for records that do not borrow their buffers and
     * enters state 7. States 9 and 10 also enter state 7. That state waits for
     * update_requests to finish the reads and queue removal; other states
     * queue the object immediately through release.
     * @return One after queuing the loader for removal, otherwise zero.
     */
    s32 request_removal_copy();

    /**
     * @brief Start the request for the current record when its buffer address is nonzero.
     */
    void start_current_read_copy();

    /**
     * @brief Find the first record of a kind whose buffer address is nonzero.
     * @param kind Record kind to find.
     * @return The record, or null when none qualifies.
     */
    FieldSceneResourceRequest* find_first_record_of_kind(u8 kind);

    /**
     * @brief Finish or cancel pending records.
     * @return One if a buffer was present before cleanup, two if a buffer remains pending, otherwise zero.
     */
    s32 poll_request_release_copy();

    /**
     * @brief Advance record requests or handle a requested cancellation.
     * @param cancel_request One requests cancellation; zero advances reads.
     */
    void update_requests_copy(s32 cancel_request);

    /**
     * @brief Advance the current request and skip marked records after it finishes.
     */
    void advance_requests_copy();

    /** @brief Release resources in every allocated request slot. */
    void release_requests_copy();

    /**
     * @brief Flush the cache once and mark the request callback ready.
     * @param arg Callback argument; unused.
     */
    void on_notify_copy(void* arg);

    /** @brief Release resources in every allocated request slot. */
    void release_requests_copy2();

    /**
     * @brief Flush the cache once and mark the request callback ready.
     * @param arg Callback argument; unused.
     */
    void on_notify_copy2(void* arg);

    /** @brief Release resources in every allocated request slot. */
    void release_requests_copy3();

    /**
     * @brief Flush the cache once and mark the request callback ready.
     * @param arg Callback argument; unused.
     */
    void on_notify_copy3(void* arg);

    FieldSceneResourceRequest* requests;
    FieldCallback* completion_callback;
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

/** Object a script keeps in its own update list, found again by its key (find_attached_object). */
class FieldScriptAttachment : public FieldListObject
{
public:
    /** @brief Clear the queue state word. */
    FieldScriptAttachment()
    {
        key = 0;
    }

    /**
     * @brief Allocate through the Lib heap.
     * @param size Required storage.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    virtual ~FieldScriptAttachment()
    {
    }

    /** @brief Add this object to the resident queue. */
    virtual void release();

    u8 unk14[4];
    u32 key;
};

/** Script attachment that holds the script while any actor still has queued commands. */
class FieldWaitActorCommandsTask : public FieldScriptAttachment
{
public:
    virtual ~FieldWaitActorCommandsTask();

    /** @brief Unlink and add this object to the resident queue. */
    virtual void release();

    /** @brief Process the resident entries. */
    virtual void update();

    float unk1c;
};

/** Small callback object storing three byte flags and a word. */
class FieldDisplayEffectRequest : public FieldListObject
{
public:
    /**
     * @brief Allocate from the Lib heap.
     * @param size Allocation size.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    virtual ~FieldDisplayEffectRequest();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /** @brief Unlink and release the object. */
    virtual void release();

    /** @brief Invoke the packed-field callback and release this object. */
    virtual void update();

    u8 unk14[4];
    u8 enabled;
    u8 unk19;
    u8 unk1a;
    s32 level;
};

/**
 * @brief Wrap a value into one period, keeping its sign.
 * @param value Value to wrap.
 * @param period Period length.
 * @return The value less its whole periods.
 */
static inline float field_wrap(float value, float period)
{
    s32 turns = value / period;
    return value - turns * period;
}

#endif
