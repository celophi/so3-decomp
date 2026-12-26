#ifndef SO3_OVERLAYS_3454_00_EFFECTS_MAGIC_CHARGE_EFFECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_MAGIC_CHARGE_EFFECT_H

#include "types.h"
#include "overlays/3454-00/battle_emitters.h"

struct Battle3A1B60Object2;
struct Battle3A1C20Object2;
struct Battle3A3460Object2;
class BattleActor;

class Battle3A1D70Object4;
class Battle3A1D70Object5;
class Battle3A1D70Object6;
class Battle3A1D70Object8;
class Battle3A3200Object;
class Battle3A3200Object6;
class Battle3A3460Object;

/** Particles around an actor who charges a spell, with vtable D_16E9D0 in main data. */
class BattleMagicCharge : public BattlePooledEffect
{
public:
    BattleMagicCharge(BattleActor* actor);

    virtual ~BattleMagicCharge();

    /** Update the ball of light that grows while a spell is cast. It appears, grows, follows the hand of the caster, and at the end bursts into sparks while */
    virtual void update();

    /** Create the parts of a magic charge: sparks that fly inward, a sphere, a glow, two spinning rings and a light. The colors differ between the two sides. */
    virtual s32 create();

    BattleActor* unk28;
    Battle3A1D70Object4* unk2c;
    Battle3A3460Object* unk30;
    Battle3A1D70Object6* unk34;
    Battle3A1D70Object5* unk38;
    Battle3A1D70Object8* unk3c[2];
    Battle3A3200Object* unk44;
    Battle3A3200Object6* unk48;
    s32 unk4c;
    float unk50;
    float unk54;
    float unk58;
    float unk5c;
    s32 unk60;
    u8 unk64;
    s8 unk65;
    s8 unk66;
    s8 unk67;
};

void release_magic_charge(Battle3A1C20Object2* self);

/**
 * @brief End the magic charge effect.
 * @param self Charge effect to work on.
 */
void end_magic_charge(Battle3A1B60Object2* self);

#endif
