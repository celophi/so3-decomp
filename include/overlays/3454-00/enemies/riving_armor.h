#ifndef SO3_OVERLAYS_3454_00_ENEMIES_RIVING_ARMOR_H
#define SO3_OVERLAYS_3454_00_ENEMIES_RIVING_ARMOR_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleRivingArmorActor;
/** Battle object with vtable D_16A8C0 in main data. */
class BattleRivingArmorActor : public BattleEnemyActor
{
public:
    BattleRivingArmorActor();

    virtual ~BattleRivingArmorActor();

    virtual void update_skill_1();

    /** @brief Let the weapon hit the ground: make the attack, two sounds, a camera shake and dust. */
    void start_riving_armor_impact();

    float impact_x;
    float impact_y;
    float impact_z;
    float unk2f9c;
    u8 unk2fa0[0x20];
};

#endif
