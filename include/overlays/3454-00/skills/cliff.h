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

    BattleEffectHandle<BattleEffect> skill_effect;
    u8 unk2ecc[0x24];
    FieldVec4A last_position;
    float rush_turn_angle;
    float rush_time;
    u8 unk2f08[0x8];
};

void* construct_cliff_actor(Battle2DEEA0Object* self);

#endif
