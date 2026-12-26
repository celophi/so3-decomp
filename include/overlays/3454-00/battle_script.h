#ifndef SO3_OVERLAYS_3454_00_BATTLE_SCRIPT_H
#define SO3_OVERLAYS_3454_00_BATTLE_SCRIPT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/lib/clip_region.h"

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

/** Plays the effect of a used item: the file with the item effects, the actor hit and the actor who used the item. */
class BattleItemEffectPlayer
{
public:
    BattleItemEffectPlayer()
    {
        data = 0;
#ifndef SO3_BATTLE_3253
        user = 0;
        target = 0;
#endif
    }

#ifndef SO3_BATTLE_3253
    ~BattleItemEffectPlayer();

#endif

    BattleIndexedData* data;
    BattleActor* target;
    BattleActor* user;
};

class BattleActor;
class BattleModelObject;
class BattleSequencer;

/** Runs the script of one spell, with vtable D_16BFF0 in main data. */
class BattleMagicScript : public LibListObject
{
public:
    BattleMagicScript();

    virtual ~BattleMagicScript();

    /** Update a spell: play the voice, run the handler of the spell and release the file and the sequence once it has ended. */
    virtual void update();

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
        struct
        {
            u8 is_running : 1;
            u8 is_caster_free : 1;
            u8 is_reserved : 1;
            u8 is_file_borrowed : 1;
            u8 is_finished : 1;
            u8 can_play_voice : 1;
            u8 is_chained : 1;
            u8 bit7 : 1;
        } state;
    };
    u8 unkd7[0x1];
    BattleIndexedData data;
    BattleMagicScriptEffect effects[64];
};

#endif
