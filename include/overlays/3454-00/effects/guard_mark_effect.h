#ifndef SO3_OVERLAYS_3454_00_EFFECTS_GUARD_MARK_EFFECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_GUARD_MARK_EFFECT_H

#include "types.h"
#include "overlays/3454-00/battle_emitters.h"

struct Battle3AA510Object2;
class BattleActor;

struct Battle3A9940Object;
class Battle3AA370Object;
class Battle3AA370Object2;

/** Mark in front of an actor who guards, with vtable D_16EDF0 in main data. */
class BattleGuardMark : public BattlePooledEffect
{
public:
    BattleGuardMark(BattleActor* target, s32 hit_point);

    virtual ~BattleGuardMark();

    /** Update a guard mark: send three waves shortly after each other, let the light fade, and end once the sparks are gone. */
    virtual void update();

    /** Create the waves, the sparks and the light of a guard mark. */
    virtual s32 create();

    u8 unk28[0x8];
    FieldVec4A position;
    FieldVec4A direction;
    Battle3A9940Object* unk50;
    Battle3AA370Object* unk54;
    Battle3AA370Object2* unk58;
    float unk5c;
    s32 unk60;
    s32 sound;
    s32 hp_damage;
    s32 mp_damage;
};

#endif
