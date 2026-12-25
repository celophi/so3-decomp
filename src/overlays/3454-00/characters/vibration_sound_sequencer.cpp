#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/system/battle_app.h"

class BattleActor;
struct ResidentSoundEmitter;

class BattleEnemyActor;

class Battle262800Object4;
class Battle262980Object2;
struct Battle262B00Object2;
struct Battle262B00Object3;
struct Battle262B00Object7;
struct Battle2631D0Object;

extern u8 D_15ECE0[];

void func_00110340(s32 value0, s32 value1, s32 value2, s32 value3);

void func_001103E0(s32 value0, s32 value1, s32 value2, s32 value3);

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

void* func_00100AC0(s32 value0, s32 value1);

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
        self->unk00 = (s32)D_15ECE0;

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
            self->unk00 = (s32)D_15BE60;
            lib_object_detach_owner(self);

            if (self != 0)
            {
                self->unk00 = (s32)D_15BE50;

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BE40;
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

    self->unk00 = (s32)D_15BE40;

    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15ECE0;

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
    s32 unk18;
    s32 unk1c;
    float unk20;
    s32 unk24[16];
    s32 unk64[48];
    float unk124[16];
    s16 unk164[48];
    u8 unk1c4[48];
    u8 unk1f4[12];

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
    u8 unk00[0x24];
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

/**
 * @brief Advance a sequencer and run the entries whose conditions are met.
 *
 * An entry waits for its time, for one of eight signals, or for several of these together. Each entry runs once.
 * Entries start or stop pad vibration, play voices, start, fade or stop sounds, or go to the virtual handler for
 * other commands.
 *
 * @param sequencer Sequencer to advance.
 */
void update_sequencer(void* sequencer)
{
    s32 unused_state;
    Battle262B00Object5* self = (Battle262B00Object5*)sequencer;

    if (self->unk00[0].unk00 == 0 || g_battle->status->phase >= 9)
    {
        return;
    }

    Battle262B00Object2* entries = self->unk04;
    float frame_step = g_battle->frame_step;

    for (s32 k = 0; k < 0x10; k++)
    {
        float fade_time = self->unk124[k];

        if (!(fade_time <= 0.0f))
        {
            self->unk124[k] = fade_time - frame_step;

            if (self->unk124[k] <= 0.0f)
            {
                s32 fading_sound = self->unk24[k];

                if (fading_sound != -1)
                {
                    func_00110920(D_1B65F8, fading_sound, 0);
                    self->unk24[k] = -1;
                }
            }
        }
    }

    self->unk20 += frame_step;
    s32 entry_count = self->unk14;

    for (s32 j = 0; j < entry_count; j++)
    {
        Battle262B00Object9* entry = &entries->unk00[j];

        if (self->unk164[j] == 0)
        {
            u16 flags = entry->unk02;
            s32 count = 0;

            if (flags & 1 && (s32)self->unk20 >= entry->unk00)
            {
                count++;
            }

            if (self->unk1c4[j] == 0)
            {
                u8* states = self->unk1f4;
                s32 mask = (u16)(flags >> 1);

                for (s32 i = 0; i < 8; i++, states++)
                {
                    if ((u16)mask & 1 && *states != 0)
                    {
                        count++;
                    }

                    mask = (u16)((u16)mask >> 1);
                }
            }

            if (count >= self->unk64[j])
            {
                s32 command = entry->unk05;
                s32 option = command & 0xF;

                switch (command & 240)
                {
                case 0:
                    Battle262B00Object3* vibration_actor = self->unk08;
                    s32 pad_index = 0;

                    if (vibration_actor != 0)
                    {
                        s32 controller = vibration_actor->unk553;

                        if (controller == 0)
                        {
                            pad_index = 0;
                        }
                        else if (controller == 1)
                        {
                            pad_index = 1;
                        }
                    }

                    if (entry->unk14 > 0 || entry->unk15 > 0)
                    {
                        self->unk1c = pad_index;
                        self->unk18 = start_pad_motor_fade(g_battle->pads, self->unk1c, 1, entry->unk14, entry->unk15, entry->unk12);
                    }

                    if (entry->unk0f > 0)
                    {
                        self->unk1c = pad_index;
                        self->unk18 = start_pad_motor_fade(g_battle->pads, self->unk1c, 0, entry->unk0f, 0, entry->unk10);
                    }

                    break;
                case 0x10:
                    if (self->unk18 >= 0)
                    {
                        s32 active_pad = self->unk1c;

                        if (active_pad >= 0)
                        {
                            start_pad_motor_fade(g_battle->pads, active_pad, 1, 0, 0, 0);
                            start_pad_motor_fade(g_battle->pads, active_pad, 0, 0, 0, 0);
                        }
                    }

                    break;
                case 0x20:
                    Battle262B00Object3* voice_actor = self->unk08;

                    if (voice_actor != 0)
                    {
                        switch (option)
                        {
                        case 0:
                            play_voice_set_line((BattleActor*)voice_actor, entry->unk06, 1);
                            break;
                        case 1:
                            play_attack_voice((BattleActor*)voice_actor, 1);
                            break;
                        case 2:
                            play_attack_voice((BattleActor*)voice_actor, 0);
                            break;
                        case 3:
                            u16 voice = entry->unk06;

                            if (voice != 0)
                            {
                                battle_enemy_play_voice((BattleEnemyActor*)voice_actor, voice + 0x1589);
                            }

                            break;
                        }
                    }
                    else if (option == 3)
                    {
                        u16 voice_number = entry->unk06;

                        if (voice_number != 0)
                        {
                            s32 voice_emitter = self->unk0c;

                            if (voice_emitter != 0 && ((Battle262B00Object7*)g_battle->settings)->unk24_bits.bit4 != 0)
                            {
                                func_00111C50(D_1B65F8, voice_number + 0x1589, (void*)voice_emitter, 0, 0x7F, 0);
                            }
                        }
                    }

                    break;
                case 0x30:
                    s32 previous_sound = self->unk24[entry->unk0e];

                    if (previous_sound != -1 && func_00110C10(D_1B65F8, previous_sound) == 0)
                    {
                        self->unk24[entry->unk0e] = -1;
                    }

                    if (self->unk24[entry->unk0e] == -1)
                    {
                        s32 own_emitter = self->unk0c;
                        s32 emitter_address = 0;

                        if (own_emitter != 0)
                        {
                            emitter_address = own_emitter;
                        }
                        else
                        {
                            Battle262B00Object3* emitter_actor = self->unk08;

                            if (emitter_actor != 0)
                            {
                                emitter_address = emitter_actor->unk58;
                            }
                        }

                        if (emitter_address != 0)
                        {
                            self->unk24[entry->unk0e] = play_emitter_sound((ResidentSoundEmitter*)emitter_address, entry->unk06, entry->unk0c, entry->unk0a);
                        }
                        else
                        {
                            self->unk24[entry->unk0e] = func_00112400(D_1B65F8, entry->unk06, 0, 0, entry->unk0c, 0x40, entry->unk0a);
                        }
                    }

                    break;
                case 0x40:
                    s32 handle_base = (s32)self + entry->unk0e * 4;
                    Battle262B00Object4* sound_handle = (Battle262B00Object4*)(handle_base + 0x24);
                    s32 playing_sound = sound_handle->unk00;

                    if (playing_sound != -1 && func_00110920(D_1B65F8, playing_sound, 0) != 0)
                    {
                        sound_handle->unk00 = -1;
                    }

                    break;
                case 80:
                    for (s32 m = 0; m < 0x10; m++)
                    {
                        s32 stopped_sound = self->unk24[m];

                        if (stopped_sound != -1)
                        {
                            func_00110920(D_1B65F8, stopped_sound, 0);
                            self->unk24[m] = -1;
                        }
                    }

                    break;
                case 0x60:
                    s32 changed_sound = self->unk24[entry->unk0e];

                    if (changed_sound != -1 && func_00110C10(D_1B65F8, changed_sound) == 0)
                    {
                        changed_sound = -1;
                        self->unk24[entry->unk0e] = -1;
                    }

                    if (changed_sound != -1)
                    {
                        if (option == 0)
                        {
                            option = 7;
                        }

                        if (option & 1)
                        {
                            func_00110520(D_1B65F8, changed_sound, entry->unk0c, entry->unk08, 0);

                            if (entry->unk0c <= 0)
                            {
                                self->unk124[entry->unk0e] = entry->unk08;
                            }
                        }

                        if (option & 2)
                        {
                            func_001103E0(D_1B65F8, changed_sound, entry->unk0a, entry->unk08);
                        }

                        if (option & 4)
                        {
                            func_00110340(D_1B65F8, changed_sound, entry->unk0d, entry->unk08);
                        }
                    }

                    break;
                case 0x70:
                    self->func_slot08((s32)entry, option);
                    break;
                }

                self->unk164[j] = 1;
            }
        }
    }
}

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
    u8 unk18[0x4C];
    s32 unk64[1];
    u8 unk68[0x15C];
    s8 unk1c4[1];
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

/** @brief Stop the sounds and the pad vibration it started, and delete its emitter if it owns one. */
BattleSequencer::~BattleSequencer()
{
    for (s32 i = 0; i < 16; i++)
    {
        s32 sound = sounds[i];

        if (sound != -1)
        {
            resident_sound_stop((ResidentSound*)D_1B65F8, sound, 0);
            sounds[i] = -1;
        }
    }

    s32 index = pad_index;

    if (index >= 0 && vibration_id == (s32)g_battle->pads->pads[index].vibration_id)
    {
        start_pad_motor_fade(g_battle->get_pads(), index, 1, 0, 0, 0);
        start_pad_motor_fade(g_battle->pads, index, 0, 0, 0, 0);
    }

    if (owns_transform != 0 && transform != 0)
    {
        transform->destroy();
        transform = 0;
    }
}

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

extern ItemCreationAllocationRecord* D_1B64F8;
extern Battle2AE820Object4 D_3DCA90[];
extern u16 D_3DD620[];
extern u8 D_3DD638[];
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
    s32 unk1c;
    s32 unk20;
    u8 unk24[256];
    u8 unk124[64];
    u8 unk164[144];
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

/**
 * @brief Clear a sequencer so that it plays nothing.
 * @param self Sequencer to clear.
 */
void clear_sequencer(Battle263400Object4* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    Battle263400Object* sound_handle = (Battle263400Object*)self->unk24;
    self->unk08 = 0;
    Battle263400Object2* fade_time = (Battle263400Object2*)self->unk124;
    self->unk0c = 0;
    self->unk10 = -1;
    self->unk14 = 0;
    self->unk18 = -1;
    self->unk1c = -1;
    self->unk20 = 0;

    for (s32 j = 0; j < 0x10; j++)
    {
        sound_handle->unk00 = -1;
        fade_time->unk00 = 0;
        sound_handle++;
        fade_time++;
    }

    Battle263400Object3* is_done = (Battle263400Object3*)self->unk164;

    for (s32 i = 0; i < 0x30; i++)
    {
        is_done->unk00 = 0;
        is_done++;
    }

    self->unk1f4 = 0;
    self->unk1f5 = 0;
    self->unk1f6 = 0;
    self->unk1f7 = 0;
    self->unk1f8 = 0;
    self->unk1f9 = 0;
    self->unk1fa = 0;
    self->unk1fb = 0;
    self->unk1fc = 0;
}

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
