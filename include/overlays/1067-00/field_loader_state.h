#ifndef SO3_OVERLAYS_1067_00_FIELD_LOADER_STATE_H
#define SO3_OVERLAYS_1067_00_FIELD_LOADER_STATE_H

#include "types.h"
#include "overlays/lib/battle_setup.h"
#include "sdk/main/libc_guess_0013A4C0.h"

/** Eight-byte retained resource-loader command. */
struct FieldLoaderCommand
{
    u32 buffer_address;
    u8 kind;
    u8 option;
    u8 unk06[2];
};

/**
 * Resident entry 6, kept while the field is away (in battle, for instance): the retained loader commands, the battle
 * setup and the field's return state.
 */
struct FieldLoaderState
{
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Clear the retained commands and positions and reset the battle setup. */
    FieldLoaderState()
    {
        memset_guess(commands, 0, sizeof(commands));
        memset_guess(positions, 0, sizeof(positions));
        position_count = 0;
        command_count = 0;
        battle_result = 0;
        battle_setup.func_003F5AC0();
        transition = 0;
        state = 0;
        battle_result = 0;
    }

    u32 unk00;
    LibClass3F5B80 battle_setup;
    u32 transition;
    FieldLoaderCommand commands[8];
    u8 unk7dc[4];
    u8 positions[0x1000];
    u16 position_count;
    u8 command_count;
    u8 state;
    u8 battle_result;
    u8 unk17e5[0xB];
};

#endif
