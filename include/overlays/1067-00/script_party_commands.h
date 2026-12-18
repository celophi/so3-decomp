#ifndef SO3_OVERLAYS_1067_00_SCRIPT_PARTY_COMMANDS_H
#define SO3_OVERLAYS_1067_00_SCRIPT_PARTY_COMMANDS_H

#include "types.h"
#include "overlays/1067-00/script_actor_commands.h"

/** Resident entry 4: the inventor characters' saved records and equipment. */
struct FieldInventorStore
{
    u8 unk00[0xC7E8];
    LibCharacterRecord records[10];
    LibCharacterEquipment equipment[10];
};

#endif
