#ifndef SO3_OVERLAYS_1067_00_FIELD_LOADER_STORAGE_H
#define SO3_OVERLAYS_1067_00_FIELD_LOADER_STORAGE_H

#include "types.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/vector.h"

/**
 * Resident entry 6, the same block as FieldLoaderState with its command and position arrays typed: the retained loader
 * commands, the battle setup and the positions recorded for it.
 */
struct FieldLoaderStorage
{
    u32 unk00;
    LibClass3F5B80 battle_setup;
    class LibClass172120* transition;
    u8 commands[0x40];
    u8 unk7dc[4];
    FieldVec4A positions[0x100];
    s16 position_count;
    u8 command_count;
    u8 state;
    u8 battle_result;
};

#endif
