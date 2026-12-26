#ifndef SO3_OVERLAYS_3253_00_ENEMIES_SHADOW_SAVANT_H
#define SO3_OVERLAYS_3253_00_ENEMIES_SHADOW_SAVANT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleGeneralAttack;
class BattleShadowSavantActor;
struct Battle321C90Object3;
struct Battle321C90Object4;
struct Battle321C90Object5;
struct Battle321C90Object6;
class BattleEffect;
class BattleGeneralFlight;
class BattleModelEffect;

/** Battle object with vtable D_15E540 in main data. */
class BattleShadowSavantActor : public BattleEnemyActor
{
public:
    BattleShadowSavantActor();

    virtual ~BattleShadowSavantActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_special_attack_1();

    s32 variant;
    float orbit_angle;
    float orbit_scale;
    BattleObjectRef<BattleGeneralAttack> orbit_attacks[3];
    float hit_delays[11];
    BattleObjectRef<BattleGeneralFlight> flight;
    BattleObjectRef<BattleEffect> model_effect;
    BattleObjectRef<BattleModelEffect> skill_effect;
    s32 sound_handle;
    u8 is_orbiting;
    u8 unk302d[0x3];
    s32 unk3030;
    u8 unk3034[0xC];
};

/**
 * @brief Create an effect from the enemy's records.
 * @param self Enemy.
 * @param files Record numbers of the model and the shape, and flags.
 * @param position Position, or null.
 * @param rotation Rotation, or null.
 * @param parent Model to follow, or zero.
 * @param handle Receives slot and serial of the effect, or null.
 * @param duration Life time in ticks. Zero and negative values select other end rules.
 * @return The effect, or null if it could not be made.
 */
void* create_shadow_savant_effect(BattleShadowSavantActor* self, Battle321C90Object3* files, Battle321C90Object4* position, Battle321C90Object5* rotation, s32 parent, Battle321C90Object6* handle, float duration);

/**
 * @brief Hit every opponent near the enemy.
 *
 * Each one can be hit again only after a delay.
 *
 * @param self Enemy.
 */
void hit_actors_near_shadow_savant(BattleShadowSavantActor* self);

#endif
