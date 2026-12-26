#ifndef SO3_OVERLAYS_3454_00_SKILLS_ALBEL_H
#define SO3_OVERLAYS_3454_00_SKILLS_ALBEL_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

class BattleAlbelActor;
class Battle2E4ED0Object;
struct Battle2E5560Object;
class BattleGeneralAttack;

/** Battle object with vtable D_161350 in main data. */
class BattleAlbelActor : public BattlePlayerActor
{
public:
    virtual ~BattleAlbelActor();

    virtual void update();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void record_damage_dealt(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void update_attack();

    virtual void update_ability();

    /**
     * @brief Clean up after a battle skill or attack that was interrupted, then do what every player character does on a state change.
     * @param new_state State that begins.
     * @param old_state State that ends.
     */
    void change_albel_state(u8 new_state, s32 old_state);

    /**
     * @brief Remember when attack 8 hits Albel's target, then do what every player character does after a hit.
     * @param hit_actor Actor that was hit.
     * @param kind One for a normal attack, two for a battle skill.
     * @param index Number of the attack.
     * @param hp_damage HP damage.
     * @param mp_damage MP damage.
     * @param is_guarded Nonzero when the hit was guarded.
     */
    void record_albel_hit(void* hit_actor, s32 kind, s32 index, s32 hp_damage, s32 mp_damage, s32 is_guarded);

    /** @brief Stop Makousen early and fade out its effect. */
    void stop_albel_makousen();

    /** @brief Run Albel's Aura Wall. The wall stays after the motion is over, and a new battle skill ends it. */
    void update_albel_aura_wall();

    /** @brief Run Albel's flying dash attack. The dash ends when he slows down, is blocked, or after a short time. */
    void update_albel_dash_attack();

    /** @brief Run Albel's Kouryuha: one attack with nine hit windows that overlap. */
    void update_albel_kouryuha();

    /** @brief Run Albel's Shockwave Swirl: one attack around him with two hit windows. */
    void update_albel_shockwave_swirl();

    /**
     * @brief Let Albel step aside before his attack when the target attacks him, or use a high attack when the target is above him.
     * @return Whether the attack was handled here.
     */
    u8 update_albel_sidestep_attack();

    /**
     * @brief Run Albel's attack that creates one effect and can go on with a second step.
     * @return Whether the attack was handled here.
     */
    u8 update_albel_two_step_attack();

    /**
     * @brief Run Albel's attack that swings from side to side. It goes on until it hits, he stops getting further, or he has done it eight times.
     * @return Whether the attack is over.
     */
    u8 update_albel_zigzag_attack();

    BattleEffectHandle<BattleGeneralAttack> skill_effect;
    u8 unk2ecc[0x24];
    BattleEffectHandle<BattleGeneralAttack> attack_effect;
    s32 aura_wall;
    s16 aura_wall_slot;
    s16 aura_wall_pool;
    s32 aura_wall_serial;
    u8 unk2f08[0x8];
    FieldVec4A dash_velocity;
    FieldVec4A last_position;
    u8 has_hit_target;
    u8 unk2f31[0xF];
};

/**
 * @brief Run Albel's attack that goes on while the player presses the button and has fury left.
 * @param self Actor to work on.
 * @return Whether the attack is over.
 */
u8 update_albel_repeated_attack(Battle2E4ED0Object* self);

void* construct_albel_actor(Battle2E5560Object* self);

#endif
