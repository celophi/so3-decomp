#ifndef SO3_OVERLAYS_3253_00_SKILLS_SOPHIA_H
#define SO3_OVERLAYS_3253_00_SKILLS_SOPHIA_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

class BattleEffect;
class BattleGeneralAttack;

/** Battle object with vtable D_15CB10 in main data. */
class BattleSophiaActor : public BattlePlayerActor
{
public:
    BattleSophiaActor();

    virtual ~BattleSophiaActor();

    virtual void update();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_ability();

    /**
     * @brief Clean up after a spell or attack that was interrupted, then do what every player character does on a state change.
     * @param new_state State that begins.
     * @param old_state State that ends.
     */
    void change_sophia_state(u8 new_state, s32 old_state);

    /** @brief Stop a spell early and end its effect. */
    void stop_sophia_spell();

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

    /** @brief Run one of Sophia's three shots: create the charge, which fires by itself, and wait for the end of the motion. */
    void update_sophia_shot_attack();

    /** @brief Run Sophia's cast of a spell that has no motion of its own. Her motion loops until the spell is finished. */
    void update_sophia_spell();

    /** @brief Run Sophia's strong attack at short range, which creates one attack at her position. */
    void update_sophia_strong_short_attack();

    BattleEffectHandle<BattleEffect> skill_effect[4];
    BattleEffectHandle<BattleGeneralAttack> attack_effect;
    BattleEffectHandle<BattleEffect> charge_effect;
    u8 unk2f08[0x8];
};

#endif
