#ifndef SO3_OVERLAYS_3253_00_SKILLS_ALBEL_H
#define SO3_OVERLAYS_3253_00_SKILLS_ALBEL_H

#include "types.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

struct Battle2E5560Object;

/** Battle object with vtable D_15C940 in main data. */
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
     * @brief Remember when Albel hits his target, then do what every player character does after a hit.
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

    /** @brief Run Albel's Goumashou: one attack with four hit windows, turning to the target twice. */
    void update_albel_goumashou();

    /** @brief Run Albel's Kikousyou: an effect while he prepares, then the shot that flies from his hand. */
    void update_albel_kikousyou();

    /** @brief Run Albel's Kouryuha: one attack with nine hit windows that overlap. */
    void update_albel_kouryuha();

    /** @brief Run Albel's Kuhazan: an effect at his hand and a blade of air that flies toward the target. */
    void update_albel_kuhazan();

    /** @brief Run Albel's Makousen. Each time the player chains it, he goes on draining. */
    void update_albel_makousen();

    /** @brief Run Albel's Mugen Kuhazan. He throws blades of air for as long as the player chains it. */
    void update_albel_mugen_kuhazan();

    /** @brief Run Albel's Mugen Souhazan. Two pairs of slashes follow each other for as long as the player chains it. */
    void update_albel_mugen_souhazan();

    /**
     * @brief Run Albel's attack that goes on while the player presses the button and has fury left.
     * @return Whether the attack is over.
     */
    u8 update_albel_repeated_attack();

    /** @brief Run Albel's Shockwave Swirl: one attack around him with two hit windows. */
    void update_albel_shockwave_swirl();

    /**
     * @brief Let Albel step aside before his attack when the target attacks him, or use a high attack when the target is above him.
     * @return Whether the attack was handled here.
     */
    u8 update_albel_sidestep_attack();

    /**
     * @brief Run Albel's Souhazan: two slashes, turning to the target before the second.
     * @param actor Actor to work on.
     */
    void update_albel_souhazan();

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
    BattleEffectHandle<BattleGeneralAttack> aura_wall;
    u8 unk2f08[0x8];
    FieldVec4A dash_velocity;
    FieldVec4A last_position;
    u8 has_hit_target;
    u8 unk2f31[0xF];
};

/** When a series of slashes turns and moves Albel in one of its steps, and how. */
struct AlbelSlashStep
{
    float turn_frame;
    float turn_rate;
    float move_frame;
    float distance;
};

/**
 * @brief Clean up what an earlier skill left behind before a new one starts. An aura wall jumps to its end.
 * @param self Actor to work on.
 */
static inline void prepare_albel_skill(BattleAlbelActor* self)
{
    self->ability_active = 0;
    self->has_placed_object = 0;

    if (self->sequencer != 0)
    {
        schedule_sequencer_release(g_battle->app->sequencers, self->sequencer, 3);
        self->sequencer = 0;
    }

    BattleGeneralAttack* aura_wall = self->aura_wall.object;

    if (aura_wall != 0)
    {
        bool is_loaded = self->aura_wall.is_registered();

        if (is_loaded)
        {
            battle_set_part_frame(&aura_wall->part_set, 300.0f);
        }

        self->aura_wall.object = 0;
        self->aura_wall.pool = -1;
        self->aura_wall.slot = -1;
        self->aura_wall.serial = -1;
    }
}

void* construct_albel_actor(Battle2E5560Object* self);

#endif
