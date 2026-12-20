#ifndef SO3_OVERLAYS_1067_00_SCRIPT_PARTY_COMMANDS_H
#define SO3_OVERLAYS_1067_00_SCRIPT_PARTY_COMMANDS_H

#include "types.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "main/resident_data.h"
#include "overlays/lib/game_state.h"

extern LibGameState* g_game_state;

/**
 * @brief Get the inventor ID of a party character.
 * @param character_id One-based character ID.
 * @return Inventor ID.
 */
static inline s32 party_inventor_id(s32 character_id)
{
    return character_id + LIB_FIRST_PARTY_INVENTOR - 1;
}

/**
 * @brief Set an inventor's contract status and re-rank the inventors.
 * @param inventor_id One-based inventor ID.
 * @param status LibInventorContract value.
 */
static inline void script_set_inventor_contract(u8 inventor_id, u8 status)
{
    LibGameState* state = g_game_state;
    u8 valid = inventor_id > 0 && inventor_id < LIB_INVENTOR_COUNT + 1;

    if (valid)
    {
        LibInventorRecord* record = &state->inventors[inventor_id - 1];
        record->contract_status = status;
        lib_rank_inventors(state);
    }
}

#endif
