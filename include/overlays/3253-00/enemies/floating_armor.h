#ifndef SO3_OVERLAYS_3253_00_ENEMIES_FLOATING_ARMOR_H
#define SO3_OVERLAYS_3253_00_ENEMIES_FLOATING_ARMOR_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

struct Battle33CFB0Object;
struct Battle33CFB0Object2;

/** Battle object with vtable D_160A70 in main data. */
class BattleFloatingArmorActor : public BattleEnemyActor
{
public:
    BattleFloatingArmorActor();

    virtual ~BattleFloatingArmorActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 new_state, u8 previous_state);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_special_attack_1();

    s32 variant;
    u8 unk2f94[0xC];
};

/**
 * @brief Raise dust and shake the camera where something hits the ground.
 * @param self Enemy.
 * @param position Place of the hit.
 * @param makes_waves Nonzero to add ring waves.
 * @param dust_size Size of the dust.
 */
void create_ground_slam(Battle33CFB0Object* self, Battle33CFB0Object2* position, s32 makes_waves, float dust_size);

#endif
