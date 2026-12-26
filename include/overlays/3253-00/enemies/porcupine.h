#ifndef SO3_OVERLAYS_3253_00_ENEMIES_PORCUPINE_H
#define SO3_OVERLAYS_3253_00_ENEMIES_PORCUPINE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattlePorcupineActor;
class BattleEffect;

/** Battle object with vtable D_162B20 in main data. */
class BattlePorcupineActor : public BattleEnemyActor
{
public:
    BattlePorcupineActor();

    virtual ~BattlePorcupineActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    s32 variant;
    s32 is_needle_kind;
    s32 has_bounced;
    float roll_angle;
    BattleObjectRef<BattleEffect> effect;
    s32 roll_sound;
    u8 unk2fb4[0xC];
};

/**
 * @brief Shoot one needle upward from a random place on the porcupine's back.
 * @param self Enemy that acts.
 * @param unused Unused.
 */
void shoot_porcupine_needle(BattlePorcupineActor* self, s32 unused);

#endif
