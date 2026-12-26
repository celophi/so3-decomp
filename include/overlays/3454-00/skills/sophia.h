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

    /**
     * @brief Clean up after a spell or attack that was interrupted, then do what every player character does on a state change.
     * @param new_state State that begins.
     * @param old_state State that ends.
     */
    void change_sophia_state(u8 new_state, s32 old_state);

    /**
     * @brief Run Sophia's attack 6, which creates one attack at her position.
     * TODO: My guess is that this is an attack at short range, because the attack starts at her own position.
     */
    void func_002E92E0();

    /**
     * @brief Stop a spell early and end its effect.
     * @param fades Nonzero to fade out the effect, zero to end it at once and stop its emitters.
     */
    void stop_sophia_spell(u8 fades);

    /** @brief Run Sophia's cast of Blood Scylla. The spell starts together with the motion. */
    void update_sophia_blood_scylla();

    /** @brief Run Sophia's dash attack. The dash effect is hidden until the next step. */
    void update_sophia_dash_attack();

    /** @brief Run Sophia's cast of Efreet. The spell starts together with the motion. */
    void update_sophia_efreet();

    /** @brief Run Sophia's cast of Explosion. The spell starts in the middle of the motion. */
    void update_sophia_explosion();

    /** @brief Run Sophia's cast of Gremlins. The spell starts in the middle of the motion. */
    void update_sophia_gremlins();

    /** @brief Run Sophia's cast of Laser Beams. Her motion loops until the spell is finished. */
    void update_sophia_laser_beams();

    /** @brief Run Sophia's cast of Lightning Blast: an effect while she prepares, then a turn to the target and the spell. */
    void update_sophia_lightning_blast();

    /** @brief Run Sophia's cast of Meteor Swarm. Her motion loops until the spell is finished. */
    void update_sophia_meteor_swarm();

    /** @brief Run Sophia's cast of a spell that has no motion of its own. Her motion loops until the spell is finished. */
    void update_sophia_spell();

    BattleEffectHandle<BattleEffect> skill_effect[4];
    BattleEffectHandle<BattleGeneralAttack> attack_effect;
    BattleEffectHandle<BattleEffect> charge_effect;
    u8 unk2f08[0x8];
};

/**
 * @brief Run one of Sophia's three shots: create the charge, which fires by itself, and wait for the end of the motion.
 * @param self Actor to work on.
 */
void update_sophia_shot_attack(Battle2E94A0Object4* self);

#endif
