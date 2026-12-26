#ifndef SO3_OVERLAYS_3253_00_SKILLS_FAYT_H
#define SO3_OVERLAYS_3253_00_SKILLS_FAYT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

class BattleEnchantWeaponEffect;

class Battle2B4BD0Object;
struct Battle2B54D0Object;
class LibColorModel;
class BattleEffect;
class BattleGeneralAttack;

/** Battle object with vtable D_15B140 in main data. */
class BattleFaytActor : public BattlePlayerActor
{
public:
    virtual ~BattleFaytActor();

    virtual void update();

    virtual void on_model_created();

    virtual void func_slot30(void* value0);

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void record_damage_dealt(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual float set_action(s32 value0);

    virtual void update_movement_motion();

    virtual void clear_attack_hits();

    virtual void update_attack();

    virtual void update_ability();

    /** @brief Cancel an enchantment that was interrupted before it took hold. The element is taken away from the attacks again. */
    void cancel_enchant_weapon();

    /**
     * @brief Stop the running ability and the hit effect of the attack when Fayt changes his state.
     * @param new_state State to enter.
     * @param previous_state State to leave.
     */
    void change_fayt_state(u8 new_state, s32 previous_state);

    /**
     * @brief Create the hit effect of one of the three strikes.
     * @param strike Strike number from 0 to 2. The later two are placed behind the Bip01 node.
     */
    void create_blade_reactor_attack(s32 strike);

    /** @brief Create the angel that appears while the divine weapon is cast. */
    void create_divine_weapon_angel();

    /**
     * @brief Give off enchantment particles at a position, and create the particle effect on the first call.
     * @param position Where the particles appear.
     */
    void emit_enchant_particles(void* position);

    /** @brief End the enchantment: let its effects run out and take the element away from the attacks. */
    void end_enchant_weapon();

    /** @brief Stop the two hit attack: end its sounds and fade its hit effect out if the last hit has not come yet. */
    void func_002B7190();

    /**
     * @brief Update the ability in which Fayt hits twice in one motion. The second hit pushes harder.
     *
     * TODO: My guess is that this is the skill Side Kick.
     */
    void func_002B7280();

    /**
     * @brief Remember that the long heavy attack starts, so that Fayt runs up to it in its own motion.
     * @param action Action to use.
     */
    void func_002B9CB0(u8 action);

    /**
     * @brief Remember whom an attack of Fayt has hit. The high light attack keeps those actors in the air afterwards.
     * @param target Actor that was hit.
     * @param unused Unused.
     * @param unused2 Unused.
     * @param hp_damage HP damage.
     * @param mp_damage MP damage.
     * @param is_ignored Nonzero to ignore the hit.
     */
    void record_fayt_damage_dealt(void* target, s32 unused, s32 unused2, s32 hp_damage, s32 mp_damage, s32 is_ignored);

    /** @brief Stop the ability and let its beam fade. */
    void stop_ethereal_blast();

    /** @brief Stop the side step attack: end its sounds and fade its hit effect out if it has not hit yet. */
    void stop_sidestep_attack();

    /** @brief Stop the ability, fade its effect out and make Fayt visible again. */
    void stop_strayer_void();

    /** @brief Stop the attack without the sword: show the sword again and fade the hit effect out. */
    void stop_swordless_attack();

    /** @brief Watch a running enchantment, and clean up once its effect has ended or the battle is over. */
    void update_active_enchant();

    /**
     * @brief Update the ability with three strikes that are chained by a button and paid with fury.
     *
     * The wait before a strike gets shorter with the level of the ability. Without a player the later strikes need an earlier hit and some luck.
     *
     */
    void update_blade_reactor();

    /**
     * @brief Update the abilities that enchant the weapon.
     *
     * Three of them give the attacks an element. The fourth is the divine weapon, which also calls the angel.
     *
     */
    void update_enchant_weapon();

    /** @brief Update the ability that shoots a beam. It creates a flash and the beam, then waits for the motion to end. */
    void update_ethereal_blast_skill();

    /** @brief Update the attack in which Fayt jumps toward his target and dives down on it. An ability button can cancel it. */
    void update_fayt_jump_attack();

    /**
     * @brief Pick the motion for movement. The approach to the long heavy attack has its own two motions.
     * @return Whether the movement needs its default motion.
     */
    bool update_fayt_movement_motion();

    /**
     * @brief Update the heavy attack against a target high above. It can go on with a light attack while the target stays up there.
     * @return Nonzero if another action was started.
     */
    u8 update_high_heavy_attack();

    /** @brief Update the light attack against a target high above. Every actor it hits is lifted up again. */
    void update_high_light_attack();

    /**
     * @brief Update the heavy attack from a distance: jump, come down and go on with a light or heavy attack if the button was pressed.
     * @return Nonzero if another action was started.
     */
    u8 update_long_heavy_attack();

    /**
     * @brief Update the heavy attack at close range. Its second part needs the button and fury.
     * @return Nonzero if another action was started.
     */
    u8 update_short_heavy_attack();

    /**
     * @brief Update the light attack at close range. Its second part needs the button and fury.
     * @return Nonzero if another action was started.
     */
    u8 update_short_light_attack();

    /**
     * @brief Update the ability in which Fayt steps to one side of his target and then strikes.
     *
     * The side with more free room is chosen, or a random one when both are free.
     *
     *
     * TODO: My guess is that this is the skill Reflection.
     */
    void update_sidestep_attack();

    /**
     * @brief Update the ability that strikes a wide area and ends next to the target.
     *
     * The first part can be kept up with the button and fury. Then Fayt fades away, appears again beside his target and strikes once more.
     *
     */
    void update_strayer_void_skill();

    /** @brief Update the ability in which Fayt fades his sword away, hits many times and gets the sword back. */
    void update_swordless_attack();

    BattleEffectHandle<BattleGeneralAttack> ability_effect;
    u8 unk2ecc[0x1C];
    s16 unk2ee8;
    u8 unk2eea[0x6];
    BattleEffectHandle<BattleGeneralAttack> attack_effect;
    float strayer_void_timer;
    u8 unk2f00[0xC];
    LibColorModel* sword_shape;
    BattleEnchantWeaponEffect* enchant_effect;
    s32 enchant_effect_slot;
    s32 enchant_effect_serial;
    s32 enchant_elements;
    BattleEffect* enchant_particles;
    BattleEffect* divine_weapon_angel;
    void* hit_actors[8];
    s16 long_heavy_step;
    u8 continues_high_attack;
    u8 unk2f2b[0x15];
};

/**
 * @brief Update the light attack from a distance: slide forward in a cloud of dust and strike. Its second part needs the button and fury.
 * @param self Fayt.
 * @return Nonzero if another action was started.
 */
u8 update_long_light_attack(Battle2B4BD0Object* self);

/**
 * @brief Create Fayt with no running effects.
 * @param self Actor to set up.
 * @return The actor.
 */
void* func_002BB7E0(Battle2B54D0Object* self);

#endif
