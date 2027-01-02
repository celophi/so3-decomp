#ifndef SO3_OVERLAYS_3253_00_SKILLS_LAST_DITCH_H
#define SO3_OVERLAYS_3253_00_SKILLS_LAST_DITCH_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"

class BattleRogerActor;

/** Battle object with vtable D_15B670 in main data. */
class BattleLastDitchEffect : public BattleGeneralAttack
{
public:
    BattleLastDitchEffect()
    {
        hit_actor = 0;
    }

    virtual ~BattleLastDitchEffect();

    virtual void update();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    /**
     * @brief Load the attack and set one more kind of target it can hit.
     * @param model_data Model file.
     * @param animation_data Animation file, or zero.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Nonzero to free the shape file with the effect.
     * @return Whether loading worked.
     */
    s32 load_last_ditch(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);

    FieldVec4A hit_position;
    BattleActor* hit_actor;
    u8 unk614[0xC];
};

#endif
