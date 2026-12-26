#ifndef SO3_OVERLAYS_3454_00_SKILLS_HEAT_WHIP_H
#define SO3_OVERLAYS_3454_00_SKILLS_HEAT_WHIP_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"

class Battle2C4B60Object5;
class BattleRogerActor;

/** Battle object with vtable D_1602E0 in main data. */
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

    virtual void on_hit_actor();

    /**
     * @brief Hit an actor and add it to the list of the actors that get pulled later.
     * @param origin Position the hit comes from.
     * @param point Position of the contact.
     * @param hit_actor Actor that was hit.
     */
    void hit_actor_with_heat_whip(void* origin, void* point, void* hit_actor);

    void* whip_nodes;
    u8 unk464[0x10];
    s32 unk474;
    u8 pad478[0x28];
    s32 hit_actor_count;
    u8 unk4a4[0xC];
};

/**
 * @brief Update the ability that swings a whip of heat.
 * @param self Roger.
 */
void update_heat_whip_skill(Battle2C4B60Object5* self);

#endif
