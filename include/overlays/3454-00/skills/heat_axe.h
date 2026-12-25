#ifndef SO3_OVERLAYS_3454_00_SKILLS_HEAT_AXE_H
#define SO3_OVERLAYS_3454_00_SKILLS_HEAT_AXE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

class Battle2C5D70Object4;
class BattleActor;
class BattleRogerActor;

/** Battle object with vtable D_160470 in main data. */
class BattleHeatAxeEffect : public BattleEffect
{
public:
    BattleHeatAxeEffect()
    {
        has_struck = 0;
        is_canceled = 0;
        hit_interval = 5.0f;
    }

    virtual ~BattleHeatAxeEffect();

    virtual void update();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    s32 ability_record;
    BattleActor* holder;
    void* hit_node;
    Battle2C5D70Object4* fading_shape;
    u8 has_struck;
    u8 is_canceled;
    u8 unk472[0xE];
};

/**
 * @brief Update Heat Axe: create its effect, then turn to the target and dash at it with a speed that depends on the distance.
 * @param actor Roger.
 */
void update_heat_axe_skill(void* actor);

/**
 * @brief Create the explosion where the axe strikes the ground.
 * @param self Axe effect.
 * @param position Position of the explosion.
 */
void create_heat_axe_explosion(BattleHeatAxeEffect* self, void* position);

/**
 * @brief Stop the ability. An axe that has not struck yet is hidden and fades out.
 * @param self Roger.
 */
void stop_heat_axe(BattleRogerActor* self);

#endif
