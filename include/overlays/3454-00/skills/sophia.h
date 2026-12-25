#ifndef SO3_OVERLAYS_3454_00_SKILLS_SOPHIA_H
#define SO3_OVERLAYS_3454_00_SKILLS_SOPHIA_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

class Battle2E94A0Object4;
class BattleEffect;
class BattleGeneralAttack;

/** Battle object with vtable D_161530 in main data. */
class BattleSophiaActor : public BattlePlayerActor
{
public:
    BattleSophiaActor();

    virtual ~BattleSophiaActor();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_ability();

    BattleEffectHandle<BattleEffect> skill_effect[4];
    BattleEffectHandle<BattleGeneralAttack> attack_effect;
    BattleEffectHandle<BattleEffect> charge_effect;
    u8 unk2f08[0x8];
};

/**
 * @brief Run Sophia's cast of a spell that has no motion of its own. Her motion loops until the spell is finished.
 * @param self Actor to work on.
 */
void update_sophia_spell(BattleSophiaActor* self);

/**
 * @brief Run Sophia's dash attack. The dash effect is hidden until the next step.
 * @param self Actor to work on.
 */
void update_sophia_dash_attack(BattleSophiaActor* self);

/**
 * @brief Run Sophia's attack 6, which creates one attack at her position.
 * @param self Actor to work on.
 * TODO: My guess is that this is an attack at short range, because the attack starts at her own position.
 */
void func_002E92E0(BattleSophiaActor* self);

/**
 * @brief Run one of Sophia's three shots: create the charge, which fires by itself, and wait for the end of the motion.
 * @param self Actor to work on.
 */
void update_sophia_shot_attack(Battle2E94A0Object4* self);

/**
 * @brief Stop a spell early and end its effect.
 * @param self Actor to work on.
 * @param fades Nonzero to fade out the effect, zero to end it at once and stop its emitters.
 */
void stop_sophia_spell(BattleSophiaActor* self, u8 fades);

/**
 * @brief Run Sophia's cast of Laser Beams. Her motion loops until the spell is finished.
 * @param self Actor to work on.
 */
void update_sophia_laser_beams(BattleSophiaActor* self);

/**
 * @brief Run Sophia's cast of Lightning Blast: an effect while she prepares, then a turn to the target and the spell.
 * @param self Actor to work on.
 */
void update_sophia_lightning_blast(BattleSophiaActor* self);

/**
 * @brief Run Sophia's cast of Gremlins. The spell starts in the middle of the motion.
 * @param self Actor to work on.
 */
void update_sophia_gremlins(BattleSophiaActor* self);

#endif
