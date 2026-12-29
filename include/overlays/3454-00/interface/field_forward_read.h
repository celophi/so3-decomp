#ifndef SO3_OVERLAYS_3454_00_INTERFACE_FIELD_FORWARD_READ_H
#define SO3_OVERLAYS_3454_00_INTERFACE_FIELD_FORWARD_READ_H

#include "types.h"
#include "main/entry_table.h"
#include "main/object.h"
#include "main/utility.h"
#include "overlays/3454-00/battle_data.h"
#include "sdk/main/libc_guess_0013A4C0.h"

struct Battle251450Object3;
class BattleEndFileLoader;

struct Battle251B40Object;

/** File of the field that is read ahead. */
struct BattleFieldFileEntry
{
    s8 unk00;
    u8 unk01[0x1];
    s8 unk02;
    u8 unk03[0x1];
    s16 unk04;
    u8 unk06[0x2];
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    void* unk14;
};

/** List object that loads eight files, with vtable D_15E9A0 in main data. */
class BattleEndFileLoader : public LibListObject
{
public:
    BattleEndFileLoader()
    {
        step = 0;
        file_count = 0;
        next_file = 0;
        file_reader = (s32)g_battle->app->file_reader;
        requested_files = (void*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_LOADER_STORAGE);
        is_finished = 0;
        has_all_memory = 0;
        memset(files, 0, sizeof(files));
    }

    virtual ~BattleEndFileLoader();

    /** @brief Queue the requests, then wait until they have loaded. */
    virtual void update();

    BattleFieldFileEntry files[8];
    s32 step;
    s32 file_count;
    s32 next_file;
    s32 file_reader;
    void* requested_files;
    u8 is_finished : 1;
    u8 has_all_memory : 1;
};

/**
 * @brief List the field files that were read in time, so that the field can use them when the battle ends.
 * Files in heaps that are about to go away are copied first.
 * @param self Reader of the field's files.
 */
void hand_over_field_files(Battle251450Object3* self);

/**
 * @brief List the files the field needs next: its overlay and the files the field has asked for.
 * @param self Reader of the field's files.
 */
void list_field_files(BattleEndFileLoader* self);

/**
 * @brief Find memory for the field's files and read them, without taking memory the battle still needs.
 * @param self Reader of the field's files.
 * @return True once every file is read or given up.
 */
bool read_field_files(Battle251B40Object* self);

#endif
