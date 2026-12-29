#ifndef SO3_MAIN_ENTRY_TABLE_H
#define SO3_MAIN_ENTRY_TABLE_H

#include "types.h"
#include "ee.h"
#include "sdk/main/libkernl_00121940.h"

/** Keys of the resident entry table. */
enum ResidentEntry
{
    RESIDENT_ENTRY_SYSTEM_SETTINGS = 1,
    RESIDENT_ENTRY_CHARACTER_RECORDS = 2,
    RESIDENT_ENTRY_CHARACTER_EQUIPMENT = 3,
    RESIDENT_ENTRY_RUNTIME_VALUES = 4,
    RESIDENT_ENTRY_SAVED_FIELD = 5,
    RESIDENT_ENTRY_LOADER_STORAGE = 6,
    RESIDENT_ENTRY_BONUS_VALUES = 7,
    RESIDENT_ENTRY_UNUSED = 8,
    RESIDENT_ENTRY_PADDING = 9,
    RESIDENT_ENTRY_BATTLE_MENU_POSITIONS = 0x9525090,
    RESIDENT_ENTRY_SHARED_FONT = 0x25466887,
    RESIDENT_ENTRY_RANKING = 0x76505730
};

/** Sixteen keyed full-word entries in the resident system. */
struct ResidentEntryTable
{
    u32 entries[16];
    s32 keys[16];

#ifdef __cplusplus
    ResidentEntryTable();
#endif
};

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Find the entry associated with one of the table's sixteen keys.
 * @param table Opaque entry table.
 * @param key Full-word entry key.
 * @return Matching full-word entry, or zero when the key is absent.
 */
u32 resident_find_entry(void* table, s32 key);

/**
 * @brief Remove every entry stored under a key.
 * @param table Opaque entry table.
 * @param key Key to remove.
 */
void resident_remove_entry(void* table, s32 key);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {

    /**
     * @brief Store an entry under a key, replacing the key's entry or taking the first free slot.
     * @param table Opaque entry table.
     * @param entry Entry to store.
     * @param key Key to store it under.
     * @return One when the entry was stored, or zero when the table is full.
     */
    u32 resident_store_entry(void* table, void* entry, s32 key);
}

#endif

#ifdef __cplusplus
extern "C" {
#endif


#ifdef __cplusplus
}
#endif

#endif
