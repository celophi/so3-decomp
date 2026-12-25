#ifndef SO3_OVERLAYS_3454_00_ENEMIES_ENEMY_PEPPITA_H
#define SO3_OVERLAYS_3454_00_ENEMIES_ENEMY_PEPPITA_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class Battle2FC950Object3;
class Battle2FCD90Object2;
class BattleActor;
class BattleEffect;
class BattleEnemyPeppitaActor;
struct Battle2FC2D0Object3;
struct Battle2FC2D0Object5;

/** Battle object with vtable D_162520 in main data. */
class BattleEnemyPeppitaActor : public BattleEnemyActor
{
public:
    BattleEnemyPeppitaActor();

    virtual ~BattleEnemyPeppitaActor();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void record_damage_dealt(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_skill_4();

    BattleEffectHandle<BattleEffect> skill_effect;
    BattleEffectHandle<BattleEffect> unk2f9c;
    BattleEffectHandle<BattleEffect> unk2fa8;
    BattleEffectHandle<BattleEffect> unk2fb4;
    float lunge_time;
    u8 unk2fc4[0xC];
    s32 last_hit_actor;
    u8 has_hit_target;
    u8 has_hit;
    u8 unk2fd6[0xA];
};

/**
 * @brief Stop Dream Hammer: release the sequence and end the hammer effect.
 * @param self Enemy that acts.
 */
void stop_enemy_peppita_dream_hammer(BattleEnemyPeppitaActor* self);

/**
 * @brief Stop Faerie Friend: release the sequence and send the fairy away.
 * @param self Enemy that acts.
 */
void stop_enemy_peppita_faerie_friend(BattleEnemyPeppitaActor* self);

/**
 * @brief Hit an actor on the side that faces her and show the blast there.
 * @param self Enemy that acts.
 * @param target Actor to hit.
 * @param hit_point_out Receives the place of the hit. Null for the actors after the first, which also leaves the
 *                      sounds out.
 */
void hit_actor_with_instanto_blast(Battle2FC2D0Object3* self, BattleActor* target, Battle2FC2D0Object5* hit_point_out);

/**
 * @brief Run an attack for the far distance. When the target is not about to attack her she switches to the close
 *        attack instead.
 * @param self Enemy that acts.
 */
void update_enemy_peppita_far_attack(Battle2FC950Object3* self);

/**
 * @brief Run the light attack for the middle distance: turn to the target and dash at it for five ticks.
 * @param receiver Enemy that acts.
 */
void update_enemy_peppita_lunge_attack(void* receiver);

/**
 * @brief Run an attack for the close distance. When the target attacks in her direction she switches to the far attack
 *        and cannot be hit for a moment.
 * @param self Enemy that acts.
 */
void update_enemy_peppita_close_attack(Battle2FCD90Object2* self);

#endif
