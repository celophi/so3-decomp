#ifndef SO3_OVERLAYS_1067_00_CONTEXT_RESOURCE_LOADER_H
#define SO3_OVERLAYS_1067_00_CONTEXT_RESOURCE_LOADER_H

#include "types.h"
#include "overlays/1067-00/character_resources.h"

class FieldControllerList;
class FieldContextResourceLoader;

/** Request kinds a context resource loader queues for a field resource. */
enum
{
    FIELD_RECORD_BASE_FILE = 0,
    FIELD_RECORD_MAP_FILE = 1,
    FIELD_RECORD_AUXILIARY_FILE = 2,
    FIELD_RECORD_KIND_COUNT = 3
};

s32 field_auxiliary_file_key(s32 resource_index, s32 flag);

void field_controllers_release_resources(void* controllers);

/**
 * 0x20-byte base of the objects in the context's controller list, with native table 0x1553B0. The field calls
 * set_attached_flag on every controller when a menu opens and clear_attached_flag when it closes.
 */
class FieldController : public FieldListObject
{
public:
    /** @brief Initialize the controller state. */
    FieldController()
    {
        unk1C_0 = 0;
        unk18 = 0;
    }

    virtual ~FieldController()
    {
    }

    /** @brief Detach the controller and queue it for release. */
    virtual void release();

    /** @brief Default reset handler. */
    virtual void release_resources();

    /** @brief Clear the controller's state bit. */
    virtual void clear_state_bit();

    /** @brief Default handler that performs no work. */
    virtual void set_attached_flag();

    /** @brief Default handler that performs no work. */
    virtual void clear_attached_flag();

    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    u8 unk14[4];
    s32 unk18;
    u8 unk1C_0 : 1;
    u8 unk1C_1_7 : 7;
};

/** 0x90-byte list of the context's FieldController objects, with its secondary list base at offset 0x14. */
class FieldControllerList : public FieldListObject, public FieldUpdateList
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object)
    {
        func_004DB570(object);
    }

    FieldControllerList()
    {
    }

    virtual ~FieldControllerList();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach this node and queue it for release. */
    virtual void release();

    /** @brief Advance the list's objects when their update conditions hold. */
    virtual void update();

    u8 unk8c[4];
};

class FieldSceneResourceRequest;

/** Field resource loader that restores retained requests. */
class FieldContextResourceLoader : public FieldHeapSceneResourceLoader
{
public:
    /** @brief Clear the retained resource selection and reset the loader. */
    inline FieldContextResourceLoader();

    /** @brief Notify the context callback and finish the loader requests. */
    void finish_requests();

    virtual ~FieldContextResourceLoader();

    /**
     * @brief Advance retained resource reads and handle cancellation or field-state changes.
     * @param cancel_request One requests cancellation; zero advances loading.
     */
    virtual void update_requests(s32 cancel_request);

    /**
     * @brief Release request buffers and delay the next read when cleanup found a buffer.
     * @return One if a buffer was present before cleanup, two if a buffer remains pending, otherwise zero.
     */
    virtual s32 poll_request_release();

    /** @brief Consume completion and advance past requests already marked available. */
    virtual void advance_requests();

    /**
     * @brief Reset request slots, counts, and auxiliary-file settings.
     * Existing buffer addresses are cleared without freeing their storage.
     */
    virtual void reset_requests();

    /**
     * @brief Queue the base file (when it holds more than one sector), map file and optional auxiliary file requests for
     *        a field resource.
     * @param resource_index Field resource index.
     * @param policy 0 loads the auxiliary file when it differs from the current field's, 1 always, 2 never.
     */
    void queue_field_requests(s32 resource_index, u8 policy);

    /**
     * @brief Append a file-backed resource request when a slot remains.
     * @param file_key File key used to look up the resource size.
     * @param kind Resource kind stored in the request.
     * @return Appended request, or null when the request array is full.
     */
    FieldSceneResourceRequest* field_append_file_request(s32 file_key, s32 kind);

    /**
     * @brief Append an already loaded resource when a request slot remains.
     * @param buffer_address Address of the existing resource buffer.
     * @param kind Resource kind stored in the request.
     * @param release_buffer Low bit selects whether to free the buffer when releasing the request.
     */
    void field_append_loaded_resource(u32 buffer_address, u8 kind, u32 release_buffer);

    u8 unk34[4];
    void* preload_area;
    s32 start_delay;
    u32 load_options;
    u8 auxiliary_policy;
    u8 load_auxiliary : 1;
    u8 unk45_1_7 : 7;
    u8 unk46[2];
    s32 resource_index;
};

#endif
