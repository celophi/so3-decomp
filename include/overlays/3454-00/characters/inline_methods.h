#ifndef SO3_OVERLAYS_3454_00_CHARACTERS_INLINE_METHODS_H
#define SO3_OVERLAYS_3454_00_CHARACTERS_INLINE_METHODS_H

#include "types.h"

/**
 * @brief Count the set entries for the supplied object.
 * @param object Input object.
 * @return Number of set entries.
 */
s32 count_live_image_cells(void* object);

/**
 * @brief Validate the supplied field object.
 * @param object Input object.
 * @return Validation result.
 */
s32 has_live_image_cell(void* object);

#endif
