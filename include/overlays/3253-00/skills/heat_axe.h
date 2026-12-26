#ifndef SO3_OVERLAYS_3253_00_SKILLS_HEAT_AXE_H
#define SO3_OVERLAYS_3253_00_SKILLS_HEAT_AXE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

class BattleActor;
class BattleRogerActor;
class LibColorModel;
class LibTransform;

/** Battle object with vtable D_15BA90 in main data. */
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

    BattleIndexedData* ability_record;
    BattleActor* holder;
    LibTransform* hit_node;
    LibColorModel* fading_shape;
    u8 has_struck;
    u8 is_canceled;
    u8 unk472[0xE];
};

/**
 * @brief Update Heat Axe: create its effect, then turn to the target and dash at it with a speed that depends on the distance.
 * @param self Roger.
 */
void update_heat_axe_skill(BattleRogerActor* self);

/**
 * @brief Create the explosion where the axe strikes the ground.
 * @param self Axe effect.
 * @param position Position of the explosion.
 */
void create_heat_axe_explosion(BattleHeatAxeEffect* self, const FieldVec4A* position);

/**
 * @brief Stop the ability. An axe that has not struck yet is hidden and fades out.
 * @param self Roger.
 */
void stop_heat_axe(BattleRogerActor* self);

#endif
