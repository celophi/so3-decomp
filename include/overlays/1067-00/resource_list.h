#ifndef SO3_OVERLAYS_1067_00_RESOURCE_LIST_H
#define SO3_OVERLAYS_1067_00_RESOURCE_LIST_H

#include "types.h"

/** Partial resource-list link; the complete node extent is unknown. */
typedef struct FieldResourceListNode
{
    u8 unk00[8];
    struct FieldResourceListNode* next;
} FieldResourceListNode;

/** Partial resource-list owner with an embedded sentinel. */
typedef struct FieldResourceList14
{
    /**
     * @brief Decrement counters for matching resource entries that pass their flag checks.
     * @param first Low-halfword key for kinds 0x43484152 and 0x41545243.
     * @param second Low-halfword key for kind 0x414E494D.
     */
    void decrement_counters(s32 first, u32 second);

    /**
     * @brief Increment counters for matching resource entries that pass their flag checks.
     * @param first Low-halfword key for kinds 0x43484152 and 0x41545243.
     * @param second Low-halfword key for kind 0x414E494D.
     */
    void increment_counters(s32 first, s32 second);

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
     * @brief Destroy the listed objects, keeping the ones flagged to stay when asked to.
     * @param keep_flagged Nonzero keeps the objects with the stay flag.
     */
    void destroy_listed(s32 keep_flagged);

    u8 unk00[0x14];
    FieldResourceListNode unk14;
} FieldResourceList14;

/** Partial resource entry with size words, keys, a counter and flags. */
typedef struct FieldResourceListEntry
{
    FieldResourceListNode link;
    u8 unk0c[8];
    u32 unk14;
    u32 unk18;
    u32 unk1c;
    u32 unk20;
    u8 unk24[0x1C];
    s32 unk40;
    u8 unk44[5];
    u8 unk49_0 : 1;
    u8 unk49_1 : 1;
    u8 unk49_2 : 1;
    u8 unk49_3 : 1;
    u8 unk49_4_7 : 4;
} FieldResourceListEntry;

#endif
