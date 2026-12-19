#ifndef SO3_OVERLAYS_1067_00_CHARACTER_RESOURCES_H
#define SO3_OVERLAYS_1067_00_CHARACTER_RESOURCES_H

#include "types.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/field_list.h"
#include "overlays/1067-00/resource_list.h"
#include "overlays/1067-00/script_field_commands.h"

class FieldRangeLoader;
class FieldLoaderManager;
struct FieldLateNodes;
class FieldSceneResourceRequest;

/** Resource sizes, base file key, auxiliary file offset and file ranges for a field selection. */
typedef struct FieldResourceDescriptor
{
    u32 byte_count;
    u32 first_map_cell;
    u32 map_cell_count;
    s16 file_key;
    s16 first_range;
    s8 map_variant;
    u8 auxiliary_file_offset;
    u8 range_count;
    s8 map_area;
} FieldResourceDescriptor;

/**
 * @brief Point a loader at one file range of the current field's resource file, with a fresh request record.
 * @param loader Loader to set up.
 * @param key Range index within the field's ranges, also kept as the loader's key; an index past them leaves the
 *        loader without a range.
 * @return Always 1.
 */
s32 point_loader_at_file(FieldRangeLoader* loader, s32 key);

/**
 * @brief Ask the loader with a key to remove itself.
 * @param manager The field's loader manager.
 * @param key Loader key.
 * @param unused Unused.
 */
void remove_loader_by_key(void* manager, u32 key, u32 unused);

/**
 * @brief Report the request state of the loader with a key.
 * @param manager The field's loader manager.
 * @param key Loader key.
 * @param unused Unused.
 * @return The loader's request state, or 0xFE when no loader has the key.
 */
u8 loader_state_for_key(void* manager, u32 key, u32 unused);

extern FieldResourceDescriptor g_field_resources[];

/**
 * @brief Compute a scaled value from the resident word, with a minimum of 0x400.
 * @param object Holder of the field context; unused.
 * @return Scaled value, or 0x400 when the calculation is smaller.
 */
s32 stream_decode_budget(const ResidentContextRef* object);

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

/**
 * 0x94-byte list of the field's loaders that are still reading; it notifies its callback once every loader has
 * finished.
 */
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
        finished_callback = 0;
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
    FieldRangeLoader* find_loader(u32 key);

    /**
     * @brief Release the requests of every loader in the manager's list.
     */
    void release_all_requests();

    /**
     * @brief Release every loader's requests and move the loaders to the field's loader list.
     */
    void retire_loaders();

    u8 unk8c[4];
    FieldCallback* finished_callback;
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

/** Loader of one keyed file range of the field's resource file (see point_loader_at_file). */
class FieldRangeLoader : public FieldHeapSceneResourceLoader
{
public:
    /** @brief Initialize the scene-resource loader. */
    FieldRangeLoader();

    /** @brief Release the scene-resource loader. */
    virtual ~FieldRangeLoader();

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
    s32 key;
    void* range;
};

/**
 * @brief Find the loader registered for a key.
 * @param key Loader key.
 * @return The loader, or null when none has the key.
 */
inline FieldRangeLoader* FieldLoaderManager::find_loader(u32 key)
{
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&sentinel);

    for (;;)
    {
        node = node->next;

        if (reinterpret_cast<FieldListLinks*>(&sentinel) == node)
        {
            break;
        }

        if (key == static_cast<FieldRangeLoader*>(node)->key)
        {
            return static_cast<FieldRangeLoader*>(node);
        }
    }

    return 0;
}

/**
 * 0x64-byte script loader that reads a bundle and adds a 'CHAR' block loader for each of its blocks, stream-decoding
 * the ones not flagged for a copy.
 */
class FieldScriptResourceLoader : public FieldRangeLoader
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

    u8* decode_buffer;
    s32 block_index;
    ResidentDecodeStream decode_stream;
};

/**
 * Loader the script's create_scene_loader command makes: it reads a bundle and adds a 'CHAR' block loader for a copy
 * of its first block. Vtable D_1521C0 in main data.
 */
class FieldSingleBlockLoader : public FieldRangeLoader
{
public:
    /** @brief Initialize the loader. */
    FieldSingleBlockLoader()
    {
        load_kind = 3;
    }

    virtual ~FieldSingleBlockLoader();

    /**
     * @brief Advance the loader or handle a cancellation request.
     * @param cancel_request One requests cancellation; zero advances loading.
     */
    virtual void update_requests(s32 cancel_request);
};

#endif
