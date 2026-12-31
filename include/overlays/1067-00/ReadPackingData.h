#ifndef SO3_OVERLAYS_1067_00_READ_PACKING_DATA_H
#define SO3_OVERLAYS_1067_00_READ_PACKING_DATA_H

#include "types.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/field_list.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/1067-00/script_field_commands.h"

class FieldRangeLoader;
class FieldLoaderManager;
class FieldSceneResourceRequest;

/** A map's file, map screen cells, player file and extra file ranges. */
struct FieldResourceDescriptor
{
    u32 byte_count;
    u32 first_map_cell;
    u32 map_cell_count;
    s16 file_key;
    s16 first_range;
    s8 map_object_index;
    u8 player_file_offset;
    u8 range_count;
    s8 map_area;
};

/** File offset and size of one range in a field resource file. */
struct FieldResourceRange
{
    u32 offset;
    u32 byte_count;
};

extern FieldResourceRange g_field_resource_ranges[];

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
 * @param load_kind Unused.
 */
void remove_loader_by_key(FieldLoaderManager* manager, u32 key, u32 load_kind);

#define FIELD_LOADER_NOT_FOUND 0xFE

/**
 * @brief Report the request state of the loader with a key.
 * @param manager The field's loader manager.
 * @param key Loader key.
 * @param load_kind Unused.
 * @return The loader's request state, or FIELD_LOADER_NOT_FOUND when no loader has the key.
 */
u8 loader_state_for_key(FieldLoaderManager* manager, u32 key, u32 load_kind);

#ifdef SO3_FIELD_1070
/**
 * @brief Find the loader with a key.
 * @param manager The field's loader manager.
 * @param key Loader key.
 * @param load_kind Unused.
 * @return The loader, or null.
 */
FieldRangeLoader* find_loader_by_key(FieldLoaderManager* manager, u32 key, u32 load_kind);
#endif

extern FieldResourceDescriptor g_field_resources[];

/**
 * @brief Return how many bytes a resource stream may decode this frame.
 * @param object Unused.
 * @return 1 KiB for each of the 242 visible lines the frame drawer has not reached yet, at least 1 KiB.
 */
s32 stream_decode_budget(const ResidentContextRef* object);

/**
 * List of the field's loaders that have finished reading. It notifies its callback once every loader in it is complete.
 */
class FieldLoaderManager : public FieldListObject, public FieldUpdateList
{
public:
    static void* operator new(u32 size);

    static void operator delete(void* object)
    {
        lib_free(object);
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
     * @brief Send every loader back to the field's loader list, to read its file again.
     */
    void reload_all_requests();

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
     * @param must_wait One while another loader goes first, which drops a running read; zero to go on.
     */
    virtual void update_requests(s32 must_wait);

    /** @brief Submit the scene-resource request. */
    virtual void start_current_read();

    /** @brief Advance the scene-resource request. */
    virtual void advance_requests();

    /** @brief Release the counted records and their scene-resource registration. */
    virtual void release_requests();

    u8 unk34[4];
    s32 key;
    FieldResourceRange* range;
};

/**
 * @brief Find the loader registered for a key.
 * @param key Loader key.
 * @return The loader, or null when none has the key.
 */
inline FieldRangeLoader* FieldLoaderManager::find_loader(u32 key)
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (list_head() == node)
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
 * Loader the script's create_resource_loader command makes. It reads a file of characters and animations and lists
 * each block for the field: some stay packed until a character needs them, the rest are decoded right away.
 */
class FieldScriptResourceLoader : public FieldRangeLoader
{
public:
    /** @brief Start as a script loader. */
    FieldScriptResourceLoader()
    {
        load_kind = FIELD_LOAD_KIND_SCRIPT;
    }

    virtual ~FieldScriptResourceLoader();

    /**
     * @brief Move the read and the decoding on; while another loader goes first, no decoding starts.
     * @param must_wait One while another loader goes first, which drops a running read; zero to go on.
     */
    virtual void update_requests(s32 must_wait);

    /**
     * @brief List the current block with the field's resources.
     * @param data The block's data.
     * @param packed One when the data is still packed, zero when it is decoded.
     */
    void add_block_loader(void* data, s32 packed);

    u8* decode_buffer;
    s32 block_index;
    ResidentDecodeStream decode_stream;
};

/**
 * Loader the script's load_sound_bank command makes: it reads a file holding one sound bank and lists the bank for the
 * field. Vtable D_1521C0 in main data.
 */
class FieldSoundBankLoader : public FieldRangeLoader
{
public:
    /** @brief Start as a sound bank loader. */
    FieldSoundBankLoader()
    {
        load_kind = FIELD_LOAD_KIND_SOUND_BANK;
    }

    virtual ~FieldSoundBankLoader();

    /**
     * @brief Move the loader on, or drop its read while another loader goes first.
     * @param must_wait One while another loader goes first, which drops a running read; zero to go on.
     */
    virtual void update_requests(s32 must_wait);
};

#endif
