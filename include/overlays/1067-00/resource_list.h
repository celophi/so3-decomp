#ifndef SO3_OVERLAYS_1067_00_RESOURCE_LIST_H
#define SO3_OVERLAYS_1067_00_RESOURCE_LIST_H

#include "types.h"

/** Link of a listed object, as the archive list walks it. */
typedef struct FieldResourceListNode
{
    u8 unk00[8];
    struct FieldResourceListNode* next;
} FieldResourceListNode;

/** Partial view of FieldArchiveList through which its listed archive loaders are found, counted and released. */
typedef struct FieldArchiveListView
{
    /**
     * @brief Decrement counters for matching resource entries that pass their flag checks.
     * @param character_key Low-halfword key of 'CHAR' and 'ATRC' resources.
     * @param animation_key Low-halfword key of 'ANIM' resources.
     */
    void decrement_counters(s32 character_key, u32 animation_key);

    /**
     * @brief Increment counters for matching resource entries that pass their flag checks.
     * @param character_key Low-halfword key of 'CHAR' and 'ATRC' resources.
     * @param animation_key Low-halfword key of 'ANIM' resources.
     */
    void increment_counters(s32 character_key, s32 animation_key);

    /**
     * @brief Release the selected character and animation resources.
     * @param character_key Key of character resources to process.
     * @param animation_key Key of animation resources to process.
     */
    void release_character_resources(s32 character_key, u32 animation_key);

    /**
     * @brief Destroy every listed object whose key matches.
     * @param key Key of the objects to destroy.
     */
    void destroy_matching(s32 key);

    /**
     * @brief Find the size selected by a resource entry's flag.
     * @param kind Resource kind to match.
     * @param key Resource key to match.
     * @return The selected size, or zero when no matching entry exists.
     */
    u32 find_entry_size(u32 kind, u32 key);

    /**
     * @brief Find the data of a resource entry, decoding a packed CTRA entry into a new buffer.
     * @param kind Resource kind to match.
     * @param key Resource key to match.
     * @param result Byte receiving 1 when the data was decoded into a new buffer and 0 otherwise, or null.
     * @return The entry's data, the new buffer, or null when no matching entry exists or decoding fails.
     */
    void* find_entry_data(u32 kind, u32 key, s8* result);

    /**
     * @brief Destroy the listed objects, keeping the persistent ones when asked to.
     * @param keep_flagged Nonzero keeps the blocks of a scene's first archive.
     */
    void destroy_listed(s32 keep_flagged);

    u8 unk00[0x14];
    FieldResourceListNode sentinel;
} FieldArchiveListView;

/** Partial view of a listed FieldArchiveLoader. */
typedef struct FieldResourceListEntry
{
    FieldResourceListNode link;
    u8 unk0c[8];
    u32 allocation;
    u32 buffer;
    u32 kind;
    u32 resource_key;
    u8 stream[0x1C];
    s32 ref_count;
    u8 unk44[5];
    u8 persistent : 1;
    u8 started : 1;
    u8 ready : 1;
    u8 decoded : 1;
    u8 unk49_4_7 : 4;
} FieldResourceListEntry;

#endif
