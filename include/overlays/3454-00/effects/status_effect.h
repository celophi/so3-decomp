#ifndef SO3_OVERLAYS_3454_00_EFFECTS_STATUS_EFFECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_STATUS_EFFECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_root_particle.h"
#include "overlays/3454-00/effects/breath_object.h"
#include "overlays/3454-00/battle_emitters.h"

class Battle3BBBB0Object;
class Battle3BCE80Object5;
class BattleActor;
struct Battle3BADF0Object3;
class BattleActor;
class BattlePoisonEffect;
class BattleActor;
struct Battle3BC1D0Object7;
struct Battle3BC5C0Object4;
class FieldVec4A;

class BattleGroundDust;
class FieldVec4A;
struct Battle3BC680Object3;
class Battle3BCA60Object;

/** Stars that circle the head of a stunned actor, with vtable D_16FAD0 in main data. */
class BattleStunEffect : public BattlePooledEffect
{
public:
    virtual ~BattleStunEffect();

    /** Keep the stars over the head of the stunned actor, and release the effect after they are gone. */
    virtual void update();

    /** Start the stars that circle over the head of a stunned actor. */
    virtual s32 create();

    Battle3BC680Object3* unk28;
    Battle3BCA60Object* unk2c;
    u8 unk30;
};

/** BattleBreathObject with vtable D_16F9C0 in main data. */
class BattleFreezeEffect : public BattleBreathObject
{
public:
    virtual ~BattleFreezeEffect()
    {
    }

    virtual void update();
};

/** Battle object with vtable D_16FA10 in main data. */
class BattlePoisonEffect : public BattleRootParticle
{
public:
    BattlePoisonEffect()
    {
        emission_time = 0;
        is_ending = 0;
    }

    virtual ~BattlePoisonEffect();

    virtual void update();

    /**
     * @brief Start the bubbles on a poisoned actor, scaled to the size of the actor.
     * @param actor Poisoned actor.
     * @return One if the effect was started.
     */
    s32 start_poison_effect(BattleActor* actor);

    BattleActor* actor;
    float emission_interval;
    float emission_time;
    float particle_scale;
    u8 is_ending;
    u8 unk251[0xF];
};

/** Battle object with vtable D_16FA70 in main data. */
class BattleParalysisEffect : public BattleRootParticle
{
public:
    BattleParalysisEffect()
    {
        is_ending = 0;
    }

    virtual ~BattleParalysisEffect();

    virtual void update();

    Battle3BC1D0Object7* actor;
    float emission_rate;
    float emission_count;
    u8 is_ending;
    u8 unk24d[0x3];
};

/** Battle object with vtable D_16FB00 in main data. */
class BattleGroundDust : public BattleRootParticle
{
public:
    BattleGroundDust()
    {
        bursts = 0;
    }

    virtual ~BattleGroundDust();

    virtual void update();

    /**
     * @brief Load the dust that is raised from the ground and set its color.
     * @param color Color of the dust.
     * @return Always one.
     */
    s32 start_ground_dust(FieldVec4A* color);

    /**
     * @brief Queue a burst of dust around a position.
     * @param position Center of the burst.
     * @param size Zero for a large burst, one for a medium one, two for a small one.
     * @param radius Radius of the burst.
     */
    void add_burst(const FieldVec4A* position, u8 size, float radius);

    Battle3BCE80Object5* bursts;
    u8 unk244[0xC];
};

void shatter_freeze_effect(Battle3BADF0Object3* self);

/**
 * @brief Start the ice that grows on a frozen actor.
 *
 * The amount and the size of the ice depend on the size of the actor.
 *
 * @param self Freeze effect.
 * @param actor Frozen actor.
 * @return Whether the effect was started.
 */
bool start_freeze_effect(Battle3BBBB0Object* self, BattleActor* actor);

/**
 * @brief Start the sparks on a paralyzed actor, scaled to the size of the actor.
 * @param effect Paralysis effect.
 * @param actor Paralyzed actor.
 * @return One if the effect was started.
 */
s32 start_paralysis_effect(void* effect, void* actor);

/**
 * @brief Let the stars of a stun fly apart and fade.
 * @param self Stun effect.
 */
void end_stun_effect(Battle3BC5C0Object4* self);

#endif
