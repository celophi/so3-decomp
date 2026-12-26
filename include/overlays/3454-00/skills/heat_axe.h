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

    /**
     * @brief Create the explosion where the axe strikes the ground.
     * @param position Position of the explosion.
     */
    void create_heat_axe_explosion(void* position);

    /**
     * @brief Load the effect and find the point of the axe that hits.
     * @param model_data Model file.
     * @param animation_data Animation file, or zero.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Nonzero to free the shape file with the effect.
     * @return Whether loading worked.
     */
    s32 load_heat_axe(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);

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

#endif
