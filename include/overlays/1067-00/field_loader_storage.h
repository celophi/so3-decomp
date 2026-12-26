#ifndef SO3_OVERLAYS_1067_00_FIELD_LOADER_STORAGE_H
#define SO3_OVERLAYS_1067_00_FIELD_LOADER_STORAGE_H

#include "types.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/vector.h"
#include "sdk/main/libc_guess_0013A4C0.h"

/** Eight-byte retained resource-loader command. */
struct FieldLoaderCommand
{
    u32 buffer_address;
    u8 kind;
    u8 option : 1;
    u8 unk05_1_7 : 7;
    u8 unk06[2];
};

/**
 * Resident entry 6, kept while the field is away (in battle, for instance): the retained loader commands, the battle
 * setup and the field's return state. In state 1 the positions are actor positions saved while a menu is open, each
 * with the actor's object id in w.
 */
struct FieldLoaderStorage
{
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Clear the retained commands and positions and reset the battle setup. */
    FieldLoaderStorage()
    {
        memset(commands, 0, sizeof(commands));
        memset(positions, 0, sizeof(positions));
        position_count = 0;
        command_count = 0;
        battle_result = 0;
        battle_setup.reset();
        transition = 0;
        state = 0;
        battle_result = 0;
    }

    /** @brief Clear the commands and positions, and reset the battle setup. */
    void reset()
    {
        memset(commands, 0, sizeof(commands));
        memset(positions, 0, sizeof(positions));
        position_count = 0;
        command_count = 0;
        battle_result = 0;
        battle_setup.reset();
    }

    /**
     * @brief Append a position while there is room.
     * @param position Position to append.
     */
    void add_position(const FieldVec4A& position)
    {
        if (position_count < 0x100)
        {
            positions[position_count] = position;
            position_count++;
        }
    }

    u32 unk00;
    LibBattleSetup battle_setup;
    class LibScreenWarp* transition;
    FieldLoaderCommand commands[8];
    u8 unk7dc[4];
    FieldVec4A positions[0x100];
    s16 position_count;
    u8 command_count;
    u8 state;
    u8 battle_result;
    u8 unk17e5[0xB];
};

#endif
