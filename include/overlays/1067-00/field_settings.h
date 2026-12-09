#ifndef SO3_OVERLAYS_1067_00_FIELD_SETTINGS_H
#define SO3_OVERLAYS_1067_00_FIELD_SETTINGS_H

#include "types.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/utility.h"
#include "overlays/lib/save_data.h"

/**
 * @brief Return the system settings in the resident save data.
 * @return System settings.
 */
static inline LibSystemSettings* field_system_settings()
{
    return (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), 1);
}

/**
 * @brief Return the voice setting.
 * @param settings System settings.
 * @return Voice mode.
 */
static inline u8 field_voice_mode(LibSystemSettings* settings)
{
    u8 mode = settings->voice_mode;
    return mode;
}

#endif
