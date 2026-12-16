#ifndef SO3_OVERLAYS_1067_00_CONTEXT_RESOURCE_LOADER_H
#define SO3_OVERLAYS_1067_00_CONTEXT_RESOURCE_LOADER_H

#include "types.h"
#include "overlays/1067-00/character_resources.h"

#ifdef __cplusplus
class FieldClass154CC0;
class FieldContextResourceLoader;
#else
typedef struct FieldClass154CC0 FieldClass154CC0;
typedef struct FieldContextResourceLoader FieldContextResourceLoader;
#endif

#ifdef __cplusplus
extern "C" {
    /**
     * @brief Append a file-backed resource request when a slot remains.
     * @param loader Resource loader.
     * @param file_key File key used to look up the resource size.
     * @param kind Resource kind stored in the request.
     * @return Appended request, or null when the request array is full.
     */
    FieldSceneResourceRequest* field_append_file_request(FieldContextResourceLoader* loader, s32 file_key, s32 kind);

    /**
     * @brief Select the retained resource and auxiliary-file policy for a loader.
     * @param loader Resource loader.
     * @param resource_index Resource index stored in the loader.
     * @param policy Auxiliary-file policy stored in the loader.
     */
    void func_00271C60(FieldContextResourceLoader* loader, s32 resource_index, u8 policy);

    s32 func_002D4B30(s32 resource_index, s32 flag);

}

#endif

extern "C" void func_002721B0(void* object);
#ifdef __cplusplus
/** 0x20-byte Field controller base with native table 0x1553B0. */
class FieldClass1553B0 : public FieldListObject
{
public:
    /** @brief Initialize the controller state. */
    FieldClass1553B0()
    {
        unk1C_0 = 0;
        unk18 = 0;
    }

    virtual ~FieldClass1553B0()
    {
    }

    /** @brief Detach the controller and queue it for release. */
    virtual void func_001DD7B0();

    /** @brief Default reset handler. */
    virtual void func_00272220();

    /** @brief Clear the controller's state bit. */
    virtual void func_00272290();

    /** @brief Default handler that performs no work. */
    virtual void func_00272130();

    /** @brief Default handler that performs no work. */
    virtual void func_002721A0();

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

/** 0x90-byte field list with its secondary list base at offset 0x14. */
class FieldClass154CC0 : public FieldListObject, public FieldClass1502A0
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

    FieldClass154CC0()
    {
    }

    virtual ~FieldClass154CC0();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach this node and queue it for release. */
    virtual void func_001DD7B0();

    /** @brief Advance the list's objects when their update conditions hold. */
    virtual void update();

    u8 unk8c[4];
};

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

    u8 unk34[4];
    void* unk38;
    s32 start_delay;
    u32 unk40;
    u8 auxiliary_policy;
    u8 load_auxiliary : 1;
    u8 unk45_1_7 : 7;
    u8 unk46[2];
    s32 resource_index;
};
#endif

#endif
