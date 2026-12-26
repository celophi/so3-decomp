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

    virtual void on_hit_actor();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    FieldVec4A hit_position;
    BattleActor* hit_actor;
    u8 unk614[0xC];
};

/**
 * @brief Check whether the actor that was hit is still in front of Roger and can be hit.
 * @param self Roger.
 * @param uses_body Nonzero to test in front of the body, 0 to test in front of the head.
 * @return Nonzero if it is still there.
 */
u8 is_last_ditch_target_held(BattleRogerActor* self, u8 uses_body);

/**
 * @brief Update the ability in which Roger throws himself at the target.
 *
 * After a hit he holds the target, keeps it from acting and throws it away at the end. After a miss he lands and slides through the dust.
 *
 * @param self Roger.
 */
void update_last_ditch_skill(BattleRogerActor* self);

#endif
