#ifndef SO3_OVERLAYS_3454_00_SKILLS_MIRAGE_H
#define SO3_OVERLAYS_3454_00_SKILLS_MIRAGE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_object_ref.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_player_actor.h"

class BattleEffect;
struct Battle2EE190Object;
class BattleGeneralAttack;

struct Battle2EB1B0Object;

/** Battle object with vtable D_1617D0 in main data. */
class BattleMirageActor : public BattlePlayerActor
{
public:
    virtual ~BattleMirageActor();

    virtual void func_slot30(void* value0);

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_ability();

    /**
     * @brief Clean up after a battle skill that was interrupted, then do what every player character does on a state change.
     * @param new_state State that begins.
     * @param old_state State that ends.
     */
    void change_mirage_state(u8 new_state, s32 old_state);

    /**
     * @brief Show an effect during Blazing Cannon. The first one appears in front of Mirage, the later ones at the given position.
     * @param position Position of the effect.
     */
    void show_mirage_blazing_cannon_hit(Battle2EB1B0Object* position);

    /** @brief Stop Aerial Raid early and fade out its attack. */
    void stop_mirage_aerial_raid();

    /** @brief Stop Blazing Cannon early, end its particles and fade out its attack. */
    void stop_mirage_blazing_cannon();

    /** @brief Stop Hammer of Might early and fade out its effect. */
    void stop_mirage_hammer_of_might();

    /**
     * @brief Stop the battle skill early and fade out its effect, if the effect has not gone past a frame.
     * @param last_frame Frame up to which the effect still fades, or a negative value for any frame.
     */
    void stop_mirage_skill(float last_frame);

    /**
     * @brief Let the player continue attack 6 with another attack, once its motion is over.
     * @return Whether another attack was started.
     */
    u8 update_mirage_attack_chain();

    /** @brief Run Mirage's Crescent Locus: one attack with one hit window. */
    void update_mirage_crescent_locus();

    /** @brief Run Mirage's Might Discharge: one attack at her position with one hit window. */
    void update_mirage_might_discharge();

    /** @brief Run Mirage's Triple Kick: three kicks, turning to the target between them. */
    void update_mirage_triple_kick();

    /** @brief Run Mirage's Aerial Raid. Chaining the skill chooses the other ending. An actor that no player controls takes one by chance. */
    void update_aerial_raid();

    BattleEffectHandle<BattleGeneralAttack> skill_effect;
    s32 hit_target;
    u8 unk2ed0[0x8];
    BattleEffectHandle<BattleEffect> combo_attack;
    u8 unk2ee4[0xC];
    FieldVec4A last_position;
    float rush_speed;
    float rush_turn_angle;
    float rush_time;
    float attack_move_delay;
};

void* construct_mirage_actor(Battle2EE190Object* self);

#endif
