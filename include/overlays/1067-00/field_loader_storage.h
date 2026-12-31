#ifndef SO3_OVERLAYS_1067_00_FIELD_LOADER_STORAGE_H
#define SO3_OVERLAYS_1067_00_FIELD_LOADER_STORAGE_H

#include "types.h"
#include "main/entry_table.h"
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

/** FieldLoaderStorage::state values: how the field starts next. */
enum FieldStartState
{
    FIELD_START_NONE = 0,
    FIELD_START_SAVED_POSITIONS = 1,
    FIELD_START_AFTER_BATTLE = 2,
    FIELD_START_AFTER_BATTLE_MOVED = 3,
    FIELD_START_NEW_SCENE = 5,
    FIELD_START_AFTER_INVENTION_INFO = 6
};

/**
 * Resident entry 6, kept while the field is away: the loaded files the battle hands back, the battle setup and how the
 * field starts next. The positions are actor positions while a menu is open (object id in w), and the files to read
 * back while a battle runs (file key, size and FIELD_RECORD_* kind in x, y and z).
 */
struct FieldLoaderStorage
{
    static void* operator new(u32 size);

    static void operator delete(void* object);

    /** @brief Clear the retained commands and positions and reset the battle setup. */
    FieldLoaderStorage()
    {
        memset(commands, 0, sizeof(commands));
        memset(positions, 0, sizeof(positions));
        position_count = 0;
        command_count = 0;
        battle_result = BATTLE_OUTCOME_WON;
        battle_setup.reset();
        transition = 0;
        state = 0;
        battle_result = BATTLE_OUTCOME_WON;
    }

    /** @brief Clear the commands, the positions and the battle's result. */
    void reset_lists()
    {
        memset(commands, 0, sizeof(commands));
        memset(positions, 0, sizeof(positions));
        position_count = 0;
        command_count = 0;
        battle_result = BATTLE_OUTCOME_WON;
    }

    /** @brief Clear the commands and positions, and reset the battle setup. */
    void reset()
    {
        reset_lists();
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

/**
 * @brief Find the loader storage in the resident entry table.
 * @param table Resident entry table.
 * @return The storage.
 */
static inline FieldLoaderStorage* find_loader_storage(void* table)
{
    return reinterpret_cast<FieldLoaderStorage*>(resident_find_entry(table, RESIDENT_ENTRY_LOADER_STORAGE));
}

#endif
