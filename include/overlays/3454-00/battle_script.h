#ifndef SO3_OVERLAYS_3454_00_BATTLE_SCRIPT_H
#define SO3_OVERLAYS_3454_00_BATTLE_SCRIPT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_sequencer.h"

class BattleActor;
class BattleEffect;
struct BattleIndexedData;

/** Effect started by a script, with the place where it was registered. */
struct BattleMagicScriptEffect
{
    BattleEffect* effect;
    s16 slot;
    s16 pool;
};

/** Script whose commands are the member functions listed in D_3E6720; update_magic_script runs the one at unkd5. */
class BattleMagicScript
{
public:
    BattleIndexedData* unk00;
    BattleActor* unk04;
    BattleActor* unk08;
    u8 unk0c[0x8];
    u8 step;
    u8 step_count;
    u8 shot_total;
    u8 chain_bonus[0x1];
    float timer;
    float second_timer;
    float step_delay;
    u8 shot_interval[0x24];
    BattleSequencer* sequencer;
    s32 file;
    s32 file_index;
    BattleActor* caster;
    BattleModelObject* targets[29];
    s32 target_count;
    u8 unkd0[0x4];
    u8 voice_state;
    u8 spell;
    union
    {
        u8 unkd6;
        BattleFlagBits unkd6_bits;
    };
    u8 unkd7[0x1];
    BattleIndexedData data;
    BattleMagicScriptEffect effects[12];
};

#endif
