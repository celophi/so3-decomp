#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3253-00/characters/character_voice.h"
#include "overlays/3253-00/system/battle_app.h"

class BattleActor;
struct ResidentSoundEmitter;

class BattleEnemyActor;

class Battle262800Object4;
class Battle262980Object2;
struct Battle262B00Object2;
struct Battle262B00Object3;
struct Battle262B00Object7;
struct Battle2631D0Object;

extern u8 D_15A350[];

void func_00110F00(s32 value0, s32 value1, s32 value2, s32 value3);

void func_00110FA0(s32 value0, s32 value1, s32 value2, s32 value3);

struct WrapperPointer200
{
    u8 pad00[0x200];
    void* field200;
};

struct N59Receiver78_0025DFE0
{
    u8 pad00[0x10];
    void* vtable;
    u8 pad14[0x64];
    u32 unk78;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4

#pragma pop

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4

#pragma pop

void* func_00100E70(s32 size, s32 line, const char* file);

// TODO: this one only matches with these settings; I haven't worked out what the original did.
#pragma push
#pragma inline_depth(7)

#pragma pop

// TODO: this one only matches with these settings; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4

#pragma pop

// TODO: this one only matches with these settings; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on

#pragma pop

struct Battle262800Object
{
    u8 unk00[0x14];
    u8 unk14[144];
    u8 unka4[1];
};

struct Battle262800Object2
{
    s32 unk00;
};

struct Battle262800Object3
{
    Battle262800Object4* unk00;
};

struct Battle262800Object4Base
{
    u8 unk00[0x200];
};

class Battle262800Object4 : public Battle262800Object4Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C(s32 value0);
};

/**
 * @brief Run every sequencer for one frame and delete the ones whose release time has come.
 * @param self Sequencer manager.
 */
void update_sequencer_manager(Battle262800Object* self)
{
    s32 frame_ticks;

    if (!(g_battle->status->pause_flags & 0x3B))
    {
        Battle262800Object2* release_time = (Battle262800Object2*)self->unka4;
        Battle262800Object3* entry = (Battle262800Object3*)self->unk14;
        s32 index = 0;
        frame_ticks = g_battle->frame_ticks;

        do
        {
            s32 ticks_left = release_time->unk00;

            if (ticks_left > 0)
            {
                release_time->unk00 = ticks_left - frame_ticks;

                if (release_time->unk00 <= 0)
                {
                    Battle262800Object4* ended_sequencer = entry->unk00;

                    if (ended_sequencer != 0)
                    {
                        ended_sequencer->func_slot0C(1);
                    }

                    entry->unk00 = 0;
                }
            }

            Battle262800Object4* sequencer = entry->unk00;

            if (sequencer != 0)
            {
                update_sequencer(sequencer);
            }

            index++;
            release_time++;
            entry++;
        } while (index < 0x24);
    }
}

struct Battle2628E0Object2
{
    u8 unk00[0x10];
    s32 unk10;
};

struct Battle2628E0Object
{
    u8 unk00[0xA4];
    s32 unka4[1];
};

/**
 * @brief Delete a running sequencer once a number of ticks has passed.
 * @param manager Sequencer manager that holds it.
 * @param sequencer Sequencer to delete, or null.
 * @param delay Ticks to wait; zero and less count as one.
 */
void schedule_sequencer_release(void* manager, void* sequencer, s32 delay)
{
    Battle2628E0Object* self = (Battle2628E0Object*)manager;
    Battle2628E0Object2* entry = (Battle2628E0Object2*)sequencer;
    s32 ticks = delay;

    if (entry != 0)
    {
        s32 slot = entry->unk10;

        if (slot >= 0 && slot < 0x24)
        {
            if (ticks <= 0)
            {
                ticks = 1;
            }

            self->unka4[slot] = ticks;
        }
    }
}

struct Battle262920Object
{
    u8 unk00[0x14];
    u8 unk14[1];
};

struct Battle262920Object2
{
    BattleSequencer* unk00;
};

/**
 * @brief Add a sequencer to the ones that are updated each frame.
 * @param self Sequencer manager.
 * @param sequencer Sequencer to add.
 * @return 1 if there was a free slot, otherwise 0.
 */
s32 add_sequencer(Battle262920Object* self, BattleSequencer* sequencer)
{
    if (sequencer == 0)
    {
        return 0;
    }

    Battle262920Object2* entry = (Battle262920Object2*)self->unk14;
    s32 slot = 0;

    do
    {
        if (entry->unk00 == 0)
        {
            sequencer->slot = slot;
            entry->unk00 = sequencer;
            return 1;
        }

        slot++;
        entry++;
    } while (slot < 0x24);

    return 0;
}

struct Battle262980Object3
{
    s32 unk00;
    u8 unk04[0x10];
    u8 unk14[1];
};

struct Battle262980Object
{
    Battle262980Object2* unk00;
};

struct Battle262980Object2Base
{
    u8 unk00[0x200];
};

class Battle262980Object2 : public Battle262980Object2Base
{
public:
    virtual void func_slot08();

    virtual void func_slot0C(s32 value0);
};

/**
 * @brief Delete all sequencers, then destroy the manager.
 * @param self Sequencer manager, or null.
 * @param should_free Positive to free the manager as well.
 * @return The manager.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_sequencer_manager(Battle262980Object3* self, s16 should_free)
{
    if (self != 0)
    {
        Battle262980Object* entry = (Battle262980Object*)self->unk14;
        s32 index = 0;
        self->unk00 = (s32)D_15A350;

        do
        {
            Battle262980Object2* sequencer = entry->unk00;

            if (sequencer != 0 && sequencer != 0)
            {
                sequencer->func_slot0C(1);
            }

            index++;
            entry++;
        } while (index < 0x24);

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

struct Battle262A60Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    u8 unk14[144];
    u8 unka4[1];
};

struct Battle262A60Object
{
    s32 unk00;
};

struct Battle262A60Object2
{
    s32 unk00;
};

/**
 * @brief Clear both entry lists.
 * @param self Owner of the lists.
 */
static inline void clear_entries(Battle262A60Object3* self)
{
    Battle262A60Object* first = (Battle262A60Object*)self->unk14;
    Battle262A60Object2* second = (Battle262A60Object2*)self->unka4;

    for (s32 i = 0; i < 0x24; i++)
    {
        first->unk00 = 0;
        second->unk00 = 0;
        first++;
        second++;
    }
}

/**
 * @brief Construct a sequencer manager with no sequencers.
 * @param self Manager to construct.
 * @return The manager.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
s32 construct_sequencer_manager(Battle262A60Object3* self)
{

    self->unk00 = (s32)D_1575F0;

    self->unk00 = (s32)D_157600;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_157610;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15A350;

    clear_entries(self);

    return (s32)self;
}

struct Battle262B00Object6
{
    s32 unk00;
};

class Battle262B00Object5
{
public:
    Battle262B00Object6 unk00[1];
    Battle262B00Object2* unk04;
    Battle262B00Object3* unk08;
    s32 unk0c;
    u8 unk10[0x4];
    s32 unk14;
    s32 unk1c;
    float unk20;
    s32 unk24[16];
    s32 unk64[48];
    float unk124[16];
    s16 unk164[48];
    u8 unk1c4[48];
    u8 unk1f4[0x10];

    virtual void func_slot08(s32 value0, s32 value1);
};

struct Battle262B00Object9
{
    u16 unk00;
    u16 unk02;
    u8 unk04[0x1];
    u8 unk05;
    u16 unk06;
    s16 unk08;
    s16 unk0a;
    u8 unk0c;
    s8 unk0d;
    u8 unk0e;
    u8 unk0f;
    u16 unk10;
    u16 unk12;
    u8 unk14;
    u8 unk15;
    u8 unk16[0x6];
};

struct Battle262B00Object2
{
    Battle262B00Object9 unk00[1];
};

struct Battle262B00Object3
{
    u8 unk00[0x58];
    s32 unk58;
    u8 unk5c[0x4F7];
    u8 unk553;
};

struct Battle262B00Object7Bits24
{
    u8 bit0 : 4;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle262B00Object7
{
    u8 unk00[0x20];
    union
    {
        u8 unk24;
        Battle262B00Object7Bits24 unk24_bits;
    };
};

struct Battle262B00Object4
{
    s32 unk00;
};

// ASIDE void update_sequencer(void* sequencer)
void update_sequencer(void* sequencer);
/** @brief Handle a sequencer entry with a command of its own. The plain sequencer ignores it. */
void BattleSequencer::run_custom_command()
{
}

struct Battle2631D0Object3
{
    s32 unk00;
    s32 unk04;
    u8 unk08[1];
};

struct Battle2631D0Object2
{
    Battle2631D0Object3* unk00;
    Battle2631D0Object* unk04;
    u8 unk08[0xC];
    s32 unk14;
    u8 unk18[0x48];
    s32 unk64[1];
    u8 unk68[0x15C];
    s8 unk1c4[0x4];
};

struct Battle2631D0Object
{
    u8 unk00[0x2];
    u16 unk02;
    u8 unk04[0x18];
};

/**
 * @brief Count the set bits among the lowest nine.
 * @param flags Bits to count.
 * @return Number of set bits.
 */
static inline s32 count_flags(u16 flags)
{
    s32 bits = 0;

    for (s32 i = 0; i < 9; i++)
    {
        if (flags & 1)
        {
            bits++;
        }

        flags = flags >> 1;
    }

    return bits;
}

/**
 * @brief Give a sequencer its data and count the conditions of each entry.
 * @param self Sequencer to set up.
 * @param data Data that starts with the tag TSQf, or null.
 */
void set_sequencer_data(Battle2631D0Object2* self, Battle2631D0Object3* data)
{
    if (data == 0 || data->unk00 != 0x66515354)
    {
        return;
    }

    self->unk00 = data;
    s32 count = data->unk04;
    Battle2631D0Object* entry = (Battle2631D0Object*)data->unk08;
    self->unk04 = entry;

    for (s32 i = 0; i < count; i++)
    {
        s32 bits = count_flags(entry->unk02);
        self->unk64[i] = bits;

        if (bits == 1 && entry->unk02 & 1)
        {
            self->unk1c4[i] = 1;
        }
        else
        {
            self->unk1c4[i] = 0;
        }

        entry++;
    }

    self->unk14 = count;
}

// ASIDE BattleSequencer::~BattleSequencer()
class BattleActor;
struct BattleIndexedData;

struct BattleIndexedDataBlock;
struct BattlePartSet;
class BattlePlayerActor;

struct Battle243C70Object2;
struct Battle243C70Object3;
class Battle263530Object3;
class Battle263530Object7;
struct Battle263530Object8;
class Battle2639A0Object;
class Battle2639A0Object2;
class Battle2639A0Object3;
class Battle2639A0Object5;
struct Battle2645D0Object2;
struct Battle264740Object2;
struct Battle2647C0Object4;
struct Battle2647C0Object6;
struct Battle264A70Object3;
struct Battle264A70Object4;
struct Battle264A70Object7;
struct Battle270410Object;
struct Battle270480Object4;
struct Battle2705C0Object6;
class Battle270B40Object4;
class Battle270B40Object6;
struct Battle270F90Object2;
struct Battle2A2070Object3;
struct Battle2AE820Object4;
struct Battle2AF540Object3;
struct Battle380700Object;
struct Battle3808A0Object;
struct Battle3808A0Object3;
struct Battle380960Object;

extern ItemCreationAllocationRecord* D_1B6578;
extern Battle2AE820Object4 D_3DD140[];
extern u16 D_3DDC90[];
extern u8 D_3DDC78[];
extern s16 g_magic_file_ids[];

struct Battle263400Object4
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk20;
    u8 unk24[0x40];
    u8 unk124[0x1];
    u8 unk164[0x18F];
    s8 unk1f4;
    s8 unk1f5;
    s8 unk1f6;
    s8 unk1f7;
    s8 unk1f8;
    s8 unk1f9;
    s8 unk1fa;
    s8 unk1fb;
    s8 unk1fc;
};

struct Battle263400Object
{
    s32 unk00;
};

struct Battle263400Object2
{
    s32 unk00;
};

struct Battle263400Object3
{
    s16 unk00;
};

// ASIDE void clear_sequencer(Battle263400Object4* self)
void clear_sequencer(Battle263400Object4* self);
/**
 * @brief Construct an empty sequencer.
 * @param sequencer Sequencer to construct.
 * @return The sequencer.
 */
void* construct_battle_sequencer(void* sequencer)
{
    ((WrapperPointer200*)sequencer)->field200 = D_15EF20;
    clear_sequencer((Battle263400Object4*)sequencer);
    return sequencer;
}
