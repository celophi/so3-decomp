#include "include_asm.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/1067-00/character_resources.h"
#include "overlays/1067-00/player_file.h"

#define END_OF_SETS -1

extern s16 g_player_file_set_keys[];

/**
 * @brief Find the player file of a map: the player's model, motions and sounds.
 *
 * The disc has several copies of the set of player files. This takes the copy that is close to the map's own file.
 * @param map_index Map's index in the field resource table.
 * @param before_map Nonzero to take the last copy before the map, zero to take the nearest one.
 * @return File key.
 */
s32 field_player_file_key(s32 map_index, s32 before_map)
{
    s16 map_file = g_field_resources[map_index].file_key + 1;
    s16 result;
    s32 i = 0;

    if (g_player_file_set_keys[0] != END_OF_SETS)
    {
        const s16* entry = g_player_file_set_keys;

        do
        {
            s32 value = map_file;

            if (value < *entry)
            {
                if (before_map)
                {
                    if (i == 0)
                    {
                        result = g_player_file_set_keys[0];
                    }
                    else
                    {
                        result = g_player_file_set_keys[i - 1];
                    }
                }
                else if (i == 0)
                {
                    result = g_player_file_set_keys[i];
                }
                else
                {
                    s16 after = g_player_file_set_keys[i] - value;
                    s16 before = value - g_player_file_set_keys[i - 1];

                    if (before < after)
                    {
                        result = g_player_file_set_keys[i - 1];
                    }
                    else
                    {
                        result = g_player_file_set_keys[i];
                    }
                }

                break;
            }

            i++;
            entry++;
        } while (*entry != END_OF_SETS);
    }

    if (g_player_file_set_keys[i] == END_OF_SETS)
    {
        result = g_player_file_set_keys[i - 1];
    }

    return result + g_field_resources[map_index].player_file_offset;
}
