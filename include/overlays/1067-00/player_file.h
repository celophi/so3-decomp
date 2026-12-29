#ifndef SO3_OVERLAYS_1067_00_PLAYER_FILE_H
#define SO3_OVERLAYS_1067_00_PLAYER_FILE_H

#include "types.h"

/**
 * @brief Find the player file of a map: the player's model, motions and sounds.
 *
 * The disc has several copies of the set of player files. This takes the copy that is close to the map's own file.
 * @param map_index Map's index in the field resource table.
 * @param before_map Nonzero to take the last copy before the map, zero to take the nearest one.
 * @return File key.
 */
s32 field_player_file_key(s32 map_index, s32 before_map);

#endif
