#ifndef SO3_OVERLAYS_3454_00_ENEMIES_TARANTULA_H
#define SO3_OVERLAYS_3454_00_ENEMIES_TARANTULA_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleBreathObject;
struct Battle350760Object4;

/** Battle object with vtable D_168EF0 in main data. */
class BattleTarantulaActor : public BattleEnemyActor
{
public:
    BattleTarantulaActor();

    virtual ~BattleTarantulaActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_special_attack_1();

    BattleBreathObject* breath;
    s32 variant;
    u8 unk2f98[0x8];
};

/**
 * @brief Shoot one shot out of the tarantula, turned by an angle from where it faces, with a tail line.
 * @param self Enemy that acts.
 * @param angle Angle to turn by.
 * @param unused Unused.
 */
void shoot_tarantula_thread(Battle350760Object4* self, float angle, s16 unused);

#endif
