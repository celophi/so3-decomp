#ifndef SO3_OVERLAYS_1067_00_CHARACTER_RESOURCES_H
#define SO3_OVERLAYS_1067_00_CHARACTER_RESOURCES_H

#include "types.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/field_list.h"
#include "overlays/1067-00/resource_list.h"
#include "overlays/1067-00/script_field_commands.h"

class FieldClass152270;
class FieldLoaderManager;
struct FieldLateNodes;
class FieldSceneResourceRequest;

/** Resource sizes, base file key, auxiliary file offset and file ranges for a field selection. */
typedef struct FieldResourceDescriptor
{
    u32 byte_count;
    u32 unk04;
    u32 unk08;
    s16 file_key;
    s16 first_range;
    s8 unk10;
    u8 auxiliary_file_offset;
    u8 range_count;
    s8 unk13;
} FieldResourceDescriptor;

/**
 * @brief Point a scene-resource loader at one file range of the current field's resource.
 * @param loader Loader to set up.
 * @param key Range index, also kept as the loader's key.
 * @return Always 1.
 */
s32 point_loader_at_file(FieldClass152270* loader, s32 key);

/**
 * @brief Find a node by key and invoke its release handler.
 * @param manager Node-list manager.
 * @param key Key to search.
 * @param unused Unused third argument.
 */
void release_node_by_key(void* manager, u32 key, u32 unused);

/**
 * @brief Report the state byte of the callback registered for a key.
 * @param manager Callback manager.
 * @param key Callback key.
 * @param unused Unused.
 * @return The callback's state byte at offset 0x15, or 0xFE when no callback has the key.
 */
u8 callback_state_for_key(void* manager, u32 key, u32 unused);

extern FieldResourceDescriptor D_303CB0[];

/**
 * @brief Compute a scaled value from the resident word, with a minimum of 0x400.
 * @param object Holder of the field context; unused.
 * @return Scaled value, or 0x400 when the calculation is smaller.
 */
s32 func_002910D0(const ResidentContextRef* object);

struct FieldLateNodePrefix
{
    u8 unk00[0x18];
};

struct FieldLateNode20 : FieldLateNodePrefix
{
    virtual void unk00();

    virtual void unk04();

    virtual void unk08();

    u8 unk1C[4];
};

struct FieldLateNodes
{
    /**
     * @brief Release resources in every allocated request slot.
     */
    void func_00292B60();

    /**
     * @brief Release resources in every allocated request slot.
     */
    void field_release_scene_resource_requests();

    /**
     * @brief Release resources in every allocated request slot.
     */
    void func_0025ED00();

    /**
     * @brief Release resources in every allocated request slot.
     */
    void func_0025F170();

    u8 unk00[0x1C];
    FieldLateNode20* nodes;
    u8 unk20[4];
    s32 count;
};

/** 0x94-byte field list with its secondary list base at offset 0x14. */
class FieldLoaderManager : public FieldListObject, public FieldUpdateList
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

    /** @brief Initialize the inherited node and list. */
    FieldLoaderManager()
    {
        unk90 = 0;
    }

    virtual ~FieldLoaderManager();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach this node and queue it for release. */
    virtual void release();

    /** @brief Update the loaders, then run and drop the completion callback once every loader has finished. */
    virtual void update();

    /**
     * @brief Find the loader registered for a key.
     * @param key Loader key.
     * @return The loader, or null when none has the key.
     */
    FieldClass152270* find_loader(u32 key);

    /**
     * @brief Release the requests of every loader in the manager's list.
     */
    void release_all_requests();

    /**
     * @brief Release every loader's requests and move the loaders to the field's loader list.
     */
    void retire_loaders();

    u8 unk8c[4];
    FieldCallback* unk90;
};

/** Scene-loader record whose native array stride is 32 bytes. */
class FieldSceneResourceRequest : public FieldResourceRequest
{
public:
    FieldSceneResourceRequest();

    /**
     * @brief Initialize a scene-resource request's record state.
     * @return The request.
     */
    FieldSceneResourceRequest* init_record();

    u8 unk1c[4];
};

/** Resource loader whose 0x3C word is initialized by its native constructor. */
class FieldClass152270 : public FieldHeapSceneResourceLoader
{
public:
    /** @brief Initialize the scene-resource loader. */
    FieldClass152270();

    /** @brief Release the scene-resource loader. */
    virtual ~FieldClass152270();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /**
     * @brief Allocate the scene-resource buffer or advance an existing read.
     * @param cancel_request Nonzero prevents a new read and is forwarded for an active read.
     */
    virtual void update_requests(s32 cancel_request);

    /** @brief Submit the scene-resource request. */
    virtual void start_current_read();

    /** @brief Advance the scene-resource request. */
    virtual void advance_requests();

    /** @brief Release the counted records and their scene-resource registration. */
    virtual void release_requests();

    u8 unk34[4];
    s32 unk38;
    void* unk3c;
};

/**
 * @brief Find the loader registered for a key.
 * @param key Loader key.
 * @return The loader, or null when none has the key.
 */
inline FieldClass152270* FieldLoaderManager::find_loader(u32 key)
{
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel);

    for (;;)
    {
        node = node->next;

        if (reinterpret_cast<FieldListLinks*>(&sentinel) == node)
        {
            break;
        }

        if (key == static_cast<FieldClass152270*>(node)->unk38)
        {
            return static_cast<FieldClass152270*>(node);
        }
    }

    return 0;
}

/** 0x64-byte loader created by the script command at 0x1F2B00. */
class FieldScriptResourceLoader : public FieldClass152270
{
public:
    /** @brief Initialize the byte-buffer loader. */
    FieldScriptResourceLoader()
    {
        load_kind = 0;
    }

    virtual ~FieldScriptResourceLoader();

    /**
     * @brief Advance resource-block decoding or handle a cancellation request.
     * @param cancel_request One requests cancellation; zero advances loading.
     */
    virtual void update_requests(s32 cancel_request);

    /**
     * @brief Add a 'CHAR' block loader for the loader's current bundle block to the field's resource list.
     * @param data Block data: the part buffer when streamed, else the finished allocation.
     * @param streamed Nonzero marks the block as a stream to decode.
     */
    void add_char_block_loader(void* data, s32 streamed);

    u8* unk40;
    s32 unk44;
    ResidentDecodeStream unk48;
};

/** Scene-resource loader with vtable D_1521C0 in main data. */
class FieldClass1521C0 : public FieldClass152270
{
public:
    /** @brief Initialize the loader. */
    FieldClass1521C0()
    {
        load_kind = 3;
    }

    virtual ~FieldClass1521C0();

    /**
     * @brief Advance the loader or handle a cancellation request.
     * @param cancel_request One requests cancellation; zero advances loading.
     */
    virtual void update_requests(s32 cancel_request);
};

#endif
