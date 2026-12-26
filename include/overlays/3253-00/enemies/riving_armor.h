#ifndef SO3_OVERLAYS_3253_00_ENEMIES_RIVING_ARMOR_H
#define SO3_OVERLAYS_3253_00_ENEMIES_RIVING_ARMOR_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

struct Battle35F3B0Object2;

/** Battle object with vtable D_164780 in main data. */
class BattleRivingArmorActor : public BattleEnemyActor
{
public:
    BattleRivingArmorActor();

    virtual ~BattleRivingArmorActor();

    virtual void update_skill_1();

    float impact_x;
    float impact_y;
    float impact_z;
    s32 unk2f9c;
    u8 unk2fa0[0x20];
};

/**
 * @brief Let the weapon hit the ground: make the attack, two sounds, a camera shake and dust.
 * @param self Enemy that acts.
 */
void start_riving_armor_impact(Battle35F3B0Object2* self);

#endif
