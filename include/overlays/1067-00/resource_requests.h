#ifndef SO3_OVERLAYS_1067_00_RESOURCE_REQUESTS_H
#define SO3_OVERLAYS_1067_00_RESOURCE_REQUESTS_H

#include "types.h"
#include "overlays/1067-00/menu_controller.h"

#ifdef __cplusplus
class FieldBufferSlots;
class FieldKeyedResourceLoader;
class FieldResourceRequestHandler;
#else
typedef struct FieldBufferSlots FieldBufferSlots;
typedef struct FieldKeyedResourceLoader FieldKeyedResourceLoader;
typedef struct FieldResourceRequestHandler FieldResourceRequestHandler;
#endif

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

#ifdef __cplusplus
extern "C" {

/**
 * @brief Allocate a 128-byte-aligned buffer, retrying after other loaders release storage.
 * @param loader Loader whose owner pointer identifies its context list.
 * @param size Requested size in bytes.
 * @param mode Nonzero for the Lib allocator, zero for the resident allocator.
 * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
 */
void* field_allocate_request_buffer(FieldListObject* loader, u32 size, s32 mode);

/**
 * @brief Cancel listed kind-eight loaders, initialize the request, and append its new loader.
 * @param handler Request handler receiving completion.
 * @param file_key File key to request.
 * @param mode One decodes into the shared buffer first; other values retain the completed loader.
 * @return Created loader, or null when allocation fails.
 */
FieldKeyedResourceLoader* field_start_keyed_resource_request(FieldResourceRequestHandler* handler, s32 file_key, u8 mode);

/**
 * @brief Store the file key and mode for the request that follows direct-buffer decoding.
 * @param handler Request handler retaining the next request.
 * @param file_key Next file key; zero leaves no request queued.
 * @param mode Mode passed to the next keyed request.
 */
void field_set_next_resource_request(FieldResourceRequestHandler* handler, u32 file_key, u8 mode);

}
#endif

#ifdef __cplusplus
/** Resource loader with 28-byte request slots and a secondary completion interface at offset 0x18. */
class FieldResourceLoader : public FieldResourceLoadTask, public FieldClass1DD400
{
public:
    /**
     * @brief Initialize the record state, allocation flags, and request span.
     */
    FieldResourceLoader()
    {
        unk2c = 0x80;
        request_capacity = 0;
        request_priority = 0x34BC0;
        requests = 0;
        callback_ready = 0;
        unk30_0 = 0;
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
    virtual void func_001DDB30(void* arg);

    FieldResourceRequest* requests;
    FieldClass1DD400* completion_callback;
    s32 request_capacity;
    s32 request_priority;
    u8 unk2c;
    u8 request_count;
    u8 current_request;
    u8 unk2f;
    u8 unk30_0 : 1;
    u8 callback_ready : 1;
    u8 unk30_2_7 : 6;
    u8 unk31[3];
};

/** Loader created and reused by file key; its separate request array reserves 50 slots. */
class FieldKeyedResourceLoader : public FieldResourceLoader
{
public:
    /**
     * @brief Reserve 50 request slots and prepare the initial file request.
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
    virtual void func_001DD7B0();

    /**
     * @brief Flush the cache once for this loader.
     * @param arg Unused secondary-interface argument.
     */
    virtual void func_001DDB30(void* arg);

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
class FieldResourceRequestHandler : public FieldListObject, public FieldClass1DD400
{
public:
    /**
     * @brief Decode and attach the resource group selected for this loader.
     * @param loader Completed record loader.
     * @return Resource loading result.
     */
    s32 func_001E1830(FieldResourceLoader* loader);

    /**
     * @brief Attach additional resources from a completed record loader.
     * @param loader Completed record loader.
     * @return Resource attachment result.
     */
    s32 func_001E3580(FieldResourceLoader* loader);

    /**
     * @brief Attach resource buffers from a completed record loader.
     * @param loader Completed record loader.
     * @return Resource attachment result.
     */
    s32 func_001E2E40(FieldResourceLoader* loader);

    /**
     * @brief Fill the aligned resource slots from a completed record loader.
     * @param loader Completed record loader.
     * @return Resource loading result.
     */
    s32 func_001E39A0(FieldResourceLoader* loader);

    /**
     * @brief Attach decoded resources from a completed loader to the buffer slots.
     * @param loader Completed record loader.
     * @return Attachment result.
     */
    s32 func_001E4220(FieldResourceLoader* loader);

    /**
     * @brief Decode the completed request, notify its receiver, and release the temporary buffer and loader.
     */
    void deliver_completed_request();

    /**
     * @brief Decode the completed request and attach its resource groups.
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
    virtual void func_001DD7B0();

    /**
     * @brief Reuse a matching keyed loader or create and append one when needed.
     */
    virtual void update();

    /**
     * @brief Decode into the shared buffer or retain the loader for later resource processing.
     * @param arg Completed resource loader.
     */
    virtual void func_001DDB30(void* arg);

    s32 file_key;
    u8 unk1c;
    u8 request_mode;
    u8 unk1e;
    u8 notification_pending;
    u8 unk20;
    u8 unk21[3];
    u32 unk24;
    u8 unk28;
    u8 unk29[3];
    FieldClass153E30* receiver;
    u32 next_file_key;
    u8 next_request_mode;
    u8 unk35[3];
    u32 unk38;
    FieldResourceLoader* completed_loader;
    u32 unk40;
    u8* owned_buffers[10];
    u32 unk6c[10];
    FieldBufferSlots* buffer_slots;
    FieldKeyedResourceLoader* request_loader;
    FieldKeyedResourceLoader* unk9c;
};
#endif

#endif
