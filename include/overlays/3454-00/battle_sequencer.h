#ifndef SO3_OVERLAYS_3454_00_BATTLE_SEQUENCER_H
#define SO3_OVERLAYS_3454_00_BATTLE_SEQUENCER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"

class LibTransform;

/** Members of BattleSequencer in front of its vtable pointer. */
struct BattleSequencerData
{
    s32 data;
    s32 entries;
    s32 actor;
    LibTransform* transform;
    s32 slot;
    s32 entry_count;
    s32 vibration_id;
#ifndef SO3_BATTLE_3253
    s32 pad_index;
#endif
    s32 time;
    s32 sounds[16];
    s32 condition_counts[1];
    u8 unk68[0xBC];
    u8 fade_times[0x40];
    u8 is_entry_done[0x60];
    s8 unk1c4[1];
    u8 unk1c5[0x2F];
    s8 signal0;
    s8 signal1;
    s8 signal2;
    s8 signal3;
    s8 signal4;
    s8 signal5;
    s8 signal6;
    s8 signal7;
    u8 owns_transform;
    u8 unk1fd[0x3];
};

/** Object that battle_start_sequencer creates from an entry of an actor's data and registers, with vtable D_15EF20. */
class BattleSequencer : public BattleSequencerData
{
public:
    virtual void run_custom_command();

    virtual ~BattleSequencer();
};

#endif
