#ifndef SO3_OVERLAYS_3253_00_SKILLS_BEYOND_LURE_H
#define SO3_OVERLAYS_3253_00_SKILLS_BEYOND_LURE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_player_actor.h"

class BattlePeppitaActor;
class Battle2BADB0Object7;
class LibTransform;

class BattleActor;
class BattlePeppitaActor;

/** Battle object with vtable D_15B520 in main data. */
class BattleBeyondLureEffect : public BattleGeneralAttack
{
public:
    BattleBeyondLureEffect()
    {
        tip = 0;
        hit_actor = 0;
        is_ending = 0;
    }

    virtual ~BattleBeyondLureEffect();

    virtual void update();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    virtual void on_hit_object(const FieldVec4A* origin, const FieldVec4A* point);

    virtual void on_hit_ground(const FieldVec4A* origin, const FieldVec4A* point);

    /**
     * @brief Hit an actor with the cord and remember that it was caught.
     * @param origin Position the hit comes from.
     * @param point Position of the contact.
     * @param hit_actor Actor that was hit.
     */
    void hit_actor_with_beyond_lure(void* origin, void* point, void* hit_actor);

    LibTransform** tip;
    BattleActor* hit_actor;
    u8 is_ending;
    u8 unk609[0x7];
};

/**
 * @brief Put the cord back to its normal length and end the ability, without touching its effect.
 * @param self Peppita.
 *
 * TODO: My guess is that the value lowered by 800 is the size used to test whether the shape is visible.
 */
void reset_beyond_lure(BattlePeppitaActor* self);

/**
 * @brief Stop the ability: put the cord back to its normal length and end the hit effect.
 * @param self Peppita.
 *
 * TODO: My guess is that the value lowered by 800 is the size used to test whether the shape is visible.
 */
void stop_beyond_lure(Battle2BADB0Object7* self);

#endif
