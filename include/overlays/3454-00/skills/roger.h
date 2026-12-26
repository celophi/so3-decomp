#ifndef SO3_OVERLAYS_3454_00_SKILLS_ROGER_H
#define SO3_OVERLAYS_3454_00_SKILLS_ROGER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_object_ref.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

class BattleEffect;
class BattleTriFunnelBall;
class BattleTriFunnelFish;
class BattleTriFunnelBee;
class BattleTriFunnelBee;
class BattleRogerActor;
struct Battle2C5B80Object;
class BattleGeneralAttack;

/** Battle object with vtable D_160350 in main data. */
class BattleRogerActor : public BattlePlayerActor
{
public:
    virtual ~BattleRogerActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void record_damage_dealt(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void update_attack();

    virtual void update_ability();

    /**
     * @brief Stop the running ability and the effect of the attack when Roger changes his state.
     * @param new_state State to enter.
     * @param previous_state State to leave.
     */
    void change_roger_state(u8 new_state, s32 previous_state);

    /** @brief Tell the fish, the ball and the bee to leave, and forget them. */
    void end_tri_funnel();

    /**
     * @brief Make an actor spin when Roger's long heavy attack hits it from behind.
     * @param target Actor that was hit.
     * @param unused Unused.
     * @param unused2 Unused.
     * @param hp_damage HP damage.
     * @param mp_damage MP damage.
     * @param is_ignored Nonzero to ignore the hit.
     */
    void record_roger_damage_dealt(void* target, s32 unused, s32 unused2, s32 hp_damage, s32 mp_damage, s32 is_ignored);

    /** @brief Stop Cannon Shield: release the sounds and skip the shots that are left. */
    void stop_cannon_shield();

    /** @brief Stop the ability. An axe that has not struck yet is hidden and fades out. */
    void stop_heat_axe();

    /** @brief Stop the ability and let its whip end. */
    void stop_heat_whip();

    /** @brief Stop Piercing Claw: release its sounds and fade the hit effect out. */
    void stop_piercing_claw();

    /** @brief Stop Raging Helmet: release its sounds and fade the hit effect out. */
    void stop_raging_helmet();

    /** @brief Stop what is left of Star Fall: release its two moving sounds and fade the effect out. */
    void stop_roger_skill_effects();

    /** @brief Stop Stream Attack: release its sounds, show the hidden models again and fade the effect out. */
    void stop_stream_attack();

    /** @brief Stop the ability and let its setup effect finish. */
    void stop_turrell_mine();

    /** @brief Update the heavy attack from a distance: turn to the target and rush at it. */
    void update_roger_long_heavy_attack();

    /**
     * @brief Update Cannon Shield: create the cannon with the files for its missiles and explosions, and wait for the end of the motion.
     */
    void update_cannon_shield_skill();

    /**
     * @brief Update Heat Axe: create its effect, then turn to the target and dash at it with a speed that depends on the distance.
     */
    void update_heat_axe_skill();

    /** @brief Update the ability that swings a whip of heat. */
    void update_heat_whip_skill();

    /**
     * @brief Check whether the actor that was hit is still in front of Roger and can be hit.
     * @param uses_body Nonzero to test in front of the body, 0 to test in front of the head.
     * @return Nonzero if it is still there.
     */
    u8 is_last_ditch_target_held(u8 uses_body);

    /**
     * @brief Update the ability in which Roger throws himself at the target.
     *
     * After a hit he holds the target, keeps it from acting and throws it away at the end. After a miss he lands and slides through the dust.
     *
     */
    void update_last_ditch_skill();

    /** @brief Update Piercing Claw: create an attack that follows Roger and can hit from frame 57 to 115. */
    void update_piercing_claw_skill();

    /**
     * @brief Update Raging Helmet: create an attack that can hit from frame 120 to 180 and wait for the end of the motion.
     */
    void update_raging_helmet_skill();

    /**
     * @brief Update the close light attack and its heavy variant, which can follow each other as long as the buttons are pressed.
     * @return Nonzero if another action was started.
     */
    s32 update_roger_light_chain();

    /**
     * @brief Update Star Fall: at frame 60 create the attack at the target with its ten hit windows, and let two sounds follow nodes of it.
     */
    void update_star_fall_skill();

    /**
     * @brief Update Stream Attack.
     *
     * Roger runs off in a random direction and steers at the target with a growing speed. When an opponent is near he starts the blow, else the skill ends. Two of
     * his models fade out during the blow and come back after it.
     *
     */
    void update_stream_attack_skill();

    /**
     * @brief Drop the mines one after the other while Roger moves, and end the ability three seconds after the last one.
     */
    // TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
    void drop_turrell_mines();

    /**
     * @brief Update the ability that prepares the mines. The level decides how many there are and how fast they are dropped.
     */
    void update_turrell_mine_skill();

    BattleEffectHandle<BattleGeneralAttack> ability_effect;
    u8 unk2ecc[0x24];
    BattleSequencer* first_sound_sequencer;
    BattleSequencer* second_sound_sequencer;
    BattleEffectHandle<BattleEffect> mines[10];
    BattleEffectHandle<BattleTriFunnelFish> tri_funnel_fish;
    BattleEffectHandle<BattleTriFunnelBall> tri_funnel_ball;
    BattleEffectHandle<BattleTriFunnelBee> tri_funnel_bee;
    BattleEffectHandle<BattleEffect> star_fall_effect;
    BattleEffectHandle<BattleEffect> attack_effect;
    u8 unk2fac[0x4];
    FieldVec4A unk2fb0;
    float rush_timer;
    float unk2fc4;
    float unk2fc8;
    float unk2fcc;
    BattleActor* mine_target;
    float mine_timer;
    float mine_interval;
    u8 mine_step;
    u8 dropped_mine_count;
    u8 mine_chain_bonus;
    u8 unk2fdf[0x1];
    u8 mine_count;
    u8 has_shell_hit;
    u8 unk2fe2[0x2];
    float tri_funnel_duration;
    void* axe_shapes[2];
};

void* func_002C5B80(Battle2C5B80Object* self);

#endif
