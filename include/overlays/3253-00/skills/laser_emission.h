#ifndef SO3_OVERLAYS_3253_00_SKILLS_LASER_EMISSION_H
#define SO3_OVERLAYS_3253_00_SKILLS_LASER_EMISSION_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

class BattleEffect;
class BattleMariaActor;

/** Battle object with vtable D_15C3E0 in main data. */
class BattleLaserEmissionEffect : public BattleEffect
{
public:
    BattleLaserEmissionEffect()
    {
        state = 0;
    }

    virtual ~BattleLaserEmissionEffect();

    virtual void update();

    virtual void on_model_created();

    virtual void fade_out();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    /**
     * @brief Hit an actor.
     * @param origin Point the hit comes from.
     * @param contact_point Point of contact.
     * @param actor Actor that was hit.
     */
    void hit_actor_with_laser_emission(void* origin, void* contact_point, void* actor);

    void* beam_start_node;
    void* beam_end_node;
    void* fade_nodes[3];
    u8 unk474[0xC];
};

#endif
