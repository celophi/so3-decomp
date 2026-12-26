#ifndef SO3_OVERLAYS_3253_00_SKILLS_PEPPITA_H
#define SO3_OVERLAYS_3253_00_SKILLS_PEPPITA_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_player_actor.h"

struct Battle2BAB50Object;
class BattleEffect;

class BattleActor;
class FieldVec4A;

/** Battle object with vtable D_15B410 in main data. */
class BattlePeppitaActor : public BattlePlayerActor
{
public:
    virtual ~BattlePeppitaActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_ability();

    /**
     * @brief Stop the running ability when Peppita changes her state.
     * @param new_state State to enter.
     * @param previous_state State to leave.
     */
    void change_peppita_state(u8 new_state, s32 previous_state);

    /** @brief Update the ability in which Peppita hits in two phases of one motion. The second phase throws the target far away. */
    void func_002C6FC0();

    /**
     * @brief Hit one actor with the blast and show the effect at the point of contact.
     * @param target Actor to hit.
     * @param contact Output point of contact, or null to create no sound.
     */
    void hit_actor_with_doqun_blast(BattleActor* target, FieldVec4A* contact);

    /**
     * @brief Check whether the caught actor is still at the end of the cord and can be hit.
     * @return Nonzero if it is still caught.
     */
    s32 is_lure_target_caught();

    /** @brief Give up on the caught actor and start to pull the cord back. */
    void retract_beyond_lure();

    /** @brief Turn a close attack into its counter version when the target faces Peppita and is attacking. She cannot be hit for a while then. */
    void start_peppita_counter();

    /** @brief Stop the ability and throw its weapon away. */
    void stop_dream_combo();

    /** @brief Stop the ability and let the fairy leave at its next exit time. */
    void stop_fairy_arts();

    /** @brief Stop the dance and the effects on everybody it works on. */
    void stop_souffle_dance();

    /**
     * @brief Update the ability that throws a cord at the target.
     *
     * The cord stretches for 8 ticks. An actor it catches is either pulled to Peppita, or she pulls herself to it and hits it. Without a catch the cord comes back.
     *
     */
    void update_beyond_lure_skill();

    /** @brief Update the ability that hits the target with a blast. From level 4 on it also hits other opponents near the target. */
    void update_doqun_blast();

    /**
     * @brief Update the ability with random strikes in a row.
     *
     * Each further strike needs the button and fury. The same strike never comes twice in a row.
     *
     */
    void update_dream_combo_skill();

    /** @brief Update the ability that calls a fairy to attack. */
    void update_fairy_arts_skill();

    /** @brief Update the ability that throws four frozen daggers. */
    void update_frozen_dagger_skill();

    /**
     * @brief Update the abilities in which Peppita dances. The first moments protect her from hits.
     *
     * The four dances raise the attack, restore HP, restore MP and confuse the opponents.
     *
     */
    void update_souffle_dance_skill();

    BattleEffectHandle<BattleEffect> ability_effect;
    u8 unk2ecc[0x24];
    FieldVec4A pull_position;
    FieldVec4A lure_direction;
    float step_timer;
    float lure_length;
    float lure_speed;
    s32 unk2f1c;
    void* lure_target;
    void* lure_tip;
    s32 lure_motion;
    u8 is_lure_out;
    u8 unk2f2d[0x3];
};

/**
 * @brief Update the light attack from a distance: turn to the target and rush at it.
 * @param actor Peppita.
 */
void update_peppita_long_light_attack(void* actor);

void* func_002C20D0(Battle2BAB50Object* self);

#endif
