#ifndef SO3_OVERLAYS_3454_00_SKILLS_ADRAY_CHAOS_TIDE_H
#define SO3_OVERLAYS_3454_00_SKILLS_ADRAY_CHAOS_TIDE_H

#include "types.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"

struct Battle2DEF80Object;
class Battle2F3190Object5;
class BattleAdrayActor;
class FieldVec4A;

/** Battle object with vtable D_161C50 in main data. */
class BattleChaosTideEffect : public BattleEffect
{
public:
    BattleChaosTideEffect()
    {
        scroll_phases[0] = 1.0f;
        scroll_phases[1] = 1.0f;
        scroll_phases[2] = 1.0f;
    }

    virtual ~BattleChaosTideEffect();

    virtual void update();

    virtual void on_model_created();

    Battle2DEF80Object* wave;
    Battle2DEF80Object* second_wave;
    float scroll_phases[3];
    u8 unk474[0xC];
};

/**
 * @brief End the rush of Chaos Tide: set the last push, let the motion go on and release the wave.
 * @param self Actor to work on.
 * @param speed Speed of the last push. Zero stops him.
 */
void end_adray_chaos_tide_rush(BattleAdrayActor* self, float speed);

/**
 * @brief Hit every opponent near a point with Chaos Tide. The rare version is stronger.
 * @param self Actor to work on.
 * @param point Position in front of the actor.
 * @return Whether an actor was hit, or the battle is already over.
 */
u8 hit_actors_with_adray_chaos_tide(BattleAdrayActor* self, FieldVec4A* point);

/**
 * @brief Run Adray's Chaos Tide. He rushes forward until he hits, is blocked or the time runs out. In one of sixteen cases it is a stronger version.
 * @param self Actor to work on.
 */
void update_adray_chaos_tide(Battle2F3190Object5* self);

#endif
