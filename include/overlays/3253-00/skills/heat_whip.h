#ifndef SO3_OVERLAYS_3253_00_SKILLS_HEAT_WHIP_H
#define SO3_OVERLAYS_3253_00_SKILLS_HEAT_WHIP_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class BattleRogerActor;
class LibTransform;

/** Battle object with vtable D_15B910 in main data. */
class BattleHeatWhipEffect : public BattleEffect
{
public:
    BattleHeatWhipEffect()
    {
        state = 0;
    }

    virtual ~BattleHeatWhipEffect();

    virtual void update();

    virtual void on_model_created();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    /**
     * @brief Hit an actor and add it to the list of the actors that get pulled later.
     * @param origin Position the hit comes from.
     * @param point Position of the contact.
     * @param hit_actor Actor that was hit.
     */
    void hit_actor_with_heat_whip(void* origin, void* point, void* hit_actor);

    LibTransform* whip_nodes[5];
    BattleActor* hit_actors[11];
    s32 hit_actor_count;
    u8 unk4a4[0xC];
};

#endif
