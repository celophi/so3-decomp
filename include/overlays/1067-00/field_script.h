#ifndef SO3_OVERLAYS_1067_00_FIELD_SCRIPT_H
#define SO3_OVERLAYS_1067_00_FIELD_SCRIPT_H

#include "types.h"
#include "overlays/1067-00/script_actor_commands.h"

struct FieldObject217CE0;

/**
 * @brief Read a script variable word or a packed runtime flag.
 * @param object Script receiver containing local variable words.
 * @param key Encoded storage selector and index, or 0xFFFF for the current word.
 * @return Stored word or normalized flag value; zero for an unknown selector.
 */
u32 read_script_variable(FieldScriptCommandState* object, s32 key);

#endif
