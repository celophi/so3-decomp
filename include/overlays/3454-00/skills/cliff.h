#ifndef SO3_OVERLAYS_3454_00_SKILLS_CLIFF_H
#define SO3_OVERLAYS_3454_00_SKILLS_CLIFF_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

struct Battle2DEEA0Object;
class BattleEffect;
class FieldVec4A;

/** Battle object with vtable D_161070 in main data. */
class BattleCliffActor : public BattlePlayerActor
{
public:
    virtual ~BattleCliffActor();

    virtual void func_slot30(void* value0);

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_ability();

    /**
     * @brief Clean up after a battle skill that was interrupted, then do what every player character does on a state change.
     * @param new_state State that begins.
     * @param old_state State that ends.
     */
    void change_cliff_state(u8 new_state, s32 old_state);

    /**
     * @brief Hit every opponent near a point with Burst Tackle.
     * @param point Position in front of the actor.
     * @return Whether an actor was hit, or the battle is already over.
     */
    u8 hit_actors_with_cliff_burst_tackle(FieldVec4A* point);

    /** @brief Stop Acrobat Locus early and fade out its attack. */
    void stop_cliff_acrobat_locus();

    /** @brief Stop Aerial Raid early and fade out its attack. */
    void stop_cliff_aerial_raid();

    /** @brief Stop Been Bugger early and fade out its attack. */
    void stop_cliff_been_bugger();

    /** @brief Stop Current Knuckle early. The attack only fades if its last punch has not come yet. */
    void stop_cliff_current_knuckle();

    /** @brief Stop Flash Chariot early and fade out its attack. */
    void stop_cliff_flash_chariot();

    /** @brief Stop Hammer of Might early and fade out its effect. */
    void stop_cliff_hammer_of_might();

    /** @brief Stop Infinity Arts early and fade out its attack. */
    void stop_cliff_infinity_arts();

    /** @brief Stop Max Extension early and fade out its first effect. */
    void stop_cliff_max_extension();

    /** @brief Stop Might Discharge early. The effect only fades if the charge is not complete. */
    void stop_cliff_might_discharge();

    /**
     * @brief Let the player continue attack 6 with another attack, once its motion is over.
     * @return Whether another attack was started.
     */
    u8 update_cliff_attack_chain();

    /** @brief Run Hammer of Might: an effect that follows him, then an attack on the ground in front of him. */
    void update_cliff_hammer_of_might();

    /**
     * @brief Run Cliff's Acrobat Locus: one attack with nine hit windows.
     */
    // TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
    void update_cliff_acrobat_locus();

    /**
     * @brief Run Cliff's Aerial Raid. Chaining the skill chooses the other ending. An actor that no player controls takes one by chance.
     */
    void update_cliff_aerial_raid();

    /**
     * @brief Run Cliff's Been Bugger. Each time the player chains it, the next uppercut depends on how high the target is.
     */
    void update_cliff_been_bugger();

    /** @brief End the rush of Burst Tackle: play the last part of the motion and show a ring where it hit. */
    void end_cliff_burst_tackle();

    /**
     * @brief Run Cliff's Burst Tackle. He rushes at the target, turning toward it, until he hits, is blocked or the time runs out.
     */
    void update_cliff_burst_tackle();

    /** @brief Run Cliff's Current Knuckle: three punches, turning to the target before the second and the third. */
    void update_cliff_current_knuckle();

    /** @brief Run Cliff's Flash Chariot: one attack with a long window of fast punches and two single ones. */
    void update_cliff_flash_chariot();

    /** @brief Run Cliff's Infinity Arts: ten hits, turning to the target and moving the attack along between them. */
    void update_cliff_infinity_arts();

    /** @brief Run Cliff's Max Extension: an effect while he charges, then a shot that flies through its targets. */
    void update_cliff_max_extension();

    /**
     * @brief Run Cliff's Might Discharge: play the motion and create the effect that does the damage.
     */
    // TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
    void update_cliff_might_discharge();

    BattleEffectHandle<BattleEffect> skill_effect;
    u8 unk2ecc[0x24];
    FieldVec4A last_position;
    float rush_turn_angle;
    float rush_time;
    u8 unk2f08[0x8];
};

void* construct_cliff_actor(Battle2DEEA0Object* self);

#endif
