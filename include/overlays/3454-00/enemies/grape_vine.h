#ifndef SO3_OVERLAYS_3454_00_ENEMIES_GRAPE_VINE_H
#define SO3_OVERLAYS_3454_00_ENEMIES_GRAPE_VINE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleEffect;
class BattleGeneralAttack;
class BattleGrapeVineActor;
struct Battle33FF70Object8;
struct Battle33FF70Object9;

/** Battle object with vtable D_166F60 in main data. */
class BattleGrapeVineActor : public BattleEnemyActor
{
public:
    BattleGrapeVineActor();

    virtual ~BattleGrapeVineActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_special_attack_1();

    s32 variant;
    BattleObjectRef<BattleGeneralAttack> root_attack;
    BattleObjectRef<BattleEffect> effect;
    u8 unk2fb4[0xC];
};

/**
 * @brief Lob a seed with a trail.
 * @param self Enemy.
 * @param position Start of the seed.
 * @param angles Direction as angles.
 * @param width Width of the seed.
 * TODO: My guess is that the lobbed object is a seed.
 */
void lob_grape_vine_seed(Battle33FF70Object8* self, Battle33FF70Object9* position, void* angles, float width);

/**
 * @brief Let an attack come out of the ground under the target.
 * @param self Enemy.
 * @param down_chance Chance to knock the target down, or -1 for the normal one.
 * @param forward_knockback Knockback along the ground.
 * @param up_knockback Knockback into the air.
 * TODO: My guess is that the attack shows a root.
 */
void create_grape_vine_root(BattleGrapeVineActor* self, s32 down_chance, float forward_knockback, float up_knockback);

#endif
