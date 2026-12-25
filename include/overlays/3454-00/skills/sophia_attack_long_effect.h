#ifndef SO3_OVERLAYS_3454_00_SKILLS_SOPHIA_ATTACK_LONG_EFFECT_H
#define SO3_OVERLAYS_3454_00_SKILLS_SOPHIA_ATTACK_LONG_EFFECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_flight.h"

class BattleEffect;

/** Battle object with vtable D_1616E0 in main data. */
class BattleSophiaPachinkoCharge : public BattleEffect
{
public:
    virtual ~BattleSophiaPachinkoCharge();

    virtual void update();

    s32 shot_data;
    s32 shot_model_entry;
    s32 shot_animation_entry;
    s32 shot_shape_entry;
    u8 shot_kind;
    u8 unk471[0xF];
};

/** Battle object with vtable D_161650 in main data. */
class BattleSophiaPachinkoShot : public BattleGeneralFlight
{
public:
    virtual ~BattleSophiaPachinkoShot();

    virtual void update();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    float ring_timer;
    u8 leaves_rings;
    u8 unk515[0xB];
};

#endif
