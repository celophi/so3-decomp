#ifndef SO3_OVERLAYS_3454_00_SKILLS_BURST_TACKLE_H
#define SO3_OVERLAYS_3454_00_SKILLS_BURST_TACKLE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

struct Battle2DF130Object4;
struct Battle2DF310Object7;
class Battle2DF7D0Object4;
class BattleCliffActor;
class BattleEffect;
class FieldVec4A;

/** Battle object with vtable D_161190 in main data. */
class BattleBurstTackleEffect : public BattleEffect
{
public:
    virtual ~BattleBurstTackleEffect();

    virtual void update();

    virtual void on_model_created();

    void* wave;
    void* second_wave;
    u8 scroll_times[0x8];
    float second_scroll_time;
    u8 unk474[0xC];
};

/**
 * @brief Create a short burst of particles at a position.
 * @param self Actor that asks for it. Not used.
 * @param position Position of the burst.
 */
void create_tackle_burst(void* self, Battle2DF130Object4* position);

/**
 * @brief End the rush of Burst Tackle: play the last part of the motion and show a ring where it hit.
 * @param self Actor to work on.
 */
void end_cliff_burst_tackle(Battle2DF310Object7* self);

/**
 * @brief Hit every opponent near a point with Burst Tackle.
 * @param self Actor to work on.
 * @param point Position in front of the actor.
 * @return Whether an actor was hit, or the battle is already over.
 */
u8 hit_actors_with_cliff_burst_tackle(BattleCliffActor* self, FieldVec4A* point);

/**
 * @brief Run Cliff's Burst Tackle. He rushes at the target, turning toward it, until he hits, is blocked or the time runs out.
 * @param self Actor to work on.
 */
void update_cliff_burst_tackle(Battle2DF7D0Object4* self);

#endif
