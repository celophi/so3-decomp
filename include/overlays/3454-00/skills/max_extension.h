#ifndef SO3_OVERLAYS_3454_00_SKILLS_MAX_EXTENSION_H
#define SO3_OVERLAYS_3454_00_SKILLS_MAX_EXTENSION_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_flight.h"

class Battle2E18D0Object4;
class BattleCliffActor;

/** Battle object with vtable D_161260 in main data. */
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

    s32 fire_node;
    float dust_timer;
    u8 unk518[0x8];
};

/**
 * @brief Stop Max Extension early and fade out its first effect.
 * @param self Actor to work on.
 */
void stop_cliff_max_extension(BattleCliffActor* self);

/**
 * @brief Run Cliff's Max Extension: an effect while he charges, then a shot that flies through its targets.
 * @param self Actor to work on.
 */
void update_cliff_max_extension(Battle2E18D0Object4* self);

#endif
