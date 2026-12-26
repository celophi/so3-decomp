#ifndef SO3_OVERLAYS_3454_00_ENEMIES_ENEMY_PEPPITA_H
#define SO3_OVERLAYS_3454_00_ENEMIES_ENEMY_PEPPITA_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleEnemyPeppitaActor;
class BattleActor;
class BattleEffect;
class BattleEnemyPeppitaActor;
class BattleEnemyPeppitaActor;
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

    /** @brief Stop Dream Hammer: release the sequence and end the hammer effect. */
    void stop_enemy_peppita_dream_hammer();

    /** @brief Stop Faerie Friend: release the sequence and send the fairy away. */
    void stop_enemy_peppita_faerie_friend();

    /**
     * @brief Run an attack for the close distance. When the target attacks in her direction she switches to the far attack
     *        and cannot be hit for a moment.
     */
    void update_enemy_peppita_close_attack();

    /**
     * @brief Run an attack for the far distance. When the target is not about to attack her she switches to the close
     *        attack instead.
     */
    void update_enemy_peppita_far_attack();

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
 * @brief Hit an actor on the side that faces her and show the blast there.
 * @param self Enemy that acts.
 * @param target Actor to hit.
 * @param hit_point_out Receives the place of the hit. Null for the actors after the first, which also leaves the
 *                      sounds out.
 */
void hit_actor_with_instanto_blast(BattleEnemyPeppitaActor* self, BattleActor* target, Battle2FC2D0Object5* hit_point_out);

/**
 * @brief Run the light attack for the middle distance: turn to the target and dash at it for five ticks.
 * @param receiver Enemy that acts.
 */
void update_enemy_peppita_lunge_attack(void* receiver);

#endif
