#ifndef SO3_OVERLAYS_1067_00_RESOURCE_REQUESTS_H
#define SO3_OVERLAYS_1067_00_RESOURCE_REQUESTS_H

#include "types.h"
#include "overlays/1067-00/menu_controller.h"

class FieldBufferSlots;
class FieldKeyedResourceLoader;
class FieldResourceRequestHandler;

/** Partial 28-byte record reset by func_001E5690 and reset_requests. */
typedef struct FieldSlotRecord1C
{
    u8 unk00[4];
    u32 unk04;
    u8 unk08_0 : 1;
    u8 unk08_1_7 : 7;
    u8 unk09[3];
    s32 unk0c;
    u32 unk10;
    u8 unk14;
    u8 unk15;
    u8 unk16_0 : 1;
    u8 unk16_1 : 1;
    u8 unk16_2 : 1;
    u8 unk16_3_7 : 5;
    u8 unk17[5];
} FieldSlotRecord1C;

/** Partial receiver owning a counted array of 28-byte records at offset 0x1C. */
typedef struct FieldSlotRecordOwner1C
{
    u8 unk00[0x14];
    u8 unk14;
    u8 unk15[7];
    FieldSlotRecord1C* unk1c;
    u32 unk20;
    s32 unk24;
    u8 unk28[5];
    u8 unk2d;
    u8 unk2e;
    u8 unk2f;
    u8 unk30[8];
    s32 unk38;
    s32 unk3c;
} FieldSlotRecordOwner1C;

enum
{
    FIELD_REQUEST_MODE_OVERLAY = 1,
    FIELD_KEYED_REQUEST_CAPACITY = 50,
    FIELD_OWNED_BUFFER_COUNT = 10
};

class FieldResourceRequest;

/** Resource loader with 28-byte request slots and a secondary completion interface at offset 0x18. */
class FieldResourceLoader : public FieldResourceLoadTask, public FieldCallback
{
public:
    /**
     * @brief Initialize the record state, allocation flags, and request span.
     */
    FieldResourceLoader()
    {
        unk2c = 0x80;
        request_capacity = 0;
        request_priority = FIELD_RESOURCE_PRIORITY;
        requests = 0;
        callback_ready = 0;
        uses_current_heap = 0;
        reset_requests();
    }

    /**
     * @brief Destroy the record loader.
     */
    virtual ~FieldResourceLoader();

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

    /**
     * @brief Start the request for the current record when its buffer address is nonzero.
     */
    virtual void start_current_read();

    /**
     * @brief Consume completion, skip available requests, and select the next request.
     */
    virtual void advance_requests();

    /**
     * @brief Reset request slots, counts, and the completion callback.
     * Existing buffer addresses are cleared without freeing their storage.
     */
    virtual void reset_requests();

    /**
     * @brief Release resources in every allocated request slot.
     */
    virtual void release_requests();

    /**
     * @brief Flush the cache once and mark the current request ready to advance.
     * @param arg Unused callback argument.
     */
    virtual void on_notify(void* arg);

    /**
     * @brief Append a file-backed resource request when a slot remains.
     * @param file_key File key used to look up the resource size.
     * @param kind Resource kind stored in the request.
     * @return Appended request, or null when the array is full.
     */
    FieldResourceRequest* field_append_resource_request(s32 file_key, u8 kind);

    FieldResourceRequest* requests;
    FieldCallback* completion_callback;
    s32 request_capacity;
    s32 request_priority;
    u8 unk2c;
    u8 request_count;
    u8 current_request;
    u8 unk2f;
    u8 uses_current_heap : 1;
    u8 callback_ready : 1;
    u8 unk30_2_7 : 6;
    u8 unk31[3];
};

/** Loader created and reused by file key; its separate request array reserves FIELD_KEYED_REQUEST_CAPACITY slots. */
class FieldKeyedResourceLoader : public FieldResourceLoader
{
public:
    /**
     * @brief Reserve the request slots and prepare the initial file request.
     * @param key File key retained for lookup and the initial request.
     */
    FieldKeyedResourceLoader(s32 key);

    /**
     * @brief Destroy the keyed loader.
     */
    virtual ~FieldKeyedResourceLoader();

    /**
     * @brief Queue the loader on the resident object queue without detaching it.
     */
    virtual void release();

    /**
     * @brief Flush the cache once for this loader.
     * @param arg Unused secondary-interface argument.
     */
    virtual void on_notify(void* arg);

    /**
     * @brief Advance the keyed loader's record requests.
     * @param cancel_request One requests cancellation; zero advances reads.
     */
    virtual void update_requests(s32 cancel_request);

    /**
     * @brief Advance the keyed loader's current request.
     */
    virtual void advance_requests();

    /**
     * @brief Reset request slots, restore the start delay, and clear the initial slot index.
     * Existing buffer addresses are cleared without freeing their storage.
     */
    virtual void reset_requests();

    s32 file_key;
    s32 start_delay;
    s32 initial_request_slot;
    void* buffer_allocation;
    u8 completion_ready;
    u8 unk45[3];
};

/** Handler for keyed resource requests, decoded buffer delivery, and attachment slots. */
class FieldResourceRequestHandler : public FieldListObject, public FieldCallback
{
public:
    /**
     * @brief Decode and attach the main and shop menus' resource group.
     * @param loader Completed record loader.
     * @return Resource loading result.
     */
    s32 attach_resource_group(FieldResourceLoader* loader);

    /**
     * @brief Attach the status menu's additional resources from a completed record loader.
     * @param loader Completed record loader.
     * @return Resource attachment result.
     */
    s32 attach_additional_resources(FieldResourceLoader* loader);

    /**
     * @brief Attach the item creation menu's resource buffers from a completed record loader.
     * @param loader Completed record loader.
     * @return Resource attachment result.
     */
    s32 attach_resource_buffers(FieldResourceLoader* loader);

    /**
     * @brief Fill the card menu's aligned resource slots from a completed record loader.
     * @param loader Completed record loader.
     * @return Resource loading result.
     */
    s32 fill_aligned_slots(FieldResourceLoader* loader);

    /**
     * @brief Attach the tactics menu's decoded resources from a completed loader to the buffer slots.
     * @param loader Completed record loader.
     * @return Attachment result.
     */
    s32 attach_decoded_resources(FieldResourceLoader* loader);

    /**
     * @brief Decode the completed request, notify its receiver, and release the temporary buffer and loader.
     */
    void deliver_completed_request();

    /**
     * @brief Decode the completed request for the menu being launched and attach the menu's resources.
     * @param loader Completed record loader.
     * @return Temporary byte buffer, or null when unavailable.
     */
    u8* decode_request_resources(FieldResourceLoader* loader);

    /**
     * @brief Clear the request state, parallel arrays, and loader pointers.
     */
    FieldResourceRequestHandler();

    /**
     * @brief Release the owned buffers and destroy the request handler.
     */
    virtual ~FieldResourceRequestHandler();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /**
     * @brief Queue the object on the resident object queue without detaching it.
     */
    virtual void release();

    /**
     * @brief Reuse a matching keyed loader or create and append one when needed.
     */
    virtual void update();

    /**
     * @brief Decode an overlay request into the overlay area and start it, or retain the loader for the menu.
     * @param arg Completed resource loader.
     */
    virtual void on_notify(void* arg);

    /**
     * @brief Cancel the listed keyed loaders, initialize the request, and append its new loader.
     * @param file_key File key to request.
     * @param mode FIELD_REQUEST_MODE_OVERLAY decodes the file into the overlay area and starts it; other values
     *        retain the completed loader for the menu.
     * @return Created loader, or null when allocation fails.
     */
    FieldKeyedResourceLoader* field_start_keyed_resource_request(s32 file_key, u8 mode);

    /**
     * @brief Store the file key and mode for the request that follows the overlay request.
     * @param file_key Next file key; zero leaves no request queued.
     * @param mode Mode passed to the next keyed request.
     */
    void field_set_next_resource_request(u32 file_key, u8 mode);

    s32 file_key;
    u8 request_completed;
    u8 request_mode;
    u8 overlay_ready;
    u8 notification_pending;
    u8 overlay_was_ready;
    u8 unk21[3];
    u32 unk24;
    u8 menu;
    u8 unk29[3];
    FieldMenuController* receiver;
    u32 next_file_key;
    u8 next_request_mode;
    u8 unk35[3];
    u32 unk38;
    FieldResourceLoader* completed_loader;
    u32 unk40;
    u8* owned_buffers[FIELD_OWNED_BUFFER_COUNT];
    u32 unk6c[FIELD_OWNED_BUFFER_COUNT];
    FieldBufferSlots* buffer_slots;
    FieldKeyedResourceLoader* request_loader;
    FieldKeyedResourceLoader* prefetch_loader;
};

#endif
