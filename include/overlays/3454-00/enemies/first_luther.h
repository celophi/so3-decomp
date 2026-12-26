#ifndef SO3_OVERLAYS_3454_00_ENEMIES_FIRST_LUTHER_H
#define SO3_OVERLAYS_3454_00_ENEMIES_FIRST_LUTHER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleGeneralAttack;

/** Battle object with vtable D_16ACB0 in main data. */
class BattleFirstLutherActor : public BattleEnemyActor
{
public:
    BattleFirstLutherActor();

    virtual ~BattleFirstLutherActor();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_special_attack_1();

    /**
     * @brief Run a normal attack: make the attack for the action. Attack 6 turns to the target once more before it hits.
     * @param unused Unused.
     */
    void update_first_luther_attack(s32 unused);

    BattleObjectRef<BattleGeneralAttack> attack;
    s32 attack_sound;
    u8 has_turned;
    u8 unk2fa5[0xB];
};

#endif
