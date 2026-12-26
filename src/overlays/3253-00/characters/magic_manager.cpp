#include "overlays/3253-00/characters/magic_manager.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_stage.h"
#include "main/heap.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/interface/camera_motion.h"
#include "overlays/3253-00/interface/data_read_manager.h"
#include "overlays/3253-00/magic/magic_kernel.h"
#include "overlays/3253-00/system/battle_setup.h"

#define MAGIC_SLOT_COUNT 6

struct Battle2645D0Object
{
    u8 unk00[0x14];
    void* unk14;
    u8 unk18[0x74];
    Battle2645D0Object2* unk8c[MAGIC_SLOT_COUNT];
    u8 unka4[MAGIC_SLOT_COUNT];
    u8 unkaa[MAGIC_SLOT_COUNT];
    s32 unkb0[MAGIC_SLOT_COUNT];
};

struct Battle2645D0Object2Bitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle2645D0Object2
{
    u8 unk00[0xD6];
    union
    {
        u8 unkd6;
        Battle2645D0Object2Bitsd6 unkd6_bits;
    };
};

/**
 * @brief Advance the magic slots: hand over files that have been read, and notice magic that has ended.
 * @param self Magic manager.
 */
void update_magic_manager(Battle2645D0Object* self)
{
    s32 slot = 0;
    Battle2645D0Object* slots = self;

    do
    {
        Battle2645D0Object2* script = slots->unk8c[slot];
        s32 slot_state = self->unka4[slot];

        switch (slot_state)
        {
        case 0:
            break;
        case 1:
            if (g_battle->status->phase == 4 && get_file_read_state((Battle258B00Object2*)self->unk14, slots->unkb0[slot]) == 0)
            {
                void* file = (void*)take_file_read_data((Battle258A30Object3*)self->unk14, slots->unkb0[slot]);

                if (file != 0)
                {
                    if (set_magic_script_file((Battle380700Object*)script, file, 0) != 0)
                    {
                        self->unka4[slot]++;
                    }
                    else
                    {
                        script->unkd6_bits.bit2 = 0;
                        self->unka4[slot] = 0;
                    }
                }
                else
                {
                    script->unkd6_bits.bit2 = 0;
                    self->unka4[slot] = 0;
                }
            }

            break;
        case 2:
            break;
        case 3:
            if (script->unkd6_bits.bit1 != 0)
            {
                self->unka4[slot] = slot_state + 1;
            }

            break;
        case 4:
            break;
        }

        slot++;
    } while (slot < MAGIC_SLOT_COUNT);
}

struct Battle264740Object
{
    u8 unk00[0x10];
    s32 unk10;
    u8 unk14[0x78];
    Battle264740Object2* unk8c[MAGIC_SLOT_COUNT];
    s8 unka4[MAGIC_SLOT_COUNT];
};

struct Battle264740Object2Bitsd6
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle264740Object2
{
    u8 unk00[0xD6];
    union
    {
        u8 unkd6;
        Battle264740Object2Bitsd6 unkd6_bits;
    };
};

/**
 * @brief Free a magic slot.
 * @param self Magic manager.
 * @param slot Slot to free, from 0 to 5.
 */
void release_magic_slot(Battle264740Object* self, s32 slot)
{
    if (slot >= MAGIC_SLOT_COUNT || slot < 0)
    {
        return;
    }

    if (self->unk10 != 0)
    {
        self->unk8c[slot]->unkd6_bits.bit2 = 0;
        self->unka4[slot] = 0;
    }
}

struct Battle2647A0Object
{
    u8 unk00[0xA4];
    u8 unka4;
};

/**
 * @brief Return whether the magic in a slot has ended.
 * @param slot Magic slot.
 * @param manager Magic manager.
 * @return Nonzero if it has.
 */
s32 is_magic_slot_finished(s32 slot, void* manager)
{
    Battle2647A0Object* slot_entry = (Battle2647A0Object*)((s32)manager + slot);
    return slot_entry->unka4 == 4;
}

struct Battle2647C0Object3
{
    u8 unk00[0x10];
    s32 unk10;
    u8 unk14[0x78];
    Battle2647C0Object4* unk8c[MAGIC_SLOT_COUNT];
    s8 unka4[MAGIC_SLOT_COUNT];
    s8 unkaa[MAGIC_SLOT_COUNT];
};

struct Battle2647C0Object6Bitsd6
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle2647C0Object6
{
    u8 unk00[0x4C];
    s32 unk4c;
    u8 unk50[0x86];
    union
    {
        u8 unkd6;
        Battle2647C0Object6Bitsd6 unkd6_bits;
    };
};

struct Battle2647C0Object4Bitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 2;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle2647C0Object4
{
    u8 unk00[0x54];
    s32 unk54;
    u8 unk58[0x7D];
    s8 unkd5;
    union
    {
        u8 unkd6;
        Battle2647C0Object4Bitsd6 unkd6_bits;
    };
};

/**
 * @brief Test whether 0x60000 bytes can be allocated from the battle heap.
 * @return True if there is enough memory.
 */
static inline bool has_room()
{
    ResidentHeap* heap = (ResidentHeap*)g_battle->app->packet_heap;

    if (heap != 0)
    {
        void* block = heap->allocate(0x60000, 0);

        if (block != 0)
        {
            heap->release(block);
        }
        else
        {
            return false;
        }
    }
    else
    {
        s32 block = malloc_guess(0x60000);

        if (block != 0)
        {
            func_00137038(block);
        }
        else
        {
            return false;
        }
    }

    return true;
}

/**
 * @brief Find the first free slot.
 * @param self Owner of the slots.
 * @return Slot number, or -1 if all are used.
 */
static inline s32 find_free_slot(Battle2647C0Object3* self)
{
    Battle2647C0Object6** entries = (Battle2647C0Object6**)self->unk8c;

    for (s32 i = 0; i < MAGIC_SLOT_COUNT; i++)
    {
        Battle2647C0Object6* entry = *entries;
        s32 flags = entry->unkd6;

        if (entry->unkd6_bits.bit2 == 0 && !(flags & 1) && entry->unk4c == 0)
        {
            return i;
        }

        entries++;
    }

    return -1;
}

/**
 * @brief Start the magic with the given number on a list of targets.
 * @param self Magic manager.
 * @param kind Kind of the magic.
 * @param caster Actor that casts it.
 * @param targets Actors it is aimed at.
 * @param target_count Number of targets.
 * @param data Loaded data of the magic.
 * @param unused Unused.
 * @return Magic slot, or -1 if it could not be started.
 */
s32 start_magic(Battle2647C0Object3* self, s32 kind, void* caster, void* targets, s32 target_count, void* data, s32 unused)
{
    Battle2647C0Object4* script;

    if (!has_room())
    {
        return -1;
    }

    s32 slot = find_free_slot(self);

    if (slot == -1)
    {
        return -1;
    }

    if (self->unk10 == 0)
    {
        return -1;
    }

    if (data == 0)
    {
        return -1;
    }

    script = self->unk8c[slot];
    reset_magic_script((Battle380960Object*)script);
    script->unkd6_bits.bit2 = 1;
    script->unkd6_bits.bit6 = 1;

    if (set_magic_script_file((Battle380700Object*)script, data, 1) == 0)
    {
        return -1;
    }

    script->unkd5 = kind;
    self->unka4[slot] = 3;
    self->unkaa[slot] = (s8)kind;
    script->unk54 = (s32)caster;
    set_script_targets((Battle3808A0Object3*)script, target_count, (Battle3808A0Object*)targets);
    script->unkd6_bits.bit5 = 1;
    script->unkd6_bits.bit0 = 1;

    return slot;
}

/**
 * @brief Start the magic with the given number on one target.
 * @param self Magic manager.
 * @param kind Kind of the magic.
 * @param caster Actor that casts it.
 * @param target Target of the magic.
 * @param data Loaded data of the magic.
 * @param unused Passed on.
 * @return Magic slot, or -1 if it could not be started.
 */
s32 start_magic_on_target(void* self, s32 kind, void* caster, s32 target, void* data, s32 unused)
{
    s32 target_list = target;
    return start_magic((Battle2647C0Object3*)self, kind, caster, &target_list, 1, data, unused);
}

struct Battle264A70Object9
{
    u8 unk00[0x10];
    s32 unk10;
    Battle264A70Object4* unk14[30];
    Battle264A70Object7* unk8c[MAGIC_SLOT_COUNT];
    s8 unka4[MAGIC_SLOT_COUNT];
    s8 unkaa[MAGIC_SLOT_COUNT];
    s32 unkb0[MAGIC_SLOT_COUNT - 1];
    u8 unkc4[0x2];
    u16 unkc6[1];
};

struct Battle264A70Object3Bitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle264A70Object3
{
    u8 unk00[0x4C];
    s32 unk4c;
    u8 unk50[0x86];
    union
    {
        u8 unkd6;
        Battle264A70Object3Bitsd6 unkd6_bits;
    };
};

struct Battle264A70Object13
{
    s32 unk00;
    s32 unk04;
};

struct Battle264A70Object4
{
    Battle264A70Object13 unk00[1];
};

struct Battle264A70Object7Bitsd6
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 3;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle264A70Object7
{
    u8 unk00[0xD5];
    s8 unkd5;
    union
    {
        u8 unkd6;
        Battle264A70Object7Bitsd6 unkd6_bits;
    };
};

/**
 * @brief Test whether 0x60000 bytes can be allocated from the battle heap.
 * @return True if there is enough memory.
 */
static inline bool has_free_memory()
{
    ResidentHeap* heap = (ResidentHeap*)g_battle->app->packet_heap;

    if (heap != 0)
    {
        void* block = heap->allocate(0x60000, 0);

        if (block != 0)
        {
            heap->release(block);
        }
        else
        {
            return false;
        }
    }
    else
    {
        s32 block = malloc_guess(0x60000);

        if (block != 0)
        {
            func_00137038(block);
        }
        else
        {
            return false;
        }
    }

    return true;
}

/**
 * @brief Find the first free slot.
 * @param self Owner of the slots.
 * @return Slot number, or -1 if all are used.
 */
static inline s32 find_free(Battle264A70Object9* self)
{
    Battle264A70Object3** entries = (Battle264A70Object3**)self->unk8c;

    for (s32 i = 0; i < MAGIC_SLOT_COUNT; i++, entries++)
    {
        Battle264A70Object3* entry = *entries;

        if (entry->unkd6_bits.bit2 == 0 && entry->unkd6_bits.bit0 == 0 && entry->unk4c == 0)
        {
            return i;
        }
    }

    return -1;
}

/**
 * @brief Reserve a magic slot and start to read the data of a magic.
 *
 * A magic file holds one part per caster, found by the caster's voice number. The first part is used when there
 * is none for it.
 *
 * @param self Magic manager.
 * @param caster Actor that casts the magic.
 * @param kind Kind of the magic.
 * @return Reserved magic slot, or -1 if there is no slot or no memory.
 */
s32 queue_magic_file(Battle264A70Object9* self, BattleActor* caster, s32 kind)
{
    if (!has_free_memory())
    {
        return -1;
    }

    s32 index = find_free(self);

    if (index == -1)
    {
        return -1;
    }

    if (self->unk10 == 0)
    {
        return -1;
    }

    if (g_battle->status->phase != 4)
    {
        return -1;
    }

    Battle264A70Object4* table = self->unk14[kind];
    s32* key;
    s32 count = self->unkc6[kind];
    s32 id = caster->voice_id;
    u32 offset;
    s32 size;
    s32 i;

    key = &table->unk00[0].unk04;

    for (i = 0; i < count; i++, key += 2)
    {
        if (id == *key)
        {
            offset = table->unk00[i].unk00;
            size = table->unk00[i + 1].unk00 - offset;
            break;
        }
    }

    if (i >= count)
    {
        size = table->unk00[1].unk00 - table->unk00[0].unk00;
        offset = 0;
    }

    s32 read_handle = queue_file_read((Battle2584D0Object3*)self->unk14[0], g_magic_file_ids[kind], 0, 1, 1, size, offset >> 0xB, 0x34BC0, 1);

    if (read_handle == -1)
    {
        return -1;
    }

    Battle264A70Object7* script = self->unk8c[index];
    reset_magic_script((Battle380960Object*)script);
    script->unkd6_bits.bit2 = 1;
    script->unkd5 = kind;
    script->unkd6_bits.bit6 = 0;
    self->unkb0[index] = read_handle;
    self->unka4[index] = 1;
    self->unkaa[index] = kind;
    return index;
}

struct Battle264D20Object
{
    u8 unk00[0x18];
    s32 unk18[39];
    u8 unkb4_old[0x14];
    s16 unkb4[1];
};

struct Battle264D20Object2
{
    u8 unk00[0x6];
    u16 unk06;
    u8 unk08[1];
};

/**
 * @brief Store the table with the parts of one magic file.
 * @param self Magic manager.
 * @param index Magic number, starting at 0.
 * @param table Table entry of the common file; its last part only marks the end.
 */
void set_magic_file_table(Battle264D20Object* self, s32 index, Battle264D20Object2* table)
{
    self->unkb4[index] = table->unk06 - 1;
    self->unk18[index] = (s32)table->unk08;
}

struct BattleIndexedData;

struct BattleIndexedDataBlock;

struct Battle264E00Object2;
class Battle264E50Object;
extern u8 D_15A600[];

void func_4D9140(void* object);

struct Battle264D50Object
{
    s16 unk00;
    s16 unk02;
    s16 unk04;
    u8 unk06;
};

struct Battle264D50Object2
{
    float unk00;
    float unk04;
    s16 unk08;
    s16 unk0a;
};

struct Battle264D50Object3
{
    u8 unk00[0x8];
};

/**
 * @brief Read the table entry of a symbol.
 * @param unused Unused.
 * @param symbol Symbol number, from 1 to 29.
 * @param settings Receives the entry.
 * @return 1 if the number is valid, otherwise 0.
 */
s32 read_magic_settings(s32 unused, s32 symbol, Battle264D50Object2* settings)
{
    Battle264D50Object3 file;

    if (symbol <= 0 || symbol > 0x1D)
    {
        return 0;
    }

    if (settings == 0)
    {
        func_115C20(132, D_3E1410, 87, 0, 0, 0, 0);
        func_001158F0(0);
    }

    set_indexed_data((CachedDescriptorF2520*)&file, (BattleIndexedDataBlock*)g_battle->status->common_file);
    s32 table = battle_get_indexed_entry((BattleIndexedData*)&file, 0xE);
    Battle264D50Object* entry = (Battle264D50Object*)(table + (symbol - 1) * 8);
    settings->unk08 = entry->unk00;
    settings->unk00 = entry->unk02;
    settings->unk04 = entry->unk04;
    settings->unk0a = entry->unk06;
    return 1;
}

struct Battle264E00Object
{
    u8 unk00[0x8C];
    Battle264E00Object2* unk8c[1];
};

struct Battle264E00Object2
{
    u8 unk00[0xD4];
    u8 unkd4;
};

/**
 * @brief Return whether none of the magic scripts is at work.
 * @param self Magic manager.
 * @return 1 if all are idle, otherwise 0.
 */
s32 are_magic_scripts_idle(Battle264E00Object* self)
{
    for (s32 i = 0; i < MAGIC_SLOT_COUNT; i++)
    {
        u8 step = self->unk8c[i]->unkd4;

        if (step != 0 && step != 4)
        {
            return 0;
        }
    }

    return 1;
}

struct Battle264E50Object2
{
    s32 unk00;
    u8 unk04[0x88];
    Battle264E50Object* unk8c[1];
};

class Battle264E50Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

/**
 * @brief Destroy the magic scripts, then the manager.
 * @param self Magic manager, or null.
 * @param should_free Positive to free the manager as well.
 * @return The manager.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_magic_manager(Battle264E50Object2* self, s16 should_free)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15A600;

        for (s32 i = 0; i < MAGIC_SLOT_COUNT; i++)
        {
            Battle264E50Object* script = self->unk8c[i];

            if (script != 0)
            {
                lib_object_detach_owner(script);
                self->unk8c[i]->func_slot10();
                self->unk8c[i] = 0;
            }
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_157610;
            lib_object_detach_owner(self);

            if (self != 0)
            {
                self->unk00 = (s32)D_157600;

                if (self != 0)
                {
                    self->unk00 = (s32)D_1575F0;
                }
            }
        }

        if (should_free > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle264F40Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s32 unk14;
    u8 unk18[0x74];
    void* unk8c[MAGIC_SLOT_COUNT];
    s8 unka4[MAGIC_SLOT_COUNT];
    s8 unkaa[MAGIC_SLOT_COUNT];
    s32 unkb0[MAGIC_SLOT_COUNT];
};

struct Battle264F40Object
{
    u8 unk00[0x8C];
    void* unk8c;
    u8 unk90[0x20];
    s32 unkb0;
};

void* func_00100E70(s32 size, s32 line, const char* file);

/**
 * @brief Construct the magic manager and its scripts.
 * @param self Manager to construct.
 * @param file_reader Reader that loads the magic files.
 * @return The manager.
 */
s32 construct_magic_manager(Battle264F40Object3* self, s32 file_reader)
{
    self->unk00 = (s32)D_1575F0;
    self->unk00 = (s32)D_157600;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_157610;
    self->unk0e = 0;
    s32 base_offset = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15A600;
    self->unk14 = file_reader;

    for (s32 i = 0; i < MAGIC_SLOT_COUNT; i++)
    {
        void* script = func_00100E70(0x2E0, 82, D_3E1410);

        if (script != 0)
        {
            script = func_00375110((Battle380960Object*)script);
        }

        // TODO: My guess is that the original indexed the arrays; the shared address only comes out of a pointer to the entry.
        Battle264F40Object* slot = (Battle264F40Object*)((s32)self + (base_offset + i * 4));
        slot->unk8c = script;
        self->unka4[i] = 0;
        self->unkaa[i] = 0;
        slot->unkb0 = 0;
        g_update_list->append_node(slot->unk8c, -1);
    }

    func_0013DAA0(0);
    return (s32)self;
}
