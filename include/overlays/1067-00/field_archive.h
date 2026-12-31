#ifndef SO3_OVERLAYS_1067_00_FIELD_ARCHIVE_H
#define SO3_OVERLAYS_1067_00_FIELD_ARCHIVE_H

#include "types.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/CharacterManager.h"

/** One 16-byte block record in a loaded resource archive. */
struct FieldArchiveEntry
{
    u32 kind;
    u32 key;
    u32 size;
    u32 offset;
};

/** Parts of an archive block's key. */
enum
{
    FIELD_ARCHIVE_KEY_ID = 0x0FFFFFFF,
    FIELD_ARCHIVE_KEY_STAY_PACKED = 0x80000000
};

/** Resource archive header; entry_count block records start at 0x10. */
struct FieldArchive
{
    u8 unk00[4];
    s32 entry_count;
    u8 unk08[8];
    FieldArchiveEntry entries[1];

    /**
     * @brief Find the data of a block.
     * @param index Block to find.
     * @return The packed block.
     */
    ResidentResourceHeader* block(s32 index)
    {
        return (ResidentResourceHeader*)((u8*)this + entries[index].offset);
    }
};

/**
 * Loader of one archive block, listed in FieldArchiveList, with vtable D_150DF0 in main data; a streamed block is
 * decoded a part per update.
 */
class FieldArchiveLoader : public FieldListObject
{
public:
    /** @brief Clear the buffers and flags and tag the loader as a 'CHAR' block. */
    FieldArchiveLoader()
    {
        allocation = 0;
        buffer = 0;
        kind = 'CHAR';
        persistent = false;
        started = false;
        ready = false;
        decoded = false;
        handed_over = false;
        ref_count = 0;
        key = -1;
        unk48 = 0;
    }

    /** @brief Release the loaded allocation unless it was handed over, and free the part buffer. */
    virtual ~FieldArchiveLoader();

    /** @brief Detach the loader and queue it for release. */
    virtual void release();

    /** @brief Decode the next part of the stream once it is started and ready, until it is decoded. */
    virtual void update();

    /**
     * @brief Find the loader's block data.
     * @return The part buffer when the block is streamed, otherwise the finished allocation.
     */
    void* data()
    {
        return started ? buffer : allocation;
    }

    void* allocation;
    void* buffer;
    u32 kind;
    u32 resource_key;
    ResidentDecodeStream stream;
    s32 ref_count;
    s32 key;
    u8 unk48;
    u8 persistent : 1;
    u8 started : 1;
    u8 ready : 1;
    u8 decoded : 1;
    u8 handed_over : 1;
    u8 unk49_5_7 : 3;
};

/** The field's list of archive loaders, through which their resources are found, counted and released. */
class FieldArchiveList : public FieldListObject, public LibUpdateList
{
public:
    FieldArchiveList()
    {
    }

    /**
     * @brief Get the list's sentinel as the links the listed objects chain from.
     * @return List head; iteration ends when it comes back to it.
     */
    FieldListLinks* list_head()
    {
        return reinterpret_cast<FieldListLinks*>(&sentinel);
    }

    virtual ~FieldArchiveList();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    virtual void release();

    /** @brief Update inherited nodes when the field context permits it. */
    virtual void update();

    /**
     * @brief Drop a reference from the decoded 'CHAR', 'ATRC' and 'ANIM' resources with matching keys.
     * @param character_key Low-halfword key of 'CHAR' and 'ATRC' resources.
     * @param animation_key Low-halfword key of 'ANIM' resources.
     */
    void decrement_counters(s32 character_key, u32 animation_key);

#ifdef SO3_FIELD_1070
    /**
     * @brief Count the started 'CHAR', 'ATRC' and 'ANIM' loaders with matching keys.
     * @param character_key Low-halfword key of 'CHAR' and 'ATRC' resources.
     * @param animation_key Low-halfword key of 'ANIM' resources.
     * @return Number of started loaders.
     */
    s32 count_started(s32 character_key, s32 animation_key);
#endif

    /**
     * @brief Add a reference to the decoded 'CHAR', 'ATRC' and 'ANIM' resources with matching keys.
     * @param character_key Low-halfword key of 'CHAR' and 'ATRC' resources.
     * @param animation_key Low-halfword key of 'ANIM' resources.
     */
    void increment_counters(s32 character_key, s32 animation_key);

    /**
     * @brief Drop a reference from a character's loaded resources and free those nobody uses any more.
     * @param character_key Key of its model resources.
     * @param animation_key Key of its animations.
     */
    void release_character_resources(s32 character_key, u32 animation_key);

    /**
     * @brief Load the selected character and animation resources.
     * @param character_key Key of its model resources.
     * @param animation_key Key of its animations.
     * @param mode Select synchronous loading when nonzero.
     * @return One when loading succeeds and the resident state permits it, otherwise zero.
     */
    u8 load_character_resources(s32 character_key, s32 animation_key, u8 mode);

    /**
     * @brief Destroy every listed loader whose key matches.
     * @param key Key of the loaders to destroy.
     */
    void destroy_matching(s32 key);

    /**
     * @brief Destroy every listed loader whose resource kind, resource key and key all match.
     * @param kind Resource kind to match.
     * @param resource_key Resource key to match.
     * @param key Key to match.
     */
    void destroy_matching_listed(u32 kind, u32 resource_key, u32 key);

    /**
     * @brief Find the size selected by a resource entry's flag.
     * @param kind Resource kind to match.
     * @param key Resource key to match.
     * @return The selected size, or zero when no matching entry exists.
     */
    u32 find_entry_size(u32 kind, u32 key);

    /**
     * @brief Find the data of a resource entry, decoding a packed ATRC entry into a new buffer.
     * @param kind Resource kind to match.
     * @param key Resource key to match.
     * @param result Byte receiving 1 when the data was decoded into a new buffer and 0 otherwise, or null.
     * @return The entry's data, the new buffer, or null when no matching entry exists or decoding fails.
     */
    void* find_entry_data(u32 kind, u32 key, s8* result);

    /**
     * @brief Destroy the listed loaders, keeping the persistent ones when asked to.
     * @param keep_flagged Nonzero keeps the blocks of a scene's first archive.
     */
    void destroy_listed(s32 keep_flagged);
};

#endif
