#ifndef SO3_OVERLAYS_3454_00_BATTLE_RESIDENT_ENTRIES_H
#define SO3_OVERLAYS_3454_00_BATTLE_RESIDENT_ENTRIES_H

#include "main/entry_table.h"
#include "main/system.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/lib/screen_transitions.h"

/**
 * @brief Find the loader storage that the field left for the battle; it holds the battle setup.
 * @return The storage.
 */
static inline FieldLoaderStorage* get_loader_storage()
{
    return (FieldLoaderStorage*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_LOADER_STORAGE);
}

/**
 * @brief Find the field that is kept while the battle runs.
 * @return The saved field.
 */
static inline FieldSavedState* get_saved_field()
{
    return (FieldSavedState*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SAVED_FIELD);
}

#endif
