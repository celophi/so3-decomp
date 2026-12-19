#ifndef SO3_OVERLAYS_1067_00_FIELD_SCRIPT_H
#define SO3_OVERLAYS_1067_00_FIELD_SCRIPT_H

#include "types.h"
#include "overlays/1067-00/script_actor_commands.h"

struct FieldObject217CE0;

/** Script variable keys: the top nibble picks the storage, the low 12 bits the index. */
enum
{
    SCRIPT_KEY_RESULT = 0xFFFF,
    SCRIPT_KEY_KIND_MASK = 0xF000,
    SCRIPT_KEY_INDEX_MASK = 0xFFF,
    SCRIPT_KEY_LOCAL = 0x0000,
    SCRIPT_KEY_GLOBAL = 0x1000,
    SCRIPT_KEY_FLAG = 0x2000,
    SCRIPT_KEY_FLAG_PAGE_2 = 0x3000,
    SCRIPT_KEY_FLAG_PAGE_3 = 0x4000,
    SCRIPT_KEY_SECOND_FLAGS = 0x5000
};

/**
 * @brief Read a script variable word or a packed runtime flag.
 * @param object Script holding the local variables.
 * @param key Storage kind in the top nibble and index in the low 12 bits, or SCRIPT_KEY_RESULT.
 * @return Stored word or normalized flag value; zero for an unknown selector.
 */
u32 read_script_variable(FieldScriptCommandState* object, s32 key);

#endif
