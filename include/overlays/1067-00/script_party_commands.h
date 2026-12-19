#ifndef SO3_OVERLAYS_1067_00_SCRIPT_PARTY_COMMANDS_H
#define SO3_OVERLAYS_1067_00_SCRIPT_PARTY_COMMANDS_H

#include "types.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "main/resident_data.h"
#include "overlays/lib/game_state.h"

/** Inventor IDs run from one through INVENTOR_COUNT; party characters one through ten are the last ten. */
enum
{
    INVENTOR_COUNT = 38,
    FIRST_PARTY_INVENTOR = 29
};

extern ResidentObject1B64F8* g_game_state;

/** Resident entry 4: the inventor characters' saved records and equipment. */
struct FieldInventorStore
{
    u8 unk00[0xC7E8];
    LibCharacterRecord records[10];
    LibCharacterEquipment equipment[10];
};

/**
 * @brief Get the inventor ID of a party character.
 * @param character_id One-based character ID.
 * @return Inventor ID.
 */
static inline s32 party_inventor_id(s32 character_id)
{
    return character_id + FIRST_PARTY_INVENTOR - 1;
}

/**
 * @brief Set an inventor's state byte and re-rank the inventors.
 * @param inventor_id One-based inventor ID.
 * @param value New state byte.
 */
static inline void script_set_inventor_state(u8 inventor_id, u8 value)
{
    LibGameState* state = reinterpret_cast<LibGameState*>(g_game_state);
    u8 valid = inventor_id > 0 && inventor_id < INVENTOR_COUNT + 1;

    if (valid)
    {
        LibGameStateRecord0C* record = &state->unk10d88[inventor_id - 1];
        record->unk08 = value;
        func_0040C690(state);
    }
}

#endif
