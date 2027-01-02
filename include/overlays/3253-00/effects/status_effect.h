#ifndef SO3_OVERLAYS_3253_00_EFFECTS_STATUS_EFFECT_H
#define SO3_OVERLAYS_3253_00_EFFECTS_STATUS_EFFECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_root_particle.h"
#include "overlays/3253-00/effects/breath_object.h"

class Battle3BBBB0Object;
class Battle3BCE80Object5;
class BattleActor;
struct Battle3BADF0Object3;
struct Battle3BBDC0Object6;
struct Battle3BBF90Object4;
struct Battle3BBF90Object5;
struct Battle3BC1D0Object7;
struct Battle3BC5C0Object4;
class FieldVec4A;

struct Battle3BD070Object2;
class FieldVec4A;
/** BattleBreathObject with vtable D_169750 in main data. */
class BattleFreezeEffect : public BattleBreathObject
{
public:
    virtual ~BattleFreezeEffect()
    {
    }

    virtual void update();
};

/** Battle object with vtable D_1697A0 in main data. */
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

    Battle3BBDC0Object6* actor;
    float emission_interval;
    float emission_time;
    float particle_scale;
    u8 is_ending;
    u8 unk251[0xF];
};

/** Battle object with vtable D_169800 in main data. */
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

/** Battle object with vtable D_169890 in main data. */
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
 * @brief Start the bubbles on a poisoned actor, scaled to the size of the actor.
 * @param self Poison effect.
 * @param actor Poisoned actor.
 * @return One if the effect was started.
 */
s32 start_poison_effect(Battle3BBF90Object4* self, Battle3BBF90Object5* actor);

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

/**
 * @brief Load the dust that is raised from the ground and set its color.
 * @param self Ground dust.
 * @param color Color of the dust.
 * @return Always one.
 */
s32 start_ground_dust(Battle3BD070Object2* self, FieldVec4A* color);

#endif
