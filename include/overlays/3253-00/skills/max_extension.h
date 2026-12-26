#ifndef SO3_OVERLAYS_3253_00_SKILLS_MAX_EXTENSION_H
#define SO3_OVERLAYS_3253_00_SKILLS_MAX_EXTENSION_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_flight.h"

class BattleCliffActor;

/** Battle object with vtable D_15C850 in main data. */
class BattleMaxExtensionEffect : public BattleGeneralFlight
{
public:
    BattleMaxExtensionEffect()
    {
        dust_timer = 0;
    }

    virtual ~BattleMaxExtensionEffect();

    virtual void update();

    virtual void on_model_created();

    virtual void on_hit_actor();

    virtual void on_hit_object();

    virtual void on_hit_ground();

    /**
     * @brief Hit an actor and fly on.
     * @param origin Position the hit comes from.
     * @param point Position of the contact.
     * @param hit_actor Actor that was hit.
     */
    void hit_actor_with_max_extension(s32 origin, void* point, void* hit_actor);

    s32 fire_node;
    float dust_timer;
    u8 unk518[0x8];
};

#endif
