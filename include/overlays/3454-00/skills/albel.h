#ifndef SO3_OVERLAYS_3454_00_SKILLS_ALBEL_H
#define SO3_OVERLAYS_3454_00_SKILLS_ALBEL_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

class Battle2E49D0Object2;
class Battle2E4ED0Object;
struct Battle2E5560Object;
class BattleGeneralAttack;

/** Battle object with vtable D_161350 in main data. */
class BattleAlbelActor : public BattlePlayerActor
{
public:
    virtual ~BattleAlbelActor();

    virtual void update();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void record_damage_dealt(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void update_attack();

    virtual void update_ability();

    BattleEffectHandle<BattleGeneralAttack> skill_effect;
    u8 unk2ecc[0x24];
    BattleEffectHandle<BattleGeneralAttack> attack_effect;
    s32 aura_wall;
    s16 aura_wall_slot;
    s16 aura_wall_pool;
    s32 aura_wall_serial;
    u8 unk2f08[0x8];
    FieldVec4A dash_velocity;
    FieldVec4A unk2f20;
    u8 has_hit_target;
    u8 unk2f31[0xF];
};

/**
 * @brief Run Albel's flying dash attack. The dash ends when he slows down, is blocked, or after a short time.
 * @param self Actor to work on.
 */
void update_albel_dash_attack(BattleAlbelActor* self);

/**
 * @brief Run Albel's attack that swings from side to side. It goes on until it hits, he stops getting further, or he has done it eight times.
 * @param self Actor to work on.
 * @return Whether the attack is over.
 */
u8 update_albel_zigzag_attack(BattleAlbelActor* self);

/**
 * @brief Let Albel step aside before his attack when the target attacks him, or use a high attack when the target is above him.
 * @param self Actor to work on.
 * @return Whether the attack was handled here.
 */
u8 update_albel_sidestep_attack(Battle2E49D0Object2* self);

/**
 * @brief Run Albel's attack that creates one effect and can go on with a second step.
 * @param self Actor to work on.
 * @return Whether the attack was handled here.
 */
u8 update_albel_two_step_attack(BattleAlbelActor* self);

/**
 * @brief Run Albel's attack that goes on while the player presses the button and has fury left.
 * @param self Actor to work on.
 * @return Whether the attack is over.
 */
u8 update_albel_repeated_attack(Battle2E4ED0Object* self);

void* construct_albel_actor(Battle2E5560Object* self);

#endif
