#ifndef SO3_OVERLAYS_3454_00_EFFECTS_COUNTER_AURA_OBJECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_COUNTER_AURA_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_emitters.h"
#include "overlays/3454-00/battle_flight.h"

class BattleActor;

/** BattleTimedSparkEmitter with its own update, with vtable D_16F970. */
class BattleConfusionEffect : public BattleTimedSparkEmitter
{
public:
    BattleConfusionEffect()
    {
        actor = 0;
    }

    virtual ~BattleConfusionEffect()
    {
    }

    virtual void update();

    virtual void emit();

    virtual bool has_finished();

    s32 actor;
};

/** BattlePooledEffect with vtable D_16F8B0. */
class BattleCounterAuraAroundEffect : public BattlePooledEffect
{
public:
    BattleCounterAuraAroundEffect()
    {
        wave_time = 0;
        wave_count = 0;
    }

    virtual ~BattleCounterAuraAroundEffect();

    virtual void update();

    virtual s32 create();

    u8 unk28[0x8];
    FieldVec4A position;
    s32 unk40;
    s32 unk44;
    void* unk48;
    s32 unk4c;
    u8 unk50[0x8];
    float wave_time;
    s32 wave_count;
};

/** Battle object with vtable D_16F8E0 in main data. */
class BattleCounterAura : public BattleGeneralFlight
{
public:
    BattleCounterAura()
    {
        skipped_actor = 0;
    }

    virtual ~BattleCounterAura();

    virtual void update();

    virtual void on_hit_actor();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    virtual void on_no_hit();

    s32 skipped_actor;
    void* unk514;
    s32 unk518;
    s32 unk51c;
    s32 unk520;
    s32 unk524;
    u8 unk528;
    u8 unk529[0x7];
};

/**
 * @brief Start the stars that circle over the head of a confused actor.
 *
 * The number and the size of the stars depend on the size of the actor.
 *
 * @param effect Confusion effect.
 * @param actor Confused actor.
 * @return One if the effect was started.
 */
s32 start_confusion_effect(void* effect, BattleActor* actor);

#endif
