#ifndef SO3_OVERLAYS_3454_00_SKILLS_NEL_H
#define SO3_OVERLAYS_3454_00_SKILLS_NEL_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_object_ref.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

class BattleEffect;
class BattleRaikouhaEffect;
class BattleFujinEffect;
class BattleNelActor;
class BattleNelActor;
struct Battle2CF9D0Object;
class BattleEffect;

/** Battle object with vtable D_1607B0 in main data. */
class BattleNelActor : public BattlePlayerActor
{
public:
    virtual ~BattleNelActor();

    virtual void update();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void record_damage_dealt(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void update_attack();

    virtual void update_ability();

    /** @brief Stop Raikouha if Nel is interrupted before the lightning has left her. */
    void cancel_raikouha();

    /**
     * @brief Stop the running ability when Nel is hurt, pushed or disabled or its button is used to cancel, and end the effect of an attack.
     * @param state New state.
     * @param previous_state State she leaves.
     */
    void change_nel_state(u8 state, s32 previous_state);

    /**
     * @brief Note that the attack has hit somebody, and whether it was the target.
     * @param target_actor Actor that was hit.
     * @param unused Unused here.
     * @param unused2 Unused here.
     * @param hp_damage HP damage.
     * @param mp_damage MP damage.
     * @param is_ignored Nonzero to ignore the hit.
     */
    void record_nel_damage_dealt(void* target_actor, s32 unused, s32 unused2, s32 hp_damage, s32 mp_damage, s32 is_ignored);

    /**
     * @brief Change to the attack against a crowd when three or more opponents are within 350 units.
     * @return 1 if the attack was started.
     */
    s32 start_nel_crowd_attack();

    /** @brief Stop Fugasumi: release its sounds and end the cloud if it can still hit. */
    void stop_fugasumi();

    /** @brief Stop what is left of Nel's earlier skills: the sounds, the lightning, the whirlwind and the flying blade. */
    void stop_nel_skill_effects();

    /** @brief Stop Shisentou: release its sounds and end the shock wave. */
    void stop_shisentou();

    /** @brief Stop Splitting Sky: release its sounds, end the motion loop of the hit effect and fade it out. */
    void stop_splitting_sky();

    /** @brief Stop Uraouka Sakkou: end its sounds and fade the attack out. */
    void stop_uraouka_sakkou();

    /** @brief Remove the whirlwind once it has finished and end the ability. When the battle is over it is faded out. */
    void update_active_fujin();

    /** @brief Update the attack against a crowd: at frame 36 create an attack on the ground below Nel's hand. */
    void update_nel_crowd_attack();

    /** @brief Update the light attack from a distance: slide forward in a cloud of dust. */
    void update_nel_long_light_attack();

    /**
     * @brief Update the light attack at close range. The second blow pushes more, and after a hit the button starts a rush at the nearest other opponent.
     *
     * TODO: My guess is that the byte set before the second blow is the chance to knock the target down.
     */
    void update_nel_short_light_attack();

    /** @brief Update Shadow Wave: create an attack that can hit from frame 38 to 67. From frame 68 on it goes on without Nel. */
    void update_shadow_wave_skill();

    /** @brief Update Splitting Sky. The hitting part of the motion repeats as long as the button is pressed again in time and the fury can be paid. */
    void update_splitting_sky_skill();

    /**
     * @brief Update Fugasumi: create the cloud at Nel's place and wait for the end of the motion.
     */
    // TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
    void update_fugasumi_skill();

    /** @brief Update Fujin: create the whirlwind around Nel. Its time grows with the level of the ability. */
    void update_fujin_skill();

    /** @brief Update Kokuyousen: throw the blade at frame 41 and hold the motion until it is over. */
    void update_kokuyousen_skill();

    /**
     * @brief Update Kyoumensatsu: create an attack with seven hit windows. Three times Nel turns to the target and the attack is moved to her new position.
     */
    void update_kyoumensatsu_skill();

    /** @brief Update the attack in which Nel hits the ground around her and throws three objects in a fan. */
    void update_nel_dagger_throw();

    /**
     * @brief Update the heavy attack: rush at the target in a straight line and jump back from the hit.
     *
     * If the button was pressed and the target was hit, Nel goes on with the nearest other opponent within 600 units.
     *
     */
    void update_nel_rush_attack();

    /**
     * @brief Update the attack in which Nel rises into the air and dives at the target. The dive ends with a hit, an obstacle or its time.
     */
    void update_nel_dive_attack();

    /**
     * @brief Update Raikouha: show the charge, then send out the lightning at frame 48. It lasts 180, 270 or 360 frames by the level of the ability.
     */
    void update_raikouha_skill();

    /**
     * @brief Update Shisentou: create the shock wave at Nel's place and wait for the end of the motion.
     */
    // TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
    void update_shisentou_skill();

    /** @brief Update Touga: at frame 36 throw three ice daggers in a fan. They share one particle object. */
    void update_touga_skill();

    /**
     * @brief Update Uraouka Sakkou.
     *
     * Nel runs at the target and gets faster. When an opponent is near she starts a row of strikes and turns to it before each of them, else the skill ends.
     *
     */
    void update_uraouka_sakkou_skill();

    BattleEffectHandle<BattleEffect> ability_effect;
    BattleActor* strike_target;
    u8 unk2ed0[0x20];
    BattleEffectHandle<BattleRaikouhaEffect> raikouha_effect;
    BattleEffectHandle<BattleFujinEffect> fujin_effect;
    BattleEffectHandle<void> kokuyousen_effect;
    BattleEffectHandle<BattleEffect> attack_effect;
    u8 unk2f20[0x10];
    FieldVec4A previous_run_position;
    float unk2f40;
    float unk2f44;
    float unk2f48;
    u8 unk2f4c[0x4];
    float raikouha_duration;
    u8 has_hit_target;
    u8 has_hit;
    u8 unk2f56[0xA];
};

void* func_002CF9D0(Battle2CF9D0Object* self);

#endif
